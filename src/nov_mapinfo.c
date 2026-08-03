#include "nov_mapinfo.h"

#include "nov_spob.h"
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
