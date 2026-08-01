#ifndef NOV_INTERF_H
#define NOV_INTERF_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Sensor interference — the static that makes a system's radar unusable.
 *
 * Bible, sÿst Interference: "how thick the static in the system should
 * be. 0 is no static, 100 is complete sensor blackout."
 *
 * Bible, oütf ModType 24: "subtracts the value in ModVal from the current
 * star system's Interference value when calculating how fuzzy to make the
 * radar scanner."
 *
 * PE RadarInterferenceTick 0045d030 rolls once per frame:
 *
 *   v = clamp(Interference - mod, 0, 100)
 *   blank = (GameRandom(100) + 1 <= v)
 *
 * so 100 blanks every frame (the Bible's "complete sensor blackout") and
 * 0 never blanks. The modifier itself is summed as count x ModVal over
 * the player's outfits and clamped to +/-100 (PE 0046abb0), which is why
 * a negative ModVal can make a system worse rather than better.
 */

#define NOV_INTERF_MOD_LIMIT 100

/* Clamp an accumulated ModType 24 total the way PE 0046abb0 does. */
int nov_interf_mod_clamp(int total);

/* The effective interference after the modifier, clamped to 0..100. */
int nov_interf_effective(int system_interference, int mod);

/*
 * 1 when the radar is blanked this frame. `roll100` must return [0,100);
 * pass the game RNG.
 *
 * PE: FUN_0045d030 — match.
 */
int nov_interf_blank(int system_interference, int mod, int (*roll100)(void));

#ifdef __cplusplus
}
#endif

#endif /* NOV_INTERF_H */
