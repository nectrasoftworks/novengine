#ifndef NOV_FONT_H
#define NOV_FONT_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Text rendering.
 *
 * The original draws with two Mac faces, and EV Nova CE ships both of
 * them as TrueType beside the executable: Geneva for body text and
 * Charcoal for the system face. The binary carries the generic mapping
 * that says so — "SANS-SERIF" resolves to `Geneva,Arial,Verdana,
 * Helvetica` and "SYSTEM" to `Charcoal,Lucida_Grande,Chicago` at
 * 0x00579a90 and 0x00579a40 — and the CE read-me states it outright.
 *
 * So the real faces are used when they can be: nov_font_init() looks for
 * them in the game directory and, if SDL2_ttf was found at build time,
 * every draw below goes through them. The built-in 5x7 glyphs remain as
 * a fallback for a build without SDL2_ttf and for the tests, which are
 * required to run without a local copy of the game.
 *
 * The metrics contract is unchanged either way: `y` is the TOP of the
 * text box, NOV_FONT_CELL_H * scale is the line advance, and widths come
 * from nov_font_text_w — which is a real measurement once a face is
 * loaded, and the old fixed cell width when it is not.
 */

enum {
    NOV_FONT_GLYPH_W = 5,
    NOV_FONT_GLYPH_H = 7,
    NOV_FONT_CELL_W = 6, /* fallback only: glyph + 1 px gap */
    NOV_FONT_CELL_H = 8  /* line advance at scale 1, both backends */
};

/* Which face subsequent draws use. */
typedef enum nov_font_face {
    NOV_FONT_SANS = 0,  /* Geneva — body text, lists, readouts */
    NOV_FONT_SYSTEM = 1 /* Charcoal — button labels and titles */
} nov_font_face;

/*
 * Find and open the shipped faces. `game_dir` is the directory holding
 * EV Nova.exe; NULL or a directory without them leaves the fallback in
 * place. Safe to call more than once. Returns 1 if a real face loaded.
 *
 * PE: none — the PE asks the host for a font family by name
 * (FUN_0050f09f resolves the comma-separated lists); SDL_ttf is the
 * equivalent and AGENTS.md says to use it rather than port the plumbing.
 */
int nov_font_init(const char *game_dir);

/* Release the faces. PE: none. */
void nov_font_quit(void);

/* Select the face for subsequent draws. Returns the previous one. PE: none. */
nov_font_face nov_font_set_face(nov_font_face face);

/* 1 when a real face is loaded and in use, 0 on the fallback. PE: none. */
int nov_font_is_real(void);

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

/*
 * Height nov_font_draw_wrapped would need for `text` in a `max_w` box,
 * with no height limit and nothing drawn. For sizing a panel to its
 * text before the first draw call.
 *
 * PE: none directly — stands in for the TE text-height read the PE
 * sizes its offer and briefing panels with.
 */
int nov_font_wrap_h(int max_w, const char *text, int scale);

#ifdef __cplusplus
}
#endif

#endif /* NOV_FONT_H */
