#include "nov_pemath.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * PE _DAT_00575708 = pi/180 and _DAT_00575718 = 180/pi, both doubles in
 * .rdata. The PE computes each table entry in 80-bit x87 and stores a
 * float; we do the same width reduction by assigning through a float.
 */
static float g_sin[NOV_PE_TRIG_DEG];
static float g_cos[NOV_PE_TRIG_DEG];
static float g_tan[NOV_PE_TRIG_DEG];
static short g_atan[NOV_PE_ATAN_ENTRIES];
static int g_built;

/*
 * The conversion factors are the PE's own, and they are TRUNCATED
 * decimal literals rather than the full-precision ratios: 0.01745329 at
 * 0x00575708 and 57.2957795 at 0x00575718. That is not pedantry. With
 * the exact 180/pi, atan(1) is 45 degrees on the nose; with the PE's
 * 57.2957795 it is 44.999999989, which truncates to 44 — so the
 * original's own table reads a 45-degree diagonal as 44, and a port that
 * uses the exact ratio does not.
 */
#define NOV_PE_DEG2RAD 0.01745329
#define NOV_PE_RAD2DEG 57.2957795

/*
 * PE: FUN_00461830 — match.
 */
void nov_pe_trig_init(void)
{
    int i;

    if (g_built) {
        return;
    }
    for (i = 0; i < NOV_PE_TRIG_DEG; i++) {
        double r = (double)i * NOV_PE_DEG2RAD;

        g_sin[i] = (float)sin(r);
        g_cos[i] = (float)cos(r);
        g_tan[i] = (float)tan(r);
    }
    /*
     * TRUNCATION, not rounding. The idiom at 004618d6 is the x87
     * truncate-toward-zero pattern, read out of the listing:
     *
     *   FIST [ESP]          ; n = round-to-nearest(x)
     *   FSUBP               ; residue = x - n
     *   JS  negative
     *   ADD EDX,0x7fffffff  ; carry iff residue < 0
     *   SBB EAX,0x0         ;   n -= 1   -> floor,  for x >= 0
     * negative:
     *   SETG CL             ; residue > 0
     *   ADD EAX,ECX         ;   n += 1   -> ceil,   for x < 0
     *
     * The old comment here reasoned that "every argument is
     * non-negative, so plain rounding matches" — which is exactly
     * backwards: for a non-negative argument the correction turns
     * round-to-nearest into floor. Rounding put roughly half the 1024
     * entries a degree high (atan(0.01) is 0.5729 degrees, which is 0 in
     * the original and was 1 here), biasing every angle the table serves.
     */
    for (i = 0; i < NOV_PE_ATAN_ENTRIES; i++) {
        double ratio = (double)i * (double)NOV_PE_ATAN_STEP;

        g_atan[i] = (short)(atan(ratio) * NOV_PE_RAD2DEG);
    }
    g_built = 1;
}

/*
 * The PE wraps with two counting loops rather than a remainder. Reproduced
 * as arithmetic: the result is identical and an absurd input does not hang.
 *
 * PE: FUN_00461930 / FUN_00461970 — match, the wrap.
 */
static int wrap_deg(int deg)
{
    deg %= NOV_PE_TRIG_DEG;
    if (deg < 0) {
        deg += NOV_PE_TRIG_DEG;
    }
    return deg;
}

/*
 * PE: FUN_00461930 — match.
 */
float nov_pe_sin_deg(int deg)
{
    nov_pe_trig_init();
    return g_sin[wrap_deg(deg)];
}

/*
 * PE: FUN_00461970 — match.
 */
float nov_pe_cos_deg(int deg)
{
    nov_pe_trig_init();
    return g_cos[wrap_deg(deg)];
}

/*
 * PE: FUN_00461830 — subset, the tan table it fills at DAT_007cb6e8.
 */
float nov_pe_tan_deg(int deg)
{
    nov_pe_trig_init();
    return g_tan[wrap_deg(deg)];
}

