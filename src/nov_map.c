#include "nov_map.h"

#include "nov_galaxy.h"
#include "nov_govt.h"

#include <math.h>
#include <string.h>

void nov_map_borders_restart(nov_map_state *m);

/*
 * Fresh map state at the PE's opening zoom, nothing selected.
 *
 * PE: none — the PE has no init: SCALE, pan and the route live in .data
 * and persist across sessions (docs/re/map.md §2).
 */
void nov_map_init(nov_map_state *m)
{
    if (m == NULL) {
        return;
    }
    memset(m, 0, sizeof(*m));
    m->scale = NOV_MAP_SCALE_INIT;
    m->selected = -1;
    m->nav_mode = NOV_NAV_OFF;
    m->nav_index = -1;
    nov_map_borders_restart(m);
}

/*
 * The one transform the whole map is built on: centre + (v - pan) / SCALE.
 *
 * PE: FUN_004a8100 [MapDrawSpace] — match; the same expression appears in
 * FUN_004a3aa0 and FUN_004a51f0 (docs/re/map.md §2). The cast TRUNCATES
 * toward zero (x87 FIST idiom), it does not round to nearest. #51.
 */
void nov_map_project(const nov_map_state *m,
                     int cx,
                     int cy,
                     int gx,
                     int gy,
                     int *out_x,
                     int *out_y)
{
    float s;

    if (m == NULL) {
        return;
    }
    /* PE sanity floor: a non-positive scale is forced to 1.0. */
    s = (m->scale > 0.0f) ? m->scale : 1.0f;
    if (out_x != NULL) {
        *out_x = cx + (int)((float)(gx - m->pan_x) / s);
    }
    if (out_y != NULL) {
        *out_y = cy + (int)((float)(gy - m->pan_y) / s);
    }
}

/*
 * The inverse, for drag panning.
 *
 * PE: none — the PE never inverts the transform: it hit-tests by
 * projecting every system and testing a 20x20 box, and pans by scaling the
 * mouse delta directly (docs/re/map.md §2, §6.1).
 */
void nov_map_unproject(const nov_map_state *m,
                       int cx,
                       int cy,
                       int sx,
                       int sy,
                       int *out_gx,
                       int *out_gy)
{
    float s;

    if (m == NULL) {
        return;
    }
    s = (m->scale > 0.0f) ? m->scale : 1.0f;
    if (out_gx != NULL) {
        *out_gx = m->pan_x + (int)floorf((float)(sx - cx) * s + 0.5f);
    }
    if (out_gy != NULL) {
        *out_gy = m->pan_y + (int)floorf((float)(sy - cy) * s + 0.5f);
    }
}

/*
 * PE: FUN_004a9d10 [BorderRasterRestart] — match.
 */
void nov_map_borders_restart(nov_map_state *m)
{
    if (m == NULL) {
        return;
    }
    m->border_step = 8; /* the PE's own coarsest step */
    m->border_done = 0;
}

/*
 * PE: FUN_004a9d50 [BorderRasterPass] — close (settled from the
 * disassembly, #79). The raster loops walk the 0x35c x 0x200 border
 * grid at stride DAT_007dcf8e (the step), clamp the step up to 1 when
 * it drops below (004aa040), and set the pass flag DAT_007dcf46 at the
 * end of EVERY pass (004aa038) — the step is NOT halved anywhere inside
 * this function. Our coarse-to-fine 8/4/2/1 schedule halves the step
 * here and stops at 1; the PE reaches the same fine grid but drives the
 * step from its caller. The visible reveal is the same.
 */
int nov_map_borders_step(nov_map_state *m)
{
    int step;

    if (m == NULL) {
        return 1;
    }
    if (m->border_done) {
        return 1;
    }
    step = m->border_step;
    if (step < 1) {
        step = 1; /* the PE clamps the step up before using it */
    }
    if (step <= 1) {
        m->border_step = 1;
        m->border_done = 1;
        return 1;
    }
    m->border_step = step / 2;
    return step;
}

