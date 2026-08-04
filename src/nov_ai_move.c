#include "nov_ai_move.h"

#include <math.h>
#include "nov_rnd.h"

#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * PE: FUN_004254b0 — subset, the movement-state fields of PE's ship-slot
 * init (+0xc8ca and the timers it clears alongside).
 */
void nov_ai_move_init(nov_ai_move *m)
{
    if (m == NULL) {
        return;
    }
    m->state = NOV_MS_LOJACK;
    m->veer_heading = 0.0f;
    m->ab_roll = 0.0f;
    m->board_timer = -1.0f;
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
}

/*
 * PE: FUN_0043b670 [HeadingFromTo] — match.
 */
float nov_ai_angle_to(float fx, float fy, float tx, float ty)
{
    /* 0 = up (−Y), clockwise positive. */
    float a = atan2f(tx - fx, -(ty - fy)) * (float)(180.0 / M_PI);
    if (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

/*
 * PE: none — arithmetic helper.
 */
float nov_ai_angdiff(float a, float b)
{
    float d = a - b;
    while (d > 180.0f) {
        d -= 360.0f;
    }
    while (d <= -180.0f) {
        d += 360.0f;
    }
    return d;
}

/*
 * PE: FUN_00408150 — subset, the turn-toward-desired-heading and
 * within-turn-plus-slack test every movement state shares.
 */
int nov_ai_face(nov_body *b, float want, float turn_dps, float dt,
                float slack_deg)
{
    float err;
    float turn_pf;
    (void)dt;
    if (b == NULL) {
        return 0;
    }
    err = nov_ai_angdiff(want, b->heading_deg);
    b->turn = err > 0.0f ? 1 : (err < 0.0f ? -1 : 0);
    /* PE compares against the per-frame turn step + the state slack. */
    turn_pf = turn_dps / 30.0f;
    if (fabsf(err) < turn_pf + slack_deg) {
        b->turn = fabsf(err) < 0.5f ? 0 : b->turn;
        return 1;
    }
    return 0;
}

/*
 * PE: FUN_00405590 — subset, FlyStel's arrival radius
 * (9 − min(turn per frame, 8)) × 8 + 32.
 */
float nov_ai_arrival_radius(float turn_dps)
{
    float turn_pf = turn_dps / 30.0f;
    if (turn_pf > 8.0f) {
        turn_pf = 8.0f;
    }
    return (9.0f - turn_pf) * 8.0f + 32.0f;
}

/*
 * damp^(dt×30): PE applies its damps once per 30 Hz frame.
 *
 * PE: none — the conversion exists because our step is variable-rate.
 */
static float damp_dt(float damp_per_frame, float dt)
{
    return powf(damp_per_frame, dt * 30.0f);
}

/*
 * PE: none — local default around nov_ship_motion_params (PE GetTurnRate
 * 00463e70).
 */
static void motion_params(const nov_ship_class *cls,
                          float *out_turn_dps)
{
    float turn = 60.0f;
    if (cls != NULL && cls->turn > 0) {
        /* Bible turn: 30 = 100°/s (nov_ship_motion_params convention). */
        nov_ship_motion_params(cls, NULL, NULL, &turn);
    }
    if (out_turn_dps != NULL) {
        *out_turn_dps = turn;
    }
}

/*
 * PE: FUN_00408150 — subset, states 6 T+F, 7 Missle, 16 VeerOff and
 * 17 AfterBurn; the firing those states drive stays with the caller —
 * in the PE that is the FUN_0040ce00 / FUN_0040d470 pair, the two
 * attack-move entries that lead-aim (FUN_0043b740, 15-degree slack)
 * and pull the trigger.
 */
void nov_ai_move_attack(nov_ai_move *m,
                        nov_body *b,
                        const nov_ship_class *cls,
                        float tx,
                        float ty,
                        float tvx,
                        float tvy,
                        float t_heading_deg,
                        float shot_speed,
                        int guided,
                        int has_afterburner,
                        int ship_index,
                        float dt)
{
    float turn_dps;
    float adx;
    float ady;
    float want;
    if (m == NULL || b == NULL) {
        return;
    }
    motion_params(cls, &turn_dps);
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    adx = fabsf(tx - b->x);
    ady = fabsf(ty - b->y);

    if (m->state != NOV_MS_TNF && m->state != NOV_MS_VEEROFF &&
        m->state != NOV_MS_AFTERBURN) {
        m->state = NOV_MS_TNF;
    }

    if (m->state == NOV_MS_VEEROFF) {
        /* State 16: hold the veer heading at ×1.5 thrust until aligned
         * within turn×3 (then back to T+F); keep firing range logic to
         * the caller. */
        (void)nov_ai_face(b, m->veer_heading, turn_dps, dt, 0.0f);
        m->thrust_mult = NOV_AIM_VEER_THRUST;
        if (fabsf(nov_ai_angdiff(b->heading_deg, m->veer_heading)) <
            (turn_dps / 30.0f) * 3.0f) {
            m->state = NOV_MS_TNF;
        }
        return;
    }

    if (m->state == NOV_MS_AFTERBURN) {
        /* State 17: ×2.75 thrust toward the target at ×1.8 speed cap;
         * drop back to T+F inside 165 px per axis, else 1 %/frame. */
        want = nov_ai_angle_to(b->x, b->y, tx, ty);
        (void)nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_FLYHYPD);
        m->thrust_mult = NOV_AIM_AB_THRUST;
        m->speed_mult = NOV_AIM_AB_SPEED;
        if (adx < NOV_AIM_VEER_DIST && ady < NOV_AIM_VEER_DIST) {
            m->state = NOV_MS_TNF;
        } else {
            m->ab_roll += dt * 30.0f;
            while (m->ab_roll >= 1.0f) {
                m->ab_roll -= 1.0f;
                if (nov_rnd(100) == 0) {
                    m->state = NOV_MS_TNF;
                }
            }
        }
        return;
    }

    /* State 6 T+F: lead-aim (PE FUN_0043b740 when a weapon is armed). */
    if (shot_speed > 1.0f) {
        float dist = sqrtf((tx - b->x) * (tx - b->x) +
                           (ty - b->y) * (ty - b->y));
        float t = dist / shot_speed;
        want = nov_ai_angle_to(b->x, b->y, tx + tvx * t, ty + tvy * t);
    } else {
        want = nov_ai_angle_to(b->x, b->y, tx, ty);
    }
    if (guided) {
        /*
         * PE Missle state (7): a stand-off missile boat faces the
         * target and thrusts inside turn×4 (_DAT_00575150) instead of
         * the T+F turn+15° window.
         */
        float turn_pf = turn_dps / 30.0f;
        float err = fabsf(nov_ai_angdiff(want, b->heading_deg));
        (void)nov_ai_face(b, want, turn_dps, dt, 0.0f);
        m->state = NOV_MS_MISSLE;
        if (err < turn_pf * 4.0f) {
            m->thrust_mult = 1.0f;
        }
    } else if (nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_ATTACK)) {
        m->thrust_mult = 1.0f;
    }

    /* Veer-off: close per-axis + head-on pass + light hull → break away
     * at heading ±135° by ship-index parity (PE 00408150). */
    if (adx < NOV_AIM_VEER_NEAR && ady < NOV_AIM_VEER_NEAR &&
        (cls == NULL || cls->mass < 200) && nov_rnd(2) == 0) {
        float to_t = nov_ai_angle_to(b->x, b->y, tx, ty);
        float head_err = fabsf(nov_ai_angdiff(b->heading_deg, to_t));
        float recip = to_t + 180.0f;
        float t_err;
        if (recip >= 360.0f) {
            recip -= 360.0f;
        }
        t_err = fabsf(nov_ai_angdiff(t_heading_deg, recip));
        if (head_err < NOV_AIM_HEADON_DEG && t_err < NOV_AIM_HEADON_DEG) {
            m->state = NOV_MS_VEEROFF;
            /*
             * The PE veers +135 when (index & 1) == 0, not on odd — the
             * side was inverted here.
             */
            m->veer_heading =
                b->heading_deg + ((ship_index & 1) == 0 ? NOV_AIM_VEER_ANGLE
                                                        : -NOV_AIM_VEER_ANGLE);
            while (m->veer_heading < 0.0f) {
                m->veer_heading += 360.0f;
            }
            while (m->veer_heading >= 360.0f) {
                m->veer_heading -= 360.0f;
            }
            return;
        }
    }

    /* AfterBurn entry: beyond 82 px per axis, roughly aligned. */
    if (has_afterburner && adx > NOV_AIM_AB_MIN_DIST &&
        ady > NOV_AIM_AB_MIN_DIST &&
        fabsf(nov_ai_angdiff(b->heading_deg, want)) < NOV_AIM_HEADON_DEG) {
        m->state = NOV_MS_AFTERBURN;
        m->ab_roll = 0.0f;
    }
}

