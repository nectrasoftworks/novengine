#include "nov_scriptfx.h"

#include <stddef.h>

static nov_scriptfx g_fx;
static int g_installed;

/*
 * PE: none — see nov_scriptfx.h.
 */
void nov_scriptfx_set(const nov_scriptfx *fx)
{
    if (fx == NULL) {
        g_installed = 0;
        return;
    }
    g_fx = *fx;
    g_installed = 1;
}

/*
 * PE: none — see nov_scriptfx.h.
 */
const nov_scriptfx *nov_scriptfx_get(void)
{
    return g_installed ? &g_fx : NULL;
}