/*
 * One notch in, DITL item 5.
 *
 * PE: 004a74f0 [MapFilter, no Ghidra function symbol] — match, the gate
 * at 004a74f1 refuses the step at or below 0.5 (docs/re/map.md §2).
 */
int nov_map_zoom_in(nov_map_state *m)
{
    if (m == NULL || m->scale <= NOV_MAP_SCALE_MIN) {
        return 0;
    }
    m->scale *= NOV_MAP_ZOOM_IN_MUL;
    nov_map_borders_restart(m);
    return 1;
}

/*
 * One notch out, DITL item 4.
 *
 * PE: 004a74f0 [MapFilter, no Ghidra function symbol] — match, refused at
 * or above 2.0, which is what makes exactly seven levels.
 */
int nov_map_zoom_out(nov_map_state *m)
{
    if (m == NULL || m->scale >= NOV_MAP_SCALE_MAX) {
        return 0;
    }
    m->scale *= NOV_MAP_ZOOM_OUT_MUL;
    nov_map_borders_restart(m);
    return 1;
}

/*
 * The zoom half of the name-visibility gate.
 *
 * PE: FUN_004a8100 [MapDrawSpace] — subset, the PE also draws the selected
 * system's name above the threshold, and drops the point size by 2 there
 * (docs/re/map.md §3.3 item 9); the caller applies the selected case.
 */
int nov_map_names_visible(const nov_map_state *m)
{
    return (m != NULL && m->scale <= NOV_MAP_NAME_SCALE) ? 1 : 0;
}

/*
 * SCALE as the Bible's percentage: 42.1 % .. 237.0 %.
 *
 * PE: FUN_004a51f0 [MapDraw] — close, the PE computes trunc(1000 / SCALE)
 * and only shows it in debug mode, in place of the date.
 */
float nov_map_zoom_percent(const nov_map_state *m)
{
    if (m == NULL || m->scale <= 0.0f) {
        return 100.0f;
    }
    /*
     * Truncated. The PE's conversion at 004a51f0 is the x87 idiom, not a
     * round — the same misreading that produced four earlier findings —
     * so 1000/SCALE of 177.7 displays as 177.
     */
    return (float)(int)(100.0f / m->scale);
}

/*
 * Tab / backslash: step the hyperspace destination over the current
 * system's link list, the same key on the map and in flight.
 *
 * PE: 004a78b6 [MapFilter Tab branch] — close, the PE cycles the raw
 * slot 0..15 and skips entries that fail SystResolve; we pre-compact the
 * live slots, which comes to the same order. Forward only in the PE
 * (docs/re/map.md §6.2).
 */
void nov_map_cycle_dest(nov_map_state *m, const nov_i16 *links, int dir)
{
    int count = 0;
    int order[16];
    int i;
    int at = -1;

    if (m == NULL || links == NULL) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (links[i] >= 0) {
            if (m->nav_index == i) {
                at = count;
            }
            order[count++] = i;
        }
    }
    if (count == 0) {
        /* Nothing to jump to: the nav system has no destination. */
        m->nav_mode = NOV_NAV_OFF;
        m->nav_index = -1;
        return;
    }
    if (at < 0) {
        at = (dir >= 0) ? -1 : 0;
    }
    at = (at + (dir >= 0 ? 1 : count - 1)) % count;
    m->nav_mode = NOV_NAV_HYPER;
    m->nav_index = order[at];
}

/*
 * Click-select: highlight the system and, when it is one of the current
 * system's links, make it the jump destination.
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, the no-shift branch at 004a4247 /
 * 004a4218. The PE also suppresses the +0x6a/+0x6c write while landed and
 * marks the HUD dirty (docs/re/map.md §6.1).
 */
