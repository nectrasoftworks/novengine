#include "nov_status.h"

#include "nov_rnd.h"
#include "nov_font.h"
#include "nov_pict.h"
#include "nov_rmap.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

/*
 * Local copy of the image->texture upload, so this file needs nothing from
 * the app layer.
 *
 * PE: none — SDL upload.
 */
static SDL_Texture *status_image_texture(SDL_Renderer *ren,
                                         const nov_image *img)
{
    SDL_Surface *surf;
    SDL_Texture *tex;
    if (img == NULL || img->pixels == NULL) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)img->pixels, img->width, img->height, 32,
        img->width * 4,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF
#else
        0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000
#endif
    );
    if (surf == NULL) {
        return NULL;
    }
    tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_FreeSurface(surf);
    if (tex != NULL) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

/* Status bar implementation (see nov_status.h). */

/* PE: none — texture teardown. */
void nov_status_bar_free(nov_status_bar *sb)
{
    if (sb == NULL) {
        return;
    }
    if (sb->bg != NULL) {
        SDL_DestroyTexture(sb->bg);
        sb->bg = NULL;
    }
    memset(sb, 0, sizeof(*sb));
}

/*
 * Adopt one ïntf and its status-bar PICT.
 *
 * PE: FUN_004cda50 [ïntf load + status bar blit] — subset. The PE also
 * chooses the ïntf id itself, from the player's ship's government
 * (gövt +0x42, else 128), skips the reload when the id has not changed,
 * and blits the bar as part of the same call.
 */
