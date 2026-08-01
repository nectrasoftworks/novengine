#ifndef NOV_PEMAP_H
#define NOV_PEMAP_H

#include "nov_ditl.h"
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

/*
 * Mission markers on the star map. The PE fills a 32-entry array from
 * the 16 active mission slots.
 *
 * mïsn Flags (+0x55) bits it reads:
 *   0x0002  keep this mission off the map entirely
 *   0x0200  also mark the mission's ship system
 */
#define NOV_PE_MAP_MISN_MARKERS 32
#define NOV_PE_MISN_FLAG_HIDE_ON_MAP 0x0002u
#define NOV_PE_MISN_FLAG_MARK_SHIP_SYST 0x0200u

typedef struct nov_pe_misn_slot {
    int      active;     /* the slot is in use */
    int      ret_active; /* its second byte: the return leg is live */
    int      dest_spob;  /* mïsn +0x00, -1 for none */
    int      ret_spob;   /* mïsn +0x04, -1 for none */
    unsigned flags;      /* mïsn +0x55 */
    int      ship_count; /* mïsn +0x06 */
    int      ship_syst;  /* mïsn +0x10, -1 for none */
} nov_pe_misn_slot;

/*
 * Collect the systems to mark, writing at most `max` of them to `out`
 * and returning how many were written.
 *
 * `spob_syst` maps a stellar id to its system, or -1 when the stellar is
 * not yet known to the player — the PE checks the stellar's known byte
 * before reading its system, so an unexplored destination is silently
 * skipped rather than marked.
 *
 * The return stellar OVERWRITES the destination rather than adding a
 * second marker. A mission with both marks only where you are going
 * back to, never where you are going first. That reads like an oversight
 * and it is what the PE does.
 *
 * PE: FUN_004aa980 [MapCollectMissionSystems] — match.
 */
int nov_pe_map_mission_systems(const nov_pe_misn_slot *slots,
                               int n,
                               int (*spob_syst)(void *ctx, int spob_id),
                               void *ctx,
                               int *out,
                               int max);

/*
 * The three services the star map's info panel lists under "Services:",
 * in the order FUN_004682d0 takes them. Each maps to a spöb Flags1 bit,
 * and the mapping is by argument rather than by bit position, so it has
 * to be written down.
 */
typedef enum nov_pe_service {
    NOV_PE_SERVICE_TRADING = 0,   /* Flags1 0x0002, STR# 150 0x149 */
    NOV_PE_SERVICE_OUTFITTING = 1, /* Flags1 0x0004, 0x14a */
    NOV_PE_SERVICE_SHIPYARD = 2   /* Flags1 0x0008, 0x14b */
} nov_pe_service;

/*
 * Does any stellar in this system offer `service`?
 *
 * `stellars` is the system's slots and `destroyed` the matching
 * destroyed-state flags (pass NULL for all intact). A stellar counts
 * only when it is a port by nov_spob_is_port_state — so a hypergate
 * with the shipyard bit set, or a planet you have blown up, offers
 * nothing.
 *
 * This walks ALL SIXTEEN slots. That is worth stating next to its
 * neighbours, because the PE is not consistent about it: the landable
 * test (FUN_00468af0) reads four slots, the legal-status panel's
 * domination count reads three, and this reads sixteen. Same array,
 * same file, three different bounds — so the star map can report a
 * shipyard in a system it simultaneously paints as having nothing to
 * land on.
 *
 * PE: FUN_004682d0 — match.
 */
int nov_pe_syst_has_service(const nov_spob *const *stellars,
                            const int *destroyed,
                            int count,
                            nov_pe_service service);

/*
 * Does any stellar in this system trade `commodity`? Same walk, and the
 * stellar must additionally carry Flags1 0x0002 (a commodity exchange)
 * before its trade level is consulted.
 *
 * `trades` answers "does this stellar deal in that commodity", which in
 * the PE is FUN_00469d30 reading the spöb's flags; pass NULL to accept
 * any stellar with the exchange bit.
 *
 * PE: FUN_00468210 — match.
 */
int nov_pe_syst_trades(const nov_spob *const *stellars,
                       const int *destroyed,
                       int count,
                       int commodity,
                       int (*trades)(const nov_spob *sp, int commodity));

/*
 * The star map's colour table, built once at FUN_004ad7c0 into the run of
 * RGBColors at DAT_00733b2c. Mac RGBColor components are 16-bit, so these
 * are stored as the PE stores them; nov_pe_map_color_rgb8 narrows.
 *
 * Slot 5 is the odd one: FUN_004ad7c0 writes every other slot and leaves
 * that one alone, so it is whatever the previous occupant of that memory
 * was until something else fills it. It is marked rather than invented.
 *
 * The four greens are a ramp, and so are the greys — which is the shape
 * of the map: how well a government knows you in green, how little you
 * know about a system in grey. map.md already had slot 6 (0xc000 light
 * grey) as the "no landable stellar" colour; the rest are its neighbours.
 */
typedef struct nov_pe_rgb {
    unsigned short r;
    unsigned short g;
    unsigned short b;
} nov_pe_rgb;

#define NOV_PE_MAP_COLORS 13
#define NOV_PE_MAP_COLOR_UNSET 5

extern const nov_pe_rgb nov_pe_map_color[NOV_PE_MAP_COLORS];

/*
 * Slot `i` as 8-bit components. Returns 0 and leaves the outputs alone
 * for an out-of-range index or the uninitialised slot.
 *
 * PE: FUN_004ad7c0 — subset, the table it builds; the PE hands its
 * RGBColors to the Toolbox at 16 bits and never narrows them.
 */
int nov_pe_map_color_rgb8(int i,
                          unsigned char *r,
                          unsigned char *g,
                          unsigned char *b);

/*
 * The star map's six buttons, in the order FUN_0049eef0 returns them, and
 * the DITL 2000 item each one is. The item numbers are not contiguous and
 * not in step with the ordinals, so the mapping has to be written down.
 */
#define NOV_PE_MAP_BUTTONS 6
extern const int nov_pe_map_button_item[NOV_PE_MAP_BUTTONS];

/*
 * Which map button is under (x, y), or -1.
 *
 * `enabled` is indexed by ordinal. Ordinals 1, 2 and 3 are the only ones
 * the PE gates — 0, 4 and 5 are hit whatever `enabled` says, because the
 * PE simply does not test a flag for them. Passing an all-zero `enabled`
 * therefore still returns 0, 4 or 5, which is the PE's behaviour and not
 * an oversight here.
 *
 * Later items win: the PE tests all six in order and lets each hit
 * overwrite the last, so overlapping rects resolve to the highest
 * ordinal rather than the first match.
 *
 * PE: FUN_0049eef0 [MapButtonsHitTest] — subset, the hit test; the PE
 * goes on to run a press-and-hold tracking loop from the same rects.
 */
int nov_pe_map_button_hit(const nov_ditl *d,
                          const int enabled[NOV_PE_MAP_BUTTONS],
                          int x,
                          int y);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PEMAP_H */
