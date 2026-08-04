#include "nov_outf.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * oütf binary (EVNEW / CE data):
 *  0  DispWeight
 *  2  Mass
 *  4  TechLevel
 *  6  ModType
 *  8  ModVal
 * 10  Max
 * 12  Flags
 * 14  Cost (i32)
 * …
 * 18  ModType2  20  ModVal2
 * 22  ModType3  24  ModVal3
 * 26  ModType4  28  ModVal4
 * 0x1e/0x22  Contribute halves    0x26/0x2a  Require halves
 * 0x2e  Availability (test expr) — 255-byte field, PE runtime +0x6a
 * 0x12d OnPurchase (set expr)    — 255-byte field, PE runtime +0x169
 * 0x22c OnSell (set expr)        — 255-byte field, PE runtime +0x268
 * 0x3ec ItemClass  0x3ee ScanMask  0x3f0 BuyRandom  0x3f2 RequireGovt
 *
 * The string offsets are the PE loader's own (004bd3c0 @004bf5c2:
 * strcpy(+0x6a, disk+0x2e), then +0x169 ← disk+0x12d, +0x268 ←
 * disk+0x22c). An earlier guess of 0x12e/0x22e dropped the first
 * character of every real CE set expression ("b450" read as "450").
 */

/*
 * Copy a NUL-terminated string field out of the record, bounded by both
 * the destination and what is left of the resource.
 *
 * PE: none — string plumbing.
 */
static void copy_cstr(char *dst, size_t dst_sz, const nov_u8 *src, size_t rem)
{
    size_t i;
    if (dst == NULL || dst_sz == 0) {
        return;
    }
    dst[0] = '\0';
    if (src == NULL) {
        return;
    }
    for (i = 0; i + 1 < dst_sz && i < rem; i++) {
        if (src[i] == 0) {
            break;
        }
        dst[i] = (char)src[i];
    }
    dst[i] = '\0';
}

/*
 * Decode one oütf resource.
 *
 * PE: FUN_004bd3c0 [ShipEconomyLoad] — subset, the oütf pass of the big
 * loader; we read the fields the shop and the stats rebuild need and
 * leave the rest on disk.
 */
int nov_outf_parse(nov_outf *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 18u) {
        return NOV_ERR_FORMAT;
    }

    out->id = id;
    out->disp_weight = nov_read_be16s(data + 0);
    out->mass = nov_read_be16s(data + 2);
    out->tech_level = nov_read_be16s(data + 4);
    out->mod_type = nov_read_be16s(data + 6);
    out->mod_val = nov_read_be16s(data + 8);
    out->max = nov_read_be16s(data + 10);
    out->flags = nov_read_be16s(data + 12);
    out->cost = (nov_i32)nov_read_be32(data + 14);

    out->mod_type2[0] = out->mod_type2[1] = out->mod_type2[2] = -1;
    if (size >= 0x1eu) {
        int k;
        for (k = 0; k < 3; k++) {
            out->mod_type2[k] = nov_read_be16s(data + 0x12 + (size_t)k * 4u);
            out->mod_val2[k] = nov_read_be16s(data + 0x14 + (size_t)k * 4u);
        }
    }
    if (size >= 0x2eu) {
        out->contribute[0] = nov_read_be32(data + 0x1e);
        out->contribute[1] = nov_read_be32(data + 0x22);
        out->require[0] = nov_read_be32(data + 0x26);
        out->require[1] = nov_read_be32(data + 0x2a);
    }

    if (size > 0x2eu) {
        copy_cstr(out->availability, sizeof(out->availability), data + 0x2e,
                  size - 0x2eu < 255u ? size - 0x2eu : 255u);
    }
    if (size > 0x12du) {
        copy_cstr(out->on_purchase, sizeof(out->on_purchase), data + 0x12d,
                  size - 0x12du < 255u ? size - 0x12du : 255u);
    }
    if (size > 0x22cu) {
        copy_cstr(out->on_sell, sizeof(out->on_sell), data + 0x22c,
                  size - 0x22cu < 255u ? size - 0x22cu : 255u);
    }
    if (size > 0x32bu) {
        copy_cstr(out->short_name, sizeof(out->short_name), data + 0x32b,
                  size - 0x32bu < 63u ? size - 0x32bu : 63u);
    }
    if (size > 0x36bu) {
        copy_cstr(out->lc_name, sizeof(out->lc_name), data + 0x36b,
                  size - 0x36bu < 63u ? size - 0x36bu : 63u);
    }
    if (size > 0x3abu) {
        copy_cstr(out->lc_plural, sizeof(out->lc_plural), data + 0x3ab,
                  size - 0x3abu < 63u ? size - 0x3abu : 63u);
    }
    if (size >= 0x3f0u) {
        out->item_class = nov_read_be16s(data + 0x3ec);
        out->scan_mask = nov_read_be16(data + 0x3ee);
    }

    out->buy_random = 100;
    if (size >= 0x3f2u) {
        nov_i16 br = nov_read_be16s(data + 0x3f0);

        if (br < 0) {
            br = 0;
        }
        if (br > 100) {
            br = 100;
        }
        out->buy_random = br;
    }
    /*
     * RequireGovt, range-validated exactly as the PE loader does it
     * (004bf577): anything outside the four govt encodings — stock data
     * fills unused slots with 127 and 0 — becomes −1, "apply everywhere".
     */
    out->require_govt = -1;
    if (size >= 0x3f4u) {
        nov_i16 rg = nov_read_be16s(data + 0x3f2);

        if ((rg >= 0x80 && rg < 0x180) || (rg >= 0x468 && rg < 0x568) ||
            (rg >= 0x850 && rg < 0x950) || (rg >= 0xc38 && rg < 0xd38)) {
            out->require_govt = rg;
        }
    }
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "outf %d", (int)id);
    }
    return NOV_OK;
}

