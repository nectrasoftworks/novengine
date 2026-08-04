/*
 * PE-aligned physics tests: ThrustVelWriter 0043b020, disabled damp 0.995,
 * continuous nov_body_step on shipped APIs.
 */
#include "nov_phys.h"
#include "nov_ship.h"

#include <math.h>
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

static void expect_near(float got, float want, float eps, const char *msg)
{
    if (fabsf(got - want) > eps) {
        printf("FAIL: %s (got %g want %g eps %g)\n", msg, (double)got,
               (double)want, (double)eps);
        fails++;
    } else {
        printf("ok: %s (%g)\n", msg, (double)got);
    }
}

int main(void)
{
    nov_ship_class cls;
    nov_body b;
    float vx, vy;
    float max_s, acc, turn;
    int i;

    fails = 0;
    memset(&cls, 0, sizeof(cls));
    cls.speed = 300;  /* max_pf = 3 px/frame */
    cls.accel = 300;  /* accel_pf = 0.03 */
    cls.turn = 10;

    nov_ship_motion_params(&cls, &max_s, &acc, &turn);
    expect_near(max_s, 90.0f, 0.01f, "max_speed continuous = (300/100)*30");
    expect_near(acc, 27.0f, 0.01f, "accel continuous = (300/10000)*900");

    /* PE thrust write: from rest, heading 0 (up), speed_cmd=3, accel=0.03, scale=1
     * step = 0.03 * 4 * 1 = 0.12
     * target = (0, -3); approach from (0,0) → (0, -0.12) first frame */
    vx = 0.0f;
    vy = 0.0f;
    nov_body_thrust_write_pf(&vx, &vy, 0.0f, 3.0f, 0.03f, 1.0f);
    expect_near(vx, 0.0f, 1e-5f, "thrust write heading0 vx");
    expect_near(vy, -0.12f, 1e-4f, "thrust write first-frame vy step=accel*4");

    /* After enough frames, vy approaches -3 */
    for (i = 0; i < 40; i++) {
        nov_body_thrust_write_pf(&vx, &vy, 0.0f, 3.0f, 0.03f, 1.0f);
    }
    expect_near(vx, 0.0f, 1e-4f, "settled vx");
    expect_near(vy, -3.0f, 1e-3f, "settled vy = -speed_cmd");

    /* Heading 90° CW = +X: target (3, 0) */
    vx = 0.0f;
    vy = 0.0f;
    for (i = 0; i < 40; i++) {
        nov_body_thrust_write_pf(&vx, &vy, 90.0f, 3.0f, 0.03f, 1.0f);
    }
    expect_near(vx, 3.0f, 1e-3f, "heading 90 settles +X");
    expect_near(vy, 0.0f, 1e-3f, "heading 90 settles y0");

    /* DAT_005754ac = 4.0 constant exposed */
    expect_near(NOV_THRUST_WRITE_ACCEL_SCALE, 4.0f, 0.0f, "PE DAT_005754ac scale");
    expect_near(NOV_DISABLED_VEL_DAMP, 0.995f, 0.0f, "PE DAT_00575448 damp");

    /* Disabled damp: one frame @ 30Hz → *0.995 */
    nov_body_init(&b, 0, 0, 0);
    b.vx = 100.0f;
    b.vy = 100.0f;
    nov_body_damp_disabled(&b, 1.0f / 30.0f);
    expect_near(b.vx, 99.5f, 0.05f, "disabled damp one frame vx");
    expect_near(b.vy, 99.5f, 0.05f, "disabled damp one frame vy");

    /* body_step thrust uses PE writer: from rest, after 1s should move */
    nov_body_init(&b, 0, 0, 0);
    b.thrust = 1;
    for (i = 0; i < 30; i++) {
        nov_body_step(&b, &cls, 1.0f / 30.0f);
    }
    expect(b.y < -1.0f, "thrust body_step moves up (-Y) within 1s");
    expect(fabsf(b.x) < 5.0f, "heading 0 keeps x near 0");
    {
        float sp = sqrtf(b.vx * b.vx + b.vy * b.vy);
        /*
         * The ordinary integrator (FUN_0043b4e0) accumulates one axis at
         * a time toward the projected cap and never corrects, so it may
         * sit up to one accel step (here 0.12 pf = 3.6 cs) past the cap.
         */
        expect(sp <= max_s + 4.0f, "speed settles at the cap (one-step soft)");
        expect(sp > 1.0f, "has gained speed under thrust");
    }

    /* Afterburner boost (docs/re/afterburner.md): cap ×1.8, accel unchanged */
    expect_near(NOV_AFTERBURN_SPEED_MULT, 1.8f, 0.0f, "PE DAT_00575610 = 1.8");
    expect_near(NOV_PLAYER_SPEED_BONUS, 1.5f, 0.0f, "PE DAT_005757b8 = 1.5");
    nov_body_init(&b, 0, 0, 0);
    b.thrust = 1;
    for (i = 0; i < 150; i++) {
        nov_body_step_boost(&b, &cls, 1.0f / 30.0f, NOV_AFTERBURN_SPEED_MULT);
    }
    {
        float sp = sqrtf(b.vx * b.vx + b.vy * b.vy);
        expect(sp > max_s * 1.7f, "afterburn settles near 1.8x max");
        expect(sp <= max_s * 1.8f + 4.0f, "afterburn near 1.8x (one-step soft)");

        /* Release burner, keep coasting: PE never hard-clamps coast velocity */
        b.thrust = 0;
        for (i = 0; i < 30; i++) {
            nov_body_step(&b, &cls, 1.0f / 30.0f);
        }
        sp = sqrtf(b.vx * b.vx + b.vy * b.vy);
        expect(sp > max_s * 1.7f, "overshoot persists while coasting");

        /*
         * Burn again WITHOUT afterburner: the ordinary integrator only
         * adds toward the (now lower) cap and never decelerates an
         * overshooting axis, so the 1.8x speed PERSISTS — it does NOT
         * pull back to 1.0x, which was the inertialess writer's behaviour.
         */
        b.thrust = 1;
        for (i = 0; i < 300; i++) {
            nov_body_step(&b, &cls, 1.0f / 30.0f);
        }
        sp = sqrtf(b.vx * b.vx + b.vy * b.vy);
        expect(sp > max_s * 1.7f, "plain burn does not decelerate an overshoot");
    }

    printf("\nphys fails: %d\n", fails);
    return fails ? 1 : 0;
}
