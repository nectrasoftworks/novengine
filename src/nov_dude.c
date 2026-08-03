#include "nov_dude.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/*
 * Parse one dëde record — the pool of hulls, AI type, government and
 * boarding booty a spawned NPC draws from. The PE reads the same fields
 * in its düde loader block into DAT_005912cc.
 *
 * PE: FUN_004bd3c0 — subset, only the fields the engine consumes.
 */
int nov_dude_parse(nov_dude *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int i;
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    /* Need through the probability table (+0x28 + 32). */
    if (size < 0x48u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }
    out->ai_type = nov_read_be16s(data + 0x00);
    out->govt = nov_read_be16s(data + 0x02);
    out->booty = (nov_u16)nov_read_be16(data + 0x04);
    out->info_types = (nov_u16)nov_read_be16(data + 0x06);
    for (i = 0; i < NOV_DUDE_SHIPS; i++) {
        out->ship_type[i] = nov_read_be16s(data + 0x08 + (size_t)i * 2u);
        out->probability[i] = nov_read_be16s(data + 0x28 + (size_t)i * 2u);
        if (out->ship_type[i] >= 128) {
            out->ship_count++;
        }
    }
    /*
     * Booty and Flags are one word. The Bible's Flags table is the booty
     * bits plus 0x0100; there is no second flags field, and reading one
     * where it would have gone made fourteen düde classes untouchable.
     */
    out->flags = out->booty;
    out->loaded = 1;
    return NOV_OK;
}

/*
 * Read one dëde by resource id.
 *
 * PE: none — the PE has the whole düde table resident; we fetch on demand.
 */
int nov_dude_load(nov_dude *out, const nov_store *store, nov_i16 dude_id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (nov_type_parse("dude", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    ref = nov_store_find(store, &t, dude_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_dude_parse(out, dude_id, ref->name, blob, (size_t)len);
}

/*
 * Weighted hull pick over the düde's 16 ShipType / Probability pairs.
 *
 * PE: FUN_0046b4b0 — close, the same cumulative-probability walk; the PE
 * returns the slot index and skips hulls its shipclass table disables.
 */
nov_i16 nov_dude_pick_ship(const nov_dude *d, unsigned roll)
{
    int total = 0;
    int i;
    int acc = 0;
    unsigned pick;

    if (d == NULL || d->ship_count <= 0) {
        return -1;
    }
    /*
     * The PE sums EVERY listed hull's Probability, negatives and all,
     * and requires the total to be positive AND the chosen weight to
     * be non-zero — otherwise it returns -1. A düde with an all-zero
     * Probability column spawns NOTHING in the original; we used to
     * fall back to its first hull forever.
     */
    for (i = 0; i < NOV_DUDE_SHIPS; i++) {
        if (d->ship_type[i] >= 128) {
            total += (int)d->probability[i];
        }
    }
    if (total <= 0) {
        return -1;
    }
    pick = roll % (unsigned)total;
    for (i = 0; i < NOV_DUDE_SHIPS; i++) {
        if (d->ship_type[i] < 128) {
            continue;
        }
        acc += (int)d->probability[i];
        if (pick < (unsigned)acc && d->probability[i] != 0) {
            return d->ship_type[i];
        }
    }
    return -1;
}
