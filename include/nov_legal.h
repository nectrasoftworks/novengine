#ifndef NOV_LEGAL_H
#define NOV_LEGAL_H

#include "nov_govt.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Per-system legal record — clean-room port of PE `FUN_00467140`
 * (propagation) and `FUN_00466fc0` (entry point called from
 * ApplyShotDamage 004192d0). docs/re/legal-record.md.
 *
 * PE keeps one i16 per system in DAT_00733bc8 (not one global number), and a
 * crime committed in one system spreads outward: the victim's own government
 * reacts fully, allies partially, enemies *approve*, and neighbouring systems
 * get a decayed share.
 */
enum { NOV_LEGAL_MAX_SYST = 2048 };

/* PE clamp (32000 / -32000, stored as 0x8300 for the low bound). */
#define NOV_LEGAL_MAX 32000
#define NOV_LEGAL_MIN (-32000)

/* Cross-government scale factors (PE doubles). */
#define NOV_LEGAL_CROSS_SCALE 0.5   /* DAT_005757c8: allies / enemies */
#define NOV_LEGAL_INDEP_SCALE 0.25  /* DAT_005757f0: uninhabited space */
#define NOV_LEGAL_HOP_DECAY   0.65  /* DAT_005757e8: per hyperlink hop */

/*
 * Crime kinds — index into the government's penalty table
 * (PE runtime govt+0x48 + kind*2, i.e. the Bible penalty fields in order).
 */
typedef enum nov_legal_crime {
    NOV_CRIME_SMUGGLE = 0,
    NOV_CRIME_DISABLE = 1,
    NOV_CRIME_BOARD = 2,
    NOV_CRIME_KILL = 3,
    NOV_CRIME_SHOOT = 4
} nov_legal_crime;

typedef struct nov_legal {
    nov_i16 rec[NOV_LEGAL_MAX_SYST];
    nov_u8  seen[NOV_LEGAL_MAX_SYST]; /* PE DAT_007cc590 recursion guard */
} nov_legal;

/*
 * System topology the propagation walks. Supplied by the caller so this
 * module stays independent of world/store loading; entries with govt < -1
 * are treated as absent.
 */
typedef struct nov_legal_syst {
    nov_i16 govt;                                  /* syst government, -1 indep */
    nov_i16 links[16];                             /* hyperlinked system ids */
    int     inhabited;                             /* PE syst+0x1eb */
    /*
     * Duplicate-position group (PE +0xba head / +0xb8 chain): systems
     * sharing one galaxy x,y. -1 when the system stands alone. The
     * flood fill lands its penalty on every member of the group.
     */
    nov_i16 dup_head;
    nov_i16 dup_next;
} nov_legal_syst;

typedef struct nov_legal_map {
    nov_legal_syst syst[NOV_LEGAL_MAX_SYST];
    int            count;
} nov_legal_map;

void nov_legal_map_init(nov_legal_map *m);
/* Populate the map from every sÿst in the store. Returns systems found. */
int nov_legal_map_load(nov_legal_map *m, const nov_store *store);

/*
 * Reset all records to each system government's Bible InitialRec
 * ("the player's initial legal record in systems controlled by this govt").
 *
 * PE: Bible gövt InitialRec — match.
 */
void nov_legal_init(nov_legal *l,
                    const nov_legal_map *map,
                    const nov_govt_table *govts);

nov_i16 nov_legal_get(const nov_legal *l, nov_i16 syst_id);
void nov_legal_set(nov_legal *l, nov_i16 syst_id, int value);

/* Penalty magnitude for a crime against `govt` (0 when unknown). */
int nov_legal_penalty(const nov_govt_table *govts, nov_i16 govt, int crime);

/*
 * Apply a crime committed in `syst_id` against `victim_govt`.
 * Walks hyperlinks, decaying by NOV_LEGAL_HOP_DECAY each hop, and adjusts
 * every reached system's record by the government-relative signed penalty.
 * Returns the number of systems whose record changed.
 *
 * PE: FUN_00466fc0 — subset, the record half.
 */
int nov_legal_apply(nov_legal *l,
                    const nov_legal_map *map,
                    const nov_govt_table *govts,
                    nov_i16 syst_id,
                    nov_i16 victim_govt,
                    int crime);

/*
 * Police scan outcome (Bible ScanFine + CrimeTol, PE interceptor Inspect
 * order). `contraband` is 1 when the player carries illegal, non-mission
 * cargo. Returns the credits taken (0 = warning only) and sets *out_attack
 * when the government is already hostile enough to open fire instead.
 *
 * PE: FUN_00401800 — subset, the ScanFine / CrimeTol arithmetic.
 */
int nov_legal_scan_fine(const nov_govt_table *govts,
                        nov_i16 govt,
                        int legal_record,
                        int contraband,
                        int player_credits,
                        int *out_attack);

/*
 * Signed record delta for one system (positive = record improves).
 * Exposed for tests: PE decides this per system from the government
 * relationship before subtracting it from the record.
 *
 * PE: FUN_00467140 — match.
 */
double nov_legal_delta(const nov_govt_table *govts,
                       nov_i16 syst_govt,
                       nov_i16 victim_govt,
                       int crime,
                       double scale);

/*
 * Standing with a government, as the star map and the player-info panel
 * name it. Returns an index; STR# 134 entry (index + 1) is the wording.
 *
 * The ladder is CrimeTol scaled by powers of four, and it is not
 * symmetric: the criminal side has one more rung than the citizen side
 * because it starts at -CrimeTol where the citizen side starts at
 * +4*CrimeTol. So "any offence at all" gets its own name and "any good
 * deed at all" does not.
 *
 *   record < -4096*T  9  Public Enemy        record > 1024*T  15
 *   record < -1024*T  8  Hunted Fugitive     record >  256*T  14
 *   record <  -256*T  7  Fugitive            record >   64*T  13
 *   record <   -64*T  6  Wanted Criminal     record >   16*T  12
 *   record <   -16*T  5  Criminal            record >    4*T  11
 *   record <    -4*T  4  Offender            record >      0  10
 *   record <      -T  3  Minor Offender
 *   record <       0  2  No Convictions
 *   record ==      0  1  No Record
 *
 * Two overrides sit on top, in this order. Dominating any stellar in the
 * system replaces the whole thing: 16 when some stellar is still free,
 * 17 when none is. And a government with Flags 0x0001 (xenophobic) gives
 * 0, which the PE renders from STR# 2002 rather than this table.
 *
 * `crime_tol` is the government's CrimeTol; the PE substitutes govt 0's
 * when the system's government id is out of range. `dominated` and
 * `undominated` count the system's stellars — and the PE counts only the
 * FIRST THREE slots, the same short-slot habit as FUN_00468af0.
 *
 * PE: FUN_00468d90 — match.
 */
enum {
    NOV_LEGAL_STATUS_XENOPHOBIC = 0,
    NOV_LEGAL_STATUS_NO_RECORD = 1,
    NOV_LEGAL_STATUS_WORST_CRIMINAL = 9,
    NOV_LEGAL_STATUS_BEST_CITIZEN = 15,
    NOV_LEGAL_STATUS_DOM_PARTIAL = 16,
    NOV_LEGAL_STATUS_DOM_TOTAL = 17
};

/* The PE reads only this many stellar slots when counting domination. */
#define NOV_LEGAL_STATUS_DOM_SLOTS 3

int nov_legal_status_index(int record,
                           int crime_tol,
                           int dominated,
                           int undominated,
                           int govt_xenophobic);

#ifdef __cplusplus
}
#endif

#endif /* NOV_LEGAL_H */
