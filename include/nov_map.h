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

/*
 * DITL 2000 item numbers (1-based), from the shipped resource. The dialog
 * is 601x513 with PICT 8509 as its chrome; every item is a userItem the PE
 * draws itself.
 */
enum {
    NOV_MAP_ITEM_DONE = 1,
    NOV_MAP_ITEM_INFOBAR = 2,
    NOV_MAP_ITEM_CANVAS = 3,
    NOV_MAP_ITEM_ZOOM_OUT = 4,
    NOV_MAP_ITEM_ZOOM_IN = 5,
    NOV_MAP_ITEM_PANEL = 6,
    NOV_MAP_ITEM_CLEAR_ROUTE = 8,
    NOV_MAP_ITEM_BORDERS = 9,
    NOV_MAP_ITEM_FIND = 10
};

#define NOV_MAP_DLOG 2000
#define NOV_MAP_PICT 8509

/* Route planning: shift-click appends, up to this many hops. */
#define NOV_MAP_ROUTE_MAX 32

typedef struct nov_map_state {
    float   scale;
    nov_i16 pan_x; /* galaxy point pinned to the canvas centre */
    nov_i16 pan_y;
    nov_i16 selected; /* system id under the cursor/brackets, or -1 */
    int     show_borders;
    /*
     * The border raster's coarse-to-fine state (PE DAT_007dcf8e step and
     * DAT_007dcf46 done flag). The PE rasterizes at 1/8 resolution first
     * so the map appears at once, then halves the step each pass — 8, 4,
     * 2, 1 — until the raster is exact, and stops recomputing. Any pan,
     * zoom or re-toggle restarts it at 8 (FUN_004a9d10).
     */
    int     border_step;
    int     border_done;
    /* Destination selection, mirroring ship +0x6a / +0x6c. */
    int     nav_mode;
    int     nav_index;
    /*
     * Plotted route. PE keeps up to 32 hops (DAT_00735404); on closing the
     * map, hop 1 becomes the jump destination.
     */
    nov_i16 route[NOV_MAP_ROUTE_MAX];
    int     route_len;
    /*
     * Hypergate mode (PE DAT_007354a6). Entered by landing on a stellar
     * with spöb flags2 0x1000: the same map dialog, but links are dimmed,
     * routes are not drawn, and picking a destination sets nav mode 4 with
     * a SYSTEM index rather than a hyperlink index. `gate_dests` holds the
     * gate's targets (spöb +0x47e, up to 8).
     */
    int     gate_mode;
    nov_i16 gate_dests[8];
    int     gate_count;
} nov_map_state;

void nov_map_init(nov_map_state *m);

/*
 * Galaxy point -> canvas pixel. `cx`/`cy` are the canvas centre, which the
 * PE computes as left + ((right - left) + 1) >> 1.
 *
 * PE: FUN_004a8100 [MapDrawSpace] — match.
 */
void nov_map_project(const nov_map_state *m,
                     int cx,
                     int cy,
                     int gx,
                     int gy,
                     int *out_x,
                     int *out_y);

/*
 * Canvas pixel -> galaxy point (the inverse, for click hit-testing).
 *
 * PE: none — the PE hit-tests forward, never inverting the transform.
 */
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
 *
 * PE: 004a74f0 [MapFilter, no Ghidra function symbol] — match.
 */
/*
 * Restart the border raster at its coarsest step. Called whenever what
 * the raster depends on moves: a pan, a zoom, or the Show Borders
 * toggle going back on.
 *
 * PE: FUN_004a9d10 [BorderRasterRestart] — match (its step 8, cleared
 * done flag and invalidated cache).
 */
void nov_map_borders_restart(nov_map_state *m);

/*
 * Advance one refinement pass: returns the step to rasterize at now,
 * and halves it for next time. Returns 1 once the raster is exact, and
 * keeps returning 1 without further work after that.
 *
 * PE: FUN_004a9d50 [BorderRasterPass] — match, its step clamp and the
 * halving its caller drives.
 */
int nov_map_borders_step(nov_map_state *m);

int nov_map_zoom_in(nov_map_state *m);
int nov_map_zoom_out(nov_map_state *m);

/* Are names drawn at this zoom? PE: FUN_004a8100 — subset. */
int nov_map_names_visible(const nov_map_state *m);

/* Zoom percentage, 1 / scale. PE: FUN_004a51f0 — close (debug only). */
float nov_map_zoom_percent(const nov_map_state *m);

/*
 * Cycle the hyperspace destination over the current system's link list,
 * as Tab does both on the map and in flight. `links` is the 16-entry
 * hyperlink array; entries below 0 are empty. `dir` is +1 or -1. Sets
 * nav_mode to NOV_NAV_HYPER and nav_index to the chosen slot, or leaves
 * the mode off when the system has no links.
 *
 * PE: 004a78b6 [MapFilter Tab branch] — close, forward only in the PE.
 */
