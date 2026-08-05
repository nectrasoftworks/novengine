#ifndef NOV_HYPER_H
#define NOV_HYPER_H

#include "nov_phys.h"
#include "nov_ship.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Hyperspace jump — clean-room port. See docs/re/hyperspace.md; the whole
 * sequence lives inside PE FUN_0044aa70 (UpdatePlayer).
 *
 * There is no sprite stretching and no starfield streaking. The effect is
 * that the player's POSITION is advanced by up to 50 px per 30 Hz frame
 * while the camera tracks it, so the system whips past.
 *
 * Phases, mirroring the PE's ship +0x50:
 *   0        idle
 *   1.0      brake and align (skipped with fast jumping, or if already slow)
 *   2.0 ...  the jump proper, counting up by dt in frames
 */

/* PE _DAT_005755a8: the jump timer must reach 30 frames (1 s at 30 Hz). */
#define NOV_HYPER_TIMER_DONE 30.0f

/* PE _DAT_005755e8 / _DAT_005755a8: heading slack in each phase, degrees. */
#define NOV_HYPER_ALIGN_SLACK 20.0f
#define NOV_HYPER_JUMP_SLACK 30.0f

/* PE _DAT_005755f0 / _DAT_005755f8: per-frame velocity damping. */
#define NOV_HYPER_ALIGN_DAMP 0.992f
#define NOV_HYPER_JUMP_DAMP 0.98f

/* PE _DAT_005755d8: the stretch advance saturates here, px per frame. */
#define NOV_HYPER_MAX_ADVANCE 50.0f

/* PE _DAT_00575568 / _DAT_005755d0: stretch onset offset and its x2 scale. */
#define NOV_HYPER_ONSET 35.0f
#define NOV_HYPER_ONSET_X2 1.5f

/*
 * PE _DAT_00575628 / _DAT_00575630: the departure gamma-flash line,
 * level = T * 0.3 - 15 percent, with T the UNCLAMPED stretch advance —
 * so the level crosses zero exactly where the visible advance saturates
 * at NOV_HYPER_MAX_ADVANCE (T = 50), and peaks at 15 - 10.5 * X / s when
 * the watchdog ends the departure (about 7 for a stock hull).
 */
#define NOV_HYPER_FLASH_SCALE 0.3f
#define NOV_HYPER_FLASH_BIAS 15.0f

/* PE _DAT_00575548: UpdatePlayer clamps the stored level here (0044aaeb). */
#define NOV_HYPER_FLASH_MAX 100.0f

/* PE _DAT_00575610: velocity is clamped per axis to maxSpeed * 1.8. */
/*
 * The in-jump magnitude clamp is plain GetMaxSpeed (afterburner off) —
 * 1x. The 1.8x the old value used belongs to the afterburner block,
 * which the hyper range never enters.
 */
#define NOV_HYPER_VEL_CAP 1.0f

/* PE 0x575600: arrival distance from the destination system's centre. */
#define NOV_HYPER_ARRIVE_DIST 1350.0f

/* Bible "Jump Distance 1000 pixels", plus outfit ModType 23. */
#define NOV_HYPER_MIN_RADIUS 1000.0f

/*
 * Warp-up sound lengths in 60 Hz ticks (snd 128 and snd 129 "Warp up.x2").
 * These set how long a departure actually lasts: L / jumpSpeed ticks.
 */
/*
 * Both warp-up lengths are 350 ticks in the original, and neither is
 * measured from the sound.
 *
 * FUN_004b0740 seeds DAT_007354c0[0..1] with 0x15e = 350 and overwrites
 * an entry only when FUN_004fc570 parses the matching resource. That
 * function accepts RIFF/WAVE, FORM/AIFF, "Creative Voice File" and
 * OggS — and every one of the 227 shipped `snd ` resources is a Mac
 * format-1 or format-2 sound beginning 00 01 00 01 or 00 02 00 00. All
 * four magic tests fail, the function returns 1, and the initialiser
 * stands for both entries.
 *
 * So the 364 and 252 measured out of the sound data here were the right
 * answer to a question the original never asks.
 */
#define NOV_HYPER_SND_UP_TICKS 350.0f
#define NOV_HYPER_SND_UP_X2_TICKS 350.0f

/* shïp Flags bits selecting the jump speed (Bible "hyperspace speed"). */
#define NOV_SHIP_FLAG_JUMP_SLOW 0x0001u
#define NOV_SHIP_FLAG_JUMP_SEMI 0x0002u
#define NOV_SHIP_FLAG_JUMP_FAST 0x0004u

/* shïp Flags2 0x0020: fast jumping, which skips the brake-and-align phase. */
#define NOV_SHIP_FLAG2_FAST_JUMP 0x0020u

typedef struct nov_hyper {
    float   phase;   /* PE +0x50 */
    float   ticks;   /* 60 Hz ticks since the jump proper began (PE +0xa4) */
    nov_i16 dest_id;
    int     x2;      /* PE DAT_00596d34: the shorter "x2" warp-up variant */
    int     active;
} nov_hyper;

typedef enum nov_hyper_status {
    NOV_HYPER_IDLE = 0,
    NOV_HYPER_ALIGNING = 1, /* braking and turning retrograde */
    NOV_HYPER_JUMPING = 2,  /* the stretch */
    NOV_HYPER_ARRIVED = 3   /* caller should swap systems this frame */
} nov_hyper_status;

void nov_hyper_init(nov_hyper *h);

