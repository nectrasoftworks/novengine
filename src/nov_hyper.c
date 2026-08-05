#include "nov_hyper.h"

#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * Shortest angular MAGNITUDE between two headings, 0..180.
 *
 * This is the PE's helper. FUN_0046b210 takes whole degrees, absolutes
 * the difference and folds it twice:
 *
 *   d = abs(a - b);
 *   if ((a > 179) != (b > 179)) d = 360 - d;
 *   if (d > 180)                d = 360 - d;
 *
 * It never returns a sign — which is why the signed ang_diff below,
 * whose sign decides which way a ship turns, carries no anchor.
 *
 * PE: FUN_0046b210 [AngDiff] — match.
 */
static float pe_ang_diff(float a, float b)
{
    int ia = (int)a;
    int ib = (int)b;
    int d = ia - ib;

    if (d < 0) {
        d = -d;
    }
    if ((ia > 179) != (ib > 179)) {
        d = 360 - d;
    }
    if (d > 180) {
        d = 360 - d;
    }
    return (float)d;
}

/*
 * Signed shortest angular difference a - b, in (-180, 180].
 *
 * The SIGN is ours. The PE's AngDiff returns a magnitude, and the
 * turn-direction rule this drives has no counterpart in it — the
 * movement states pick their side from other state. Kept because our
 * hyperspace steering needs a direction; do not read the anchor above as
 * covering it.
 *
 * PE: none — the magnitude form is pe_ang_diff.
 */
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

/*
 * PE: none — the PE keeps headings in range by construction (its angles
 * come out of the 360-entry sin/cos tables built at FUN_00461830); this
 * engine works in floats and has to normalise.
 */
