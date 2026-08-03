#include "nov_mapinfo.h"

#include "nov_spob.h"
#include "nov_strl.h"
#include "nov_syst.h"

#include <stdio.h>
#include <string.h>
#include "nov_trade.h"

/*
 * Walk the stellars of one system, handing each to `visit`.
 *
 * PE: none — the PE's spöb table is resident and indexed by system; we
 * re-read the resources through the galaxy's spöb -> system map.
 */
static unsigned mapinfo_scan(const nov_store *store,
                             const nov_i16 *spob_syst,
                             nov_i16 syst_id,
                             unsigned (*visit)(const nov_spob *))
{
    nov_type t;
    unsigned bits = 0;
    int id;

    if (store == NULL || spob_syst == NULL || syst_id < 0 ||
        nov_type_parse("spob", &t) != NOV_OK) {
        return 0;
    }
    /* spob_syst is indexed by (spöb id - 128), as map_spob_syst reads it. */
    for (id = 128; id < 128 + 0x800; id++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;

        if (spob_syst[id - 128] != syst_id) {
            continue;
        }
        ref = nov_store_find(store, &t, (nov_i16)id);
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
        bits |= visit(&sp);
    }
    return bits;
}

/* PE: FUN_00468210 — match, one stellar's contribution. */
static unsigned goods_of(const nov_spob *sp)
{
    unsigned bits = 0;
    int c;

    /*
     * The price-level test is gated on the commodity-exchange bit
     * (Flags1 0x0002): twelve shipped stellars carry level bits with
     * the flag clear, and the PE advertises none of them.
     */
    if (!nov_spob_has_trade(sp)) {
        return 0;
    }
    for (c = 0; c < NOV_CARGO_TYPES; c++) {
        if (nov_trade_level(sp, c) != 0) {
            bits |= 1u << c;
        }
    }
    return bits;
}

/* PE: FUN_004682d0 — match, one stellar's contribution. */
static unsigned services_of(const nov_spob *sp)
{
    unsigned bits = 0;

    if (nov_spob_has_trade(sp)) {
        bits |= NOV_MAPINFO_TRADING;
    }
    if (nov_spob_has_outfit(sp)) {
        bits |= NOV_MAPINFO_OUTFITTING;
    }
    if (nov_spob_has_shipyard(sp)) {
        bits |= NOV_MAPINFO_SHIPYARD;
    }
    return bits;
}

/*
 * PE: FUN_004a51f0 — match, its Goods Traded row filter.
 */
unsigned nov_mapinfo_goods(const nov_store *store,
                           const nov_i16 *spob_syst,
                           nov_i16 syst_id)
{
    return mapinfo_scan(store, spob_syst, syst_id, goods_of);
}

/*
 * PE: FUN_004a51f0 — match, its Services row filter.
 */
unsigned nov_mapinfo_services(const nov_store *store,
                              const nov_i16 *spob_syst,
                              nov_i16 syst_id)
{
    return mapinfo_scan(store, spob_syst, syst_id, services_of);
}

/*
 * Append, never past the end.
 *
 * PE: none — string plumbing.
 */
static void mi_app(char *out, size_t sz, const char *text)
{
    size_t len;

    if (out == NULL || text == NULL) {
        return;
    }
    len = strlen(out);
    snprintf(out + len, sz > len ? sz - len : 0, "%s", text);
}

/*
 * PE: FUN_004a51f0 — match; see nov_mapinfo.h.
 */
