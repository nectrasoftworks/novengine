/*
 * novengine map screens: the hyperspace destination overlay and the
 * full-screen galaxy chart (PE dialog 2000), carved out of main.c.
 * App layer — links only into novengine.
 */
#include "nov_app.h"
#include "nov_cicn.h"

#include "nov_legal.h"
#include "nov_mapinfo.h"
#include "nov_misn.h"
#include "nov_strl.h"
#include "nov_trade.h"
#include "nov_font.h"
#include "nov_dominate.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

/*
 * The system finder, the PE's way: the typed text is stripped to
 * [a-z0-9], every KNOWN system's name likewise, and the winner is the
 * candidate sharing the LONGEST common prefix with the query — ties go
 * to the shorter name — with a beep instead of a selection when the
 * best prefix is under two characters.
 *
 * PE: FUN_004aab30 [SystemFinder, DLOG 3005] — match
 * (docs/re/map.md §11).
 */
static int find_strip(const char *in, char *out, size_t out_sz)
{
    size_t n = 0;

    for (; *in != '\0' && n + 1 < out_sz; in++) {
        char c = *in;

        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            out[n++] = c;
        }
    }
    out[n] = '\0';
    return (int)n;
}

/* PE: none — drives the map find box over our own nov_map_state. */
void map_find_apply(nov_map_state *m,
                           const nov_galaxy *gal,
                           const char *text,
                           const nov_i16 *links)
{
    char q[64];
    int i;
    int best = -1;
    int best_len = 0;
    int best_name = 0;

    if (m == NULL || gal == NULL || text == NULL) {
        return;
    }
    if (find_strip(text, q, sizeof(q)) == 0) {
        return;
    }
    for (i = 0; i < gal->count; i++) {
        char nm[64];
        int nl;
        int cl = 0;

        if (!gal->sys[i].visited) {
            continue; /* you cannot find what you have not heard of */
        }
        nl = find_strip(gal->sys[i].name, nm, sizeof(nm));
        while (q[cl] != '\0' && nm[cl] != '\0' && q[cl] == nm[cl]) {
            cl++;
        }
        if (cl > best_len || (cl == best_len && best >= 0 && nl < best_name)) {
            best = i;
            best_len = cl;
            best_name = nl;
        }
    }
    if (best < 0 || best_len < 2) {
        printf("\a");
        printf("No known system matches \"%s\".\n", text);
        return;
    }
    nov_map_select(m, gal->sys[best].id, links);
    m->pan_x = gal->sys[best].gx;
    m->pan_y = gal->sys[best].gy;
    printf("Found %s.\n", gal->sys[best].name);
}


/*
 * Which system a stellar belongs to, for the mission markers.
 *
 * PE: none — the PE reads the stellar's own system field (spöb +0x14)
 * inline while collecting mission systems (docs/re/map.md §7).
 */
nov_i16 map_spob_syst(const nov_galaxy *g, nov_i16 spob_id)
{
    int idx = (int)spob_id - 128;

    if (g == NULL || idx < 0 || idx >= 0x800) {
        return -1;
    }
    return g->spob_syst[idx];
}

/*
 * Does the player hold a dominated stellar in this system? Feeds the map
 * dot's bright-green case.
 *
 * PE: none — the PE walks the system's stellars testing spöb +0x46 inside
 * SystemDotColor (FUN_00466260, docs/re/map.md §5); we track one system.
 */
int map_dominated_syst(nov_i16 syst_id)
{
    return g_dominated_syst >= 0 && syst_id == g_dominated_syst;
}


/*
 * What happens when the player's ship is destroyed. Bible ModType 11
 * "escape pod": the player survives. dësc 13999 is documented as "the
 * message shown after the player uses an escape pod".
 *
 * Returns 1 when the pod was used.
 */

/*
 * System name for map/HUD readouts; "Unexplored System" when unknown.
 *
 * PE: none — a helper; the PE substitutes STR# 2002 0x136 "<Unknown>" or
 * 0x15a "Unexplored System" at each readout in turn (docs/re/map.md §9).
 */
const char *map_syst_name(const nov_galaxy *g, nov_i16 id)
{
    int i = nov_galaxy_find(g, id);

    if (i < 0) {
        return "Unexplored System";
    }
    return g->sys[i].visited ? g->sys[i].name : "Unexplored System";
}

