#ifndef NOV_MAPINFO_H
#define NOV_MAPINFO_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

#endif /* NOV_MAPINFO_H */
