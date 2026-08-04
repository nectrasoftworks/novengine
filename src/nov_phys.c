#include "nov_phys.h"

#include "nov_pemath.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Degrees of heading error before reverse mode starts thrusting. */
#define NOV_REVERSE_ALIGN_DEG 12.0f
/* Below this speed (px/s), reverse mode has nothing left to cancel. */
#define NOV_REVERSE_STOP_SPEED 8.0f

/*
 * PE: none — degree wrap helper; PE's angle math indexes the trig table it
 * builds at startup (FUN_00416100 "building trig table").
 */
static float nov_norm_deg(float a)
{
    while (a >= 360.0f) {
        a -= 360.0f;
    }
    while (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

/*
 * Signed shortest turn from -> to in (-180, 180]; positive = clockwise.
 *
 * PE: none — arithmetic helper.
 */
static float nov_angle_delta(float from_deg, float to_deg)
{
    float d = nov_norm_deg(to_deg - from_deg);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    return d;
}

/*
 * Travel direction in heading convention (0 = up / -Y, CW+).
 *
 * PE: FUN_0043b670 [HeadingFromTo] — close, PE's heading-from-a-to-b with
 * the origin as `a` and the velocity vector as `b`.
 */
static float nov_vel_heading_deg(float vx, float vy)
{
    return nov_norm_deg(atan2f(vx, -vy) * (float)(180.0 / M_PI));
}

/*
 * Move cur toward target by at most step.
 *
 * PE: FUN_0043b020 [ThrustVelWriter] — subset, the per-axis blend PE does
 * inline for vx and vy.
 */
static float approach_axis(float cur, float target, float step)
{
    if (step < 0.0f) {
        step = -step;
    }
    if (cur < target - step) {
        return cur + step;
    }
    if (cur > target + step) {
        return cur - step;
    }
    return target;
}

/*
 * PE: FUN_004254b0 — subset, the velocity zero of PE's ship-slot init.
 * The anchor never writes a heading, and its position is two RNG draws
 * (rnd(1500) - 750 per axis) rather than the caller-supplied point we
 * take; only the zeroed velocity is shared.
 */
void nov_body_init(nov_body *b, float x, float y, float heading_deg)
{
    if (b == NULL) {
        return;
    }
    b->x = x;
    b->y = y;
    b->vx = 0.0f;
    b->vy = 0.0f;
    b->heading_deg = heading_deg;
    b->thrust = 0;
    b->turn = 0;
}

/*
 * PE: FUN_0043b020 [ThrustVelWriter] — match.
 *
 * The heading is TRUNCATED to a whole degree before the polar add, and
 * the add uses the PE's 360-entry sine and cosine tables rather than a
 * continuous sinf/cosf. That matters here rather than being a rendering
 * detail: the thrust direction is one of exactly 360 vectors, and a
 * continuous one accumulates a different velocity over a long burn.
 * Truncation, not rounding — the x87 idiom at 0043b020 is the same one
 * that has caught us four times elsewhere.
 */
void nov_body_thrust_write_pf(float *vx_pf,
                              float *vy_pf,
                              float heading_deg,
                              float speed_cmd_pf,
                              float accel_pf,
                              float frame_scale)
{
    float tvx;
    float tvy;
    float step;
    float old_vx;
    float old_vy;

    if (vx_pf == NULL || vy_pf == NULL) {
        return;
    }
    if (frame_scale < 0.0f) {
        frame_scale = 0.0f;
    }
    if (speed_cmd_pf < 0.0f) {
        speed_cmd_pf = 0.0f;
    }
    if (accel_pf < 0.0f) {
        accel_pf = 0.0f;
    }

    old_vx = *vx_pf;
    old_vy = *vy_pf;

    /* PE FUN_0043b4a0: heading table sin/cos, 0 deg = up (-Y), CW+. */
    {
        int deg = (int)nov_norm_deg(heading_deg); /* truncate, as the PE does */

        tvx = nov_pe_sin_deg(deg) * speed_cmd_pf;
        tvy = -nov_pe_cos_deg(deg) * speed_cmd_pf;
    }

    /* PE step = GetAccel * DAT_005754ac(4.0) * frame_scale */
    step = accel_pf * NOV_THRUST_WRITE_ACCEL_SCALE * frame_scale;

    *vx_pf = approach_axis(old_vx, tvx, step);
    *vy_pf = approach_axis(old_vy, tvy, step);
}

/*
 * The ORDINARY ship thrust write — the one HandleShip uses for every
 * non-inertialess hull (FUN_0043b4e0), which is NOT the inertialess
 * writer above. It projects the max-speed and accel vectors onto the
 * heading and, PER AXIS, only ever ADDS the accel component while that
 * axis is still short of its projected cap: it never decelerates an
 * overshooting axis and never clamps the total speed. So an ordinary
 * ship keeps whatever cross-heading velocity it has built up, and only
 * the along-heading axes are pushed toward the cap.
 *
 * PE: FUN_0043b4e0 — match (_DAT_005754d8 = 0.0).
 */
void nov_body_thrust_write_additive_pf(float *vx_pf,
                                       float *vy_pf,
                                       float heading_deg,
                                       float speed_cmd_pf,
                                       float accel_pf,
                                       float frame_scale)
{
    int deg;
    float capx;
    float capy;
    float ax;
    float ay;

    if (vx_pf == NULL || vy_pf == NULL) {
        return;
    }
    if (frame_scale < 0.0f) {
        frame_scale = 0.0f;
    }
    if (speed_cmd_pf < 0.0f) {
        speed_cmd_pf = 0.0f;
    }
    if (accel_pf < 0.0f) {
        accel_pf = 0.0f;
    }
    deg = (int)nov_norm_deg(heading_deg);

    /* Heading-projected max-speed cap and accel step (add_polar). */
    capx = nov_pe_sin_deg(deg) * speed_cmd_pf;
    capy = -nov_pe_cos_deg(deg) * speed_cmd_pf;
    {
        float step = accel_pf * NOV_THRUST_WRITE_ACCEL_SCALE * frame_scale;

        ax = nov_pe_sin_deg(deg) * step;
        ay = -nov_pe_cos_deg(deg) * step;
    }

    /*
     * The PE's exact three-way per axis (FUN_0043b4e0): when BOTH the
     * step and the cap component are strictly positive it adds while
     * below the cap; when both are strictly negative it adds while above
     * it; and in EVERY other case — the only reachable one being a zero
     * cap with a non-zero step, i.e. MaxSpeed 0 while thrusting off-axis
     * — it adds the step UNCONDITIONALLY, so a MaxSpeed-0 hull thrusts
     * without bound rather than staying put. #51.
     */
    if (ax <= 0.0f || capx <= 0.0f) {
        if (ax < 0.0f && capx < 0.0f) {
            if (*vx_pf > capx) {
                *vx_pf += ax;
            }
        } else {
            *vx_pf += ax;
        }
    } else if (*vx_pf < capx) {
        *vx_pf += ax;
    }
    if (ay <= 0.0f || capy <= 0.0f) {
        if (ay < 0.0f && capy < 0.0f) {
            if (*vy_pf > capy) {
                *vy_pf += ay;
            }
        } else {
            *vy_pf += ay;
        }
    } else if (*vy_pf < capy) {
        *vy_pf += ay;
    }
}

/*
 * PE: FUN_00433050 [HandleShip] — subset, the disabled-ship velocity damp
 * (DAT_00575448); PE damps the spin field with it too, which we have no
 * state for (audit A5).
 */
void nov_body_damp_disabled(nov_body *b, float dt)
{
    float frames;
    float damp;
    if (b == NULL || dt <= 0.0f) {
        return;
    }
    /* PE multiplies by 0.995 once per sim frame; raise to frames = dt*hz. */
    frames = dt * NOV_TICK_HZ;
    if (frames < 0.0f) {
        frames = 0.0f;
    }
    damp = powf(NOV_DISABLED_VEL_DAMP, frames);
    b->vx *= damp;
    b->vy *= damp;
}

/*
 * PE: none — wrapper; PE has the one integrator (FUN_00433050).
 */
void nov_body_step(nov_body *b, const nov_ship_class *cls, float dt)
{
    nov_body_step_boost(b, cls, dt, 1.0f);
}

/*
 * PE: none — wrapper.
 */
void nov_body_step_boost(nov_body *b,
                         const nov_ship_class *cls,
                         float dt,
                         float speed_mult)
{
    nov_body_step_boost2(b, cls, dt, speed_mult, 1.0f);
}

/*
 * PE AI steering scales thrust too (VeerOff ×1.5, AfterBurn ×2.75 —
 * FUN_00408150). accel_mult scales GetAccel; speed_mult the cap.
 *
 * PE: FUN_00433050 [HandleShip] — close, the thrust write, position
 * integrate and bank accumulator match; the reverse-thrust mode (thrust
 * < 0) is the engine's, PE has no braking command.
 */
void nov_body_step_boost2(nov_body *b,
                          const nov_ship_class *cls,
                          float dt,
                          float speed_mult,
                          float accel_mult)
{
    float max_speed;
    float accel;
    float turn_rate;
    float spd;
    float frame_scale;
    float hz;
    float vx_pf;
    float vy_pf;
    float max_pf;
    float accel_pf;
    int turn_cmd;
    int thrust_cmd;

    if (b == NULL || dt <= 0.0f) {
        return;
    }

    nov_ship_motion_params(cls, &max_speed, &accel, &turn_rate);
    if (speed_mult > 0.0f && speed_mult != 1.0f) {
        max_speed *= speed_mult;
    }
    if (accel_mult > 0.0f && accel_mult != 1.0f) {
        accel *= accel_mult;
    }
    hz = NOV_TICK_HZ;
    frame_scale = dt * hz; /* ≈ 1.0 at fixed 30 Hz tick */

    turn_cmd = b->turn;
    thrust_cmd = b->thrust;

    /*
     * Reverse (thrust < 0): come about toward anti-velocity, then burn
     * forward to kill speed. No backward thrusters.
     */
    if (thrust_cmd < 0) {
        thrust_cmd = 0;
        spd = sqrtf(b->vx * b->vx + b->vy * b->vy);

        if (spd > NOV_REVERSE_STOP_SPEED) {
            float target = nov_norm_deg(nov_vel_heading_deg(b->vx, b->vy) + 180.0f);
            float err = nov_angle_delta(b->heading_deg, target);

            if (err > 0.5f) {
                turn_cmd = 1;
            } else if (err < -0.5f) {
                turn_cmd = -1;
            } else {
                turn_cmd = 0;
            }

            if (fabsf(err) <= NOV_REVERSE_ALIGN_DEG) {
                thrust_cmd = 1;
            }
        } else {
            turn_cmd = 0;
            thrust_cmd = 0;
        }
    } else if (thrust_cmd > 0) {
        thrust_cmd = 1;
    } else {
        thrust_cmd = 0;
    }

    /* Turn: +1 = clockwise (matches increasing EV sprite frame). */
    if (turn_cmd != 0) {
        float step = (float)turn_cmd * turn_rate * dt;
        if (b->thrust < 0) {
            float spd2 = sqrtf(b->vx * b->vx + b->vy * b->vy);
            if (spd2 > NOV_REVERSE_STOP_SPEED) {
                float target =
                    nov_norm_deg(nov_vel_heading_deg(b->vx, b->vy) + 180.0f);
                float err = nov_angle_delta(b->heading_deg, target);
                if (fabsf(step) > fabsf(err)) {
                    b->heading_deg = target;
                } else {
                    b->heading_deg = nov_norm_deg(b->heading_deg + step);
                }
            } else {
                b->heading_deg = nov_norm_deg(b->heading_deg + step);
            }
        } else {
            b->heading_deg = nov_norm_deg(b->heading_deg + step);
        }
    }

    /*
     * Thrust: PE FUN_0043b020 in per-frame units.
     * Continuous ↔ PE units: v_pf = v_cs / hz, a_pf = a_cs / hz²,
     * max_pf = max_cs / hz.
     */
    vx_pf = b->vx / hz;
    vy_pf = b->vy / hz;
    max_pf = max_speed / hz;
    accel_pf = accel / (hz * hz);

    if (thrust_cmd != 0) {
        /*
         * Only INERTIALESS hulls fly through FUN_0043b020's writer, which
         * drags velocity toward heading x max and hard-clamps the total.
         * Every ordinary ship uses the additive integrator FUN_0043b4e0,
         * which accumulates one axis at a time with no total-speed clamp
         * — this is HandleShip's split, and getting it wrong put every
         * hull on the inertialess model.
         */
        if (cls != NULL &&
            (cls->flags2 & NOV_SHIP_FLAG2_INERTIALESS) != 0u) {
            nov_body_thrust_write_pf(&vx_pf, &vy_pf, b->heading_deg, max_pf,
                                     accel_pf, frame_scale);
            spd = sqrtf(vx_pf * vx_pf + vy_pf * vy_pf);
            if (spd > max_pf && spd > 0.0f) {
                float s = max_pf / spd;
                vx_pf *= s;
                vy_pf *= s;
            }
        } else {
            nov_body_thrust_write_additive_pf(&vx_pf, &vy_pf, b->heading_deg,
                                              max_pf, accel_pf, frame_scale);
        }
    }

    b->vx = vx_pf * hz;
    b->vy = vy_pf * hz;

    /* PE does p += v_pf * frame_scale ≡ continuous p += v_cs * dt */
    b->x += b->vx * dt;
    b->y += b->vy * dt;

    /*
     * PE bank accumulator: ±1/frame toward ±8 while turning, decay back
     * when straight (HandleShip; A5 banking). The PE gates the whole
     * accumulator on the shän bank flag (shipclass+0xa24 & 1) — a hull
     * whose art does not bank never accumulates — which we cannot honour
     * until that flag is parsed; recorded for its adopter.
     */
    if (turn_cmd > 0) {
        b->bank += frame_scale;
    } else if (turn_cmd < 0) {
        b->bank -= frame_scale;
    } else if (b->bank > 0.0f) {
        b->bank -= frame_scale;
        if (b->bank < 0.0f) {
            b->bank = 0.0f;
        }
    } else if (b->bank < 0.0f) {
        b->bank += frame_scale;
        if (b->bank > 0.0f) {
            b->bank = 0.0f;
        }
    }
    if (b->bank > 8.0f) {
        b->bank = 8.0f;
    }
    if (b->bank < -8.0f) {
        b->bank = -8.0f;
    }
}

/*
 * PE: none — the engine's world is a torus of fixed size; PE ship
 * positions are unbounded floats.
 */
void nov_body_wrap(nov_body *b, float world_w, float world_h)
{
    if (b == NULL || world_w <= 0.0f || world_h <= 0.0f) {
        return;
    }
    while (b->x < 0.0f) {
        b->x += world_w;
    }
    while (b->x >= world_w) {
        b->x -= world_w;
    }
    while (b->y < 0.0f) {
        b->y += world_h;
    }
    while (b->y >= world_h) {
        b->y -= world_h;
    }
}

/*
 * PE: FUN_00428340 [HandleShipDisplay] — subset, the heading→frame index;
 * PE's display pass also picks the bank and animation rows.
 */
int nov_body_frame(const nov_body *b, int frames_per)
{
    float f;
    int frame;

    if (b == NULL || frames_per <= 0) {
        return 0;
    }
    f = b->heading_deg / 360.0f * (float)frames_per;
    /* Truncated — 00428340's conversion is the x87 idiom. */
    frame = (int)f;
    if (frame >= frames_per) {
        frame = 0;
    }
    if (frame < 0) {
        frame = 0;
    }
    return frame;
}
