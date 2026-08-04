#include "nov_galaxy.h"
#include "nov_spob.h"

#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/*
 * PE: none — our own compacted map table; the PE's sÿst table is fixed.
 */
void nov_galaxy_init(nov_galaxy *g)
{
    if (g == NULL) {
        return;
    }
    memset(g, 0, sizeof(*g));
    g->selected = -1;
}

/*
 * PE: none — same.
 */
void nov_galaxy_free(nov_galaxy *g)
{
    nov_galaxy_init(g);
    {
        int q;

        for (q = 0; q < 0x800; q++) {
            g->spob_syst[q] = -1;
        }
    }
}

/*
 * PE duplicate-group rule, recovered from the loader's nested scan at
 * 004beb49..004bef75: two systems are duplicates when they sit at the SAME
 * galaxy x and y — not when they share a name. The outer system heads the
 * group (+0xba), the members are chained through +0xb8, and the resolver
 * FUN_0046b920 walks that chain returning the first member whose Visibility
 * flag is set.
 *
 * We keep one galaxy entry per position, which is that resolution with
 * every system visible. Systems whose Visibility hides them would need the
 * expression evaluated per system, which we do not do yet.
 *
 * PE: FUN_0046b920 [SystResolve] — close, the PE resolves a duplicate group
 * at runtime through the Visibility flag; we collapse the group at load
 * with every member visible.
 */
static int find_by_pos(const nov_galaxy *g, nov_i16 gx, nov_i16 gy)
{
    int i;

    if (g == NULL) {
        return -1;
    }
    for (i = 0; i < g->count; i++) {
        if (g->sys[i].gx == gx && g->sys[i].gy == gy) {
            return i;
        }
    }
    return -1;
}

/*
 * PE: none — index lookup over our compacted table; the PE indexes sÿst by
 * id directly.
 */
int nov_galaxy_find(const nov_galaxy *g, nov_i16 syst_id)
{
    int i;
    if (g == NULL) {
        return -1;
    }
    for (i = 0; i < g->count; i++) {
        if (g->sys[i].id == syst_id) {
            return i;
        }
    }
    return -1;
}

/*
 * Resolve any system resource id to a galaxy index by its galaxy position
 * (handles 531→Sol).
 *
 * PE: FUN_0046b920 [SystResolve] — close, the same duplicate-group
 * resolution, done by galaxy position over our compacted table.
 */
static int resolve_index(const nov_galaxy *g,
                         const nov_store *store,
                         nov_i16 syst_id);

/*
 * Resolve any system id to the canonical id of its duplicate group, or
 * -1. With no galaxy or store the id stands for itself.
 *
 * PE: FUN_0046b920 [SystResolve] — close, the same resolution done by
 * galaxy position over our compacted table.
 */
int nov_galaxy_resolve(const nov_galaxy *g,
                       const nov_store *store,
                       nov_i16 syst_id)
{
    int i;

    if (g == NULL) {
        return (int)syst_id;
    }
    i = resolve_index(g, store, syst_id);
    return (i >= 0 && i < g->count) ? (int)g->sys[i].id : -1;
}

/*
 * Resolve any system resource id to a galaxy INDEX by its galaxy
 * position (handles 531 to Sol). nov_galaxy_resolve is the id-to-id
 * wrapper over this.
 *
 * PE: FUN_0046b920 [SystResolve] — close, the same duplicate-group
 * resolution, done by galaxy position over our compacted table.
 */
static int resolve_index(const nov_galaxy *g,
                         const nov_store *store,
                         nov_i16 syst_id)
{
    int i;
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_syst s;

    i = nov_galaxy_find(g, syst_id);
    if (i >= 0) {
        return i;
    }
    if (store == NULL) {
        return -1;
    }
    (void)nov_type_parse("syst", &t);
    ref = nov_store_find(store, &t, syst_id);
    if (ref == NULL) {
        return -1;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL ||
        nov_syst_parse(&s, syst_id, ref->name, blob, (size_t)len) != NOV_OK) {
        return -1;
    }
    return find_by_pos(g, s.galaxy_x, s.galaxy_y);
}

/*
 * Build the map: every sÿst in the store, one entry per galaxy position,
 * with its links re-resolved to the entry that survived the collapse.
 *
 * PE: FUN_004bd3c0 — subset, the sÿst block plus the duplicate-group scan
 * at 004beb49..004bef75; the PE keeps every record and resolves later.
 */
