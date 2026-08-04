#include "nov_playerinfo.h"

#include "nov_dominate.h"
#include "nov_escort.h"
#include "nov_misn.h"
#include "nov_outf.h"
#include "nov_rank.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_strl.h"
#include "nov_trade.h"

#include <stdio.h>
#include <string.h>

/* One entry of a list the composer is about to join (PE stack arrays). */
typedef struct pi_entry {
    int  count;
    int  weight; /* DispWeight; higher sorts first */
    char one[64];
    char many[64];
} pi_entry;

/*
 * Append text, never past the end.
 *
 * PE: none — string plumbing.
 */
static void app(char *out, size_t sz, const char *text)
{
    size_t len = strlen(out);

    if (text == NULL) {
        return;
    }
    snprintf(out + len, sz > len ? sz - len : 0, "%s", text);
}

/*
 * A STR# 2002 fragment, or a compiled fallback when the resource is
 * missing (a synthetic fixture, or a scenario that dropped the string).
 *
 * PE: none — the PE always has its resources.
 */
static void app_str(char *out,
                    size_t sz,
                    const nov_store *store,
                    int idx,
                    const char *fallback)
{
    char piece[96];

    if (store != NULL &&
        nov_strl_get_one(store, 2002, idx, piece, sizeof(piece)) == NOV_OK &&
        piece[0] != '\0') {
        app(out, sz, piece);
        return;
    }
    app(out, sz, fallback);
}

/*
 * Join one entry's count and name: "a light blaster", "two blasters",
 * "17 blasters".
 *
 * PE: FUN_0049c050 — match, its count-word chain: one takes STR# 2002
 * [393]/[394] chosen by the name's first letter, two and three take
 * STR# 137 [30]/[31], and four or more is written as digits.
 */
static void app_counted(char *out,
                        size_t sz,
                        const nov_store *store,
                        const pi_entry *e)
{
    const char *name = e->count == 1 ? e->one : e->many;
    char num[32];

    if (e->count == 1) {
        char c = name[0];

        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            app_str(out, sz, store, 394, "an");
        } else {
            app_str(out, sz, store, 393, "a");
        }
    } else if (e->count == 2) {
        char w[32];

        if (store != NULL &&
            nov_strl_get_one(store, 137, 30, w, sizeof(w)) == NOV_OK &&
            w[0] != '\0') {
            app(out, sz, w);
        } else {
            app(out, sz, "two");
        }
    } else if (e->count == 3) {
        char w[32];

        if (store != NULL &&
            nov_strl_get_one(store, 137, 31, w, sizeof(w)) == NOV_OK &&
            w[0] != '\0') {
            app(out, sz, w);
        } else {
            app(out, sz, "three");
        }
    } else {
        snprintf(num, sizeof(num), "%d", e->count);
        app(out, sz, num);
    }
    app(out, sz, " ");
    app(out, sz, name);
}

/*
 * Join the entries with the PE's separators: ", " between, "and" before
 * the last, and the serial comma only when there are more than two.
 *
 * PE: FUN_0049c050 — match, its DAT_0056d15c / DAT_0056d188 / STR# 2002
 * [392] chain.
 */
static void join(char *out,
                 size_t sz,
                 const nov_store *store,
                 const pi_entry *list,
                 int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (i > 0) {
            if (i == n - 1) {
                if (n > 2) {
                    app(out, sz, ", ");
                } else {
                    app(out, sz, " ");
                }
                app_str(out, sz, store, 392, "and");
                app(out, sz, " ");
            } else {
                app(out, sz, ", ");
            }
        }
        app_counted(out, sz, store, &list[i]);
    }
}

/*
 * Highest DispWeight first; ties keep the order they were gathered.
 *
 * The PE re-scans for the next-highest weight rather than sorting in
 * place, and within one weight it takes the candidates in ascending
 * resource-index order. So the tie-break must be STABLE — an unstable
 * swap sort transposed equal-weight extras. A stable descending
 * insertion sort over an id-ordered gather reproduces the PE order.
 *
 * PE: FUN_0049c050 — match, its repeated highest-weight sweep.
 */
