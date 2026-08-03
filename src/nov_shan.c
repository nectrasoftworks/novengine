#include "nov_shan.h"

#include "nov_endian.h"

#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * shän layout (big-endian), EVNEW CShanResource::Load order:
 *  shorts 0–5   base*, 6–10 alt*, 11–14 glow*, 15–18 lights*, 19–22 weap glow*
 *  23 flags, 24 animDelay, 25 weapDecay, 26 framesPer (byte offs 46,48,50,52)
 *  27–31 blink, 32–35 shield*, 36–39 gunX[4], 40–43 gunY[4]  (byte 72, 80)
 */

/*
 * Read the shän fields the display and the gun exits need.
 *
 * PE: FUN_004b4ee0 [shän -> ship class] — subset. The PE copies the whole
 * record into the class and pre-builds the skew threshold table; we take
 * the sprite ids, flags, timings, exit points, compression and PosZ.
 */
int nov_shan_parse(nov_shan *out, const nov_u8 *data, size_t size)
{
    int i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 54u) {
        return NOV_ERR_FORMAT;
    }

    out->base_image_id = nov_read_be16s(data + 0);
    out->base_mask_id = nov_read_be16s(data + 2);
    out->base_set_count = nov_read_be16s(data + 4);
    out->base_x_size = nov_read_be16s(data + 6);
    out->base_y_size = nov_read_be16s(data + 8);
    out->base_transp = nov_read_be16s(data + 10);
    out->alt_image_id = nov_read_be16s(data + 12);
    out->alt_mask_id = nov_read_be16s(data + 14);
    out->alt_set_count = nov_read_be16s(data + 16);
    out->alt_x_size = nov_read_be16s(data + 18);
    out->alt_y_size = nov_read_be16s(data + 20);
    /* Glow: shorts 11–14 → bytes 22–29 */
    out->glow_image_id = nov_read_be16s(data + 22);
    out->glow_mask_id = nov_read_be16s(data + 24);
    out->glow_x_size = nov_read_be16s(data + 26);
    out->glow_y_size = nov_read_be16s(data + 28);

    /* Running lights: shorts 15–18 → bytes 30–37. */
    out->light_image_id = nov_read_be16s(data + 30);
    out->light_mask_id = nov_read_be16s(data + 32);
    out->light_x_size = nov_read_be16s(data + 34);
    out->light_y_size = nov_read_be16s(data + 36);

    out->flags = nov_read_be16(data + 46);
    out->anim_delay = nov_read_be16s(data + 48);
    /* Blink: shorts 27–31 → bytes 54–63. */
    if (size >= 64u) {
        out->blink_mode = nov_read_be16s(data + 54);
        out->blink_a = nov_read_be16s(data + 56);
        out->blink_b = nov_read_be16s(data + 58);
        out->blink_c = nov_read_be16s(data + 60);
        out->blink_d = nov_read_be16s(data + 62);
    }
    out->frames_per = nov_read_be16s(data + 52);
    if (out->frames_per <= 0) {
        out->frames_per = 36;
    }

    /*
     * Exit points (PE shän→class 004b4ee0): four points per weapon
     * class, class c at disk 0x48 + c*0x10 — x[0..3] then y[0..3].
     */
    if (size >= 0x88u) {
        int cls;
        for (cls = 0; cls < 4; cls++) {
            size_t base = 0x48u + (size_t)cls * 0x10u;
            for (i = 0; i < 4; i++) {
                out->exit_x[cls][i] =
                    nov_read_be16s(data + base + (size_t)i * 2u);
                out->exit_y[cls][i] =
                    nov_read_be16s(data + base + 8u + (size_t)i * 2u);
            }
        }
    }
    /*
     * Compression: PE stores short × 0.01 as a float and replaces any
     * value ≤ 0 with 1.0 (the Bible's "0 is read as 100").
     */
    out->up_compress_x = 1.0f;
    out->up_compress_y = 1.0f;
    out->dn_compress_x = 1.0f;
    out->dn_compress_y = 1.0f;
    if (size >= 0x90u) {
        float v[4];
        v[0] = (float)nov_read_be16s(data + 0x88) * 0.01f;
        v[1] = (float)nov_read_be16s(data + 0x8a) * 0.01f;
        v[2] = (float)nov_read_be16s(data + 0x8c) * 0.01f;
        v[3] = (float)nov_read_be16s(data + 0x8e) * 0.01f;
        for (i = 0; i < 4; i++) {
            if (v[i] <= 0.0f) {
                v[i] = 1.0f;
            }
        }
        out->up_compress_x = v[0];
        out->up_compress_y = v[1];
        out->dn_compress_x = v[2];
        out->dn_compress_y = v[3];
    }
    /* PosZ per exit POINT: sixteen shorts, disk +0x90..+0xae. */
    if (size >= 0xb0u) {
        int p;

        for (i = 0; i < 4; i++) {
            for (p = 0; p < 4; p++) {
                out->pos_z[i][p] = nov_read_be16s(
                    data + 0x90 + ((size_t)i * 4u + (size_t)p) * 2u);
            }
        }
    }
    return NOV_OK;
}

