/*
 * chär (starting character template) parsing and selection.
 * PE fetch site FUN_004cd290 (type 0x63688a72, size 0x16a);
 * apply FUN_004cd4b0; intro sequence FUN_004cd3b0.
 */
#include "nov_char.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

static void put16(nov_u8 *b, size_t off, int v)
{
    b[off] = (nov_u8)((unsigned)v >> 8);
    b[off + 1] = (nov_u8)((unsigned)v & 0xffu);
}

/* Deterministic stand-in for GameRandom(4). */
static int g_seq[8];
static int g_seq_i;
static int seq_rnd4(void)
{
    int v = g_seq[g_seq_i % 8];
    g_seq_i++;
    return v;
}


/*
 * A government table fixture. Real gövt records use -1 for unused class,
 * ally and enemy slots; a zeroed table would make every government "allied"
 * with every other, since class 0 would match ally 0.
 */
static void fixture_govt(nov_govt_table *gt, nov_i16 a, nov_i16 b)
{
    int i;
    int k;

    memset(gt, 0, sizeof(*gt));
    for (i = 0; i < NOV_GOVT_MAX; i++) {
        for (k = 0; k < 4; k++) {
            gt->g[i].class_id[k] = -1;
            gt->g[i].ally[k] = -1;
            gt->g[i].enemy[k] = -1;
        }
    }
    gt->g[a].loaded = 1;
    gt->g[a].class_id[0] = a;
    gt->g[b].loaded = 1;
    gt->g[b].class_id[0] = b;
}