static void sort_entries(pi_entry *list, int n)
{
    int i;

    for (i = 1; i < n; i++) {
        pi_entry key = list[i];
        int j = i - 1;

        while (j >= 0 && list[j].weight < key.weight) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

/*
 * Inventory indices in ascending outfit-id order. The PE sweeps its
 * dense resource-indexed outfit array (id = 128 + index), not the
 * save's pickup order, so the LCName group leader is the lowest-id
 * member and equal-weight ties fall in id order. #51.
 *
 * PE: none — reorders our pickup-ordered inventory into the PE's
 * resource-index sweep order for FUN_0049c050.
 */
static int inv_id_order(const nov_pilot *p, int *ord, int cap)
{
    int n = 0;
    int a;

    for (a = 0; a < p->inv_count && n < cap; a++) {
        ord[n++] = a;
    }
    for (a = 1; a < n; a++) {
        int key = ord[a];
        int b = a - 1;

        while (b >= 0 && p->inv[ord[b]].id > p->inv[key].id) {
            ord[b + 1] = ord[b];
            b--;
        }
        ord[b + 1] = key;
    }
    return n;
}

/*
 * Parse one owned oütf. 0 when absent.
 *
 * PE: none — resource plumbing; the PE's outfit table is resident.
 */
static int owned_outf(const nov_store *store,
                      const nov_pilot *p,
                      int i,
                      nov_outf *item)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (p == NULL || store == NULL || i < 0 || i >= p->inv_count ||
        p->inv[i].count <= 0 || nov_type_parse("outf", &t) != NOV_OK) {
        return 0;
    }
    ref = nov_store_find(store, &t, p->inv[i].id);
    if (ref == NULL) {
        return 0;
    }
    blob = nov_store_data(store, ref, &len);
    return blob != NULL &&
           nov_outf_parse(item, p->inv[i].id, ref->name, blob,
                          (size_t)len) == NOV_OK;
}

/*
 * The cargo count words are not the a/an chain: 1..10 are spelled from
 * STR# 137 [29..38] (FUN_00465d90) and eleven up is digits. The first
 * entry of the blob is capitalised.
 *
 * PE: FUN_0049c050 — match, its count rendering for cargo.
 */
static void app_cargo_counted(char *out,
                              size_t sz,
                              const nov_store *store,
                              const pi_entry *e,
                              int first)
{
    char num[32];
    size_t at = strlen(out);

    if (e->count >= 1 && e->count <= 10) {
        char w[32];

        if (store != NULL &&
            nov_strl_get_one(store, 137, 29 + e->count - 1, w, sizeof(w)) ==
                NOV_OK &&
            w[0] != '\0') {
            app(out, sz, w);
        } else {
            static const char *en[10] = {"one",  "two", "three", "four",
                                         "five", "six", "seven", "eight",
                                         "nine", "ten"};

            app(out, sz, en[e->count - 1]);
        }
    } else {
        snprintf(num, sizeof(num), "%d", e->count);
        app(out, sz, num);
    }
    app(out, sz, " ");
    app(out, sz, e->count == 1 ? e->one : e->many);
    if (first && out[at] >= 'a' && out[at] <= 'z') {
        out[at] = (char)(out[at] - 'a' + 'A');
    }
}

/*
 * PE: FUN_0049c050 — match; see nov_playerinfo.h.
 */
int nov_playerinfo_cargo(char *out,
                         size_t sz,
                         const nov_store *store,
                         const nov_pilot *pilot,
                         const nov_junk_table *junk,
                         const nov_misn_log *missions,
                         int fleet_cap)
{
    pi_entry list[NOV_CARGO_TYPES + NOV_JUNK_MAX];
    int hold[NOV_CARGO_TYPES];
    int n = 0;
    int i;
    int freeh;
    int fleet_holds;
    int used;

    if (out == NULL || sz == 0 || pilot == NULL) {
        return -1;
    }
    out[0] = '\0';
    if (fleet_cap < pilot->cargo_cap) {
        fleet_cap = pilot->cargo_cap;
    }
    fleet_holds = fleet_cap > pilot->cargo_cap;

    /*
     * Mission cargo lands in the SAME commodity slot as the hold's own
     * (asStack_710[type] += qty): two deliveries of food and a hold of
     * food are one entry.
     */
    for (i = 0; i < NOV_CARGO_TYPES; i++) {
        hold[i] = pilot->cargo[i] > 0 ? pilot->cargo[i] : 0;
    }
    if (missions != NULL) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            const nov_misn_active *a = &missions->active[i];

            if (!a->used || a->cargo_qty <= 0 || !a->cargo_picked ||
                a->cargo_dropped || a->cargo_type < 0 ||
                a->cargo_type >= NOV_CARGO_TYPES) {
                continue;
            }
            hold[a->cargo_type] += a->cargo_qty;
        }
    }
    for (i = 0; i < NOV_CARGO_TYPES; i++) {
        if (hold[i] > 0) {
            list[n].count = hold[i];
            list[n].weight = NOV_CARGO_TYPES - i; /* the PE's own order */
            snprintf(list[n].one, sizeof(list[n].one), "ton of %.40s",
                     nov_trade_name(i));
            snprintf(list[n].many, sizeof(list[n].many), "tons of %.40s",
                     nov_trade_name(i));
            n++;
        }
    }
    if (junk != NULL) {
        for (i = 0; i < NOV_JUNK_MAX; i++) {
            if (pilot->junk[i] > 0 && junk->loaded[i]) {
                list[n].count = pilot->junk[i];
                list[n].weight = -1 - i; /* after the standard six */
                snprintf(list[n].one, sizeof(list[n].one), "ton of %.40s",
                         junk->def[i].name);
                snprintf(list[n].many, sizeof(list[n].many), "tons of %.40s",
                         junk->def[i].name);
                n++;
            }
        }
    }

    used = nov_pilot_cargo_used(pilot);
    if (n > 0) {
        int k;

        sort_entries(list, n);
        /*
         * "[362] Current cargo" + "in your fleet"/"in your ship" chosen
         * by whether the escorts add capacity, then the entries with
         * the STR# 137 count words and the first one capitalised.
         */
        app_str(out, sz, store, 362, "Current cargo");
        app(out, sz, " ");
        app_str(out, sz, store, fleet_holds ? 366 : 365,
                fleet_holds ? "in your fleet" : "in your ship");
        app(out, sz, ": ");
        for (k = 0; k < n; k++) {
            if (k > 0) {
                if (k == n - 1) {
                    if (n > 2) {
                        app(out, sz, ", ");
                    } else {
                        app(out, sz, " ");
                    }
                    app_str(out, sz, store, 392, "and");
                    app(out, sz, " ");
                } else {
                    app(out, sz, ", ");
                }
            }
            app_cargo_counted(out, sz, store, &list[k], k == 0);
        }
        app(out, sz, ".");

        /*
         * The free-space clause is emitted ONLY when the hold is
         * non-empty: the fleet's free tonnage, with a parenthetical
         * naming the ship's own share when the escorts have holds.
         */
        freeh = fleet_cap - used;
        if (freeh < 0) {
            freeh = 0;
        }
        {
            char num[32];

            app(out, sz, "  ");
            app_str(out, sz, store, 364, "Free cargo space");
            app(out, sz, ": ");
            snprintf(num, sizeof(num), "%d", freeh);
            app(out, sz, num);
            app(out, sz, freeh == 1 ? " ton" : " tons");
            if (fleet_holds) {
                char par[48];
                int own = pilot->cargo_cap - used;

                if (own < 0) {
                    own = 0;
                }
                snprintf(par, sizeof(par), " (%d ton%s free in your ship)",
                         own, own == 1 ? "" : "s");
                app(out, sz, par);
            }
            app(out, sz, ".");
        }
    } else {
        /*
         * The empty cargo pane: [269] for a lone ship, [268] when the
         * fleet has holds of its own to be empty too — the choice is
         * the same capacity comparison, made here rather than by a
         * caller flag.
         */
        app_str(out, sz, store, fleet_holds ? 268 : 269,
                fleet_holds ? "You don't have any cargo aboard your fleet's "
                              "ships"
                            : "You don't have any cargo aboard your ship");
        app(out, sz, ".");
    }
    return 0;
}

