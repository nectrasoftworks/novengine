#include "nov_intf.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <string.h>

/* PE: none — stands in for QuickDraw's rect arithmetic. */
int nov_rect_w(const nov_rect *r)
{
    if (r == NULL || r->right <= r->left) {
        return 0;
    }
    return (int)r->right - (int)r->left;
}

/* PE: none — stands in for QuickDraw's rect arithmetic. */
int nov_rect_h(const nov_rect *r)
{
    if (r == NULL || r->bottom <= r->top) {
        return 0;
    }
    return (int)r->bottom - (int)r->top;
}

/* PE: none — stands in for QuickDraw EmptyRect. */
int nov_rect_empty(const nov_rect *r)
{
    return nov_rect_w(r) == 0 || nov_rect_h(r) == 0;
}

/*
 * A taller-than-wide indicator fills bottom-to-top.
 *
 * PE: Bible ïntf shield/armor/fuel rects — match.
 */
int nov_rect_vertical(const nov_rect *r)
{
    return nov_rect_h(r) > nov_rect_w(r);
}

/*
 * PE: FUN_004cda50 [ïntf load] — match; it expands each 00RRGGBB byte to
 * a 16-bit QuickDraw component by shifting left 8.
 */
static nov_rgb rgb_from_html(const nov_u8 *p)
{
    /* 0x00RRGGBB big-endian */
    nov_rgb c;
    c.r = p[1];
    c.g = p[2];
    c.b = p[3];
    return c;
}

/* PE: FUN_004cda50 [ïntf load] — match; Mac rect order top/left/bottom/right. */
static nov_rect rect_from_be(const nov_u8 *p)
{
    nov_rect r;
    r.top = nov_read_be16s(p + 0);
    r.left = nov_read_be16s(p + 2);
    r.bottom = nov_read_be16s(p + 4);
    r.right = nov_read_be16s(p + 6);
    return r;
}

/*
 * The 166-byte ïntf record.
 *
 * PE: FUN_004cda50 [ïntf load] — match, field for field: colours at +0/+4,
 * radar +0x08 with its two colours, shield/armor/fuel rects and colours
 * through +0x3c, the nav/weap/targ/cargo rects at +0x40/+0x48/+0x50/+0x58,
 * the font name at +0x60, sizes at +0xa0/+0xa2 and the background PICT id
 * at +0xa4, floored at 128.
 */
int nov_intf_parse(nov_intf *out, const nov_u8 *data, size_t size)
{
    const nov_u8 *p;
    size_t i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < (size_t)NOV_INTF_SIZE) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    p = data;

    out->bright_text = rgb_from_html(p);
    p += 4;
    out->dim_text = rgb_from_html(p);
    p += 4;
    out->radar = rect_from_be(p);
    p += 8;
    out->bright_radar = rgb_from_html(p);
    p += 4;
    out->dim_radar = rgb_from_html(p);
    p += 4;
    out->shield = rect_from_be(p);
    p += 8;
    out->shield_color = rgb_from_html(p);
    p += 4;
    out->armor = rect_from_be(p);
    p += 8;
    out->armor_color = rgb_from_html(p);
    p += 4;
    out->fuel = rect_from_be(p);
    p += 8;
    out->fuel_full = rgb_from_html(p);
    p += 4;
    out->fuel_partial = rgb_from_html(p);
    p += 4;
    out->nav = rect_from_be(p);
    p += 8;
    out->weap = rect_from_be(p);
    p += 8;
    out->targ = rect_from_be(p);
    p += 8;
    out->cargo = rect_from_be(p);
    p += 8;

    /* Font name: up to 64 bytes, NUL-padded C string. */
    for (i = 0; i < 63 && i < 64; i++) {
        out->status_font[i] = (char)p[i];
        if (p[i] == 0) {
            break;
        }
    }
    out->status_font[63] = '\0';
    p += 64;

    out->stat_font_size = nov_read_be16s(p);
    p += 2;
    out->subtitle_size = nov_read_be16s(p);
    p += 2;
    out->status_bkgnd = nov_read_be16s(p);
    if (out->status_bkgnd < 128) {
        out->status_bkgnd = 128;
    }
    return NOV_OK;
}

/*
 * Fetch ïntf `id` and parse it.
 *
 * PE: FUN_004cda50 [ïntf load] — subset; the PE derives the id from the
 * player's ship's government (gövt +0x42, else 128) rather than taking it.
 */
int nov_intf_load(nov_intf *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (nov_type_parse("intf", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_intf_parse(out, blob, (size_t)len);
}
