#include "nov_misn.h"

#include "nov_endian.h"
#include "nov_rmap.h"
#include "nov_spob.h"

#include <stdio.h>
#include <string.h>

/*
 * mïsn binary prefix (Bible field order + CE dump):
 *  0 AvailStel, 2 AvailLoc, 4 AvailRecord, 6 AvailRating, 8 AvailRandom
 * 10 TravelStel, 12 ReturnStel, 14 CargoType, 16 CargoQty
 * 18 PickupMode, 20 DropOffMode, 22 ScanMask…, 28 PayVal (i32)
 * 32 ShipCount
 */

void nov_misn_log_init(nov_misn_log *log)
{
    if (log == NULL) {
        return;
    }
    memset(log, 0, sizeof(*log));
}

int nov_misn_parse(nov_misn *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 36u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    out->avail_stel = nov_read_be16s(data + 0);
    out->avail_loc = nov_read_be16s(data + 2);
    out->avail_record = nov_read_be16s(data + 4);
    out->avail_rating = nov_read_be16s(data + 6);
    out->avail_random = nov_read_be16s(data + 8);
    out->travel_stel = nov_read_be16s(data + 10);
    out->return_stel = nov_read_be16s(data + 12);
    out->cargo_type = nov_read_be16s(data + 14);
    out->cargo_qty = nov_read_be16s(data + 16);
    out->pickup_mode = nov_read_be16s(data + 18);
    out->dropoff_mode = nov_read_be16s(data + 20);
    out->pay_val = nov_read_be32s(data + 28);
    out->ship_count = nov_read_be16s(data + 32);

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "mission %d", (int)id);
    }
    return NOV_OK;
}

nov_i16 nov_misn_desc_id(nov_i16 misn_id)
{
    return (nov_i16)(4000 + ((int)misn_id - 128));
}

static int roll_available(const nov_misn *m, unsigned seed)
{
    int pct;
    unsigned r;
    if (m == NULL) {
        return 0;
    }
    pct = (int)m->avail_random;
    if (pct >= 100 || pct <= 0) {
        /* 0 or 100 or negative: treat 100/0 as always; negative = always for stub */
        if (pct == 0) {
            return 1; /* many missions use 0 in CE dump as always */
        }
        if (pct < 0) {
            return 1;
        }
        return 1;
    }
    r = (seed * 1103515245u + 12345u + (unsigned)m->id * 17u) % 100u;
    return (int)r < pct;
}

static int avail_at_spob(const nov_misn *m, nov_i16 spob_id)
{
    if (m == NULL) {
        return 0;
    }
    if (m->avail_stel == -1) {
        return 1; /* any inhabited — caller filters port */
    }
    if (m->avail_stel >= 128 && m->avail_stel <= 2175) {
        return m->avail_stel == spob_id;
    }
    /* Special ranges (govt/adjacent): allow for stub exploration */
    if (m->avail_stel >= 5000) {
        return 1;
    }
    return 0;
}

