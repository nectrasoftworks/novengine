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

    if (fails == 0) {
        printf("PASS nov_test_pemap\n");
    }
    return fails ? 1 : 0;
}
