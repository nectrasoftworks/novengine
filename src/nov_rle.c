#include "nov_rle.h"

#include "nov_endian.h"

#include <stdlib.h>
#include <string.h>

enum {
    RLE_OP_ENDOFFRAME = 0x00,
    RLE_OP_LINESTART = 0x01,
    RLE_OP_PIXELDATA = 0x02,
    RLE_OP_TRANSPARENT = 0x03,
    RLE_OP_PIXELRUN = 0x04
};

/* PE: none — frees the expanded RGBA sheet; see nov_rle_decode. */
void nov_sprite_free(nov_sprite *sp)
{
    if (sp == NULL) {
        return;
    }
    free(sp->pixels);
    memset(sp, 0, sizeof(*sp));
}

/* PE: none — indexes our expanded sheet, which the PE does not build. */
const nov_u8 *nov_sprite_frame(const nov_sprite *sp, int frame)
{
    size_t frame_bytes;

    if (sp == NULL || sp->pixels == NULL || frame < 0 ||
        frame >= sp->frame_count) {
        return NULL;
    }
    frame_bytes = (size_t)sp->width * (size_t)sp->height * 4u;
    return sp->pixels + (size_t)frame * frame_bytes;
}

/* PE: none — the PE blits 15-bit tokens in their native depth. */
static void put_rgb555(nov_u8 *px, nov_u16 pixel)
{
    /* Mac 15-bit: xRRRRRGGGGGBBBBB */
    nov_u8 r = (nov_u8)(((pixel & 0x7C00u) >> 10) << 3);
    nov_u8 g = (nov_u8)(((pixel & 0x03E0u) >> 5) << 3);
    nov_u8 b = (nov_u8)((pixel & 0x001Fu) << 3);
    /* Expand to full 8-bit range a little (replicate high bits). */
    r = (nov_u8)(r | (r >> 5));
    g = (nov_u8)(g | (g >> 5));
    b = (nov_u8)(b | (b >> 5));
    px[0] = r;
    px[1] = g;
    px[2] = b;
    px[3] = 255;
}

/* PE: none — see put_rgb555; rle8 is a mask/greyscale sheet. */
static void put_gray8(nov_u8 *px, nov_u8 v)
{
    px[0] = v;
    px[1] = v;
    px[2] = v;
    px[3] = 255;
}

/*
 * Expand a whole rlëD / rle8 resource to RGBA frames.
 *
 * PE: FUN_00474e90 [rlëD/rle8 sprite loader] — close. The header is the
 * PE's (width, height, depth, frame count at +0/+2/+4/+8) and so is the
 * frame count it hands the sprite. The PE never expands the token stream:
 * it hangs the compressed resource off each frame and BlitPixie walks the
 * tokens at draw time (FUN_00470ee0 / FUN_004711e0). We expand once so a
 * GPU texture can be built from it.
 */
