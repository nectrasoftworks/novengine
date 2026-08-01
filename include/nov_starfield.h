#ifndef NOV_STARFIELD_H
#define NOV_STARFIELD_H

#include "nov_rle.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Starfield — clean-room port. See docs/re/starfield.md for the full
 * derivation; PE entry points are seed 0046ebf0, hide 0046ede0,
 * scroll 0046ee50, wrap+draw 0042e590.
 *
 * The field is 20 fixed slots of a 5x5 sprite (spïn 700 "Stars", 16 frames),
 * not a cloud of points. There are no parallax layers: each star gets a
 * continuous depth in [0, 0.34] and moves *with* the camera by that
 * fraction, so its apparent scroll is (1 - depth) — between 0.66x and 1.00x.
 */

#define NOV_STARFIELD_MAX 20

/* spïn resource holding the star sprite (Bible: 700 = Starfield). */
#define NOV_STARFIELD_SPIN 700

/* PE: count = round(viewH / 600.0 * 20), clamped to the slot count. */
#define NOV_STARFIELD_REF_HEIGHT 600.0f

/* PE: depth = GameRandom(0x23) * 0.01, so 0.00 .. 0.34 inclusive. */
#define NOV_STARFIELD_DEPTH_STEPS 0x23

typedef struct nov_star {
    int   active;
    int   frame;
    float depth;
    float x; /* world space; drawn relative to the camera */
    float y;
} nov_star;

typedef struct nov_starfield {
    nov_star   stars[NOV_STARFIELD_MAX];
    int        count; /* how many slots the last seed refreshed */
    nov_sprite sprite;
    int        has_sprite;
    int        sprite_w; /* 5 for CE */
    int        sprite_h;
} nov_starfield;

/* GameRandom(n) -> [0, n). Callers supply the engine RNG. */
typedef int (*nov_star_rnd)(int n);

void nov_starfield_init(nov_starfield *sf);
void nov_starfield_free(nov_starfield *sf);

/*
 * Load spïn NOV_STARFIELD_SPIN -> rlëD. Safe to call once at startup.
 *
 * PE: FUN_004ad960 [LoadUISprites] — subset.
 */
int nov_starfield_load(nov_starfield *sf, const nov_store *store);

/*
 * Re-seed on system entry (PE FUN_0046ebf0). A negative murk hides the
 * field entirely (Bible: "equivalent to zero murk but also hides the
 * starfield"). With `parallax` clear every star gets depth 0.
 *
 * PE quirk, reproduced: slots at or past `count` are still marked active
 * and keep their previous position and frame.
 *
 * PE: FUN_0046ebf0 [StarfieldSeed] — match.
 */
void nov_starfield_seed(nov_starfield *sf,
                        int view_w,
                        int view_h,
                        float cam_x,
                        float cam_y,
                        int murk,
                        int parallax,
                        nov_star_rnd rnd);

/* Mark every slot inactive. PE: FUN_0046ede0 [StarfieldHide] — match. */
void nov_starfield_hide(nov_starfield *sf);

/*
 * Per-frame scroll (PE FUN_0046ee50). `dx`/`dy` are previous camera minus
 * current camera — the *delta*, not the position. Stars with depth 0 are
 * left alone, exactly as the PE's `depth > 0` guard does.
 *
 * PE: FUN_0046ee50 [StarfieldScroll] — match.
 */
void nov_starfield_scroll(nov_starfield *sf, float dx, float dy);

/*
 * Wrap stars that have left the viewport grown by two sprite widths on
 * each side, re-randomising the perpendicular axis on every wrap
 * (PE FUN_0042e590). Call once per frame after the scroll.
 *
 * PE: FUN_0042e590 [StarfieldDisplay] — subset, the wrap half.
 */
void nov_starfield_wrap(nov_starfield *sf,
                        int view_w,
                        int view_h,
                        float cam_x,
                        float cam_y,
                        nov_star_rnd rnd);

/*
 * Murk -> RGB scale out of 32 (PE FUN_0042e590): murk 0 is full 32,
 * otherwise round(murk * 0.9) clamped to [2, 29].
 *
 * PE: FUN_0042e590 [StarfieldDisplay] — match.
 */
int nov_starfield_brightness(int murk);

/*
 * Screen position of slot `i` (PE 0042e95a). X is centred on the viewport;
 * Y subtracts a whole sprite height rather than half of one — an asymmetry
 * that is in the original, see docs/re/starfield.md §5.3.
 *
 * PE: 0042e95a [StarfieldDisplay sprite placement] — match.
 */
void nov_starfield_screen_pos(const nov_starfield *sf,
                              int i,
                              int view_w,
                              int view_h,
                              float cam_x,
                              float cam_y,
                              int *out_x,
                              int *out_y);

#ifdef __cplusplus
}
#endif

#endif /* NOV_STARFIELD_H */
