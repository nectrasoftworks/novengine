#ifndef NOV_PLAYERINFO_H
#define NOV_PLAYERINFO_H

#include "nov_junk.h"
#include "nov_escort.h"
#include "nov_misn.h"
#include "nov_rank.h"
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
 * hold. An empty hold says so in the PE's words — STR# 2002 [269], or
 * [268] when `fleet_holds` says the escorts have holds of their own to
 * be empty as well.
 *
 * PE: FUN_0049c050 — subset, its first blob and not all of that. The
 * PE folds mission cargo into the SAME commodity buckets as the hold
 * (asStack_710[type] += qty), where this lists one entry per carrying
 * mission; its header is [362] "Current cargo" plus [365] "in your ship"
 * or [366] "in your fleet" chosen on whether the escorts add capacity;
 * it emits nothing at all on an empty hold, where this emits [268]/[269];
 * it has a two-part free-space clause naming the fleet and the ship
 * separately; and it suppresses the count and the "ton(s) of" prefix for
 * a cargo name beginning '*'. #84.
 */
int nov_playerinfo_cargo(char *out,
                         size_t sz,
                         const nov_store *store,
                         const nov_pilot *pilot,
                         const nov_junk_table *junk,
                         const struct nov_misn_log *missions,
                         int fleet_holds);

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
 * What the fleet costs to keep: one percent of every escort hull's
 * Cost, per day, truncated as it accumulates.
 *
 * PE: FUN_0049a540 — match, its escort sweep (`Cost * _DAT_00575948`,
 * which is 0.01). The PE skips a fleet ship that belongs to a mission
 * with ShipBehav 1 — one it was given to protect rather than one it
 * hired — and our roster only ever holds hired ships, so there is
 * nothing to skip.
 */
int nov_playerinfo_daily_expenses(const struct nov_escort_fleet *fleet,
                                  const nov_store *store);

/*
 * What the day pays: tribute from every dominated stellar plus every
 * active rank's salary, each capped as the rank asks.
 *
 * PE: FUN_0049a540 — match, its two income sweeps.
 */
int nov_playerinfo_daily_income(const nov_store *store,
                                const nov_pilot *pilot,
                                const struct nov_rank_table *ranks);

/*
 * The Player Info screen's bottom line: "Net Income: 1,234 credits per
 * day", or Expenses when the balance runs the other way. Writes nothing
 * and returns 0 when neither side has anything to say.
 *
 * PE: FUN_0049a540 — match, its three-way STR# 2002 chain: [264]
 * "Expenses:" when income is the smaller, [265] "Income:" alone when
 * there are no expenses, and [266] "Net" ahead of [265] otherwise, all
 * followed by [267] "per day". A negative income is folded into
 * expenses first, as the PE does.
 */
int nov_playerinfo_finance_line(char *out,
                                size_t sz,
                                const nov_store *store,
                                int income,
                                int expenses);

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