int nov_rle_decode(nov_sprite *out, const nov_u8 *data, size_t size)
{
    const nov_u8 *p;
    const nov_u8 *end;
    const nov_u8 *row_start;
    nov_i16 width;
    nov_i16 height;
    nov_i16 bpp;
    nov_i16 nframes;
    size_t frame_bytes;
    size_t total;
    nov_u8 *pixels;
    int cur_frame;
    int cur_line;
    int cur_x;
    int i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));

    if (size < 16u) {
        return NOV_ERR_FORMAT;
    }

    width = nov_read_be16s(data + 0);
    height = nov_read_be16s(data + 2);
    bpp = nov_read_be16s(data + 4);
    /* data+6..7 reserved */
    nframes = nov_read_be16s(data + 8);
    /* data+10..15 reserved */

    if (width <= 0 || height <= 0 || nframes <= 0) {
        return NOV_ERR_FORMAT;
    }
    if (bpp != 8 && bpp != 16) {
        return NOV_ERR_FORMAT;
    }
    if (nframes > 4096 || width > 4096 || height > 4096) {
        return NOV_ERR_FORMAT;
    }

    frame_bytes = (size_t)width * (size_t)height * 4u;
    total = frame_bytes * (size_t)nframes;
    pixels = (nov_u8 *)calloc(1, total);
    if (pixels == NULL) {
        return NOV_ERR_NOMEM;
    }

    p = data + 16;
    end = data + size;
    row_start = NULL;
    cur_frame = 0;
    cur_line = -1;
    cur_x = 0;

    while (p + 4 <= end) {
        nov_u32 token;
        nov_u8 opcode;
        nov_u32 count;
        size_t frame_off;
        nov_u8 *frame_px;

        /* 4-byte align relative to start of current scanline payload. */
        if (row_start != NULL) {
            size_t adv = (size_t)(p - row_start);
            if ((adv & 3u) != 0u) {
                p += 4u - (adv & 3u);
                if (p + 4 > end) {
                    break;
                }
            }
        }

        token = nov_read_be32(p);
        p += 4;
        opcode = (nov_u8)((token >> 24) & 0xFFu);
        count = token & 0x00FFFFFFu;

        frame_off = (size_t)cur_frame * frame_bytes;
        frame_px = pixels + frame_off;

        if (opcode == RLE_OP_ENDOFFRAME) {
            cur_frame++;
            if (cur_frame >= nframes) {
                break;
            }
            cur_line = -1;
            cur_x = 0;
            row_start = NULL;
        } else if (opcode == RLE_OP_LINESTART) {
            cur_line++;
            cur_x = 0;
            row_start = p;
            if (cur_line >= height) {
                /* tolerate; clamp */
                cur_line = height - 1;
            }
        } else if (opcode == RLE_OP_PIXELDATA) {
            if (cur_line < 0 || cur_line >= height) {
                free(pixels);
                return NOV_ERR_FORMAT;
            }
            if (bpp == 8) {
                if (p + count > end) {
                    free(pixels);
                    return NOV_ERR_FORMAT;
                }
                for (i = 0; i < (int)count; i++) {
                    if (cur_x >= 0 && cur_x < width) {
                        size_t o = ((size_t)cur_line * (size_t)width +
                                    (size_t)cur_x) *
                                   4u;
                        put_gray8(frame_px + o, p[i]);
                    }
                    cur_x++;
                }
                p += count;
            } else {
                /* count is byte length; 2 bytes per pixel */
                if (p + count > end) {
                    free(pixels);
                    return NOV_ERR_FORMAT;
                }
                for (i = 0; i + 1 < (int)count; i += 2) {
                    nov_u16 pix = nov_read_be16(p + i);
                    if (cur_x >= 0 && cur_x < width) {
                        size_t o = ((size_t)cur_line * (size_t)width +
                                    (size_t)cur_x) *
                                   4u;
                        put_rgb555(frame_px + o, pix);
                    }
                    cur_x++;
                }
                p += count;
            }
            if ((count & 3u) != 0u) {
                p += 4u - (count & 3u);
            }
        } else if (opcode == RLE_OP_TRANSPARENT) {
            /* count is in bytes for 16bpp, pixels for 8bpp */
            nov_u32 skip = count >> ((bpp >> 3) - 1);
            /*
             * Clamp rather than add: skip is a 24-bit file field, and a
             * run of them overflows int cur_x. Past the row edge nothing
             * is written either way, and cur_x resets at LINESTART.
             */
            if (skip >= (nov_u32)(width - cur_x)) {
                cur_x = width;
            } else {
                cur_x += (int)skip;
            }
        } else if (opcode == RLE_OP_PIXELRUN) {
            nov_u32 run;
            if (p + 4 > end) {
                free(pixels);
                return NOV_ERR_FORMAT;
            }
            run = nov_read_be32(p);
            p += 4;
            if (cur_line < 0 || cur_line >= height) {
                free(pixels);
                return NOV_ERR_FORMAT;
            }
            if (bpp == 8) {
                for (i = 0; i < (int)count; i++) {
                    nov_u8 v = (nov_u8)((run >> ((3 - (i & 3)) * 8)) & 0xFFu);
                    /*
                     * count is a 24-bit file field with no relation to the
                     * sprite width, so a single token can ask for 16M
                     * iterations that write nothing. Leave once the run is
                     * off the row.
                     */
                    if (cur_x >= width) {
                        cur_x = width;
                        break;
                    }
                    if (cur_x >= 0) {
                        size_t o = ((size_t)cur_line * (size_t)width +
                                    (size_t)cur_x) *
                                   4u;
                        put_gray8(frame_px + o, v);
                    }
                    cur_x++;
                }
            } else {
                /* Two RGB555 pixels packed in the 32-bit run value.
                 * Layout matches EVNEW: high 16 bits first pixel, then low. */
                for (i = 0; i < (int)count; i += 4) {
                    nov_u16 pix0 = (nov_u16)((run >> 16) & 0xFFFFu);
                    /* As above: bail once the run has left the row. */
                    if (cur_x >= width) {
                        cur_x = width;
                        break;
                    }
                    if (cur_x >= 0 && cur_x < width) {
                        size_t o = ((size_t)cur_line * (size_t)width +
                                    (size_t)cur_x) *
                                   4u;
                        put_rgb555(frame_px + o, pix0);
                    }
                    cur_x++;
                    if (i + 2 < (int)count) {
                        nov_u16 pix1 = (nov_u16)(run & 0xFFFFu);
                        if (cur_x >= 0 && cur_x < width) {
                            size_t o = ((size_t)cur_line * (size_t)width +
                                        (size_t)cur_x) *
                                       4u;
                            put_rgb555(frame_px + o, pix1);
                        }
                        cur_x++;
                    }
                }
            }
        } else {
            free(pixels);
            return NOV_ERR_FORMAT;
        }
    }

    /* If we never saw enough end-of-frame markers, still return what we have
     * when at least one full frame's worth of lines may have been written. */
    if (cur_frame < nframes && cur_frame > 0) {
        /* keep declared frame_count as header value; trailing frames stay 0 */
    } else if (cur_frame == 0 && nframes > 0) {
        /* never completed a frame — still expose header dims for debugging */
    }

    out->width = width;
    out->height = height;
    out->bpp = bpp;
    out->frame_count = nframes;
    out->pixels = pixels;
    out->pixels_size = total;
    /*
     * Fresh identity per decode; 0 is reserved for "not decoded", which is
     * what nov_sprite_free leaves behind.
     */
    {
        static unsigned next_serial = 1u;
        out->serial = next_serial++;
        if (next_serial == 0u) {
            next_serial = 1u;
        }
    }
    return NOV_OK;
}

/*
 * PE: FUN_004623d0 [SpriteHeight] — match.
 */
int nov_sprite_pe_height(const nov_sprite *sp, int frame)
{
    if (sp == NULL || sp->pixels == NULL || sp->height <= 0) {
        return NOV_PE_SPRITE_FALLBACK;
    }
    if (frame < 0 || frame >= sp->frame_count) {
        return NOV_PE_SPRITE_FALLBACK;
    }
    return sp->height;
}

/*
 * PE: FUN_00462390 [SpriteWidth] — match, the height function's peer.
 */
int nov_sprite_pe_width(const nov_sprite *sp, int frame)
{
    if (sp == NULL || sp->pixels == NULL || sp->width <= 0) {
        return NOV_PE_SPRITE_FALLBACK;
    }
    if (frame < 0 || frame >= sp->frame_count) {
        return NOV_PE_SPRITE_FALLBACK;
    }
    return sp->width;
}
