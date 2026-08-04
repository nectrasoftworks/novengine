/*
 * öops — planetary disasters (PE table DAT_0059149c, daily tick
 * FUN_00424f90, price override in the trade center 0048c730).
 */
#include "nov_news.h"
#include "nov_oops.h"
#include "nov_rnd.h"
#include "nov_save.h"
#include "nov_store.h"
#include "nov_trade.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (cond) {
        printf("ok: %s\n", msg);
    } else {
        fprintf(stderr, "FAIL %s\n", msg);
        fails++;
    }
}

/* Pinned RNG: returns whatever the test arms it with. */
static int rnd_value;

/* Fixture stellar-name resolver for the news line. */
static const char *fixture_spob_name(void *user, nov_i16 spob_id)
{
    (void)user;
    return spob_id == 200 ? "Testholm" : NULL;
}

static int rnd_fixed(int n)
{
    (void)n;
    return rnd_value;
}

int main(void)
{
    fails = 0;

    /* Parse a synthetic record with the CE layout. */
    {
        nov_u8 blob[0x11a];
        nov_oops d;

        memset(blob, 0, sizeof(blob));
        blob[0] = 0x00;
        blob[1] = 0x89; /* Stellar 137 */
        blob[3] = 2;    /* Commodity: medical */
        blob[4] = 0xff;
        blob[5] = 0xf1; /* PriceDelta -15 */
        blob[7] = 30;   /* Duration */
        blob[9] = 35;   /* Freq */
        memcpy(blob + 10, "!b80", 4);
        expect(nov_oops_parse(&d, 128, "A minor drought", blob,
                              sizeof(blob)) == NOV_OK,
               "parse synthetic öops");
        expect(d.stellar == 137 && d.commodity == 2 && d.price_delta == -15 &&
                   d.duration == 30 && d.freq == 35,
               "scalar fields at 0/2/4/6/8");
        expect(strcmp(d.activate_on, "!b80") == 0, "ActivateOn at +0xa");
        expect(strcmp(d.name, "A minor drought") == 0, "name kept");
        expect(nov_oops_parse(&d, 128, NULL, blob, 4) == NOV_ERR_FORMAT,
               "truncated record rejected");
    }

    /* The daily roll: activation, countdown, expiry, re-eligibility. */
    {
        nov_oops_table t;
        nov_bits bits;

        nov_oops_table_init(&t);
        t.loaded[0] = 1;
        t.def[0].id = 128;
        t.def[0].stellar = 137;
        t.def[0].commodity = 0;
        t.def[0].price_delta = 15;
        t.def[0].duration = 2;
        t.def[0].freq = 35;
        t.count = 1;
        nov_bits_clear_all(&bits);
        nov_rnd_set(rnd_fixed);

        /* rnd(100)+1 <= Freq activates: 34+1 <= 35 passes. */
        rnd_value = 35; /* 35+1 > 35: no */
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == -1, "roll over Freq stays idle");
        rnd_value = 34;
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].active_spob == 137 && t.st[0].days_left == 2,
               "roll at Freq activates for Duration days");
        expect(nov_oops_active_at(&t, 137, 0) != NULL,
               "active at its stellar and commodity");
        expect(nov_oops_active_at(&t, 137, 1) == NULL,
               "other commodities unaffected");
        expect(nov_oops_active_at(&t, 138, 0) == NULL,
               "other stellars unaffected");

        /* Countdown: 2 → 1 → 0 (expired), no re-roll on count days. */
        rnd_value = 99;
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == 1 &&
                   nov_oops_active_at(&t, 137, 0) != NULL,
               "day one: still running");
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == 0 &&
                   nov_oops_active_at(&t, 137, 0) == NULL,
               "day two: expired");
        rnd_value = 0;
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == 2, "expired record can start again");

        /* ActivateOn gates the roll. */
        nov_oops_table_init(&t);
        t.loaded[0] = 1;
        t.def[0].stellar = 137;
        t.def[0].duration = 5;
        t.def[0].freq = 100;
        snprintf(t.def[0].activate_on, sizeof(t.def[0].activate_on), "b7");
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == -1, "ActivateOn false blocks the start");
        nov_bits_set(&bits, 7);
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == 5, "ActivateOn true lets it start");

        /* Stellar -2 (news-only) never self-activates. */
        nov_oops_table_init(&t);
        t.loaded[0] = 1;
        t.def[0].stellar = -2;
        t.def[0].duration = 5;
        t.def[0].freq = 100;
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == -1, "Stellar -2 stays idle");

        /* Stellar -1 without a picker stays idle; with one, activates. */
        t.def[0].stellar = -1;
        nov_oops_day(&t, &bits, NULL, NULL);
        expect(t.st[0].days_left == -1, "Stellar -1 without a picker idles");
        nov_rnd_set(NULL);
    }

    /* Price override: base + delta, floored at five, level spread gone. */
    {
        nov_oops_table t;

        nov_oops_table_init(&t);
        t.loaded[3] = 1;
        t.def[3].stellar = 200;
        t.def[3].commodity = NOV_CARGO_FOOD;
        t.def[3].price_delta = -15;
        t.st[3].active_spob = 200;
        t.st[3].days_left = 4;

        expect(nov_oops_price_override(&t, 200, NOV_CARGO_FOOD, 60) ==
                   75 - 15,
               "disaster prices food at base - 15");
        expect(nov_oops_price_override(&t, 200, NOV_CARGO_METAL, 160) == 160,
               "other commodities keep the level price");
        expect(nov_oops_price_override(&t, 201, NOV_CARGO_FOOD, 60) == 60,
               "other stellars keep the level price");
        /*
         * No untraded early-out: the PE overrides a running disaster's
         * commodity whether or not this stellar trades it, so a zero
         * price gets the disaster figure too.
         */
        expect(nov_oops_price_override(&t, 200, NOV_CARGO_FOOD, 0) ==
                   75 - 15,
               "a disaster prices even an untraded commodity");
        t.def[3].price_delta = -74;
        expect(nov_oops_price_override(&t, 200, NOV_CARGO_FOOD, 60) == 5,
               "the five-credit floor holds");
    }

    /* Save round-trip: the v7 tail carries the running disasters. */
    {
        nov_oops_table t;
        nov_save_blob blob;

        nov_oops_table_init(&t);
        t.loaded[2] = 1;
        t.st[2].active_spob = 300;
        t.st[2].days_left = 12;
        t.loaded[5] = 1; /* loaded but idle: not written */
        memset(&blob, 0, sizeof(blob));
        nov_save_pack_oops(&blob, &t);
        expect(blob.oops_count == 1 && blob.oops_slot[0] == 2 &&
                   blob.oops_spob[0] == 300 && blob.oops_days[0] == 12,
               "pack keeps only running disasters");

        t.st[2].active_spob = -1;
        t.st[2].days_left = -1;
        nov_save_unpack_oops(&blob, &t);
        expect(t.st[2].active_spob == 300 && t.st[2].days_left == 12,
               "unpack restores the disaster");
        expect(t.st[5].days_left == -1, "idle slots stay idle");

        /* File round-trip through the NOVP container. */
        {
            char path_buf[512];
            const char *scratch = getenv("SCRATCH");
            const char *path = "test-oops.npil";
            nov_save_blob rd;

            if (scratch != NULL && scratch[0] != '\0') {
                snprintf(path_buf, sizeof(path_buf), "%s/test-oops.npil",
                         scratch);
                path = path_buf;
            }

            expect(nov_save_write(path, &blob) == NOV_OK, "write v7 save");
            memset(&rd, 0, sizeof(rd));
            expect(nov_save_read(path, &rd) == NOV_OK, "read v7 save");
            expect(rd.oops_count == 1 && rd.oops_slot[0] == 2 &&
                       rd.oops_spob[0] == 300 && rd.oops_days[0] == 12,
                   "v7 tail round-trips");
            remove(path);
        }
    }

    /* CE data: all 19 stock disasters parse with sane fields. */
    {
        static nov_store store;

        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            nov_oops_table t;
            int n = nov_oops_table_load(&t, &store);
            int i;
            int sane = 1;

            expect(n == 19, "CE data has 19 öops");
            for (i = 0; i < NOV_OOPS_MAX; i++) {
                if (!t.loaded[i]) {
                    continue;
                }
                if (t.def[i].stellar < 128 || t.def[i].commodity < 0 ||
                    t.def[i].commodity > 5 || t.def[i].duration < 1 ||
                    t.def[i].freq < 1 || t.def[i].freq > 100) {
                    sane = 0;
                }
            }
            expect(sane, "every stock record is a real disaster");
            nov_store_free(&store);
        } else {
            printf("skip: CE data for öops load\n");
        }
    }

    /*
     * The news composer (PE 0047d600): a crön line outranks the öops
     * story, the story needs a stellar and two days left, and a quiet
     * day falls back to the STR# 8101 / 2002 [191] pair.
     */
    {
        static nov_store store;

        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            nov_oops_table t;
            nov_cron_table ct;
            char head[128];
            char text[512];

            nov_oops_table_init(&t);
            memset(&ct, 0, sizeof(ct));
            expect(nov_news_header(head, sizeof(head), &store) == 0 &&
                       head[0] != '\0',
                   "the headline loads");
            expect(nov_news_compose(text, sizeof(text), &store, &t, &ct,
                                    NULL, 200, -1, NULL, NULL) == 0 &&
                       text[0] != '\0',
                   "a quiet day still prints something");

            /* An active local disaster makes the story. */
            t.loaded[0] = 1;
            t.def[0].stellar = 200;
            t.def[0].commodity = 0;
            t.def[0].price_delta = 15;
            snprintf(t.def[0].name, sizeof(t.def[0].name),
                     "A minor drought");
            t.st[0].active_spob = 200;
            t.st[0].days_left = 5;
            expect(nov_news_compose(text, sizeof(text), &store, &t, &ct,
                                    NULL, 200, -1, fixture_spob_name,
                                    NULL) == 0 &&
                       strstr(text, "A minor drought") != NULL &&
                       strstr(text, "Testholm") != NULL,
                   "the disaster story names the disaster and the stellar");

            /* One day left is yesterday's news. */
            t.st[0].days_left = 1;
            expect(nov_news_compose(text, sizeof(text), &store, &t, &ct,
                                    NULL, 200, -1, fixture_spob_name,
                                    NULL) == 0 &&
                       strstr(text, "A minor drought") == NULL,
                   "a disaster on its last day is not news");

            nov_store_free(&store);
        } else {
            printf("skip: CE data for the news composer\n");
        }
    }

    if (fails == 0) {
        printf("nov_test_oops: ALL PASS\n");
        return 0;
    }
    printf("nov_test_oops: %d FAILED\n", fails);
    return 1;
}
