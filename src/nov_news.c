#include "nov_news.h"

#include "nov_rnd.h"
#include "nov_strl.h"
#include "nov_trade.h"

#include <stdio.h>
#include <string.h>

/*
 * A random line of a STR# resource, else the fallback STR# 2002 index.
 *
 * PE: FUN_004cd140 [StrlRandomLine] — match, with 004cd1a0 as the
 * fallback path exactly as the news dialog uses the pair.
 */
static int random_line(char *out,
                       size_t sz,
                       const nov_store *store,
                       nov_i16 strl_id,
                       int fallback_2002)
{
    nov_strl list;

    if (out == NULL || sz == 0) {
        return -1;
    }
    out[0] = '\0';
    if (store == NULL) {
        return -1;
    }
    if (strl_id > 0 && nov_strl_load(&list, store, strl_id) == NOV_OK &&
        list.count > 0) {
        const char *s = nov_strl_get(&list, nov_rnd(list.count) + 1);

        if (s != NULL && s[0] != '\0') {
            snprintf(out, sz, "%s", s);
            return 0;
        }
    }
    if (fallback_2002 > 0 &&
        nov_strl_get_one(store, 2002, fallback_2002, out, sz) == NOV_OK) {
        return 0;
    }
    out[0] = '\0';
    return -1;
}

/*
 * The headline load itself is verbatim — StrlRandomLine(STR# 8100) and,
 * on an empty result, GetIndString(STR# 2002, 190) — but FUN_0047d600 is
 * the whole of NewsCompose, some two hundred statements covering the
 * öops scan over 256 slots, the crön scan over 512, the sentence
 * assembly and both fallbacks. nov_news_compose claims the same anchor.
 *
 * PE: FUN_0047d600 [NewsCompose] — subset, its headline load.
 */
int nov_news_header(char *out, size_t sz, const nov_store *store)
{
    return random_line(out, sz, store, 8100, 190);
}

/*
 * PE: none — string plumbing for the fragment chain.
 */
static void frag(char *out, size_t sz, const nov_store *store, int idx)
{
    char piece[96];
    size_t len = strlen(out);

    if (nov_strl_get_one(store, 2002, idx, piece, sizeof(piece)) != NOV_OK) {
        return;
    }
    snprintf(out + len, sz > len ? sz - len : 0, "%s ", piece);
}

/*
 * PE: none — string plumbing.
 */
static void word(char *out, size_t sz, const char *text)
{
    size_t len = strlen(out);

    snprintf(out + len, sz > len ? sz - len : 0, "%s ", text);
}

/*
 * PE: FUN_0047d600 [NewsCompose] — close: the crön line, the öops story
 * and the fallbacks in the PE's priority. Deviations: the PE prefers a
 * disaster at the current stellar and otherwise reports a random remote
 * one — kept — but its commodity name table (STR# 4001 lowercase) falls
 * back to the engine's compiled names when the resource is absent.
 */
int nov_news_compose(char *out,
                     size_t sz,
                     const nov_store *store,
                     const nov_oops_table *oops,
                     const nov_cron_table *crons,
                     const nov_govt_table *govts,
                     nov_i16 spob_id,
                     nov_i16 spob_govt,
                     nov_news_spob_name_fn spob_names,
                     void *user)
{
    nov_i16 cron_str;

    if (out == NULL || sz == 0) {
        return -1;
    }
    out[0] = '\0';

    /* A crön's news line replaces everything else (the PE overwrites). */
    cron_str = nov_cron_news_str(crons, spob_govt, govts);
    if (cron_str > 0 && random_line(out, sz, store, cron_str, 0) == 0) {
        return 0;
    }
    out[0] = '\0';

    /*
     * The öops story: active disasters with at least two days left,
     * preferring one at this stellar; a stellar-less record composes
     * nothing (the PE skips those too).
     */
    if (oops != NULL) {
        int local[NOV_OOPS_MAX];
        int any[NOV_OOPS_MAX];
        int n_local = 0;
        int n_any = 0;
        int i;
        int pick = -1;

        for (i = 0; i < NOV_OOPS_MAX; i++) {
            if (!oops->loaded[i] || oops->st[i].days_left < 2) {
                continue;
            }
            any[n_any++] = i;
            if (oops->st[i].active_spob == spob_id ||
                oops->def[i].stellar == -2) {
                local[n_local++] = i;
            }
        }
        if (n_local > 0) {
            pick = local[nov_rnd(n_local)];
        } else if (n_any > 0) {
            pick = any[nov_rnd(n_any)];
        }
        if (pick >= 0 && oops->st[pick].active_spob >= 128 &&
            oops->def[pick].name[0] != '\0') {
            const nov_oops *d = &oops->def[pick];
            const char *where =
                spob_names != NULL
                    ? spob_names(user, oops->st[pick].active_spob)
                    : NULL;

            if (where != NULL && where[0] != '\0') {
                char cname[96];

                frag(out, sz, store, 190);
                word(out, sz, d->name);
                frag(out, sz, store, 192);
                frag(out, sz, store, d->price_delta < 1 ? 194 : 193);
                frag(out, sz, store, 181);
                /*
                 * STR# 4001 "LC Cargo" — the lowercase names, "industrial
                 * goods". 4002 is "Cargo Abbreviations", "IndGds", which
                 * is what this used to read and what the headline printed.
                 * The PE fills its name table from 4001 at 004c7365; 4002
                 * goes into a different table entirely at 004c7380.
                 */
                if (d->commodity >= 0 && d->commodity < NOV_CARGO_TYPES &&
                    nov_strl_get_one(store, 4001, d->commodity + 1, cname,
                                     sizeof(cname)) == NOV_OK) {
                    word(out, sz, cname);
                } else {
                    word(out, sz, nov_trade_name(d->commodity));
                }
                frag(out, sz, store, 60);
                word(out, sz, where);
                /* Trim the trailing space the fragments leave. */
                {
                    size_t len = strlen(out);

                    if (len > 0 && out[len - 1] == ' ') {
                        out[len - 1] = '\0';
                    }
                }
                if (out[0] != '\0') {
                    return 0;
                }
            }
        }
    }

    /* Nothing newsworthy: STR# 8101, else STR# 2002 [191]. */
    return random_line(out, sz, store, 8101, 191);
}
