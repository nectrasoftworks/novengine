#include "nov_starfield.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <math.h>
#include <string.h>

/*
 * Empty field, sprite size defaulted to the CE star's 5x5.
 *
 * PE: FUN_004af020 [star table allocation] — subset, the PE creates 20
 * sprite objects from spïn 700 and threads them onto the sprite list; we
 * keep one decoded sheet and 20 plain records.
 */
void nov_starfield_init(nov_starfield *sf)
{
    if (sf == NULL) {
        return;
    }
    memset(sf, 0, sizeof(*sf));
    sf->sprite_w = 5;
    sf->sprite_h = 5;
}

/* PE: none — teardown; the PE's stars live for the process. */
void nov_starfield_free(nov_starfield *sf)
{
    if (sf == NULL) {
        return;
    }
    if (sf->has_sprite) {
        nov_sprite_free(&sf->sprite);
    }
    memset(sf, 0, sizeof(*sf));
    sf->sprite_w = 5;
    sf->sprite_h = 5;
}

/*
 * spïn 700 "Stars" -> rlëD/rle8 700, and the 5x5 tile size with it.
 *
 * PE: FUN_004ad960 [LoadUISprites] — subset, the same load lands at
 * DAT_00593efc (004aec53) alongside the rest of the UI art.
 */
