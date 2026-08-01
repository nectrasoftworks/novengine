#ifndef NOV_JAM_H
#define NOV_JAM_H

#include "nov_govt.h"
#include "nov_types.h"
#include "nov_weap.h"

#ifdef __cplusplus
extern "C" {
#endif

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
 * A jammed seeker then behaves per the weapon's Seeker flags: 0x0010
 * "turns away if jammed", 0x8000 "may attack parent ship if jammed";
 * with neither it simply loses its lock.
 */

enum { NOV_JAM_TYPES = 4 };

/* What a jammed seeker does — Bible Seeker flags. */
typedef enum nov_jam_result {
    NOV_JAM_NONE = 0,   /* not jammed; keep tracking */
    NOV_JAM_LOSE_LOCK,  /* stops seeking, flies on ballistically */
    NOV_JAM_TURN_AWAY,  /* Seeker 0x0010 */
    NOV_JAM_ATTACK_PARENT /* Seeker 0x8000 */
} nov_jam_result;

/*
 * A ship's jamming strength per type. Bible gövt Flags 0x0080:
 * "Freighters (i.e. AiTypes 1 and 2) for this particular government have
 * 50% of the standard InherentJam value for warships (AiType 3) of the
 * same government." `ai_type` is the ship's, and `out` receives four
 * percentages.
 *
 * PE: Bible gövt InhJam1-4 and Flags 0x0080 — match.
 */
void nov_jam_from_govt(const nov_govt *g, int ai_type, int *out);

/*
 * Whether a shot of `w` fired at a target with jamming profile `jam` is
 * defeated. `roll100` must return a value in [0,100); pass the game RNG.
 * Each type is rolled independently — the effective chance for a type is
 * min(JamVuln, jamming), since a weapon that is not vulnerable to a type
 * cannot be stopped by it however strong it is.
 *
 * PE: Bible wëap Seeker flags 0x0010 and 0x8000 — match; the min() is
 * this engine's reading, see the TODO(RE) on nov_jam_chance.
 */
nov_jam_result nov_jam_check(const nov_weap *w,
                             const int *jam,
                             int (*roll100)(void));

/* The per-type chance a weapon is defeated: min(JamVuln, jamming). */
int nov_jam_chance(const nov_weap *w, const int *jam, int type);

#ifdef __cplusplus
}
#endif

#endif /* NOV_JAM_H */