/*
 * Jump speed from the shïp Flags bits: {0.7, 1.0, 1.3, 1.6} x 1.3, so
 * 0.91 / 1.30 / 1.69 / 2.08. Note the Bible's table says 75/125/150 %
 * while the code uses 70/130/160 %; the code wins. A non-positive result
 * is replaced by 0.5, as the PE does.
 *
 * PE: 004c24c0, inside the ship loader FUN_004bd3c0 — match.
 */
float nov_hyper_jump_speed(nov_u16 ship_flags);

/* Does this ship skip the brake-and-align phase? */
int nov_hyper_has_fast_jump(nov_u16 ship_flags2, int has_fastjump_outfit);

/*
 * Is the player far enough from the system centre to jump? PE measures to
 * the system origin, not to individual planets, and only enforces the rule
 * when the system holds a stellar that is not a hypergate or wormhole.
 * `radius_bonus` is the summed outfit ModType 23 contribution.
 *
 * PE: FUN_00465610 [JumpRadiusSq] with the gate loop at 0044c220 — match.
 */
int nov_hyper_clear_of_center(float dx_from_center,
                              float dy_from_center,
                              float radius_bonus,
                              int has_normal_stellar);

/*
 * The per-frame stretch advance, in pixels per 30 Hz frame:
 *   T = 100 * ticks * s / L  -  35 * X / s        (X = 1.5 for the x2 sound)
 * clamped to NOV_HYPER_MAX_ADVANCE and floored at 0, so nothing moves until
 * the ramp crosses zero (~75 ticks in for a default ship).
 *
 * PE: 0044ccaf, inside FUN_0044aa70 — close; the PE lets T go negative
 * and skips the move instead of flooring it.
 */
float nov_hyper_advance(float ticks, float jump_speed, int x2);

/* Ticks the warp-up sound lasts at this jump speed — the real jump length. */
float nov_hyper_departure_ticks(float jump_speed, int x2);

/*
 * The departure flash level for this frame — the percent the PE hands
 * its per-frame screen-gamma setter while the stretch runs. Writes
 * `*out_level` and returns 1 only when the PE would store a new level
 * (the unclamped advance T is positive); returns 0 during the lead-in,
 * leaving the caller's stored level alone, as the PE leaves DAT_007354a0.
 *
 * The level is the RAW line T * 0.3 - 15 and goes negative for T < 50;
 * UpdatePlayer's per-frame clamp (0 below, NOV_HYPER_FLASH_MAX above) is
 * the caller's job, as it is in the PE.
 *
 * PE: 004505e0, a relocated chunk of FUN_0044aa70's jump block reached
 * from 0044cf3b — match for the level and the write gate. The setter the
 * PE feeds it to (FUN_00467e60) is a bare RET in the Windows build, so
 * the ramp is invisible there; the value's meaning — percent toward
 * white — is taken from the effect the code models (the CE Read Me calls
 * the whole pref-gated feature "the white flash").
 */
int nov_hyper_flash_level(float ticks,
                          float jump_speed,
                          int x2,
                          float *out_level);

/*
 * Begin a jump. `moving` is the PE's |round(vx)| >= 2 || |round(vy)| >= 2
 * test: a ship already at rest, or one with fast jumping, goes straight to
 * the jump proper without braking.
 *
 * PE: 0044c4da, inside FUN_0044aa70 — match.
 */
void nov_hyper_begin(nov_hyper *h, nov_i16 dest_id, int has_fast, int moving);

/*
 * Abort a jump and return to idle.
 *
 * PE: 0044c833, inside FUN_0044aa70 — close; the PE only resets the
 * phase timer, and has no player-facing way to abandon a jump.
 */
void nov_hyper_cancel(nov_hyper *h);

/*
 * Advance one frame. Mutates `body` position, velocity and heading.
 *   dt          seconds
 *   dest_head   map heading from this system toward the destination
 *   max_speed   px/s, accel px/s^2, turn_rate deg/s (continuous units)
 * Returns the phase the jump is in after stepping; NOV_HYPER_ARRIVED means
 * the caller should now swap systems and call nov_hyper_arrive.
 *
 * PE: FUN_0044aa70 [UpdatePlayer], 0044c4e9 … 0044d000 — close; the
 * departure gate is the watchdog, there being no audio clock to consult.
 */
nov_hyper_status nov_hyper_step(nov_hyper *h,
                                nov_body *body,
                                float dt,
                                float dest_head,
                                float jump_speed,
                                float max_speed,
                                float accel,
                                float turn_rate,
                                int has_fast);

/*
 * Place the player in the destination system. PE zeroes the position, takes
 * the map heading A from the departure system to the destination, and steps
 * 1350 px along A + 180 — so the player appears on the side of the
 * destination facing where they came from. Heading is left alone and the
 * velocity becomes exactly max speed along it.
 *
 * PE: 0044f486, inside FUN_0044aa70 — subset; the fuel charge, day
 * advance, traffic respawn and multi-jump loop are not ported.
 */
void nov_hyper_arrive(nov_body *body,
                      float from_gx,
                      float from_gy,
                      float to_gx,
                      float to_gy,
                      float max_speed,
                      float origin_x,
                      float origin_y);

/* Map heading from (ax,ay) to (bx,by), degrees, 0 = up and clockwise. */
float nov_hyper_map_heading(float ax, float ay, float bx, float by);

#ifdef __cplusplus
}
#endif

#endif /* NOV_HYPER_H */
