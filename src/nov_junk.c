#include "nov_junk.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * Copy a bounded C string field off the record.
 *
 * PE: none — string plumbing.
 */
static void jk_cstr(char *dst, size_t dst_sz,
                    const nov_u8 *data, size_t size,
                    size_t off, size_t field)
{
    size_t i = 0;

    if (dst == NULL || dst_sz == 0) {
        return;
    }
    dst[0] = '\0';
    if (data == NULL || off >= size) {
        return;
    }
    if (field > size - off) {
        field = size - off;
    }
    for (; i + 1 < dst_sz && i < field; i++) {
        if (data[off + i] == 0) {
            break;
        }
        dst[i] = (char)data[off + i];
    }
    dst[i] = '\0';
}

/*
 * Decode one jünk resource (0x2a4 bytes in CE data).
 *
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — match, its jünk pass (004c58c5):
 * the stellar lists keep the PE's rule that anything below 128 reads as
 * unused; ids stay ids here where the PE stores spöb indexes.
 */
int nov_junk_parse(nov_junk *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int k;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 0x26u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    for (k = 0; k < 8; k++) {
        nov_i16 s = nov_read_be16s(data + 0x00 + (size_t)k * 2u);
        nov_i16 b = nov_read_be16s(data + 0x10 + (size_t)k * 2u);

        out->sold_at[k] = s >= 128 ? s : -1;
        out->bought_at[k] = b >= 128 ? b : -1;
    }
    out->base_price = nov_read_be16s(data + 0x20);
    out->flags = nov_read_be16(data + 0x22);
    out->scan_mask = nov_read_be16(data + 0x24);
    jk_cstr(out->lc_name, sizeof(out->lc_name), data, size, 0x26, 64);
    jk_cstr(out->abbrev, sizeof(out->abbrev), data, size, 0x66, 64);
    jk_cstr(out->buy_on, sizeof(out->buy_on), data, size, 0xa6, 255);
    jk_cstr(out->sell_on, sizeof(out->sell_on), data, size, 0x1a5, 255);
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "junk %d", (int)id);
    }
    return NOV_OK;
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — match, the table's -1 defaults
 * pass (004c57e0).
 */
void nov_junk_table_init(nov_junk_table *t)
{
    if (t != NULL) {
        memset(t, 0, sizeof(*t));
    }
}

/*
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — subset, the jünk pass; the PE
 * walks resource ids 128..255 into the fixed table the same way.
 */
int nov_junk_table_load(nov_junk_table *t, const nov_store *store)
{
    nov_type ty;
    int id;
    int n = 0;

    if (t == NULL || store == NULL) {
        return 0;
    }
    nov_junk_table_init(t);
    if (nov_type_parse("junk", &ty) != NOV_OK) {
        return 0;
    }
    for (id = 128; id < 128 + NOV_JUNK_MAX; id++) {
        const nov_res_ref *ref = nov_store_find(store, &ty, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        int slot = id - 128;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_junk_parse(&t->def[slot], (nov_i16)id, ref->name, blob,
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
 * PE: FUN_0048c730 [TradeCenterDialog] — match, the row-seating scans.
 *
 * The record whose list names the spöb, ncb-gated. The PE's scan runs
 * the whole table without an early exit, so with several matching
 * records the LAST one keeps the row.
 */
static int junk_match(const nov_junk_table *t,
                      nov_i16 spob_id,
                      const nov_bits *bits,
                      int bought)
{
    int i;
    int k;
    int found = -1;

    if (t == NULL || spob_id < 128) {
        return -1;
    }
    for (i = 0; i < NOV_JUNK_MAX; i++) {
        const nov_junk *j = &t->def[i];
        const nov_i16 *list;
        const char *gate;

        if (!t->loaded[i]) {
            continue;
        }
        list = bought ? j->bought_at : j->sold_at;
        gate = bought ? j->buy_on : j->sell_on;
        for (k = 0; k < 8; k++) {
            if (list[k] != spob_id) {
                continue;
            }
            if (bits != NULL && gate[0] != '\0' &&
                !nov_bits_eval(bits, gate)) {
                continue;
            }
            found = i;
            break;
        }
    }
    return found;
}

/*
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its DAT_007d4bb2 scan.
 */
int nov_junk_bought_here(const nov_junk_table *t,
                         nov_i16 spob_id,
                         const nov_bits *bits)
{
    return junk_match(t, spob_id, bits, 1);
}

/*
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its DAT_007d4bb4 scan.
 */
int nov_junk_sold_here(const nov_junk_table *t,
                       nov_i16 spob_id,
                       const nov_bits *bits)
{
    return junk_match(t, spob_id, bits, 0);
}

/*
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its two price builds
 * (base × mult into DAT_005979d2, base ÷ mult into DAT_005979d4).
 */
int nov_junk_price(nov_i16 base_price, float spread, int bought_here_row)
{
    float p;

    if (base_price <= 0 || spread <= 0.0f) {
        return 0;
    }
    if (bought_here_row) {
        p = (float)base_price * spread;
    } else {
        p = (float)base_price / spread;
    }
    return (int)p; /* PE truncation */
}