void nov_map_select(nov_map_state *m, nov_i16 syst_id, const nov_i16 *links)
{
    int i;

    if (m == NULL) {
        return;
    }
    m->selected = syst_id;
    if (links == NULL) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (links[i] == syst_id && syst_id >= 0) {
            m->nav_mode = NOV_NAV_HYPER;
            m->nav_index = i;
            return;
        }
    }
    /*
     * PE keeps the highlight but clears the destination when the clicked
     * system is not reachable from here.
     */
    m->nav_index = -1;
}

/*
 * The destination link index resolved back to a system id.
 *
 * PE: none — an accessor over what the PE keeps directly on the player
 * ship at +0x6a / +0x6c.
 */
nov_i16 nov_map_dest_syst(const nov_map_state *m, const nov_i16 *links)
{
    if (m == NULL || links == NULL || m->nav_mode != NOV_NAV_HYPER ||
        m->nav_index < 0 || m->nav_index >= 16) {
        return -1;
    }
    return links[m->nav_index];
}

/*
 * How far one system's government reaches, in canvas pixels.
 *
 * PE: FUN_004aa070 [per-system border splat] — match.
 */
float nov_map_border_radius(float scale, nov_u16 govt_flags2)
{
    float s = (scale > 0.0f) ? scale : 1.0f;

    /*
     * PE: 11.0 / SCALE + 9 for a "minor" government, else 22.0 / SCALE + 12
     * (_DAT_00575a38 and _DAT_00575a40, both verified doubles).
     */
    if ((govt_flags2 & NOV_GOVT2_MINOR_BORDER) != 0u) {
        return 11.0f / s + 9.0f;
    }
    return 22.0f / s + 12.0f;
}

/*
 * Influence of one system over one raster cell.
 *
 * PE: FUN_004aa070 [border splat, 004aa34a / 004aa3a0] — match.
 */
int nov_map_border_weight(int d2, int r2, float scale, nov_u16 govt_flags2)
{
    double k;
    double v;
    int w;

    if (d2 > r2) {
        return 0; /* the splat is a disc, not its bounding box */
    }
    k = ((govt_flags2 & NOV_GOVT2_MINOR_BORDER) != 0u) ? 0.4 : 0.2;
    v = (double)(r2 - d2) * k * (double)((scale > 0.0f) ? scale : 1.0f);
    w = (int)v; /* PE FIST truncate, not round */
    if (w < 1) {
        w = 1;
    }
    if (w > 255) {
        w = 255;
    }
    return w;
}

/*
 * Brightness the winning government's theme colour is painted at.
 *
 * PE: FUN_004aa620 [BordersBlit] — match, expressed as a 0..1 factor on an
 * 8-bit component instead of the PE's 16-bit channel.
 */
float nov_map_border_shade(int weight)
{
    float f;

    if (weight <= 0) {
        return 0.0f;
    }
    /*
     * PE multiplies the government's colour component by weight * 0.5 and
     * stores it back into a 16-bit channel, so a full-strength cell lands
     * at about half the theme colour. Expressed here as a factor on the
     * 8-bit component.
     */
    f = (float)weight * 0.5f / 255.0f;
    if (f > 1.0f) {
        f = 1.0f;
    }
    return f;
}

/*
 * PE: none — ASCII case fold; the PE folds through the locale table
 * FUN_004d6230 before matching (docs/re/map.md §11).
 */
static char lower_ascii(char c)
{
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

/*
 * One [a-z0-9] character of `s` from `*i` on, or 0 at the end.
 *
 * PE: FUN_004aab30 — subset, its per-character filter.
 */
static char alnum_next(const char *s, size_t *i)
{
    while (s[*i] != '\0') {
        char c = lower_ascii(s[*i]);

        (*i)++;
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            return c;
        }
    }
    return '\0';
}

