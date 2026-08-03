/*
 * ränk: record layout, the activate/deactivate sweeps, crime revocation,
 * PriceMod stacking, AdjustPrice and salary. See docs/re/ranks.md.
 * PE loader 004c60f7, sweeps 00427e37/00427eac/00427f89/00427ff8,
 * crime 004670e9/004670f0, price 00491f30 + AdjustPrice 0049d640,
 * salary 00466d64.
 */
#include "nov_govt.h"
#include "nov_legal.h"
#include "nov_rank.h"
#include "nov_store.h"
#include "nov_strl.h"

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

static void put32(nov_u8 *b, size_t off, long v)
{
    unsigned long u = (unsigned long)v;

    b[off] = (nov_u8)(u >> 24);
    b[off + 1] = (nov_u8)(u >> 16);
    b[off + 2] = (nov_u8)(u >> 8);
    b[off + 3] = (nov_u8)u;
}

/* Build a rank in the table without needing a store. */
static void add_rank(nov_rank_table *t,
                     nov_i16 id,
                     nov_i16 govt,
                     nov_i16 weight,
                     nov_u16 flags,
                     nov_i16 price_mod,
                     nov_i32 salary,
                     nov_i32 cap)
{
    int s = id - NOV_RANK_FIRST_ID;

    memset(&t->rank[s], 0, sizeof(t->rank[s]));
    t->rank[s].id = id;
    t->rank[s].govt = govt;
    t->rank[s].weight = weight;
    t->rank[s].flags = flags;
    t->rank[s].price_mod = price_mod;
    t->rank[s].salary = salary;
    t->rank[s].salary_cap = cap;
    t->loaded[s] = 1;
    t->count++;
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
    /* Record layout — the PE's order, not the Bible's. */
    {
        nov_u8 b[NOV_RANK_SIZE];
        nov_rank r;

        memset(b, 0, sizeof(b));
        put16(b, 0x00, 40);        /* Weight */
        put16(b, 0x02, 133);       /* AffilGovt, raw 128-based */
        put16(b, 0x04, 85);        /* PriceMod */
        put32(b, 0x06, 350);       /* Salary */
        put32(b, 0x0a, 350000);    /* SalaryCap */
        put32(b, 0x0e, 0x00000003);
        put32(b, 0x12, 0x00000100);
        put16(b, 0x16, NOV_RANK_F_PERMANENT | NOV_RANK_F_FREE_REPAIR);
        memcpy(b + 0x18, "Captain", 7);
        memcpy(b + 0x58, "capt", 4);

        expect(nov_rank_parse(&r, 144, "Militia Captain;notes", b,
                              sizeof(b)) == NOV_OK,
               "ränk record parses");
        expect(r.weight == 40, "Weight at 0x00");
        expect(r.govt == 133, "AffilGovt stays raw 128-based");
        expect(r.price_mod == 85, "PriceMod at 0x04, not where the Bible says");
        expect(r.salary == 350 && r.salary_cap == 350000,
               "Salary and SalaryCap are i32 at 0x06/0x0a");
        expect(r.contribute_lo == 3u && r.contribute_hi == 0x100u,
               "Contribute at 0x0e/0x12");
        expect(r.flags == (NOV_RANK_F_PERMANENT | NOV_RANK_F_FREE_REPAIR),
               "Flags at 0x16");
        expect(strcmp(r.conv_name, "Captain") == 0, "ConvName at 0x18");
        expect(strcmp(r.short_name, "capt") == 0, "ShortName at 0x58");
        expect(strcmp(r.name, "Militia Captain") == 0,
               "the ';' comment is stripped from the resource name");

        /* PE rewrites PriceMod < 1 to 100, so 0 means "unchanged". */
        put16(b, 0x04, 0);
        (void)nov_rank_parse(&r, 144, "x", b, sizeof(b));
        expect(r.price_mod == 100, "PriceMod 0 means unchanged, not free");
        put16(b, 0x04, (int)0xff9c); /* -100 */
        (void)nov_rank_parse(&r, 144, "x", b, sizeof(b));
        expect(r.price_mod == 100, "a negative PriceMod is unchanged too");

        /* A govt below 128 means "unaffiliated". */
        put16(b, 0x02, 3);
        (void)nov_rank_parse(&r, 144, "x", b, sizeof(b));
        expect(r.govt == -1, "AffilGovt below 128 reads as none");

        expect(nov_rank_parse(&r, 144, "x", b, 0x40) == NOV_ERR_FORMAT,
               "short ränk blob rejected");
    }

    /* Activation sweeps. */
    {
        nov_rank_table t;

        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, 0, 100, 0, 0);
        add_rank(&t, 129, 5, 20, NOV_RANK_F_DEACT_SAME_ON, 100, 0, 0);
        add_rank(&t, 130, 6, 10, 0, 100, 0, 0); /* other government */

        nov_rank_activate(&t, 128);
        nov_rank_activate(&t, 130);
        expect(nov_rank_is_active(&t, 128) && nov_rank_is_active(&t, 130),
               "two ranks granted");
        nov_rank_activate(&t, 129);
        expect(!nov_rank_is_active(&t, 128),
               "0x0001 clears same-government ranks on activate");
        expect(nov_rank_is_active(&t, 130),
               "a different government is untouched");
        expect(nov_rank_is_active(&t, 129), "and the new rank stays");
    }

    /* 0x0010 only clears LOWER-weighted ranks. */
    {
        nov_rank_table t;

        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 5, 0, 100, 0, 0);  /* lower */
        add_rank(&t, 129, 5, 50, 0, 100, 0, 0); /* higher */
        add_rank(&t, 130, 5, 20, NOV_RANK_F_DEACT_LOWER_ON, 100, 0, 0);
        nov_rank_activate(&t, 128);
        nov_rank_activate(&t, 129);
        nov_rank_activate(&t, 130);
        expect(!nov_rank_is_active(&t, 128), "a lower-weighted rank is cleared");
        expect(nov_rank_is_active(&t, 129),
               "a higher-weighted rank survives");
    }

    /* 0x0008 is exempt from the sweeps, but an explicit revoke still works. */
    {
        nov_rank_table t;

        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, NOV_RANK_F_PERMANENT, 100, 0, 0);
        add_rank(&t, 129, 5, 20, NOV_RANK_F_DEACT_SAME_ON, 100, 0, 0);
        nov_rank_activate(&t, 128);
        nov_rank_activate(&t, 129);
        expect(nov_rank_is_active(&t, 128),
               "a permanent rank survives the sweep");
        nov_rank_deactivate(&t, 128);
        expect(!nov_rank_is_active(&t, 128),
               "but an explicit revoke still removes it");
    }

    /* Crime revocation. */
    {
        nov_rank_table t;

        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, NOV_RANK_F_REVOKE_ANY_CRIME, 100, 0, 0);
        add_rank(&t, 129, 5, 10, NOV_RANK_F_REVOKE_AFFIL, 100, 0, 0);
        add_rank(&t, 130, 5, 10, 0, 100, 0, 0);

        nov_rank_activate(&t, 128);
        nov_rank_activate(&t, 129);
        nov_rank_activate(&t, 130);
        /* A mission-flagged crime never revokes. */
        nov_rank_on_crime(&t, NOV_CRIME_KILL, 1, 0);
        expect(nov_rank_is_active(&t, 128) && nov_rank_is_active(&t, 129),
               "a crime committed on a mission revokes nothing");
        /* Nor does one against a government that keeps no record. */
        nov_rank_on_crime(&t, NOV_CRIME_KILL, 0, 1);
        expect(nov_rank_is_active(&t, 128),
               "a government with no legal record revokes nothing");

        nov_rank_on_crime(&t, 0, 0, 0); /* a lesser crime */
        expect(!nov_rank_is_active(&t, 128),
               "0x0040 is revoked by any crime");
        expect(nov_rank_is_active(&t, 129),
               "0x0004 ignores crimes other than disable and destroy");
        nov_rank_on_crime(&t, NOV_CRIME_DISABLE, 0, 0);
        expect(!nov_rank_is_active(&t, 129),
               "0x0004 is revoked by disabling a ship");
        expect(nov_rank_is_active(&t, 130),
               "a rank with neither flag is never revoked by crime");
    }

    /* PriceMod stacks multiplicatively over matching ranks. */
    {
        nov_rank_table t;
        static nov_govt_table g;
        float m;

        memset(&g, 0, sizeof(g));
        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, 0, 50, 0, 0);
        add_rank(&t, 129, 5, 10, 0, 50, 0, 0);
        add_rank(&t, 130, 9, 10, 0, 10, 0, 0); /* different government */

        m = nov_rank_price_mult(&t, &g, 5);
        expect(m == 1.0f, "an inactive rank does not change prices");
        nov_rank_activate(&t, 128);
        m = nov_rank_price_mult(&t, &g, 5);
        expect(m > 0.49f && m < 0.51f, "one 50% rank halves prices");
        nov_rank_activate(&t, 129);
        m = nov_rank_price_mult(&t, &g, 5);
        expect(m > 0.24f && m < 0.26f, "two 50% ranks stack to 25%");
        nov_rank_activate(&t, 130);
        m = nov_rank_price_mult(&t, &g, 5);
        expect(m > 0.24f && m < 0.26f,
               "a rank of an unrelated government does not apply");
        expect(nov_rank_price_mult(&t, &g, -1) == 1.0f,
               "an unowned stellar has no rank discount");
    }

    /* AdjustPrice: tech discount, then the multiplier, then quantisation. */
    {
        expect(nov_rank_adjust_price(0, 0.5f, 0, 0) == 0,
               "a free item stays free");
        expect(nov_rank_adjust_price(1000, 1.0f, 3, 3) == 1000,
               "equal tech levels are no discount");
        /* tech 1 item at a tech 4 port: 100 - 3*3 = 91%. */
        expect(nov_rank_adjust_price(1000, 1.0f, 1, 4) == 910,
               "low-tech goods are 3% cheaper per tech level");
        expect(nov_rank_adjust_price(99, 1.0f, 1, 4) == 99,
               "the tech discount needs a price above 99");
        expect(nov_rank_adjust_price(1000, 1.0f, 7, 9) == 1000,
               "tech 6 and above is exempt");
        /*
         * The PE truncates after each multiply (double 0.01, 53-bit
         * intermediates) where a round would land a rung higher: 1082
         * at 97% is 1049.53…, truncated 1049, bucketed 1040 — a round
         * gave 1050.
         */
        expect(nov_rank_adjust_price(1082, 1.0f, 4, 5) == 1040,
               "the discount truncates before the bucket");
        /*
         * Once the product passes 2^24 a single-precision chain rounds
         * it up across the integer the PE truncates to: 185567 at 97%
         * is 179999.99…, truncated 179999, bucketed 179000.
         */
        expect(nov_rank_adjust_price(185567, 1.0f, 4, 5) == 179000,
               "the truncation is done in double, not float");
        /* Quantisation bands. */
        expect(nov_rank_adjust_price(1234, 1.0f, 0, 0) == 1230,
               "prices above 100 round down to 10s");
        expect(nov_rank_adjust_price(12345, 1.0f, 0, 0) == 12300,
               "prices above 10000 round down to 100s");
        expect(nov_rank_adjust_price(123456, 1.0f, 0, 0) == 123000,
               "prices above 100000 round down to 1000s");
        expect(nov_rank_adjust_price(10, 0.001f, 0, 0) == 1,
               "a price never drops below 1 credit");
    }

    /* Salary is per game day, capped on credits BEFORE payment. */
    {
        nov_rank_table t;

        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, 0, 100, 350, 350000);
        nov_rank_activate(&t, 128);
        expect(nov_rank_daily_salary(&t, 0) == 350, "salary is credited");
        expect(nov_rank_daily_salary(&t, 349999) == 350,
               "the cap test is a strict < on credits before payment");
        expect(nov_rank_daily_salary(&t, 350000) == 0,
               "at the cap the salary stops");

        /* An uncapped, negative salary is a standing fee. */
        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, 0, 100, -100, 0);
        nov_rank_activate(&t, 128);
        expect(nov_rank_daily_salary(&t, 5000) == -100,
               "a negative salary is charged");
        expect(nov_rank_daily_salary(&t, 50) == -50,
               "and it cannot take credits below zero");
    }

    /* Real CE data. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        static nov_rank_table t;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            int n = nov_rank_table_load(&t, &st);
            int i;
            int with_price = 0;
            int bad = 0;

            expect(n > 0, "CE ships ränk resources");
            for (i = 0; i < NOV_RANK_MAX; i++) {
                if (!t.loaded[i]) {
                    continue;
                }
                /* Every PriceMod must be a sane percentage after the fixup. */
                if (t.rank[i].price_mod < 1 || t.rank[i].price_mod > 1000) {
                    bad++;
                }
                if (t.rank[i].price_mod != 100) {
                    with_price++;
                }
                /* Salary and cap only decode sanely under the PE's order. */
                if (t.rank[i].salary < -100000 ||
                    t.rank[i].salary > 100000) {
                    bad++;
                }
            }
            expect(bad == 0,
                   "every CE ränk decodes to sane PriceMod and Salary");
            expect(with_price > 0, "some CE ranks really do change prices");
        }
    }

    /*
     * EFFECT test through the real parser. The layout tests above used
     * add_rank, which sidestepped nov_rank_parse — so they stayed green
     * while the parser rebased AffilGovt and every PriceMod silently did
     * nothing. Going through the parser is the point of this block.
     */
    {
        nov_u8 b[NOV_RANK_SIZE];
        static nov_rank_table t;
        static nov_govt_table gt;
        float m;

        memset(b, 0, sizeof(b));
        put16(b, 0x02, 133);  /* AffilGovt, raw */
        put16(b, 0x04, 50);   /* PriceMod 50% */
        put16(b, 0x16, 0);

        nov_rank_table_init(&t);
        fixture_govt(&gt, 133, 200);

        expect(nov_rank_parse(&t.rank[0], 128, "R", b, sizeof(b)) == NOV_OK,
               "rank parses through the real parser");
        t.loaded[0] = 1;
        nov_rank_activate(&t, 128);

        m = nov_rank_price_mult(&t, &gt, 133);
        expect(m > 0.49f && m < 0.51f,
               "a parsed rank really does halve prices at its government");
        m = nov_rank_price_mult(&t, &gt, 200);
        expect(m == 1.0f, "and leaves an unrelated government alone");

        expect(nov_rank_adjust_price(1000, nov_rank_price_mult(&t, &gt, 133),
                                     0, 0) == 500,
               "and the shelf price actually changes");
    }

    /* nov_rank_grants: the 0x0100..0x0800 privilege queries. */
    {
        nov_rank_table t;
        nov_govt_table gt;

        nov_rank_table_init(&t);
        fixture_govt(&gt, 133, 134);
        /* 134 allied with 133 through a shared class/ally entry. */
        gt.g[134].ally[0] = 133;
        add_rank(&t, 144, 133, 40, NOV_RANK_F_NO_AUTO_ATTACK, 100, 0, 0);
        t.active[144 - NOV_RANK_FIRST_ID] = 1;

        expect(nov_rank_grants(&t, &gt, 133, NOV_RANK_F_NO_AUTO_ATTACK) == 1,
               "an active rank grants its flag at its own government");
        expect(nov_rank_grants(&t, &gt, 134, NOV_RANK_F_NO_AUTO_ATTACK) == 1,
               "and PE spreads the grant to allied governments");
        expect(nov_rank_grants(&t, &gt, 200, NOV_RANK_F_NO_AUTO_ATTACK) == 0,
               "but not to an unrelated one");
        expect(nov_rank_grants(&t, &gt, 133, NOV_RANK_F_FREE_REPAIR) == 0,
               "and only for flags the rank actually has");
        t.active[144 - NOV_RANK_FIRST_ID] = 0;
        expect(nov_rank_grants(&t, &gt, 133, NOV_RANK_F_NO_AUTO_ATTACK) == 0,
               "an inactive rank grants nothing");
    }

    /*
     * Resource-name comment stripping (PE FUN_004cd230). The scan runs
     * backwards, which is not the same as cutting at the first ';'.
     */
    {
        char buf[64];

        strcpy(buf, "Federation Naval Rank; internal note");
        nov_strl_strip_comment(buf);
        expect(strcmp(buf, "Federation Naval Rank") == 0,
               "a trailing comment goes");

        strcpy(buf, "Rank    ; note");
        nov_strl_strip_comment(buf);
        expect(strcmp(buf, "Rank") == 0,
               "and the spaces before it go with it");

        /* Backwards: only the LAST comment is removed. */
        strcpy(buf, "Alpha; Beta; note");
        nov_strl_strip_comment(buf);
        expect(strcmp(buf, "Alpha; Beta") == 0,
               "an earlier semicolon survives — the scan runs backwards");

        strcpy(buf, "No comment here");
        nov_strl_strip_comment(buf);
        expect(strcmp(buf, "No comment here") == 0,
               "a name without one is untouched");

        strcpy(buf, "; all comment");
        nov_strl_strip_comment(buf);
        expect(buf[0] == '\0', "a name that is only a comment goes empty");

        strcpy(buf, "");
        nov_strl_strip_comment(buf);
        expect(buf[0] == '\0', "an empty name stays empty");
        nov_strl_strip_comment(NULL);
        expect(1, "NULL is safe");
    }

    /* Pascal to C, in place (PE FUN_0046d250). */
    {
        unsigned char p[16];

        memcpy(p, "\x05Hello", 7);
        nov_strl_pascal_to_c(p);
        expect(strcmp((char *)p, "Hello") == 0, "a Pascal string converts");

        p[0] = 0;
        nov_strl_pascal_to_c(p);
        expect(p[0] == '\0', "a zero-length one becomes empty");

        /*
         * Long enough to cross the PE's eight-byte unrolled run. The
         * length byte is spelled as its own literal: "\x0cabc" would be
         * read as the single hex escape 0xCABC, since C hex escapes are
         * greedy and 'a' through 'f' are hex digits.
         */
        memcpy(p, "\x0c" "abcdefghijkl", 14);
        nov_strl_pascal_to_c(p);
        expect(strcmp((char *)p, "abcdefghijkl") == 0,
               "and one past the unrolled run converts whole");
    }

    /* The honors list (PE FUN_0049c050 via ranks.md section 6). */
    {
        nov_rank_table t;
        char b[256];
        const char *extra[2] = { "Cunjo Hunter", NULL };

        nov_rank_table_init(&t);
        add_rank(&t, 128, 5, 10, 0, 100, 0, 0);
        snprintf(t.rank[0].name, sizeof(t.rank[0].name), "Lieutenant");
        add_rank(&t, 129, 5, 50, 0, 100, 0, 0);
        snprintf(t.rank[1].name, sizeof(t.rank[1].name), "Captain");
        add_rank(&t, 130, 5, 20, 0, 100, 0, 0);
        snprintf(t.rank[2].name, sizeof(t.rank[2].name), "Warrior");

        expect(nov_rank_honors_text(&t, NULL, 0, b, sizeof(b)) == 0 &&
                   b[0] == '\0',
               "no active ranks means an empty list, so no header");

        nov_rank_activate(&t, 128);
        expect(nov_rank_honors_text(&t, NULL, 0, b, sizeof(b)) == 1 &&
                   strcmp(b, "Lieutenant") == 0,
               "one rank stands alone");

        nov_rank_activate(&t, 129);
        expect(nov_rank_honors_text(&t, NULL, 0, b, sizeof(b)) == 2,
               "two ranks");
        expect(strcmp(b, "Captain, and Lieutenant") == 0,
               "descending Weight, and the PE's comma before the and");

        nov_rank_activate(&t, 130);
        (void)nov_rank_honors_text(&t, NULL, 0, b, sizeof(b));
        expect(strcmp(b, "Captain, Warrior, and Lieutenant") == 0,
               "three ranks read as an Oxford list");

        (void)nov_rank_honors_text(&t, extra, 1, b, sizeof(b));
        expect(strcmp(b, "Captain, Warrior, Lieutenant, and Cunjo Hunter") ==
                   0,
               "honor outfits append after every rank");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
