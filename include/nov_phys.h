#ifndef NOV_PHYS_H
#define NOV_PHYS_H

#include "nov_ship.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * PE DAT_00575448 (double on disk): disabled-ship velocity damp per frame
 * (HandleShip 00433050). Documented in docs/re/functions/GAME-LOOP.md.
 */
#define NOV_DISABLED_VEL_DAMP 0.995f

/*
 * PE DAT_005754ac (float = 4.0): multiplies GetAccel in thrust velocity writer
 * FUN_0043b020 before frame_scale (HandleShip / UpdatePlayer).
 */
#define NOV_THRUST_WRITE_ACCEL_SCALE 4.0f

/*
 * PE DAT_00575610 (double = 1.8): afterburner raises the thrust speed target
 * to GetMaxSpeed * 1.8 (PlayerMovementInput 0044c8d0 / 00450348 path).
 * Accel and turn are unchanged. docs/re/afterburner.md.
 */
#define NOV_AFTERBURN_SPEED_MULT 1.8f

/*
 * PE DAT_005757b8 (double = 1.5): GetMaxSpeed 004642e0 multiplies the player
 * ship (and ships whose parent is the player, +0x9a==0) by 1.5 unless the
 * strict-play byte DAT_00596d2f is set. Composes with the afterburner mult
 * (AB cap = base * 1.5 * 1.8 for the player). docs/re/afterburner.md table.
 */
#define NOV_PLAYER_SPEED_BONUS 1.5f

typedef struct nov_body {
    float x;
    float y;
    float vx;
    float vy;
    float heading_deg; /* 0 = up, clockwise */
    int   thrust; /* -1 reverse/brake (come about + burn), 0 coast, +1 forward */
    int   turn;   /* -1 left (CCW), 0 none, +1 right (CW); ignored while reverse */
    /*
     * PE banking accumulator ship+0xc8e4 (HandleShip): ramps ±1 per
     * frame toward ±8 (_DAT_005754a8/_DAT_005754b4) while turning,
     * decays back when straight; selects the shän bank frame row.
     */
    float bank;
} nov_body;

void nov_body_init(nov_body *b, float x, float y, float heading_deg);

/*
 * PE FUN_0043b020 ThrustVelWriter (clean-room).
 * Per-frame velocity units (px/frame). Sets velocity toward
 *   (sin(h), -cos(h)) * speed_cmd_pf
 * by at most (accel_pf * NOV_THRUST_WRITE_ACCEL_SCALE * frame_scale) per axis.
 * heading_deg: 0 = up (-Y), clockwise positive (same as nov_body).
 *
 * PE: FUN_0043b020 [ThrustVelWriter] — match.
 */
void nov_body_thrust_write_additive_pf(float *vx_pf,
                                       float *vy_pf,
                                       float heading_deg,
                                       float speed_cmd_pf,
                                       float accel_pf,
                                       float frame_scale);

void nov_body_thrust_write_pf(float *vx_pf,
                              float *vy_pf,
                              float heading_deg,
                              float speed_cmd_pf,
                              float accel_pf,
                              float frame_scale);

/*
 * Integrate one continuous-time step (px/s, degrees/s).
 * Thrust path uses PE ThrustVelWriter (0043b020) in per-frame units then
 * converts back — Match for R1 when frame_scale = dt * NOV_TICK_HZ.
 * Reverse (thrust < 0): turn to face against velocity, then burn forward.
 *
 * PE: none — wrapper; PE has the one integrator (FUN_00433050).
 */
void nov_body_step(nov_body *b,
                   const nov_ship_class *cls,
                   float dt);

/*
 * nov_body_step with the thrust speed target and |v| clamp scaled by
 * speed_mult (afterburner: NOV_AFTERBURN_SPEED_MULT while burning; 1.0 =
 * plain step). PE keeps accel constant and only raises the cap.
 *
 * PE: none — wrapper.
 */
void nov_body_step_boost(nov_body *b,
                         const nov_ship_class *cls,
                         float dt,
                         float speed_mult);

/*
 * As nov_body_step_boost, plus an accel multiplier — PE AI steering
 * scales thrust per state (VeerOff ×1.5, AfterBurn ×2.75; 00408150).
 *
 * PE: FUN_00433050 [HandleShip] — close, the reverse-thrust mode is ours.
 */
void nov_body_step_boost2(nov_body *b,
                          const nov_ship_class *cls,
                          float dt,
                          float speed_mult,
                          float accel_mult);

/*
 * PE disabled damp: multiply vx,vy by NOV_DISABLED_VEL_DAMP^frames.
 *
 * PE: FUN_00433050 [HandleShip] — subset, the velocity half of the damp.
 */
void nov_body_damp_disabled(nov_body *b, float dt);

/*
 * Wrap into [0, world_w) x [0, world_h).
 *
 * PE: none — PE ship positions are unbounded.
 */
void nov_body_wrap(nov_body *b, float world_w, float world_h);

/*
 * Sprite frame for heading given frames_per rotation.
 *
 * PE: FUN_00428340 [HandleShipDisplay] — subset, the heading→frame index.
 */
int nov_body_frame(const nov_body *b, int frames_per);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PHYS_H */
