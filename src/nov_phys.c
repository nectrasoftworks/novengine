#include "nov_phys.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Degrees of heading error before reverse mode starts thrusting. */
#define NOV_REVERSE_ALIGN_DEG 12.0f
/* Below this speed (px/s), reverse mode has nothing left to cancel. */
#define NOV_REVERSE_STOP_SPEED 8.0f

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

/* Signed shortest turn from -> to in (-180, 180]; positive = clockwise. */
static float nov_angle_delta(float from_deg, float to_deg)
{
    float d = nov_norm_deg(to_deg - from_deg);
    if (d > 180.0f) {
        d -= 360.0f;
    }
    return d;
}

/* Travel direction in heading convention (0 = up / -Y, CW+). */
static float nov_vel_heading_deg(float vx, float vy)
{
    return nov_norm_deg(atan2f(vx, -vy) * (float)(180.0 / M_PI));
}

/* Move cur toward target by at most step (PE axis blend in 0043b020). */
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

void nov_body_thrust_write_pf(float *vx_pf,
                              float *vy_pf,
                              float heading_deg,
                              float speed_cmd_pf,
                              float accel_pf,
                              float frame_scale)
{
    float rad;
    float sin_h;
    float cos_h;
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

    /* PE FUN_0043b4a0: heading table sin/cos, 0° = up (-Y), CW+. */
    rad = nov_norm_deg(heading_deg) * (float)(M_PI / 180.0);
    sin_h = sinf(rad);
    cos_h = cosf(rad);
    tvx = sin_h * speed_cmd_pf;
    tvy = -cos_h * speed_cmd_pf;

    /* PE: step = GetAccel * DAT_005754ac(4.0) * frame_scale */
    step = accel_pf * NOV_THRUST_WRITE_ACCEL_SCALE * frame_scale;

    *vx_pf = approach_axis(old_vx, tvx, step);
    *vy_pf = approach_axis(old_vy, tvy, step);
}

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

void nov_body_step(nov_body *b, const nov_ship_class *cls, float dt)
{
    nov_body_step_boost(b, cls, dt, 1.0f);
}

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
     * Continuous ↔ PE: v_pf = v_cs / hz, a_pf = a_cs / hz², max_pf = max_cs / hz.
     */
    vx_pf = b->vx / hz;
    vy_pf = b->vy / hz;
    max_pf = max_speed / hz;
    accel_pf = accel / (hz * hz);

    if (thrust_cmd != 0) {
        /* speed_cmd = max when thrusting (PE ship+0x48 path under thrust). */
        nov_body_thrust_write_pf(&vx_pf, &vy_pf, b->heading_deg, max_pf,
                                 accel_pf, frame_scale);

        /*
         * Clamp |v| to the thrust target. PE only steers velocity toward the
         * cap through the writer; coasting velocity is never hard-clamped
         * (afterburner release keeps the overshoot until the next burn).
         */
        spd = sqrtf(vx_pf * vx_pf + vy_pf * vy_pf);
        if (spd > max_pf && spd > 0.0f) {
            float s = max_pf / spd;
            vx_pf *= s;
            vy_pf *= s;
        }
    }

    b->vx = vx_pf * hz;
    b->vy = vy_pf * hz;

    /* PE: p += v_pf * frame_scale ≡ continuous p += v_cs * dt */
    b->x += b->vx * dt;
    b->y += b->vy * dt;

    /* PE bank accumulator: ±1/frame toward ±8 while turning, decay
     * back when straight (HandleShip; A5 banking). */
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

int nov_body_frame(const nov_body *b, int frames_per)
{
    float f;
    int frame;

    if (b == NULL || frames_per <= 0) {
        return 0;
    }
    f = b->heading_deg / 360.0f * (float)frames_per;
    frame = (int)(f + 0.5f);
    if (frame >= frames_per) {
        frame = 0;
    }
    if (frame < 0) {
        frame = 0;
    }
    return frame;
}