/*
 * Where a weapon leaves the hull, in world units, at this heading.
 *
 * PE: Bible shän exit points + UpCompressX/Y, DnCompressX/Y and the
 * per-class PosZ — match: rotate, then compress, then add PosZ.
 */
void nov_shan_gun_world_offset(const nov_shan *shan,
                               int exit_class,
                               int point,
                               float heading_deg,
                               float *out_dx,
                               float *out_dy)
{
    float lx;
    float ly;
    float rad;
    float c;
    float s;

    if (out_dx == NULL || out_dy == NULL) {
        return;
    }
    if (shan == NULL || exit_class < 0 || exit_class > 3 || point < 0 ||
        point > 3) {
        *out_dx = 0.0f;
        *out_dy = 0.0f;
        return;
    }

    /*
     * The PE (FUN_0046c5c0) composes the muzzle by two add_polar calls:
     * ExitY along the heading, then ExitX at heading+90. A POSITIVE
     * ExitY is FORWARD — the Leviathan's y [70,70,70,70] is a nose
     * cannon, and 2933 of the shipped exit points are positive against
     * 628 negative — so at heading 0 the muzzle is (exit_x, -exit_y)
     * in a world whose +Y is down-screen.
     */
    lx = (float)shan->exit_x[exit_class][point];
    ly = (float)shan->exit_y[exit_class][point];
    rad = heading_deg * (float)(M_PI / 180.0);
    c = cosf(rad);
    s = sinf(rad);
    *out_dx = c * lx + s * ly;
    *out_dy = s * lx - c * ly;
    /*
     * Compression is chosen on the sign of the ROTATED y — above the
     * centre uses UpCompress, below DnCompress — not on a heading
     * band; the two agree for a nose exit and invert for the 628
     * rear-mounted ones. Values are /100 into the rotated x/y.
     */
    {
        int up = *out_dy < 0.0f;
        float cx = up ? shan->up_compress_x : shan->dn_compress_x;
        float cy = up ? shan->up_compress_y : shan->dn_compress_y;

        if (cx > 0.0f) {
            *out_dx *= cx;
        }
        if (cy > 0.0f) {
            *out_dy *= cy;
        }
    }
    /*
     * PosZ is SUBTRACTED after compression — the Bible's "positive
     * values move up the screen" — and indexed per exit point.
     */
    *out_dy -= (float)shan->pos_z[exit_class][point];
}

/*
 * Which banking set the art should show.
 *
 * The threshold is not ours — it is readable, and there are two of them.
 * FUN_00433050 sets an NPC's bank state from the accumulator at +0xc8e4:
 *
 *   if (4.0f  < bank) state = 1;
 *   else if (bank <= -4.0f) state = -1;
 *   else state = 0;
 *
 * with the accumulator clamped to +/-8 (0x005754a8, 0x005754b4). The
 * PLAYER uses a different rule in UpdatePlayer — +/-6 on a +/-16
 * accumulator (0x005755c8, 0x00575620) — which this cannot express with
 * one function.
 *
 * Note the asymmetry: the positive arm is a strict `4.0 < bank`, so
 * exactly 4.0 does not bank right, while exactly -4.0 does bank left.
 *
 * PE: FUN_00433050 — close, its NPC bank state; the player's thresholds
 * differ and are not reachable from here.
 */
int nov_shan_bank_row(const nov_shan *shan, float bank)
{
    if (shan == NULL || (shan->flags & NOV_SHAN_BANKING) == 0u ||
        shan->base_set_count < 3) {
        return 0;
    }
    if (bank <= -4.0f) {
        return 1; /* Bible: second set = banking left */
    }
    if (bank > 4.0f) {
        return 2; /* Bible: third set = banking right */
    }
    return 0;
}