int nov_mapinfo_ports(char *out,
                      size_t sz,
                      const nov_store *store,
                      const nov_i16 *spob_syst,
                      nov_i16 syst_id)
{
    nov_type t;
    int id;
    int n = 0;

    if (out == NULL || sz == 0) {
        return -1;
    }
    out[0] = '\0';
    if (store == NULL || spob_syst == NULL || syst_id < 0 ||
        nov_type_parse("spob", &t) != NOV_OK) {
        return 0;
    }
    for (id = 128; id < 128 + 0x800; id++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;

        if (spob_syst[id - 128] != syst_id) {
            continue;
        }
        ref = nov_store_find(store, &t, (nov_i16)id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_spob_parse(&sp, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        /*
         * The PE's port loop tests only the uninhabited flag and
         * FUN_0046e3f0 — the transit test lives elsewhere and is never
         * called here — so all 19 shipped hypergates ARE listed, and a
         * system whose only stellar is a gate names the gate rather
         * than reading "None".
         */
        if ((sp.flags1 & NOV_SPOB_UNINHABITED) != 0u ||
            !nov_spob_can_land_state(&sp, 0) || sp.name[0] == '\0') {
            continue;
        }
        if (n > 0) {
            mi_app(out, sz, ", ");
        }
        mi_app(out, sz, sp.name);
        n++;
    }
    if (n == 0) {
        char none[32];

        if (nov_strl_get_one(store, 2002, 335, none, sizeof(none)) == NOV_OK &&
            none[0] != '\0') {
            mi_app(out, sz, none);
        } else {
            mi_app(out, sz, "None");
        }
    }
    return n;
}

/*
 * PE: FUN_004a51f0 — match; see nov_mapinfo.h.
 */
int nov_mapinfo_hazards(char *out,
                        size_t sz,
                        const nov_store *store,
                        const nov_i16 *spob_syst,
                        const struct nov_syst *syst)
{
    const nov_syst *sy = (const nov_syst *)syst;
    int n = 0;

    if (out == NULL || sz == 0) {
        return -1;
    }
    out[0] = '\0';
    if (sy == NULL) {
        return 0;
    }
    /* Any stellar in the system with a non-zero Gravity shears. */
    if (store != NULL && spob_syst != NULL) {
        nov_type t;
        int id;

        if (nov_type_parse("spob", &t) == NOV_OK) {
            for (id = 128; id < 128 + 0x800; id++) {
                const nov_res_ref *ref;
                const nov_u8 *blob;
                nov_u32 len = 0;
                nov_spob sp;

                if (spob_syst[id - 128] != sy->id) {
                    continue;
                }
                ref = nov_store_find(store, &t, (nov_i16)id);
                if (ref == NULL) {
                    continue;
                }
                blob = nov_store_data(store, ref, &len);
                if (blob != NULL &&
                    nov_spob_parse(&sp, (nov_i16)id, ref->name, blob,
                                   (size_t)len) == NOV_OK &&
                    sp.gravity != 0) {
                    mi_app(out, sz, "gravity shear");
                    n++;
                    break;
                }
            }
        }
    }
    /* Bible Asteroids 0..16; the PE's break points are 4 and 7. */
    if (sy->asteroids > 0) {
        if (n > 0) {
            mi_app(out, sz, ", ");
        }
        mi_app(out, sz, sy->asteroids < 4    ? "sparse asteroid field"
                        : sy->asteroids < 7  ? "moderate asteroid field"
                                             : "dense asteroid field");
        n++;
    }
    /* Interference 0..100; break points 0x22 (34) and 0x43 (67). */
    if (sy->interference > 0) {
        if (n > 0) {
            mi_app(out, sz, ", ");
        }
        mi_app(out, sz, sy->interference < 0x22   ? "light interference"
                        : sy->interference < 0x43 ? "moderate interference"
                                                  : "heavy interference");
        n++;
    }
    /* Murk 0..100; break points 0x1f (31) and 0x3d (61). */
    if (sy->murk > 0) {
        if (n > 0) {
            mi_app(out, sz, ", ");
        }
        mi_app(out, sz, sy->murk < 0x1f   ? "reduced visibility"
                        : sy->murk < 0x3d ? "severely reduced visibility"
                                          : "greatly reduced visibility");
        n++;
    }
    if (n == 0) {
        char none[32];

        if (store != NULL &&
            nov_strl_get_one(store, 2002, 335, none, sizeof(none)) == NOV_OK &&
            none[0] != '\0') {
            mi_app(out, sz, none);
        } else {
            mi_app(out, sz, "None");
        }
    } else if (out[0] >= 'a' && out[0] <= 'z') {
        out[0] = (char)(out[0] - 'a' + 'A');
    }
    return n;
}
