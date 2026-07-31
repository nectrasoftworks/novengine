#include "nov_rnd.h"

#include <stdlib.h>

static int (*g_rnd)(int);

void nov_rnd_set(int (*fn)(int))
{
    g_rnd = fn;
}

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
