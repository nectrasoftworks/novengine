#include "nov_pict.h"

#include "nov_endian.h"

#include <stdlib.h>
#include <string.h>

/* PE: none — frees the RGBA buffer nov_pict_decode allocated. */
void nov_image_free(nov_image *img)
{
    if (img == NULL) {
        return;
    }
    free(img->pixels);
    memset(img, 0, sizeof(*img));
}

/*
 * Classic PackBits over bytes (packType 0/1 raw uses other paths; 32-bit).
 *
 * PE: Inside Macintosh, QuickDraw "UnpackBits" — match.
 */
static int unpack_packbits(const nov_u8 *src,
                           size_t src_len,
                           nov_u8 *dst,
                           size_t expected)
{
    size_t pos = 0;
    size_t oi = 0;

    while (pos < src_len && oi < expected) {
        nov_u8 c = src[pos++];
        if (c <= 127u) {
            size_t n = (size_t)c + 1u;
            size_t k;
            if (pos + n > src_len) {
                return NOV_ERR_FORMAT;
            }
            for (k = 0; k < n && oi < expected; k++) {
                dst[oi++] = src[pos++];
            }
        } else if (c != 128u) {
            size_t n = 257u - (size_t)c;
            size_t k;
            nov_u8 val;
            if (pos >= src_len) {
                return NOV_ERR_FORMAT;
            }
            val = src[pos++];
            for (k = 0; k < n && oi < expected; k++) {
                dst[oi++] = val;
            }
        }
    }
    while (oi < expected) {
        dst[oi++] = 0;
    }
    return NOV_OK;
}

/*
 * PackType 3: PackBits over 16-bit words (QuickDraw RGBDirect 16-bit rows).
 * Count byte still rules runs/literals; each unit is 2 bytes.
 *
 * PE: Inside Macintosh, QuickDraw packType 3 — match.
 */
static int unpack_packbits16(const nov_u8 *src,
                             size_t src_len,
                             nov_u8 *dst,
                             size_t expected)
{
    size_t pos = 0;
    size_t oi = 0;

    while (pos < src_len && oi + 1u < expected) {
        nov_u8 c = src[pos++];
        if (c <= 127u) {
            size_t n = (size_t)c + 1u; /* n words */
            size_t k;
            if (pos + n * 2u > src_len) {
                return NOV_ERR_FORMAT;
            }
            for (k = 0; k < n && oi + 1u < expected; k++) {
                dst[oi++] = src[pos++];
                dst[oi++] = src[pos++];
            }
        } else if (c != 128u) {
            size_t n = 257u - (size_t)c;
            size_t k;
            nov_u8 a;
            nov_u8 b;
            if (pos + 2u > src_len) {
                return NOV_ERR_FORMAT;
            }
            a = src[pos++];
            b = src[pos++];
            for (k = 0; k < n && oi + 1u < expected; k++) {
                dst[oi++] = a;
                dst[oi++] = b;
            }
        }
    }
    while (oi < expected) {
        dst[oi++] = 0;
    }
    return NOV_OK;
}

/*
 * 1-5-5-5 -> RGBA, with near-black treated as transparent.
 *
 * PE: none — QuickDraw has no alpha in a 16-bit PICT; the transparency
 * rule is ours, so the nebula art can sit over the starfield.
 */
static void put_rgb555(nov_u8 *px, nov_u16 pix)
{
    nov_u8 r = (nov_u8)(((pix >> 10) & 0x1Fu) << 3);
    nov_u8 g = (nov_u8)(((pix >> 5) & 0x1Fu) << 3);
    nov_u8 b = (nov_u8)((pix & 0x1Fu) << 3);
    r = (nov_u8)(r | (r >> 5));
    g = (nov_u8)(g | (g >> 5));
    b = (nov_u8)(b | (b >> 5));
    px[0] = r;
    px[1] = g;
    px[2] = b;
    /* Near-black → transparent so stars show through nebula holes */
    if ((int)r + (int)g + (int)b < 14) {
        px[3] = 0;
    } else {
        px[3] = 220;
    }
}

