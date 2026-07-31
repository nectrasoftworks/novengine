#include "nov_map.h"
#include "nov_govt.h"

#include <math.h>
#include <string.h>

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
}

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
        *out_x = cx + (int)floorf((float)(gx - m->pan_x) / s + 0.5f);
    }
    if (out_y != NULL) {
        *out_y = cy + (int)floorf((float)(gy - m->pan_y) / s + 0.5f);
    }
}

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

int nov_map_zoom_in(nov_map_state *m)
{
    if (m == NULL || m->scale <= NOV_MAP_SCALE_MIN) {
        return 0;
    }
    m->scale *= NOV_MAP_ZOOM_IN_MUL;
    return 1;
}

int nov_map_zoom_out(nov_map_state *m)
{
    if (m == NULL || m->scale >= NOV_MAP_SCALE_MAX) {
        return 0;
    }
    m->scale *= NOV_MAP_ZOOM_OUT_MUL;
    return 1;
}

int nov_map_names_visible(const nov_map_state *m)
{
    return (m != NULL && m->scale <= NOV_MAP_NAME_SCALE) ? 1 : 0;
}

float nov_map_zoom_percent(const nov_map_state *m)
{
    if (m == NULL || m->scale <= 0.0f) {
        return 100.0f;
    }
    return 100.0f / m->scale;
}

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

nov_i16 nov_map_dest_syst(const nov_map_state *m, const nov_i16 *links)
{
    if (m == NULL || links == NULL || m->nav_mode != NOV_NAV_HYPER ||
        m->nav_index < 0 || m->nav_index >= 16) {
        return -1;
    }
    return links[m->nav_index];
}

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
    w = (int)(v + 0.5);
    if (w < 1) {
        w = 1;
    }
    if (w > 255) {
        w = 255;
    }
    return w;
}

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

static char lower_ascii(char c)
{
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

int nov_map_name_matches(const char *name, const char *prefix)
{
    size_t i;

    if (name == NULL || prefix == NULL || prefix[0] == '\0') {
        return 0;
    }
    for (i = 0; prefix[i] != '\0'; i++) {
        if (name[i] == '\0') {
            return 0;
        }
        if (lower_ascii(name[i]) != lower_ascii(prefix[i])) {
            return 0;
        }
    }
    return 1;
}

void nov_map_gate_begin(nov_map_state *m, const nov_i16 *dests, int count)
{
    int i;

    if (m == NULL) {
        return;
    }
    /* PE clears +0x6a / +0x6c before opening the dialog in gate mode. */
    m->nav_mode = NOV_NAV_OFF;
    m->nav_index = -1;
    m->gate_mode = 1;
    m->gate_count = 0;
    for (i = 0; i < 8; i++) {
        m->gate_dests[i] = -1;
    }
    if (dests == NULL) {
        return;
    }
    for (i = 0; i < count && i < 8; i++) {
        if (dests[i] >= 0) {
            m->gate_dests[m->gate_count++] = dests[i];
        }
    }
}

void nov_map_gate_end(nov_map_state *m)
{
    if (m == NULL) {
        return;
    }
    m->gate_mode = 0;
    m->gate_count = 0;
}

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
    m->nav_index = -1;
    return 0;
}

void nov_map_route_clear(nov_map_state *m)
{
    if (m == NULL) {
        return;
    }
    m->route_len = 0;
}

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

void nov_map_route_commit(nov_map_state *m, const nov_i16 *links)
{
    if (m == NULL || m->route_len <= 0) {
        return;
    }
    /* PE FUN_004a8080: the first hop becomes the hyperspace destination. */
    nov_map_select(m, m->route[0], links);
}

int nov_map_route_arrive(nov_map_state *m,
                         nov_i16 syst_id,
                         const nov_i16 *links)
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
        nov_map_route_commit(m, links);
    } else {
        /* Course complete: the destination is reached, so clear it. */
        m->nav_index = -1;
    }
    return 1;
}

