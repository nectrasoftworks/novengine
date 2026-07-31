#include "nov_log.h"

#include <stdarg.h>
#include <stdio.h>

static int g_level = NOV_LOG_NORMAL;

int nov_log_level(void)
{
    return g_level;
}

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
