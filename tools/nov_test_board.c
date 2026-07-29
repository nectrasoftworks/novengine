/*
 * Boarding PE rules: Bible disable 33%/10% armor, crew 0 unboardable,
 * capture/plunder via nov_traffic_board_attempt.
 */
#include "nov_ship.h"
#include "nov_traffic.h"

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

    /* board_attempt outcomes with fixed seeds */
    {
        int loot = 0;
        int o;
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
        expect(fails_n > 0, "some fails");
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

    if (fails == 0) {
        printf("nov_test_board: ALL PASS\n");
        return 0;
    }
    printf("nov_test_board: %d FAILED\n", fails);
    return 1;
}
