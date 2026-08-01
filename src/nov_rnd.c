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
 * PE: FUN_004683b0 [GameRandom] — close, the PE is a Lehmer/minstd
 * generator (multiplier 16807) seeded from the tick counter; ours is
 * libc rand() unless a generator has been installed, so sequences differ
 * even though the range and the n <= 0 guard match.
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
