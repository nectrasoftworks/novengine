#ifndef NOV_DISPLAY_H
#define NOV_DISPLAY_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Display state — the decomposition PE uses.
 *
 * FrameSimUpdate (004186b0) does not draw. It runs one display updater per
 * object kind, each of which computes that object's visibility, screen
 * position, animation frame and colour modulation and stores them on the
 * object's sprite:
 *
 *   slot 3   00428340  ships (HandleShipDisplay)
 *   slot 16  0042cd10  stellars
 *   slot 17  0042d890  ships + weapon mounts
 *   slot 18  0042cbb0  the small single-sprite updater
 *   slot 20  0042e590  starfield (wrap + position)
 *   slot 21  0042c660  shots
 *   slot 22  0042c1b0  pickups and mini-asteroids
 *
 * Only afterwards does the blit walk the sprites. The pattern in every one
 * of them is SetVisible / SetSpritePos / SetFrame plus the sprite's alpha
 * at +0xa2 and RGB scale at +0xa4..+0xa8, each out of 32.
 *
 * This mirrors that: the frame fills nov_display, and drawing reads it.
 */

#define NOV_DISP_FULL 32 /* PE's alpha and colour scale denominator */

typedef struct nov_disp {
    int visible;
    int x; /* screen position, top-left of the sprite */
    int y;
    int frame;
    int alpha; /* 0..32 */
    int r;     /* 0..32 each, PE's per-channel scale */
    int g;
    int b;
} nov_disp;

/*
 * Reset to invisible at full colour.
 *
 * PE: none — PE's sprites keep these fields between frames.
 */
void nov_disp_clear(nov_disp *d, int count);

/*
 * Fill one record. `cx`/`cy` are the object's world position, `cam_x`/
 * `cam_y` the camera, and `w`/`h` the sprite size — PE stores the sprite's
 * top-left, so the caller's centre is halved here exactly once.
 *
 * PE: none — inline in each per-kind updater above; factored out here.
 */
void nov_disp_place(nov_disp *d,
                    float cx,
                    float cy,
                    float cam_x,
                    float cam_y,
                    int w,
                    int h,
                    int frame);

/*
 * Apply a uniform 0..32 brightness (starfield murk, cloak fade).
 *
 * PE: none — the sprite's +0xa4..+0xa8 scale, written inline by each
 * updater.
 */
void nov_disp_shade(nov_disp *d, int level);

/*
 * Cull anything whose sprite box lies wholly outside the view.
 *
 * PE: none — SpriteWorld culls inside its blit (00478480).
 */
void nov_disp_cull(nov_disp *d, int count, int view_w, int view_h, int margin);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DISPLAY_H */