/*
 * PE: FUN_0049c050 — match; see nov_playerinfo.h.
 */
int nov_playerinfo_extras(char *out,
                          size_t sz,
                          const nov_store *store,
                          const nov_pilot *pilot,
                          int trade_in)
{
    pi_entry list[NOV_PORT_INV_MAX];
    int ord[NOV_PORT_INV_MAX];
    int no;
    int n = 0;
    int ii;

    if (out == NULL || sz == 0) {
        return -1;
    }
    out[0] = '\0';
    if (pilot == NULL) {
        return 0;
    }

    no = inv_id_order(pilot, ord, NOV_PORT_INV_MAX);
    for (ii = 0; ii < no; ii++) {
        int i = ord[ii];
        nov_outf o;
        const char *one;
        const char *many;
        int k;
        int merged = 0;

        if (!owned_outf(store, pilot, i, &o)) {
            continue;
        }
        /* Flags 0x2000 items are honors, listed with the ranks. */
        if ((o.flags & 0x2000) != 0) {
            continue;
        }
        one = o.lc_name[0] != '\0' ? o.lc_name : o.name;
        many = o.lc_plural[0] != '\0' ? o.lc_plural : one;
        if (one[0] == '\0') {
            continue; /* the PE skips nameless items */
        }
        /*
         * Fold by LCName — the grouping the PE precomputes at load by
         * comparing every LCName against the earlier ones. The group's
         * weight is the LEADER's DispWeight — the first member seen —
         * not the maximum over the set.
         */
        for (k = 0; k < n; k++) {
            if (strcmp(list[k].one, one) == 0) {
                list[k].count += (int)pilot->inv[i].count;
                merged = 1;
                break;
            }
        }
        if (merged || n >= (int)(sizeof(list) / sizeof(list[0]))) {
            continue;
        }
        list[n].count = (int)pilot->inv[i].count;
        list[n].weight = (int)o.disp_weight;
        snprintf(list[n].one, sizeof(list[n].one), "%.63s", one);
        snprintf(list[n].many, sizeof(list[n].many), "%.63s", many);
        n++;
    }
    if (n == 0) {
        /* PE STR# 2002 [270], the empty extras pane. */
        app_str(out, sz, store, 270, "You don't have any extras on your ship");
        app(out, sz, ".");
        return 0;
    }
    sort_entries(list, n);
    /* [272] "Current extras for your ship:" heads the blob. */
    app_str(out, sz, store, 272, "Current extras for your ship:");
    app(out, sz, " ");
    join(out, sz, store, list, n);
    app(out, sz, ".");
    /*
     * The blob does not end with the item list: the PE appends the
     * trade-in value when it is positive — [273] "Ship trade-in
     * value:" and the amount with its credits word.
     */
    if (trade_in > 0) {
        char num[32];

        app(out, sz, "  ");
        app_str(out, sz, store, 273, "Ship trade-in value:");
        app(out, sz, " ");
        snprintf(num, sizeof(num), "%d", trade_in);
        app(out, sz, num);
        app(out, sz, " ");
        app_str(out, sz, store, trade_in == 1 ? 32 : 33, "credits");
        app(out, sz, ".");
    }
    return 0;
}

