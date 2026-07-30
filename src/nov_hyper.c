#include "nov_hyper.h"

#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Signed shortest angular difference a - b, in (-180, 180]. PE 0046b210. */
static float ang_diff(float a, float b)
{
    float d = fmodf(a - b, 360.0f);

    if (d > 180.0f) {
        d -= 360.0f;
    }
    if (d <= -180.0f) {
        d += 360.0f;
    }
    return d;
}

static float wrap360(float a)
{
    a = fmodf(a, 360.0f);
    if (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

/* PE AddPolar 0043b4a0: x += sin(ang) * amt, y -= cos(ang) * amt. */
static void add_polar(float ang, float amt, float *x, float *y)
{
    float r = ang * (float)(M_PI / 180.0);

    *x += sinf(r) * amt;
    *y -= cosf(r) * amt;
}

void nov_hyper_init(nov_hyper *h)
{
    if (h == NULL) {
        return;
    }
    memset(h, 0, sizeof(*h));
    h->dest_id = -1;
}

float nov_hyper_jump_speed(nov_u16 ship_flags)
{
    float v;

    /*
     * PE: pick a base from the flag bits, then scale by 1.3. The Bible
     * lists 75/125/150 %; the code really uses 70/130/160 %.
     */
    if ((ship_flags & NOV_SHIP_FLAG_JUMP_SLOW) != 0u) {
        v = 0.7f;
    } else if ((ship_flags & NOV_SHIP_FLAG_JUMP_SEMI) != 0u) {
        v = 1.3f;
    } else if ((ship_flags & NOV_SHIP_FLAG_JUMP_FAST) != 0u) {
        v = 1.6f;
    } else {
        v = 1.0f;
    }
    v *= 1.3f;
    if (v <= 0.0f) {
        v = 0.5f;
    }
    return v;
}

int nov_hyper_has_fast_jump(nov_u16 ship_flags2, int has_fastjump_outfit)
{
    return ((ship_flags2 & NOV_SHIP_FLAG2_FAST_JUMP) != 0u) ||
           has_fastjump_outfit != 0;
}

int nov_hyper_clear_of_center(float dx_from_center,
                              float dy_from_center,
                              float radius_bonus,
                              int has_normal_stellar)
{
    float r;
    float d2;

    /*
     * PE only enforces the no-jump zone when the system contains a stellar
     * that is not a hypergate or wormhole; a system of nothing but gates
     * can be jumped out of from anywhere.
     */
    if (!has_normal_stellar) {
        return 1;
    }
    r = NOV_HYPER_MIN_RADIUS + radius_bonus;
    if (r < 0.0f) {
        r = 0.0f;
    }
    d2 = dx_from_center * dx_from_center + dy_from_center * dy_from_center;
    return d2 > r * r;
}

float nov_hyper_departure_ticks(float jump_speed, int x2)
{
    float len = x2 ? NOV_HYPER_SND_UP_X2_TICKS : NOV_HYPER_SND_UP_TICKS;

    if (jump_speed <= 0.0f) {
        return len;
    }
    return len / jump_speed;
}

float nov_hyper_advance(float ticks, float jump_speed, int x2)
{
    float len = x2 ? NOV_HYPER_SND_UP_X2_TICKS : NOV_HYPER_SND_UP_TICKS;
    float t;

    if (len <= 0.0f) {
        return 0.0f;
    }
    /* PE: T = ticks * s / (L * 0.01), i.e. 100 * ticks * s / L. */
    t = ticks * jump_speed / (len * 0.01f);
    if (jump_speed != 0.0f) {
        float x = x2 ? NOV_HYPER_ONSET_X2 : 1.0f;

        t -= (x * NOV_HYPER_ONSET) / jump_speed;
    }
    if (t > NOV_HYPER_MAX_ADVANCE) {
        t = NOV_HYPER_MAX_ADVANCE;
    }
    /*
     * The PE lets T go negative early on; AddPolar would then nudge the
     * ship backwards. Floor it at zero so the ramp simply has not started.
     */
    if (t < 0.0f) {
        t = 0.0f;
    }
    return t;
}

void nov_hyper_begin(nov_hyper *h, nov_i16 dest_id, int has_fast, int moving)
{
    if (h == NULL) {
        return;
    }
    h->dest_id = dest_id;
    h->ticks = 0.0f;
    h->active = 1;
    h->x2 = 0;
    /*
     * PE 0044c4da: fast jumping skips the brake phase outright, and a ship
     * already below the 2 px/frame threshold has nothing to brake off.
     */
    h->phase = (has_fast || !moving) ? 2.0f : 1.0f;
}

void nov_hyper_cancel(nov_hyper *h)
{
    if (h == NULL) {
        return;
    }
    h->phase = 0.0f;
    h->ticks = 0.0f;
    h->active = 0;
    h->dest_id = -1;
}

nov_hyper_status nov_hyper_step(nov_hyper *h,
                                nov_body *body,
                                float dt,
                                float dest_head,
                                float jump_speed,
                                float max_speed,
                                float accel,
                                float turn_rate,
                                int has_fast)
{
    float damp;
    float frames;

    if (h == NULL || body == NULL || !h->active) {
        return NOV_HYPER_IDLE;
    }
    if (dt <= 0.0f) {
        return h->phase >= 2.0f ? NOV_HYPER_JUMPING : NOV_HYPER_ALIGNING;
    }
    /* PE counts +0x50 in frames; dt is 1.0 per frame at 30 Hz. */
    frames = dt * NOV_TICK_HZ;

    if (h->phase < 2.0f) {
        /*
         * Phase 1: turn retrograde and burn. PE holds +0x50 at exactly 1.0
         * throughout, so this phase has no timeout — it ends when the ship
         * is slow enough.
         */
        float retro = wrap360(
            nov_hyper_map_heading(body->vx, body->vy, 0.0f, 0.0f));
        /*
         * PE's GetTurnRate is degrees per 30 Hz FRAME, so the slack works
         * out at max(20, ~3) = 20 for a typical hull. turn_rate here is
         * continuous (deg/s), hence the conversion.
         */
        float slack = turn_rate / NOV_TICK_HZ + 1.0f;
        float diff;

        if (slack < NOV_HYPER_ALIGN_SLACK) {
            slack = NOV_HYPER_ALIGN_SLACK;
        }
        diff = ang_diff(retro, body->heading_deg);
        if (diff > turn_rate * dt) {
            body->heading_deg = wrap360(body->heading_deg + turn_rate * dt);
        } else if (diff < -turn_rate * dt) {
            body->heading_deg = wrap360(body->heading_deg - turn_rate * dt);
        } else {
            body->heading_deg = retro;
        }
        if (fabsf(ang_diff(retro, body->heading_deg)) < slack) {
            add_polar(body->heading_deg, accel * dt, &body->vx, &body->vy);
        }
        damp = powf(NOV_HYPER_ALIGN_DAMP, frames);
        body->vx *= damp;
        body->vy *= damp;

        /* PE threshold: rounded per-axis velocity below 2 px/frame. */
        if (fabsf(body->vx) / NOV_TICK_HZ < 2.0f &&
            fabsf(body->vy) / NOV_TICK_HZ < 2.0f) {
            h->phase = 2.0f;
            h->ticks = 0.0f;
        }
        return NOV_HYPER_ALIGNING;
    }

    /* Phase 2. */
    h->phase += frames;
    h->ticks += dt * 60.0f; /* the PE's TickCount runs at 60 Hz */

    if (!has_fast) {
        damp = powf(NOV_HYPER_JUMP_DAMP, frames);
        body->vx *= damp;
        body->vy *= damp;
    }
    {
        float cap = max_speed * NOV_HYPER_VEL_CAP;

        if (body->vx > cap) {
            body->vx = cap;
        }
        if (body->vx < -cap) {
            body->vx = -cap;
        }
        if (body->vy > cap) {
            body->vy = cap;
        }
        if (body->vy < -cap) {
            body->vy = -cap;
        }
    }

    /*
     * PE 0044eeb3 writes the steer target with the map heading to the
     * destination on every phase 2 frame, and the steer-override at
     * 00450086 turns the ship there at the full turn rate along the
     * shortest path, with a deadband of one frame's step and no snapping.
     * Player turn input is locked out for the whole jump (0044c92e).
     */
    {
        float step = turn_rate * dt;
        float diff = ang_diff(dest_head, body->heading_deg);

        if (fabsf(diff) > step) {
            body->heading_deg =
                wrap360(body->heading_deg + (diff > 0.0f ? step : -step));
        }
    }
    /*
     * The stretch only runs once the nose is within slack of that heading;
     * until then the ship coasts while the clock keeps running. The
     * 35 * X / jumpSpeed lead-in on the ramp is exactly the budget for
     * that turn.
     */
    {
        /* Again per-frame degrees, so this is max(30, ~3) = 30. */
        float slack = turn_rate / NOV_TICK_HZ;
        float t;

        if (slack < NOV_HYPER_JUMP_SLACK) {
            slack = NOV_HYPER_JUMP_SLACK;
        }
        if (fabsf(ang_diff(dest_head, body->heading_deg)) <= slack) {
            t = nov_hyper_advance(h->ticks, jump_speed, h->x2);
            /* T is px per 30 Hz frame, applied to POSITION, not velocity. */
            add_polar(body->heading_deg, t * frames, &body->x, &body->y);
        }
    }
    /*
     * PE recomputes the x2 warp-up selector each frame: the longer sound
     * plays while the nose is still more than 10 degrees off target.
     */
    h->x2 = fabsf(ang_diff(dest_head, body->heading_deg)) > 10.0f;

    /*
     * PE completes on the timer reaching 30 frames AND the warp-up sound
     * finishing; the watchdog forces it at L / jumpSpeed ticks. With no
     * audio clock to consult we use the watchdog as the gate, which is the
     * same number the PE lands on.
     */
    if (h->phase - 2.0f >= NOV_HYPER_TIMER_DONE &&
        h->ticks >= nov_hyper_departure_ticks(jump_speed, h->x2)) {
        return NOV_HYPER_ARRIVED;
    }
    return NOV_HYPER_JUMPING;
}

float nov_hyper_map_heading(float ax, float ay, float bx, float by)
{
    /*
     * PE HeadingFromTo 0043b670 = AngleOfNeg(a - b): the heading that points
     * from a toward b, with 0 = up and clockwise positive.
     */
    float dx = bx - ax;
    float dy = by - ay;

    if (dx == 0.0f && dy == 0.0f) {
        return 0.0f;
    }
    return wrap360(atan2f(dx, -dy) * (float)(180.0 / M_PI));
}

void nov_hyper_arrive(nov_body *body,
                      float from_gx,
                      float from_gy,
                      float to_gx,
                      float to_gy,
                      float max_speed,
                      float origin_x,
                      float origin_y)
{
    float a;
    float head;
    float x = 0.0f;
    float y = 0.0f;

    if (body == NULL) {
        return;
    }
    a = nov_hyper_map_heading(from_gx, from_gy, to_gx, to_gy);
    head = wrap360(a + 180.0f);
    add_polar(head, NOV_HYPER_ARRIVE_DIST, &x, &y);
    body->x = origin_x + x;
    body->y = origin_y + y;
    /*
     * PE leaves the heading alone — it is already within 30 degrees of A,
     * so the player arrives pointing into the system — and sets the speed
     * to exactly max along it.
     */
    body->vx = 0.0f;
    body->vy = 0.0f;
    add_polar(body->heading_deg, max_speed, &body->vx, &body->vy);
}
