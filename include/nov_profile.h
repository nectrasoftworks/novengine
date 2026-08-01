#ifndef NOV_PROFILE_H
#define NOV_PROFILE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Frame profiler — clean-room port of PE FUN_0046fde0 / FUN_0046fe20 /
 * FUN_0046fe80.
 *
 * 64 named slots. Begin stamps a high-resolution counter and pushes the
 * slot onto a parent chain; End accumulates the elapsed time in
 * microseconds plus a call count and pops the chain. The PE keeps the
 * parent link in a per-slot array rather than a stack, so re-entering a
 * slot that is already open keeps its original parent — reproduced here.
 */

#define NOV_PROFILE_SLOTS 64
#define NOV_PROFILE_NAME 32 /* PE copies at most 0x1f chars plus the NUL */

void nov_profile_reset(void);
void nov_profile_register(int slot, const char *name);
void nov_profile_begin(int slot);
void nov_profile_end(int slot);

const char *nov_profile_name(int slot);
double nov_profile_total_us(int slot);
long nov_profile_count(int slot);
/*
 * Slot currently innermost, or -1.
 *
 * PE: none — accessor over the parent chain.
 */
int nov_profile_current(void);

/*
 * Human-readable dump of every slot with a non-zero count.
 *
 * TODO(RE): PE writes the same figures to profile.txt; the writer is not
 * located.
 */
void nov_profile_dump(void *fp);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PROFILE_H */