/*
 * PE: FUN_0049a540 — match; see nov_playerinfo.h.
 */
int nov_playerinfo_daily_expenses(const nov_escort_fleet *fleet,
                                  const nov_store *store)
{
    nov_type t;
    float total = 0.0f;
    int i;

    if (fleet == NULL || store == NULL ||
        nov_type_parse("ship", &t) != NOV_OK) {
        return 0;
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_ship_class cls;

        if (!fleet->slots[i].used) {
            continue;
        }
        ref = nov_store_find(store, &t, fleet->slots[i].ship_id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_ship_parse(&cls, fleet->slots[i].ship_id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if (cls.cost <= 0) {
            continue;
        }
        /* Truncated at each step, as the PE accumulates it. */
        total = (float)(int)(total + (float)cls.cost * 0.01f);
    }
    return (int)total;
}

/*
 * PE: FUN_0049a540 — match; see nov_playerinfo.h.
 */
int nov_playerinfo_daily_income(const nov_store *store,
                                const nov_pilot *pilot,
                                const nov_rank_table *ranks)
{
    nov_type t;
    int total = 0;
    int id;

    if (pilot != NULL && store != NULL && nov_pilot_dominates_any(pilot) &&
        nov_type_parse("spob", &t) == NOV_OK) {
        for (id = 128; id < 128 + 0x800; id++) {
            const nov_res_ref *ref;
            const nov_u8 *blob;
            nov_u32 len = 0;
            nov_spob sp;

            if (!nov_pilot_spob_dominated(pilot, (nov_i16)id)) {
                continue;
            }
            ref = nov_store_find(store, &t, (nov_i16)id);
            if (ref == NULL) {
                continue;
            }
            blob = nov_store_data(store, ref, &len);
            if (blob == NULL ||
                nov_spob_parse(&sp, (nov_i16)id, ref->name, blob,
                               (size_t)len) != NOV_OK) {
                continue;
            }
            total += (int)nov_dom_tribute(&sp);
        }
    }
    if (ranks != NULL) {
        total += (int)nov_rank_daily_salary(
            ranks, pilot != NULL ? (nov_i32)pilot->credits : 0);
    }
    return total;
}

/*
 * PE: FUN_0049a540 — match; see nov_playerinfo.h.
 */
int nov_playerinfo_finance_line(char *out,
                                size_t sz,
                                const nov_store *store,
                                int income,
                                int expenses)
{
    char num[32];

    if (out == NULL || sz == 0) {
        return -1;
    }
    out[0] = '\0';
    /* A negative income is a cost; the PE folds it in before deciding. */
    if (income < 0) {
        expenses -= income;
        income = 0;
    }
    if (income <= 0 && expenses <= 0) {
        return 0;
    }
    if (income < expenses) {
        app_str(out, sz, store, 264, "Expenses:");
        app(out, sz, " ");
        snprintf(num, sizeof(num), "%d", expenses - income);
    } else if (expenses == 0) {
        app_str(out, sz, store, 265, "Income:");
        app(out, sz, " ");
        snprintf(num, sizeof(num), "%d", income);
    } else {
        app_str(out, sz, store, 266, "Net");
        app(out, sz, " ");
        app_str(out, sz, store, 265, "Income:");
        app(out, sz, " ");
        snprintf(num, sizeof(num), "%d", income - expenses);
    }
    app(out, sz, num);
    app(out, sz, " ");
    /* The amount carries its currency word: "1234 credits per day". */
    app_str(out, sz, store, 33, "credits");
    app(out, sz, " ");
    app_str(out, sz, store, 267, "per day");
    return 0;
}

/*
 * PE: FUN_0049c050 — match, its third blob's outfit arm: honors are
 * grouped by the same LCName leader as the extras, their counts summed,
 * and emitted in ascending resource-index order (NOT by DispWeight, and
 * that is the difference from the extras arm), each as a counted phrase
 * ("a medal of valour", "two medals of valour") — not a bare name.
 */
int nov_playerinfo_honor_outfits(const nov_store *store,
                                 const nov_pilot *pilot,
                                 char names[][64],
                                 int max_names)
{
    pi_entry list[NOV_PORT_INV_MAX];
    int ord[NOV_PORT_INV_MAX];
    int no;
    int n = 0;
    int i;
    int ii;

    if (names == NULL || max_names <= 0 || pilot == NULL) {
        return 0;
    }
    no = inv_id_order(pilot, ord, NOV_PORT_INV_MAX);
    for (ii = 0; ii < no; ii++) {
        nov_outf o;
        const char *one;
        const char *many;
        int k;
        int merged = 0;
        int j = ord[ii];

        if (!owned_outf(store, pilot, j, &o) || (o.flags & 0x2000) == 0) {
            continue;
        }
        one = o.lc_name[0] != '\0' ? o.lc_name : o.name;
        many = o.lc_plural[0] != '\0' ? o.lc_plural : one;
        if (one[0] == '\0') {
            continue;
        }
        for (k = 0; k < n; k++) {
            if (strcmp(list[k].one, one) == 0) {
                list[k].count += (int)pilot->inv[j].count;
                merged = 1;
                break;
            }
        }
        if (merged || n >= (int)(sizeof(list) / sizeof(list[0]))) {
            continue;
        }
        list[n].count = (int)pilot->inv[j].count;
        list[n].weight = (int)o.disp_weight;
        snprintf(list[n].one, sizeof(list[n].one), "%.63s", one);
        snprintf(list[n].many, sizeof(list[n].many), "%.63s", many);
        n++;
    }
    /*
     * Honors are emitted in ascending resource-index (id) order with NO
     * DispWeight sort — the PE's final pass over FUN_0049c050 walks the
     * outfit array once. The id-ordered gather above already produces
     * that order, so do not re-sort. #51.
     */
    if (n > max_names) {
        n = max_names;
    }
    for (i = 0; i < n; i++) {
        names[i][0] = '\0';
        app_counted(names[i], 64, store, &list[i]);
    }
    return n;
}
