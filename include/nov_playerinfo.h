#ifndef NOV_PLAYERINFO_H
#define NOV_PLAYERINFO_H

#include "nov_junk.h"
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The player-info screen's prose (PE FUN_0049c050 [PlayerInfoBuildText]
 * builds three text blobs; the honors list is nov_rank_honors_text).
 *
 * Both paragraphs here follow the PE's list grammar: entries join with
 * ", ", the last is preceded by "and" (STR# 2002 [392]), and with more
 * than two entries the PE emits the serial comma before it — so two
 * items read "A and B" and three read "A, B, and C".
 */

/*
 * "You are carrying …": every standard commodity and jünk stack aboard,
 * with its tonnage, then the free-space clause.
 *
 * Mission cargo is listed too, one entry per carrying mission, since
 * each mission owns its own tonnage rather than sharing the commodity
 * hold.
 *
 * PE: FUN_0049c050 — match, its first blob.
 */
int nov_playerinfo_cargo(char *out,
                         size_t sz,
                         const nov_store *store,
                         const nov_pilot *pilot,
                         const nov_junk_table *junk,
                         const struct nov_misn_log *missions);

/*
 * "You have …": the outfits aboard, folded by LCName, ordered by
 * DispWeight descending, counted in words — "a"/"an" for one (the PE
 * picks by the name's first letter), "two", "three", then digits.
 * Outfits flagged 0x2000 belong to the honors list instead and are
 * skipped here.
 *
 * PE: FUN_0049c050 — match, its second blob (bar the escort-count line,
 * which the caller adds).
 */
int nov_playerinfo_extras(char *out,
                          size_t sz,
                          const nov_store *store,
                          const nov_pilot *pilot);

/*
 * The names of every owned oütf carrying Flags 0x2000 — the honors the
 * PE appends to the rank list. Returns how many were written.
 *
 * PE: FUN_0049c050 — match, its third blob's outfit arm.
 */
int nov_playerinfo_honor_outfits(const nov_store *store,
                                 const nov_pilot *pilot,
                                 char names[][64],
                                 int max_names);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PLAYERINFO_H */