/*
 * PE: FUN_00408150 — subset, state 5 RunAwy and its escape into 17
 * AfterBurn.
 */
void nov_ai_move_flee(nov_ai_move *m,
                      nov_body *b,
                      const nov_ship_class *cls,
                      float ax,
                      float ay,
                      int has_afterburner,
                      float dt)
{
    float turn_dps;
    float want;
    float adx;
    float ady;
    if (m == NULL || b == NULL) {
        return;
    }
    motion_params(cls, &turn_dps);
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    /* PE state 5: desired heading = bearing attacker → self. */
    want = nov_ai_angle_to(ax, ay, b->x, b->y);
    if (nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_RUNAWY)) {
        m->thrust_mult = 1.0f;
    }
    m->state = NOV_MS_RUNAWY;
    adx = fabsf(b->x - ax);
    ady = fabsf(b->y - ay);
    if (has_afterburner &&
        (adx < NOV_AIM_VEER_DIST || ady < NOV_AIM_VEER_DIST)) {
        /* PE burns away when the attacker is close: ×2.75 / cap ×1.8. */
        m->state = NOV_MS_AFTERBURN;
        m->thrust_mult = NOV_AIM_AB_THRUST;
        m->speed_mult = NOV_AIM_AB_SPEED;
    }
}

/*
 * PE: FUN_00408150 — subset, state 15 Board; the ×0.333 approach cap is
 * GetMaxSpeed's linked-target term (004642e0, audit A1).
 */
