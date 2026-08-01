#ifndef NOV_PEMAP_H
#define NOV_PEMAP_H

#include "nov_spob.h"
#include "nov_syst.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Star-map predicates lifted from the PE. See docs/re/map.md.
 *
 * Nothing in the engine calls these yet; nov_mapui still colours its dots
 * its own way. They are here so the rule is written down as the PE has it
 * rather than as it looks from a screenshot.
 */

/*
 * How many stellar slots the PE's landable test actually reads.
 *
 * Four. Not sixteen. FUN_00468af0 loops `CMP DX,0x3 / JLE`, so a system
 * whose only spaceport sits in slot 5 or later is reported as having none
 * and the star map paints it the uninhabited grey. Nothing else in the
 * engine shares this bound — the system itself still runs all sixteen
 * stellars — so it is a display quirk, and reproducing it means writing
 * the four down rather than reaching for NOV_SYST_MAX_STELLARS.
 */
#define NOV_PE_MAP_LANDABLE_SLOTS 4

/*
 * Does this stellar count as somewhere you could put down? The PE wants
 * a spöb that is neither uninhabited (Flags 0x0020) nor a hypergate or
 * wormhole (Flags2 0x1000 / 0x2000, tested together as 0x3000).
 *
 * Note what it does NOT test: CanLand (Flags 0x0001). A stellar with the
 * landing bit clear but the uninhabited bit also clear still counts here,
 * which is why the map can show a system as inhabited that you cannot
 * actually land in.
 *
 * PE: FUN_00468af0 — subset, the per-stellar half of its loop.
 */
int nov_pe_stellar_is_port(const nov_spob *sp);

/*
 * Whether the system has any landable stellar, by the map's reckoning.
 * `stellars` is indexed by the system's own stellar slot and may hold
 * NULL for an empty or unresolved slot; `count` is how many entries are
 * valid. Only the first NOV_PE_MAP_LANDABLE_SLOTS are consulted however
 * many are passed.
 *
 * PE: FUN_00468af0 [HasLandableStellar] — match.
 */
int nov_pe_syst_has_landable(const nov_spob *const *stellars, int count);

/*
 * The duplicate-group leader for a system: sÿst +0xba when set, else the
 * system itself. -1 in, -1 out.
 *
 * `leader` is the system's own group-leader field. We keep it as an
 * argument rather than a nov_syst member because our galaxy collapses
 * duplicate groups by galaxy position at load time (nov_galaxy.c) and so
 * never stores one; a caller that has the raw resource can still ask.
 *
 * PE: FUN_0046b9b0 [SystGroupLeader] — match.
 */
nov_i16 nov_pe_syst_group_leader(nov_i16 syst_id, nov_i16 leader);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PEMAP_H */
