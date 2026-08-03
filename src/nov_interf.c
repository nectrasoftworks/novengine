#include "nov_interf.h"

#include <stddef.h>

/*
 * PE: FUN_0046abb0 — match, the PE sums count x ModVal over every
 * ModType 24 outfit the player owns and clamps the total to +/-100
 * before the caller subtracts it.
 */
int nov_interf_mod_clamp(int total)
{
    if (total > NOV_INTERF_MOD_LIMIT) {
        return NOV_INTERF_MOD_LIMIT;
    }
    if (total < -NOV_INTERF_MOD_LIMIT) {
        return -NOV_INTERF_MOD_LIMIT;
    }
    return total;
}

/*
 * PE: FUN_0045d030 — match, the sÿst Interference at +0x96 minus the
 * outfit modifier, clamped to 0..100.
 */
int nov_interf_effective(int system_interference, int mod)
{
    int v = system_interference - nov_interf_mod_clamp(mod);

    if (v > 100) {
        v = 100;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

/*
 * PE: FUN_0045d030 — match, the whole four-line function: roll
 * GameRandom(100), blank when roll + 1 <= the effective interference.
 * 100 therefore blanks every frame and 0 never does.
 */
int nov_interf_blank(int system_interference, int mod, int (*roll100)(void))
{
    int v = nov_interf_effective(system_interference, mod);
    int roll;

    /*
     * The PE rolls UNCONDITIONALLY — GameRandom(100) is consumed even
     * when the effective interference is zero — so every RNG stream
     * downstream stays in step with the original in a quiet system.
     */
    roll = (roll100 != NULL) ? roll100() : 0;
    if (v <= 0) {
        return 0;
    }
    /* PE: GameRandom(100) + 1 <= v, so v == 100 always blanks. */
    return (roll + 1 <= v) ? 1 : 0;
}
