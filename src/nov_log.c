#include "nov_log.h"

#include <stdarg.h>
#include <stdio.h>

static int g_level = NOV_LOG_NORMAL;

/*
 * Current verbosity.
 *
 * PE: none — engine plumbing. The PE writes its progress lines
 * unconditionally to debuglog.txt (FUN_00416100) and has no level knob.
 */
int nov_log_level(void)
{
    return g_level;
}

/*
 * Clamp and set the verbosity; the tools drop to QUIET so their output
 * stays machine-readable.
 *
 * PE: none — engine plumbing, see nov_log_level.
 */
void nov_log_set_level(int level)
{
    if (level < NOV_LOG_QUIET) {
        level = NOV_LOG_QUIET;
    }
    if (level > NOV_LOG_NORMAL) {
        level = NOV_LOG_NORMAL;
    }
    g_level = level;
}

/*
 * Print one progress line, unless the level says otherwise.
 *
 * PE: none — the PE's equivalent is the debuglog.txt writer threaded
 * through FUN_00416100 ("loading sounds", "opening last pilot file");
 * this goes to stdout and is a seam, not a port.
 */
void nov_log(const char *fmt, ...)
{
    va_list ap;

    if (g_level < NOV_LOG_NORMAL || fmt == NULL) {
        return;
    }
    va_start(ap, fmt);
    (void)vprintf(fmt, ap);
    va_end(ap);
}