int nov_starfield_load(nov_starfield *sf, const nov_store *store)
{
    nov_type t_spin;
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *sref;
    const nov_res_ref *rref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_i16 rled_id;
    nov_i16 xsz;
    nov_i16 ysz;

    if (sf == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("spin", &t_spin);
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);

    sref = nov_store_find(store, &t_spin, (nov_i16)NOV_STARFIELD_SPIN);
    if (sref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, sref, &len);
    if (blob == NULL || len < 8u) {
        return NOV_ERR_FORMAT;
    }
    rled_id = nov_read_be16s(blob + 0);
    xsz = nov_read_be16s(blob + 4);
    ysz = nov_read_be16s(blob + 6);
    if (rled_id < 0) {
        return NOV_ERR_FORMAT;
    }
    rref = nov_store_find(store, &t_rled, rled_id);
    if (rref == NULL) {
        rref = nov_store_find(store, &t_rle8, rled_id);
    }
    if (rref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, rref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    if (nov_rle_decode(&sf->sprite, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    sf->has_sprite = 1;
    sf->sprite_w = xsz > 0 ? (int)xsz : sf->sprite.width;
    sf->sprite_h = ysz > 0 ? (int)ysz : sf->sprite.height;
    if (sf->sprite_w <= 0) {
        sf->sprite_w = 5;
    }
    if (sf->sprite_h <= 0) {
        sf->sprite_h = 5;
    }
    return NOV_OK;
}

/*
 * Clear every active flag — the Murk < 0 case.
 *
 * PE: FUN_0046ede0 [StarfieldHide] — match.
 */
void nov_starfield_hide(nov_starfield *sf)
{
    int i;

    if (sf == NULL) {
        return;
    }
    for (i = 0; i < NOV_STARFIELD_MAX; i++) {
        sf->stars[i].active = 0;
    }
    sf->count = 0;
}

/*
 * Re-seed on system entry.
 *
 * PE: FUN_0046ebf0 [StarfieldSeed] — match, including the quirk that slots
 * past `count` are still marked active.
 */
void nov_starfield_seed(nov_starfield *sf,
                        int view_w,
                        int view_h,
                        float cam_x,
                        float cam_y,
                        int murk,
                        int parallax,
                        nov_star_rnd rnd)
{
    int frames;
    int count;
    int i;

    if (sf == NULL || rnd == NULL) {
        return;
    }
    if (murk < 0) {
        nov_starfield_hide(sf);
        return;
    }
    if (view_w < 1) {
        view_w = 1;
    }
    if (view_h < 1) {
        view_h = 1;
    }
    frames = (sf->has_sprite && sf->sprite.frame_count > 0)
                 ? sf->sprite.frame_count
                 : 1;

    /* TRUNCATED, not rounded: a 500 px viewport seeds 16, not 17. */
    count = (int)((float)view_h / NOV_STARFIELD_REF_HEIGHT *
                  (float)NOV_STARFIELD_MAX);
    if (count > NOV_STARFIELD_MAX) {
        count = NOV_STARFIELD_MAX;
    }
    if (count < 0) {
        count = 0;
    }
    sf->count = count;

    for (i = 0; i < NOV_STARFIELD_MAX; i++) {
        /*
         * PE marks every slot active, including those past `count` — those
         * keep whatever position and frame they already had.
         */
        sf->stars[i].active = 1;
        if (i >= count) {
            continue;
        }
        sf->stars[i].frame = rnd(frames);
        sf->stars[i].x = (float)rnd(view_w) + cam_x - (float)view_w / 2.0f;
        sf->stars[i].y = (float)rnd(view_h) + cam_y - (float)view_h / 2.0f;
        sf->stars[i].depth =
            parallax ? (float)rnd(NOV_STARFIELD_DEPTH_STEPS) * 0.01f : 0.0f;
    }
}

/*
 * Per-frame parallax displacement.
 *
 * PE: FUN_0046ee50 [StarfieldScroll] — match.
 */
void nov_starfield_scroll(nov_starfield *sf, float dx, float dy)
{
    int i;

    if (sf == NULL) {
        return;
    }
    for (i = 0; i < NOV_STARFIELD_MAX; i++) {
        nov_star *s = &sf->stars[i];

        if (!s->active || s->depth <= 0.0f) {
            continue;
        }
        s->x -= dx * s->depth;
        s->y -= dy * s->depth;
    }
}

/*
 * Wrap stars that have left the grown viewport, re-rolling the
 * perpendicular axis each time.
 *
 * PE: FUN_0042e590 [StarfieldDisplay] — subset, the wrap half; the murk
 * shading is nov_starfield_brightness and the blit is draw_stars.
 */
void nov_starfield_wrap(nov_starfield *sf,
                        int view_w,
                        int view_h,
                        float cam_x,
                        float cam_y,
                        nov_star_rnd rnd)
{
    int i;
    int w;
    int h;

    if (sf == NULL || rnd == NULL) {
        return;
    }
    if (view_w < 1) {
        view_w = 1;
    }
    if (view_h < 1) {
        view_h = 1;
    }
    w = sf->sprite_w;
    h = sf->sprite_h;

    for (i = 0; i < NOV_STARFIELD_MAX; i++) {
        nov_star *s = &sf->stars[i];
        int cx;
        int cy;

        if (!s->active) {
            continue;
        }
        nov_starfield_screen_pos(sf, i, view_w, view_h, cam_x, cam_y, &cx,
                                 &cy);
        /* Screen position is the sprite's top-left; test its centre. */
        cx += w / 2;
        cy += h / 2;

        /*
         * Crossing one axis re-randomises the other, so stars never
         * re-enter on the row or column they left.
         *
         * cx/cy are deliberately computed once, before both blocks, as the
         * PE does. When both fire, the x-block's fresh y is then shifted
         * again by the y-block, leaving the star out of band for a single
         * frame; the next wrap pulls it back. That is the original's
         * behaviour, not a porting slip.
         */
        if (cx < -2 * w) {
            s->x += (float)(2 * w + view_w);
            s->y = (float)rnd(view_h) + cam_y - (float)view_h / 2.0f;
        } else if (cx > 2 * w + view_w) {
            s->x -= (float)(2 * w + view_w);
            s->y = (float)rnd(view_h) + cam_y - (float)view_h / 2.0f;
        }
        if (cy < -2 * h) {
            s->y += (float)(2 * h + view_h);
            s->x = (float)rnd(view_w) + cam_x - (float)view_w / 2.0f;
        } else if (cy > 2 * h + view_h) {
            s->y -= (float)(2 * h + view_h);
            s->x = (float)rnd(view_w) + cam_x - (float)view_w / 2.0f;
        }
    }
}

/*
 * Murk -> RGB scale out of 32.
 *
 * PE: FUN_0042e590 [StarfieldDisplay] — match (docs/re/starfield.md §5.1).
 */
int nov_starfield_brightness(int murk)
{
    int level;

    if (murk == 0) {
        return 0x20;
    }
    level = (int)((float)murk * 0.9f); /* truncated, as the PE is */
    if (level > 0x1d) {
        level = 0x1d;
    }
    if (level < 2) {
        level = 2;
    }
    return level;
}

/*
 * Where slot `i` lands on screen this frame.
 *
 * PE: 0042e95a [StarfieldDisplay sprite placement] — match, asymmetry and
 * all (docs/re/starfield.md §5.3).
 */
void nov_starfield_screen_pos(const nov_starfield *sf,
                              int i,
                              int view_w,
                              int view_h,
                              float cam_x,
                              float cam_y,
                              int *out_x,
                              int *out_y)
{
    const nov_star *s;

    if (sf == NULL || i < 0 || i >= NOV_STARFIELD_MAX) {
        return;
    }
    s = &sf->stars[i];
    /*
     * Both axes TRUNCATE, and both subtract a sprite dimension: X the
     * sprite WIDTH (0042e94a's SUB reads the width scratch slot, Y
     * writing FIST [ESP] and X FIST [ESP+4]), Y the height. The old
     * reading here — X centred, Y shifted — put every star a sprite
     * width right of the original.
     */
    if (out_x != NULL) {
        *out_x = (int)(s->x - cam_x) + view_w / 2 - sf->sprite_w;
    }
    if (out_y != NULL) {
        *out_y = (int)(s->y - cam_y) + view_h / 2 - sf->sprite_h;
    }
}
