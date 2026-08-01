#ifndef NOV_AI_MOVE_H
#define NOV_AI_MOVE_H

#include "nov_phys.h"
#include "nov_ship.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * PE movement-state steering — clean-room port of the state executor
 * FUN_00408150 (+ the order→state mapper FUN_00405590 arrival rules).
 * docs/re/ai-and-npcs.md "Movement layer".
 *
 * PE model: the AI writes a desired heading (ship+0x68); the ship turns
 * toward it at its turn rate and thrusts only when the heading error is
 * inside a per-state slack. Damps and multipliers below are PE constants
 * (per 30 Hz frame; the engine converts by dt).
 */

/* Movement states (ship+0xc8ca; name table 0x0056b0a0). */
typedef enum nov_ai_mstate {
    NOV_MS_LOJACK = 0,
    NOV_MS_KILLSPD = 1,
    NOV_MS_FLYSTEL = 2,
    NOV_MS_FLYHYPD = 3,
    NOV_MS_HYPJMP = 4,
    NOV_MS_RUNAWY = 5,
    NOV_MS_TNF = 6, /* "T+F": turn and fire — the attack approach */
    NOV_MS_MISSLE = 7,
    NOV_MS_DOCK = 8,
    NOV_MS_CHASE = 9,
    NOV_MS_FORMFLY = 12,
    NOV_MS_JMPPAR = 13,
    NOV_MS_BOARD = 15,
    NOV_MS_VEEROFF = 16,
    NOV_MS_AFTERBURN = 17,
    NOV_MS_CHASESWARM = 18,
    NOV_MS_SCOOP = 21,
    NOV_MS_ATTKSTEL = 22,
    NOV_MS_ENTERHG = 23
} nov_ai_mstate;

/* Heading slacks in degrees added to the per-frame turn rate. */
#define NOV_AIM_SLACK_KILLSPD 1.0f  /* _DAT_00575018 */
#define NOV_AIM_SLACK_FLYSTEL 5.0f  /* _DAT_00575100 */
#define NOV_AIM_SLACK_FLYHYPD 3.0f  /* _DAT_00575120 */
#define NOV_AIM_SLACK_RUNAWY 20.0f  /* _DAT_00575110 */
#define NOV_AIM_SLACK_ATTACK 15.0f  /* _DAT_005750d4 */

/* Velocity thresholds, PE px/frame → engine px/sec (×30). */
#define NOV_AIM_STOP_V (0.35f * 30.0f)   /* _DAT_00575080 */
#define NOV_AIM_RETRO_FULL_V (1.75f * 30.0f) /* _DAT_00575118 */

/* Per-frame damps (applied as pow(d, dt×30)). */
#define NOV_AIM_BRAKE_DAMP 0.98f /* _DAT_00575088 — FlyStel arrival */
#define NOV_AIM_KILL_DAMP 0.94f  /* _DAT_005750f8 — KillSpd half-burn */
#define NOV_AIM_STOP_DAMP 0.95f  /* _DAT_005750f0 — final stop */

/* Attack geometry (per-axis distances, px). */
#define NOV_AIM_VEER_DIST 165.0f     /* _DAT_005750b0 */
#define NOV_AIM_VEER_NEAR 123.0f     /* _DAT_00575124 */
#define NOV_AIM_VEER_ANGLE 135.0f    /* _DAT_00575138 */
#define NOV_AIM_VEER_THRUST 1.5f     /* _DAT_00575130 */
#define NOV_AIM_HEADON_DEG 31.0f     /* 0x1f checks */
#define NOV_AIM_AB_MIN_DIST 82.0f    /* _DAT_00575128 */
#define NOV_AIM_AB_THRUST 2.75f      /* _DAT_00575140 */
#define NOV_AIM_AB_SPEED 1.8f        /* _DAT_00575148 */
#define NOV_AIM_SLOW_ZONE 500.0f     /* _DAT_00575104 — FlyStel approach */
#define NOV_AIM_SLOW_SPEED 0.25f     /* _DAT_00575108 */

/*
 * Chase (state 9): beyond 200 px per axis (_DAT_00575160) steer
 * straight at the target; closer in, PE matches velocity — it builds
 * the max-speed vector along the target bearing, subtracts its own
 * velocity and steers along that difference, but only once the two
 * headings differ by more than 15°.
 */
#define NOV_AIM_CHASE_DIRECT 200.0f
#define NOV_AIM_CHASE_VEL_DEG 15.0f

/* Board approach: relative-velocity match threshold (px/s). */
#define NOV_AIM_MATCH_V (0.525f * 30.0f) /* _DAT_00575158 */
/* On-top position tolerance for boarding (px). */
#define NOV_AIM_BOARD_SNAP 3.0f /* _DAT_00575120 */

typedef struct nov_ai_move {
    int   state;        /* nov_ai_mstate (ship+0xc8ca) */
    float veer_heading; /* ship+0x8e */
    float ab_roll;      /* frame accumulator for the 1 % AB drop roll */
    float board_timer;  /* ship+0x4c while boarding (seconds) */
    /* Per-frame outputs for nov_body_step_boost2. */
    float thrust_mult;  /* accel scale; 0 = coast */
    float speed_mult;   /* thrust speed-target scale */
} nov_ai_move;

/*
 * PE: FUN_004254b0 — subset, the movement-state fields of the ship-slot
 * init.
 */
void nov_ai_move_init(nov_ai_move *m);

