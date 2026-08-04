#include "nov_validate.h"

#include "nov_desc.h"
#include "nov_outf.h"
#include "nov_rmap.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_syst.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct vctx {
    const nov_store  *store;
    nov_validate_sink sink;
    void             *user;
    int               count;
} vctx;

/*
 * PE: none — sink plumbing. The PE prints each warning to its console
 * log through FUN_00470120 as it goes.
 */
static void warn(vctx *v, const char *fmt, ...)
{
    char line[512];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    v->count++;
    if (v->sink != NULL) {
        v->sink(v->user, line);
    } else {
        printf("%s\n", line);
    }
}

/* PE: none — helper; the PE tests a resource by attempting the fetch. */
static int res_exists(const nov_store *st, const char *type, nov_i16 id)
{
    nov_type t;

    if (id < 0 || nov_type_parse(type, &t) != NOV_OK) {
        return 0;
    }
    return nov_store_find(st, &t, id) != NULL;
}

/*
 * PE: none — iteration helper. The PE walks its per-type table directly,
 * having already loaded every resource of the type into a slot array.
 */
static const nov_res_ref *scan_next(const nov_store *st,
                                    const char *tyname,
                                    const nov_res_ref *after)
{
    nov_type t;
    size_t i;
    size_t start = 0;

    if (nov_type_parse(tyname, &t) != NOV_OK) {
        return NULL;
    }
    if (after != NULL) {
        start = (size_t)(after - st->refs) + 1u;
    }
    for (i = start; i < st->ref_count; i++) {
        if (nov_type_eq(&st->refs[i].type, &t)) {
            return &st->refs[i];
        }
    }
    return NULL;
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — match. These are the PE's own
 * stellar warnings, verbatim: "custom landing picture not found",
 * "lacks landing picture for stellar type", "lacks landing description"
 * and "has a bar but no bar description", with the same PICT 10000+Type
 * fallback rule.
 */
static void check_spobs(vctx *v)
{
    const nov_res_ref *r = NULL;

    while ((r = scan_next(v->store, "spob", r)) != NULL) {
        nov_u32 len = 0;
        const nov_u8 *d = nov_store_data(v->store, r, &len);
        nov_spob sp;

        if (d == NULL ||
            nov_spob_parse(&sp, r->id, r->name, d, (size_t)len) != NOV_OK) {
            continue;
        }
        if ((sp.flags1 & NOV_SPOB_CAN_LAND) == 0u) {
            continue;
        }
        /*
         * The PE's gate also skips transit bodies — hypergates and
         * wormholes, Flags2 0x1000/0x2000: 43 shipped stellars are
         * landable AND transit, 20 of them without a dësc, and the PE
         * warns about none of them.
         */
        if ((sp.flags2 & 0x3000u) != 0u) {
            continue;
        }
        /*
         * PE: a custom landing picture that is not there is an error; with
         * none set it falls back to PICT 10000 + Type, which must exist.
         */
        if (sp.cust_pic_id >= 128) {
            if (!res_exists(v->store, "pict", sp.cust_pic_id)) {
                warn(v, "warning: %s (%d) custom landing picture not found",
                     sp.name, (int)sp.id);
            }
        } else if (!res_exists(v->store, "pict",
                               (nov_i16)(10000 + sp.graphics))) {
            warn(v, "warning: %s (%d) lacks landing picture for stellar type",
                 sp.name, (int)sp.id);
        }
        /* dësc id == spöb id (Bible: dësc 128-2175 are stellar texts). */
        if (!res_exists(v->store, "desc", sp.id)) {
            warn(v, "warning: %s (%d) lacks landing description", sp.name,
                 (int)sp.id);
        }
        if ((sp.flags1 & NOV_SPOB_BAR) != 0u &&
            !res_exists(v->store, "desc", nov_spob_bar_desc_id(sp.id))) {
            warn(v, "warning: %s (%d) has a bar but no bar description",
                 sp.name, (int)sp.id);
        }
    }
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — match, the PE's system warnings:
 * "ignoring reference to nonexistent stellar ID", "ignoring link from"
 * and "assuming implicit reciprocal link from".
 */
static void check_systs(vctx *v)
{
    const nov_res_ref *r = NULL;

    while ((r = scan_next(v->store, "syst", r)) != NULL) {
        nov_u32 len = 0;
        const nov_u8 *d = nov_store_data(v->store, r, &len);
        nov_syst sy;
        int i;

        if (d == NULL ||
            nov_syst_parse(&sy, r->id, r->name, d, (size_t)len) != NOV_OK) {
            continue;
        }
        for (i = 0; i < NOV_SYST_MAX_STELLARS; i++) {
            if (sy.stellars[i] >= 128 &&
                !res_exists(v->store, "spob", sy.stellars[i])) {
                warn(v,
                     "warning: ignoring reference to nonexistent stellar ID "
                     "%d in system %s (%d)",
                     (int)sy.stellars[i], sy.name, (int)sy.id);
            }
        }
        for (i = 0; i < NOV_SYST_MAX_HYPER; i++) {
            nov_i16 to = sy.hyperlinks[i];
            nov_u32 tlen = 0;
            const nov_res_ref *tr;
            nov_type t;
            nov_syst other;
            int j;
            int reciprocal = 0;

            if (to < 128 || to == sy.id) {
                continue; /* the PE skips self-links outright */
            }
            if (nov_type_parse("syst", &t) != NOV_OK) {
                continue;
            }
            tr = nov_store_find(v->store, &t, to);
            if (tr == NULL) {
                warn(v,
                     "warning: ignoring link from %s (%d) to nonexistent "
                     "system %d",
                     sy.name, (int)sy.id, (int)to);
                continue;
            }
            d = nov_store_data(v->store, tr, &tlen);
            if (d == NULL ||
                nov_syst_parse(&other, to, tr->name, d, (size_t)tlen) !=
                    NOV_OK) {
                continue;
            }
            for (j = 0; j < NOV_SYST_MAX_HYPER; j++) {
                if (other.hyperlinks[j] == sy.id) {
                    reciprocal = 1;
                    break;
                }
            }
            if (!reciprocal) {
                /*
                 * The PE names THIS system first and the target second
                 * — and it repairs the graph, writing the reciprocal
                 * into the target's first free hyperlink slot. The
                 * engine's own topology mirror does the same repair at
                 * load (nov_legal_map_load); the validator only warns.
                 */
                warn(v,
                     "warning: assuming implicit reciprocal link from %s "
                     "(%d) to %s (%d)",
                     sy.name, (int)sy.id, other.name, (int)other.id);
            }
        }
    }

    /*
     * The PE's fourth warning in the same pass: a stellar no system
     * lists. It also clears the orphan's live flags so it cannot be
     * landed on; here there is nothing live to clear.
     */
    {
        const nov_res_ref *sr = NULL;

        while ((sr = scan_next(v->store, "spob", sr)) != NULL) {
            const nov_res_ref *r2 = NULL;
            int found = 0;

            while (!found && (r2 = scan_next(v->store, "syst", r2)) != NULL) {
                nov_u32 len2 = 0;
                const nov_u8 *d2 = nov_store_data(v->store, r2, &len2);
                nov_syst sy2;
                int k;

                if (d2 == NULL ||
                    nov_syst_parse(&sy2, r2->id, r2->name, d2,
                                   (size_t)len2) != NOV_OK) {
                    continue;
                }
                for (k = 0; k < NOV_SYST_MAX_STELLARS; k++) {
                    if (sy2.stellars[k] == sr->id) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                warn(v,
                     "warning: stellar %s (%d) does not exist in any system",
                     sr->name, (int)sr->id);
            }
        }
    }
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — subset, two of the PE's outfit
 * warnings ("lacks description" and "grants ammo to nonexisent weapon",
 * misspelling and all). The PE also warns on "lacks outfit picture",
 * "lacks purchase description" and "has invalid base price"; the first
 * needs a field our oütf parser does not carry yet.
 */
static void check_outfits(vctx *v)
{
    const nov_res_ref *r = NULL;

    while ((r = scan_next(v->store, "outf", r)) != NULL) {
        nov_u32 len = 0;
        const nov_u8 *d = nov_store_data(v->store, r, &len);
        nov_outf o;

        if (d == NULL ||
            nov_outf_parse(&o, r->id, r->name, d, (size_t)len) != NOV_OK) {
            continue;
        }
        /*
         * PE also warns when an outfit lacks its shop picture; our oütf
         * parser does not carry that field yet, so that check is absent
         * rather than approximated.
         */
        if (!res_exists(v->store, "desc", (nov_i16)(3000 + o.id - 128))) {
            warn(v, "warning: %s (%d) lacks description", o.name, (int)o.id);
        }
        /* Ammo outfits must point at a weapon that actually uses ammo. */
        if (o.mod_type == NOV_MOD_AMMO) {
            nov_type t;
            const nov_res_ref *wr = NULL;

            if (nov_type_parse("weap", &t) == NOV_OK) {
                wr = nov_store_find(v->store, &t, (nov_i16)(o.mod_val + 128));
            }
            if (wr == NULL) {
                warn(v,
                     "warning: outfit item %d grants ammo to nonexisent "
                     "weapon",
                     (int)o.id);
            }
        }
    }
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — subset, the two ship warnings
 * that need no cross-resource state: "has a maximum gun count of" and
 * "has a maximum turret count of". The PE's weapon-mount and trade-in
 * price checks are not ported.
 */
static void check_ships(vctx *v)
{
    const nov_res_ref *r = NULL;

    while ((r = scan_next(v->store, "ship", r)) != NULL) {
        nov_u32 len = 0;
        const nov_u8 *d = nov_store_data(v->store, r, &len);
        nov_ship_class sc;

        if (d == NULL ||
            nov_ship_parse(&sc, r->id, r->name, d, (size_t)len) != NOV_OK) {
            continue;
        }
        if (sc.max_gun < 0) {
            warn(v, "warning: %s (%d) has a maximum gun count of %d",
                 sc.name, (int)sc.id, (int)sc.max_gun);
        }
        if (sc.max_tur < 0) {
            warn(v, "warning: %s (%d) has a maximum turret count of %d",
                 sc.name, (int)sc.id, (int)sc.max_tur);
        }
    }
}

/*
 * Run the load-time consistency pass over a loaded store and return how
 * many warnings it produced.
 *
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — subset. The PE does this work
 * inline while loading each resource type into its slot tables; here it
 * is a separate read-only pass so the tools can run it on any store.
 * The govt ally/enemy and junk-type warnings are not ported.
 */
int nov_validate_run(const nov_store *store,
                     nov_validate_sink sink,
                     void *ctx)
{
    vctx v;

    if (store == NULL) {
        return 0;
    }
    v.store = store;
    v.sink = sink;
    v.user = ctx;
    v.count = 0;

    check_spobs(&v);
    check_systs(&v);
    check_outfits(&v);
    check_ships(&v);
    return v.count;
}
