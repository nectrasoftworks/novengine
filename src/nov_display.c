#include "nov_display.h"

#include <math.h>
#include <string.h>

/*
 * Reset a run of records to invisible at full colour, before the frame's
 * display pass refills them.
 *
 * PE: none — PE's sprites carry these fields permanently and each updater
 * overwrites what it owns; the per-frame clear is ours.
 */
void nov_disp_clear(nov_disp *d, int count)
{
    int i;

    if (d == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        memset(&d[i], 0, sizeof(d[i]));
        d[i].alpha = NOV_DISP_FULL;
        d[i].r = NOV_DISP_FULL;
        d[i].g = NOV_DISP_FULL;
        d[i].b = NOV_DISP_FULL;
    }
}

/*
 * Centre-to-top-left placement against the camera, plus the frame index —
 * the arithmetic every PE display updater does before SetSpritePos.
 *
 * PE: none — PE repeats this inline in each per-kind updater (0042cd10
 * stellars, 0042c660 shots, 0042c1b0 pickups, …); we factor it out once.
 */
void nov_disp_place(nov_disp *d,
                    float cx,
                    float cy,
                    float cam_x,
                    float cam_y,
                    int w,
                    int h,
                    int frame)
{
    if (d == NULL) {
        return;
    }
    d->visible = 1;
    d->x = (int)floorf(cx - cam_x + 0.5f) - w / 2;
    d->y = (int)floorf(cy - cam_y + 0.5f) - h / 2;
    d->frame = frame;
}

/*
 * Uniform 0..32 brightness on all three channels — starfield murk, cloak
 * fade.
 *
 * PE: none — the scale lives on the sprite at +0xa4..+0xa8 and each
 * updater writes it inline; factored here for the same reason as place.
 */
void nov_disp_shade(nov_disp *d, int level)
{
    if (d == NULL) {
        return;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > NOV_DISP_FULL) {
        level = NOV_DISP_FULL;
    }
    d->r = level;
    d->g = level;
    d->b = level;
}

/*
 * Drop anything whose sprite box lies wholly outside the view, so the
 * blit never looks at it.
 *
 * PE: none — SpriteWorld culls inside its own blit (00478480); we mark
 * the record instead, which is where our blit reads from.
 */
void nov_disp_cull(nov_disp *d, int count, int view_w, int view_h, int margin)
{
    int i;

    if (d == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (!d[i].visible) {
            continue;
        }
        if (d[i].x + margin < 0 || d[i].y + margin < 0 ||
            d[i].x - margin > view_w || d[i].y - margin > view_h) {
            d[i].visible = 0;
        }
    }
}
