/*
 * Star-map predicates: FUN_00468af0 and FUN_0046b9b0.
 */
#include "nov_pemap.h"

#include <stdio.h>
#include <string.h>

static int fails;

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
            fails++;                                                     \
        }                                                                \
    } while (0)

/*
 * Stellars 10 and 11 sit in systems 200 and 201; anything else is
 * unknown to the player, which the PE reports as no system at all.
 */
static int known_spob_syst(void *ctx, int spob_id)
{
    (void)ctx;
    if (spob_id == 10) {
        return 200;
    }
    if (spob_id == 11) {
        return 201;
    }
    return -1;
}

int main(void)
{
    nov_spob port;
    nov_spob barren;
    nov_spob gate;
    nov_spob hole;
    const nov_spob *slots[NOV_SYST_MAX_STELLARS];
    int i;

    memset(&port, 0, sizeof(port));
    memset(&barren, 0, sizeof(barren));
    memset(&gate, 0, sizeof(gate));
    memset(&hole, 0, sizeof(hole));
    barren.flags1 = NOV_SPOB_UNINHABITED;
    gate.flags2 = NOV_SPOB2_HYPERGATE;
    hole.flags2 = NOV_SPOB2_WORMHOLE;

    CHECK(nov_pe_stellar_is_port(&port) == 1);
    CHECK(nov_pe_stellar_is_port(&barren) == 0);
    CHECK(nov_pe_stellar_is_port(&gate) == 0);
    CHECK(nov_pe_stellar_is_port(&hole) == 0);
    CHECK(nov_pe_stellar_is_port(NULL) == 0);

    /*
     * CanLand is deliberately not consulted: a stellar with the landing
     * bit clear still reads as a port here, which is how the map can show
     * an inhabited system you cannot put down in.
     */
    port.flags1 = 0u;
    CHECK(nov_pe_stellar_is_port(&port) == 1);
    port.flags1 = NOV_SPOB_CAN_LAND;
    CHECK(nov_pe_stellar_is_port(&port) == 1);

    for (i = 0; i < NOV_SYST_MAX_STELLARS; i++) {
        slots[i] = NULL;
    }
    CHECK(nov_pe_syst_has_landable(slots, NOV_SYST_MAX_STELLARS) == 0);

    slots[0] = &port;
    CHECK(nov_pe_syst_has_landable(slots, NOV_SYST_MAX_STELLARS) == 1);

    /* Anywhere in the first four is seen. */
    slots[0] = &barren;
    slots[3] = &port;
    CHECK(nov_pe_syst_has_landable(slots, NOV_SYST_MAX_STELLARS) == 1);

    /*
     * The quirk. Slot 4 onwards is never read, so a system whose only
     * spaceport sits there reads as having none.
     */
    slots[3] = &barren;
    slots[4] = &port;
    CHECK(nov_pe_syst_has_landable(slots, NOV_SYST_MAX_STELLARS) == 0);
    slots[15] = &port;
    CHECK(nov_pe_syst_has_landable(slots, NOV_SYST_MAX_STELLARS) == 0);

    /* A short count is honoured too. */
    slots[4] = NULL;
    slots[15] = NULL;
    slots[0] = &port;
    CHECK(nov_pe_syst_has_landable(slots, 0) == 0);
    CHECK(nov_pe_syst_has_landable(slots, 1) == 1);

    CHECK(nov_pe_syst_group_leader(-1, -1) == -1);
    CHECK(nov_pe_syst_group_leader(-1, 200) == -1); /* -1 wins over a leader */
    CHECK(nov_pe_syst_group_leader(130, -1) == 130);
    CHECK(nov_pe_syst_group_leader(531, 130) == 130);

    /* Map button hit test (PE FUN_0049eef0). */
    {
        nov_ditl d;
        int en[NOV_PE_MAP_BUTTONS];
        int k;

        memset(&d, 0, sizeof(d));
        d.count = 12;
        /* One 10x10 box per button, laid out left to right. */
        for (k = 0; k < NOV_PE_MAP_BUTTONS; k++) {
            nov_ditl_item *it = &d.items[nov_pe_map_button_item[k] - 1];

            it->left = (nov_i16)(k * 20);
            it->right = (nov_i16)(k * 20 + 10);
            it->top = 0;
            it->bottom = 10;
        }
        for (k = 0; k < NOV_PE_MAP_BUTTONS; k++) {
            en[k] = 1;
        }

        for (k = 0; k < NOV_PE_MAP_BUTTONS; k++) {
            if (nov_pe_map_button_hit(&d, en, k * 20 + 5, 5) != k) {
                break;
            }
        }
        CHECK(k == NOV_PE_MAP_BUTTONS);
        CHECK(nov_pe_map_button_hit(&d, en, 15, 5) == -1); /* between boxes */
        CHECK(nov_pe_map_button_hit(&d, en, 5, 50) == -1); /* below them */
        CHECK(nov_pe_map_button_hit(NULL, en, 5, 5) == -1);

        /*
         * Only ordinals 1..3 are gated. With everything disabled the PE
         * still reports 0, 4 and 5, because it tests no flag for them.
         */
        for (k = 0; k < NOV_PE_MAP_BUTTONS; k++) {
            en[k] = 0;
        }
        CHECK(nov_pe_map_button_hit(&d, en, 5, 5) == 0);
        CHECK(nov_pe_map_button_hit(&d, en, 25, 5) == -1);
        CHECK(nov_pe_map_button_hit(&d, en, 45, 5) == -1);
        CHECK(nov_pe_map_button_hit(&d, en, 65, 5) == -1);
        CHECK(nov_pe_map_button_hit(&d, en, 85, 5) == 4);
        CHECK(nov_pe_map_button_hit(&d, en, 105, 5) == 5);
        CHECK(nov_pe_map_button_hit(&d, NULL, 25, 5) == -1);

        /* Overlapping rects resolve to the highest ordinal, not the first. */
        for (k = 0; k < NOV_PE_MAP_BUTTONS; k++) {
            en[k] = 1;
        }
        d.items[nov_pe_map_button_item[5] - 1].left = 0;
        d.items[nov_pe_map_button_item[5] - 1].right = 200;
        CHECK(nov_pe_map_button_hit(&d, en, 5, 5) == 5);
    }

    /* Services and trade (PE FUN_004682d0 / FUN_00468210). */
    {
        nov_spob yard;
        nov_spob market;
        const nov_spob *ss[NOV_SYST_MAX_STELLARS];
        int dead[NOV_SYST_MAX_STELLARS];
        int k;

        memset(&yard, 0, sizeof(yard));
        memset(&market, 0, sizeof(market));
        /*
         * CAN_LAND is required: the service walk goes through
         * nov_spob_is_port_state, so a stellar advertising a shipyard
         * you cannot land on is not listed. Leaving it off here failed
         * the first run, which is the rule working.
         */
        yard.flags1 = NOV_SPOB_CAN_LAND | NOV_SPOB_SHIPYARD;
        market.flags1 = NOV_SPOB_CAN_LAND | NOV_SPOB_COMMODITY;
        for (k = 0; k < NOV_SYST_MAX_STELLARS; k++) {
            ss[k] = NULL;
            dead[k] = 0;
        }

        ss[0] = &yard;
        CHECK(nov_pe_syst_has_service(ss, dead, NOV_SYST_MAX_STELLARS,
                                      NOV_PE_SERVICE_SHIPYARD) == 1);
        CHECK(nov_pe_syst_has_service(ss, dead, NOV_SYST_MAX_STELLARS,
                                      NOV_PE_SERVICE_TRADING) == 0);
        CHECK(nov_pe_syst_has_service(ss, dead, NOV_SYST_MAX_STELLARS,
                                      NOV_PE_SERVICE_OUTFITTING) == 0);

        /*
         * Sixteen slots here, where the landable test reads four and the
         * domination count reads three. So a shipyard in slot 15 IS
         * reported, in a system the same panel paints as having nothing
         * to land on.
         */
        ss[0] = NULL;
        ss[15] = &yard;
        CHECK(nov_pe_syst_has_service(ss, dead, NOV_SYST_MAX_STELLARS,
                                      NOV_PE_SERVICE_SHIPYARD) == 1);
        CHECK(nov_pe_syst_has_landable(ss, NOV_SYST_MAX_STELLARS) == 0);

        /* A destroyed stellar offers nothing, since it is not a port. */
        dead[15] = 1;
        CHECK(nov_pe_syst_has_service(ss, dead, NOV_SYST_MAX_STELLARS,
                                      NOV_PE_SERVICE_SHIPYARD) == 0);
        dead[15] = 0;

        /* A gate with the shipyard bit set is still not a port. */
        yard.flags2 = NOV_SPOB2_HYPERGATE;
        CHECK(nov_pe_syst_has_service(ss, dead, NOV_SYST_MAX_STELLARS,
                                      NOV_PE_SERVICE_SHIPYARD) == 0);
        yard.flags2 = 0;

        /* Trade needs the exchange bit before the commodity is consulted. */
        ss[15] = &yard; /* shipyard only */
        CHECK(nov_pe_syst_trades(ss, dead, NOV_SYST_MAX_STELLARS, 0, NULL) == 0);
        ss[15] = &market;
        CHECK(nov_pe_syst_trades(ss, dead, NOV_SYST_MAX_STELLARS, 0, NULL) == 1);
    }

    /* Mission markers (PE FUN_004aa980). */
    {
        nov_pe_misn_slot ms[4];
        int out[NOV_PE_MAP_MISN_MARKERS];
        int got;

        memset(ms, 0, sizeof(ms));
        for (i = 0; i < 4; i++) {
            ms[i].dest_spob = -1;
            ms[i].ret_spob = -1;
            ms[i].ship_syst = -1;
        }

        ms[0].active = 1;
        ms[0].dest_spob = 10; /* known_spob_syst maps 10 -> 200 */
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 1 && out[0] == 200);

        /* An unknown stellar is skipped, not marked. */
        ms[0].dest_spob = 99; /* maps to -1 */
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 0);

        /*
         * The return leg REPLACES the destination — one marker, not two,
         * and it is the return system that survives.
         */
        ms[0].dest_spob = 10; /* -> 200 */
        ms[0].ret_spob = 11;  /* -> 201 */
        ms[0].ret_active = 1;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 1 && out[0] == 201);

        /* Without the second byte set the return leg is ignored. */
        ms[0].ret_active = 0;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 1 && out[0] == 200);

        /* Flags 0x0002 suppresses the mission entirely. */
        ms[0].flags = NOV_PE_MISN_FLAG_HIDE_ON_MAP;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 0);

        /* Flags 0x0200 adds the ship system as a SECOND marker. */
        ms[0].flags = NOV_PE_MISN_FLAG_MARK_SHIP_SYST;
        ms[0].ship_count = 2;
        ms[0].ship_syst = 300;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 2 && out[0] == 200 && out[1] == 300);

        /* …but not with no ships, and not when 0x0002 is also set. */
        ms[0].ship_count = 0;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 1);
        ms[0].ship_count = 2;
        ms[0].flags |= NOV_PE_MISN_FLAG_HIDE_ON_MAP;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 0);

        /* An inactive slot contributes nothing. */
        ms[0].active = 0;
        got = nov_pe_map_mission_systems(ms, 4, known_spob_syst, NULL, out,
                                         NOV_PE_MAP_MISN_MARKERS);
        CHECK(got == 0);
        CHECK(nov_pe_map_mission_systems(NULL, 4, known_spob_syst, NULL, out,
                                         4) == 0);
    }

    /* Map palette (PE FUN_004ad7c0). */
    {
        unsigned char r8 = 9;
        unsigned char g8 = 9;
        unsigned char b8 = 9;

        /* map.md's documented one: slot 6 is the no-landable light grey. */
        CHECK(nov_pe_map_color_rgb8(6, &r8, &g8, &b8) == 1);
        CHECK(r8 == 0xc0 && g8 == 0xc0 && b8 == 0xc0);

        CHECK(nov_pe_map_color_rgb8(4, &r8, &g8, &b8) == 1);
        CHECK(r8 == 0xff && g8 == 0xff && b8 == 0xff);
        CHECK(nov_pe_map_color_rgb8(11, &r8, &g8, &b8) == 1);
        CHECK(r8 == 0 && g8 == 0 && b8 == 0x42);

        /* The greens are a ramp, and every one of them is pure green. */
        {
            int c;
            int ramp_ok = 1;

            for (c = 0; c < 4; c++) {
                if (nov_pe_map_color[c].r != 0 || nov_pe_map_color[c].b != 0) {
                    ramp_ok = 0;
                }
            }
            CHECK(ramp_ok);
            CHECK(nov_pe_map_color[0].g < nov_pe_map_color[3].g &&
                  nov_pe_map_color[3].g < nov_pe_map_color[2].g &&
                  nov_pe_map_color[2].g < nov_pe_map_color[1].g);
        }
        /*
         * The greys are TWO ramps, not one. Slots 6-8 descend by halving
         * (0xc000, 0x8000, 0x4000), then slot 9 jumps back UP to 20000 —
         * brighter than the 16384 before it — and 10 drops to 4000. The
         * second pair is written in decimal in the binary too, which is
         * a hint they were added separately.
         */
        CHECK(nov_pe_map_color[6].r > nov_pe_map_color[7].r &&
              nov_pe_map_color[7].r > nov_pe_map_color[8].r);
        CHECK(nov_pe_map_color[9].r > nov_pe_map_color[8].r);
        CHECK(nov_pe_map_color[10].r < nov_pe_map_color[9].r);
        /* All five are neutral grey. */
        {
            int c;
            int neutral = 1;

            for (c = 6; c <= 10; c++) {
                if (nov_pe_map_color[c].r != nov_pe_map_color[c].g ||
                    nov_pe_map_color[c].g != nov_pe_map_color[c].b) {
                    neutral = 0;
                }
            }
            CHECK(neutral);
        }

        /* Slot 5 is never written by FUN_004ad7c0, so it is refused. */
        CHECK(nov_pe_map_color_rgb8(NOV_PE_MAP_COLOR_UNSET, &r8, &g8, &b8) == 0);
        CHECK(nov_pe_map_color_rgb8(-1, &r8, &g8, &b8) == 0);
        CHECK(nov_pe_map_color_rgb8(NOV_PE_MAP_COLORS, &r8, &g8, &b8) == 0);
        CHECK(nov_pe_map_color_rgb8(0, NULL, NULL, NULL) == 1);
    }

    if (fails == 0) {
        printf("PASS nov_test_pemap\n");
    }
    return fails ? 1 : 0;
}