/*
 * The app's resource store. Reached through a function so the extern
 * stays inside a scope that has no `store` parameter of its own — this
 * file has several, and a file-scope extern would shadow them all.
 *
 * PE: none — C scoping plumbing.
 */
static const nov_store *map_store(void)
{
    extern nov_store store;

    return &store;
}

/*
 * A mission marker (cicn 15000 travel / 15001 return), cached one per id.
 * `right_align` places it by its right edge, since the return marker sits
 * to the right of the dot.
 *
 * PE: FUN_004a8100 [MapDrawSpace] — subset, the marker blit only: cicn
 * 15000 at (x-16, y-16)-(x, y) and 15001 at (x, y-16)-(x+16, y). The PE
 * loads both once in FUN_004ad960 (docs/re/map.md §7).
 */
static void map_draw_marker(SDL_Renderer *rr,
                            const nov_store *st,
                            nov_i16 id,
                            int x,
                            int y,
                            int right_align)
{
    static SDL_Texture *mk_tex[2];
    static int tw[2];
    static int th[2];
    static int tried[2];
    int slot = (id == 15000) ? 0 : 1;
    SDL_Rect d;

    if (st == NULL) {
        return;
    }
    if (!tried[slot]) {
        nov_image img;

        tried[slot] = 1;
        if (nov_cicn_load(&img, st, id) == NOV_OK) {
            mk_tex[slot] = image_texture(rr, &img);
            tw[slot] = img.width;
            th[slot] = img.height;
            nov_image_free(&img);
        }
    }
    if (mk_tex[slot] == NULL) {
        return;
    }
    d.w = tw[slot];
    d.h = th[slot];
    d.x = right_align ? x : x - d.w;
    d.y = y - d.h;
    SDL_RenderCopy(rr, mk_tex[slot], NULL, &d);
}

/* Government table; a PE global too, and needed by the rank price lookup. */

/* PE: none — resets the engine-only destination list, see below. */
void hyper_dests_clear(hyper_dests *hd)
{
    if (hd == NULL) {
        return;
    }
    memset(hd, 0, sizeof(*hd));
}

/*
 * Resolve the current system's 16 hyperlinks into a de-duplicated list of
 * named destinations for the mini map below.
 *
 * PE: none — there is no destination list in the binary. Duplicates are
 * folded by the sÿst group chain (FUN_0046b920), not by name, and the only
 * pickers are Tab and a click on the map (docs/re/map.md §6, §12 row 16).
 */
void hyper_dests_build(hyper_dests *hd,
                              const nov_store *store,
                              const nov_syst *syst)
{
    nov_type t_syst;
    int i;

    hyper_dests_clear(hd);
    if (store == NULL || syst == NULL) {
        return;
    }
    (void)nov_type_parse("syst", &t_syst);

    for (i = 0; i < NOV_SYST_MAX_HYPER && hd->count < NOV_SYST_MAX_HYPER; i++) {
        nov_i16 id = syst->hyperlinks[i];
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_syst dest;
        int j;
        int dupe = 0;

        if (id <= 0) {
            continue;
        }
        /* Skip exact ID duplicates. */
        for (j = 0; j < hd->count; j++) {
            if (hd->id[j] == id) {
                dupe = 1;
                break;
            }
        }
        if (dupe) {
            continue;
        }
        ref = nov_store_find(store, &t_syst, id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_syst_parse(&dest, id, ref->name, blob, (size_t)len) != NOV_OK) {
            continue;
        }
        /* Prefer one entry per system name (130 Sol vs 531 Sol). */
        for (j = 0; j < hd->count; j++) {
            if (strcmp(hd->name[j], dest.name) == 0) {
                dupe = 1;
                break;
            }
        }
        if (dupe) {
            continue;
        }
        hd->id[hd->count] = id;
        hd->gx[hd->count] = dest.galaxy_x;
        hd->gy[hd->count] = dest.galaxy_y;
        snprintf(hd->name[hd->count], sizeof(hd->name[0]), "%.47s", dest.name);
        hd->count++;
    }
    hd->selected = 0;
}