/*
 * Bearing (degrees, 0 = up, clockwise) from (fx,fy) to (tx,ty).
 *
 * PE: FUN_0043b670 [HeadingFromTo] — match.
 */
float nov_ai_angle_to(float fx, float fy, float tx, float ty);
/*
 * Signed shortest angular difference a − b in (−180, 180].
 *
 * PE: none — arithmetic helper.
 */
float nov_ai_angdiff(float a, float b);

/*
 * Turn toward `want`; returns 1 when the heading error is within the
 * per-frame turn rate + slack (PE alignment test for thrusting).
 *
 * PE: FUN_00408150 — subset, the alignment test every state shares.
 */
int nov_ai_face(nov_body *b, float want, float turn_dps, float dt,
                float slack_deg);

/*
 * FlyStel arrival radius from the per-frame turn rate:
 * (9 − min(turn_pf, 8)) × 8 + 32  (mapper 00405590; _DAT_00575068/70/78).
 *
 * PE: FUN_00405590 — subset, FlyStel's arrival radius.
 */
float nov_ai_arrival_radius(float turn_dps);

/*
 * T+F attack steering with VeerOff and AfterBurn (states 6/16/17).
 * (tvx,tvy) is the target velocity for lead aiming; shot_speed the
 * primary weapon's shot speed in px/s (0 = aim direct).
 * has_afterburner mirrors PE ship+0xbd. ship_index picks the veer side.
 *
 * PE: FUN_00408150 — subset, states 6, 7, 16 and 17.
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
                        float dt);

/*
 * RunAwy (state 5): flee from (ax,ay); afterburner within 165 px.
 *
 * PE: FUN_00408150 — subset, states 5 and 17.
 */
void nov_ai_move_flee(nov_ai_move *m,
                      nov_body *b,
                      const nov_ship_class *cls,
                      float ax,
                      float ay,
                      int has_afterburner,
                      float dt);

/*
 * FlyStel + arrival braking (states 2/1): fly to (sx,sy), slow inside
 * the 500 px zone, brake inside the arrival radius. Returns 1 when
 * stopped on the stellar (PE would dock and roll the dwell timer).
 *
 * PE: FUN_00408150 — subset, states 2 and 1.
 */
int nov_ai_move_goto(nov_ai_move *m,
                     nov_body *b,
                     const nov_ship_class *cls,
                     float sx,
                     float sy,
                     float dt);

/*
 * Chase (state 9): pursue (tx,ty). Beyond 200 px per axis this is a
 * straight pursuit; closer in it becomes a velocity-matched intercept
 * (see NOV_AIM_CHASE_* above). Thrust slack is turn + 1°.
 *
 * PE: FUN_00408150 — subset, state 9.
 */
void nov_ai_move_chase(nov_ai_move *m,
                       nov_body *b,
                       const nov_ship_class *cls,
                       float tx,
                       float ty,
                       float dt);

/*
 * ChaseSwarm (state 18): hold formation on a swarm leader — steer at
 * it and thrust when aligned within turn + 20°, the same slack PE uses
 * for RunAwy.
 *
 * PE: FUN_00408150 — subset, state 18.
 */
void nov_ai_move_chase_swarm(nov_ai_move *m,
                             nov_body *b,
                             const nov_ship_class *cls,
                             float lx,
                             float ly,
                             float dt);

/*
 * Scoop (state 21): fly to a floating pickup. PE picks the NEAREST
 * live entry in the pickup table, steers at it with the attack slack
 * (turn + 15°) and burns when aligned; when it is not aligned it
 * BRAKES component-wise by accel × 1.75 per frame, bleeding each
 * velocity axis toward zero so it can line up.
 *
 * PE: FUN_00408150 — subset, state 21.
 */
void nov_ai_move_scoop(nov_ai_move *m,
                       nov_body *b,
                       const nov_ship_class *cls,
                       float px,
                       float py,
                       float dt);

/*
 * AttkStel (state 22): steer at the target stellar and fire once the
 * nose is within turn + 15°. Returns 1 on the frames PE would shoot.
 *
 * PE: FUN_00408150 — subset, state 22.
 */
int nov_ai_move_attack_stellar(nov_ai_move *m,
                               nov_body *b,
                               const nov_ship_class *cls,
                               float sx,
                               float sy,
                               float dt);

/*
 * EnterHG (state 23): the mapper sets this when a ship reaches a
 * hypergate stellar; the transit itself is the dock path. Steering is
 * the same arrival as FlyStel, so `nov_ai_move_goto` drives it and
 * this predicate reports arrival at the gate.
 *
 * PE: none — predicate over our state field.
 */
int nov_ai_move_at_hypergate(const nov_ai_move *m);

/*
 * Board (state 15, orders Plunder/Repair — 00408150 lines 875+):
 * 1. match the victim's velocity (retro-burn on the relative velocity,
 *    slack turn+1°; soften ×0.95/frame under 1.75 px/frame);
 * 2. creep onto its position (≤ 3 px per axis), copying its heading
 *    and velocity;
 * 3. sit for random(80)+100 frames, then the deed happens.
 * Returns 0 while approaching/holding, 1 when boarding completes.
 *
 * PE: FUN_00408150 — subset, state 15.
 */
int nov_ai_move_board(nov_ai_move *m,
                      nov_body *b,
                      const nov_ship_class *cls,
                      const nov_body *victim,
                      float dt);

#ifdef __cplusplus
}
#endif

#endif /* NOV_AI_MOVE_H */