int nov_status_bar_load(nov_status_bar *sb, SDL_Renderer *ren, const nov_store *store,
                           nov_i16 intf_id)
{
    nov_type t_pict;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;
    nov_i16 pict_id;

    if (sb == NULL || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    nov_status_bar_free(sb);
    if (nov_intf_load(&sb->intf, store, intf_id) != NOV_OK) {
        return NOV_ERR_NOTFOUND;
    }
    pict_id = sb->intf.status_bkgnd;
    (void)nov_type_parse("pict", &t_pict);
    ref = nov_store_find(store, &t_pict, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    memset(&img, 0, sizeof(img));
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    sb->bg = status_image_texture(ren, &img);
    sb->pict_w = img.width;
    sb->pict_h = img.height;
    nov_image_free(&img);
    if (sb->bg == NULL) {
        return NOV_ERR_NOMEM;
    }
    sb->loaded = 1;
    sb->intf_id = intf_id;
    printf("Status bar: ïntf %d + PICT %d (%dx%d) font \"%s\" %dpt\n",
           (int)intf_id, (int)pict_id, sb->pict_w, sb->pict_h,
           sb->intf.status_font, (int)sb->intf.stat_font_size);
    return NOV_OK;
}

/*
 * Fit status PICT to window height; pin to the right edge.
 *
 * PE: none — the PE never scales the bar: the PICT is blitted at its own
 * size against the right edge of the display port (FUN_004cda50), and the
 * ïntf rects are already in that art's coordinates.
 */
void nov_status_bar_layout(nov_status_bar *sb, int win_w, int win_h)
{
    float sy;
    float sx;
    if (sb == NULL || !sb->loaded || sb->pict_w <= 0 || sb->pict_h <= 0) {
        return;
    }
    sy = (float)win_h / (float)sb->pict_h;
    sx = sy;
    /* Prefer full height; if wider than ~28% of window, shrink. */
    if ((float)sb->pict_w * sx > (float)win_w * 0.28f) {
        sx = ((float)win_w * 0.28f) / (float)sb->pict_w;
        sy = sx;
    }
    sb->scale = sx;
    sb->sw = (int)((float)sb->pict_w * sx + 0.5f);
    sb->sh = (int)((float)sb->pict_h * sy + 0.5f);
    if (sb->sw < 1) {
        sb->sw = 1;
    }
    if (sb->sh < 1) {
        sb->sh = 1;
    }
    sb->ox = win_w - sb->sw;
    sb->oy = (win_h - sb->sh) / 2;
    if (sb->oy < 0) {
        sb->oy = 0;
    }
}

/*
 * Game viewport width left of the status strip.
 *
 * PE: none — the PE's flight port rect is a fixed layout rectangle, not
 * something derived from the bar's width.
 */
int nov_status_view_w(const nov_status_bar *sb, int win_w)
{
    if (sb != NULL && sb->loaded && sb->sw > 0) {
        int vw = win_w - sb->sw;
        return vw > 64 ? vw : win_w;
    }
    return win_w;
}

/*
 * ïntf rect (status-PICT local) -> screen rect.
 *
 * PE: none — the scale exists only because we fit the bar to the window;
 * the PE offsets its ïntf rects by the port origin and nothing else.
 */
static void status_map_rect(const nov_status_bar *sb, const nov_rect *src, SDL_Rect *dst)
{
    float s = sb->scale;
    dst->x = sb->ox + (int)((float)src->left * s + 0.5f);
    dst->y = sb->oy + (int)((float)src->top * s + 0.5f);
    dst->w = (int)((float)nov_rect_w(src) * s + 0.5f);
    dst->h = (int)((float)nov_rect_h(src) * s + 0.5f);
    if (dst->w < 1) {
        dst->w = 1;
    }
    if (dst->h < 1) {
        dst->h = 1;
    }
}

/*
 * Fill a status indicator: horizontal left→right or vertical bottom→top.
 *
 * PE: Bible ïntf shield / armor / fuel indicator rects — match; the axis
 * follows the rect's own shape, so a taller-than-wide rect fills upward.
 */
static void status_fill_bar(SDL_Renderer *ren,
                            const nov_status_bar *sb,
                            const nov_rect *area,
                            const nov_rgb *color,
                            float frac)
{
    SDL_Rect full;
    SDL_Rect fill;

    if (nov_rect_empty(area) || color == NULL) {
        return;
    }
    if (frac < 0.0f) {
        frac = 0.0f;
    }
    if (frac > 1.0f) {
        frac = 1.0f;
    }
    status_map_rect(sb, area, &full);
    fill = full;
    if (nov_rect_vertical(area)) {
        fill.h = (int)((float)full.h * frac + 0.5f);
        fill.y = full.y + full.h - fill.h;
    } else {
        fill.w = (int)((float)full.w * frac + 0.5f);
    }
    if (fill.w > 0 && fill.h > 0) {
        SDL_SetRenderDrawColor(ren, color->r, color->g, color->b, 255);
        SDL_RenderFillRect(ren, &fill);
    }
}

/*
 * Fuel: full-jump units in FuelFull, remainder in FuelPartial (Bible).
 *
 * PE: Bible ïntf FuelFullColor / FuelPartialColor — match; the partial
 * bar is drawn first and the whole-jump bar over it.
 */
static void status_fill_fuel(SDL_Renderer *ren,
                             const nov_status_bar *sb,
                             int fuel,
                             int max_fuel)
{
    SDL_Rect full;
    float full_frac;
    float part_frac;
    int full_jumps;
    int max_jumps;
    int rem;
    const nov_intf *ui;

    if (sb == NULL || nov_rect_empty(&sb->intf.fuel)) {
        return;
    }
    ui = &sb->intf;
    if (max_fuel <= 0) {
        max_fuel = 1;
    }
    if (fuel < 0) {
        fuel = 0;
    }
    if (fuel > max_fuel) {
        fuel = max_fuel;
    }
    max_jumps = max_fuel / NOV_FUEL_PER_JUMP;
    if (max_jumps < 1) {
        max_jumps = 1;
    }
    full_jumps = fuel / NOV_FUEL_PER_JUMP;
    rem = fuel % NOV_FUEL_PER_JUMP;
    full_frac = (float)full_jumps / (float)max_jumps;
    part_frac = full_frac + ((float)rem / (float)NOV_FUEL_PER_JUMP) /
                                (float)max_jumps;
    if (part_frac > 1.0f) {
        part_frac = 1.0f;
    }

    status_map_rect(sb, &ui->fuel, &full);
    /* Partial (longer) first, then full colour on top for complete jumps. */
    if (part_frac > 0.0f) {
        status_fill_bar(ren, sb, &ui->fuel, &ui->fuel_partial, part_frac);
    }
    if (full_frac > 0.0f) {
        status_fill_bar(ren, sb, &ui->fuel, &ui->fuel_full, full_frac);
    }
}

/*
 * The radar scope: stellars, then ships, then the player at the centre.
 *
 * PE: FUN_0045d600 [RadarDraw] — close. Colour by IFF (ModType 14),
 * the fat blip for Mass >= 100 with a density scanner, and the
 * per-contact interference dropout — each contact rolls against the
 * effective Interference every frame, which is what makes blips BLINK
 * in a noisy system — are the PE's; the range here is a fixed 2400
 * units. The whole-frame blanking flag is rolled by FUN_0045d030.
 */
static void status_draw_radar(SDL_Renderer *ren,
                              const nov_status_bar *sb,
                              const nov_world *world,
                              const nov_traffic *traffic,
                              const nov_pilot *pilot,
                              float px,
                              float py)
{
    SDL_Rect area;
    float range = 2400.0f;
    float half;
    int i;
    const nov_intf *ui;

    if (sb == NULL || world == NULL || nov_rect_empty(&sb->intf.radar)) {
        return;
    }
    ui = &sb->intf;
    status_map_rect(sb, &ui->radar, &area);
    half = range * 0.5f;

    /* Dim fill so dots read on busy PICT art. */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, ui->dim_radar.r / 3, ui->dim_radar.g / 3,
                           ui->dim_radar.b / 3, 120);
    SDL_RenderFillRect(ren, &area);

    /*
     * Sensor interference (PE 0045d030): the system's static blanks the
     * scope for whole frames at a time, so a high-Interference system
     * shows a scope that flickers in and out. The dish itself still
     * draws — only the contacts vanish.
     */
    if (sb->radar_blank) {
        return;
    }

    /* Stellars */
    for (i = 0; i < world->stellar_count; i++) {
        const nov_stellar *st = &world->stellars[i];
        float dx = st->wx - px;
        float dy = st->wy - py;
        int sx;
        int sy;
        if (dx < -half || dx > half || dy < -half || dy > half) {
            continue;
        }
        sx = area.x + (int)(((dx / range) + 0.5f) * (float)area.w);
        sy = area.y + (int)(((dy / range) + 0.5f) * (float)area.h);
        SDL_SetRenderDrawColor(ren, ui->bright_radar.r, ui->bright_radar.g,
                               ui->bright_radar.b, 255);
        {
            SDL_Rect d;
            d.x = sx - 1;
            d.y = sy - 1;
            d.w = 3;
            d.h = 3;
            SDL_RenderFillRect(ren, &d);
        }
    }

    /* NPCs (if any) */
    if (traffic != NULL) {
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            const nov_npc *n = &traffic->npcs[i];
            float dx;
            float dy;
            int sx;
            int sy;
            if (!n->alive) {
                continue;
            }
            /*
             * Bible ModType 30 "cloak scanner": bit 0 reveals cloaked
             * ships on radar. Without it they simply leave the scope —
             * unless their own device carries ModVal 0x0002, "visible on
             * radar", which five of the six stock cloaks do.
             */
            if (nov_npc_cloaked(n) &&
                ((unsigned)n->cloak_mod_val & NOV_CLOAK_ON_RADAR) == 0 &&
                (pilot == NULL || (pilot->cloak_scan & 0x0001) == 0)) {
                continue;
            }
            /*
             * The per-contact dropout: under interference each blip
             * rolls for itself every frame, so contacts blink in and
             * out rather than the whole scope holding steady.
             */
            if (sb->radar_interf > 0 &&
                nov_rnd(100) + 1 <= sb->radar_interf) {
                continue;
            }
            dx = n->body.x - px;
            dy = n->body.y - py;
            if (dx < -half || dx > half || dy < -half || dy > half) {
                continue;
            }
            sx = area.x + (int)(((dx / range) + 0.5f) * (float)area.w);
            sy = area.y + (int)(((dy / range) + 0.5f) * (float)area.h);
            /*
             * PE RadarDraw 0045d600: colorized blips only with IFF
             * (ModType 14); otherwise every ship uses the default blip
             * color (engine: intf bright radar). R19.
             */
            if (pilot != NULL && pilot->has_iff) {
                int rr, gg, bb;
                nov_radar_blip_rgb(n, &rr, &gg, &bb);
                SDL_SetRenderDrawColor(ren, (Uint8)rr, (Uint8)gg, (Uint8)bb,
                                       255);
            } else {
                SDL_SetRenderDrawColor(ren, ui->bright_radar.r,
                                       ui->bright_radar.g, ui->bright_radar.b,
                                       255);
            }
            /* Density scanner: Mass >= 100 draws a fat blip (0045d600). */
            if (pilot != NULL && pilot->has_density && n->cls.mass >= 100) {
                SDL_Rect d;
                d.x = sx;
                d.y = sy;
                d.w = 2;
                d.h = 2;
                SDL_RenderFillRect(ren, &d);
            } else {
                SDL_RenderDrawPoint(ren, sx, sy);
            }
        }
    }

    /* Player at centre */
    {
        int cx = area.x + area.w / 2;
        int cy = area.y + area.h / 2;
        SDL_SetRenderDrawColor(ren, 80, 220, 120, 255);
        {
            SDL_Rect d;
            d.x = cx - 1;
            d.y = cy - 1;
            d.w = 3;
            d.h = 3;
            SDL_RenderFillRect(ren, &d);
        }
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Two lines of text in one ïntf rect: a bright heading and a dim value.
 *
 * PE: none — layout for our fixed-cell font. The PE sets the ïntf font and
 * size and draws each panel's strings at its own baselines.
 */
static void status_draw_text_area(SDL_Renderer *ren,
                                  const nov_status_bar *sb,
                                  const nov_rect *area,
                                  const nov_rgb *color,
                                  const char *line1,
                                  const char *line2)
{
    SDL_Rect r;
    int scale;
    int y;

    if (sb == NULL || nov_rect_empty(area) || color == NULL) {
        return;
    }
    status_map_rect(sb, area, &r);
    /*
     * Double-size only when the line actually fits. The PE draws these
     * in a proportional face that fits "Stellar Navigation" in the nav
     * box; our fixed-cell font at scale 2 would run past the edge and
     * get clipped mid-word.
     */
    scale = 1;
    if (r.h >= 20 && line1 != NULL &&
        nov_font_text_w(line1, 2) <= r.w - 4) {
        scale = 2;
    }
    SDL_SetRenderDrawColor(ren, color->r, color->g, color->b, 255);
    y = r.y + 2;
    if (line1 != NULL && line1[0] != '\0') {
        nov_font_draw_clip(ren, r.x + 2, y, line1, scale, r.x, r.y, r.w, r.h);
        y += NOV_FONT_CELL_H * scale + 1;
    }
    if (line2 != NULL && line2[0] != '\0' && y + NOV_FONT_CELL_H * scale <= r.y + r.h) {
        SDL_SetRenderDrawColor(ren, sb->intf.dim_text.r, sb->intf.dim_text.g,
                               sb->intf.dim_text.b, 255);
        nov_font_draw_clip(ren, r.x + 2, y, line2, 1, r.x, r.y, r.w, r.h);
    }
}

/*
 * Centre `text` horizontally in [x0,x1] at y; returns nothing.
 *
 * PE: none — stands in for QuickDraw StringWidth + MoveTo.
 */
static void status_text_centered(SDL_Renderer *ren,
                                 const nov_rgb *color,
                                 int x0,
                                 int x1,
                                 int y,
                                 const char *text)
{
    int w;

    if (text == NULL || text[0] == '\0') {
        return;
    }
    w = nov_font_text_w(text, 1);
    SDL_SetRenderDrawColor(ren, color->r, color->g, color->b, 255);
    nov_font_draw(ren, x0 + ((x1 - x0) - w) / 2, y, text, 1);
}

/*
 * The target display — PE FUN_0045f530, laid out in the ïntf TargArea:
 * name centred near the top, class subtitle under it, the target picture
 * centred in the box, the shield/armor state bottom-left and the
 * government (or Escort/Fighter) bottom-right. With nothing selected the
 * box reads "No Target" (STR# 2002 [349]) in the dim colour.
 *
 * PE: FUN_0045f530 [target display] — close, the strings and the baseline
 * offsets are the PE's; the "No Target" line is centred in the box rather
 * than at top+0x2f, because our font is wider than the ïntf face.
 */
static void status_draw_target(SDL_Renderer *ren,
                               const nov_status_bar *sb,
                               const nov_status_target *tg)
{
    SDL_Rect r;
    const nov_intf *ui;
    char buf[96];
    const char *state = NULL;
    int y_state;

    if (sb == NULL || nov_rect_empty(&sb->intf.targ)) {
        return;
    }
    ui = &sb->intf;
    status_map_rect(sb, &ui->targ, &r);

    if (tg == NULL || !tg->valid) {
        /* PE centres it at top+0x2f; with our font the middle reads best. */
        status_text_centered(ren, &ui->dim_text, r.x, r.x + r.w,
                             r.y + r.h / 2 - NOV_FONT_CELL_H / 2, "No Target");
        return;
    }

    /* Picture first so the text never sits under it. */
    if (tg->pict != NULL && tg->pict_w > 0 && tg->pict_h > 0) {
        SDL_Rect dst;

        dst.w = (int)((float)tg->pict_w * sb->scale + 0.5f);
        dst.h = (int)((float)tg->pict_h * sb->scale + 0.5f);
        dst.x = r.x + (r.w - dst.w) / 2;
        dst.y = r.y + (r.h - dst.h) / 2;
        /* Black-is-transparent art: add it, as the PE does (addOver). */
        SDL_SetTextureBlendMode(tg->pict, SDL_BLENDMODE_ADD);
        SDL_RenderCopy(ren, tg->pict, NULL, &dst);
    }

    /* Name at top+0x10, subtitle at top+0x1d (baselines, PE local px). */
    status_text_centered(ren, &ui->bright_text, r.x, r.x + r.w,
                         r.y + (int)(16.0f * sb->scale) - NOV_FONT_CELL_H,
                         tg->name);
    status_text_centered(ren, &ui->bright_text, r.x, r.x + r.w,
                         r.y + (int)(29.0f * sb->scale) - NOV_FONT_CELL_H,
                         tg->subtitle);

    /* Status line, bottom-left (PE: left+5, bottom-6 baseline). */
    y_state = r.y + r.h - (int)(6.0f * sb->scale) - NOV_FONT_CELL_H;
    if (tg->hector) {
        /* The PE draws Hector's status line as "Ambrosia", centred. */
        status_text_centered(ren, &ui->bright_text, r.x, r.x + r.w, y_state,
                             "Ambrosia");
    } else if (tg->hide_status) {
        state = NULL; /* shïp flag 0x0200: no shield or armor state */
    } else if (tg->disabled) {
        state = "Disabled";
    } else if (tg->shields > 0.0f) {
        int pct = 100;

        if (tg->max_shields > tg->shields) {
            /* Truncated, not rounded — the PE's float-to-int here is the
             * x87 truncate idiom, so 99.6% reads 99. */
            pct = (int)(tg->shields * 100.0f / tg->max_shields);
        }
        snprintf(buf, sizeof(buf), "Shield: %d%%", pct);
        state = buf;
    } else if (tg->armor_disp) {
        /* shïp flag 0x0100: % armor instead of "Shields Down". */
        if (tg->max_armor <= 0.0f) {
            snprintf(buf, sizeof(buf), "Armor: N/A");
        } else {
            int pct = 100;

            if (tg->max_armor > tg->armor) {
                pct = (int)(tg->armor * 100.0f / tg->max_armor);
            }
            if (pct < 0) {
                pct = 0;
            }
            snprintf(buf, sizeof(buf), "Armor: %d%%", pct);
        }
        state = buf;
    } else {
        state = tg->max_shields < 1.0f ? "No Shields" : "Shields Down";
    }
    if (state != NULL && !tg->hector) {
        SDL_SetRenderDrawColor(ren, ui->bright_text.r, ui->bright_text.g,
                               ui->bright_text.b, 255);
        nov_font_draw(ren, r.x + (int)(5.0f * sb->scale), y_state, state, 1);
    }

    /* Government / Escort / Fighter, bottom-right, in the dim colour. */
    if (tg->corner != NULL && tg->corner[0] != '\0') {
        int w = nov_font_text_w(tg->corner, 1);

        SDL_SetRenderDrawColor(ren, ui->dim_text.r, ui->dim_text.g,
                               ui->dim_text.b, 255);
        nov_font_draw(ren, r.x + r.w - (int)(7.0f * sb->scale) - w, y_state,
                      tg->corner, 1);
    }
}

/*
 * Compose the whole bar: art, the three gauges, radar, and the nav /
 * weapon / target / cargo panels.
 *
 * PE: FUN_0045d320 [status-bar refresh scheduler] — close, the PE puts
 * each panel on its own timer (nav every 30 ticks, target every 45) and
 * redraws only the ones it marks dirty, through separate drawers
 * (FUN_0045d600 radar, FUN_0045e400 nav, FUN_0045f530 target); we redraw
 * the bar every frame.
 */
void nov_status_draw(SDL_Renderer *ren,
                     nov_status_bar *sb,
                            int win_w,
                            int win_h,
                            const nov_world *world,
                            const nov_traffic *traffic,
                            const nov_player_vitals *vitals,
                            const nov_combat *combat,
                            const nov_pilot *pilot,
                            const char *ship_name,
                            const nov_status_target *targ,
                            float px,
                            float py,
                            int nav_mode,
                            const char *dest_name,
                            int dest_ready)
{
    SDL_Rect dst;
    char nav1[48];
    char nav2[48];
    char weap1[48];
    char weap2[48];
    char cargo1[48];
    char cargo2[48];
    float sh_frac;
    float ar_frac;

    (void)ship_name;
    if (sb == NULL || !sb->loaded || ren == NULL) {
        return;
    }
    nov_status_bar_layout(sb, win_w, win_h);
    dst.x = sb->ox;
    dst.y = sb->oy;
    dst.w = sb->sw;
    dst.h = sb->sh;
    SDL_SetTextureBlendMode(sb->bg, SDL_BLENDMODE_BLEND);
    SDL_RenderCopy(ren, sb->bg, NULL, &dst);

    sh_frac = vitals->max_shields > 0.0f
                  ? vitals->shields / vitals->max_shields
                  : 0.0f;
    ar_frac =
        vitals->max_armor > 0.0f ? vitals->armor / vitals->max_armor : 0.0f;
    status_fill_bar(ren, sb, &sb->intf.shield, &sb->intf.shield_color, sh_frac);
    status_fill_bar(ren, sb, &sb->intf.armor, &sb->intf.armor_color, ar_frac);
    status_fill_fuel(ren, sb, vitals->fuel, vitals->max_fuel);
    status_draw_radar(ren, sb, world, traffic, pilot, px, py);

    /* Nav: system + ship */
    /*
     * PE FUN_0045e400: nav mode off -> "Nav System Off" dim; hyperspace ->
     * "Hyperspace" over the destination name, bright only when the jump can
     * happen right now. STR# 2002 0x156-0x15a.
     */
    if (nav_mode == 3) {
        snprintf(nav1, sizeof(nav1), "Hyperspace");
        snprintf(nav2, sizeof(nav2), "%s",
                 (dest_name != NULL && dest_name[0] != '\0')
                     ? dest_name
                     : "No Destination");
        status_draw_text_area(ren, sb, &sb->intf.nav,
                              dest_ready ? &sb->intf.bright_text
                                         : &sb->intf.dim_text,
                              nav1, nav2);
    } else if (nav_mode == 2) {
        snprintf(nav1, sizeof(nav1), "Stellar Navigation");
        snprintf(nav2, sizeof(nav2), "%s",
                 (dest_name != NULL && dest_name[0] != '\0')
                     ? dest_name
                     : "No Destination");
        status_draw_text_area(ren, sb, &sb->intf.nav, &sb->intf.bright_text,
                              nav1, nav2);
    } else {
        snprintf(nav1, sizeof(nav1), "Nav System Off");
        snprintf(nav2, sizeof(nav2), "%.47s", world ? world->syst.name : "-");
        status_draw_text_area(ren, sb, &sb->intf.nav, &sb->intf.dim_text, nav1,
                              nav2);
    }

    /* Weapons */
    weap1[0] = '\0';
    weap2[0] = '\0';
    /*
     * The panel is the secondary weapon's, not a list of both triggers:
     * "the name of the currently-selected secondary weapon appears on the
     * status display ... along with the amount of ammunition remaining
     * for that weapon, if applicable" (manual, Weapon Systems). Primary
     * weapons never appear here — they all fire at once and there is
     * nothing to select.
     */
    if (combat != NULL) {
        int s = combat->secondary;
        if (s >= 0 && s < NOV_SHIP_MAX_WEAPONS && combat->weapons[s].loaded) {
            int ammo = nov_combat_get_ammo(combat, s);
            snprintf(weap1, sizeof(weap1), "%s", combat->weapons[s].def.name);
            if (ammo >= 0) {
                snprintf(weap2, sizeof(weap2), "%d", ammo);
            }
        }
    }
    status_draw_text_area(ren, sb, &sb->intf.weap, &sb->intf.bright_text, weap1,
                          weap2);

    /*
     * Target display. This used to show the nearest landable stellar
     * with "approach / ready L land" — a different thing entirely; the
     * PE's stellar navigation lives in the nav box, and this box is the
     * selected-ship readout.
     */
    status_draw_target(ren, sb, targ);

    /*
     * Cargo / credits panel.
     *
     * PE: FUN_004612c0 [StatusCargoDraw] — subset: the PE lists each
     * carried commodity by name with its tonnage, a jünk Abbrev or
     * mission-cargo line (STR# 2002 [21] "varied" when mixed), then the
     * free tons and the credits; we draw the credits and free-tons pair.
     */
    {
        char money[24];

        (void)nov_fmt_credits(pilot ? pilot->credits : 0, money,
                              sizeof(money));
        snprintf(cargo1, sizeof(cargo1), "%s", money);
    }
    snprintf(cargo2, sizeof(cargo2), "free %dt", pilot ? pilot->free_mass : 0);
    status_draw_text_area(ren, sb, &sb->intf.cargo, &sb->intf.bright_text,
                          cargo1, cargo2);
}