/*
 * Does `name` start with `prefix`, ignoring case and everything outside
 * [a-z0-9]?
 *
 * The strip applies to BOTH sides. FUN_004aab30 walks the system's own
 * name a character at a time and keeps only those in [a-z0-9] before
 * comparing — 298 of the 545 shipped systems carry a space, hyphen or
 * apostrophe ("Tau Ceti", "Barnard's Star", "HJG-1034"), so comparing
 * the raw name meant any query spanning a word break found nothing.
 *
 * PE: FUN_004aab30 [SystemFinder] — subset, the strip and a whole-prefix
 * test; the PE measures the longest common prefix instead.
 */
int nov_map_name_matches(const char *name, const char *prefix)
{
    size_t ni = 0;
    size_t pi = 0;

    if (name == NULL || prefix == NULL || prefix[0] == '\0') {
        return 0;
    }
    for (;;) {
        char pc = alnum_next(prefix, &pi);
        char nc;

        if (pc == '\0') {
            return 1; /* the whole query matched */
        }
        nc = alnum_next(name, &ni);
        if (nc == '\0' || nc != pc) {
            return 0;
        }
    }
}

/*
 * Enter hypergate mode with the gate's targets.
 *
 * PE: FUN_00456480 [HypergateUse] — subset, the entry half: clear
 * +0x6a/+0x6c, set DAT_007354a6 and DAT_007354ce, then open the same map
 * dialog. The teleport on the way out is the caller's (docs/re/map.md §8).
 */
int nov_map_gate_begin(nov_map_state *m, const nov_i16 *dests, int count)
{
    int i;

    if (m == NULL) {
        return -1;
    }
    /* PE clears +0x6a / +0x6c before opening the dialog in gate mode. */
    m->nav_mode = NOV_NAV_OFF;
    m->nav_index = -1;
    m->gate_count = 0;
    for (i = 0; i < 8; i++) {
        m->gate_dests[i] = -1;
    }
    if (dests != NULL) {
        for (i = 0; i < count && i < 8; i++) {
            if (dests[i] >= 0) {
                m->gate_dests[m->gate_count++] = dests[i];
            }
        }
    }
    /*
     * The PE returns -1 WITHOUT entering gate mode when the gate has no
     * in-range destination (FUN_0046ebb0) — it does not open an empty
     * mode. We used to set gate_mode with a zero count.
     */
    if (m->gate_count == 0) {
        return -1;
    }
    m->gate_mode = 1;
    return 0;
}

/*
 * Leave hypergate mode.
 *
 * PE: FUN_00456480 [HypergateUse] — subset, the exit half: DAT_007354a6 =
 * 0, DAT_007354ce = -1.
 */
void nov_map_gate_end(nov_map_state *m)
{
    if (m == NULL) {
        return;
    }
    m->gate_mode = 0;
    m->gate_count = 0;
}

/*
 * Click-select while in gate mode: only the gate's own targets take.
 *
 * PE: FUN_004a3aa0 [MapDialog] — match, the hypergate branch of the click
 * handler: a target sets +0x6a = 4 with the system index, anything else
 * clears both fields (docs/re/map.md §6.1).
 */
int nov_map_gate_select(nov_map_state *m, nov_i16 syst_id)
{
    int i;

    if (m == NULL || !m->gate_mode) {
        return 0;
    }
    m->selected = syst_id;
    for (i = 0; i < m->gate_count; i++) {
        if (m->gate_dests[i] == syst_id) {
            /* Nav mode 4 carries the system index, not a link index. */
            m->nav_mode = NOV_NAV_HYPERGATE;
            m->nav_index = syst_id;
            return 1;
        }
    }
    /* A miss clears the whole nav selection, not just the index. */
    m->nav_mode = NOV_NAV_OFF;
    m->nav_index = -1;
    return 0;
}

/*
 * Drop the plotted route (DITL item 8, or shift-clicking the current
 * system).
 *
 * PE: FUN_004a3aa0 [MapDialog] — match; the PE fills DAT_00735404 with -1
 * and clears the DAT_007dc744 flag that enables the button.
 */
