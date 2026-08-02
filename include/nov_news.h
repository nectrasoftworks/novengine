#ifndef NOV_NEWS_H
#define NOV_NEWS_H

#include "nov_cron.h"
#include "nov_govt.h"
#include "nov_oops.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The bar's news dialog text (PE FUN_0047d600 [NewsCompose]).
 *
 * The header is a random line of STR# 8100, else STR# 2002 [190]. The
 * body, in the PE's priority: an active crön's news line (a random
 * string of the STR# nov_cron_news_str picks for the stellar's
 * government) REPLACES everything else; otherwise an öops story — a
 * random active disaster with at least two days left, preferring ones
 * at this stellar — composed from STR# 2002 fragments as
 * "[190] <disaster> [192] <[193] rose | [194] fell> [181] <commodity>
 * [60] <stellar>"; otherwise a random line of STR# 8101, else STR#
 * 2002 [191].
 */

/* The dialog's headline. Returns 0 on success. */
int nov_news_header(char *out,
                    size_t sz,
                    const nov_store *store);

/*
 * The story. `spob_id`/`spob_govt` are the stellar the player reads the
 * news on; `spob_names` (nullable) resolves a spöb id to its name for
 * the öops line — pass NULL to skip stories that need one.
 */
typedef const char *(*nov_news_spob_name_fn)(void *user, nov_i16 spob_id);

int nov_news_compose(char *out,
                     size_t sz,
                     const nov_store *store,
                     const nov_oops_table *oops,
                     const nov_cron_table *crons,
                     const nov_govt_table *govts,
                     nov_i16 spob_id,
                     nov_i16 spob_govt,
                     nov_news_spob_name_fn spob_names,
                     void *user);

#ifdef __cplusplus
}
#endif

#endif /* NOV_NEWS_H */