/*
 * Decode a PICT to RGBA by finding its DirectBitsRect and unpacking the
 * rows.
 *
 * PE: FUN_004fd0a0 [PICT opcode walker] — subset. The PE walks the whole
 * opcode stream, including 0x0098/0x0099/0x009B, indexed PixMaps with a
 * colour table, and the clip/pattern opcodes; we scan for 0x009A and
 * handle 16- and 32-bit direct pixels only.
 */
int nov_pict_decode(nov_image *img, const nov_u8 *data, size_t size)
{
    size_t idx;
    size_t pm;
    nov_u16 row_bytes_field;
    size_t row_bytes;
    nov_i16 bt, bl, bb, br;
    int w, h;
    nov_i16 pack_type;
    nov_i16 pixel_size;
    nov_i16 cmp_count;
    size_t plane_row;
    size_t off;
    const nov_u8 *pixdata;
    size_t pixlen;
    size_t pos;
    int y;
    nov_u8 *pixels;
    nov_u8 *rowbuf;

    if (img == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(img, 0, sizeof(*img));
    if (size < 60u) {
        return NOV_ERR_FORMAT;
    }

    /* Find DirectBitsRect opcode 0x009A */
    idx = (size_t)-1;
    for (pm = 0; pm + 1 < size; pm++) {
        if (data[pm] == 0x00 && data[pm + 1] == 0x9A) {
            idx = pm;
            break;
        }
    }
    if (idx == (size_t)-1 || idx + 52 >= size) {
        return NOV_ERR_FORMAT;
    }

    pm = idx + 2;
    /* baseAddr(4) + rowBytes(2) + bounds(8) ... */
    row_bytes_field = nov_read_be16(data + pm + 4);
    row_bytes = (size_t)(row_bytes_field & 0x7FFFu);
    bt = nov_read_be16s(data + pm + 6);
    bl = nov_read_be16s(data + pm + 8);
    bb = nov_read_be16s(data + pm + 10);
    br = nov_read_be16s(data + pm + 12);
    h = (int)bb - (int)bt;
    w = (int)br - (int)bl;
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096 || row_bytes == 0) {
        return NOV_ERR_FORMAT;
    }

    pack_type = nov_read_be16s(data + pm + 16);
    pixel_size = nov_read_be16s(data + pm + 32);
    if (pixel_size != 16 && pixel_size != 32) {
        return NOV_ERR_FORMAT;
    }
    /*
     * packType 4 stores each row as colour planes rather than pixels: all
     * the red bytes, then all the green, then all the blue, PackBits
     * compressed as one run. cmpCount says how many planes — 3 for RGB, 4
     * when an alpha plane leads. The unpacked row is therefore w * cmpCount
     * bytes, not rowBytes, which describes the pixel form.
     */
    cmp_count = nov_read_be16s(data + pm + 34);
    if (cmp_count < 1 || cmp_count > 4) {
        cmp_count = 3;
    }
    plane_row = (size_t)w * (size_t)cmp_count;

    /* pixMap 50 + srcRect 8 + dstRect 8 + mode 2 */
    off = pm + 50 + 8 + 8 + 2;
    if (off >= size) {
        return NOV_ERR_FORMAT;
    }
    pixdata = data + off;
    pixlen = size - off;

    pixels = (nov_u8 *)calloc((size_t)w * (size_t)h * 4u, 1);
    /* Planar rows can be shorter than rowBytes, never longer; take the max. */
    rowbuf = (nov_u8 *)malloc((row_bytes > plane_row ? row_bytes : plane_row) +
                              16u);
    if (pixels == NULL || rowbuf == NULL) {
        free(pixels);
        free(rowbuf);
        return NOV_ERR_NOMEM;
    }

    pos = 0;
    for (y = 0; y < h; y++) {
        size_t nbytes;
        int x;

        /*
         * A narrow row carries no count byte at all. FUN_004fcc00 decides
         * this on rowBytes alone and BEFORE reading anything:
         *
         *   if (param_3 < 8) { raw row of param_3 bytes }
         *   else { count byte, or count word when 0xfa < param_3 }
         *
         * This used to read the count byte first and then guess from its
         * value whether to back up, which got PICT 7507 "grey middle"
         * wrong — a 2x25 image with rowBytes 4 whose fifth row begins
         * 04 21 04 21. The 0x04 read as a count declined the raw path,
         * and unpacking 0x21 then asked for 68 bytes out of a 3-byte
         * remainder, so the whole picture failed. Its siblings 7501 and
         * 7504 have identical geometry and survived only because every
         * one of their first bytes happened to exceed 6.
         */
        if (row_bytes < 8u) {
            if (pos + row_bytes > pixlen) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            memcpy(rowbuf, pixdata + pos, row_bytes);
            pos += row_bytes;
            nbytes = 0;
            goto row_ready;
        }

        if (row_bytes > 250u) {
            if (pos + 2 > pixlen) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            nbytes = (size_t)nov_read_be16(pixdata + pos);
            pos += 2;
        } else {
            if (pos >= pixlen) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            nbytes = pixdata[pos++];
        }

        if (pack_type == 0 || pack_type == 1) {
            if (pos + nbytes > pixlen) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            {
                size_t copy = nbytes < row_bytes ? nbytes : row_bytes;
                memcpy(rowbuf, pixdata + pos, copy);
                if (copy < row_bytes) {
                    memset(rowbuf + copy, 0, row_bytes - copy);
                }
                pos += nbytes;
            }
        } else if (pack_type == 3) {
            /* 16-bit RGBDirect: PackBits on 16-bit words. */
            if (pos + nbytes > pixlen) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            if (unpack_packbits16(pixdata + pos, nbytes, rowbuf, row_bytes) !=
                NOV_OK) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            pos += nbytes;
        } else if (pack_type == 4) {
            if (pos + nbytes > pixlen) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            /* Component PackBits: the run expands to the planes, not
             * to rowBytes, which describes the pixel form instead. */
            if (unpack_packbits(pixdata + pos, nbytes, rowbuf, plane_row) !=
                NOV_OK) {
                free(pixels);
                free(rowbuf);
                return NOV_ERR_FORMAT;
            }
            pos += nbytes;
        } else {
            free(pixels);
            free(rowbuf);
            return NOV_ERR_FORMAT;
        }

    row_ready:
        for (x = 0; x < w; x++) {
            nov_u8 *px = pixels + ((size_t)y * (size_t)w + (size_t)x) * 4u;
            if (pack_type == 4) {
                /*
                 * Planar: each component is a full row of its own. With
                 * four planes the first is alpha, which Nova's target
                 * pictures do not use — they mark transparency with black.
                 */
                const nov_u8 *r = rowbuf + (size_t)(cmp_count - 3) * (size_t)w;
                px[0] = r[(size_t)x];
                px[1] = r[(size_t)w + (size_t)x];
                px[2] = r[(size_t)w * 2u + (size_t)x];
                px[3] = 255;
            } else if (pixel_size == 16) {
                /*
                 * rowBytes and the bounds width are independent file
                 * fields, so a row buffer can be far narrower than the
                 * width claims. The 32-bit branch below already checks
                 * this; without the same check here a rowBytes of 1 with a
                 * width of 4096 reads thousands of bytes of adjacent heap
                 * straight into the visible image.
                 */
                size_t o = (size_t)x * 2u;
                if (o + 2 <= row_bytes) {
                    put_rgb555(px, nov_read_be16(rowbuf + o));
                }
            } else {
                /* 32-bit: often skip pad / ARGB */
                size_t o = (size_t)x * 4u;
                if (o + 4 <= row_bytes) {
                    px[0] = rowbuf[o + 1];
                    px[1] = rowbuf[o + 2];
                    px[2] = rowbuf[o + 3];
                    px[3] = rowbuf[o] ? rowbuf[o] : 220;
                }
            }
        }
    }

    free(rowbuf);
    img->width = w;
    img->height = h;
    img->pixels = pixels;
    img->pixels_size = (size_t)w * (size_t)h * 4u;
    return NOV_OK;
}
