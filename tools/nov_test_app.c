/*
 * The app layer, exercised from a harness for the first time.
 *
 * Everything here used to be unreachable: the state it needs was defined in
 * the same translation unit as main(), so no test binary could link it. It
 * now lives in src/nov_app_state.c behind the novapp library, and this file
 * is the proof — plus the first coverage of the spaceport hub, where a
 * rebuild used to leave the selection and the click map pointing at
 * services that were no longer offered.
 */
#include "nov_app.h"
#include "nov_app_state.h"

#include <stdio.h>
#include <string.h>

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

/* An inhabited world with every service the hub can offer. */
static void full_service_spob(nov_spob *sp)
{
    memset(sp, 0, sizeof(*sp));
    sp->id = 128;
    sp->government = -1;
    sp->flags1 = NOV_SPOB_CAN_LAND | NOV_SPOB_COMMODITY | NOV_SPOB_OUTFIT |
                 NOV_SPOB_SHIPYARD | NOV_SPOB_BAR;
}

int main(void)
{
    fails = 0;

    /* The hub list follows the stellar's services and the fuel state. */
    {
        nov_spob sp;
        int ids[HUB_MAX];
        int n = 0;

        /*
         * Leave is always the last entry, and the commodity flag alone is
         * not a trade centre — nov_spob_has_trade also wants a non-zero
         * level for some cargo. So this is recharge, outfitter, shipyard,
         * mission BBS, bar, leave.
         */
        full_service_spob(&sp);
        land_build_hub(&sp, 1, ids, &n);
        expect(n == 6, "a full-service world offers six hub entries");
        expect(ids[0] == HUB_RECHARGE, "recharge comes first when needed");
        expect(ids[n - 1] == HUB_LEAVE, "leave is always last");

        /* A full tank drops the recharge entry — this is the shrink case. */
        land_build_hub(&sp, 0, ids, &n);
        expect(n == 5, "a full tank drops the recharge entry");
        expect(ids[0] == HUB_OUTFIT, "and the list closes up behind it");

        /* An uninhabited rock offers nothing but the way out. */
        memset(&sp, 0, sizeof(sp));
        sp.id = 129;
        sp.government = -1;
        sp.flags1 = NOV_SPOB_UNINHABITED;
        land_build_hub(&sp, 1, ids, &n);
        expect(n == 1 && ids[0] == HUB_LEAVE,
               "an uninhabited stellar offers only Leave");
    }

    /*
     * The selection must not survive a shrink. Recharging to full rebuilds
     * the list mid-visit, and a selection left past the new end pointed at
     * a service the port no longer offers.
     */
    {
        nov_spob sp;
        int ids[HUB_MAX];
        int n = 0;
        int sel;
        static nov_port_ui p;

        full_service_spob(&sp);
        land_build_hub(&sp, 1, ids, &n);
        expect(n == 6, "six services to start");

        sel = 5; /* the last entry */
        nov_port_ui_bind_hub(&p, ids, n, &sel);
        expect(sel == 5, "a valid selection is left alone");

        /* Now the tank fills and the list shortens under the selection. */
        land_build_hub(&sp, 0, ids, &n);
        expect(n == 5, "the list shrank");
        nov_port_ui_bind_hub(&p, ids, n, &sel);
        expect(sel == 4, "the selection is pulled back inside the list");
        expect(sel < n, "and is a service the port actually offers");

        /* An empty list parks the selection at zero rather than -1. */
        n = 0;
        nov_port_ui_bind_hub(&p, ids, n, &sel);
        expect(sel == 0, "an empty hub leaves the selection at 0");
    }

    /* The app state links and is zero-initialised as a harness expects. */
    {
        expect(mode == MODE_MENU, "app state links and holds its default");
        expect(root != NULL, "the data root has its default");
    }

    if (fails == 0) {
        printf("nov_test_app: ALL PASS\n");
        return 0;
    }
    printf("nov_test_app: %d FAILED\n", fails);
    return 1;
}
