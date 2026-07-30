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

    out->flags = nov_read_be16(data + 46);
    out->anim_delay = nov_read_be16s(data + 48);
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