/*
 * PE: FUN_00461830 — subset, the arctangent table at DAT_007cbc8c.
 */
int nov_pe_atan_deg(float ratio)
{
    int i;

    nov_pe_trig_init();
    if (ratio <= 0.0f) {
        return 0;
    }
    i = (int)(ratio / NOV_PE_ATAN_STEP);
    if (i >= NOV_PE_ATAN_ENTRIES) {
        i = NOV_PE_ATAN_ENTRIES - 1;
    }
    return (int)g_atan[i];
}

/*
 * PE: FUN_0043b710 [Dist2] — match.
 */
float nov_pe_dist2(const float a[2], const float b[2])
{
    float dx = a[0] - b[0];
    float dy = a[1] - b[1];

    return dx * dx + dy * dy;
}

/*
 * PE: FUN_0043b4a0 [AddPolar] — match.
 */
void nov_pe_add_polar(int heading_deg, float amt, float out[2])
{
    out[0] += nov_pe_sin_deg(heading_deg) * amt;
    out[1] -= nov_pe_cos_deg(heading_deg) * amt;
}

/*
 * One axis of the cap. `v` is the current component, `d` the thrust
 * component and `m` the maximum's component; all three share a heading, so
 * d and m always agree in sign unless one of them is zero.
 *
 * PE: FUN_0043b4e0 — subset, one axis of its pair.
 */
static float thrust_axis(float v, float d, float m)
{
    if (d > 0.0f && m > 0.0f) {
        return (v < m) ? v + d : v;
    }
    if (d < 0.0f && m < 0.0f) {
        return (m < v) ? v + d : v;
    }
    /* Zero on one side: the PE adds unconditionally, which adds nothing. */
    return v + d;
}

/*
 * PE: FUN_0043b4e0 — match.
 */
void nov_pe_thrust_apply(int heading_deg,
                         float amt,
                         float vel[2],
                         float max_speed)
{
    float cap[2];
    float d[2];

    cap[0] = 0.0f;
    cap[1] = 0.0f;
    d[0] = 0.0f;
    d[1] = 0.0f;
    nov_pe_add_polar(heading_deg, max_speed, cap);
    nov_pe_add_polar(heading_deg, amt, d);

    vel[0] = thrust_axis(vel[0], d[0], cap[0]);
    vel[1] = thrust_axis(vel[1], d[1], cap[1]);
}

/*
 * PE: FUN_00432ea0 — subset, the millisecond-to-scale conversion.
 */
double nov_pe_frame_scale(int elapsed_ms)
{
    if (elapsed_ms < 0) {
        elapsed_ms = 0;
    }
    return (double)elapsed_ms * NOV_PE_FRAME_MS_TO_SCALE;
}

/*
 * PE: FUN_00432ea0 — subset, its exponential average.
 *
 * The guard is asymmetric and reproduced as such: the PE tests
 * `min <= scale` and `scale < max`, so a scale of exactly 0.01 is folded
 * in and one of exactly 10.0 is thrown away.
 */
double nov_pe_frame_avg(double prev, double scale)
{
    if (scale < NOV_PE_FRAME_SCALE_MIN || scale >= NOV_PE_FRAME_SCALE_MAX) {
        return prev;
    }
    return (prev * NOV_PE_FRAME_AVG_WEIGHT + scale) * 0.25;
}

/*
 * PE: FUN_00432ea0 — match.
 *
 * Written in the PE's order, which matters: the > 1.7 and > 1.3 arms come
 * before the <= 1.0 arm, and the fall-through 2 covers the band between
 * 1.0 and 1.3. Reordered into an ascending chain it reads the same, but
 * the boundaries are easy to get wrong — 1.0 exactly is one substep, and
 * anything above it is at least two.
 */
int nov_pe_frame_substeps(double avg)
{
    if (avg > 1.7) {
        return 8;
    }
    if (avg > 1.3) {
        return 4;
    }
    if (avg <= 1.0) {
        return 1;
    }
    return 2;
}
