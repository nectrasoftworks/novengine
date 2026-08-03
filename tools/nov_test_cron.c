/* crön — timed universe events (PE loader block in FUN_004bd3c0). */
#include "nov_cron.h"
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

static int rnd_always(void) { return 0; }   /* every roll succeeds */
static int rnd_never(void) { return 99; }   /* every roll below 100 fails */

/* One cron in slot 0 of an otherwise empty table. */
static void one(nov_cron_table *t, const nov_cron *c)
{
    memset(t, 0, sizeof(*t));
    t->def[0] = *c;
    t->loaded[0] = 1;
    t->count = 1;
}

int main(void)
{
    /* Date windows: 0 and -1 are wildcards on each component. */
    {
        nov_cron c;

        memset(&c, 0, sizeof(c));
        c.first_year = 1180;
        c.last_year = 1185;
        c.first_day = -1;
        c.last_day = -1;
        c.first_month = -1;
        c.last_month = -1;
        expect(nov_cron_date_ok(&c, 5, 3, 1182), "inside the year window");
        expect(!nov_cron_date_ok(&c, 5, 3, 1179), "before it");
        expect(!nov_cron_date_ok(&c, 5, 3, 1186), "after it");
        expect(nov_cron_date_ok(&c, 5, 3, 1180), "the first year counts");
        expect(nov_cron_date_ok(&c, 5, 3, 1185), "and so does the last");

        /* Month-only window recurs every year. */
        memset(&c, 0, sizeof(c));
        c.first_month = 6;
        c.last_month = 8;
        expect(nov_cron_date_ok(&c, 1, 7, 1177), "a month-only window matches");
        expect(nov_cron_date_ok(&c, 1, 7, 3000), "in any year at all");
        expect(!nov_cron_date_ok(&c, 1, 9, 1177), "but not outside it");

        /*
         * Month and day fold into one ordered value when both are set.
         * Crön 156, the Auroran Drop Bear Mating Season, runs (1, 9) to
         * (30, 12): the end test is 12*32 + 30 = 414, so the 31st of
         * October (10*32 + 31 = 351) is inside the window and only the
         * 31st of December falls outside. Testing the day on its own
         * rejected the 31st of every month and ended the season six
         * weeks early.
         */
        memset(&c, 0, sizeof(c));
        c.first_day = 1;
        c.first_month = 9;
        c.last_day = 30;
        c.last_month = 12;
        expect(nov_cron_date_ok(&c, 31, 10, 1177),
               "the 31st of October is inside a 1 Sep - 30 Dec window");
        expect(nov_cron_date_ok(&c, 30, 12, 1177), "and so is the last day");
        expect(!nov_cron_date_ok(&c, 31, 12, 1177),
               "while the 31st of December is not");
        expect(!nov_cron_date_ok(&c, 31, 8, 1177),
               "and neither is the day before the window opens");
    }

    /* The full cycle: PreHoldoff, Duration, PostHoldoff. */
    {
        nov_cron c;
        nov_cron_table t;
        nov_bits bits;
        int d;

        memset(&c, 0, sizeof(c));
        c.id = 128;
        c.random = 100;
        c.pre_holdoff = 3;
        c.duration = 2;
        c.post_holdoff = 4;
        strcpy(c.on_start, "b100");
        strcpy(c.on_end, "b101");
        one(&t, &c);
        memset(&bits, 0, sizeof(bits));

        /* Day 1 activates but holds; OnStart must not have run yet. */
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        expect(t.st[0].phase == NOV_CRON_PRE, "activation enters PreHoldoff");
        expect(!nov_bits_test(&bits, 100), "and OnStart has not run");

        for (d = 0; d < 3; d++) {
            (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        }
        expect(nov_bits_test(&bits, 100), "OnStart runs after the holdoff");
        expect(t.st[0].phase == NOV_CRON_ACTIVE, "and the event is active");
        expect(!nov_bits_test(&bits, 101), "OnEnd has not run yet");

        for (d = 0; d < 3; d++) {
            (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        }
        expect(nov_bits_test(&bits, 101), "OnEnd runs when Duration expires");
        expect(t.st[0].phase == NOV_CRON_POST, "then it holds off again");
    }

    /* Duration 0 runs both scripts on the same day. */
    {
        nov_cron c;
        nov_cron_table t;
        nov_bits bits;

        memset(&c, 0, sizeof(c));
        c.random = 100;
        c.duration = 0;
        strcpy(c.on_start, "b200");
        strcpy(c.on_end, "b201");
        one(&t, &c);
        memset(&bits, 0, sizeof(bits));

        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        expect(nov_bits_test(&bits, 200) && nov_bits_test(&bits, 201),
               "Duration 0 starts and ends together");
    }

    /* Random gates activation. */
    {
        nov_cron c;
        nov_cron_table t;
        nov_bits bits;
        int d;

        memset(&c, 0, sizeof(c));
        c.random = 40;
        strcpy(c.on_start, "b300");
        one(&t, &c);
        memset(&bits, 0, sizeof(bits));
        for (d = 0; d < 50; d++) {
            (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_never);
        }
        expect(!nov_bits_test(&bits, 300),
               "a failing roll never activates the event");

        one(&t, &c);
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        expect(nov_bits_test(&bits, 300), "a passing roll does");
    }

    /* EnableOn and Require both gate eligibility. */
    {
        nov_cron c;
        nov_cron_table t;
        nov_bits bits;

        memset(&c, 0, sizeof(c));
        c.random = 100;
        strcpy(c.enable_on, "b7");
        strcpy(c.on_start, "b400");
        one(&t, &c);
        memset(&bits, 0, sizeof(bits));

        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        expect(!nov_bits_test(&bits, 400), "EnableOn false holds it back");

        nov_bits_set(&bits, 7);
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        expect(nov_bits_test(&bits, 400), "and true lets it run");

        /* Require: every bit must be matched by a Contribute bit. */
        memset(&c, 0, sizeof(c));
        c.random = 100;
        c.require_lo = 0x0006u;
        strcpy(c.on_start, "b500");
        one(&t, &c);
        memset(&bits, 0, sizeof(bits));
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0x0004u, 0,
                                rnd_always);
        expect(!nov_bits_test(&bits, 500),
               "a partly matched Require blocks the event");
        one(&t, &c);
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0x0007u, 0,
                                rnd_always);
        expect(nov_bits_test(&bits, 500), "a fully matched Require lets it go");
    }

    /* News selection: local beats independent, even when unset. */
    {
        nov_cron c;
        nov_cron_table t;
        nov_bits bits;

        memset(&c, 0, sizeof(c));
        c.random = 100;
        c.duration = 30;
        c.ind_news_str = 9000;
        c.news_govt[0] = 150;
        c.govt_news_str[0] = 9100;
        c.news_govt[1] = 151;
        c.govt_news_str[1] = -1; /* silences 151 without falling back */
        one(&t, &c);
        memset(&bits, 0, sizeof(bits));
        (void)nov_cron_day_tick(&t, 1, 1, 1177, &bits, 0, 0, rnd_always);
        expect(t.st[0].phase == NOV_CRON_ACTIVE, "the news cron is active");
        expect(nov_cron_news_str(&t, 150, NULL) == 9100, "its government sees local news");
        /*
         * A local entry with no STR# contributes nothing — it does NOT
         * silence anything. FUN_0047d600 records a candidate only on
         * `0 < GovtNewsStr` and its picker loops `while (sVar3 < 1)`, so
         * the blank entry is skipped and the scan carries on. Government
         * 151 therefore falls through to the independent line, and one
         * crön with a blank headline can no longer suppress every other
         * active crön's news.
         */
        expect(nov_cron_news_str(&t, 151, NULL) == 9000,
               "a local entry with no string falls through, not silences");
        expect(nov_cron_news_str(&t, 199, NULL) == 9000,
               "everyone else gets the independent line");

        /* Nothing is reported while the cron is idle. */
        memset(&t.st[0], 0, sizeof(t.st[0]));
        expect(nov_cron_news_str(&t, 150, NULL) == -1,
               "an inactive cron reports nothing");
    }

    /* Real CE data. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        static nov_cron_table t;

        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            int n = nov_cron_load(&t, &store);
            int dated = 0;
            int newsy = 0;
            int i;

            printf("CE: %d crön resources\n", n);
            expect(n == 125, "CE ships 125 crön resources");
            {
                int bad = 0;

                for (i = 0; i < NOV_CRON_MAX; i++) {
                    if (!t.loaded[i]) {
                        continue;
                    }
                    if (t.def[i].random < 0 || t.def[i].random > 100) {
                        bad++;
                    }
                    if (t.def[i].first_year > 0) {
                        dated++;
                    }
                    if (t.def[i].ind_news_str > 0) {
                        newsy++;
                    }
                }
                expect(bad == 0,
                       "every CE cron's Random is a percentage");
            }
            printf("CE: %d dated crons, %d with independent news\n", dated,
                   newsy);
            expect(dated > 0, "some CE crons are pinned to a date");

            /* cron 128 "Wraith Change" is the one decoded by hand. */
            expect(t.loaded[0], "crön 128 loads");
            expect(t.def[0].first_year == 1183 && t.def[0].last_year == 1200,
                   "crön 128 runs 1183-1200");
            expect(t.def[0].random == 100 && t.def[0].duration == 90 &&
                       t.def[0].pre_holdoff == 200,
                   "crön 128 has Random 100, Duration 90, PreHoldoff 200");
            expect(strcmp(t.def[0].enable_on, "b317 & !b1300") == 0,
                   "crön 128 EnableOn reads back exactly");
            expect(strcmp(t.def[0].on_start, "b1300") == 0,
                   "and so does its OnStart");
        }
    }

    /*
     * The header's last two fields, against the shipped data. The Bible
     * puts Flags after PostHoldoff and the news string after it; the
     * record has them the other way round, and reading them the Bible's
     * way gave thirty-eight of CE's 125 crons a flags word of 0xffff or
     * 0x3aXX. Thirteen of those set both iteration bits, so they
     * re-evaluated OnStart and OnEnd to a fixed point every day — the
     * loop the Bible warns about.
     */
    {
        static nov_store cs;

        if (nov_store_load_game_dir(&cs, "EV Nova") == NOV_OK) {
            static nov_cron_table ct;
            int i;
            int bad_flags = 0;
            int news = 0;

            if (nov_cron_load(&ct, &cs) > 0) {
                for (i = 0; i < NOV_CRON_MAX; i++) {
                    if (!ct.loaded[i]) {
                        continue;
                    }
                    if ((ct.def[i].flags & ~0x0003u) != 0u) {
                        bad_flags++;
                    }
                    if (ct.def[i].ind_news_str > 0) {
                        news++;
                    }
                }
                expect(ct.count > 100, "CE's crons load");
                expect(bad_flags == 0,
                       "and none has a flag bit the Bible does not document");
                expect(news > 0,
                       "while the news strings land in a real STR# band");
            }
            nov_store_free(&cs);
        } else {
            printf("(skip CE crön header check: EV Nova absent)\n");
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
