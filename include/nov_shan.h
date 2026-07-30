#ifndef NOV_SHAN_H
#define NOV_SHAN_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Subset of shän fields needed for sprite display / gun exits. */
typedef struct nov_shan {
    nov_i16 base_image_id;
    nov_i16 base_mask_id;
    nov_i16 base_set_count;
    nov_i16 base_x_size;
    nov_i16 base_y_size;
    nov_i16 base_transp;
    nov_i16 alt_image_id;
    nov_i16 alt_mask_id;
    nov_i16 alt_set_count;
    nov_i16 alt_x_size;
    nov_i16 alt_y_size;
    /* Engine glow (same frame count as base when used). */
    nov_i16 glow_image_id;
    nov_i16 glow_mask_id;
    nov_i16 glow_x_size;
    nov_i16 glow_y_size;
    nov_i16 frames_per;     /* frames per full rotation, usually 36 */
    /* Bible: delay between animation frames, in 30ths of a second. */
    nov_i16 anim_delay;
    nov_u16 flags;
    /* Gun exit points: pixels from ship center, nose-up (Bible +y is screen-down). */
    nov_i16 gun_x[4];
    nov_i16 gun_y[4];
} nov_shan;

/* Parse a 192-byte (typical) shän resource. */
int nov_shan_parse(nov_shan *out, const nov_u8 *data, size_t size);

/*
 * Bible shän Flags (verified against Nova Bible, "Flags" table):
 *   0x0001 extra base sets are banking art — set 1 level, set 2 bank
 *          LEFT, set 3 bank RIGHT
 *   0x0002 extra sets are an animation of moving parts (folding wings);
 *          cycled on landing / takeoff / hyperspace entry+exit.
 *          0x0001|0x0002 together = banking art AND the engine glow is
 *          always shown while turning, thrusting or not
 *   0x0004 second set shown when not carrying any KeyCarried ship
 *   0x0008 extra sets are shown in sequence, paced by AnimDelay
 *   0x0010 stop animations while disabled
 *   0x0020 hide alt sprites while disabled
 *   0x0040 hide running-light sprites while disabled
 *   0x0080 unfold while firing, fold when not
 *   0x0100 off-axis skew correction (UpCompressY/DnCompressY)
 * The first four are mutually exclusive except the 0x0001|0x0002 case.
 */
#define NOV_SHAN_BANKING      0x0001u
#define NOV_SHAN_FOLD_ANIM    0x0002u
#define NOV_SHAN_CARRY_ALT    0x0004u
#define NOV_SHAN_SEQ_ANIM     0x0008u
#define NOV_SHAN_STOP_DISAB   0x0010u
#define NOV_SHAN_HIDE_ALT_DIS 0x0020u
#define NOV_SHAN_HIDE_LIGHTS_DIS 0x0040u
#define NOV_SHAN_FOLD_FIRING  0x0080u
#define NOV_SHAN_SKEW_FIX     0x0100u

/*
 * Banking frame set (Bible flag 0x0001): 0 level, 1 = bank left,
 * 2 = bank right, given the body's bank accumulator (±8 full scale;
 * the set engages at half deflection). 0 when the art has no banks.
 */
int nov_shan_bank_row(const nov_shan *shan, float bank);

/*
 * Sequenced animation (Bible flag 0x0008): frame index within the
 * extra sets, advanced one step per AnimDelay 30ths of a second.
 * `t_sec` is a free-running clock. Returns 0 when the art has no
 * sequence.
 */
int nov_shan_seq_set(const nov_shan *shan, float t_sec);

/*
 * Engine glow override (Bible 0x0001|0x0002): such ships always show
 * the glow while turning, thrusting or not.
 */
int nov_shan_glow_on_turn(const nov_shan *shan);

/*
 * World offset of gun exit mount (0–3) at ship heading.
 * heading 0 = nose up (−Y), clockwise positive.
 */
void nov_shan_gun_world_offset(const nov_shan *shan,
                               int mount,
                               float heading_deg,
                               float *out_dx,
                               float *out_dy);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SHAN_H */
