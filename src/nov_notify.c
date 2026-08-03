#include "nov_notify.h"

#include <stdarg.h>
#include <stdio.h>

static nov_notify_fn g_sink;

/*
 * PE: none — see nov_notify.h.
 */
void nov_notify_set(nov_notify_fn fn)
{
    g_sink = fn;
}

/*
 * PE: none — see nov_notify.h.
 */
void nov_notify(const char *fmt, ...)
{
    char line[256];
    va_list ap;

    if (g_sink == NULL || fmt == NULL) {
        return;
    }
    va_start(ap, fmt);
    (void)vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    g_sink(line);
}
