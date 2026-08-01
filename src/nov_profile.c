#define _POSIX_C_SOURCE 199309L
#ifdef __APPLE__
/* Strict POSIX-1993 hides snprintf (POSIX 2001) in Darwin headers. */
#define _DARWIN_C_SOURCE
#endif
#include "nov_profile.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static struct {
    char   name[NOV_PROFILE_SLOTS][NOV_PROFILE_NAME];
    double start[NOV_PROFILE_SLOTS];
    double total[NOV_PROFILE_SLOTS];
    long   count[NOV_PROFILE_SLOTS];
    int    parent[NOV_PROFILE_SLOTS];
    int    current;
    int    inited;
} g_prof;

/*
 * Microseconds from a monotonic clock.
 *
 * PE: none — clock seam; PE stamps its own counter inside Begin/End.
 */
static double now_us(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return 0.0;
    }
    return (double)ts.tv_sec * 1000000.0 + (double)ts.tv_nsec / 1000.0;
}

/*
 * Lazy init, so a caller that profiles before main() has registered its
 * slots still gets a sane table.
 *
 * PE: none — PE's slot arrays are zero-initialised statics.
 */
static void ensure(void)
{
    if (!g_prof.inited) {
        nov_profile_reset();
    }
}

/*
 * Clear every slot and the parent chain.
 *
 * PE: none — engine init; PE's tables start zeroed and are never reset.
 */
void nov_profile_reset(void)
{
    int i;

    memset(&g_prof, 0, sizeof(g_prof));
    for (i = 0; i < NOV_PROFILE_SLOTS; i++) {
        g_prof.parent[i] = -1;
    }
    g_prof.current = -1;
    g_prof.inited = 1;
}

/*
 * Name a slot.
 *
 * PE: FUN_0046fde0 [ProfileRegister] — match.
 */
void nov_profile_register(int slot, const char *name)
{
    ensure();
    if (slot < 0 || slot >= NOV_PROFILE_SLOTS || name == NULL) {
        return;
    }
    /* PE copies at most 0x1f characters into a 0x20-byte slot. */
    snprintf(g_prof.name[slot], NOV_PROFILE_NAME, "%s", name);
}

/*
 * Stamp the counter and push the slot onto the parent chain.
 *
 * PE: FUN_0046fe20 [ProfileBegin] — match.
 */
void nov_profile_begin(int slot)
{
    ensure();
    if (slot < 0 || slot >= NOV_PROFILE_SLOTS) {
        return;
    }
    g_prof.start[slot] = now_us();
    /*
     * PE only records a parent when this slot has none yet, so a slot
     * re-entered while already open keeps the parent it first saw.
     */
    if (g_prof.current != -1 && g_prof.parent[slot] == -1) {
        g_prof.parent[slot] = g_prof.current;
    }
    g_prof.current = slot;
}

/*
 * Accumulate the elapsed microseconds and the call count, then pop.
 *
 * PE: FUN_0046fe80 [ProfileEnd] — match.
 */
void nov_profile_end(int slot)
{
    ensure();
    if (slot < 0 || slot >= NOV_PROFILE_SLOTS) {
        return;
    }
    g_prof.total[slot] += now_us() - g_prof.start[slot];
    g_prof.count[slot]++;
    if (g_prof.current == slot) {
        g_prof.current = g_prof.parent[slot];
    }
}

/* PE: none — accessor; PE reads its slot arrays directly. */
const char *nov_profile_name(int slot)
{
    ensure();
    if (slot < 0 || slot >= NOV_PROFILE_SLOTS) {
        return "";
    }
    return g_prof.name[slot];
}

/* PE: none — accessor; PE reads its slot arrays directly. */
double nov_profile_total_us(int slot)
{
    ensure();
    if (slot < 0 || slot >= NOV_PROFILE_SLOTS) {
        return 0.0;
    }
    return g_prof.total[slot];
}

/* PE: none — accessor; PE reads its slot arrays directly. */
long nov_profile_count(int slot)
{
    ensure();
    if (slot < 0 || slot >= NOV_PROFILE_SLOTS) {
        return 0;
    }
    return g_prof.count[slot];
}

/* PE: none — accessor over the parent chain Begin/End maintain. */
int nov_profile_current(void)
{
    ensure();
    return g_prof.current;
}

/*
 * Every slot with a non-zero count, one line each.
 *
 * TODO(RE): PE writes the same figures to profile.txt; the writer is not
 * located. Finding the "profile.txt" string reference and the function
 * that formats around it would settle both the file and the column order.
 */
void nov_profile_dump(void *fp)
{
    FILE *f = (fp != NULL) ? (FILE *)fp : stdout;
    int i;

    ensure();
    fprintf(f, "profile (us total, calls, us/call)\n");
    for (i = 0; i < NOV_PROFILE_SLOTS; i++) {
        if (g_prof.count[i] == 0) {
            continue;
        }
        fprintf(f, "  %-24s %12.1f %8ld %10.2f\n",
                g_prof.name[i][0] ? g_prof.name[i] : "(unnamed)",
                g_prof.total[i], g_prof.count[i],
                g_prof.total[i] / (double)g_prof.count[i]);
    }
}
