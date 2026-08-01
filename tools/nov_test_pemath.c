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

    /* Whole degrees out of the arctangent table. */
    CHECK(nov_pe_atan_deg(0.0f) == 0);
    CHECK(nov_pe_atan_deg(1.0f) == 45);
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

    if (fails == 0) {
        printf("PASS nov_test_pemath\n");
    }
    return fails ? 1 : 0;
}
