#include "nov_spob.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * spöb binary (EVNEW CSpobResource::Load), big-endian:
 *  0  x_pos
 *  2  y_pos
 *  4  graphics
 *  6  flags1 (u32)
 * 10  tribute
 * 12  tech_level
 * 14  special_techs[0..2]
 * 20  government
 * 22  min_status
 * 24  cust_pic_id
 * 26  cust_snd_id
 * 28  defense_dude
 * 30  def_count
 * 32  flags2
 */

int nov_spob_parse(nov_spob *out,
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
    if (size < 24u) {
        return NOV_ERR_FORMAT;
    }

    out->id = id;
    out->x_pos = nov_read_be16s(data + 0);
    out->y_pos = nov_read_be16s(data + 2);
    out->graphics = nov_read_be16s(data + 4);
    out->flags1 = nov_read_be32(data + 6);
    out->tribute = nov_read_be16s(data + 10);
    out->tech_level = nov_read_be16s(data + 12);
    for (i = 0; i < NOV_SPOB_MAX_SPECIAL_TECH; i++) {
        out->special_tech[i] = nov_read_be16s(data + 14 + (size_t)i * 2u);
    }
    out->government = nov_read_be16s(data + 20);
    out->min_status = nov_read_be16s(data + 22);
    out->cust_pic_id = 0;
    out->flags2 = 0;
    if (size >= 26u) {
        out->cust_pic_id = nov_read_be16s(data + 24);
    }
    out->cust_snd_id = 0;
    if (size >= 28u) {
        out->cust_snd_id = nov_read_be16s(data + 26);
    }
    {
        int k;

        for (k = 0; k < 8; k++) {
            out->hyper_links[k] = -1;
        }
    }
    if (size >= 54u) {
        int k;

        for (k = 0; k < 8; k++) {
            nov_i16 v = nov_read_be16s(data + 38 + (size_t)k * 2u);

            out->hyper_links[k] = (v >= 128) ? v : (nov_i16)-1;
        }
    }
    out->dead_type = -1;
    out->explod_type = -1;
    if (size >= 0x246u) {
        out->strength = (nov_i32)nov_read_be32(data + 0x23c);
        out->dead_type = nov_read_be16s(data + 0x240);
        out->dead_time = nov_read_be16s(data + 0x242);
        out->explod_type = nov_read_be16s(data + 0x244);
        /* PE clamps a negative explosion type to -1 (no explosion). */
        if (out->explod_type < 0) {
            out->explod_type = -1;
        }
    }
    if (size >= 0x445u) {
        size_t k;

        for (k = 0; k + 1 < sizeof(out->on_destroy) && data[0x246 + k]; k++) {
            out->on_destroy[k] = (char)data[0x246 + k];
        }
        out->on_destroy[k] = '\0';
        for (k = 0; k + 1 < sizeof(out->on_regen) && data[0x345 + k]; k++) {
            out->on_regen[k] = (char)data[0x345 + k];
        }
        out->on_regen[k] = '\0';
    }
    /* PE loader: mem+0x38 ← disk +0x234 landing/docking fee (i32). */
    out->land_fee = 0;
    if (size >= 0x238u) {
        out->land_fee = (nov_i32)nov_read_be32(data + 0x234);
        if (out->land_fee < 0) {
            out->land_fee = 0;
        }
    }
    if (size >= 34u) {
        out->flags2 = nov_read_be16(data + 32);
    }

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "spob %d", (int)id);
    }
    return NOV_OK;
}

int nov_spob_is_hypergate(const nov_spob *s)
{
    return s != NULL && (s->flags2 & NOV_SPOB2_HYPERGATE) != 0u;
}

int nov_spob_is_wormhole(const nov_spob *s)
{
    return s != NULL && (s->flags2 & NOV_SPOB2_WORMHOLE) != 0u;
}

int nov_spob_is_transit(const nov_spob *s)
{
    return nov_spob_is_hypergate(s) || nov_spob_is_wormhole(s);
}

int nov_spob_can_land(const nov_spob *s)
{
    if (s == NULL) {
        return 0;
    }
    /* Transit bodies use separate handlers (flags2). */
    if (nov_spob_is_transit(s)) {
        return 0;
    }
    if ((s->flags1 & NOV_SPOB_CAN_LAND) == 0u) {
        return 0;
    }
    /* PE: uninhabited rejects normal landing / refuel. */
    if ((s->flags1 & NOV_SPOB_UNINHABITED) != 0u) {
        return 0;
    }
    return 1;
}

int nov_spob_offers_tech(const nov_spob *s, nov_i16 tech_level)
{
    int i;
    if (s == NULL) {
        return 0;
    }
    if (tech_level <= s->tech_level) {
        return 1;
    }
    for (i = 0; i < NOV_SPOB_MAX_SPECIAL_TECH; i++) {
        if (s->special_tech[i] > 0 && s->special_tech[i] == tech_level) {
            return 1;
        }
    }
    return 0;
}

int nov_spob_has_outfit(const nov_spob *s)
{
    return s != NULL && (s->flags1 & NOV_SPOB_OUTFIT) != 0u;
}

int nov_spob_has_shipyard(const nov_spob *s)
{
    return s != NULL && (s->flags1 & NOV_SPOB_SHIPYARD) != 0u;
}

int nov_spob_has_bar(const nov_spob *s)
{
    return s != NULL && (s->flags1 & NOV_SPOB_BAR) != 0u;
}

nov_i16 nov_spob_landing_desc_id(nov_i16 spob_id)
{
    return spob_id;
}

nov_i16 nov_spob_bar_desc_id(nov_i16 spob_id)
{
    /* PE: 10000 + 0-based spob index (id - 128). */
    return (nov_i16)(10000 + ((int)spob_id - 128));
}