/*
 * Star map. PE dialog 2000 (docs/re/map.md): a fixed 1:SCALE window onto
 * galaxy space panned by (pan_x, pan_y) — not a fit-to-bounds projection —
 * with hollow rings for systems, links drawn from every known system, a
 * cyan blob on the current one and green corner brackets on the selection.
 *
 * PE: FUN_004a51f0 [MapDraw] + FUN_004a8100 [MapDrawSpace] — subset. The
 * draw order, transform, dot rule, border raster and gate arrows are the
 * PE's; still missing is the progressive border refinement.
 */
void draw_galaxy_full(SDL_Renderer *ren,
                             int win_w,
                             int win_h,
                             const nov_galaxy *gal,
                             const nov_nebu_set *nebs,
                             nov_i16 here_id,
                             const nov_map_state *ms,
                             const nov_syst *here,
                             nov_port_ui *pui,
                             const nov_legal *lg,
                             int (*dominated_here)(nov_i16 syst_id),
                             const nov_govt_table *gt,
                             const nov_misn_log *missions,
                             const nov_store *store,
                             const nov_calendar *cal)
{
    SDL_Rect canvas;
    SDL_Rect infobar;
    SDL_Rect panel;
    int framed;
    int cx;
    int cy;
    int i;
    int j;
    int dot_r;
    nov_i16 dest;

    if (gal == NULL || gal->count <= 0 || ms == NULL) {
        return;
    }
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    /*
     * PE dialog 2000: chrome PICT 8509, canvas at DITL item 3, six buttons
     * and two info areas. Without the resource we fall back to the whole
     * window so the map is still usable.
     */
    framed = nov_port_ui_map_frame(
        ren, pui, win_w, win_h, ms->show_borders,
        ms->scale > NOV_MAP_SCALE_MIN, ms->scale < NOV_MAP_SCALE_MAX,
        ms->route_len > 0, &canvas, &infobar, &panel);
    if (!framed) {
        canvas.x = 0;
        canvas.y = 0;
        canvas.w = win_w;
        canvas.h = win_h;
        infobar.w = 0;
        panel.w = 0;
    }
    /* PE centre: left + ((right - left) + 1) >> 1. */
    cx = canvas.x + ((canvas.w + 1) >> 1);
    cy = canvas.y + ((canvas.h + 1) >> 1);
    SDL_RenderSetClipRect(ren, &canvas);
    /* PE picks the bigger dot below the 0.5 "big dots" threshold. */
    dot_r = (ms->scale <= NOV_MAP_SCALE_MIN) ? 5 : 4;
    dest = (here != NULL) ? nov_map_dest_syst(ms, here->hyperlinks) : -1;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    /* Nebulae sit behind everything, in the same transform. */
    if (nebs != NULL) {
        for (i = 0; i < nebs->count; i++) {
            const nov_nebu *n = &nebs->items[i];
            SDL_Rect r;
            int x0;
            int y0;
            int x1;
            int y1;

            nov_map_project(ms, cx, cy, n->x, n->y, &x0, &y0);
            nov_map_project(ms, cx, cy, n->x + n->w, n->y + n->h, &x1, &y1);
            r.x = x0 < x1 ? x0 : x1;
            r.y = y0 < y1 ? y0 : y1;
            r.w = x1 > x0 ? x1 - x0 : x0 - x1;
            r.h = y1 > y0 ? y1 - y0 : y0 - y1;
            if (r.w < 2 || r.h < 2) {
                continue;
            }
            /*
             * Bible: nëbu XPos/YPos/XSize/YSize are map coordinates, and
             * the PE stretches the picture into that rect under the same
             * transform. The set already carries the best size variant.
             */
            if (n->has_image) {
                SDL_Texture *nt = image_texture(ren, &n->image);

                if (nt != NULL) {
                    SDL_SetTextureBlendMode(nt, SDL_BLENDMODE_BLEND);
                    SDL_SetTextureAlphaMod(nt, 150);
                    SDL_RenderCopy(ren, nt, NULL, &r);
                    SDL_DestroyTexture(nt);
                    continue;
                }
            }
            SDL_SetRenderDrawColor(ren, 40, 20, 70, 90);
            SDL_RenderFillRect(ren, &r);
        }
    }

    /*
     * Political boundaries (PE FUN_004aa070 via the Show Borders toggle).
     * Every known, explored, landable system whose government contributes
     * splats a disc of nov_map_border_radius; each raster cell takes the
     * colour of whichever government has the most influence over it.
     */
    if (ms->show_borders && gt != NULL) {
        int cells_w = (canvas.w + NOV_MAP_BORDER_CELL - 1) /
                      NOV_MAP_BORDER_CELL;
        int cells_h = (canvas.h + NOV_MAP_BORDER_CELL - 1) /
                      NOV_MAP_BORDER_CELL;
        /* Two parallel byte planes, exactly as PE keeps them. */
        static unsigned char slot_govt[512 * 512 * NOV_MAP_BORDER_SLOTS];
        static unsigned char slot_w[512 * 512 * NOV_MAP_BORDER_SLOTS];
        /*
         * The coarse-to-fine step (PE 004a9d50): 8 first so the map
         * appears at once, then 4, 2, 1 on the frames that follow. Only
         * every step-th cell is computed; the block-expansion below
         * fills the rest, so the raster is blocky and sharpens. Once
         * exact it stops recomputing until something moves.
         */
        int step = nov_map_borders_step((nov_map_state *)ms);
        int keep = ms->border_done && step == 1;

        if (cells_w > 512) {
            cells_w = 512;
        }
        if (cells_h > 512) {
            cells_h = 512;
        }
        if (!keep) {
        memset(slot_w, 0,
               (size_t)cells_w * (size_t)cells_h * NOV_MAP_BORDER_SLOTS);
        memset(slot_govt, 0,
               (size_t)cells_w * (size_t)cells_h * NOV_MAP_BORDER_SLOTS);

        for (i = 0; i < gal->count; i++) {
            const nov_govt *g;
            float r;
            int r2;
            int sx;
            int sy;
            int c0;
            int c1;
            int rr0;
            int rr1;
            int ccx;
            int ccy;

            if (!gal->sys[i].visited || !gal->sys[i].landable ||
                gal->sys[i].govt < 0) {
                continue;
            }
            g = nov_govt_get(gt, gal->sys[i].govt);
            if (g == NULL || (g->flags2 & NOV_GOVT2_NO_BORDER) != 0u) {
                continue;
            }
            r = nov_map_border_radius(ms->scale, g->flags2);
            r2 = (int)r * (int)r;
            nov_map_project(ms, cx, cy, gal->sys[i].gx, gal->sys[i].gy, &sx,
                            &sy);
            c0 = (sx - (int)r - canvas.x) / NOV_MAP_BORDER_CELL;
            c1 = (sx + (int)r - canvas.x) / NOV_MAP_BORDER_CELL;
            rr0 = (sy - (int)r - canvas.y) / NOV_MAP_BORDER_CELL;
            rr1 = (sy + (int)r - canvas.y) / NOV_MAP_BORDER_CELL;
            if (c0 < 0) {
                c0 = 0;
            }
            if (rr0 < 0) {
                rr0 = 0;
            }
            if (c1 >= cells_w) {
                c1 = cells_w - 1;
            }
            if (rr1 >= cells_h) {
                rr1 = cells_h - 1;
            }
            /* Snap the span to the step grid: only sampled cells. */
            rr0 -= rr0 % step;
            c0 -= c0 % step;
            for (ccy = rr0; ccy <= rr1; ccy += step) {
                for (ccx = c0; ccx <= c1; ccx += step) {
                    int dx = canvas.x + ccx * NOV_MAP_BORDER_CELL - sx;
                    int dy = canvas.y + ccy * NOV_MAP_BORDER_CELL - sy;
                    int w = nov_map_border_weight(dx * dx + dy * dy, r2,
                                                  ms->scale, g->flags2);
                    int base;
                    int sl;
                    int placed = 0;

                    if (w <= 0) {
                        continue;
                    }
                    base = (ccy * cells_w + ccx) * NOV_MAP_BORDER_SLOTS;
                    /*
                     * PE merges into the first slot holding an ALLIED
                     * government, keeping whichever weight is larger; only
                     * if none is allied does it take a free slot. That is
                     * what keeps an alliance drawn as one territory
                     * instead of a patchwork.
                     */
                    for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                        if (slot_w[base + sl] == 0) {
                            continue;
                        }
                        if (!nov_govt_allied(gt, (nov_i16)gal->sys[i].govt,
                                             (nov_i16)slot_govt[base + sl])) {
                            continue;
                        }
                        if (w > (int)slot_w[base + sl]) {
                            slot_w[base + sl] = (unsigned char)w;
                            slot_govt[base + sl] =
                                (unsigned char)gal->sys[i].govt;
                        }
                        placed = 1;
                        break;
                    }
                    if (placed) {
                        continue;
                    }
                    for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                        if (slot_w[base + sl] == 0) {
                            slot_w[base + sl] = (unsigned char)w;
                            slot_govt[base + sl] =
                                (unsigned char)gal->sys[i].govt;
                            break;
                        }
                    }
                }
            }
        }
        /*
         * Expand each sampled cell over its step x step block, clipped
         * to the raster — the PE's own second pass (004a9d50), which is
         * what makes the coarse frames read as large squares.
         */
        if (step > 1) {
            int by;
            int bx;

            for (by = 0; by < cells_h; by += step) {
                for (bx = 0; bx < cells_w; bx += step) {
                    int src = (by * cells_w + bx) * NOV_MAP_BORDER_SLOTS;
                    int oy;

                    for (oy = 0; oy < step && by + oy < cells_h; oy++) {
                        int ox;

                        for (ox = 0; ox < step && bx + ox < cells_w; ox++) {
                            int dst = ((by + oy) * cells_w + bx + ox) *
                                      NOV_MAP_BORDER_SLOTS;
                            int sl;

                            if (dst == src) {
                                continue;
                            }
                            for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                                slot_w[dst + sl] = slot_w[src + sl];
                                slot_govt[dst + sl] = slot_govt[src + sl];
                            }
                        }
                    }
                }
            }
        }
        }
        /* Paint each cell from its strongest slot, scaled by that weight. */
        for (j = 0; j < cells_w * cells_h; j++) {
            const nov_govt *g;
            SDL_Rect cell;
            int base = j * NOV_MAP_BORDER_SLOTS;
            int best = -1;
            int sl;
            float f;

            for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                if (slot_w[base + sl] != 0 &&
                    (best < 0 || slot_w[base + sl] > slot_w[base + best])) {
                    best = sl;
                }
            }
            if (best < 0) {
                continue;
            }
            g = nov_govt_get(gt, (nov_i16)slot_govt[base + best]);
            if (g == NULL) {
                continue;
            }
            f = nov_map_border_shade((int)slot_w[base + best]);
            cell.x = canvas.x + (j % cells_w) * NOV_MAP_BORDER_CELL;
            cell.y = canvas.y + (j / cells_w) * NOV_MAP_BORDER_CELL;
            cell.w = NOV_MAP_BORDER_CELL;
            cell.h = NOV_MAP_BORDER_CELL;
            SDL_SetRenderDrawColor(
                ren, (Uint8)((float)((g->color >> 16) & 0xffu) * f),
                (Uint8)((float)((g->color >> 8) & 0xffu) * f),
                (Uint8)((float)(g->color & 0xffu) * f), 255);
            SDL_RenderFillRect(ren, &cell);
        }
    }

    /*
     * Links from every known system, de-duplicated by only drawing a pair
     * once (from the lower index). PE draws these in 30% grey, with the
     * selected destination's link picked out in green.
     */
    for (i = 0; i < gal->count; i++) {
        int ax;
        int ay;

        if (!gal->sys[i].visited) {
            continue;
        }
        nov_map_project(ms, cx, cy, gal->sys[i].gx, gal->sys[i].gy, &ax, &ay);
        for (j = 0; j < gal->sys[i].link_count; j++) {
            int di = nov_galaxy_find(gal, gal->sys[i].links[j]);
            int bx;
            int by;
            int is_dest;

            if (di < 0 || (di < i && gal->sys[di].visited)) {
                continue; /* already drawn from the other end */
            }
            nov_map_project(ms, cx, cy, gal->sys[di].gx, gal->sys[di].gy,
                            &bx, &by);
            is_dest = (dest >= 0 && gal->sys[i].id == here_id &&
                       gal->sys[di].id == dest);
            if (ms->gate_mode) {
                /* PE draws every link near-black in gate mode. */
                SDL_SetRenderDrawColor(ren, 24, 24, 24, 255);
            } else if (is_dest) {
                SDL_SetRenderDrawColor(ren, 60, 200, 90, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 77, 77, 77, 255);
            }
            SDL_RenderDrawLine(ren, ax, ay, bx, by);
        }
    }

    /* Gate targets: a line from here to each, the selection picked out. */
    if (ms->gate_mode && here != NULL) {
        int hx;
        int hy;
        int gi2;

        nov_map_project(ms, cx, cy, here->galaxy_x, here->galaxy_y, &hx,
                        &hy);
        for (gi2 = 0; gi2 < ms->gate_count; gi2++) {
            int di = nov_galaxy_find(gal, ms->gate_dests[gi2]);
            int tx;
            int ty;

            if (di < 0) {
                continue;
            }
            nov_map_project(ms, cx, cy, gal->sys[di].gx, gal->sys[di].gy,
                            &tx, &ty);
            if (ms->nav_index == ms->gate_dests[gi2]) {
                SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 0, 220, 255, 255);
            }
            SDL_RenderDrawLine(ren, hx, hy, tx, ty);
        }
    }

    for (i = 0; i < gal->count; i++) {
        const nov_galaxy_sys *s = &gal->sys[i];
        int sx;
        int sy;

        nov_map_project(ms, cx, cy, s->gx, s->gy, &sx, &sy);
        if (sx < canvas.x - 20 || sy < canvas.y - 20 ||
            sx > canvas.x + canvas.w + 20 ||
            sy > canvas.y + canvas.h + 20) {
            continue;
        }
        /*
         * PE FUN_00466260, in its order: unexplored dark grey, nothing
         * landable light grey, a stellar you have dominated bright green,
         * a negative legal record red, otherwise orange. The blue
         * "cannot land here" shade additionally needs per-govt MinStatus,
         * which is not surfaced on the map yet.
         */
        if (!s->visited) {
            SDL_SetRenderDrawColor(ren, 64, 64, 64, 255);
        } else if (!s->landable) {
            SDL_SetRenderDrawColor(ren, 192, 192, 192, 255);
        } else if (dominated_here != NULL && dominated_here(s->id)) {
            SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
        } else if (lg != NULL && s->min_status != -32767 &&
                   nov_legal_get(lg, s->id) < s->min_status) {
            /* Every landable stellar here would refuse you clearance. */
            SDL_SetRenderDrawColor(ren, 0, 0, 255, 255);
        } else if (lg != NULL && nov_legal_get(lg, s->id) < 0) {
            SDL_SetRenderDrawColor(ren, 255, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 255, 102, 0, 255);
        }
        draw_ring(ren, sx, sy, dot_r);

        /* The current system carries a small cyan blob inside the ring. */
        if (s->id == here_id) {
            SDL_Rect b;

            b.w = 4;
            b.h = 4;
            b.x = sx - 2;
            b.y = sy - 2;
            SDL_SetRenderDrawColor(ren, 0, 255, 255, 255);
            SDL_RenderFillRect(ren, &b);
        }
        /* The selection gets four green corner brackets. */
        if (s->id == ms->selected) {
            int k = dot_r + 4;
            int t = 3;

            SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
            SDL_RenderDrawLine(ren, sx - k, sy - k, sx - k + t, sy - k);
            SDL_RenderDrawLine(ren, sx - k, sy - k, sx - k, sy - k + t);
            SDL_RenderDrawLine(ren, sx + k, sy - k, sx + k - t, sy - k);
            SDL_RenderDrawLine(ren, sx + k, sy - k, sx + k, sy - k + t);
            SDL_RenderDrawLine(ren, sx - k, sy + k, sx - k + t, sy + k);
            SDL_RenderDrawLine(ren, sx - k, sy + k, sx - k, sy + k - t);
            SDL_RenderDrawLine(ren, sx + k, sy + k, sx + k - t, sy + k);
            SDL_RenderDrawLine(ren, sx + k, sy + k, sx + k, sy + k - t);
        }
        /*
         * Mission destinations: the PE draws cicn 15000 at the dot's
         * upper left and 15001 at its upper right. Both are real art
         * now — this used to draw coloured squares because no cicn
         * decoder existed.
         */
        if (missions != NULL && s->visited) {
            int mi;
            int travel = 0;
            int ret = 0;

            for (mi = 0; mi < NOV_MISN_ACTIVE_MAX; mi++) {
                const nov_misn_active *a = &missions->active[mi];

                if (!a->used) {
                    continue;
                }
                if (a->travel_spob >= 0 &&
                    map_spob_syst(gal, a->travel_spob) == s->id) {
                    travel = 1;
                }
                if (a->return_spob >= 0 &&
                    map_spob_syst(gal, a->return_spob) == s->id) {
                    ret = 1;
                }
            }
            if (travel) {
                map_draw_marker(ren, map_store(), 15000, sx - dot_r - 4,
                                sy - dot_r - 4, 1);
            }
            if (ret) {
                map_draw_marker(ren, map_store(), 15001, sx + dot_r + 1,
                                sy - dot_r - 4, 0);
            }
        }

        /* Names only when zoomed in, or on the selection. */
        if (s->visited &&
            (nov_map_names_visible(ms) || s->id == ms->selected)) {
            SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
            nov_font_draw(ren, sx + 7, sy + 4, s->name, 1);
        }
    }

    SDL_RenderSetClipRect(ren, NULL);

    /* Right panel: the selected system's details (DITL item 6). */
    if (panel.w > 8) {
        int ty = panel.y + 6;
        char line[128];

        SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
        nov_font_draw(ren, panel.x + 6, ty,
                      ms->selected >= 0 ? map_syst_name(gal, ms->selected)
                                         : "No selection",
                      2);
        ty += 22;
        SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
        if (here != NULL && ms->selected == here->id) {
            nov_font_draw(ren, panel.x + 6, ty, "You are here", 1);
            ty += 14;
        }
        snprintf(line, sizeof(line), "Zoom  %.0f%%",
                 nov_map_zoom_percent(ms));
        nov_font_draw(ren, panel.x + 6, ty, line, 1);
        ty += 14;
        snprintf(line, sizeof(line), "Destination");
        nov_font_draw(ren, panel.x + 6, ty, line, 1);
        ty += 12;
        SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
        nov_font_draw(ren, panel.x + 6, ty,
                      dest >= 0 ? map_syst_name(gal, dest) : "None", 1);
        ty += 18;
        if (ms->route_len > 0) {
            SDL_SetRenderDrawColor(ren, 60, 200, 90, 255);
            snprintf(line, sizeof(line), "Route  %d hop%s", ms->route_len,
                     ms->route_len == 1 ? "" : "s");
            nov_font_draw(ren, panel.x + 6, ty, line, 1);
            ty += 18;
        }
        /*
         * Government and legal standing for the selected system, which
         * the PE lists in this panel beside the destination. Goods
         * Traded and Services need the spöb list for the system and are
         * still missing (see docs/screenshot-fidelity.md task 7).
         */
        if (ms->selected >= 0) {
            int si = nov_galaxy_find(gal, ms->selected);
            /*
             * The PE's two knowledge tiers (sÿst +0x90): a name at 1,
             * goods and services only at 2.
             */
            int level = nov_galaxy_known_level(gal, ms->selected);
            nov_i16 gov = si >= 0 ? gal->sys[si].govt : (nov_i16)-1;
            const nov_govt *gv =
                gt != NULL && gov >= 128 ? nov_govt_get(gt, gov) : NULL;

            SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
            nov_font_draw(ren, panel.x + 6, ty, "Government", 1);
            ty += 12;
            SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
            nov_font_draw(ren, panel.x + 6, ty,
                          gv != NULL ? gv->name : "Independent", 1);
            ty += 18;

            /*
             * Legal Status, from STR# 134 — the eighteen-entry ladder
             * the PE names a record with, indexed the same way.
             */
            SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
            nov_font_draw(ren, panel.x + 6, ty, "Legal Status", 1);
            ty += 12;
            SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
            {
                char st[64];
                int rec = lg != NULL ? (int)nov_legal_get(lg, ms->selected) : 0;
                int idx = nov_legal_status_index(rec, 0, 0, 0, 0);

                st[0] = '\0';
                if (store == NULL ||
                    nov_strl_get_one(store, 134, idx + 1, st, sizeof(st)) !=
                        NOV_OK ||
                    st[0] == '\0') {
                    snprintf(st, sizeof(st), "%d", rec);
                }
                nov_font_draw(ren, panel.x + 6, ty, st, 1);
            }
            ty += 18;

            /*
             * Goods Traded and Services, the two rows the PE gates on
             * the second knowledge tier (sÿst +0x90 >= 2, docs/re/map.md
             * §10.2). We keep one visited flag rather than two tiers, so
             * a visited system shows them and an unvisited one says
             * <Unknown> — the tier split is the remaining gap.
             */
            SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
            nov_font_draw(ren, panel.x + 6, ty, "Goods Traded", 1);
            ty += 12;
            SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
            if (level < 2) {
                nov_font_draw(ren, panel.x + 6, ty, "<Unknown>", 1);
                ty += 12;
            } else {
                unsigned goods =
                    nov_mapinfo_goods(store, gal->spob_syst, ms->selected);
                int c;
                int shown = 0;

                for (c = 0; c < NOV_CARGO_TYPES; c++) {
                    if ((goods & (1u << c)) == 0) {
                        continue;
                    }
                    nov_font_draw(ren, panel.x + 6, ty, nov_trade_name(c), 1);
                    ty += 12;
                    shown++;
                }
                if (shown == 0) {
                    nov_font_draw(ren, panel.x + 6, ty, "None", 1);
                    ty += 12;
                }
            }
            ty += 6;

            SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
            nov_font_draw(ren, panel.x + 6, ty, "Services", 1);
            ty += 12;
            SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
            if (level < 2) {
                nov_font_draw(ren, panel.x + 6, ty, "<Unknown>", 1);
            } else {
                unsigned svc =
                    nov_mapinfo_services(store, gal->spob_syst, ms->selected);
                static const char *const k_svc[3] = {"Trading", "Outfitting",
                                                     "Shipyard"};
                int b;
                int shown = 0;

                for (b = 0; b < 3; b++) {
                    if ((svc & (1u << b)) == 0) {
                        continue;
                    }
                    nov_font_draw(ren, panel.x + 6, ty, k_svc[b], 1);
                    ty += 12;
                    shown++;
                }
                if (shown == 0) {
                    nov_font_draw(ren, panel.x + 6, ty, "None Available", 1);
                }
            }
        }
    }

    /* Bottom bar: the keys, since we have no mouse-over readout yet. */
    if (infobar.w > 8 && ms->gate_mode) {
        SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 8,
                      " - Please select a hypergate destination - ", 2);
    } else if (infobar.w > 8) {
        /*
         * The PE's bottom bar is Ports on one line and Navigation
         * Hazards on the next, with the date right-aligned (§10.1).
         * The key legend is ours and sits under them.
         */
        char line[512];

        SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 8, "Ports:", 1);
        SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
        if (ms->selected >= 0) {
            /* Ports need only the first tier: knowing the system exists. */
            if (nov_galaxy_known_level(gal, ms->selected) >= 1) {
                (void)nov_mapinfo_ports(line, sizeof(line), store,
                                        gal->spob_syst, ms->selected);
            } else {
                snprintf(line, sizeof(line), "<Unknown>");
            }
        } else {
            line[0] = '\0';
        }
        nov_font_draw_clip(ren, infobar.x + 56, infobar.y + 8, line, 1,
                           infobar.x, infobar.y, infobar.w, infobar.h);

        SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 22,
                      "Navigation Hazards:", 1);
        SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
        line[0] = '\0';
        if (ms->selected == here_id && here != NULL) {
            (void)nov_mapinfo_hazards(line, sizeof(line), store,
                                      gal->spob_syst, here);
        }
        nov_font_draw_clip(ren, infobar.x + 156, infobar.y + 22, line, 1,
                           infobar.x, infobar.y, infobar.w, infobar.h);

        /*
         * The date, right-aligned in the bar as the PE places it
         * (§10.1), in the darker of the two greys.
         */
        if (cal != NULL) {
            char datestr[64];

            (void)nov_calendar_format(cal, store, datestr, sizeof(datestr));
            SDL_SetRenderDrawColor(ren, 130, 140, 160, 255);
            nov_font_draw(ren,
                          infobar.x + infobar.w - 5 -
                              nov_font_text_w(datestr, 1),
                          infobar.y + 22, datestr, 1);
        }

        SDL_SetRenderDrawColor(ren, 120, 135, 165, 255);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 38,
                      "Tab destination   +/- zoom   arrows pan   "
                      "click select   shift-click route   b borders   "
                      "c clear route   f find   Esc close", 1);
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