/*
 * Sequenced-animation set at time t.
 *
 * PE: Bible shän Flags 0x0008 + AnimDelay — match.
 */
int nov_shan_seq_set(const nov_shan *shan, float t_sec)
{
    float delay;
    int sets;
    int step;
    if (shan == NULL || (shan->flags & NOV_SHAN_SEQ_ANIM) == 0u) {
        return 0;
    }
    sets = shan->base_set_count > 0 ? shan->base_set_count : 1;
    if (sets < 2) {
        return 0;
    }
    /* Bible AnimDelay: 30ths of a second between frames. */
    delay = (float)(shan->anim_delay > 0 ? shan->anim_delay : 1) / 30.0f;
    if (delay <= 0.0f) {
        return 0;
    }
    step = (int)(t_sec / delay);
    if (step < 0) {
        step = -step;
    }
    return step % sets;
}

/*
 * PE: Bible shän Flags 0x0001|0x0002 — match: such ships show the engine
 * glow whenever they turn, thrusting or not.
 */
int nov_shan_glow_on_turn(const nov_shan *shan)
{
    if (shan == NULL) {
        return 0;
    }
    /* Bible: 0x0001|0x0002 together = glow whenever turning. */
    return (shan->flags & (NOV_SHAN_BANKING | NOV_SHAN_FOLD_ANIM)) ==
           (NOV_SHAN_BANKING | NOV_SHAN_FOLD_ANIM);
}

/*
 * Running-light intensity 0..1 at time t.
 *
 * PE: Bible shän BlinkMode + BlinkValA..D — close; the Bible fixes the
 * four modes and their parameters but not the exact phase, so the square,
 * triangle and random waveforms here are reconstructions of it.
 */
float nov_shan_light_level(const nov_shan *shan, float t_sec, unsigned seed)
{
    float f;
    if (shan == NULL) {
        return 0.0f;
    }
    /* Bible: mode 0 or −1 is ignored → the lights are simply on. */
    if (shan->blink_mode <= 0) {
        return 1.0f;
    }
    f = t_sec * 30.0f; /* Bible values are in frames (30ths of a second) */
    if (shan->blink_mode == 1) {
        /*
         * Square wave. B is the ON time and A the OFF time, not the
         * other way round — FUN_00428340 turns the light on and loads
         * the timer from BlinkValB (class +0xa16), then turns it off and
         * loads from BlinkValA (+0xa14):
         *
         *   if (light off) { light = 32.0; timer = shan[+0xa16]; }
         *   else           { light = 0;    timer = shan[+0xa14]; count++; }
         *
         * C is the number of blinks in a group and D the gap after it.
         * Having A and B swapped inverted the duty cycle of every
         * running light whose two values differ.
         */
        float on = (float)(shan->blink_b > 0 ? shan->blink_b : 1);
        float gap = (float)(shan->blink_a > 0 ? shan->blink_a : 1);
        int per = shan->blink_c > 0 ? shan->blink_c : 1;
        float grp = (float)(shan->blink_d > 0 ? shan->blink_d : 0);
        float cycle = on + gap;
        float group_len = cycle * (float)per + grp;
        float x = fmodf(f, group_len);
        if (x >= cycle * (float)per) {
            return 0.0f; /* between groups */
        }
        return fmodf(x, cycle) < on ? 1.0f : 0.0f;
    }
    if (shan->blink_mode == 2) {
        /* Triangle: A min, B rise ×100/frame, C max, D fall ×100/frame. */
        float lo = (float)(shan->blink_a > 0 ? shan->blink_a : 1);
        float hi = (float)(shan->blink_c > 0 ? shan->blink_c : 32);
        float rise = (float)(shan->blink_b > 0 ? shan->blink_b : 100) / 100.0f;
        float fall = (float)(shan->blink_d > 0 ? shan->blink_d : 100) / 100.0f;
        float up;
        float down;
        float x;
        float v;
        if (hi < lo) {
            hi = lo;
        }
        up = (hi - lo) / (rise > 0.0f ? rise : 1.0f);
        down = (hi - lo) / (fall > 0.0f ? fall : 1.0f);
        x = fmodf(f, up + down);
        v = (x < up) ? lo + x * rise : hi - (x - up) * fall;
        return v / 32.0f;
    }
    if (shan->blink_mode == 3) {
        /* Random pulse between A and B, re-rolled each frame. */
        float lo = (float)(shan->blink_a > 0 ? shan->blink_a : 1);
        float hi = (float)(shan->blink_b > 0 ? shan->blink_b : 32);
        unsigned h = (unsigned)(int)f * 2654435761u + seed * 2246822519u;
        float u;
        if (hi < lo) {
            hi = lo;
        }
        h ^= h >> 15;
        u = (float)(h % 1000u) / 1000.0f;
        return (lo + (hi - lo) * u) / 32.0f;
    }
    return 1.0f;
}

