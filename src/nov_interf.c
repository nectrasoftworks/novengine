#include "nov_interf.h"

#include <stddef.h>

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

int nov_interf_blank(int system_interference, int mod, int (*roll100)(void))
{
    int v = nov_interf_effective(system_interference, mod);
    int roll;

    if (v <= 0) {
        return 0; /* no static at all: the roll can never land */
    }
    roll = (roll100 != NULL) ? roll100() : 0;
    /* PE: GameRandom(100) + 1 <= v, so v == 100 always blanks. */
    return (roll + 1 <= v) ? 1 : 0;
}
