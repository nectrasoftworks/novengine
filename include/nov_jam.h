#ifndef NOV_JAM_H
#define NOV_JAM_H

#include "nov_govt.h"
#include "nov_ship.h"
#include "nov_types.h"
#include "nov_weap.h"

#ifdef __cplusplus
extern "C" {
#endif

struct nov_store;

/*
 * Jamming — guided weapons versus a target's electronic countermeasures.
 *
 * Bible, gövt InhJam1-4: "the government's inherent jamming ability for
 * each of the four jamming types, from 0 to 100%."
 *
 * Bible, wëap JamVuln1-4: "the weapon's vulnerability to the four
 * different types of jamming, from 0 to 100%. Ignored if the weapon is
 * not a guided weapon."
 *
 * Bible, oütf ModTypes 33-36: "Jamming Type 1-4 — amount of jamming to
 * add or subtract."
 *
 * CE makes the four types concrete: the IR, Radar, Gravimetric and EW
 * missiles are each 100% vulnerable to type 1, 2, 3 and 4 respectively,
 * so a government's InhJam profile decides which missiles trouble it.
 *
 * The PE's mechanism (FUN_0041fd30 spawn, FUN_00431530 steering): each
 * shot is stamped at spawn with one fixed draw per type, rnd(JamVuln+1),
 * and every frame the steering tests `100 - draw < strength`. So whether
 * a given target's jamming defeats a given shot is decided the moment
 * the shot is fired; only which target it is chasing can change the
 * answer. A jammed seeker with Seeker 0x0010 turns away, without it it
 * flies straight on; Seeker 0x8000 is not an alternative outcome but an
 * independent 1-in-500 per-frame chance, while jammed, of retargeting
 * the ship that fired it.
 */

enum { NOV_JAM_TYPES = 4 };

/* What a jammed seeker does — Bible Seeker flags. */
typedef enum nov_jam_result {
    NOV_JAM_NONE = 0,  /* not jammed; keep tracking */
    NOV_JAM_LOSE_LOCK, /* stops seeking, flies on ballistically */
    NOV_JAM_TURN_AWAY  /* Seeker 0x0010 */
} nov_jam_result;

/*
 * A ship's jamming strength per type, written to `out` as four
 * percentages: gövt InhJam seeds it, every ModType 33-36 slot among the
 * hull class's default outfits adds its ModVal (once per slot, however
 * many copies the class carries), gövt Flags 0x0080 halves the total —
 * for EVERY non-player ship; the Bible says freighters, the PE does not
 * ask the AiType — and the result clamps to 0..100. `cls` and `store`
 * may be NULL to skip the outfit walk. The PE also answers 0 for a
 * disabled ship; that lives with the caller, which knows the target.
 *
 * PE: FUN_00464810 — match, less its per-ship cache.
 */
void nov_jam_strength(const nov_govt *g,
                      const nov_ship_class *cls,
                      const struct nov_store *store,
                      int *out);

/*
 * Does a stamped draw lose to a jamming strength? The PE's exact test:
 * a zero draw never loses (an invulnerable weapon draws 0), otherwise
 * the draw and the strength must clear 100 together.
 *
 * PE: FUN_00431530 — match, its per-type comparison.
 */
int nov_jam_hit(int draw, int strength);

/*
 * First jamming type whose draw loses decides the outcome: Seeker
 * 0x0010 turns the shot away, anything else loses its lock. The
 * attack-parent chance (Seeker 0x8000) is rolled by the caller on top —
 * it is not an alternative to these.
 *
 * PE: FUN_00431530 — match, its jam loop.
 */
nov_jam_result nov_jam_check(const int *draws,
                             nov_u16 seeker,
                             const int *jam);

#ifdef __cplusplus
}
#endif

#endif /* NOV_JAM_H */