/*
 * PE: Bible shän Flags 0x0004 (not carrying a KeyCarried ship) and
 * 0x0080 (unfold while firing) — match.
 */
int nov_shan_state_set(const nov_shan *shan, int carrying, int firing)
{
    if (shan == NULL) {
        return 0;
    }
    /* Bible 0x0004: second set while NOT carrying a KeyCarried ship. */
    if ((shan->flags & NOV_SHAN_CARRY_ALT) != 0u && !carrying &&
        shan->base_set_count >= 2) {
        return 1;
    }
    /* Bible 0x0080: unfolds while firing, folds back when not. */
    if ((shan->flags & NOV_SHAN_FOLD_FIRING) != 0u && firing &&
        shan->base_set_count >= 2) {
        return 1;
    }
    return 0;
}

/*
 * PE: Bible shän AltImageID + AnimDelay — match: the alt sets cycle at
 * the AnimDelay rate on top of the hull.
 */
int nov_shan_alt_set(const nov_shan *shan, float t_sec)
{
    float delay;
    int sets;
    int step;
    if (shan == NULL || shan->alt_image_id < 128) {
        return -1;
    }
    sets = shan->alt_set_count > 0 ? shan->alt_set_count : 1;
    /* Bible: alt sets cycle at the AnimDelay rate (30ths of a second). */
    delay = (float)(shan->anim_delay > 0 ? shan->anim_delay : 1) / 30.0f;
    if (sets <= 1 || delay <= 0.0f) {
        return 0;
    }
    step = (int)(t_sec / delay);
    if (step < 0) {
        step = -step;
    }
    return step % sets;
}

/*
 * Frame index for a heading, correcting for off-axis render skew.
 *
 * PE: FUN_00428340 [HandleShipDisplay] — close. The null-table fallback,
 * heading * framesPer / 360, is the PE's exactly; the skew branch computes
 * the inverse of the compression rather than reading the PE's precomputed
 * threshold table at class+0xab4 (see nov_shan.h for the derivation).
 */
int nov_shan_skew_frame(const nov_shan *shan, float heading_deg)
{
    float k;
    float h;
    float rad;
    float apparent;
    int frames;
    int frame;

    if (shan == NULL) {
        return 0;
    }
    frames = shan->frames_per > 0 ? shan->frames_per : 36;
    h = heading_deg;
    while (h < 0.0f) {
        h += 360.0f;
    }
    while (h >= 360.0f) {
        h -= 360.0f;
    }
    /* No skew art → PE's plain frame calculation (null-table path). */
    if ((shan->flags & NOV_SHAN_SKEW_FIX) == 0u) {
        /* Truncated: 00428340's conversion is the x87 idiom. */
        frame = (int)(h * (float)frames / 360.0f);
        return frame % frames;
    }
    /* Bible: Up for headings 0–90 and 270–359, Dn for 91–269. */
    k = (h <= 90.0f || h >= 270.0f) ? shan->up_compress_y
                                    : shan->dn_compress_y;
    if (k <= 0.0f) {
        k = 1.0f;
    }
    /*
     * Undo the render compression: the frame drawn at angle φ appears
     * at atan2(sin φ, cos φ × k), so the frame matching an apparent
     * heading h is atan2(sin h / k, cos h) — the inverse mapping.
     */
    rad = h * (float)(M_PI / 180.0);
    apparent = atan2f(sinf(rad) / k, cosf(rad)) * (float)(180.0 / M_PI);
    while (apparent < 0.0f) {
        apparent += 360.0f;
    }
    frame = (int)(apparent * (float)frames / 360.0f);
    return frame % frames;
}
