#include "nov_oops.h"

#include "nov_endian.h"
#include "nov_rnd.h"
#include "nov_trade.h"

#include <stdio.h>
#include <string.h>

/*
 * Decode one öops resource (282 bytes in CE data).
 *
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — match, its öops pass
 * (004c4ec3..): five BE shorts then the ActivateOn string at +0xa.
 */
int nov_oops_parse(nov_oops *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    size_t i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 10u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    out->stellar = nov_read_be16s(data + 0);
    out->commodity = nov_read_be16s(data + 2);
    out->price_delta = nov_read_be16s(data + 4);
    out->duration = nov_read_be16s(data + 6);
    out->freq = nov_read_be16s(data + 8);
    if (size > 10u) {
        size_t rem = size - 10u;

        if (rem > 255u) {
            rem = 255u;
        }
        for (i = 0; i < rem && i + 1 < sizeof(out->activate_on); i++) {
            if (data[10 + i] == 0) {
                break;
            }
            out->activate_on[i] = (char)data[10 + i];
        }
        out->activate_on[i] = '\0';
    }
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "oops %d", (int)id);
    }
    return NOV_OK;
}

/*
 * PE: FUN_00424f90 [OopsDayTick] — close, its idle-record reset arm.
 * One arm is not modelled: an idle record with the byte at +0x20d set
 * and a NEGATIVE Duration gets days_left = 2 — the field behind that
 * byte is unidentified, so the arm waits on it.
 */
void nov_oops_table_init(nov_oops_table *t)
{
    int i;

    if (t == NULL) {
        return;
    }
    memset(t, 0, sizeof(*t));
    for (i = 0; i < NOV_OOPS_MAX; i++) {
        t->st[i].active_spob = -1;
        t->st[i].days_left = -1;
    }
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — subset, the öops pass; the PE
 * walks resource ids 128..383 into the fixed table the same way.
 */
int nov_oops_table_load(nov_oops_table *t, const nov_store *store)
{
    nov_type ty;
    int id;
    int n = 0;

    if (t == NULL || store == NULL) {
        return 0;
    }
    nov_oops_table_init(t);
    if (nov_type_parse("oops", &ty) != NOV_OK) {
        return 0;
    }
    for (id = 128; id < 128 + NOV_OOPS_MAX; id++) {
        const nov_res_ref *ref = nov_store_find(store, &ty, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        int slot = id - 128;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_oops_parse(&t->def[slot], (nov_i16)id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        t->loaded[slot] = 1;
        n++;
    }
    t->count = n;
    return n;
}

/*
 * PE: FUN_00424f90 [OopsDayTick] — close; see nov_oops.h.
 */
void nov_oops_day(nov_oops_table *t,
                  const nov_bits *bits,
                  nov_i16 (*pick_spob)(void *user),
                  void *user)
{
    int i;

    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_OOPS_MAX; i++) {
        nov_oops_state *st = &t->st[i];
        const nov_oops *d = &t->def[i];

        if (!t->loaded[i]) {
            st->active_spob = -1;
            st->days_left = -1;
            continue;
        }
        if (st->days_left >= 1) {
            st->days_left--;
            continue;
        }
        /* Idle: roll rnd(100)+1 <= Freq, then the ActivateOn gate. */
        if (nov_rnd(100) + 1 > (int)d->freq) {
            continue;
        }
        if (bits != NULL && d->activate_on[0] != '\0' &&
            !nov_bits_eval(bits, d->activate_on)) {
            continue;
        }
        if (d->stellar >= 128) {
            st->active_spob = d->stellar;
            st->days_left = d->duration;
        } else if (d->stellar == -1) {
            /*
             * "Any planet or station": the PE re-rolls random(0x800)
             * until it lands on a live, inhabited spöb slot. The caller
             * supplies that pick; without one the record stays idle.
             */
            if (pick_spob != NULL) {
                nov_i16 s = pick_spob(user);

                if (s >= 128) {
                    st->active_spob = s;
                    st->days_left = d->duration;
                }
            }
        }
        /* Stellar -2: news-only; the daily roll never activates it. */
    }
}

/*
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its öops scan.
 */
const nov_oops *nov_oops_active_at(const nov_oops_table *t,
                                   nov_i16 spob_id,
                                   int commodity)
{
    int i;
    const nov_oops *last = NULL;

    if (t == NULL || spob_id < 128) {
        return NULL;
    }
    /*
     * The PE scans every slot and, for each disaster hitting this
     * commodity here, resets the price to base and re-adds that
     * disaster's delta — so when two disasters overlap on one commodity
     * the LAST one in slot order wins, not the first. Keep scanning and
     * return the last match. #51.
     */
    for (i = 0; i < NOV_OOPS_MAX; i++) {
        if (t->loaded[i] && t->st[i].days_left > 0 &&
            t->st[i].active_spob == spob_id &&
            (int)t->def[i].commodity == commodity) {
            last = &t->def[i];
        }
    }
    return last;
}

/*
 * PE: FUN_0048c730 [TradeCenterDialog] — match, the base+delta override
 * with the five-credit floor.
 */
int nov_oops_price_override(const nov_oops_table *t,
                            nov_i16 spob_id,
                            int commodity,
                            int price)
{
    const nov_oops *d;
    int p;

    /*
     * No zero-price early-out: the PE applies a running disaster's
     * override whether or not the row trades here.
     */
    d = nov_oops_active_at(t, spob_id, commodity);
    if (d == NULL) {
        return price;
    }
    p = nov_trade_base_price(commodity) + (int)d->price_delta;
    if (p < 5) {
        p = 5; /* the PE floor again */
    }
    return p;
}
