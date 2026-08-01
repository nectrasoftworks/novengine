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