int nov_misn_build_offers(nov_misn_offer *out,
                          int max_out,
                          const nov_store *store,
                          nov_i16 spob_id,
                          int avail_loc,
                          unsigned seed)
{
    nov_type t;
    int id;
    int n = 0;

    if (out == NULL || store == NULL || max_out <= 0) {
        return 0;
    }
    (void)nov_type_parse("misn", &t);

    for (id = 128; id < 1128 && n < max_out; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_misn m;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_misn_parse(&m, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (m.avail_loc != (nov_i16)avail_loc) {
            continue;
        }
        if (!avail_at_spob(&m, spob_id)) {
            continue;
        }
        if (!roll_available(&m, seed)) {
            continue;
        }
        /* Skip invisible missions (flags not fully parsed — skip ship-goal only
         * bounties that need special ships for first slice? keep them listed) */
        out[n].def = m;
        out[n].active_slot = -1;
        n++;
    }
    return n;
}

static nov_i16 pick_random_inhabited(const nov_store *store,
                                     nov_i16 avoid_spob,
                                     unsigned seed)
{
    nov_type t;
    int id;
    nov_i16 found[64];
    int n = 0;

    (void)nov_type_parse("spob", &t);
    for (id = 128; id < 600 && n < 64; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_spob_parse(&sp, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (!nov_spob_can_land(&sp)) {
            continue;
        }
        if (sp.id == avoid_spob) {
            continue;
        }
        found[n++] = sp.id;
    }
    if (n <= 0) {
        return -1;
    }
    return found[(seed * 7u + 13u) % (unsigned)n];
}

static nov_i16 resolve_stel(nov_i16 code,
                            nov_i16 accept_spob,
                            const nov_store *store,
                            unsigned seed)
{
    if (code == -1) {
        return -1;
    }
    if (code == -4) {
        return accept_spob;
    }
    if (code == -2 || code == -3) {
        return pick_random_inhabited(store, accept_spob, seed);
    }
    if (code >= 128 && code <= 2175) {
        return code;
    }
    /* Random govt ranges etc. — pick random inhabited */
    if (code >= 9999) {
        return pick_random_inhabited(store, accept_spob, seed + (unsigned)code);
    }
    return -1;
}

int nov_misn_accept(nov_misn_log *log,
                    const nov_misn *def,
                    nov_i16 accept_spob,
                    const nov_store *store,
                    nov_i16 current_syst_id)
{
    int i;
    nov_misn_active *a;
    unsigned seed;

    if (log == NULL || def == NULL) {
        return -1;
    }
    if (log->active_count >= NOV_MISN_ACTIVE_MAX) {
        return -1;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        if (!log->active[i].used) {
            break;
        }
    }
    if (i >= NOV_MISN_ACTIVE_MAX) {
        return -1;
    }
    a = &log->active[i];
    memset(a, 0, sizeof(*a));
    a->used = 1;
    a->def = *def;
    a->accept_spob = accept_spob;
    seed = (unsigned)def->id * 31u + (unsigned)accept_spob * 17u +
           (unsigned)current_syst_id;
    a->travel_spob =
        resolve_stel(def->travel_stel, accept_spob, store, seed);
    a->return_spob =
        resolve_stel(def->return_stel, accept_spob, store, seed + 99u);
    /* If no travel required, mark travel done. */
    if (a->travel_spob < 0 || def->travel_stel == -1) {
        a->visited_travel = 1;
    } else {
        a->visited_travel = 0;
    }
    log->active_count++;
    return i;
}

int nov_misn_on_land(nov_misn_log *log, nov_i16 spob_id, int *out_completed)
{
    int i;
    int pay = 0;
    int done = 0;

    if (out_completed) {
        *out_completed = 0;
    }
    if (log == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        nov_misn_active *a = &log->active[i];
        if (!a->used) {
            continue;
        }
        if (a->travel_spob > 0 && spob_id == a->travel_spob) {
            a->visited_travel = 1;
            printf("Mission \"%s\": reached travel goal.\n", a->def.name);
        }
        if (!a->visited_travel) {
            continue;
        }
        /* Complete on return (or any land if no return). */
        if (a->return_spob > 0 && spob_id != a->return_spob) {
            continue;
        }
        if (a->return_spob < 0 && a->travel_spob > 0 &&
            spob_id != a->travel_spob) {
            /* No return: complete when travel done and land again anywhere?
             * Prefer complete only on travel for -1 return. */
            if (spob_id != a->travel_spob) {
                continue;
            }
        }
        if (a->def.pay_val > 0) {
            pay += (int)a->def.pay_val;
        }
        printf("Mission complete: \"%s\"  +%d cr\n", a->def.name,
               a->def.pay_val > 0 ? (int)a->def.pay_val : 0);
        a->used = 0;
        log->active_count--;
        done++;
    }
    if (out_completed) {
        *out_completed = done;
    }
    return pay;
}