int nov_galaxy_load(nov_galaxy *g, const nov_store *store)
{
    nov_type t;
    int id;
    int first = 1;
    int i;
    int j;

    if (g == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    nov_galaxy_init(g);
    (void)nov_type_parse("syst", &t);

    for (id = 128; id < 900 && g->count < NOV_GALAXY_MAX; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_syst s;
        nov_galaxy_sys *gs;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_syst_parse(&s, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (find_by_pos(g, s.galaxy_x, s.galaxy_y) >= 0) {
            continue; /* same position = same duplicate group */
        }

        gs = &g->sys[g->count];
        memset(gs, 0, sizeof(*gs));
        gs->id = s.id;
        gs->gx = s.galaxy_x;
        gs->gy = s.galaxy_y;
        snprintf(gs->name, sizeof(gs->name), "%.47s", s.name);
        gs->govt = s.government;
        {
            int q;

            for (q = 0; q < NOV_SYST_MAX_STELLARS; q++) {
                int si = (int)s.stellars[q] - 128;

                if (s.stellars[q] >= 128 && si < 0x800) {
                    g->spob_syst[si] = s.id;
                }
            }
        }
        {
            nov_type t_spob;
            int k;

            (void)nov_type_parse("spob", &t_spob);
            for (k = 0; k < NOV_SYST_MAX_STELLARS; k++) {
                const nov_res_ref *sref;
                const nov_u8 *sblob;
                nov_u32 slen = 0;
                nov_spob sp;

                if (s.stellars[k] < 128) {
                    continue;
                }
                sref = nov_store_find(store, &t_spob, s.stellars[k]);
                if (sref == NULL) {
                    continue;
                }
                sblob = nov_store_data(store, sref, &slen);
                if (sblob == NULL ||
                    nov_spob_parse(&sp, s.stellars[k], sref->name, sblob,
                                   (size_t)slen) != NOV_OK) {
                    continue;
                }
                if ((sp.flags1 & NOV_SPOB_CAN_LAND) != 0u &&
                    (sp.flags1 & NOV_SPOB_UNINHABITED) == 0u) {
                    if (!gs->landable || sp.min_status < gs->min_status) {
                        gs->min_status = sp.min_status;
                    }
                    gs->landable = 1;
                }
            }
        }
        gs->link_count = 0;
        for (j = 0; j < NOV_SYST_MAX_HYPER && gs->link_count < NOV_SYST_MAX_HYPER;
             j++) {
            if (s.hyperlinks[j] > 0) {
                gs->links[gs->link_count++] = s.hyperlinks[j];
            }
        }
        gs->visited = 0;

        if (first) {
            g->min_x = gs->gx;
            g->max_x = gs->gx;
            g->min_y = gs->gy;
            g->max_y = gs->gy;
            first = 0;
        } else {
            if (gs->gx < g->min_x) {
                g->min_x = gs->gx;
            }
            if (gs->gx > g->max_x) {
                g->max_x = gs->gx;
            }
            if (gs->gy < g->min_y) {
                g->min_y = gs->gy;
            }
            if (gs->gy > g->max_y) {
                g->max_y = gs->gy;
            }
        }
        g->count++;
    }

    /* Re-resolve link ids to canonical map ids (name dedupe). */
    for (i = 0; i < g->count; i++) {
        int out = 0;
        for (j = 0; j < g->sys[i].link_count; j++) {
            int di = resolve_index(g, store, g->sys[i].links[j]);
            int k;
            int seen = 0;
            if (di < 0) {
                continue;
            }
            for (k = 0; k < out; k++) {
                if (g->sys[i].links[k] == g->sys[di].id) {
                    seen = 1;
                    break;
                }
            }
            if (!seen) {
                g->sys[i].links[out++] = g->sys[di].id;
            }
        }
        g->sys[i].link_count = out;
    }

    if (g->count > 0) {
        g->selected = 0;
    }
    printf("Galaxy map: %d systems  bounds x[%d..%d] y[%d..%d]\n", g->count,
           g->min_x, g->max_x, g->min_y, g->max_y);
    return g->count > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * PE: Bible oütf ModType 16 "map" — match.
 */
int nov_galaxy_reveal(nov_galaxy *g, nov_i16 from_id, int jumps)
{
    static unsigned char seen[NOV_GALAXY_MAX];
    int frontier[NOV_GALAXY_MAX];
    int next[NOV_GALAXY_MAX];
    int nf = 0;
    int nn;
    int hop;
    int revealed = 0;
    int start;
    int i;

    if (g == NULL || jumps < 1) {
        return 0;
    }
    start = nov_galaxy_find(g, from_id);
    if (start < 0) {
        return 0;
    }
    /*
     * `seen` tracks the walk, separately from `visited` — a system the
     * player has already charted must still be traversed through, or a
     * radius of two could not reach past a neighbour it already knows.
     */
    for (i = 0; i < NOV_GALAXY_MAX; i++) {
        seen[i] = 0;
    }
    seen[start] = 1;
    frontier[nf++] = start;
    for (hop = 0; hop < jumps && nf > 0; hop++) {
        nn = 0;
        for (i = 0; i < nf; i++) {
            const nov_galaxy_sys *s = &g->sys[frontier[i]];
            int k;

            for (k = 0; k < NOV_SYST_MAX_HYPER; k++) {
                int j = nov_galaxy_find(g, s->links[k]);

                if (j < 0 || seen[j]) {
                    continue;
                }
                seen[j] = 1;
                if (!g->sys[j].visited) {
                    g->sys[j].visited = 1;
                    revealed++;
                }
                if (nn < NOV_GALAXY_MAX) {
                    next[nn++] = j;
                }
            }
        }
        for (i = 0; i < nn; i++) {
            frontier[i] = next[i];
        }
        nf = nn;
    }
    return revealed;
}

/*
 * The exploration level, DERIVED here rather than stored: 2 where the
 * player has been, 1 one hyperlink out from there, 0 beyond. The map
 * draws a name at 1 and unlocks goods and services at 2.
 *
 * The two-level encoding is ours. The PE keeps them in different places:
 * arrival writes 1 — never 2 — into sÿst +0x90,
 *
 *   sVar3 = FUN_0046b9b0(sVar5);
 *   if (*(short *)(sVar3 * 0x1fc + 0x90 + DAT_005912b0) < 1) {
 *       *(undefined2 *)(sVar3 * 0x1fc + 0x90 + DAT_005912b0) = 1;
 *   }
 *
 * and the "one hop out" ring is a separate byte, +0x1ec, written by
 * RebuildSystemState for a visited system and each of its sixteen links
 * — and only when the source system itself passes +0x1eb and +0x1ed.
 * Every reader tests `+0x90 > 0`, never `== 2`.
 *
 * Nothing observable differs while our callers only ask ">= 1" or
 * ">= 2", but the encoding is not the PE's, and the source-side gate on
 * the neighbour ring has no counterpart here.
 *
 * PE: FUN_00432470 [RebuildSystemState] — close, the level that rebuild
 * leaves behind, held in one field instead of two.
 */
int nov_galaxy_known_level(const nov_galaxy *g, nov_i16 syst_id)
{
    int i = nov_galaxy_find(g, syst_id);
    int k;

    if (i < 0) {
        return 0;
    }
    if (g->sys[i].visited) {
        return 2;
    }
    /* One hop from anywhere you have been is "heard of". */
    for (k = 0; k < g->count; k++) {
        int l;

        if (!g->sys[k].visited) {
            continue;
        }
        for (l = 0; l < g->sys[k].link_count; l++) {
            if (g->sys[k].links[l] == syst_id) {
                return 1;
            }
        }
    }
    return 0;
}

/*
 * PE: FUN_00432470 [RebuildSystemState] — subset, marking one system known;
 * the PE recomputes syst+0x1ec for every system and lights each visited
 * system's neighbours too. FUN_00467970 is its second entry point: the
 * same rebuild prefixed by zeroing the whole 0x800-entry known array, so
 * a load starts from nothing rather than layering onto stale state.
 */
void nov_galaxy_visit(nov_galaxy *g, nov_i16 syst_id)
{
    int i = nov_galaxy_find(g, syst_id);
    if (i < 0) {
        return;
    }
    g->sys[i].visited = 1;
    g->selected = i;
}

/*
 * PE: none — a hyperlink lookup over our compacted table.
 */
int nov_galaxy_linked(const nov_galaxy *g, nov_i16 from_id, nov_i16 dest_id)
{
    int fi;
    int j;
    if (g == NULL) {
        return 0;
    }
    fi = nov_galaxy_find(g, from_id);
    if (fi < 0) {
        return 0;
    }
    for (j = 0; j < g->sys[fi].link_count; j++) {
        if (g->sys[fi].links[j] == dest_id) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: none — keyboard cycling of the map selection; the PE's map picks by
 * mouse hit test (FUN_004a3aa0).
 */
void nov_galaxy_select_delta(nov_galaxy *g,
                             nov_i16 from_id,
                             int delta,
                             int only_linked)
{
    int fi;
    int n;
    int idx;
    int tries;

    if (g == NULL || g->count <= 0) {
        return;
    }
    if (delta == 0) {
        return;
    }
    if (!only_linked) {
        if (g->selected < 0) {
            g->selected = 0;
        }
        g->selected = (g->selected + delta) % g->count;
        if (g->selected < 0) {
            g->selected += g->count;
        }
        return;
    }

    fi = nov_galaxy_find(g, from_id);
    if (fi < 0 || g->sys[fi].link_count <= 0) {
        return;
    }
    n = g->sys[fi].link_count;
    idx = 0;
    if (g->selected >= 0) {
        nov_i16 cur = g->sys[g->selected].id;
        for (tries = 0; tries < n; tries++) {
            if (g->sys[fi].links[tries] == cur) {
                idx = tries;
                break;
            }
        }
    }
    idx = (idx + delta) % n;
    if (idx < 0) {
        idx += n;
    }
    {
        int di = nov_galaxy_find(g, g->sys[fi].links[idx]);
        if (di >= 0) {
            g->selected = di;
        }
    }
}

/*
 * PE: FUN_00456ca0 — close.
 *
 * The linked branch matches: a random one of the gate's own links,
 * retried until it resolves, and the true no-candidate case returns -1
 * for the caller to fizzle (the PE shows STR# 2002 idx 0x54/0x56 and
 * plays a sound; the caller prints the "not connected" line).
 *
 * The UNLINKED branch deviates on purpose. The PE picks ONE random
 * wormhole out of the whole galaxy — linked or not — and if that single
 * pick happens to land on a LINKED wormhole it does not retry: sVar5
 * stays -1 and the tail sets the destination to the CURRENT system, so
 * the jump plays out but lands you where you started. We instead build
 * the list of only-unlinked wormholes and pick uniformly among them, so
 * an unlinked gate always delivers a real destination and never a
 * jump-to-self. A bounded fallback keeps a broken rnd from hanging. #51.
 */
nov_i16 nov_galaxy_wormhole_dest(const nov_galaxy *g,
                                 const nov_store *store,
                                 const nov_spob *gate,
                                 nov_i16 cur_syst,
                                 int (*rnd)(int))
{
    int links = 0;
    int k;
    int tries;

    if (g == NULL || store == NULL || gate == NULL || rnd == NULL) {
        return -1;
    }
    for (k = 0; k < 8; k++) {
        if (gate->hyper_links[k] >= 128) {
            links++;
        }
    }

    if (links > 0) {
        /* A linked wormhole goes to a random one of ITS links. */
        for (tries = 0; tries < 1000; tries++) {
            nov_i16 sp = gate->hyper_links[rnd(8)];
            nov_i16 sy;

            if (sp < 128) {
                continue;
            }
            sy = (sp >= 128 && sp <= 2175) ? g->spob_syst[sp - 128]
                                           : (nov_i16)-1;
            if (sy >= 0) {
                return sy;
            }
        }
        for (k = 0; k < 8; k++) {
            nov_i16 sp = gate->hyper_links[k];

            if (sp >= 128 && sp <= 2175 && g->spob_syst[sp - 128] >= 0) {
                return g->spob_syst[sp - 128];
            }
        }
        return -1;
    }

    /* Unlinked: any other wormhole in the galaxy, outside this system. */
    {
        nov_type t;
        nov_i16 cand[0x100];
        int nc = 0;
        size_t i;

        if (nov_type_parse("spob", &t) != NOV_OK) {
            return -1;
        }
        for (i = 0; i < store->ref_count && nc < 0x100; i++) {
            const nov_res_ref *r = &store->refs[i];
            const nov_u8 *blob;
            nov_u32 len = 0;
            nov_spob sp;
            nov_i16 sy;

            if (!nov_type_eq(&r->type, &t) || r->id == gate->id) {
                continue;
            }
            blob = nov_store_data(store, r, &len);
            if (blob == NULL ||
                nov_spob_parse(&sp, r->id, r->name, blob, (size_t)len) !=
                    NOV_OK) {
                continue;
            }
            if ((sp.flags2 & NOV_SPOB2_WORMHOLE) == 0u) {
                continue;
            }
            /*
             * An unlinked wormhole connects only to other UNLINKED
             * wormholes. FUN_00456ca0's candidate filter is
             *
             *   sVar3 = FUN_0046ebb0(spob);      // count its link slots
             *   if (sVar3 == 0) { ... count it ... }
             *
             * so a candidate that carries its own destination list is
             * excluded. Without this test an unlinked wormhole could drop
             * you at one that has an explicit destination, which the
             * original never does.
             */
            {
                int cl = 0;
                int q;

                for (q = 0; q < 8; q++) {
                    if (sp.hyper_links[q] >= 128) {
                        cl++;
                    }
                }
                if (cl != 0) {
                    continue;
                }
            }
            sy = (r->id >= 128 && r->id <= 2175)
                     ? g->spob_syst[r->id - 128]
                     : (nov_i16)-1;
            if (sy < 0 || sy == cur_syst) {
                continue;
            }
            cand[nc++] = sy;
        }
        if (nc < 1) {
            return -1; /* the PE's "wormhole is not connected" case */
        }
        return cand[rnd(nc)];
    }
}
