#ifndef NOV_INTF_H
#define NOV_INTF_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Mac-style rect: top/left/bottom/right (big-endian on disk). */
typedef struct nov_rect {
    nov_i16 top;
    nov_i16 left;
    nov_i16 bottom;
    nov_i16 right;
} nov_rect;

/* HTML-style colour stored as 0x00RRGGBB (high byte unused). */
typedef struct nov_rgb {
    nov_u8 r;
    nov_u8 g;
    nov_u8 b;
} nov_rgb;

/*
 * ïntf (status bar layout). 166 bytes on disk, big-endian.
 * Rectangles are in status-PICT local coordinates.
 *
 * PE: FUN_004cda50 [ïntf load] — match, the fields it reads.
 */
typedef struct nov_intf {
    nov_rgb  bright_text;
    nov_rgb  dim_text;
    nov_rect radar;
    nov_rgb  bright_radar;
    nov_rgb  dim_radar;
    nov_rect shield;
    nov_rgb  shield_color;
    nov_rect armor;
    nov_rgb  armor_color;
    nov_rect fuel;
    nov_rgb  fuel_full;
    nov_rgb  fuel_partial;
    nov_rect nav;
    nov_rect weap;
    nov_rect targ;
    nov_rect cargo;
    char     status_font[64]; /* C string, e.g. "Geneva" */
    nov_i16  stat_font_size;
    nov_i16  subtitle_size;
    nov_i16  status_bkgnd; /* PICT id; values < 128 → 128 */
} nov_intf;

enum { NOV_INTF_SIZE = 166 };

/* Width/height of a rect (0 if empty/inverted). PE: none. */
int nov_rect_w(const nov_rect *r);
int nov_rect_h(const nov_rect *r);
int nov_rect_empty(const nov_rect *r);

/* Vertical bar when height > width. PE: Bible ïntf rects — match. */
int nov_rect_vertical(const nov_rect *r);

/* Parse ïntf blob. PE: FUN_004cda50 — match. */
int nov_intf_parse(nov_intf *out, const nov_u8 *data, size_t size);

/* Load ïntf by id (default 128). PE: FUN_004cda50 — subset. */
int nov_intf_load(nov_intf *out, const nov_store *store, nov_i16 id);

#ifdef __cplusplus
}
#endif

#endif /* NOV_INTF_H */
