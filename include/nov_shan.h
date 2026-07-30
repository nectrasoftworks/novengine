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
    nov_u16 flags;
    /* Gun exit points: pixels from ship center, nose-up (Bible +y is screen-down). */
    nov_i16 gun_x[4];
    nov_i16 gun_y[4];
} nov_shan;

/* Parse a 192-byte (typical) shän resource. */
int nov_shan_parse(nov_shan *out, const nov_u8 *data, size_t size);

/*
 * Banking frame row (PE ship+0xc8f8): shän flag 0x0001 marks the extra
 * frame sets as banking art (set 1 = left, set 2 = right). Returns
 * 0/1/2 for the row to draw given the body's bank accumulator (±8
 * full; row engages at half deflection). 0 when the art has no banks.
 */
int nov_shan_bank_row(const nov_shan *shan, float bank);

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
