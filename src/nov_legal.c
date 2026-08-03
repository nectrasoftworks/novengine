#include "nov_legal.h"

#include "nov_rmap.h"
#include "nov_syst.h"

#include <math.h>
#include <string.h>

/*
 * PE: none — our own topology mirror; the PE walks the live sÿst table.
 */
void nov_legal_map_init(nov_legal_map *m)
{
    int i;
    int j;
    if (m == NULL) {
        return;
    }
    memset(m, 0, sizeof(*m));
    for (i = 0; i < NOV_LEGAL_MAX_SYST; i++) {
        m->syst[i].govt = -2; /* absent */
        for (j = 0; j < 16; j++) {
            m->syst[i].links[j] = -1;
        }
    }
}

/*
 * PE: none — same mirror, built from the store so this module needs no
 * world state.
 */
int nov_legal_map_load(nov_legal_map *m, const nov_store *store)
{
    nov_type t;
    int id;
    if (m == NULL || store == NULL) {
        return 0;
    }
    nov_legal_map_init(m);
    if (nov_type_parse("syst", &t) != NOV_OK) {
        return 0;
    }
    for (id = 128; id < NOV_LEGAL_MAX_SYST; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_syst s;
        int j;
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_syst_parse(&s, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        m->syst[id].govt = s.government;
        m->syst[id].inhabited = 1; /* every real sÿst reacts (PE +0x1eb) */
        for (j = 0; j < 16 && j < NOV_SYST_MAX_HYPER; j++) {
            m->syst[id].links[j] = s.hyperlinks[j];
        }
        m->count++;
    }
    return m->count;
}

/*
 * Seed every system's record from its government's InitialRec.
 *
 * PE: Bible gövt InitialRec — match.
 */
void nov_legal_init(nov_legal *l,
                    const nov_legal_map *map,
                    const nov_govt_table *govts)
{
    int i;
    if (l == NULL) {
        return;
    }
    memset(l, 0, sizeof(*l));
    if (map == NULL) {
        return;
    }
    for (i = 0; i < NOV_LEGAL_MAX_SYST; i++) {
        const nov_govt *g;
        if (map->syst[i].govt < -1) {
            continue;
        }
        g = nov_govt_get(govts, map->syst[i].govt);
        l->rec[i] = g != NULL ? g->initial_rec : 0;
    }
}

/*
 * PE: none — accessor; the PE indexes DAT_00733bc8 directly.
 */
nov_i16 nov_legal_get(const nov_legal *l, nov_i16 syst_id)
{
    if (l == NULL || syst_id < 0 || syst_id >= NOV_LEGAL_MAX_SYST) {
        return 0;
    }
    return l->rec[syst_id];
}

/*
 * PE: none — accessor; the PE clamps inline against DAT_005757e0 /
 * DAT_005757e4.
 */
void nov_legal_set(nov_legal *l, nov_i16 syst_id, int value)
{
    if (l == NULL || syst_id < 0 || syst_id >= NOV_LEGAL_MAX_SYST) {
        return;
    }
    if (value > NOV_LEGAL_MAX) {
        value = NOV_LEGAL_MAX;
    }
    if (value < NOV_LEGAL_MIN) {
        value = NOV_LEGAL_MIN;
    }
    l->rec[syst_id] = (nov_i16)value;
}

/*
 * PE: FUN_00466fc0 — subset, the govt+0x48 penalty-table lookup.
 */
int nov_legal_penalty(const nov_govt_table *govts, nov_i16 govt, int crime)
{
    const nov_govt *g = nov_govt_get(govts, govt);
    if (g == NULL) {
        return 0;
    }
    switch (crime) {
    case NOV_CRIME_SMUGGLE:
        return g->smug_penalty;
    case NOV_CRIME_DISABLE:
        return g->disab_penalty;
    case NOV_CRIME_BOARD:
        return g->board_penalty;
    case NOV_CRIME_KILL:
        return g->kill_penalty;
    case NOV_CRIME_SHOOT:
        return g->shoot_penalty;
    default:
        return 0;
    }
}

/*
 * PE: FUN_00401800 — subset, the ScanFine / CrimeTol arithmetic; the
 * confiscation and the turn hostile are the caller's.
 */
int nov_legal_scan_fine(const nov_govt_table *govts,
                        nov_i16 govt,
                        int legal_record,
                        int contraband,
                        int player_credits,
                        int *out_attack)
{
    const nov_govt *g = nov_govt_get(govts, govt);
    int fine;

    if (out_attack != NULL) {
        *out_attack = 0;
    }
    if (g == NULL) {
        return 0;
    }
    /*
     * Bible: a record below CrimeTol means they attack rather than fine.
     * (CrimeTol is the tolerance; the record is negative when criminal.)
     * Negative CrimeTol means no attack rule — same reading as
     * nov_govt_hostile_to_player, so the two paths agree on plug-in data.
     */
    if (g->crime_tol >= 0 && legal_record < -(int)g->crime_tol) {
        if (out_attack != NULL) {
            *out_attack = 1;
        }
        return 0;
    }
    if (!contraband) {
        return 0; /* clean scan: nothing happens */
    }
    fine = (int)g->scan_fine;
    if (fine == 0) {
        return 0; /* Bible: warning only */
    }
    if (fine < 0) {
        /* Bible: -5 means 5 % of the player's cash. */
        long pct = (long)(-fine);
        long amount = ((long)player_credits * pct) / 100L;
        if (amount < 0) {
            amount = 0;
        }
        fine = (int)amount;
    }
    if (fine > player_credits) {
        fine = player_credits; /* cannot take more than they have */
    }
    return fine;
}

/*
 * The penalty one system records for one crime, before the flood fill
 * spreads it.
 *
 * PE: FUN_00467140 — subset, the per-system arm of the walk. The four
 * constants are the PE's and have been read back out of the binary:
 * 0.5 at 0x005757c8 for the ally and enemy cross-scale, 0.25 at
 * 0x005757f0 for uninhabited space, 0.65 at 0x005757e8 per hop, and the
 * +/-32000 clamp as floats at 0x005757e0 and 0x005757e4.
 */
double nov_legal_delta(const nov_govt_table *govts,
                       nov_i16 syst_govt,
                       nov_i16 victim_govt,
                       int crime,
                       double scale)
{
    const nov_govt *gs;
    double pen;

    /* Uninhabited / independent space: a fraction of the victim's penalty. */
    if (syst_govt < 0) {
        const nov_govt *gv = nov_govt_get(govts, victim_govt);
        if (gv == NULL) {
            return 0.0;
        }
        pen = (double)nov_legal_penalty(govts, victim_govt, crime);
        if ((gv->flags & NOV_GOVT_XENOPHOBIC) != 0u) {
            /* PE inverts for xenophobic victims. */
            return -pen * NOV_LEGAL_CROSS_SCALE * scale;
        }
        return pen * NOV_LEGAL_INDEP_SCALE * scale;
    }

    gs = nov_govt_get(govts, syst_govt);
    if (gs == NULL) {
        return 0.0;
    }

    /* The victim's own space reacts at full strength. */
    if (victim_govt == syst_govt) {
        return (double)nov_legal_penalty(govts, victim_govt, crime) * scale;
    }

    /* Independent victim: only xenophobes and nosy govts care. */
    if (victim_govt < 0) {
        pen = (double)nov_legal_penalty(govts, syst_govt, crime);
        if ((gs->flags & NOV_GOVT_XENOPHOBIC) != 0u) {
            return -pen * NOV_LEGAL_CROSS_SCALE * scale;
        }
        if ((gs->flags & NOV_GOVT_ATTACK_CRIMINAL) != 0u) {
            return pen * NOV_LEGAL_CROSS_SCALE * scale;
        }
        return 0.0;
    }

    /*
     * PE: allies of the victim record the victim's full penalty; everyone
     * who is *not* allied to the victim — enemies and unrelated governments
     * alike — records half of their own penalty as an improvement.
     */
    if (nov_govt_allied(govts, syst_govt, victim_govt)) {
        return (double)nov_legal_penalty(govts, victim_govt, crime) * scale;
    }
    return -(double)nov_legal_penalty(govts, syst_govt, crime) *
           NOV_LEGAL_CROSS_SCALE * scale;
}

/*
 * One system, then its links with a decayed scale.
 *
 * PE: FUN_00467140 — close, the same decayed flood fill and the same
 * guard array, with three differences, all logged on the tracker:
 *
 *   - the PE walks the DUPLICATE-SYSTEM CHAIN at each stop. Systems
 *     sharing a galaxy position are chained through +0xb8 from the group
 *     head at +0xba, and the penalty lands on every one of them. This
 *     applies it to the one system and stops.
 *   - the PE recurses into the hyperlinks only if at least one system in
 *     that chain actually moved. A penalty too small to shift anybody
 *     stops there; ours keeps spreading while the scale is above 0.01.
 *   - we cap the depth at 8; the PE relies on the guard array alone.
 */
static int legal_walk(nov_legal *l,
                      const nov_legal_map *map,
                      const nov_govt_table *govts,
                      int syst_id,
                      nov_i16 victim_govt,
                      int crime,
                      double scale,
                      int depth)
{
    double delta;
    int changed = 0;
    int j;

    if (syst_id < 0 || syst_id >= NOV_LEGAL_MAX_SYST || depth > 8) {
        return 0;
    }
    if (l->seen[syst_id]) {
        return 0;
    }
    l->seen[syst_id] = 1;
    if (map->syst[syst_id].govt < -1 || !map->syst[syst_id].inhabited) {
        return 0;
    }

    delta = nov_legal_delta(govts, map->syst[syst_id].govt, victim_govt, crime,
                            scale);
    if (delta != 0.0) {
        /* PE subtracts the penalty: a positive penalty worsens the record. */
        double v = (double)l->rec[syst_id] - delta;
        int iv;
        if (v > (double)NOV_LEGAL_MAX) {
            v = (double)NOV_LEGAL_MAX;
        }
        if (v < (double)NOV_LEGAL_MIN) {
            v = (double)NOV_LEGAL_MIN;
        }
        iv = (int)(v < 0.0 ? v - 0.5 : v + 0.5);
        if (iv != (int)l->rec[syst_id]) {
            l->rec[syst_id] = (nov_i16)iv;
            changed++;
        }
    }

    /* Neighbours hear about it, with less force each hop. */
    if (scale * NOV_LEGAL_HOP_DECAY > 0.01) {
        for (j = 0; j < 16; j++) {
            nov_i16 nb = map->syst[syst_id].links[j];
            if (nb < 128) {
                continue;
            }
            changed += legal_walk(l, map, govts, nb, victim_govt, crime,
                                  scale * NOV_LEGAL_HOP_DECAY, depth + 1);
        }
    }
    return changed;
}

/*
 * PE: FUN_00466fc0 — subset, the record half; the PE also wakes nearby
 * patrols and can revoke ranks over the same crime.
 */
int nov_legal_apply(nov_legal *l,
                    const nov_legal_map *map,
                    const nov_govt_table *govts,
                    nov_i16 syst_id,
                    nov_i16 victim_govt,
                    int crime)
{
    const nov_govt *gv;
    if (l == NULL || map == NULL) {
        return 0;
    }
    /*
     * PE FUN_00466fc0: govts with flag 0x0800 are exempt — nothing is
     * recorded against them at all.
     */
    gv = nov_govt_get(govts, victim_govt);
    if (gv != NULL && (gv->flags & 0x0800u) != 0u) {
        return 0;
    }
    memset(l->seen, 0, sizeof(l->seen));
    return legal_walk(l, map, govts, syst_id, victim_govt, crime, 1.0, 0);
}

/*
 * PE: FUN_00468d90 — match.
 *
 * Written as the PE writes it: a run of independent tests from mildest to
 * harshest, each overwriting the last, rather than an if/else chain. The
 * two orderings agree, but the PE's makes the ladder readable as a table
 * and puts the record == 0 test AFTER the whole negative run, which is
 * the only reason a record of exactly zero does not come out as
 * "No Convictions".
 */
int nov_legal_status_index(int record,
                           int crime_tol,
                           int dominated,
                           int undominated,
                           int govt_xenophobic)
{
    int t = crime_tol;
    int idx = 0;

    if (record < 0) {
        idx = 2;
    }
    if (record < -t) {
        idx = 3;
    }
    if (record < t * -4) {
        idx = 4;
    }
    if (record < t * -16) {
        idx = 5;
    }
    if (record < t * -64) {
        idx = 6;
    }
    if (record < t * -256) {
        idx = 7;
    }
    if (record < t * -1024) {
        idx = 8;
    }
    if (record < t * -4096) {
        idx = 9;
    }
    if (record == 0) {
        idx = 1;
    }
    if (record > 0) {
        idx = 10;
    }
    if (record > t * 4) {
        idx = 11;
    }
    if (record > t * 16) {
        idx = 12;
    }
    if (record > t * 64) {
        idx = 13;
    }
    if (record > t * 256) {
        idx = 14;
    }
    if (record > t * 1024) {
        idx = 15;
    }

    if (dominated > 0) {
        idx = (undominated < 1) ? NOV_LEGAL_STATUS_DOM_TOTAL
                                : NOV_LEGAL_STATUS_DOM_PARTIAL;
    }
    if (govt_xenophobic) {
        idx = NOV_LEGAL_STATUS_XENOPHOBIC;
    }
    return idx;
}
