#ifndef NOV_PICT_H
#define NOV_PICT_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Decoded Mac PICT (subset): PICT v2 + DirectBitsRect (0x009A),
 * 16-bit 1-5-5-5, packType 0/1/3. Used for nebula map images.
 * Pixels: RGBA8888, top-left origin. Caller frees pixels with free().
 *
 * PE: FUN_004fd0a0 [PICT opcode walker] — subset; the PE's own decoded
 * form is the same shape (pixels, palette, w, h, rowBytes, depth).
 */
typedef struct nov_image {
    int     width;
    int     height;
    nov_u8 *pixels; /* width*height*4, or NULL */
    size_t  pixels_size;
} nov_image;

void nov_image_free(nov_image *img);

/* Returns NOV_OK and fills img, or error. PE: FUN_004fd0a0 — subset. */
int nov_pict_decode(nov_image *img, const nov_u8 *data, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PICT_H */