int nov_ai_move_board(nov_ai_move *m,
                      nov_body *b,
                      const nov_ship_class *cls,
                      const nov_body *victim,
                      float dt)
{
    float turn_dps;
    float rvx;
    float rvy;
    float adx;
    float ady;
    if (m == NULL || b == NULL || victim == NULL) {
        return 0;
    }
    motion_params(cls, &turn_dps);
    m->state = NOV_MS_BOARD;
    m->thrust_mult = 0.0f;
    /*
     * PE GetMaxSpeed: a ship with a linked board target (+0xc8dc set)
     * caps at ×0.333 (_DAT_00575788) — the careful approach speed.
     */
    m->speed_mult = 0.333f;
    rvx = b->vx - victim->vx;
    rvy = b->vy - victim->vy;

    if (fabsf(rvx) >= NOV_AIM_MATCH_V || fabsf(rvy) >= NOV_AIM_MATCH_V) {
        /* Phase 1: retro-burn against the relative velocity. */
        float retro = nov_ai_angle_to(0.0f, 0.0f, -rvx, -rvy);
        if (nov_ai_face(b, retro, turn_dps, dt, NOV_AIM_SLACK_KILLSPD)) {
            m->thrust_mult = 1.0f;
        }
        /* The PE damps when EITHER axis is within 1.75 px/frame (OR),
         * not both — we required both, so a match on one axis alone
         * never engaged the damp. */
        if (fabsf(rvx) <= NOV_AIM_RETRO_FULL_V ||
            fabsf(rvy) <= NOV_AIM_RETRO_FULL_V) {
            float d = damp_dt(NOV_AIM_STOP_DAMP, dt);
            b->vx = victim->vx + rvx * d;
            b->vy = victim->vy + rvy * d;
        }
        return 0;
    }

    /* Phase 2: velocity matched — copy heading/velocity, creep on top. */
    b->heading_deg = victim->heading_deg;
    b->vx = victim->vx;
    b->vy = victim->vy;
    b->turn = 0;
    adx = fabsf(b->x - victim->x);
    ady = fabsf(b->y - victim->y);
    if (adx > NOV_AIM_BOARD_SNAP || ady > NOV_AIM_BOARD_SNAP) {
        /* PE nudges the position onto the victim (3 px per frame). */
        float dist = sqrtf((victim->x - b->x) * (victim->x - b->x) +
                           (victim->y - b->y) * (victim->y - b->y));
        float step = NOV_AIM_BOARD_SNAP * dt * 30.0f;
        if (step > dist) {
            step = dist;
        }
        if (dist > 0.01f) {
            b->x += (victim->x - b->x) / dist * step;
            b->y += (victim->y - b->y) / dist * step;
        }
        return 0;
    }

    /* Phase 3: hold random(80)+100 frames (PE FUN_004683b0(0x50)+100). */
    if (m->board_timer < 0.0f) {
        m->board_timer = (float)(nov_rnd(80) + 100) / 30.0f;
        return 0;
    }
    m->board_timer -= dt;
    if (m->board_timer > 0.0f) {
        return 0;
    }
    m->board_timer = -1.0f;
    m->state = NOV_MS_LOJACK;
    return 1;
}

