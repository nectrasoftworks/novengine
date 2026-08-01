#ifndef NOV_PEMATH_H
#define NOV_PEMATH_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The PE's own trigonometry, kept separate from nov_phys because it is not
 * the same arithmetic. nov_phys works in continuous float degrees and calls
 * libm; the PE quantises every angle to a whole degree and reads it out of
 * three 360-entry tables it builds once at startup. Ports that use libm
 * where the PE used the table drift by up to half a degree per operation,
 * which is invisible in a single frame and obvious after a long turn.
 *
 * Nothing in the engine calls this yet — see docs/re/MISSING-RUNTIME.md.
 */

/* Table extent: FUN_00461830 fills [0, 0x168) = 360 entries. */
#define NOV_PE_TRIG_DEG 360

/*
 * The arctangent table is 0x400 entries indexed by ratio / 0.01, i.e. it
 * covers ratios 0 .. 10.23 and saturates above that.
 * PE _DAT_00575710 = 0.01, _DAT_00575718 = 180/pi.
 */
#define NOV_PE_ATAN_ENTRIES 1024
#define NOV_PE_ATAN_STEP 0.01f

/*
 * Build the sin / cos / tan / atan tables. Idempotent; every accessor
 * below calls it, so an explicit call is only needed to pay the cost up
 * front rather than on first use.
 *
 * PE: FUN_00461830 — match: the same three degree tables (sin at
 * DAT_007caba8, cos at DAT_007cb148, tan at DAT_007cb6e8) and the same
 * 1024-entry arctangent table at DAT_007cbc8c.
 */
void nov_pe_trig_init(void);

/*
 * sin / cos / tan of a whole number of degrees. The PE wraps by repeated
 * addition or subtraction of 360 rather than by remainder, so a wildly
 * out-of-range angle costs a long loop but still lands in [0, 360).
 *
 * PE: FUN_00461930 / FUN_00461970 — match. The PE returns through the
 * scratch global DAT_007cbc88 rather than in a register; we return the
 * value, which is the same thing without the aliasing hazard.
 */
float nov_pe_sin_deg(int deg);
float nov_pe_cos_deg(int deg);
float nov_pe_tan_deg(int deg);

/*
 * Whole degrees for atan(ratio), from the lookup table. `ratio` below 0
 * clamps to 0 and at or above 10.24 clamps to the last entry (about 84
 * degrees), which is the PE's behaviour too — the table has no guard and
 * the callers keep the ratio small.
 *
 * PE: FUN_00461830 — subset, the table this builds; the read sites index
 * DAT_007cbc8c directly rather than through a helper.
 */
int nov_pe_atan_deg(float ratio);

/*
 * Squared distance between two 2-vectors. The PE takes the absolute value
 * of each difference before squaring, which changes nothing; kept in the
 * comment rather than the code because writing fabsf here would imply it
 * mattered.
 *
 * PE: FUN_0043b710 [Dist2] — match.
 */
float nov_pe_dist2(const float a[2], const float b[2]);

/*
 * Add `amt` of thrust along `heading_deg` to `vel`, capped at `max_speed`.
 *
 * The cap is the interesting part, and it is not a speed cap. The PE
 * resolves both the thrust and the maximum into components along the
 * CURRENT heading, then caps each axis separately against its own
 * component:
 *
 *   d = (sin h, -cos h) * amt        the frame's thrust
 *   m = (sin h, -cos h) * max_speed  the cap, rotated to the heading
 *
 *   per axis: thrust is added only while |v| has not passed |m| in the
 *   direction the thrust is pushing; when the component is zero the add
 *   is unconditional (and contributes nothing).
 *
 * So the ceiling is a moving target: turn, and the axis caps rotate with
 * you while the velocity you already had does not. Total speed can sit
 * above max_speed for as long as it takes the new heading's components to
 * pull it back. That is where EV Nova's habit of carrying speed through a
 * turn comes from, and a port that clamps the velocity magnitude instead
 * loses it.
 *
 * PE: FUN_0043b4e0 — match: the same two AddPolar calls (FUN_0043b4a0)
 * and the same per-axis sign test against zero (_DAT_005754d8).
 */
void nov_pe_thrust_apply(int heading_deg,
                         float amt,
                         float vel[2],
                         float max_speed);

/*
 * x += sin(h) * amt, y -= cos(h) * amt: step a point along a heading,
 * where 0 degrees is up (-Y) and angles increase clockwise. Written out
 * here in PE terms because nov_hyper's copy takes floats and this one
 * quantises the angle through the table, as every PE caller does.
 *
 * PE: FUN_0043b4a0 [AddPolar] — match.
 */
void nov_pe_add_polar(int heading_deg, float amt, float out[2]);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PEMATH_H */
