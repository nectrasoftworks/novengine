#ifndef NOV_MAPINFO_H
#define NOV_MAPINFO_H

#include "nov_store.h"
#include <stddef.h>
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct nov_syst;

/*
 * What the galaxy map's right panel says about a system: which
 * commodities its stellars trade, and which of the three shops they
 * offer between them.
 *
 * The PE gates both on the system's knowledge tier — `sÿst +0x90 >= 2`
 * — and shows STR# 2002 [310] "<Unknown>" below it. The caller owns
 * that test; these only answer what is there.
 *
 * PE: FUN_004a51f0's panel — its FUN_00468210 (goods) and FUN_004682d0
 * (services) row filters.
 */

enum {
    NOV_MAPINFO_TRADING = 0x1,
    NOV_MAPINFO_OUTFITTING = 0x2,
    NOV_MAPINFO_SHIPYARD = 0x4
};

/*
 * Bit n is set when some stellar in `syst_id` trades commodity n.
 * `spob_syst` is nov_galaxy's spöb -> system map, indexed by
 * (spöb id - 128) over 0x800 entries.
 */
unsigned nov_mapinfo_goods(const nov_store *store,
                           const nov_i16 *spob_syst,
                           nov_i16 syst_id);

/* The NOV_MAPINFO_* services offered anywhere in `syst_id`. */
unsigned nov_mapinfo_services(const nov_store *store,
                              const nov_i16 *spob_syst,
                              nov_i16 syst_id);

/*
 * The map's "Ports:" line — the inhabited stellars of `syst_id`, joined
 * with ", ". Writes STR# 2002 [335] "None" when there are none.
 *
 * PE: FUN_004a51f0 — match, its bottom-bar port list (docs/re/map.md
 * §10.1); the PE also drops stellars its FUN_0046e3f0 rejects, which is
 * the same landability test nov_spob_can_land makes.
 */
int nov_mapinfo_ports(char *out,
                      size_t sz,
                      const nov_store *store,
                      const nov_i16 *spob_syst,
                      nov_i16 syst_id);

/*
 * The map's "Navigation Hazards:" line: gravity shear from any stellar
 * with a non-zero Gravity, then the system's asteroid density,
 * interference and murk, each with the PE's own three-way wording.
 * Joined with ", ", first letter capitalised, "None" when clear.
 *
 * PE: FUN_004a51f0 — match, its hazard chain and thresholds.
 */
int nov_mapinfo_hazards(char *out,
                        size_t sz,
                        const nov_store *store,
                        const nov_i16 *spob_syst,
                        const struct nov_syst *syst);

#ifdef __cplusplus
}
#endif

#endif /* NOV_MAPINFO_H */