/*
 * PE: FUN_00408150 — subset, states 2 FlyStel and 1 KillSpd; the docking
 * that follows belongs to the mapper 00405590.
 */
int nov_ai_move_goto(nov_ai_move *m,
                     nov_body *b,
                     const nov_ship_class *cls,
                     float sx,
                     float sy,
                     float dt)
{
    float turn_dps;
    float adx;
    float ady;
    float radius;
    if (m == NULL || b == NULL) {
        return 0;
    }
    motion_params(cls, &turn_dps);
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    adx = fabsf(sx - b->x);
    ady = fabsf(sy - b->y);
    radius = nov_ai_arrival_radius(turn_dps);

    if (adx > radius || ady > radius) {
        /* State 2 FlyStel: aim, thrust when aligned within turn+5°;
         * inside the 500 px zone the speed target drops to ×0.25. */
        float want = nov_ai_angle_to(b->x, b->y, sx, sy);
        m->state = NOV_MS_FLYSTEL;
        if (nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_FLYSTEL)) {
            m->thrust_mult = 1.0f;
            if (adx < NOV_AIM_SLOW_ZONE && ady < NOV_AIM_SLOW_ZONE) {
                m->speed_mult = NOV_AIM_SLOW_SPEED;
            }
        }
        return 0;
    }

    /* Arrival: KillSpd braking — damp 0.98/frame, retro-face, done when
     * each axis is under 0.35 px/frame (mapper 00405590 + state 1).
     * The PE tests velocity PER AXIS, not the magnitude, at both the
     * entry gate and the full-vs-half burn split — a ship at (0.3, 0.3)
     * is already stopped there and still braking under a magnitude test. */
    m->state = NOV_MS_KILLSPD;
    {
        float d = damp_dt(NOV_AIM_BRAKE_DAMP, dt);
        int moving;
        b->vx *= d;
        b->vy *= d;
        moving = fabsf(b->vx) >= NOV_AIM_STOP_V ||
                 fabsf(b->vy) >= NOV_AIM_STOP_V;
        if (moving) {
            int fast = fabsf(b->vx) >= NOV_AIM_RETRO_FULL_V ||
                       fabsf(b->vy) >= NOV_AIM_RETRO_FULL_V;
            /* Retro-burn: face against velocity, thrust when aligned. */
            float retro = nov_ai_angle_to(0.0f, 0.0f, -b->vx, -b->vy);
            if (nov_ai_face(b, retro, turn_dps, dt, NOV_AIM_SLACK_KILLSPD)) {
                if (fast) {
                    m->thrust_mult = 1.0f;
                } else {
                    float kd = damp_dt(NOV_AIM_KILL_DAMP, dt);
                    m->thrust_mult = 0.5f; /* _DAT_00575038 half burn */
                    b->vx *= kd;
                    b->vy *= kd;
                }
            }
            return 0;
        }
        b->vx *= damp_dt(NOV_AIM_STOP_DAMP, dt);
        b->vy *= damp_dt(NOV_AIM_STOP_DAMP, dt);
        m->state = NOV_MS_LOJACK;
        return 1;
    }
}

/*
 * PE: FUN_00408150 — subset, state 9 Chase.
 */
