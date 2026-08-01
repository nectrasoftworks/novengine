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

/*
 * The PE's fallback extent when a sprite cannot supply one.
 *
 * SpriteWidth (FUN_00462390) and SpriteHeight (FUN_00462410's peer,
 * FUN_004623d0) both answer 32 rather than 0 for a NULL sprite, a sprite
 * with no image, or a frame index outside the sheet. Callers size and
 * centre things with the result, so a zero would collapse them; 32 keeps
 * a placeholder visible. nov_world.h documents the stellar-side variant,
 * which has its own 150 fallback on top of this one.
 */
#define NOV_PE_SPRITE_FALLBACK 32

/*
 * Sprite extent for `frame`, or NOV_PE_SPRITE_FALLBACK when there is no
 * sprite or the frame is out of range.
 *
 * PE: FUN_004623d0 [SpriteHeight] / FUN_00462390 [SpriteWidth] — match:
 * the same three guards (no record, no image, frame outside the sheet)
 * and the same 32.
 */
int nov_sprite_pe_height(const nov_sprite *sp, int frame);
int nov_sprite_pe_width(const nov_sprite *sp, int frame);

#ifdef __cplusplus
}
#endif

#endif /* NOV_RLE_H */
