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

    /* Gun exits: need through short 43 → byte 88. */
    if (size >= 88u) {
        for (i = 0; i < 4; i++) {
            out->gun_x[i] = nov_read_be16s(data + 72 + (size_t)i * 2u);
            out->gun_y[i] = nov_read_be16s(data + 80 + (size_t)i * 2u);
        }
    }
    return NOV_OK;
}

void nov_shan_gun_world_offset(const nov_shan *shan,
                               int mount,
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
    if (shan == NULL || mount < 0 || mount > 3) {
        *out_dx = 0.0f;
        *out_dy = 0.0f;
        return;
    }

    /* Bible: +x right, +y down when nose-up. Our +forward is −Y. */
    lx = (float)shan->gun_x[mount];
    ly = -(float)shan->gun_y[mount];
    rad = heading_deg * (float)(M_PI / 180.0);
    c = cosf(rad);
    s = sinf(rad);
    /* heading 0 = up: (lx, -ly) → (lx, gun_y) in screen/world */
    *out_dx = lx * c + ly * s;
    *out_dy = lx * s - ly * c;
}

int nov_shan_bank_row(const nov_shan *shan, float bank)
{
    if (shan == NULL || (shan->flags & NOV_SHAN_BANKING) == 0u ||
        shan->base_set_count < 3) {
        return 0;
    }
    /* PE bank state: engage the bank art at half deflection (±4/8). */
    if (bank <= -4.0f) {
        return 1; /* Bible: second set = banking left */
    }
    if (bank >= 4.0f) {
        return 2; /* Bible: third set = banking right */
    }
    return 0;
}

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

int nov_shan_glow_on_turn(const nov_shan *shan)
{
    if (shan == NULL) {
        return 0;
    }
    /* Bible: 0x0001|0x0002 together = glow whenever turning. */
    return (shan->flags & (NOV_SHAN_BANKING | NOV_SHAN_FOLD_ANIM)) ==
           (NOV_SHAN_BANKING | NOV_SHAN_FOLD_ANIM);
}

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
        /* Square wave: A on, B off, C blinks per group, D between groups. */
        float on = (float)(shan->blink_a > 0 ? shan->blink_a : 1);
        float gap = (float)(shan->blink_b > 0 ? shan->blink_b : 1);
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
