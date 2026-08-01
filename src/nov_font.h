#ifndef NOV_FONT_H
#define NOV_FONT_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Built-in 5×7 bitmap font (ASCII 32–126). No external deps. */

enum {
    NOV_FONT_GLYPH_W = 5,
    NOV_FONT_GLYPH_H = 7,
    NOV_FONT_CELL_W = 6, /* glyph + 1 px gap */
    NOV_FONT_CELL_H = 8
};

/* Pixel width of a string at scale (1 = native 5×7). PE: none. */
int nov_font_text_w(const char *text, int scale);

/*
 * Draw text with SDL_Renderer (caller sets draw color).
 * scale >= 1 multiplies glyph pixels. Opaque 1×1 fills.
 *
 * PE: none — the engine's own bitmap font; the PE uses the ïntf face.
 */
void nov_font_draw(void *sdl_renderer,
                   int x,
                   int y,
                   const char *text,
                   int scale);

/* Clip drawing to a rect (x,y,w,h). Pass NULL for no clip. PE: none. */
void nov_font_draw_clip(void *sdl_renderer,
                        int x,
                        int y,
                        const char *text,
                        int scale,
                        int clip_x,
                        int clip_y,
                        int clip_w,
                        int clip_h);

/*
 * Word-wrap text into a box. Returns pixel height used.
 * Hard newlines respected; long words are broken.
 *
 * PE: none — our wrapper; the PE wraps proportional text via the toolbox.
 */
int nov_font_draw_wrapped(void *sdl_renderer,
                          int x,
                          int y,
                          int max_w,
                          int max_h,
                          const char *text,
                          int scale);

#ifdef __cplusplus
}
#endif

#endif /* NOV_FONT_H */