void nov_map_route_clear(nov_map_state *m)
{
    if (m == NULL) {
        return;
    }
    m->route_len = 0;
}

/*
 * Append a hop, as shift-click does.
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, the shift branch. The PE also
 * pops the tail when you shift-click it, and requires the new system to be
 * linked to the tail; the caller does both (docs/re/map.md §6.1).
 */
int nov_map_route_add(nov_map_state *m, nov_i16 syst_id)
{
    if (m == NULL || syst_id < 0 || m->route_len >= NOV_MAP_ROUTE_MAX) {
        return 0;
    }
    if (m->route_len > 0 && m->route[m->route_len - 1] == syst_id) {
        return 0;
    }
    m->route[m->route_len++] = syst_id;
    return 1;
}

/*
 * Turn the route's first hop into the jump destination, which the PE does
 * as the map closes.
 *
 * Two things the old version got wrong, both visible in the anchor:
 *
 *   sVar1 = FUN_0046b920(DAT_00735406);          // resolve the head
 *   ...
 *   sVar2 = links[i];
 *   if (sVar2 != -1 && (sVar2 = FUN_0046b920(sVar2), sVar2 == sVar1)) {
 *     player[0x6a] = 3; player[0x6c] = i; DAT_00596d20 = 1; return;
 *   }
 *
 * BOTH sides go through SystResolve, so a hop that names a non-head
 * member of a duplicate group still matches its neighbour. And on no
 * match the function writes NOTHING — it does not clear the destination
 * and it never touches the selection. Routing through nov_map_select
 * did both: it set `selected`, which the PE does not do here, and it
 * cleared nav_index while leaving nav_mode at HYPER, a state the
 * original cannot produce.
 *
 * `g` and `store` may be NULL, in which case ids compare raw.
 *
 * PE: FUN_004a8080 [RouteToNavTarget] — match.
 */
void nov_map_route_commit(nov_map_state *m,
                          const nov_i16 *links,
                          const nov_galaxy *g,
                          const nov_store *store)
{
    int want;
    int i;

    if (m == NULL || m->route_len <= 0 || links == NULL) {
        return;
    }
    want = nov_galaxy_resolve(g, store, m->route[0]);
    if (want < 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        int got;

        if (links[i] < 0) {
            continue;
        }
        got = nov_galaxy_resolve(g, store, links[i]);
        if (got >= 0 && got == want) {
            m->nav_mode = NOV_NAV_HYPER;
            m->nav_index = i;
            return;
        }
    }
    /* No match: the PE leaves every field alone. */
}

/*
 * Arriving in a system consumes the leading hop and re-commits, so the
 * next jump continues the same course.
 *
 * PE: FUN_004a7e80 [RouteCompact] — close, the PE drops leading -1 entries
 * from a fixed 32-slot array (whose slot 0 is the CURRENT system) on the
 * next map open rather than shifting on arrival; the visible effect is
 * the same. The PE's second arm — wipe the whole route when its slot 1
 * is -1 — is measured against that current-included layout, which our
 * hops-only array does not share, so porting it verbatim would drop a
 * live final destination a hop early; left as it stands.
 */
int nov_map_route_arrive(nov_map_state *m,
                         nov_i16 syst_id,
                         const nov_i16 *links,
                         const nov_galaxy *g,
                         const nov_store *store)
{
    int i;

    if (m == NULL || m->route_len <= 0 || m->route[0] != syst_id) {
        return 0;
    }
    for (i = 1; i < m->route_len; i++) {
        m->route[i - 1] = m->route[i];
    }
    m->route_len--;
    if (m->route_len > 0) {
        nov_map_route_commit(m, links, g, store);
    } else {
        /* Course complete: the destination is reached, so clear it. */
        m->nav_index = -1;
    }
    return 1;
}

