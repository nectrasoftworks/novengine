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
    /* Running lights (Bible LightImageID..LightYSize, shorts 15–18). */
    nov_i16 light_image_id;
    nov_i16 light_mask_id;
    nov_i16 light_x_size;
    nov_i16 light_y_size;
    /*
     * Bible BlinkMode + BlinkValA..D (shorts 27–31):
     *   0/−1 ignored, 1 square wave (A on-time, B gap, C blinks per
     *   group, D gap between groups), 2 triangle pulse (A min, B rise
     *   ×100/frame, C max, D fall ×100/frame), 3 random pulse (A min,
     *   B max). Intensities are 1–32.
     */
    nov_i16 blink_mode;
    nov_i16 blink_a;
    nov_i16 blink_b;
    nov_i16 blink_c;
    nov_i16 blink_d;
    nov_i16 frames_per;     /* frames per full rotation, usually 36 */
    /* Bible: delay between animation frames, in 30ths of a second. */
    nov_i16 anim_delay;
    nov_u16 flags;
    /*
     * Weapon exit points, pixels from ship centre with the nose up
     * (Bible +y is screen-down). FOUR points per weapon CLASS; the
     * class is the weapon's ExitType (0 Gun, 1 Turret, 2 Guided,
     * 3 Beam; −1 = fire from the centre) and successive shots cycle
     * through that class's four points.
     * Verified layout (PE shän→class 004b4ee0): class c occupies
     * disk 0x48 + c*0x10, with x[0..3] at +0..+6 and y[0..3] at
     * +8..+14.
     */
    nov_i16 exit_x[4][4];
    nov_i16 exit_y[4][4];
    /*
     * Bible UpCompressX/Y (heading 0–90 or 270–359) and DnCompressX/Y
     * (91–269): perspective correction. PE stores them as floats =
     * short × 0.01 (disk 0x88/0x8a/0x8c/0x8e) and replaces any value
     * ≤ 0 with 1.0 — the Bible's "0 means 100" rule.
     */
    float up_compress_x;
    float up_compress_y;
    float dn_compress_x;
    float dn_compress_y;
    /*
     * Bible GunPosZ / TurretPosZ / GuidedPosZ / BeamPosZ (disk 0x90,
     * 0x92, 0x94, 0x96): added after rotation and compression,
     * unscaled.
     */
    /*
     * PosZ per exit POINT: the loader copies SIXTEEN shorts at disk
     * +0x90..+0xae and the muzzle placer indexes them class*4 + point
     * (FUN_004b4ee0 / FUN_0046c5c0). 246 of 288 shipped shän set one,
     * and they differ within a class.
     */
    nov_i16 pos_z[4][4];
} nov_shan;

/* Parse a 192-byte (typical) shän resource. PE: FUN_004b4ee0 — subset. */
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
 * Implementation status (all Bible-verified):
 *   0x0001 banking sets ......... shipped (nov_shan_bank_row)
 *   0x0002 fold animation ....... shipped as the glow-on-turn pairing;
 *          the landing/takeoff/hyperspace cycle needs those transitions
 *          to drive a sprite state, which the engine does not animate
 *   0x0004 KeyCarried set ....... shipped (nov_shan_state_set)
 *   0x0008 sequenced animation .. shipped (nov_shan_seq_set)
 *   0x0010 stop while disabled .. shipped (NPC draw)
 *   0x0020 hide alt while disabled .. shipped (alt sprites now drawn)
 *   0x0040 hide lights while disabled .. shipped (NPC draw)
 *   0x0080 unfold while firing .. shipped (nov_shan_state_set)
 *   0x0100 skew correction ...... shipped (nov_shan_skew_frame)
 */

