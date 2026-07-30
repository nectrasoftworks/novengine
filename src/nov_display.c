#include "nov_display.h"

#include <math.h>
#include <string.h>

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
