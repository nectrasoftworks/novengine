/*
 * gövt parse + Bible relation rules. Drives shipped nov_govt against the
 * real CE resources when the data dir is present.
 */
#include "nov_govt.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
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

/* Synthesise a govt blob in the Bible field order (all BE i16). */
static void put16(nov_u8 *b, size_t off, int v)
{
    b[off] = (nov_u8)(((unsigned)v >> 8) & 0xffu);
    b[off + 1] = (nov_u8)((unsigned)v & 0xffu);
}

int main(void)
{
    fails = 0;

    /* Field order: MaxOdds at +0x16 is the anchor verified against CE data. */
    {
        nov_u8 blob[0xc0]; /* the CE gövt record size */
        nov_govt g;
        memset(blob, 0, sizeof(blob));
        put16(blob, 0x00, 3);      /* VoiceType */
        put16(blob, 0x02, 0x0011); /* Flags: xenophobic + retreats */
        put16(blob, 0x04, 0x0002); /* Flags2 */
        /*
         * The Bible's prose order is CrimeTol then ScanFine, but the PE
         * loader maps disk +0x06 to the scan fine and +0x08 to the
         * tolerance (004bd3c0 → 00401800 / 0040fd20).
         */
        put16(blob, 0x06, 500);    /* ScanFine */
        put16(blob, 0x08, 6);      /* CrimeTol */
        put16(blob, 0x0a, 1);      /* SmugPenalty */
        put16(blob, 0x0c, 2);      /* DisabPenalty */
        put16(blob, 0x0e, 3);      /* BoardPenalty */
        put16(blob, 0x10, 4);      /* KillPenalty */
        put16(blob, 0x12, 5);      /* ShootPenalty */
        put16(blob, 0x14, -2);     /* InitialRec */
        put16(blob, 0x16, 200);    /* MaxOdds */
        put16(blob, 0x18, 7);      /* Class1 */
        put16(blob, 0x1a, -1);
        put16(blob, 0x1c, -1);
        put16(blob, 0x1e, -1);
        put16(blob, 0x20, 9); /* Ally1 */
        put16(blob, 0x22, -1);
        put16(blob, 0x24, -1);
        put16(blob, 0x26, -1);
        put16(blob, 0x28, 4); /* Enemy1 */
        put16(blob, 0x2a, -1);
        put16(blob, 0x2c, -1);
        put16(blob, 0x2e, -1);
        put16(blob, 0x30, 120);    /* SkillMult (PE 004bd3c0 → govt+0x64) */
        put16(blob, 0x32, 0x4100); /* ScanMask (loader: disk+0x32 → +0x24) */
        put16(blob, 0xae, 9001); /* NewsPic (disk +0xae → PE govt +0x44) */

        expect(nov_govt_parse(&g, 200, "Testland", blob, sizeof(blob)) == NOV_OK,
               "parse synthetic govt");
        expect(g.voice_type == 3, "VoiceType");
        expect(g.flags == 0x0011u, "Flags");
        expect(g.flags2 == 0x0002u, "Flags2");
        expect(g.crime_tol == 6, "CrimeTol");
        expect(g.scan_fine == 500, "ScanFine");
        expect(g.scan_mask == 0x4100u, "ScanMask");
        expect(g.kill_penalty == 4, "KillPenalty");
        expect(g.initial_rec == -2, "InitialRec");
        expect(g.max_odds == 200, "MaxOdds");
        expect(g.class_id[0] == 7 && g.class_id[1] == -1, "Class1-4");
        expect(g.ally[0] == 9, "Ally1");
        expect(g.enemy[0] == 4, "Enemy1");
        expect(g.skill_mult == 120, "SkillMult raw (disk +0x30)");
        expect(nov_govt_speed_mult(&g) > 1.19f &&
                   nov_govt_speed_mult(&g) < 1.21f,
               "SkillMult 120 → speed ×1.2");
        expect(g.news_pic == 9001, "NewsPic at disk +0xae");
        {
            static nov_govt_table nt;

            nov_govt_table_init(&nt);
            nt.g[150] = g;
            nt.g[150].id = 150;
            nt.g[150].loaded = 1;
            expect(nov_govt_news_pict(&nt, 150) == 9001,
                   "the news window uses the government's own PICT");
            nt.g[150].news_pic = 12; /* below 128: ignored */
            expect(nov_govt_news_pict(&nt, 150) == 9000,
                   "a NewsPic under 128 falls back to the generic 9000");
            expect(nov_govt_news_pict(&nt, -1) == 9000,
                   "and an independent stellar always does");
        }
        expect(nov_govt_max_odds_ratio(&g) > 1.99f &&
                   nov_govt_max_odds_ratio(&g) < 2.01f,
               "MaxOdds 200 → ratio 2.0");
        /* Short blob must be rejected, not half-parsed. */
        expect(nov_govt_parse(&g, 200, "x", blob, 8) == NOV_ERR_FORMAT,
               "short govt blob rejected");

        /*
         * A gövt of exactly the 0x34 minimum must not read the field that
         * ends at 0x36. Parse out of an exactly-sized heap block so a
         * sanitizer build catches the overread rather than silently
         * picking up whatever follows.
         */
        {
            unsigned char *tight = (unsigned char *)malloc(0x34);
            if (tight != NULL) {
                memcpy(tight, blob, 0x34);
                expect(nov_govt_parse(&g, 200, "x", tight, 0x34) == NOV_OK,
                       "a minimum-size govt still parses");
                free(tight);
            }
        }
    }

    /* Relations: ally/enemy are matched list-vs-class in either direction. */
    {
        nov_govt_table t;
        nov_govt_table_init(&t);
        /* 128: class 1, allies class 2, enemies class 3 */
        t.g[128].loaded = 1;
        t.g[128].id = 128;
        t.g[128].class_id[0] = 1;
        t.g[128].class_id[1] = -1;
        t.g[128].class_id[2] = -1;
        t.g[128].class_id[3] = -1;
        t.g[128].ally[0] = 2;
        t.g[128].ally[1] = -1;
        t.g[128].ally[2] = -1;
        t.g[128].ally[3] = -1;
        t.g[128].enemy[0] = 3;
        t.g[128].enemy[1] = -1;
        t.g[128].enemy[2] = -1;
        t.g[128].enemy[3] = -1;
        /* 129: class 2 (allied to 128) */
        t.g[129].loaded = 1;
        t.g[129].id = 129;
        t.g[129].class_id[0] = 2;
        t.g[129].class_id[1] = -1;
        t.g[129].class_id[2] = -1;
        t.g[129].class_id[3] = -1;
        t.g[129].ally[0] = -1;
        t.g[129].ally[1] = -1;
        t.g[129].ally[2] = -1;
        t.g[129].ally[3] = -1;
        t.g[129].enemy[0] = -1;
        t.g[129].enemy[1] = -1;
        t.g[129].enemy[2] = -1;
        t.g[129].enemy[3] = -1;
        /* 130: class 3 (enemy of 128) */
        t.g[130].loaded = 1;
        t.g[130].id = 130;
        t.g[130].class_id[0] = 3;
        t.g[130].class_id[1] = -1;
        t.g[130].class_id[2] = -1;
        t.g[130].class_id[3] = -1;
        t.g[130].ally[0] = -1;
        t.g[130].ally[1] = -1;
        t.g[130].ally[2] = -1;
        t.g[130].ally[3] = -1;
        t.g[130].enemy[0] = -1;
        t.g[130].enemy[1] = -1;
        t.g[130].enemy[2] = -1;
        t.g[130].enemy[3] = -1;
        /* 131: xenophobe, class 9, no allies */
        t.g[131].loaded = 1;
        t.g[131].id = 131;
        t.g[131].flags = NOV_GOVT_XENOPHOBIC;
        t.g[131].class_id[0] = 9;
        t.g[131].class_id[1] = -1;
        t.g[131].class_id[2] = -1;
        t.g[131].class_id[3] = -1;
        t.g[131].ally[0] = -1;
        t.g[131].ally[1] = -1;
        t.g[131].ally[2] = -1;
        t.g[131].ally[3] = -1;
        t.g[131].enemy[0] = -1;
        t.g[131].enemy[1] = -1;
        t.g[131].enemy[2] = -1;
        t.g[131].enemy[3] = -1;

        expect(nov_govt_allied(&t, 128, 128) == 1, "same govt is allied");
        expect(nov_govt_allied(&t, 128, 129) == 1, "ally list matches class");
        expect(nov_govt_allied(&t, 129, 128) == 1, "ally relation symmetric");
        expect(nov_govt_enemy(&t, 128, 130) == 1, "enemy list matches class");
        expect(nov_govt_enemy(&t, 130, 128) == 1, "enemy relation symmetric");
        expect(nov_govt_allied(&t, 128, 130) == 0, "enemies are not allies");
        expect(nov_govt_enemy(&t, 128, 129) == 0, "allies are not enemies");
        expect(nov_govt_enemy(&t, 131, 128) == 1, "xenophobe hates non-allies");
        expect(nov_govt_enemy(&t, 131, 131) == 0, "xenophobe tolerates itself");
        /* Independent (-1) is neither friend nor foe. */
        expect(nov_govt_allied(&t, -1, 128) == 0, "independent not allied");
        expect(nov_govt_enemy(&t, -1, 128) == 0, "independent not enemy");
        expect(nov_govt_get(&t, 200) == NULL, "absent govt id → NULL");

        /*
         * Flags 0x0800 takes a government out of the relation graph, in
         * both directions and whichever side carries it (PE FUN_0046bc90
         * and FUN_0046bdf0 test it before reading any class list).
         */
        t.g[129].flags |= NOV_GOVT_NO_RECORD;
        expect(nov_govt_allied(&t, 128, 129) == 0, "no-record breaks ally");
        expect(nov_govt_allied(&t, 129, 128) == 0, "…in either direction");
        expect(nov_govt_allied(&t, 129, 129) == 1, "…but still self-allied");
        t.g[129].flags &= (nov_u16)~NOV_GOVT_NO_RECORD;

        t.g[130].flags |= NOV_GOVT_NO_RECORD;
        expect(nov_govt_enemy(&t, 128, 130) == 0, "no-record breaks enemy");
        expect(nov_govt_enemy(&t, 130, 128) == 0, "…in either direction");
        /* And it outranks xenophobia, which the PE tests further down. */
        expect(nov_govt_enemy(&t, 131, 130) == 0, "no-record beats xenophobe");
        t.g[130].flags &= (nov_u16)~NOV_GOVT_NO_RECORD;
    }

    /* Player hostility: CrimeTol vs legal record, flag overrides. */
    {
        nov_govt g;
        memset(&g, 0, sizeof(g));
        g.loaded = 1;
        g.crime_tol = 5;
        expect(nov_govt_hostile_to_player(&g, 0) == 0, "clean record is safe");
        expect(nov_govt_hostile_to_player(&g, -3) == 0,
               "minor record under CrimeTol tolerated");
        expect(nov_govt_hostile_to_player(&g, -6) == 1,
               "record past CrimeTol draws fire");
        g.flags = NOV_GOVT_ALWAYS_ATTACK;
        expect(nov_govt_hostile_to_player(&g, 100) == 1, "always-attack flag");
        g.flags = NOV_GOVT_ALWAYS_ATTACK | NOV_GOVT_NEVER_ATTACK;
        expect(nov_govt_hostile_to_player(&g, -100) == 0,
               "never-attack outranks always-attack");
    }

    /* Real CE data: Federation must parse with the documented values. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            static nov_govt_table t;
            const nov_govt *fed;
            expect(nov_govt_table_load(&t, &store) == NOV_OK,
                   "load govt table from CE data");
            expect(t.count > 8, "CE data has many govts");
            fed = nov_govt_get(&t, 128);
            expect(fed != NULL, "govt 128 present");
            if (fed != NULL) {
                expect(strstr(fed->name, "Federation") != NULL,
                       "govt 128 is the Federation");
                expect(fed->max_odds == 200, "Federation MaxOdds 200");
                expect(fed->class_id[0] == 1, "Federation Class1 = 1");
                expect((fed->flags & NOV_GOVT_RETREATS) != 0u,
                       "Federation warships retreat");
                expect(nov_govt_max_odds_ratio(fed) > 1.9f,
                       "Federation tolerates 2:1 odds");
            }
            nov_store_free(&store);
        }
    } else {
        printf("(skip CE data checks: EV Nova/Nova Files absent)\n");
    }

    printf("\nnov_test_govt: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
