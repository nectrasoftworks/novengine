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

void nov_body_step(nov_body *b, const nov_ship_class *cls, float dt)
{
    float max_speed;
    float accel;
    float turn_rate;
    float rad;
    float spd;
    float ax;
    float ay;
    int turn_cmd;
    int thrust_cmd;
    int reverse_mode;

    if (b == NULL || dt <= 0.0f) {
        return;
    }

    nov_ship_motion_params(cls, &max_speed, &accel, &turn_rate);

    turn_cmd = b->turn;
    thrust_cmd = b->thrust;
    reverse_mode = 0;

    /*
     * Reverse (thrust < 0): come about toward anti-velocity, then burn
     * forward to kill speed. No backward thrusters.
     */
    if (thrust_cmd < 0) {
        reverse_mode = 1;
        thrust_cmd = 0;
        spd = sqrtf(b->vx * b->vx + b->vy * b->vy);

        if (spd > NOV_REVERSE_STOP_SPEED) {
            float target = nov_norm_deg(nov_vel_heading_deg(b->vx, b->vy) + 180.0f);
            float err = nov_angle_delta(b->heading_deg, target);

            /* Auto-turn overrides manual while reversing. */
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
            /* Nearly stopped — hold; don't keep spinning. */
            turn_cmd = 0;
            thrust_cmd = 0;
        }
    } else if (thrust_cmd > 0) {
        thrust_cmd = 1;
    } else {
        thrust_cmd = 0;
    }

    (void)reverse_mode;

    /* Turn: +1 = clockwise (matches increasing EV sprite frame). */
    if (turn_cmd != 0) {
        float step = (float)turn_cmd * turn_rate * dt;
        /* In reverse mode, don't overshoot the anti-velocity heading. */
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
     * Heading 0° = nose up (-Y in screen space).
     * Clockwise positive → screen x = sin(h), y = -cos(h).
     */
    rad = b->heading_deg * (float)(M_PI / 180.0);
    ax = sinf(rad);
    ay = -cosf(rad);

    if (thrust_cmd != 0) {
        float a = accel * (float)thrust_cmd;
        b->vx += ax * a * dt;
        b->vy += ay * a * dt;
    }

    /* Clamp speed. */
    spd = sqrtf(b->vx * b->vx + b->vy * b->vy);
    if (spd > max_speed && spd > 0.0f) {
        float s = max_speed / spd;
        b->vx *= s;
        b->vy *= s;
    }

    b->x += b->vx * dt;
    b->y += b->vy * dt;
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
