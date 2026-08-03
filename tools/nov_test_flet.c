/* flët — random fleets (PE loader block in FUN_004bd3c0). */
#include "nov_flet.h"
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

static int rnd_zero(int n) { (void)n; return 0; }
static int rnd_top(int n) { return n > 0 ? n - 1 : 0; }

/*
 * Real gövt records use -1 in unused class/ally/enemy slots; a zeroed
 * table would make every government allied with every other.
 */
static void fixture_govt(nov_govt_table *gt, nov_i16 a, nov_i16 b, int allied)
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
    if (allied) {
        gt->g[a].ally[0] = b;
    } else {
        gt->g[a].enemy[0] = b;
    }
}

int main(void)
{
    /* LinkSyst — all six forms the Bible lists. */
    {
        nov_flet f;
        static nov_govt_table gt;

        memset(&f, 0, sizeof(f));
        fixture_govt(&gt, 150, 160, 1);

        f.link_syst = -1;
        expect(nov_flet_link(&f, 300, 150, &gt), "LinkSyst -1 is any system");

        f.link_syst = 300;
        expect(nov_flet_link(&f, 300, 150, &gt), "a specific system matches");
        expect(!nov_flet_link(&f, 301, 150, &gt), "and only that one");

        f.link_syst = 10000 + (150 - 128);
        expect(nov_flet_link(&f, 300, 150, &gt),
               "10000+ matches that government's space");
        expect(!nov_flet_link(&f, 300, 160, &gt), "and nobody else's");

        f.link_syst = 15000 + (150 - 128);
        expect(nov_flet_link(&f, 300, 160, &gt),
               "15000+ matches an ally's space");

        f.link_syst = 20000 + (150 - 128);
        expect(!nov_flet_link(&f, 300, 150, &gt),
               "20000+ excludes that government");
        expect(nov_flet_link(&f, 300, 160, &gt), "but allows everyone else");

        fixture_govt(&gt, 150, 160, 0); /* now enemies */
        f.link_syst = 25000 + (150 - 128);
        expect(nov_flet_link(&f, 300, 160, &gt),
               "25000+ matches an enemy's space");
        expect(!nov_flet_link(&f, 300, 150, &gt),
               "and not the government's own");
    }

    /* Roster rolling. */
    {
        nov_flet f;
        nov_i16 ships[32];
        int n;

        memset(&f, 0, sizeof(f));
        f.lead_ship = 200;
        f.escort[0] = 210;
        f.min[0] = 1;
        f.max[0] = 3;
        f.escort[1] = 220;
        f.min[1] = 0;
        f.max[1] = 2;
        f.escort[2] = -1;
        f.escort[3] = -1;

        n = nov_flet_roster(&f, ships, 32, rnd_zero);
        expect(n == 2, "the lowest roll gives the flagship plus each minimum");
        expect(ships[0] == 200, "the flagship leads");
        expect(ships[1] == 210, "then the first escort type");

        n = nov_flet_roster(&f, ships, 32, rnd_top);
        expect(n == 6, "the highest roll gives every maximum");

        /* The output cap is respected. */
        n = nov_flet_roster(&f, ships, 3, rnd_top);
        expect(n == 3, "a small buffer truncates rather than overruns");
    }

    /* AppearOn gates the fleet. */
    {
        nov_flet f;
        static nov_govt_table gt;
        nov_bits bits;

        memset(&f, 0, sizeof(f));
        memset(&bits, 0, sizeof(bits));
        fixture_govt(&gt, 150, 160, 1);
        f.link_syst = -1;
        strcpy(f.appear_on, "b42");

        expect(!nov_flet_can_appear(&f, 300, 150, &gt, &bits),
               "AppearOn false keeps the fleet away");
        nov_bits_set(&bits, 42);
        expect(nov_flet_can_appear(&f, 300, 150, &gt, &bits),
               "and true lets it in");
    }

    /* Quote '#' substitution. */
    {
        char q[64];

        /*
         * The first '#' of a run rolls 1-9 and the rest roll 0-9, so a
         * roll of zero reads 1 then 0. The '-' ends the run, which is
         * why the last digit is a 1 and not a 0.
         */
        strcpy(q, "Convoy ##-# reporting");
        nov_flet_quote_digits(q, rnd_zero);
        expect(strcmp(q, "Convoy 10-1 reporting") == 0,
               "every # becomes a digit, and no run starts with zero");
    }

    /* Real CE data. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        static nov_flet_table t;

        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            int n = nov_flet_load(&t, &store);
            int bad = 0;
            int govted = 0;
            int i;

            printf("CE: %d flët resources\n", n);
            expect(n == 128, "CE ships 128 flët resources");
            for (i = 0; i < NOV_FLET_MAX; i++) {
                const nov_flet *f = &t.f[i];
                int k;

                if (!t.loaded[i]) {
                    continue;
                }
                if (f->lead_ship < 128) {
                    bad++;
                }
                if (f->govt >= 128) {
                    govted++;
                }
                for (k = 0; k < NOV_FLET_ESCORTS; k++) {
                    if (f->escort[k] != -1 && f->escort[k] < 128) {
                        bad++;
                    }
                    if (f->max[k] < f->min[k]) {
                        bad++;
                    }
                }
            }
            expect(bad == 0, "every CE fleet has coherent ships and counts");
            expect(govted > 0, "and most belong to a government");

            /* flët 128 "Small Federation Fleet" was decoded by hand. */
            expect(t.loaded[0], "flët 128 loads");
            expect(t.f[0].lead_ship == 141, "flët 128 is led by shïp 141");
            expect(t.f[0].govt == 128, "under the Federation");
            expect(t.f[0].link_syst == 10000,
                   "and appears in Federation space");
            {
                nov_i16 ships[32];
                int rn = nov_flet_roster(&t.f[0], ships, 32, rnd_top);

                expect(rn == 3,
                       "flët 128 fields a flagship and two escorts at most");
            }
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