/*
 * Skew correction (flag 0x0100) — what is verified, and what is
 * derived from it:
 *
 * VERIFIED (Ghidra, ship display 00428340): PE selects the frame by
 * reverse-scanning a table of per-frame heading thresholds at
 * class+0xab4, taking the first entry from the top whose value is
 * below the ship's heading, and falling back to the plain
 * heading × framesPer/360 calculation when that pointer is null.
 * VERIFIED (Bible): the flag "adjust[s] the ship's visual
 * presentation to correct for the skew caused by graphics that are
 * rendered highly off-axis from vertical. This uses the ship's
 * UpCompressY and DnCompressY fields to interpolate the proper sprite
 * frame to display based on the ship's actual heading."
 * VERIFIED (Ghidra, 004b4ee0): those two fields are floats = short ×
 * 0.01 with any value ≤ 0 replaced by 1.0.
 *
 * DERIVED: the thresholds themselves. A hull rendered off-axis has its
 * Y axis compressed by that factor, so a sprite drawn for frame angle
 * φ appears to point at atan2(sin φ, cos φ × compressY). Inverting
 * that mapping gives the frame whose *apparent* heading matches the
 * ship's true heading — exactly the interpolation the Bible
 * describes. The PE table is the same mapping precomputed; the
 * builder itself was not locatable in the binary.
 *
 * Zero of 288 CE shäns set this flag, so stock data always takes the
 * verified null-table fallback.
 *
 * PE: FUN_00428340 [HandleShipDisplay] — close.
 */
int nov_shan_skew_frame(const nov_shan *shan, float heading_deg);

/*
 * Banking frame set (Bible flag 0x0001): 0 level, 1 = bank left,
 * 2 = bank right, given the body's bank accumulator (±8 full scale;
 * the set engages at half deflection). 0 when the art has no banks.
 *
 * PE: Bible shän Flags 0x0001 — close, the threshold is ours.
 */
int nov_shan_bank_row(const nov_shan *shan, float bank);

/*
 * Sequenced animation (Bible flag 0x0008): frame index within the
 * extra sets, advanced one step per AnimDelay 30ths of a second.
 * `t_sec` is a free-running clock. Returns 0 when the art has no
 * sequence.
 *
 * PE: Bible shän Flags 0x0008 + AnimDelay — match.
 */
int nov_shan_seq_set(const nov_shan *shan, float t_sec);

/*
 * Engine glow override (Bible 0x0001|0x0002): such ships always show
 * the glow while turning, thrusting or not.
 *
 * PE: Bible shän Flags 0x0001|0x0002 — match.
 */
int nov_shan_glow_on_turn(const nov_shan *shan);

/*
 * Running-light intensity 0..1 at time t (seconds), per Bible
 * BlinkMode. Mode 0/−1 → steady on (1.0). `seed` varies the random
 * mode per ship. Frame-based values are 30ths of a second.
 *
 * PE: Bible shän BlinkMode + BlinkValA..D — close.
 */
float nov_shan_light_level(const nov_shan *shan, float t_sec, unsigned seed);

/*
 * Extra-set selection for the remaining Bible flags:
 *   0x0004 → set 1 while NOT carrying a KeyCarried ship (carrying = 0)
 *   0x0080 → set 1 while firing
 * Returns the set index (0 when neither applies).
 *
 * PE: Bible shän Flags 0x0004 / 0x0080 — match.
 */
int nov_shan_state_set(const nov_shan *shan, int carrying, int firing);

/*
 * Alternating-sprite set at time t (Bible AltImageID): the alt sets
 * are drawn on top of the hull, cycling through each available set at
 * the AnimDelay rate. Returns the set index, or −1 when unused.
 *
 * PE: Bible shän AltImageID + AnimDelay — match.
 */
int nov_shan_alt_set(const nov_shan *shan, float t_sec);

/*
 * World offset of a weapon exit point at the ship's heading.
 * `exit_class` is the Bible ExitType: 0 Gun, 1 Turret, 2 Guided,
 * 3 Beam (ExitType −1 means "fire from the ship centre" — callers
 * should skip this call entirely); `point` selects one of the four
 * exit points in that class (successive shots cycle through them).
 * heading 0 = nose up (−Y), clockwise positive. Applies Up/DnCompress
 * and the class PosZ.
 *
 * PE: Bible shän exit points + Up/DnCompress + PosZ — match.
 */
void nov_shan_gun_world_offset(const nov_shan *shan,
                               int exit_class,
                               int point,
                               float heading_deg,
                               float *out_dx,
                               float *out_dy);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SHAN_H */
