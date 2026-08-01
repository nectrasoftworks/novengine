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
 * 0x2e  Availability (test expr)   — CE scan
 * 0x12e OnPurchase (set expr)      — CE scan; PE runtime +0x169 region
 * 0x22e OnSell (set expr)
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

    if (size > 0x2eu) {
        copy_cstr(out->availability, sizeof(out->availability), data + 0x2e,
                  size - 0x2eu < 255u ? size - 0x2eu : 255u);
    }
    if (size > 0x12eu) {
        copy_cstr(out->on_purchase, sizeof(out->on_purchase), data + 0x12e,
                  size - 0x12eu < 255u ? size - 0x12eu : 255u);
    }
    if (size > 0x22eu) {
        copy_cstr(out->on_sell, sizeof(out->on_sell), data + 0x22e,
                  size - 0x22eu < 255u ? size - 0x22eu : 255u);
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
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "outf %d", (int)id);
    }
    return NOV_OK;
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
    mass = item->mass > 0 ? (int)item->mass : 0;
    if (mass <= 0) {
        return 0;
    }
    if ((item->flags & NOV_OUTF_FLAG_MASS_X_SHIP) != 0 && ship_mass_field > 0) {
        /* PE rounds mass * ship_field * 0.01, never below the base mass. */
        scaled = (int)((float)mass * (float)ship_mass_field * 0.01f + 0.5f);
        if (scaled > mass) {
            mass = scaled;
        }
    }
    return mass;
}

/*
 * PE: FUN_00465090 — match: the ModVal nibble HandleShip drains fuel by.
 */
int nov_outf_cloak_fuel_drain(nov_i16 mod_val)
{
    return (mod_val >> 8) & 0xf;
}

/*
 * PE: FUN_00464db0 — match: the neighbouring nibble, whose consumer is
 * not yet traced. Kept separate rather than folded into the one above,
 * because they are genuinely different values from the same field.
 */
int nov_outf_cloak_nibble_lo(nov_i16 mod_val)
{
    return (mod_val >> 4) & 0xf;
}
