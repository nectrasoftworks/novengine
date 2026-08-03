/*
 * The PE's trig tables and its per-axis thrust cap (FUN_0043b4e0).
 */
#include "nov_pemath.h"

#include <math.h>
#include <stdio.h>

static int fails;

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
            fails++;                                                     \
        }                                                                \
    } while (0)

static int near(float a, float b)
{
    return fabsf(a - b) < 1e-5f;
}

int main(void)
{
    float v[2];
    float p[2];
    float a[2];
    float b[2];

    nov_pe_trig_init();

    /* Cardinals exactly, since these are the ones headings land on. */
    CHECK(near(nov_pe_sin_deg(0), 0.0f));
    CHECK(near(nov_pe_sin_deg(90), 1.0f));
    CHECK(near(nov_pe_cos_deg(0), 1.0f));
    CHECK(near(nov_pe_cos_deg(180), -1.0f));

    /* The PE wraps into [0,360) however far out the angle is. */
    CHECK(near(nov_pe_sin_deg(-90), nov_pe_sin_deg(270)));
    CHECK(near(nov_pe_cos_deg(720 + 45), nov_pe_cos_deg(45)));
    CHECK(near(nov_pe_sin_deg(-3600 + 30), nov_pe_sin_deg(30)));

    /*
     * Whole degrees out of the arctangent table, TRUNCATED — the idiom
     * at 004618d6 turns round-to-nearest into floor for a non-negative
     * argument. And the table is built with the PE's own truncated
     * 57.2957795 rather than the exact 180/pi, so atan(1) comes out as
     * 44.999999989 and lands on 44. The original reads a 45-degree
     * diagonal as 44 degrees; this pins that rather than "fixing" it.
     */
    CHECK(nov_pe_atan_deg(0.0f) == 0);
    CHECK(nov_pe_atan_deg(1.0f) == 44);
    CHECK(nov_pe_atan_deg(0.01f) == 0);   /* 0.5729 deg truncates to 0 */
    CHECK(nov_pe_atan_deg(-5.0f) == 0);      /* clamps low */
    CHECK(nov_pe_atan_deg(1000.0f) ==
          nov_pe_atan_deg(10.23f));          /* saturates high */

    /* AddPolar: 0 degrees is up, i.e. -Y. */
    p[0] = 0.0f;
    p[1] = 0.0f;
    nov_pe_add_polar(0, 10.0f, p);
    CHECK(near(p[0], 0.0f) && near(p[1], -10.0f));
    nov_pe_add_polar(90, 10.0f, p);
    CHECK(near(p[0], 10.0f) && near(p[1], -10.0f));

    a[0] = 3.0f;
    a[1] = 0.0f;
    b[0] = 0.0f;
    b[1] = 4.0f;
    CHECK(near(nov_pe_dist2(a, b), 25.0f));

    /* Thrust straight up accumulates on -Y and stops at the cap. */
    v[0] = 0.0f;
    v[1] = 0.0f;
    nov_pe_thrust_apply(0, 1.0f, v, 5.0f);
    CHECK(near(v[1], -1.0f));
    {
        int i;

        for (i = 0; i < 100; i++) {
            nov_pe_thrust_apply(0, 1.0f, v, 5.0f);
        }
    }
    /*
     * The cap is checked BEFORE the add, so the last step is allowed to
     * overshoot by one frame of thrust: the axis settles just past -5,
     * never at -5 exactly.
     */
    CHECK(v[1] <= -5.0f && v[1] > -6.0f);
    CHECK(near(v[0], 0.0f));

    /*
     * The point of the function. Build up speed heading up, then turn 90
     * degrees: the new heading caps X, but the Y velocity already earned
     * is untouched, so total speed sits above max_speed.
     */
    v[0] = 0.0f;
    v[1] = -5.0f;
    {
        int i;

        for (i = 0; i < 100; i++) {
            nov_pe_thrust_apply(90, 1.0f, v, 5.0f);
        }
    }
    CHECK(near(v[1], -5.0f));              /* untouched by the new heading */
    CHECK(v[0] >= 5.0f && v[0] < 6.0f);    /* X capped on its own */
    CHECK(sqrtf(v[0] * v[0] + v[1] * v[1]) > 5.0f); /* over the "max" */

    /* Frame pacing (PE FUN_00432ea0). */
    {
        double s;
        double avg;

        /* 33.33 ms is the nominal frame, so 33 ms is just under 1.0. */
        CHECK(nov_pe_frame_scale(0) == 0.0);
        s = nov_pe_frame_scale(33);
        CHECK(s > 0.98 && s < 1.0);
        s = nov_pe_frame_scale(34);
        CHECK(s > 1.0 && s < 1.03);
        CHECK(nov_pe_frame_scale(-5) == 0.0);

        /* The substep ladder, at and around every boundary. */
        CHECK(nov_pe_frame_substeps(0.5) == 1);
        CHECK(nov_pe_frame_substeps(1.0) == 1);  /* exactly 1.0 is still one */
        CHECK(nov_pe_frame_substeps(1.01) == 2); /* a hair over is two */
        CHECK(nov_pe_frame_substeps(1.3) == 2);  /* 1.3 exactly is still two */
        CHECK(nov_pe_frame_substeps(1.31) == 4);
        CHECK(nov_pe_frame_substeps(1.7) == 4);  /* and 1.7 exactly is four */
        CHECK(nov_pe_frame_substeps(1.71) == 8);
        CHECK(nov_pe_frame_substeps(100.0) == 8); /* it stops at eight */

        /* The average is a 3:1 blend, so it converges but does not jump. */
        avg = nov_pe_frame_avg(1.0, 2.0);
        CHECK(avg > 1.2 && avg < 1.3);
        {
            int i;

            for (i = 0; i < 40; i++) {
                avg = nov_pe_frame_avg(avg, 2.0);
            }
            CHECK(avg > 1.99 && avg < 2.01); /* converges on the input */
        }

        /* Out-of-range samples are discarded, and the guard is one-sided. */
        CHECK(nov_pe_frame_avg(1.0, 0.0) == 1.0);
        CHECK(nov_pe_frame_avg(1.0, 10.0) == 1.0);  /* 10.0 exactly: out */
        CHECK(nov_pe_frame_avg(1.0, 0.01) != 1.0);  /* 0.01 exactly: in */
        CHECK(nov_pe_frame_avg(1.0, 9.99) != 1.0);
    }

    if (fails == 0) {
        printf("PASS nov_test_pemath\n");
    }
    return fails ? 1 : 0;
}