void nov_map_cycle_dest(nov_map_state *m, const nov_i16 *links, int dir);

/*
 * Select a system: if it is one of the current system's links, record it
 * as the hyperspace destination; otherwise clear the destination but keep
 * the system highlighted (the PE writes nav_index = -1).
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, its click branch.
 */
void nov_map_select(nov_map_state *m,
                    nov_i16 syst_id,
                    const nov_i16 *links);

/* The destination system id, or -1. PE: none — an accessor. */
nov_i16 nov_map_dest_syst(const nov_map_state *m, const nov_i16 *links);

/*
 * Route planning. Appending a hop that is already the last one is a no-op;
 * the route is capped at NOV_MAP_ROUTE_MAX. nov_map_route_commit turns the
 * first hop into the jump destination, which is what the PE does when the
 * map closes.
 *
 * PE: FUN_004a3aa0 [MapDialog] + FUN_004a8080 [RouteToNavTarget] — subset.
 */
/*
 * Political-boundary splat radius for one system, in canvas pixels
 * (PE FUN_004aa070). A government marked "minor" in Flags2 projects a
 * smaller boundary; one flagged as contributing none is skipped by the
 * caller. The radius grows as you zoom in because it is divided by SCALE.
 *
 * PE: FUN_004aa070 [border splat] — match.
 */
float nov_map_border_radius(float scale, nov_u16 govt_flags2);

/*
 * Cell size of the boundary raster. PE refines progressively from coarse
 * to 1; we rasterise at the final 2x2 in one pass.
 *
 * PE: FUN_004aa620 [BordersBlit] — close, one pass instead of a refine.
 */
#define NOV_MAP_BORDER_CELL 2

/*
 * Each raster cell keeps up to four government entries, one per alliance
 * group (PE 004aa25e: the incoming government is merged into the first
 * slot it is allied with, keeping the larger weight; otherwise it takes a
 * free slot). The cell is painted from whichever slot ends up strongest.
 *
 * PE: 004aa25e [slot merge] — match.
 */
#define NOV_MAP_BORDER_SLOTS 4

/*
 * Influence weight of one system over one cell, from the squared distance
 * and squared radius (PE 004aa34a / 004aa3a0):
 *   w = round((r2 - d2) * K * SCALE) clamped to [1, 255]
 * with K = 0.4 for a "minor" government and 0.2 otherwise
 * (_DAT_00575a48 / _DAT_00575a50, both verified doubles). Returns 0 when
 * the cell is outside the disc.
 *
 * PE: FUN_004aa070 [border splat] — match.
 */
int nov_map_border_weight(int d2, int r2, float scale, nov_u16 govt_flags2);

/*
 * Brightness the winning slot's theme colour is painted at (PE 004aa850):
 * component * weight * 0.5, normalised here to a 0..1 factor.
 *
 * PE: FUN_004aa620 [BordersBlit] — match.
 */
float nov_map_border_shade(int weight);

/*
 * System Finder match (DLOG 3005): case-insensitive prefix. An empty
 * prefix matches nothing, so pressing Find on an empty field is a no-op.
 *
 * PE: FUN_004aab30 [SystemFinder] — subset, longest-prefix in the PE.
 */
int nov_map_name_matches(const char *name, const char *prefix);

/*
 * Enter or leave hypergate mode. On entry the nav selection is cleared, as
 * PE FUN_00456480 does before opening the dialog.
 *
 * PE: FUN_00456480 [HypergateUse] — subset.
 */
void nov_map_gate_begin(nov_map_state *m,
                        const nov_i16 *dests,
                        int count);
void nov_map_gate_end(nov_map_state *m);

/*
 * Select in hypergate mode: only one of the gate's own destinations is
 * accepted, and it sets nav mode 4 with the system id itself.
 *
 * PE: FUN_004a3aa0 [MapDialog] — match, its hypergate click branch.
 */
int nov_map_gate_select(nov_map_state *m, nov_i16 syst_id);

void nov_map_route_clear(nov_map_state *m);
int nov_map_route_add(nov_map_state *m, nov_i16 syst_id);
struct nov_galaxy;
struct nov_store;
void nov_map_route_commit(nov_map_state *m,
                          const nov_i16 *links,
                          const struct nov_galaxy *g,
                          const struct nov_store *store);

/*
 * Arriving in `syst_id` consumes the leading hop of a plotted route and
 * re-commits, so the next jump continues the same course. Returns 1 when
 * a hop was consumed. `links` are the new system's hyperlinks.
 *
 * PE: FUN_004a7e80 [RouteCompact] — close.
 */
int nov_map_route_arrive(nov_map_state *m,
                         nov_i16 syst_id,
                         const nov_i16 *links,
                         const struct nov_galaxy *g,
                         const struct nov_store *store);

#ifdef __cplusplus
}
#endif

#endif /* NOV_MAP_H */
