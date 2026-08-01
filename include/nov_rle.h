#ifndef NOV_RLE_H
#define NOV_RLE_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Decoded Nova rleD / rle8 sprite sheet.
 * Pixels are packed RGBA8888 (R,G,B,A) top-left origin, one frame after another:
 *   frame f starts at pixels + f * width * height * 4
 *
 * PE: FUN_00474e90 [rlëD/rle8 sprite loader] — close; the PE keeps the
 * tokens compressed and blits them directly, so it has no such sheet.
 */
typedef struct nov_sprite {
    int       width;
    int       height;
    int       bpp;          /* 8 or 16 as stored */
    int       frame_count;
    nov_u8   *pixels;       /* heap; free with nov_sprite_free */
    size_t    pixels_size;
    /*
     * Identifies this decode. Every successful decode gets a fresh value,
     * so a renderer can key a texture cache on it without the pixel
     * address alone fooling it: a freed sprite's block can be handed
     * straight back for the next decode.
     */
    unsigned  serial;
} nov_sprite;

void nov_sprite_free(nov_sprite *sp);

/*
 * Decode a full rleD or rle8 resource blob into RGBA frames.
 * Returns NOV_OK or an error code.
 *
 * PE: FUN_00474e90 [rlëD/rle8 sprite loader] — close.
 */
int nov_rle_decode(nov_sprite *out, const nov_u8 *data, size_t size);

/* Pointer to frame index (0 .. frame_count-1), or NULL. PE: none. */
const nov_u8 *nov_sprite_frame(const nov_sprite *sp, int frame);

#ifdef __cplusplus
}
#endif

#endif /* NOV_RLE_H */
