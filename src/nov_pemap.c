#include "nov_pemap.h"

/*
 * PE: FUN_00468af0 — subset, the per-stellar test.
 */
int nov_pe_stellar_is_port(const nov_spob *sp)
{
    if (sp == NULL) {
        return 0;
    }
    if ((sp->flags1 & NOV_SPOB_UNINHABITED) != 0u) {
        return 0;
    }
    if ((sp->flags2 & (NOV_SPOB2_HYPERGATE | NOV_SPOB2_WORMHOLE)) != 0u) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_00468af0 [HasLandableStellar] — match.
 */
int nov_pe_syst_has_landable(const nov_spob *const *stellars, int count)
{
    int i;
    int n = count;

    if (stellars == NULL) {
        return 0;
    }
    if (n > NOV_PE_MAP_LANDABLE_SLOTS) {
        n = NOV_PE_MAP_LANDABLE_SLOTS;
    }
    for (i = 0; i < n; i++) {
        if (nov_pe_stellar_is_port(stellars[i])) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: FUN_0046b9b0 [SystGroupLeader] — match.
 */
nov_i16 nov_pe_syst_group_leader(nov_i16 syst_id, nov_i16 leader)
{
    if (syst_id == -1) {
        return -1;
    }
    if (leader != -1) {
        return leader;
    }
    return syst_id;
}

/*
 * DITL 2000 items behind the six map buttons, by ordinal.
 *
 * PE: FUN_0049eef0 — subset, its six GetDialogItem calls in order.
 */
const int nov_pe_map_button_item[NOV_PE_MAP_BUTTONS] = { 1, 4, 5, 8, 9, 10 };

/*
 * Ordinals the PE guards with an enable flag; the rest are always live.
 *
 * PE: FUN_0049eef0 — subset, which of its six tests carry a flag.
 */
static int button_is_gated(int ordinal)
{
    return (ordinal >= 1 && ordinal <= 3);
}

/*
 * PE: FUN_0049eef0 [MapButtonsHitTest] — subset, the hit test.
 */
int nov_pe_map_button_hit(const nov_ditl *d,
                          const int enabled[NOV_PE_MAP_BUTTONS],
                          int x,
                          int y)
{
    int i;
    int hit = -1;

    if (d == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_PE_MAP_BUTTONS; i++) {
        int item = nov_pe_map_button_item[i] - 1; /* DITL items are 1-based */
        const nov_ditl_item *r;

        if (item < 0 || item >= d->count) {
            continue;
        }
        if (button_is_gated(i) && (enabled == NULL || !enabled[i])) {
            continue;
        }
        r = &d->items[item];
        if (x >= r->left && x < r->right && y >= r->top && y < r->bottom) {
            hit = i; /* later items overwrite earlier ones, as the PE does */
        }
    }
    return hit;
}
