#include "nov_rnd.h"

#include <stdlib.h>

static int (*g_rnd)(int);

/*
 * Install a deterministic generator. Tests use this to pin every roll in
 * the sim without touching the call sites.
 *
 * PE: none — test seam; the PE's generator is a fixed global
 * (FUN_004683b0 over the seed at DAT_007ccdd8) with no way to replace it.
 */
void nov_rnd_set(int (*fn)(int))
{
    g_rnd = fn;
}

/*
 * Uniform value in [0, n).
 *
 * The PE has NO `n <= 0` guard, and this comment used to claim one.
 * FUN_004683b0 treats the two out-of-range cases differently and neither
 * is a clamp:
 *
 *   if (param_1 == 0) { FUN_004eed40(&DAT_007ccdd8);
 *                       DAT_007ccdd8 += FUN_004d5e10(); }
 *
 * — zero is the generator's RESEED entry, the one call that moves the
 * stream discontinuously — and a negative bound falls through to
 * `(int)param_1 * (seed & 0xffff) >> 16`, returning a negative number.
 * Our clamp to 0 is a deliberate safety net, not a match; any port of a
 * PE call site that passes 0 meaning "reseed" will silently do nothing.
 *
 * The multiplier 0x41a7 is confirmed, as is an undocumented quirk:
 * `if ((DAT_007ccdd8 & 0xffff) == 0x8000) uVar2 = 0;`.
 *
 * PE: FUN_004683b0 [GameRandom] — close, the PE is a Lehmer/minstd
 * generator (multiplier 16807) seeded from the tick counter; ours is
 * libc rand() unless a generator has been installed, so the sequences
 * differ and the out-of-range behaviour differs as above.
 */
int nov_rnd(int n)
{
    if (n <= 0) {
        return 0;
    }
    if (g_rnd != NULL) {
        return g_rnd(n);
    }
    return rand() % n;
}