static float wrap360(float a)
{
    a = fmodf(a, 360.0f);
    if (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

/*
 * Step a point by amt along a heading. 0 degrees is up, clockwise
 * positive.
 *
 * PE: FUN_0043b4a0 [AddPolar] — match: x += sin(ang) * amt,
 * y -= cos(ang) * amt.
 */
static void add_polar(float ang, float amt, float *x, float *y)
{
    float r = ang * (float)(M_PI / 180.0);

    *x += sinf(r) * amt;
    *y -= cosf(r) * amt;
}

/*
 * PE: none — this engine keeps the jump in its own struct; the PE keeps
 * it in player-ship fields (+0x50 phase timer, +0x6a nav mode, +0x6c
 * hyperlink index) that are zeroed with the rest of the ship.
 */
void nov_hyper_init(nov_hyper *h)
{
    if (h == NULL) {
        return;
    }
    memset(h, 0, sizeof(*h));
    h->dest_id = -1;
}

/*
 * The ship class's jump-speed factor, which doubles as the warp-up
 * sound's playback rate.
 *
 * PE: 004c24c0, inside the ship loader FUN_004bd3c0 — match. The Bible
 * lists 75 / 125 / 150 %; the code really uses 0.7 / 1.3 / 1.6 scaled by
 * 1.3, so the stored factor is 0.91 / 1.3 / 1.69 / 2.08, with a negative
 * result forced to 0.5.
 */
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

/*
 * PE: FUN_0046d080 [HasFastJump] — match, shïp Flags2 0x0020 or any
 * owned outfit of ModType 37.
 */
int nov_hyper_has_fast_jump(nov_u16 ship_flags2, int has_fastjump_outfit)
{
    return ((ship_flags2 & NOV_SHIP_FLAG2_FAST_JUMP) != 0u) ||
           has_fastjump_outfit != 0;
}

/*
 * The no-jump zone test. Distance is measured to the system origin, not
 * to the individual stellars, even though the rule is phrased in terms
 * of them.
 *
 * PE: FUN_00465610 [JumpRadiusSq] with the gate loop at 0044c220 in
 * FUN_0044aa70 — match. Radius is 1000 px plus the sum of ModType 23
 * modifiers; hypergates and wormholes (spöb flags2 0x3000) do not count
 * as stellars, so a system holding nothing else can be left from
 * anywhere.
 */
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

/*
 * How long the departure lasts, in 60 Hz ticks: the warp-up sound's
 * length divided by the rate it is played at.
 *
 * Both cached lengths are 350; see nov_hyper.h for why the PE never
 * derives them from the sounds. The x2 selector still picks between two
 * table entries, as the PE does, but they hold the same number.
 *
 * PE: FUN_0046efb0 [WarpUpSoundTicks] with the watchdog at 0044c76f —
 * match.
 */
float nov_hyper_departure_ticks(float jump_speed, int x2)
{
    float len = x2 ? NOV_HYPER_SND_UP_X2_TICKS : NOV_HYPER_SND_UP_TICKS;

    if (jump_speed <= 0.0f) {
        return len;
    }
    return len / jump_speed;
}

/*
 * The per-frame position advance that produces the whole hyperspace
 * visual — there is no sprite stretching, only the player being moved
 * enormously while the camera follows.
 *
 * PE: 0044ccaf, inside FUN_0044aa70 — close. T = 100 * ticks * s / L
 * minus a lead-in of 35X/s, saturating at 50 px per 30 Hz frame. The PE
 * lets T go negative during the lead-in and skips the move; flooring it
 * at zero here is the same behaviour without the sign check at the call
 * site.
 */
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

/*
 * The departure gamma-flash level: the same T as nov_hyper_advance but
 * UNCLAMPED, put through the line T * 0.3 - 15. The PE computes this in
 * the jump block right after the lead-in subtraction and BEFORE the
 * 50-px saturation, so the level starts climbing exactly where the
 * visible stretch stops accelerating, and it skips the store entirely
 * while T <= 0 (the same branch that skips the position move).
 *
 * PE: 004505e0 (relocated chunk of FUN_0044aa70's jump block, reached
 * from the pref test at 0044cf3b; the store is 00450601 into
 * DAT_007354a0) — match. Constants: _DAT_00575628 = 0.3 and
 * _DAT_00575630 = 15.0, both doubles.
 */
int nov_hyper_flash_level(float ticks,
                          float jump_speed,
                          int x2,
                          float *out_level)
{
    float len = x2 ? NOV_HYPER_SND_UP_X2_TICKS : NOV_HYPER_SND_UP_TICKS;
    float t;

    if (out_level == NULL || len <= 0.0f) {
        return 0;
    }
    /* PE 0044ce86..0044cf15: T = 100 * ticks * s / L - 35 * X / s. */
    t = ticks * jump_speed / (len * 0.01f);
    if (jump_speed != 0.0f) {
        float x = x2 ? NOV_HYPER_ONSET_X2 : 1.0f;

        t -= (x * NOV_HYPER_ONSET) / jump_speed;
    }
    /* PE 0044cf2e: T <= 0 skips the move AND the flash store. */
    if (t <= 0.0f) {
        return 0;
    }
    *out_level = t * NOV_HYPER_FLASH_SCALE - NOV_HYPER_FLASH_BIAS;
    return 1;
}

/*
 * PE: 0044c4da, inside FUN_0044aa70 — match. Fast jumping skips the
 * brake phase outright, and a ship already under 2 px per frame on both
 * axes has nothing to brake off, so both go straight to phase 2.
 */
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

/*
 * PE: 0044c833, inside FUN_0044aa70 — close, the PE only ever resets the
 * phase timer to 0.0 out of its transient arrival value; there is no
 * player-facing way to abandon a jump once phase 2 has started.
 */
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

/*
 * One frame of a jump in progress: brake and align, then run the clock
 * and the position ramp until the departure is over.
 *
 * PE: FUN_0044aa70 [UpdatePlayer], 0044c4e9 … 0044d000 — close. Same two
 * phases, same 0.98 per-frame velocity decay while not fast-jumping,
 * a GetMaxSpeed magnitude cap (1x, afterburner off), same steer override
 * and the same
 * 10-degree test that picks the x2 warp-up sound. The PE finishes when
 * the 30-frame timer has run *and* the warp-up sound has stopped; with
 * no audio clock to consult this uses the PE's own watchdog
 * (L / jumpSpeed ticks) as the gate, which is the number the PE lands
 * on anyway.
 */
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
        if (pe_ang_diff(retro, body->heading_deg) < slack) {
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
    /*
     * The only clamp inside the hyper range (0044c4e9..0044d000) is on
     * the velocity MAGNITUDE (+0x48) against plain GetMaxSpeed with the
     * afterburner OFF — 1x, not 1.8x, and not per-axis. The 1.8x cap
     * belongs to the afterburner block outside the jump; capping the
     * axes at 1.8x let a jumping ship cover up to 80% more ground.
     */
    {
        float cap = max_speed * NOV_HYPER_VEL_CAP;
        float sp2 = body->vx * body->vx + body->vy * body->vy;

        if (cap > 0.0f && sp2 > cap * cap) {
            float sp = (float)sqrt((double)sp2);
            float k = cap / sp;

            body->vx *= k;
            body->vy *= k;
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
        if (pe_ang_diff(dest_head, body->heading_deg) <= slack) {
            t = nov_hyper_advance(h->ticks, jump_speed, h->x2);
            /* T is px per 30 Hz frame, applied to POSITION, not velocity. */
            add_polar(body->heading_deg, t * frames, &body->x, &body->y);
        }
    }
    /*
     * PE recomputes the x2 warp-up selector each frame: the longer sound
     * plays while the nose is still more than 10 degrees off target.
     */
    h->x2 = pe_ang_diff(dest_head, body->heading_deg) > 10.0f;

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

/*
 * PE: FUN_0043b670 [HeadingFromTo] — match, AngleOfNeg(a - b), i.e. the
 * heading that points from a toward b with 0 up and clockwise positive.
 * The trap is the negation: FUN_004619b0 returns the angle of the
 * negated vector.
 */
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

/*
 * Place the ship on arrival: 1350 px from the system centre, on the side
 * facing the system it came from, at full speed along its existing
 * heading.
 *
 * PE: 0044f486, inside FUN_0044aa70 — subset. The placement, the exact
 * 1350.0 px, the A + 180 direction, the untouched heading and the
 * velocity set to GetMaxSpeed are all the PE's. Not ported here: the
 * 100-unit fuel charge, the day advance and mission tick, the traffic
 * and escort respawn, the visited flags, and the multi-jump loop of
 * ModType 32.
 */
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
