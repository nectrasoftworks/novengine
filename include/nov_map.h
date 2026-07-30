#ifndef NOV_MAP_H
#define NOV_MAP_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Star map projection and the hyperspace destination selection that lives
 * with it. See docs/re/map.md.
 *
 * The map is NOT fit-to-bounds: it is a fixed 1 : SCALE window onto galaxy
 * space, panned by (pan_x, pan_y), with seven discrete zoom levels. SCALE
 * is a DIVISOR, so a bigger value is zoomed further out.
 *
 * The map dialog is also the destination picker — there is no separate
 * "pick a jump destination" window in the binary. Selecting a system only
 * records the destination; the jump itself is a flight action.
 */

/* PE _DAT_005759d8: the scale the map opens at (177.7%). */
#define NOV_MAP_SCALE_INIT 0.5625f

/* PE _DAT_005759f0 / _DAT_005759f8: the zoom step, out and in. */
#define NOV_MAP_ZOOM_OUT_MUL (4.0f / 3.0f)
#define NOV_MAP_ZOOM_IN_MUL 0.75f

/* PE _DAT_00575a00 / _DAT_00575a08: the gates the ladder may not cross. */
#define NOV_MAP_SCALE_MIN 0.5f
#define NOV_MAP_SCALE_MAX 2.0f

/* PE _DAT_00575a10: at or below this, system names are drawn. */
#define NOV_MAP_NAME_SCALE 1.1f

/* Nav modes, as stored on the player ship at PE +0x6a. */
enum {
    NOV_NAV_OFF = -1,
    NOV_NAV_STELLAR = 2,   /* +0x6c is a spöb index */
    NOV_NAV_HYPER = 3,     /* +0x6c is an index into the system's links */
    NOV_NAV_HYPERGATE = 4  /* +0x6c is a system index */
};

typedef struct nov_map_state {
    float   scale;
    nov_i16 pan_x; /* galaxy point pinned to the canvas centre */
    nov_i16 pan_y;
    nov_i16 selected; /* system id under the cursor/brackets, or -1 */
    int     show_borders;
    /* Destination selection, mirroring ship +0x6a / +0x6c. */
    int     nav_mode;
    int     nav_index;
} nov_map_state;

void nov_map_init(nov_map_state *m);

/*
 * Galaxy point -> canvas pixel. `cx`/`cy` are the canvas centre, which the
 * PE computes as left + ((right - left) + 1) >> 1.
 */
void nov_map_project(const nov_map_state *m,
                     int cx,
                     int cy,
                     int gx,
                     int gy,
                     int *out_x,
                     int *out_y);

/* Canvas pixel -> galaxy point (the inverse, for click hit-testing). */
void nov_map_unproject(const nov_map_state *m,
                       int cx,
                       int cy,
                       int sx,
                       int sy,
                       int *out_gx,
                       int *out_gy);

/*
 * Zoom one notch. PE gates the step: zooming in is refused at or below
 * NOV_MAP_SCALE_MIN and zooming out at or above NOV_MAP_SCALE_MAX, which
 * makes exactly seven reachable levels. Returns 1 if the scale changed.
 */
int nov_map_zoom_in(nov_map_state *m);
int nov_map_zoom_out(nov_map_state *m);

/* Are system names drawn at the current zoom? */
int nov_map_names_visible(const nov_map_state *m);

/* The map's zoom percentage, which is 1 / scale. */
float nov_map_zoom_percent(const nov_map_state *m);

/*
 * Cycle the hyperspace destination over the current system's link list,
 * as Tab does both on the map and in flight. `links` is the 16-entry
 * hyperlink array; entries below 0 are empty. `dir` is +1 or -1. Sets
 * nav_mode to NOV_NAV_HYPER and nav_index to the chosen slot, or leaves
 * the mode off when the system has no links.
 */
void nov_map_cycle_dest(nov_map_state *m, const nov_i16 *links, int dir);

/*
 * Select a system: if it is one of the current system's links, record it
 * as the hyperspace destination; otherwise clear the destination but keep
 * the system highlighted (the PE writes nav_index = -1).
 */
void nov_map_select(nov_map_state *m,
                    nov_i16 syst_id,
                    const nov_i16 *links);

/* The destination system id, or -1. */
nov_i16 nov_map_dest_syst(const nov_map_state *m, const nov_i16 *links);

#ifdef __cplusplus
}
#endif

#endif /* NOV_MAP_H */
