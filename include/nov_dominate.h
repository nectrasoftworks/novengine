#ifndef NOV_DOMINATE_H
#define NOV_DOMINATE_H

#include "nov_spob.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Planetary domination — clean-room port of the "demand tribute" branch of
 * the stellar comm dialog, PE FUN_00480030 (menu option 3), plus the
 * defender launch FUN_00421fd0.
 *
 * The exchange is a small state machine per stellar:
 *
 *   demand -> too weak            combat rating below 12800; they laugh
 *   demand -> defiant + launch    a wave of the defence fleet scrambles
 *   demand -> defiant             a wave is already out; fight it first
 *   demand -> surrender           fleet spent and none deployed: dominated
 *   demand (while dominated)      -> released
 *
 * Every demand also costs you: the PE drops your legal record in the
 * system below the stellar's MinStatus so you can no longer land, and
 * charges the "kill" crime against the owning government once, then five
 * more times when a wave launches or the stellar surrenders. Those live in
 * the caller because they need the legal tables; nov_dom_demand reports
 * which of them to apply.
 */

typedef enum nov_dom_result {
    /* Flags2 0x0020 "always dominated": the PE skips the whole branch. */
    NOV_DOM_NONE = 0,
    /* Combat rating below NOV_DOM_MIN_RATING. */
    NOV_DOM_TOO_WEAK,
    /* Refused, and `launch` ships of the defence fleet just scrambled. */
    NOV_DOM_DEFIANT,
    /* Refused; the previous wave is still alive, so nothing new launches. */
    NOV_DOM_WAVE_OUT,
    /* The fleet is spent and none are deployed: the stellar is yours. */
    NOV_DOM_SURRENDER,
    /* A second demand on a stellar you already hold releases it. */
    NOV_DOM_RELEASED
} nov_dom_result;

/*
 * The PE ignores the demand with a laugh while the player's combat rating
 * is under 0x3200. This is the accumulated rating (chär Kills plus every
 * kill since), not the ship's Strength.
 */
#define NOV_DOM_MIN_RATING 0x3200

typedef struct nov_dom_state {
    int     dominated;  /* the player holds this stellar */
    nov_i16 fleet_left; /* ships still waiting to launch */
    /*
     * A launched wave is still alive. The PE keeps this as a byte set by
     * the defender launch and cleared once its ships are gone; we derive
     * it from the live NPC list instead, which cannot desync.
     */
    int     wave_out;
    /*
     * The player has demanded tribute and been refused. Bible Flags2
     * 0x0200: a stellar weapon so flagged "will only fire when provoked
     * (i.e. only when the player is trying to dominate it)".
     */
    int     provoked;
    float   reload;     /* seconds until the stellar weapon can fire again */
} nov_dom_state;

/* Reset a stellar to its authored state (Flags2 0x0020 starts dominated). */
void nov_dom_init(nov_dom_state *st, const nov_spob *sp);

/*
 * Run one "demand tribute". `combat_rating` is the player's; `wave_out`
 * says whether any of this stellar's defenders are currently alive.
 *
 * On NOV_DOM_DEFIANT *out_launch holds how many ships to spawn now: the
 * whole remaining fleet when DefCount is a plain count, else one wave
 * (DefCount % 10), never more than the fleet has left.
 *
 * PE: FUN_00480030 — close, the PE launches the wave itself through
 * FUN_00421fd0.
 */
nov_dom_result nov_dom_demand(nov_dom_state *st,
                              const nov_spob *sp,
                              int combat_rating,
                              int wave_out,
                              int *out_launch);

/*
 * The daily tribute payout of a stellar you hold. Bible: "-1 or 0 means
 * the default amount (1000 credits x Tech Level)" — already expanded by
 * the spöb parser, so this is just the field, floored at zero.
 *
 * PE: FUN_00423540 — subset, the per-stellar payout.
 */
int nov_dom_tribute(const nov_spob *sp);

/*
 * The legal-record penalty a demand carries. Returns 1 and writes the new
 * record when the PE would lower it: MinStatus is applied only when it is
 * at or below your current standing and is neither of the two sentinels
 * (-32767 "ignored", 32767 "never"), and it lands one point below, so the
 * stellar that would have let you land no longer will.
 *
 * PE: FUN_00480030 — subset, the MinStatus drop.
 */
int nov_dom_status_penalty(const nov_spob *sp, int legal_now, int *out_legal);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DOMINATE_H */
