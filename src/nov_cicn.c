#include "nov_cicn.h"

#include "nov_endian.h"

#include <stdlib.h>
#include <string.h>

/*
 * cicn wire format, all big-endian:
 *
 *   0x00  PixMap    (50 bytes; rowBytes at +4 has flag bits 0xc000,
 *                    bounds rect at +6, pixelSize at +0x2c)
 *   0x32  mask BitMap  (14 bytes; rowBytes at +4, bounds at +6)
 *   0x40  1-bit BitMap (14 bytes)
 *   0x4e  iconData placeholder (4 bytes)
 *   0x52  mask bits    (mask rowBytes × mask height)
 *         1-bit bits   (bmap rowBytes × bmap height)
 *         ColorTable   (seed 4, flags 2, ctSize 2, then (ctSize+1)
 *                       entries of {value 2, r 2, g 2, b 2})
 *         pixel data   (pixmap rowBytes × height, indexed)
 */

/*
 * cicn -> RGBA, mask as alpha.
 *
 * PE: FUN_004d2bd0 [cicn decode] — match: the same PixMap bounds and
 * pixelSize, the same mask/1-bit skip to the colour table, the same 1/2/4/8
 * bpp unpack. The PE keeps the mask as its own plane; we fold it into the
 * alpha channel.
 */
int nov_cicn_decode(nov_image *img, const nov_u8 *data, size_t size)
{
    int pm_rb;
    int top;
    int left;
    int bottom;
    int right;
    int w;
    int h;
    int pixel_size;
    int mask_rb;
    int bmap_rb;
    size_t off;
    size_t ct_off;
    int ct_size;
    nov_u8 pal[256][3];
    const nov_u8 *mask_bits;
    const nov_u8 *px;
    int x;
    int y;

    if (img == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(img, 0, sizeof(*img));
    if (size < 0x52u) {
        return NOV_ERR_FORMAT;
    }

    pm_rb = nov_read_be16(data + 4) & 0x3fff;
    top = nov_read_be16s(data + 6);
    left = nov_read_be16s(data + 8);
    bottom = nov_read_be16s(data + 10);
    right = nov_read_be16s(data + 12);
    w = right - left;
    h = bottom - top;
    pixel_size = nov_read_be16(data + 0x20);
    mask_rb = nov_read_be16(data + 0x32 + 4) & 0x3fff;
    bmap_rb = nov_read_be16(data + 0x40 + 4) & 0x3fff;
    if (w <= 0 || h <= 0 || w > 256 || h > 256 || pm_rb <= 0) {
        return NOV_ERR_FORMAT;
    }
    if (pixel_size != 1 && pixel_size != 2 && pixel_size != 4 &&
        pixel_size != 8) {
        return NOV_ERR_FORMAT;
    }

    off = 0x52u;
    mask_bits = data + off;
    off += (size_t)mask_rb * (size_t)h;
    off += (size_t)bmap_rb * (size_t)h;
    if (off + 8u > size) {
        return NOV_ERR_FORMAT;
    }

    /* Colour table. */
    ct_size = nov_read_be16s(data + off + 6);
    ct_off = off + 8u;
    if (ct_size < 0 || ct_size > 255 ||
        ct_off + ((size_t)ct_size + 1u) * 8u > size) {
        return NOV_ERR_FORMAT;
    }
    memset(pal, 0, sizeof(pal));
    for (x = 0; x <= ct_size; x++) {
        const nov_u8 *e = data + ct_off + (size_t)x * 8u;
        int v = nov_read_be16(e) & 0xff;

        pal[v][0] = e[2]; /* high byte of the 16-bit component */
        pal[v][1] = e[4];
        pal[v][2] = e[6];
    }
    off = ct_off + ((size_t)ct_size + 1u) * 8u;
    if (off + (size_t)pm_rb * (size_t)h > size) {
        return NOV_ERR_FORMAT;
    }
    px = data + off;

    img->pixels_size = (size_t)w * (size_t)h * 4u;
    img->pixels = (nov_u8 *)calloc(1, img->pixels_size);
    if (img->pixels == NULL) {
        return NOV_ERR_NOMEM;
    }
    img->width = w;
    img->height = h;

    for (y = 0; y < h; y++) {
        const nov_u8 *row = px + (size_t)y * (size_t)pm_rb;
        const nov_u8 *mrow = mask_bits + (size_t)y * (size_t)mask_rb;

        for (x = 0; x < w; x++) {
            int idx;
            int opaque = (mrow[x >> 3] >> (7 - (x & 7))) & 1;
            nov_u8 *out = img->pixels + ((size_t)y * (size_t)w + (size_t)x) * 4u;

            switch (pixel_size) {
            case 8:
                idx = row[x];
                break;
            case 4:
                idx = (row[x >> 1] >> ((x & 1) ? 0 : 4)) & 0xf;
                break;
            case 2:
                idx = (row[x >> 2] >> ((3 - (x & 3)) * 2)) & 0x3;
                break;
            default:
                idx = (row[x >> 3] >> (7 - (x & 7))) & 1;
                break;
            }
            out[0] = pal[idx][0];
            out[1] = pal[idx][1];
            out[2] = pal[idx][2];
            out[3] = opaque ? 255 : 0;
        }
    }
    return NOV_OK;
}

/*
 * Fetch cicn `id` and decode it.
 *
 * PE: FUN_004bbb80 [cicn resource load] — match.
 */
int nov_cicn_load(nov_image *img, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (img == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("cicn", &t);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_IO;
    }
    return nov_cicn_decode(img, blob, (size_t)len);
}