void nov_ai_move_chase(nov_ai_move *m,
                       nov_body *b,
                       const nov_ship_class *cls,
                       float tx,
                       float ty,
                       float dt)
{
    float turn_dps;
    float want;
    if (m == NULL || b == NULL) {
        return;
    }
    motion_params(cls, &turn_dps);
    m->state = NOV_MS_CHASE;
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    want = nov_ai_angle_to(b->x, b->y, tx, ty);
    if (fabsf(tx - b->x) <= NOV_AIM_CHASE_DIRECT &&
        fabsf(ty - b->y) <= NOV_AIM_CHASE_DIRECT) {
        /*
         * Close in: PE compares its velocity heading with the bearing
         * to the target and, past 15°, steers along
         * (max_speed along bearing − own velocity) to kill the drift.
         */
        float vh = nov_ai_angle_to(0.0f, 0.0f, b->vx, b->vy);
        if (fabsf(nov_ai_angdiff(vh, want)) > NOV_AIM_CHASE_VEL_DEG) {
            float max_speed = 0.0f;
            float rad;
            float dx;
            float dy;
            nov_ship_motion_params(cls, &max_speed, NULL, NULL);
            rad = want * (float)(M_PI / 180.0);
            dx = sinf(rad) * max_speed - b->vx;
            dy = -cosf(rad) * max_speed - b->vy;
            if (fabsf(dx) > NOV_AIM_STOP_V || fabsf(dy) > NOV_AIM_STOP_V) {
                want = nov_ai_angle_to(0.0f, 0.0f, dx, dy);
            }
        }
    }
    if (nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_KILLSPD)) {
        m->thrust_mult = 1.0f;
    }
}

/*
 * PE: FUN_00408150 — subset, state 18 ChaseSwarm. The PE steers at the
 * leader position PLUS 15 x own max speed along the leader's heading — a
 * fifteen-frame lead so the swarm closes up while the leader moves. We
 * steer at the flat leader position, which needs the leader heading and
 * max speed the caller does not yet pass; recorded for its adopter.
 */
void nov_ai_move_chase_swarm(nov_ai_move *m,
                             nov_body *b,
                             const nov_ship_class *cls,
                             float lx,
                             float ly,
                             float dt)
{
    float turn_dps;
    float want;
    if (m == NULL || b == NULL) {
        return;
    }
    motion_params(cls, &turn_dps);
    m->state = NOV_MS_CHASESWARM;
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    want = nov_ai_angle_to(b->x, b->y, lx, ly);
    if (nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_RUNAWY)) {
        m->thrust_mult = 1.0f;
    }
}

/*
 * PE: FUN_00408150 — subset, state 21 Scoop's steering and brake; the
 * pickup itself is picked by the caller.
 */
void nov_ai_move_scoop(nov_ai_move *m,
                       nov_body *b,
                       const nov_ship_class *cls,
                       float px,
                       float py,
                       float dt)
{
    float turn_dps;
    float want;
    if (m == NULL || b == NULL) {
        return;
    }
    motion_params(cls, &turn_dps);
    m->state = NOV_MS_SCOOP;
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    want = nov_ai_angle_to(b->x, b->y, px, py);
    if (nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_ATTACK)) {
        m->thrust_mult = 1.0f;
        return;
    }
    /*
     * PE brakes while it turns: each velocity axis is pulled toward
     * zero by accel × 1.75 (_DAT_00575118) per frame, clamping at 0
     * rather than overshooting into reverse.
     */
    {
        float accel = 0.0f;
        float step;
        nov_ship_motion_params(cls, NULL, &accel, NULL);
        step = accel * 1.75f * dt;
        if (b->vx > step) {
            b->vx -= step;
        } else if (b->vx > -step) {
            b->vx = 0.0f;
        } else {
            b->vx += step;
        }
        if (b->vy > step) {
            b->vy -= step;
        } else if (b->vy > -step) {
            b->vy = 0.0f;
        } else {
            b->vy += step;
        }
    }
}

/*
 * PE: FUN_00408150 — subset, state 22 AttkStel's steering; the shot it
 * takes (FUN_0040d910) is the caller's to fire.
 */
int nov_ai_move_attack_stellar(nov_ai_move *m,
                               nov_body *b,
                               const nov_ship_class *cls,
                               float sx,
                               float sy,
                               float dt)
{
    float turn_dps;
    float want;
    if (m == NULL || b == NULL) {
        return 0;
    }
    motion_params(cls, &turn_dps);
    m->state = NOV_MS_ATTKSTEL;
    m->thrust_mult = 0.0f;
    m->speed_mult = 1.0f;
    want = nov_ai_angle_to(b->x, b->y, sx, sy);
    /* PE fires (FUN_0040d910) once inside turn + 15°. */
    return nov_ai_face(b, want, turn_dps, dt, NOV_AIM_SLACK_ATTACK) ? 1 : 0;
}

/*
 * PE: none — predicate over our state field; PE sets state 23 EnterHG in
 * the mapper FUN_00405590 and reads it there.
 */
int nov_ai_move_at_hypergate(const nov_ai_move *m)
{
    return m != NULL && m->state == NOV_MS_ENTERHG;
}