/*
 * First mod slot of the given ModType, primary first then slots 2-4,
 * exactly the order the PE's four-slot scans walk (00491950, 004656a0).
 * Returns 1 and the slot's ModVal, or 0.
 *
 * PE: none — accessor for the runtime slot array +0x04..+0x12.
 */
int nov_outf_find_mod(const nov_outf *item, nov_i16 mod_type, nov_i16 *val_out)
{
    int k;

    if (item == NULL) {
        return 0;
    }
    if (item->mod_type == mod_type) {
        if (val_out != NULL) {
            *val_out = item->mod_val;
        }
        return 1;
    }
    for (k = 0; k < 3; k++) {
        if (item->mod_type2[k] == mod_type) {
            if (val_out != NULL) {
                *val_out = item->mod_val2[k];
            }
            return 1;
        }
    }
    return 0;
}

/*
 * The description resource for an outfit.
 *
 * PE: Bible dësc 3000–3767 "Outfit item descriptions" — match.
 */
nov_i16 nov_outf_desc_id(nov_i16 outf_id)
{
    return (nov_i16)(3000 + ((int)outf_id - 128));
}

/*
 * Catalog price, scaled by the hull's mass field when oütf Flags 0x0200
 * is set.
 *
 * PE: FUN_0046e910 [OutfitPrice] — match.
 */
nov_i32 nov_outf_price(const nov_outf *item, nov_i16 ship_mass_field)
{
    nov_i32 price;
    nov_i32 scaled;
    if (item == NULL || item->cost <= 0) {
        return 0;
    }
    price = item->cost;
    if ((item->flags & NOV_OUTF_FLAG_PRICE_X_SHIP) != 0 && ship_mass_field > 0) {
        scaled = price * (nov_i32)ship_mass_field;
        if (scaled > price) {
            price = scaled;
        }
    }
    return price;
}

/*
 * Mass in tons, scaled proportionally to the hull when oütf Flags 0x0400
 * is set.
 *
 * PE: FUN_0046e950 [OutfitMass] — match.
 */
int nov_outf_mass_tons(const nov_outf *item, nov_i16 ship_mass_field)
{
    int mass;
    int scaled;
    if (item == NULL) {
        return 0;
    }
    mass = (int)item->mass;
    /*
     * A zero or NEGATIVE mass comes back verbatim — a Mass Expansion's
     * negative tons are real, and the sell guard reads the sign. The
     * proportional flag only ever scales positive masses (Bible: "only
     * works for positive-mass items"), truncating like every float in
     * this dialog and never below the base.
     */
    if (mass <= 0) {
        return mass;
    }
    if ((item->flags & NOV_OUTF_FLAG_MASS_X_SHIP) != 0 && ship_mass_field > 0) {
        /*
         * The scale is the DOUBLE 0.01 (0x00575738), not 0.01f. 0.01f is
         * below 0.01, so any product that is an exact multiple of 100
         * truncated one ton low (13 x 100 gave 12, not 13). #51.
         */
        scaled = (int)((double)(mass * (int)ship_mass_field) * 0.01);
        if (scaled > mass) {
            mass = scaled;
        }
    }
    return mass;
}

/*
 * PE: FUN_00464db0 — match: units of fuel per second, HandleShip 00434260.
 */
int nov_outf_cloak_fuel_drain(nov_i16 mod_val)
{
    return (mod_val >> 4) & 0xf;
}

/*
 * PE: FUN_00465090 — match: units of shield per second, and the figure a
 * ship must have in hand before it may cloak at all (HandleShip 004342b1
 * compares it against the shields and gives up when it is short).
 */
int nov_outf_cloak_shield_drain(nov_i16 mod_val)
{
    return (mod_val >> 8) & 0xf;
}
