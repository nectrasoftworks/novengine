/*
 * Display state — the decomposition PE uses (FrameSimUpdate runs one
 * display updater per object kind; the blit only reads what they wrote).
 */
#include "nov_display.h"

#include <stdio.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

int main(void)
{
    nov_disp d[4];

    nov_disp_clear(d, 4);
    expect(!d[0].visible, "cleared records are invisible");
    expect(d[0].alpha == NOV_DISP_FULL && d[0].r == NOV_DISP_FULL,
           "and start at full alpha and colour");

    /* PE stores the sprite's top-left, so a centre is halved exactly once. */
    nov_disp_place(&d[0], 100.0f, 200.0f, 0.0f, 0.0f, 20, 10, 3);
    expect(d[0].visible, "placing makes it visible");
    expect(d[0].x == 90 && d[0].y == 195,
           "the stored position is the sprite's top-left");
    expect(d[0].frame == 3, "the frame is carried through");

    nov_disp_place(&d[1], 100.0f, 200.0f, 40.0f, 60.0f, 20, 10, 0);
    expect(d[1].x == 50 && d[1].y == 135, "the camera offsets it");

    /* Shading is the PE's 0..32 per-channel scale. */
    nov_disp_shade(&d[0], 16);
    expect(d[0].r == 16 && d[0].g == 16 && d[0].b == 16, "shade is uniform");
    nov_disp_shade(&d[0], 999);
    expect(d[0].r == NOV_DISP_FULL, "shade clamps at 32");
    nov_disp_shade(&d[0], -5);
    expect(d[0].r == 0, "and floors at 0");

    /* Culling drops what the blit would not see. */
    nov_disp_clear(d, 4);
    nov_disp_place(&d[0], 10.0f, 10.0f, 0.0f, 0.0f, 8, 8, 0);
    nov_disp_place(&d[1], 5000.0f, 10.0f, 0.0f, 0.0f, 8, 8, 0);
    nov_disp_place(&d[2], -5000.0f, 10.0f, 0.0f, 0.0f, 8, 8, 0);
    nov_disp_cull(d, 3, 800, 600, 40);
    expect(d[0].visible, "an on-screen object survives culling");
    expect(!d[1].visible && !d[2].visible, "off-screen objects are culled");

    /* Culling an already-invisible record is a no-op, not a resurrection. */
    nov_disp_clear(d, 1);
    nov_disp_cull(d, 1, 800, 600, 40);
    expect(!d[0].visible, "culling never makes something visible");

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