int main(void)
{
    /* Synthetic record at the verified disk offsets. */
    {
        nov_u8 blob[NOV_CHAR_SIZE];
        nov_char c;

        memset(blob, 0, sizeof(blob));
        put16(blob, 0x00, 0x0001);
        put16(blob, 0x02, 0x86a0); /* cash 100000 */
        put16(blob, 0x04, 0x0082); /* ShipType 130 -> index 2 */
        put16(blob, 0x06, 0x0080); /* System1 128 -> index 0 */
        put16(blob, 0x08, 0x0000); /* System2 unset */
        put16(blob, 0x0a, 0x008a); /* System3 138 -> index 10 */
        put16(blob, 0x0c, 0xffff); /* System4 unset */
        put16(blob, 0x0e, 0x0081); /* Govt1 129 -> index 1 */
        put16(blob, 0x16, 0xff9c); /* Status1 -100 */
        put16(blob, 0x1e, 7);      /* Kills */
        put16(blob, 0x20, 8200);   /* IntroPict1 */
        put16(blob, 0x22, 0x0010); /* below 0x80 -> unused */
        put16(blob, 0x28, 500);    /* delay clamped to 300 */
        put16(blob, 0x2a, 45);     /* belongs to a disabled pict */
        put16(blob, 0x30, 0x0fa0); /* IntroTextID */
        memcpy(blob + 0x32, "b100", 4);
        put16(blob, 0x132, NOV_CHAR_FLAG_DEFAULT);
        put16(blob, 0x134, 23);
        put16(blob, 0x136, 6);
        put16(blob, 0x138, 1177);
        memcpy(blob + 0x13a, "Y", 1);
        memcpy(blob + 0x14a, " NC", 3);

        expect(nov_char_parse(&c, 128, "T", blob, sizeof(blob)) == NOV_OK,
               "chär record parses");
        expect(c.cash == 100000, "Cash is a big-endian i32 at 0x00");
        expect(c.ship_index == 2, "ShipType rebased by -0x80");
        expect(c.systems[0] == 0 && c.systems[2] == 10,
               "System entries rebased by -0x80");
        expect(c.systems[1] == -1 && c.systems[3] == -1,
               "System entries below 0x80 read as unset");
        /*
         * Government ids stay RAW 128-based, unlike System/ShipType. PE
         * rebases them because its runtime sÿst/spöb tables are rebased
         * too; ours are not, and nov_govt_get indexes by the raw id, so
         * rebasing here would match no system at all.
         */
        expect(c.govts[0] == 129 && c.status[0] == -100,
               "Govt stays raw 128-based, Status kept signed");
        expect(c.kills == 7, "Kills at 0x1e");
        expect(c.intro_pict[0] == 8200, "IntroPict is a raw PICT id");
        expect(c.pict_delay[0] == NOV_CHAR_MAX_PICT_DELAY,
               "PictDelay clamped to 300 s");
        expect(c.intro_pict[1] == -1 && c.pict_delay[1] == 0,
               "a disabled pict zeroes its delay");
        expect(c.intro_text == 0x0fa0, "IntroTextID at 0x30");
        expect(strcmp(c.on_start, "b100") == 0, "OnStart string at 0x32");
        expect(c.flags == NOV_CHAR_FLAG_DEFAULT, "Flags at 0x132");
        expect(c.start_day == 23 && c.start_month == 6 &&
                   c.start_year == 1177,
               "start date at 0x134/0x136/0x138");
        expect(strcmp(c.date_prefix, "Y") == 0, "DatePrefix at 0x13a");
        expect(strcmp(c.date_suffix, " NC") == 0, "DateSuffix at 0x14a");

        /* PE clamps negative cash to zero rather than rejecting. */
        put16(blob, 0x00, 0xffff);
        put16(blob, 0x02, 0xffff);
        (void)nov_char_parse(&c, 128, "T", blob, sizeof(blob));
        expect(c.cash == 0, "negative Cash clamped to 0");

        /* ShipType is the one rebased field that falls back to index 0. */
        put16(blob, 0x04, 0x0000);
        (void)nov_char_parse(&c, 128, "T", blob, sizeof(blob));
        expect(c.ship_index == 0, "out-of-range ShipType falls back to 0");

        expect(nov_char_parse(&c, 128, "T", blob, 0x100) == NOV_ERR_FORMAT,
               "short chär blob rejected");
    }

    /* System choice mirrors the PE's rejection sampling. */
    {
        nov_char c;
        int i;

        nov_char_fallback(&c);
        c.systems[0] = -1;
        c.systems[1] = 42;
        c.systems[2] = -1;
        c.systems[3] = 7;
        /* Draws land on empty slots first; the PE redraws until valid. */
        g_seq[0] = 0; g_seq[1] = 2; g_seq[2] = 0; g_seq[3] = 3;
        for (i = 4; i < 8; i++) {
            g_seq[i] = 1;
        }
        g_seq_i = 0;
        expect(nov_char_pick_system(&c, seq_rnd4) == 7,
               "empty slots are redrawn, not accepted");
        g_seq_i = 4;
        expect(nov_char_pick_system(&c, seq_rnd4) == 42,
               "a valid draw is taken as-is");

        /* With nothing set the PE uses system index 0. */
        for (i = 0; i < 4; i++) {
            c.systems[i] = -1;
        }
        g_seq_i = 0;
        expect(nov_char_pick_system(&c, seq_rnd4) == 0,
               "no usable System entry -> index 0");
    }

    /* The no-resource fallbacks are the PE's, not ours. */
    {
        nov_char c;

        nov_char_fallback(&c);
        expect(c.cash == 10000, "fallback Cash 10000");
        expect(c.ship_index == 0 && c.kills == 0,
               "fallback ship index 0, no kills");
        expect(c.start_day == 1 && c.start_month == 1 &&
                   c.start_year == 2250,
               "fallback date 1/1/2250");
        expect(c.date_prefix[0] == '\0' && c.date_suffix[0] == '\0',
               "fallback date affixes empty");
    }

    /* Real CE data: the shipping scenario must yield a usable start. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_char c;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            expect(nov_char_default(&c, &st) == NOV_OK,
                   "CE ships a default chär");
            expect(c.id == 128, "CE default chär is 128");
            expect(c.cash == 25000, "CE start money is 25000 credits");
            expect(c.ship_index == 0, "CE start ship is shïp index 0");
            expect(c.start_day == 23 && c.start_month == 6 &&
                       c.start_year == 1177,
                   "CE start date is 23/6/1177");
            expect(strcmp(c.date_suffix, " NC") == 0,
                   "CE date suffix is \" NC\"");
            expect(c.intro_pict[0] == 8200 && c.intro_pict[1] == 8201 &&
                       c.intro_pict[2] == 8202 && c.intro_pict[3] == -1,
                   "CE intro is PICT 8200-8202");
            expect(c.pict_delay[0] == 45,
                   "CE intro pictures hold for 45 s");
            expect((c.flags & NOV_CHAR_FLAG_DEFAULT) != 0u,
                   "CE chär 128 is marked default");
            {
                int valid = 0;
                int i;
                for (i = 0; i < 4; i++) {
                    if (c.systems[i] >= 0) {
                        valid++;
                    }
                }
                expect(valid == 4, "CE offers four starting systems");
            }
        }
    }

    /*
     * EFFECT test, not a parse test. The parse tests above were green while
     * this seeding silently did nothing, because chär govt ids and the
     * legal map's govt ids used different conventions. Anything that
     * regresses that will fail here.
     */
    {
        nov_u8 blob[NOV_CHAR_SIZE];
        nov_char c;
        static nov_legal lg;
        static nov_legal_map map;
        static nov_govt_table gt;
        int n;

        memset(blob, 0, sizeof(blob));
        put16(blob, 0x0e, 133);    /* Govt1 = raw government id 133 */
        put16(blob, 0x16, 55);     /* Status1 = +55 */
        expect(nov_char_parse(&c, 128, "T", blob, sizeof(blob)) == NOV_OK,
               "template with a government parses");

        memset(&lg, 0, sizeof(lg));
        memset(&map, 0, sizeof(map));
        fixture_govt(&gt, 133, 200);
        /* Three systems: one owned by 133, one by 200, one absent. */
        map.syst[300].govt = 133;
        map.syst[301].govt = 200;
        map.syst[302].govt = -2;

        n = nov_char_apply_legal(&c, &lg, &map, &gt);
        expect(n > 0, "the template actually seeds a legal record");
        expect(nov_legal_get(&lg, 300) == 55,
               "a system owned by the template's government gets +Status");
        expect(nov_legal_get(&lg, 301) == 0,
               "an unrelated government is left alone");

        /* A template with no government seeds nothing at all. */
        memset(blob, 0, sizeof(blob));
        put16(blob, 0x0e, 0);
        (void)nov_char_parse(&c, 128, "T", blob, sizeof(blob));
        memset(&lg, 0, sizeof(lg));
        expect(nov_char_apply_legal(&c, &lg, &map, &gt) == 0,
               "no Govt entries means no seeding");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
