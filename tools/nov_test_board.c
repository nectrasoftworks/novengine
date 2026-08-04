/*
 * Boarding PE rules: Bible disable 33%/10% armor, crew 0 unboardable,
 * capture/plunder via nov_traffic_board_attempt.
 */
#include "nov_ship.h"
#include "nov_board.h"
#include "nov_traffic.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>

static int fails;
static void expect(int c, const char *m)
{
    if (!c) {
        printf("FAIL: %s\n", m);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

int main(void)
{
    nov_traffic t;
    fails = 0;
    nov_traffic_init(&t);
    memset(&t.npcs[0], 0, sizeof(t.npcs[0]));
    t.npcs[0].alive = 1;
    t.npcs[0].body.x = 50;
    t.npcs[0].body.y = 0;
    t.npcs[0].armor = 20;
    t.npcs[0].max_armor = 100;
    t.npcs[0].role = 0;
    t.npcs[0].cls.crew = 5;
    t.npcs[0].cls.strength = 50;
    t.npcs[0].cls.flags = 0; /* 33% threshold */

    /* 20% armor < 33% → disabled */
    expect(nov_npc_is_disabled(&t.npcs[0]) == 1, "20% armor disabled @33%");
    expect(nov_traffic_find_boardable(&t, 0, 0, 200) == 0, "find crippled");

    t.npcs[0].armor = 40; /* 40% > 33% */
    expect(nov_npc_is_disabled(&t.npcs[0]) == 0, "40% not disabled @33%");
    expect(nov_traffic_find_boardable(&t, 0, 0, 200) < 0, "healthy not boardable");

    /* Flag 0x0010: disable at 10% */
    t.npcs[0].cls.flags = NOV_SHIP_FLAG_DISAB_10;
    t.npcs[0].armor = 20; /* 20% > 10% */
    expect(nov_npc_is_disabled(&t.npcs[0]) == 0, "20% not disabled @10% flag");
    t.npcs[0].armor = 5; /* 5% < 10% */
    expect(nov_npc_is_disabled(&t.npcs[0]) == 1, "5% disabled @10% flag");
    expect(nov_traffic_find_boardable(&t, 0, 0, 200) == 0, "boardable @10%");

    /* Crew 0 cannot board (Bible) */
    t.npcs[0].cls.crew = 0;
    expect(nov_traffic_find_boardable(&t, 0, 0, 200) < 0, "crew 0 unboardable");
    t.npcs[0].cls.crew = 5;
    t.npcs[0].cls.flags = 0;
    t.npcs[0].armor = 10;

    /*
     * Bible: a dude with no Booty flags yields nothing — the player is
     * "repelled while attempting to board" (PE FUN_00484230 leaves every
     * loot slot empty).
     */
    {
        int loot = 0;
        unsigned s;
        int any = 0;
        t.npcs[0].booty = 0;
        for (s = 0; s < 50; s++) {
            t.npcs[0].alive = 1;
            t.npcs[0].armor = 10;
            if (nov_traffic_board_attempt(&t, 0, 1, 10, s, &loot) == 2) {
                any = 1;
            }
        }
        expect(any == 0, "no booty flags → nothing to plunder");
    }

    /* board_attempt outcomes with fixed seeds (money-carrying victim) */
    {
        int loot = 0;
        int o;
        t.npcs[0].booty = NOV_DUDE_BOOTY_MONEY;
        t.npcs[0].cls.cost = 500000;
        int captures = 0;
        int plunders = 0;
        int fails_n = 0;
        unsigned s;
        /* Sweep seeds: all three outcomes should appear */
        for (s = 0; s < 200; s++) {
            t.npcs[0].alive = 1;
            t.npcs[0].armor = 10;
            o = nov_traffic_board_attempt(&t, 0, 10, 100, s, &loot);
            if (o == 1) {
                captures++;
            } else if (o == 2) {
                plunders++;
                expect(loot > 0, "plunder has loot");
            } else {
                fails_n++;
            }
        }
        expect(captures > 0, "some captures");
        expect(plunders > 0, "some plunders");
        /*
         * PE: a victim with loot always offers a plunder menu — being
         * repelled outright only happens when the dude carries no booty
         * (checked above), so every seed here lands on capture or plunder.
         */
        expect(fails_n == 0, "loot-carrying victim is never repelled");
        expect(captures + plunders == 200, "every seed produces an outcome");
    }

    t.npcs[0].alive = 1;
    nov_traffic_despawn(&t, 0);
    expect(t.npcs[0].alive == 0, "despawned");

    /* ship parse disable frac + crew from CE if available */
    {
        /* Pure API without store: flag helper */
        nov_ship_class cls;
        memset(&cls, 0, sizeof(cls));
        expect(nov_ship_disable_armor_frac(&cls) > 0.30f &&
                   nov_ship_disable_armor_frac(&cls) < 0.36f,
               "default disable ~33%");
        cls.flags = NOV_SHIP_FLAG_DISAB_10;
        expect(nov_ship_disable_armor_frac(&cls) > 0.09f &&
                   nov_ship_disable_armor_frac(&cls) < 0.11f,
               "flag disable ~10%");
    }

    /*
     * A përs grant: with a real store, GrantProb 100 hands over an
     * outfit of GrantClass, GrantCount/2..GrantCount of it. A store-free
     * call (or prob 0, or class -1) grants nothing.
     */
    {
        nov_i16 gid = -99;
        int gcount = -99;

        nov_board_grant(NULL, 25, 100, 4, 12345u, &gid, &gcount);
        expect(gid == -1 && gcount == 0,
               "no store means no grant");
        nov_board_grant((const struct nov_store *)&t, -1, 100, 4, 1u, &gid,
                        &gcount);
        expect(gid == -1, "GrantClass -1 grants nothing");

        {
            static nov_store gs;

            nov_store_init(&gs);
            if (nov_store_load_game_dir(&gs, "EV Nova") == NOV_OK) {
                int hits = 0;
                int misses = 0;
                unsigned r;

                /* pers 162 grants class 25 at 1% — sample the gate. */
                for (r = 0; r < 400u; r++) {
                    nov_board_grant(&gs, 25, 1, 4, r * 2654435761u, &gid,
                                    &gcount);
                    if (gid >= 128) {
                        hits++;
                        if (gcount >= 2 && gcount <= 4) {
                            /* count is in band */
                        } else {
                            misses++;
                        }
                    }
                }
                expect(hits > 0, "a 1% grant fires sometimes over 400 rolls");
                expect(misses == 0,
                       "and every granted count is in GrantCount/2..GrantCount");
                /* GrantProb 100 always fires and picks a class-25 outfit. */
                nov_board_grant(&gs, 25, 100, 6, 7u, &gid, &gcount);
                expect(gid >= 128 && gcount >= 3 && gcount <= 6,
                       "a certain grant hands over a class-25 outfit");
                nov_store_free(&gs);
            } else {
                printf("(skip pers-grant store test: no EV Nova data)\n");
            }
        }
    }

    if (fails == 0) {
        printf("nov_test_board: ALL PASS\n");
        return 0;
    }
    printf("nov_test_board: %d FAILED\n", fails);
    return 1;
}
