#include "nov_combat.h"
#include "nov_desc.h"
#include "nov_desc_expand.h"
#include "nov_ditl.h"
#include "nov_font.h"
#include "nov_galaxy.h"
#include "nov_intf.h"
#include "nov_misn.h"
#include "nov_nebu.h"
#include "nov_path.h"
#include "nov_phys.h"
#include "nov_pict.h"
#include "nov_port.h"
#include "nov_rle.h"
#include "nov_rmap.h"
#include "nov_shan.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_store.h"
#include "nov_strl.h"
#include "nov_trade.h"
#include "nov_traffic.h"
#include "nov_world.h"

#include <SDL.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

enum {
    MODE_SPACE = 0,
    MODE_LANDED = 1,
    MODE_HYPER = 2,
    MODE_MAP = 3
};

/* Landed sub-screens. */
enum {
    LAND_HUB = 0,
    LAND_OUTFIT = 1,
    LAND_SHIPYARD = 2,
    LAND_BAR = 3,
    LAND_MISSIONS = 4,
    LAND_TRADE = 5,
    LAND_OFFER = 6, /* single-mission accept/refuse (PE 1016) */
    /* Bar nested floats (PE FUN_0047c8e0 children). */
    LAND_GAMBLE = 7,  /* DLOG 1023 / FUN_0047dc50 */
    LAND_NEWS = 8,    /* DLOG 1014 / FUN_0047d180 */
    LAND_PLAYER = 9,  /* pilot info (PE FUN_004a3aa0 subset) */
    LAND_MAPINFO = 10 /* bar map/info (PE FUN_00499c10 subset) */
};

enum {
    HUB_LEAVE = 0,
    HUB_OUTFIT = 1,
    HUB_SHIPYARD = 2,
    HUB_BAR = 3,
    HUB_MISSIONS = 4,
    HUB_TRADE = 5,
    HUB_MAX = 6
};

#define NOV_START_CREDITS 75000

/* Original: |vx|,|vy| each ≤ 0.75/frame @ 30 Hz → 22.5 px/s continuous. */

/* Unique hyperlink destinations from the current sÿst (name-deduped). */
typedef struct hyper_dests {
    int    count;
    int    selected;
    nov_i16 id[NOV_SYST_MAX_HYPER];
    nov_i16 gx[NOV_SYST_MAX_HYPER];
    nov_i16 gy[NOV_SYST_MAX_HYPER];
    char   name[NOV_SYST_MAX_HYPER][48];
} hyper_dests;

typedef struct game_ship {
    nov_i16        id;
    nov_ship_class cls;
    nov_shan       shan;
    nov_sprite     sprite;
    nov_sprite     glow; /* engine glow; optional */
    int            has_glow;
    int            glow_w;
    int            glow_h;
    nov_body       body;
} game_ship;

static void game_ship_clear(game_ship *gs)
{
    if (gs == NULL) {
        return;
    }
    nov_sprite_free(&gs->sprite);
    nov_sprite_free(&gs->glow);
    memset(gs, 0, sizeof(*gs));
}

static int load_glow_sprite(const nov_store *store,
                            nov_i16 image_id,
                            nov_sprite *out,
                            int *out_w,
                            int *out_h)
{
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || image_id < 128) {
        return NOV_ERR_ARG;
    }
    nov_sprite_free(out);
    memset(out, 0, sizeof(*out));
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);
    ref = nov_store_find(store, &t_rled, image_id);
    if (ref == NULL) {
        ref = nov_store_find(store, &t_rle8, image_id);
    }
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_rle_decode(out, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    if (out_w) {
        *out_w = out->width;
    }
    if (out_h) {
        *out_h = out->height;
    }
    return NOV_OK;
}

static int game_ship_load(game_ship *gs, const nov_store *store, nov_i16 ship_id)
{
    nov_type t_shan;
    nov_type t_ship;
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *shan_ref;
    const nov_res_ref *ship_ref;
    const nov_res_ref *img_ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_shan shan;
    nov_ship_class cls;
    nov_sprite sp;

    if (gs == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }

    (void)nov_type_parse("shan", &t_shan);
    (void)nov_type_parse("ship", &t_ship);
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);

    shan_ref = nov_store_find(store, &t_shan, ship_id);
    ship_ref = nov_store_find(store, &t_ship, ship_id);
    if (shan_ref == NULL || ship_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }

    blob = nov_store_data(store, ship_ref, &len);
    if (blob == NULL ||
        nov_ship_parse(&cls, ship_id, ship_ref->name, blob, (size_t)len) !=
            NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    blob = nov_store_data(store, shan_ref, &len);
    if (blob == NULL || nov_shan_parse(&shan, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    img_ref = nov_store_find(store, &t_rled, shan.base_image_id);
    if (img_ref == NULL) {
        img_ref = nov_store_find(store, &t_rle8, shan.base_image_id);
    }
    if (img_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, img_ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }

    memset(&sp, 0, sizeof(sp));
    if (nov_rle_decode(&sp, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    game_ship_clear(gs);
    gs->id = ship_id;
    gs->cls = cls;
    gs->shan = shan;
    gs->sprite = sp;
    gs->has_glow = 0;
    if (shan.glow_image_id >= 128) {
        if (load_glow_sprite(store, shan.glow_image_id, &gs->glow, &gs->glow_w,
                             &gs->glow_h) == NOV_OK) {
            gs->has_glow = 1;
            if (shan.glow_x_size > 0) {
                gs->glow_w = shan.glow_x_size;
            }
            if (shan.glow_y_size > 0) {
                gs->glow_h = shan.glow_y_size;
            }
        }
    }
    /* Position set by caller after world load. */
    nov_body_init(&gs->body, 0.0f, 0.0f, 0.0f);

    printf("Ship %d \"%s\": spd=%d turn=%d  sprite %dx%d×%d  weap=%d  glow=%s\n",
           (int)ship_id, cls.name, (int)cls.speed, (int)cls.turn, sp.width,
           sp.height, sp.frame_count, cls.weapon_count,
           gs->has_glow ? "yes" : "no");
    return NOV_OK;
}

static int game_ship_next(game_ship *gs, const nov_store *store, int dir)
{
    nov_i16 id = gs->id;
    float x = gs->body.x;
    float y = gs->body.y;
    float h = gs->body.heading_deg;
    int tries;

    for (tries = 0; tries < 800; tries++) {
        id = (nov_i16)(id + dir);
        if (id < 128) {
            id = 400;
        }
        if (id > 900) {
            id = 128;
        }
        if (game_ship_load(gs, store, id) == NOV_OK) {
            gs->body.x = x;
            gs->body.y = y;
            gs->body.heading_deg = h;
            gs->body.vx = 0.0f;
            gs->body.vy = 0.0f;
            return NOV_OK;
        }
    }
    return NOV_ERR_NOTFOUND;
}

static void place_at_first_stellar(game_ship *gs, const nov_world *world)
{
    if (world->stellar_count > 0) {
        /* Just outside the body so the player must drift in a little to land. */
        gs->body.x = world->stellars[0].wx + world->stellars[0].radius * 0.85f;
        gs->body.y = world->stellars[0].wy;
    } else {
        gs->body.x = world->origin_x;
        gs->body.y = world->origin_y;
    }
    gs->body.vx = 0.0f;
    gs->body.vy = 0.0f;
    gs->body.heading_deg = 270.0f; /* face toward planet center (left) */
}

/* Arrive from the direction of the previous system on the galaxy map. */
static void place_after_hyper(game_ship *gs,
                              const nov_world *world,
                              nov_i16 from_gx,
                              nov_i16 from_gy)
{
    float dx = (float)(from_gx - world->syst.galaxy_x);
    float dy = (float)(from_gy - world->syst.galaxy_y);
    float len = sqrtf(dx * dx + dy * dy);
    float dist = 2200.0f;
    float face_x;
    float face_y;
    float head;

    if (len < 0.5f) {
        dx = -1.0f;
        dy = -0.5f;
        len = sqrtf(dx * dx + dy * dy);
    }
    dx /= len;
    dy /= len;
    gs->body.x = world->origin_x + dx * dist;
    gs->body.y = world->origin_y + dy * dist;
    gs->body.vx = 0.0f;
    gs->body.vy = 0.0f;
    /* Face system center (nose-up heading 0 = −Y, clockwise +). */
    face_x = world->origin_x - gs->body.x;
    face_y = world->origin_y - gs->body.y;
    head = atan2f(face_x, -face_y) * (180.0f / (float)M_PI);
    if (head < 0.0f) {
        head += 360.0f;
    }
    gs->body.heading_deg = head;
}

static void hyper_dests_clear(hyper_dests *hd)
{
    if (hd == NULL) {
        return;
    }
    memset(hd, 0, sizeof(*hd));
}

static void hyper_dests_build(hyper_dests *hd,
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
        snprintf(hd->name[hd->count], sizeof(hd->name[0]), "%s", dest.name);
        hd->count++;
    }
    hd->selected = 0;
}

static void hyper_dests_print(const hyper_dests *hd, int fuel)
{
    int i;
    if (hd == NULL || hd->count <= 0) {
        printf("Hyper: no destinations from this system.\n");
        return;
    }
    printf("Hyper destinations (fuel %d, jump costs %d):\n", fuel,
           NOV_FUEL_PER_JUMP);
    for (i = 0; i < hd->count; i++) {
        printf("  %c %d. %s (#%d) map(%d,%d)\n",
               i == hd->selected ? '>' : ' ', i + 1, hd->name[i], (int)hd->id[i],
               (int)hd->gx[i], (int)hd->gy[i]);
    }
}

/* Mini galaxy map: current system + hyperlinks; selected ringed. */
static void draw_hyper_map(SDL_Renderer *ren,
                           int win_w,
                           int win_h,
                           const nov_syst *here,
                           const hyper_dests *hd)
{
    SDL_Rect panel;
    int min_x;
    int max_x;
    int min_y;
    int max_y;
    int i;
    float span_x;
    float span_y;
    float span;
    int map_x;
    int map_y;
    int map_w;
    int map_h;
    int pad = 28;

    (void)win_h;
    if (here == NULL || hd == NULL) {
        return;
    }

    panel.w = win_w / 3;
    if (panel.w < 220) {
        panel.w = 220;
    }
    if (panel.w > 360) {
        panel.w = 360;
    }
    panel.h = panel.w;
    panel.x = win_w - panel.w - 16;
    panel.y = 16;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 6, 10, 24, 210);
    SDL_RenderFillRect(ren, &panel);
    SDL_SetRenderDrawColor(ren, 80, 140, 220, 255);
    SDL_RenderDrawRect(ren, &panel);

    min_x = here->galaxy_x;
    max_x = here->galaxy_x;
    min_y = here->galaxy_y;
    max_y = here->galaxy_y;
    for (i = 0; i < hd->count; i++) {
        if (hd->gx[i] < min_x) {
            min_x = hd->gx[i];
        }
        if (hd->gx[i] > max_x) {
            max_x = hd->gx[i];
        }
        if (hd->gy[i] < min_y) {
            min_y = hd->gy[i];
        }
        if (hd->gy[i] > max_y) {
            max_y = hd->gy[i];
        }
    }
    span_x = (float)(max_x - min_x);
    span_y = (float)(max_y - min_y);
    if (span_x < 20.0f) {
        span_x = 20.0f;
        min_x -= 10;
    }
    if (span_y < 20.0f) {
        span_y = 20.0f;
        min_y -= 10;
    }
    span = span_x > span_y ? span_x : span_y;
    /* Square view with margin. */
    {
        float cx = ((float)min_x + (float)max_x) * 0.5f;
        float cy = ((float)min_y + (float)max_y) * 0.5f;
        min_x = (int)(cx - span * 0.5f - 8.0f);
        max_x = (int)(cx + span * 0.5f + 8.0f);
        min_y = (int)(cy - span * 0.5f - 8.0f);
        max_y = (int)(cy + span * 0.5f + 8.0f);
        span_x = (float)(max_x - min_x);
        span_y = (float)(max_y - min_y);
    }

    map_x = panel.x + pad;
    map_y = panel.y + pad;
    map_w = panel.w - pad * 2;
    map_h = panel.h - pad * 2;

    /* Links: lines from here to each dest. */
    {
        int hx = map_x +
                 (int)(((float)here->galaxy_x - (float)min_x) / span_x *
                       (float)map_w);
        int hy = map_y +
                 (int)(((float)here->galaxy_y - (float)min_y) / span_y *
                       (float)map_h);
        for (i = 0; i < hd->count; i++) {
            int dx = map_x +
                     (int)(((float)hd->gx[i] - (float)min_x) / span_x *
                           (float)map_w);
            int dy = map_y +
                     (int)(((float)hd->gy[i] - (float)min_y) / span_y *
                           (float)map_h);
            if (i == hd->selected) {
                SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 40, 70, 110, 200);
            }
            SDL_RenderDrawLine(ren, hx, hy, dx, dy);
        }
        /* Dest dots */
        for (i = 0; i < hd->count; i++) {
            int dx = map_x +
                     (int)(((float)hd->gx[i] - (float)min_x) / span_x *
                           (float)map_w);
            int dy = map_y +
                     (int)(((float)hd->gy[i] - (float)min_y) / span_y *
                           (float)map_h);
            SDL_Rect d;
            d.w = (i == hd->selected) ? 10 : 6;
            d.h = d.w;
            d.x = dx - d.w / 2;
            d.y = dy - d.h / 2;
            if (i == hd->selected) {
                SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 80, 180, 255, 255);
            }
            SDL_RenderFillRect(ren, &d);
        }
        /* Current system */
        {
            SDL_Rect c;
            c.w = 12;
            c.h = 12;
            c.x = hx - 6;
            c.y = hy - 6;
            SDL_SetRenderDrawColor(ren, 255, 210, 60, 255);
            SDL_RenderFillRect(ren, &c);
            SDL_SetRenderDrawColor(ren, 255, 255, 200, 255);
            SDL_RenderDrawRect(ren, &c);
        }
    }

    /* Selection index pips along the bottom of the panel. */
    for (i = 0; i < hd->count && i < 16; i++) {
        SDL_Rect pip;
        pip.w = 10;
        pip.h = 10;
        pip.x = panel.x + 12 + i * 14;
        pip.y = panel.y + panel.h - 18;
        if (i == hd->selected) {
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 70, 100, 150, 255);
        }
        SDL_RenderFillRect(ren, &pip);
    }

    /* Dest list labels */
    {
        int list_y = panel.y + 12;
        char line[56];
        SDL_SetRenderDrawColor(ren, 180, 200, 230, 255);
        nov_font_draw(ren, panel.x + 12, list_y, "Hyperspace", 2);
        list_y += 20;
        for (i = 0; i < hd->count && i < 12; i++) {
            snprintf(line, sizeof(line), "%c %s",
                     i == hd->selected ? '>' : ' ', hd->name[i]);
            if (i == hd->selected) {
                SDL_SetRenderDrawColor(ren, 255, 230, 120, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 140, 160, 190, 255);
            }
            nov_font_draw(ren, panel.x + 12, list_y, line, 1);
            list_y += 10;
        }
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

static SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img);
static const char *hub_name(int id);

/* Status bar layout: PICT-local coords → screen (right strip). */
typedef struct status_bar {
    nov_intf     intf;
    SDL_Texture *bg;
    int          pict_w;
    int          pict_h;
    int          ox; /* screen origin of PICT top-left */
    int          oy;
    int          sw; /* drawn width */
    int          sh; /* drawn height */
    float        scale;
    int          loaded;
} status_bar;

static void status_bar_free(status_bar *sb)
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

static int status_bar_load(status_bar *sb, SDL_Renderer *ren, const nov_store *store,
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
    status_bar_free(sb);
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
    sb->bg = image_texture(ren, &img);
    sb->pict_w = img.width;
    sb->pict_h = img.height;
    nov_image_free(&img);
    if (sb->bg == NULL) {
        return NOV_ERR_NOMEM;
    }
    sb->loaded = 1;
    printf("Status bar: ïntf %d + PICT %d (%dx%d) font \"%s\" %dpt\n",
           (int)intf_id, (int)pict_id, sb->pict_w, sb->pict_h,
           sb->intf.status_font, (int)sb->intf.stat_font_size);
    return NOV_OK;
}

/* Fit status PICT to window height; pin to the right edge. */
static void status_bar_layout(status_bar *sb, int win_w, int win_h)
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

/* Game viewport width left of the status strip. */
static int status_view_w(const status_bar *sb, int win_w)
{
    if (sb != NULL && sb->loaded && sb->sw > 0) {
        int vw = win_w - sb->sw;
        return vw > 64 ? vw : win_w;
    }
    return win_w;
}

static void status_map_rect(const status_bar *sb, const nov_rect *src, SDL_Rect *dst)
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

/* Fill a status indicator: horizontal left→right or vertical bottom→top. */
static void status_fill_bar(SDL_Renderer *ren,
                            const status_bar *sb,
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

/* Fuel: full-jump units in FuelFull, remainder in FuelPartial (Bible). */
static void status_fill_fuel(SDL_Renderer *ren,
                             const status_bar *sb,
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

static void status_draw_radar(SDL_Renderer *ren,
                              const status_bar *sb,
                              const nov_world *world,
                              const nov_traffic *traffic,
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
            dx = n->body.x - px;
            dy = n->body.y - py;
            if (dx < -half || dx > half || dy < -half || dy > half) {
                continue;
            }
            sx = area.x + (int)(((dx / range) + 0.5f) * (float)area.w);
            sy = area.y + (int)(((dy / range) + 0.5f) * (float)area.h);
            SDL_SetRenderDrawColor(ren, 220, 60, 50, 255);
            SDL_RenderDrawPoint(ren, sx, sy);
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

static void status_draw_text_area(SDL_Renderer *ren,
                                  const status_bar *sb,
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
    scale = 1;
    if (r.h >= 20) {
        scale = 2;
    }
    if (r.h >= 36) {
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

static void draw_status_bar(SDL_Renderer *ren,
                            status_bar *sb,
                            int win_w,
                            int win_h,
                            const nov_world *world,
                            const nov_traffic *traffic,
                            const nov_player_vitals *vitals,
                            const nov_combat *combat,
                            const nov_pilot *pilot,
                            const char *ship_name,
                            const char *target_name,
                            int target_can_land,
                            float px,
                            float py)
{
    SDL_Rect dst;
    char nav1[48];
    char nav2[48];
    char weap1[48];
    char weap2[48];
    char cargo1[48];
    char cargo2[48];
    char targ1[48];
    char targ2[48];
    float sh_frac;
    float ar_frac;

    if (sb == NULL || !sb->loaded || ren == NULL) {
        return;
    }
    status_bar_layout(sb, win_w, win_h);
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
    status_draw_radar(ren, sb, world, traffic, px, py);

    /* Nav: system + ship */
    snprintf(nav1, sizeof(nav1), "%s", world ? world->syst.name : "-");
    snprintf(nav2, sizeof(nav2), "%s", ship_name ? ship_name : "");
    status_draw_text_area(ren, sb, &sb->intf.nav, &sb->intf.bright_text, nav1,
                          nav2);

    /* Weapons */
    weap1[0] = '\0';
    weap2[0] = '\0';
    if (combat != NULL) {
        int p = combat->primary;
        int s = combat->secondary;
        if (p >= 0 && p < NOV_SHIP_MAX_WEAPONS && combat->weapons[p].loaded) {
            snprintf(weap1, sizeof(weap1), "1 %s", combat->weapons[p].def.name);
        }
        if (s >= 0 && s < NOV_SHIP_MAX_WEAPONS && combat->weapons[s].loaded) {
            snprintf(weap2, sizeof(weap2), "2 %s", combat->weapons[s].def.name);
        }
    }
    status_draw_text_area(ren, sb, &sb->intf.weap, &sb->intf.bright_text, weap1,
                          weap2);

    /* Target: nearest / approach stellar */
    if (target_name != NULL && target_name[0] != '\0') {
        snprintf(targ1, sizeof(targ1), "%s", target_name);
        if (target_can_land) {
            snprintf(targ2, sizeof(targ2), "ready  L land");
        } else {
            snprintf(targ2, sizeof(targ2), "approach");
        }
        status_draw_text_area(ren, sb, &sb->intf.targ, &sb->intf.bright_text,
                              targ1, targ2);
    } else {
        status_draw_text_area(ren, sb, &sb->intf.targ, &sb->intf.dim_text,
                              "Target", "none");
    }

    /* Cargo / credits */
    snprintf(cargo1, sizeof(cargo1), "$%d", pilot ? pilot->credits : 0);
    snprintf(cargo2, sizeof(cargo2), "free %dt", pilot ? pilot->free_mass : 0);
    status_draw_text_area(ren, sb, &sb->intf.cargo, &sb->intf.bright_text,
                          cargo1, cargo2);
}

static SDL_Texture *frame_texture(SDL_Renderer *ren,
                                  const nov_sprite *sp,
                                  int frame)
{
    const nov_u8 *px = nov_sprite_frame(sp, frame);
    SDL_Surface *surf;
    SDL_Texture *tex;

    if (px == NULL) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)px, sp->width, sp->height, 32, sp->width * 4,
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

static SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img)
{
    SDL_Surface *surf;
    SDL_Texture *tex;

    if (img == NULL || img->pixels == NULL || img->width <= 0 ||
        img->height <= 0) {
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

/* Full-screen nebula PICT with slow parallax; transparent holes show stars. */
static void draw_nebula(SDL_Renderer *ren,
                        SDL_Texture *nebu_tex,
                        int img_w,
                        int img_h,
                        int win_w,
                        int win_h,
                        float cam_x,
                        float cam_y)
{
    SDL_Rect dst;
    float depth = 0.22f;
    int ox;
    int oy;
    int tile_w;
    int tile_h;
    int x0;
    int y0;
    int x;
    int y;

    if (nebu_tex == NULL || win_w <= 0 || win_h <= 0) {
        return;
    }
    /* Cover viewport: scale so the PICT is at least as large as the window. */
    tile_w = img_w;
    tile_h = img_h;
    if (tile_w < win_w || tile_h < win_h) {
        float sx = (float)win_w / (float)(tile_w > 0 ? tile_w : 1);
        float sy = (float)win_h / (float)(tile_h > 0 ? tile_h : 1);
        float sc = sx > sy ? sx : sy;
        tile_w = (int)((float)tile_w * sc + 0.5f);
        tile_h = (int)((float)tile_h * sc + 0.5f);
    }
    /* Slight extra enlarge so parallax never exposes seams on one side only. */
    if (tile_w < win_w + 64) {
        tile_w = win_w + 64;
    }
    if (tile_h < win_h + 64) {
        tile_h = win_h + 64;
    }

    ox = (int)(-cam_x * depth);
    oy = (int)(-cam_y * depth);
    if (tile_w > 0) {
        ox %= tile_w;
        if (ox > 0) {
            ox -= tile_w;
        }
    }
    if (tile_h > 0) {
        oy %= tile_h;
        if (oy > 0) {
            oy -= tile_h;
        }
    }

    x0 = ox;
    y0 = oy;
    for (y = y0; y < win_h; y += tile_h) {
        for (x = x0; x < win_w; x += tile_w) {
            dst.x = x;
            dst.y = y;
            dst.w = tile_w;
            dst.h = tile_h;
            SDL_RenderCopy(ren, nebu_tex, NULL, &dst);
        }
    }
}

/* Engine glow under the hull when thrusting (forward or reverse). */
static void draw_engine_glow(SDL_Renderer *ren,
                             const nov_sprite *glow,
                             int glow_w,
                             int glow_h,
                             int frame,
                             float screen_x,
                             float screen_y,
                             int scale)
{
    SDL_Texture *tex;
    SDL_Rect dst;
    int fr;

    if (glow == NULL || glow->pixels == NULL || glow->frame_count <= 0) {
        return;
    }
    fr = frame;
    if (fr < 0) {
        fr = 0;
    }
    fr %= glow->frame_count;
    tex = frame_texture(ren, glow, fr);
    if (tex == NULL) {
        return;
    }
    dst.w = (glow_w > 0 ? glow_w : glow->width) * scale;
    dst.h = (glow_h > 0 ? glow_h : glow->height) * scale;
    dst.x = (int)screen_x - dst.w / 2;
    dst.y = (int)screen_y - dst.h / 2;
    /* Additive-ish: brighten over dark space / nebula. */
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureAlphaMod(tex, 230);
    SDL_RenderCopy(ren, tex, NULL, &dst);
    SDL_DestroyTexture(tex);
}

static void draw_npcs(SDL_Renderer *ren,
                      const nov_traffic *traffic,
                      float cam_x,
                      float cam_y,
                      int scale)
{
    int i;
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *n = &traffic->npcs[i];
        int frame;
        int frames_per;
        SDL_Texture *tex;
        SDL_Rect dst;
        float sx;
        float sy;

        if (!n->alive) {
            continue;
        }
        frames_per = n->shan.frames_per > 0 ? n->shan.frames_per : 36;
        frame = nov_body_frame(&n->body, frames_per);
        if (n->sprite.frame_count > 0) {
            frame %= n->sprite.frame_count;
        }
        sx = n->body.x - cam_x;
        sy = n->body.y - cam_y;

        /* Glow under hull while thrusters active. */
        if (n->has_glow && n->body.thrust != 0) {
            draw_engine_glow(ren, &n->glow, n->glow_w, n->glow_h, frame, sx, sy,
                             scale);
        }

        tex = frame_texture(ren, &n->sprite, frame);
        if (tex == NULL) {
            continue;
        }
        dst.w = n->sprite.width * scale;
        dst.h = n->sprite.height * scale;
        dst.x = (int)sx - dst.w / 2;
        dst.y = (int)sy - dst.h / 2;
        SDL_RenderCopy(ren, tex, NULL, &dst);
        SDL_DestroyTexture(tex);

        /* Tiny shield/armor pip */
        {
            SDL_Rect pip;
            pip.x = dst.x;
            pip.y = dst.y - 4;
            pip.h = 2;
            pip.w = dst.w;
            SDL_SetRenderDrawColor(ren, 40, 40, 60, 255);
            SDL_RenderFillRect(ren, &pip);
            if (n->cls.shields > 0) {
                pip.w = (int)((float)dst.w * (n->shields / (float)n->cls.shields));
                SDL_SetRenderDrawColor(ren, 80, 160, 255, 255);
                SDL_RenderFillRect(ren, &pip);
            }
        }
    }
}

static void draw_fx(SDL_Renderer *ren,
                    const nov_traffic *traffic,
                    float cam_x,
                    float cam_y)
{
    int i;
    for (i = 0; i < NOV_MAX_FX; i++) {
        const nov_fx *f = &traffic->fx[i];
        int fr;
        SDL_Texture *tex;
        SDL_Rect dst;

        if (!f->alive) {
            continue;
        }
        if (f->has_sprite && f->sprite.frame_count > 0) {
            /* FrameAdvance 100 → one sprite frame per 1/30 s. */
            float adv = f->frame_adv > 0.0f ? f->frame_adv : 100.0f;
            fr = (int)(f->age * 30.0f * (adv / 100.0f));
            if (fr >= f->sprite.frame_count) {
                fr = f->sprite.frame_count - 1;
            }
            if (fr < 0) {
                fr = 0;
            }
            tex = frame_texture(ren, &f->sprite, fr);
            if (tex != NULL) {
                dst.w = f->sprite.width;
                dst.h = f->sprite.height;
                dst.x = (int)(f->x - cam_x) - dst.w / 2;
                dst.y = (int)(f->y - cam_y) - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
                SDL_DestroyTexture(tex);
            }
        } else {
            SDL_Rect r;
            int s = 6 + (int)(f->age * 40.0f);
            r.w = s * 2;
            r.h = s * 2;
            r.x = (int)(f->x - cam_x) - s;
            r.y = (int)(f->y - cam_y) - s;
            SDL_SetRenderDrawColor(ren, 255, 180, 60, 255);
            SDL_RenderDrawRect(ren, &r);
        }
    }
}

static void draw_shots(SDL_Renderer *ren,
                       const nov_combat *combat,
                       float cam_x,
                       float cam_y)
{
    int i;
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        const nov_shot *s = &combat->shots[i];
        const nov_weapon_runtime *wr = NULL;
        int sx;
        int sy;
        int w;

        if (!s->alive) {
            continue;
        }
        sx = (int)(s->x - cam_x);
        sy = (int)(s->y - cam_y);

        /* Find weapon runtime for sprite (match by id). */
        for (w = 0; w < 4; w++) {
            if (combat->weapons[w].loaded &&
                combat->weapons[w].def.id == s->weap_id) {
                wr = &combat->weapons[w];
                break;
            }
        }

        if (wr != NULL && wr->has_sprite && wr->sprite.pixels != NULL) {
            int fr = 0;
            SDL_Texture *tex;
            if (wr->sprite.frame_count > 0) {
                /* Rotate sprite with shot heading if multi-frame sheet. */
                fr = (int)(s->heading_deg / 360.0f *
                           (float)wr->sprite.frame_count +
                           0.5f) %
                     wr->sprite.frame_count;
                if (fr < 0) {
                    fr = 0;
                }
            }
            tex = frame_texture(ren, &wr->sprite, fr);
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = wr->sprite.width;
                dst.h = wr->sprite.height;
                if (dst.w < 4) {
                    dst.w = 8;
                    dst.h = 8;
                }
                dst.x = sx - dst.w / 2;
                dst.y = sy - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
                SDL_DestroyTexture(tex);
            }
        } else {
            SDL_Rect r;
            r.w = 4;
            r.h = 4;
            r.x = sx - 2;
            r.y = sy - 2;
            SDL_SetRenderDrawColor(ren, 255, 220, 80, 255);
            SDL_RenderFillRect(ren, &r);
        }
    }
}

static void draw_stars(SDL_Renderer *ren, int win_w, int win_h, float cam_x,
                       float cam_y)
{
    int i;
    for (i = 0; i < 220; i++) {
        float depth = (i & 1) ? 0.3f : 0.65f;
        int seed_x = i * 157 + 13;
        int seed_y = i * 89 + 41;
        int sx = (int)((float)seed_x - cam_x * depth);
        int sy = (int)((float)seed_y - cam_y * depth);
        if (win_w > 0) {
            sx %= win_w;
            if (sx < 0) {
                sx += win_w;
            }
        }
        if (win_h > 0) {
            sy %= win_h;
            if (sy < 0) {
                sy += win_h;
            }
        }
        if (i & 1) {
            SDL_SetRenderDrawColor(ren, 100, 110, 140, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 190, 200, 230, 255);
        }
        SDL_RenderDrawPoint(ren, sx, sy);
    }
}

static void stellar_color(const nov_spob *s, Uint8 *r, Uint8 *g, Uint8 *b)
{
    unsigned h = (unsigned)s->graphics * 37u + (unsigned)s->id * 17u;
    if (s->flags1 & NOV_SPOB_STATION) {
        *r = 160;
        *g = 170;
        *b = 190;
        return;
    }
    if (s->flags1 & NOV_SPOB_UNINHABITED) {
        *r = (Uint8)(80 + (h % 40));
        *g = (Uint8)(100 + (h % 50));
        *b = (Uint8)(140 + (h % 60));
        return;
    }
    /* Earth-like default palette variation */
    *r = (Uint8)(40 + (h % 80));
    *g = (Uint8)(90 + (h % 100));
    *b = (Uint8)(50 + (h % 70));
    if (strcmp(s->name, "Earth") == 0) {
        *r = 50;
        *g = 110;
        *b = 180;
    } else if (strcmp(s->name, "Mars") == 0) {
        *r = 180;
        *g = 90;
        *b = 50;
    } else if (strcmp(s->name, "Jupiter") == 0) {
        *r = 200;
        *g = 150;
        *b = 90;
    }
}

static void draw_circle(SDL_Renderer *ren, int cx, int cy, int radius)
{
    int x;
    int y;
    int r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            int d2 = x * x + y * y;
            if (d2 <= r2 && d2 >= (radius - 1) * (radius - 1)) {
                SDL_RenderDrawPoint(ren, cx + x, cy + y);
            }
        }
    }
}

static void fill_circle(SDL_Renderer *ren, int cx, int cy, int radius)
{
    int x;
    int y;
    int r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            if (x * x + y * y <= r2) {
                SDL_RenderDrawPoint(ren, cx + x, cy + y);
            }
        }
    }
}

static void draw_stellars(SDL_Renderer *ren,
                          const nov_world *world,
                          float cam_x,
                          float cam_y,
                          int win_w,
                          int win_h,
                          const nov_stellar *highlight,
                          const nov_stellar *landable)
{
    int i;
    for (i = 0; i < world->stellar_count; i++) {
        const nov_stellar *st = &world->stellars[i];
        int sx;
        int sy;
        int rad;
        int half_w;
        int half_h;
        Uint8 r, g, b;

        if (!st->valid) {
            continue;
        }
        sx = (int)(st->wx - cam_x);
        sy = (int)(st->wy - cam_y);
        rad = (int)(st->radius);
        if (rad < 6) {
            rad = 6;
        }
        half_w = st->disp_w > 0 ? st->disp_w / 2 : rad;
        half_h = st->disp_h > 0 ? st->disp_h / 2 : rad;
        /* Cull if far off-screen */
        if (sx + half_w < -80 || sy + half_h < -80 || sx - half_w > win_w + 80 ||
            sy - half_h > win_h + 80) {
            continue;
        }

        if (st->has_sprite && st->sprite.pixels != NULL) {
            int fr = st->frame;
            SDL_Texture *tex;
            if (fr < 0 || fr >= st->sprite.frame_count) {
                fr = 0;
            }
            tex = frame_texture(ren, &st->sprite, fr);
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = st->disp_w > 0 ? st->disp_w : st->sprite.width;
                dst.h = st->disp_h > 0 ? st->disp_h : st->sprite.height;
                dst.x = sx - dst.w / 2;
                dst.y = sy - dst.h / 2;
                SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
                SDL_RenderCopy(ren, tex, NULL, &dst);
                SDL_DestroyTexture(tex);
            }
        } else {
            /* Fallback if art missing */
            stellar_color(&st->spob, &r, &g, &b);
            SDL_SetRenderDrawColor(ren, r, g, b, 255);
            {
                int body_r = rad / 2;
                if (body_r < 12) {
                    body_r = 12;
                }
                if (body_r > 48) {
                    body_r = 48;
                }
                fill_circle(ren, sx, sy, body_r);
                draw_circle(ren, sx, sy, body_r);
            }
        }

        /* Land AABB outline (original uses box, not circle). */
        if (st == landable || (st == highlight && nov_spob_can_land(&st->spob))) {
            SDL_Rect box;
            box.x = sx - rad;
            box.y = sy - rad;
            box.w = rad * 2;
            box.h = rad * 2;
            if (st == landable) {
                SDL_SetRenderDrawColor(ren, 80, 255, 120, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 255, 200, 60, 255);
            }
            SDL_RenderDrawRect(ren, &box);
            if (st == landable) {
                box.x -= 2;
                box.y -= 2;
                box.w += 4;
                box.h += 4;
                SDL_RenderDrawRect(ren, &box);
            }
        } else if (st == highlight) {
            SDL_SetRenderDrawColor(ren, 180, 180, 200, 255);
            draw_circle(ren, sx, sy, half_w + 4);
        }
    }
}

/*
 * Port dialog chrome (PE path: Ghidra first).
 * FUN_004cf760(dlog_id) loads DLOG+DITL; PICT via FUN_004b9050(0x213x).
 *
 *   Spaceport  FUN_?          DLOG 1000  PICT 8500
 *   Trade      FUN_0048c730   DLOG 1001  PICT 8510
 *   Outfit     FUN_0048ea70   DLOG 1002  PICT 8502
 *   Shipyard   FUN_00492f30   DLOG 1004  PICT 8501
 *   MissionBBS FUN_0043c470   DLOG 1006  PICT 8505
 *   Bar        FUN_0047c8e0   DLOG 1013/1021  PICT 8503/8504
 *   OfferMisn  FUN_00442510   DLOG 1016/1020
 *
 * Buttons: STR# 150. Hit-test: DITL userItems (mouse in PE).
 */
enum {
    NOV_DLOG_SPACEPORT = 1000,
    NOV_DLOG_TRADE = 1001,
    NOV_DLOG_OUTFIT = 1002,
    NOV_DLOG_SHIPYARD = 1004,
    NOV_DLOG_MISSION = 1006,
    NOV_DLOG_BAR = 1013,
    NOV_DLOG_OFFER = 1016, /* PE FUN_00442510 Single Mission */
    NOV_DLOG_GAMBLE = 1023, /* PE 0x3ff FUN_0047dc50 */
    NOV_DLOG_NEWS = 1014,   /* PE 0x3f6 FUN_0047d180 */
    NOV_PICT_SPACEPORT = 8500,
    NOV_PICT_SHIPYARD = 8501,
    NOV_PICT_OUTFIT = 8502,
    NOV_PICT_BAR = 8503,
    NOV_PICT_MISSION = 8505,
    NOV_PICT_TRADE = 8510, /* PE 0x213e */
    NOV_PICT_OFFER = 8528, /* Single mission + pict; 1016 uses stacked 8521-23 */
    NOV_PICT_GAMBLE = 8529, /* PE 0x2151 */
    NOV_PICT_NEWS = 9000,   /* default holovid; gov may override */
    NOV_STR_BUTTONS = 150
};

/* Gamble DITL 1023 (1-based). */
enum {
    NOV_GMB_DONE = 1,
    NOV_GMB_HELP = 2,
    NOV_GMB_PICK0 = 3 /* picks 3..6 = four faces */
};

/* Trade DITL 1001: PE local_22 hit items */
enum {
    NOV_TRD_DONE = 1,
    NOV_TRD_ROW0 = 4, /* rows 4..11 = commodities 0..7 (we use 0..5) */
    NOV_TRD_BUY = 13,
    NOV_TRD_SELL = 14,
    NOV_TRD_STATUS = 15
};

/* Offer DITL 1016: items often disabled in resource; use full dialog + labels */
enum {
    NOV_OFF_ACCEPT = 1,
    NOV_OFF_REFUSE = 2,
    NOV_OFF_TEXT = 3
};

/* Spaceport service slots: left col top→bottom, then right, then Leave. */
static const int k_spob_left_items[] = {11, 10, 7, 13}; /* 1-based DITL */
static const int k_spob_right_items[] = {9, 8, 4, 12};
static const int k_spob_leave_item = 1;

/* Outfit DITL 1002 (1-based): list=5 desc=6 preview=8 buy=1 done=7 */
enum {
    NOV_OUT_BUY = 1,
    NOV_OUT_LIST = 5,
    NOV_OUT_DESC = 6,
    NOV_OUT_DONE = 7,
    NOV_OUT_PREVIEW = 8, /* PE content well for outfit PICT */
    NOV_OUT_UP = 10,
    NOV_OUT_DN = 11
};

/* Shipyard DITL 1004: list=5 desc=6 preview=8 buy=1 done=7 */
enum {
    NOV_SHY_BUY = 1,
    NOV_SHY_LIST = 5,
    NOV_SHY_DESC = 6,
    NOV_SHY_DONE = 7,
    NOV_SHY_PREVIEW = 8, /* PE shipyard portrait */
    NOV_SHY_UP = 12,
    NOV_SHY_DN = 13
};

/* Mission select DITL 1006: list=2, title=5, text=4 (right), accept=1 cancel=7 */
enum {
    NOV_MIS_ACCEPT = 1,
    NOV_MIS_LIST = 2,
    NOV_MIS_SCROLL = 3,
    NOV_MIS_TEXT = 4,  /* right briefing pane */
    NOV_MIS_TITLE = 5, /* right title line */
    NOV_MIS_CANCEL = 7
};

/*
 * Bar DITL 1013: PE enables disabled userItems at runtime (FUN_0047c8e0).
 * Item map (PE hit local_12):
 *   1 leave  2 gamble  3 holovid  5 hire escort  6 bar mission offer
 *   7 desc   8 player info  9 map/info  10 escorts
 * Item 4 is unused in the PE event loop.
 */
enum {
    NOV_BAR_DONE = 1,
    NOV_BAR_GAMBLE = 2,
    NOV_BAR_NEWS = 3,
    NOV_BAR_HIRE = 5,
    NOV_BAR_MISSION = 6, /* FUN_00448670(1) next bar mission — not Mission BBS */
    NOV_BAR_DESC = 7,
    NOV_BAR_PLAYER = 8,
    NOV_BAR_MAP = 9,
    NOV_BAR_ESCORTS = 10
};

/* Preview PICT conventions (CE data): outf 6000+(id-128), ship 5000+(id-128). */
enum {
    NOV_PICT_OUTF_BASE = 6000,
    NOV_PICT_SHIP_BASE = 5000
};

typedef struct port_dlg {
    nov_ditl     ditl;
    nov_dlog     dlog;
    SDL_Texture *bg;
    int          bg_w;
    int          bg_h;
    int          ox;
    int          oy;
    int          sw;
    int          sh;
    float        sx;
    float        sy;
    int          loaded;
    nov_i16      dlog_id;
    nov_i16      pict_id;
} port_dlg;

/* PE FUN_0047dc50 gamble state (clean-room). */
typedef struct bar_gamble {
    int  bet;       /* last stake taken */
    int  pick;      /* 0..3 player choice, -1 idle */
    int  house;     /* 0..3 house face */
    int  phase;     /* 0 ready, 1 showing result */
    char msg[160];
} bar_gamble;

typedef struct port_ui {
    port_dlg     spaceport;
    port_dlg     outfit;
    port_dlg     shipyard;
    port_dlg     mission;
    port_dlg     bar;
    port_dlg     trade;
    port_dlg     offer;
    port_dlg     gamble; /* DLOG 1023 + PICT 8529 */
    port_dlg     news;   /* DLOG 1014 + PICT 9000 */
    nov_strl     btn_labels;
    /* PE FUN_0048bc90: PICT 7500/7501/7502 left/mid/right bright. */
    SDL_Texture *btn_l;
    SDL_Texture *btn_m;
    SDL_Texture *btn_r;
    int          btn_lw;
    int          btn_mw;
    int          btn_rw;
    int          btn_h;
    /* Cached shop preview PICT. */
    SDL_Texture *preview;
    nov_i16      preview_id;
    int          preview_w;
    int          preview_h;
    bar_gamble   gmb;
    /* After LAND_OFFER, return here (bar vs mission board). */
    int          offer_return;
    /* Spaceport: DITL item index 0-based → hub action id, or -1. */
    int          item_hub[NOV_DITL_MAX_ITEMS];
} port_ui;

static void port_dlg_free(port_dlg *d)
{
    if (d == NULL) {
        return;
    }
    if (d->bg != NULL) {
        SDL_DestroyTexture(d->bg);
        d->bg = NULL;
    }
    memset(d, 0, sizeof(*d));
}

static void port_ui_free(port_ui *p)
{
    if (p == NULL) {
        return;
    }
    port_dlg_free(&p->spaceport);
    port_dlg_free(&p->outfit);
    port_dlg_free(&p->shipyard);
    port_dlg_free(&p->mission);
    port_dlg_free(&p->bar);
    port_dlg_free(&p->trade);
    port_dlg_free(&p->offer);
    port_dlg_free(&p->gamble);
    port_dlg_free(&p->news);
    if (p->btn_l) {
        SDL_DestroyTexture(p->btn_l);
    }
    if (p->btn_m) {
        SDL_DestroyTexture(p->btn_m);
    }
    if (p->btn_r) {
        SDL_DestroyTexture(p->btn_r);
    }
    if (p->preview) {
        SDL_DestroyTexture(p->preview);
    }
    memset(p, 0, sizeof(*p));
    {
        int i;
        for (i = 0; i < NOV_DITL_MAX_ITEMS; i++) {
            p->item_hub[i] = -1;
        }
    }
    p->offer_return = LAND_MISSIONS;
}

static SDL_Texture *load_pict_tex(SDL_Renderer *ren,
                                  const nov_store *store,
                                  nov_i16 id,
                                  int *out_w,
                                  int *out_h)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;
    SDL_Texture *tex;
    size_t i;

    memcpy(t.bytes, "PICT", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NULL;
    }
    blob = nov_store_data(store, ref, &len);
    memset(&img, 0, sizeof(img));
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NULL;
    }
    /* UI chrome: force opaque (decoder punches nebula-style holes in dark). */
    if (img.pixels != NULL) {
        for (i = 0; i < (size_t)img.width * (size_t)img.height; i++) {
            img.pixels[i * 4u + 3u] = 255;
        }
    }
    tex = image_texture(ren, &img);
    if (out_w) {
        *out_w = img.width;
    }
    if (out_h) {
        *out_h = img.height;
    }
    nov_image_free(&img);
    return tex;
}

static int port_dlg_load(port_dlg *d,
                         SDL_Renderer *ren,
                         const nov_store *store,
                         nov_i16 dlog_id,
                         nov_i16 pict_id)
{
    nov_type t_pict;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;

    if (d == NULL || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    port_dlg_free(d);
    if (nov_dlog_load(&d->dlog, store, dlog_id) != NOV_OK) {
        return NOV_ERR_NOTFOUND;
    }
    if (nov_ditl_load(&d->ditl, store, dlog_id) != NOV_OK) {
        return NOV_ERR_NOTFOUND;
    }
    memcpy(t_pict.bytes, "PICT", 4);
    ref = nov_store_find(store, &t_pict, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    memset(&img, 0, sizeof(img));
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    d->bg = image_texture(ren, &img);
    d->bg_w = img.width;
    d->bg_h = img.height;
    nov_image_free(&img);
    if (d->bg == NULL) {
        return NOV_ERR_NOMEM;
    }
    d->dlog_id = dlog_id;
    d->pict_id = pict_id;
    d->loaded = 1;
    return NOV_OK;
}

static int port_ui_load_all(port_ui *p, SDL_Renderer *ren, const nov_store *store)
{
    int i;
    int n_ok = 0;
    if (p == NULL) {
        return NOV_ERR_ARG;
    }
    port_ui_free(p);
    for (i = 0; i < NOV_DITL_MAX_ITEMS; i++) {
        p->item_hub[i] = -1;
    }
    (void)nov_strl_load(&p->btn_labels, store, NOV_STR_BUTTONS);
    if (port_dlg_load(&p->spaceport, ren, store, NOV_DLOG_SPACEPORT,
                      NOV_PICT_SPACEPORT) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->outfit, ren, store, NOV_DLOG_OUTFIT, NOV_PICT_OUTFIT) ==
        NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->shipyard, ren, store, NOV_DLOG_SHIPYARD,
                      NOV_PICT_SHIPYARD) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->mission, ren, store, NOV_DLOG_MISSION,
                      NOV_PICT_MISSION) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->bar, ren, store, NOV_DLOG_BAR, NOV_PICT_BAR) ==
        NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->trade, ren, store, NOV_DLOG_TRADE, NOV_PICT_TRADE) ==
        NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->offer, ren, store, NOV_DLOG_OFFER, NOV_PICT_OFFER) ==
        NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->gamble, ren, store, NOV_DLOG_GAMBLE, NOV_PICT_GAMBLE) ==
        NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->news, ren, store, NOV_DLOG_NEWS, NOV_PICT_NEWS) ==
        NOV_OK) {
        n_ok++;
    } else if (port_dlg_load(&p->news, ren, store, NOV_DLOG_NEWS, 9001) ==
               NOV_OK) {
        n_ok++;
    }
    p->btn_l = load_pict_tex(ren, store, 7500, &p->btn_lw, &p->btn_h);
    p->btn_m = load_pict_tex(ren, store, 7501, &p->btn_mw, NULL);
    p->btn_r = load_pict_tex(ren, store, 7502, &p->btn_rw, NULL);
    if (p->btn_m != NULL && p->btn_h <= 0) {
        int th = 0;
        SDL_QueryTexture(p->btn_m, NULL, NULL, NULL, &th);
        p->btn_h = th;
    }
    p->offer_return = LAND_MISSIONS;
    memset(&p->gmb, 0, sizeof(p->gmb));
    p->gmb.pick = -1;
    p->gmb.house = -1;
    printf("Port UI: loaded %d/9 dialogs (DLOG+DITL+PICT)  STR# %d labels=%d  "
           "btns %s  gamble=%s news=%s\n",
           n_ok, NOV_STR_BUTTONS, p->btn_labels.count,
           (p->btn_l && p->btn_m && p->btn_r) ? "7500-02" : "fallback",
           p->gamble.loaded ? "ok" : "no", p->news.loaded ? "ok" : "no");
    return n_ok > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/* Map available hub services onto spaceport DITL slots (left then right). */
static void port_ui_bind_hub(port_ui *p, const int *hub_ids, int hub_n)
{
    int slots[8];
    int nslots = 0;
    int i;
    int si = 0;

    if (p == NULL) {
        return;
    }
    for (i = 0; i < NOV_DITL_MAX_ITEMS; i++) {
        p->item_hub[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        slots[nslots++] = k_spob_left_items[i] - 1;
    }
    for (i = 0; i < 4; i++) {
        slots[nslots++] = k_spob_right_items[i] - 1;
    }
    for (i = 0; i < hub_n && si < nslots; i++) {
        if (hub_ids[i] == HUB_LEAVE) {
            continue;
        }
        p->item_hub[slots[si++]] = hub_ids[i];
    }
    if (k_spob_leave_item - 1 < NOV_DITL_MAX_ITEMS) {
        p->item_hub[k_spob_leave_item - 1] = HUB_LEAVE;
    }
}

/*
 * Layout to DLOG size only (PE FUN_004cf760 window = DLOG rect).
 * DITL items can sit outside the dialog (bar items 4/6/8–10, spaceport leave);
 * those are not part of the drawn chrome — do not expand/stretch to fit them.
 */
static void port_dlg_layout(port_dlg *d, int view_w, int view_h)
{
    int virt_w;
    int virt_h;
    float fit;

    if (d == NULL || !d->loaded) {
        return;
    }
    virt_w = d->dlog.width > 0 ? d->dlog.width : d->bg_w;
    virt_h = d->dlog.height > 0 ? d->dlog.height : d->bg_h;
    if (virt_w < 1) {
        virt_w = 1;
    }
    if (virt_h < 1) {
        virt_h = 1;
    }
    fit = (float)(view_w - 24) / (float)virt_w;
    {
        float fy = (float)(view_h - 24) / (float)virt_h;
        if (fy < fit) {
            fit = fy;
        }
    }
    if (fit > 1.0f) {
        fit = 1.0f;
    }
    if (fit < 0.25f) {
        fit = 0.25f;
    }
    d->sx = fit;
    d->sy = fit;
    d->sw = (int)((float)virt_w * fit + 0.5f);
    d->sh = (int)((float)virt_h * fit + 0.5f);
    d->ox = (view_w - d->sw) / 2;
    d->oy = (view_h - d->sh) / 2;
}

/* 1 if DITL item center is inside the DLOG frame (drawn chrome). */
static int port_dlg_item_in_frame(const port_dlg *d, int item1)
{
    const nov_ditl_item *it;
    int item0;
    int cy;
    if (d == NULL || !d->loaded) {
        return 0;
    }
    item0 = item1 - 1;
    if (item0 < 0 || item0 >= d->ditl.count) {
        return 0;
    }
    it = &d->ditl.items[item0];
    cy = ((int)it->top + (int)it->bottom) / 2;
    if (cy < 0 || cy >= d->dlog.height) {
        return 0;
    }
    return 1;
}

/* item1 = 1-based DITL index (PE FUN_004cf960 style). */
static void port_dlg_item_rect(const port_dlg *d, int item1, SDL_Rect *r)
{
    const nov_ditl_item *it;
    int item0;
    if (d == NULL || r == NULL) {
        return;
    }
    item0 = item1 - 1;
    if (item0 < 0 || item0 >= d->ditl.count) {
        r->x = r->y = r->w = r->h = 0;
        return;
    }
    it = &d->ditl.items[item0];
    r->x = d->ox + (int)((float)it->left * d->sx + 0.5f);
    r->y = d->oy + (int)((float)it->top * d->sy + 0.5f);
    r->w = (int)((float)(it->right - it->left) * d->sx + 0.5f);
    r->h = (int)((float)(it->bottom - it->top) * d->sy + 0.5f);
    if (r->w < 1) {
        r->w = 1;
    }
    if (r->h < 1) {
        r->h = 1;
    }
}

static int port_dlg_hit(const port_dlg *d, int mx, int my)
{
    int i;
    if (d == NULL || !d->loaded) {
        return 0;
    }
    for (i = d->ditl.count; i >= 1; i--) {
        SDL_Rect r;
        port_dlg_item_rect(d, i, &r);
        if (r.w <= 0 || r.h <= 0) {
            continue;
        }
        if (mx >= r.x && mx < r.x + r.w && my >= r.y && my < r.y + r.h) {
            return i;
        }
    }
    return 0;
}

/*
 * Draw dialog PICT. dim_alpha 0 = no backdrop dim (base spaceport).
 * Submenus use light dim so landing screen still shows around the float.
 */
static void port_dlg_draw_chrome(SDL_Renderer *ren,
                                 port_dlg *d,
                                 int view_w,
                                 int view_h,
                                 int dim_alpha)
{
    SDL_Rect dst;
    if (d == NULL || !d->loaded || ren == NULL) {
        return;
    }
    port_dlg_layout(d, view_w, view_h);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    if (dim_alpha > 0) {
        SDL_SetRenderDrawColor(ren, 0, 0, 0, (Uint8)(dim_alpha > 255 ? 255 : dim_alpha));
        {
            SDL_Rect full;
            full.x = 0;
            full.y = 0;
            full.w = view_w;
            full.h = view_h;
            SDL_RenderFillRect(ren, &full);
        }
    }
    /* PE FUN_0047cfe0 / FUN_004b9070: PICT blitted to DLOG rect only. */
    dst.x = d->ox;
    dst.y = d->oy;
    dst.w = d->sw > 0 ? d->sw : (int)((float)d->dlog.width * d->sx + 0.5f);
    dst.h = d->sh > 0 ? d->sh : (int)((float)d->dlog.height * d->sy + 0.5f);
    if (dst.w < 1) {
        dst.w = 1;
    }
    if (dst.h < 1) {
        dst.h = 1;
    }
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderFillRect(ren, &dst);
    SDL_SetTextureBlendMode(d->bg, SDL_BLENDMODE_BLEND);
    SDL_RenderCopy(ren, d->bg, NULL, &dst);
}

static void port_preview_ensure(port_ui *p,
                                SDL_Renderer *ren,
                                const nov_store *store,
                                nov_i16 pict_id)
{
    if (p == NULL) {
        return;
    }
    if (p->preview != NULL && p->preview_id == pict_id) {
        return;
    }
    if (p->preview != NULL) {
        SDL_DestroyTexture(p->preview);
        p->preview = NULL;
    }
    p->preview_id = pict_id;
    p->preview_w = 0;
    p->preview_h = 0;
    if (pict_id < 128 || store == NULL || ren == NULL) {
        return;
    }
    p->preview =
        load_pict_tex(ren, store, pict_id, &p->preview_w, &p->preview_h);
}

static void port_preview_draw(SDL_Renderer *ren,
                              port_ui *p,
                              const SDL_Rect *well)
{
    SDL_Rect dst;
    float sc;
    float sy;
    if (ren == NULL || p == NULL || p->preview == NULL || well == NULL ||
        well->w < 8 || well->h < 8 || p->preview_w < 1) {
        return;
    }
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderFillRect(ren, well);
    sc = (float)(well->w - 8) / (float)p->preview_w;
    sy = (float)(well->h - 8) / (float)p->preview_h;
    if (sy < sc) {
        sc = sy;
    }
    if (sc > 1.0f) {
        sc = 1.0f;
    }
    dst.w = (int)((float)p->preview_w * sc);
    dst.h = (int)((float)p->preview_h * sc);
    dst.x = well->x + (well->w - dst.w) / 2;
    dst.y = well->y + (well->h - dst.h) / 2;
    SDL_SetTextureBlendMode(p->preview, SDL_BLENDMODE_BLEND);
    SDL_RenderCopy(ren, p->preview, NULL, &dst);
}

/* Draw 3-part button (PE 7500/7501/7502) into rect; label centered. */
static void port_draw_slice_btn(SDL_Renderer *ren,
                                const port_ui *pui,
                                const SDL_Rect *r,
                                const char *label,
                                int selected)
{
    if (r == NULL || r->w < 4 || r->h < 4) {
        return;
    }
    if (pui != NULL && pui->btn_l != NULL && pui->btn_m != NULL &&
        pui->btn_r != NULL && pui->btn_lw > 0 && pui->btn_mw > 0 &&
        pui->btn_rw > 0) {
        int mid_w = r->w - pui->btn_lw - pui->btn_rw;
        SDL_Rect dl, dm, dr;
        int x = r->x;
        int y = r->y + (r->h - pui->btn_h) / 2;
        if (pui->btn_h > r->h) {
            y = r->y;
        }
        if (mid_w < 1) {
            mid_w = 1;
        }
        dl.x = x;
        dl.y = y;
        dl.w = pui->btn_lw;
        dl.h = (pui->btn_h <= r->h) ? pui->btn_h : r->h;
        dm.x = x + pui->btn_lw;
        dm.y = y;
        dm.w = mid_w;
        dm.h = dl.h;
        dr.x = dm.x + mid_w;
        dr.y = y;
        dr.w = pui->btn_rw;
        dr.h = dl.h;
        SDL_SetTextureBlendMode(pui->btn_l, SDL_BLENDMODE_BLEND);
        SDL_SetTextureBlendMode(pui->btn_m, SDL_BLENDMODE_BLEND);
        SDL_SetTextureBlendMode(pui->btn_r, SDL_BLENDMODE_BLEND);
        if (selected) {
            SDL_SetTextureColorMod(pui->btn_l, 180, 255, 180);
            SDL_SetTextureColorMod(pui->btn_m, 180, 255, 180);
            SDL_SetTextureColorMod(pui->btn_r, 180, 255, 180);
        } else {
            SDL_SetTextureColorMod(pui->btn_l, 255, 255, 255);
            SDL_SetTextureColorMod(pui->btn_m, 255, 255, 255);
            SDL_SetTextureColorMod(pui->btn_r, 255, 255, 255);
        }
        SDL_RenderCopy(ren, pui->btn_l, NULL, &dl);
        /* Tile middle slice. */
        {
            int mx = dm.x;
            while (mx < dm.x + dm.w) {
                SDL_Rect tile;
                int tw = pui->btn_mw;
                if (mx + tw > dm.x + dm.w) {
                    tw = dm.x + dm.w - mx;
                }
                tile.x = mx;
                tile.y = dm.y;
                tile.w = tw;
                tile.h = dm.h;
                {
                    SDL_Rect src;
                    src.x = 0;
                    src.y = 0;
                    src.w = tw;
                    src.h = pui->btn_h > 0 ? pui->btn_h : dm.h;
                    SDL_RenderCopy(ren, pui->btn_m, &src, &tile);
                }
                mx += pui->btn_mw;
            }
        }
        SDL_RenderCopy(ren, pui->btn_r, NULL, &dr);
    } else {
        if (selected) {
            SDL_SetRenderDrawColor(ren, 70, 130, 90, 230);
        } else {
            SDL_SetRenderDrawColor(ren, 30, 36, 48, 210);
        }
        SDL_RenderFillRect(ren, r);
        SDL_SetRenderDrawColor(ren, selected ? 180 : 120, selected ? 220 : 160,
                               selected ? 160 : 100, 255);
        SDL_RenderDrawRect(ren, r);
    }
    if (label != NULL && label[0] != '\0') {
        int tw = nov_font_text_w(label, 1);
        int tx = r->x + (r->w - tw) / 2;
        int ty = r->y + (r->h - NOV_FONT_CELL_H) / 2;
        if (tx < r->x + 2) {
            tx = r->x + 2;
        }
        SDL_SetRenderDrawColor(ren, 20, 20, 28, 255);
        nov_font_draw_clip(ren, tx + 1, ty + 1, label, 1, r->x, r->y, r->w, r->h);
        SDL_SetRenderDrawColor(ren, 240, 240, 250, 255);
        nov_font_draw_clip(ren, tx, ty, label, 1, r->x, r->y, r->w, r->h);
    }
}

static void port_dlg_draw_btn(SDL_Renderer *ren,
                              const port_ui *pui,
                              const port_dlg *d,
                              int item1,
                              const char *label,
                              int selected)
{
    SDL_Rect r;
    port_dlg_item_rect(d, item1, &r);
    port_draw_slice_btn(ren, pui, &r, label, selected);
}

/* Screen click → hub action, or -1. */
static int port_ui_click_hub(const port_ui *p, int mx, int my)
{
    int i;
    if (p == NULL || !p->spaceport.loaded) {
        return -1;
    }
    for (i = p->spaceport.ditl.count - 1; i >= 0; i--) {
        SDL_Rect r;
        if (p->item_hub[i] < 0) {
            continue;
        }
        port_dlg_item_rect(&p->spaceport, i + 1, &r);
        if (mx >= r.x && mx < r.x + r.w && my >= r.y && my < r.y + r.h) {
            return p->item_hub[i];
        }
    }
    return -1;
}

static int hub_btn_str(int hub)
{
    switch (hub) {
    case HUB_LEAVE:
        return NOV_BTN_LEAVE;
    case HUB_OUTFIT:
        return NOV_BTN_OUTFIT;
    case HUB_SHIPYARD:
        return NOV_BTN_SHIPYARD;
    case HUB_BAR:
        return NOV_BTN_BAR;
    case HUB_MISSIONS:
        return NOV_BTN_MISSION_BBS;
    case HUB_TRADE:
        return NOV_BTN_TRADE;
    default:
        return 0;
    }
}

static void draw_port_spaceport(SDL_Renderer *ren,
                                port_ui *p,
                                int view_w,
                                int view_h,
                                SDL_Texture *landscape,
                                const nov_stellar *st,
                                const char *landing_desc,
                                int hub_sel,
                                const int *hub_ids,
                                int hub_n)
{
    port_dlg *d;
    int i;

    if (p == NULL || !p->spaceport.loaded || ren == NULL) {
        return;
    }
    d = &p->spaceport;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 0);

    /* Landscape into DITL item #5 (large top userItem). */
    {
        SDL_Rect lr;
        port_dlg_item_rect(d, 5, &lr);
        if (lr.w > 8 && lr.h > 8) {
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderFillRect(ren, &lr);
        }
        if (landscape != NULL && lr.w > 8 && lr.h > 8) {
            int tw = 0;
            int th = 0;
            SDL_QueryTexture(landscape, NULL, NULL, &tw, &th);
            if (tw > 0 && th > 0) {
                SDL_Rect pic;
                float sc = (float)lr.w / (float)tw;
                float sy = (float)lr.h / (float)th;
                if (sy < sc) {
                    sc = sy;
                }
                pic.w = (int)((float)tw * sc);
                pic.h = (int)((float)th * sc);
                pic.x = lr.x + (lr.w - pic.w) / 2;
                pic.y = lr.y + (lr.h - pic.h) / 2;
                SDL_SetTextureBlendMode(landscape, SDL_BLENDMODE_BLEND);
                SDL_RenderCopy(ren, landscape, NULL, &pic);
            }
        } else if (st != NULL && st->has_sprite) {
            SDL_Texture *tex = frame_texture(ren, &st->sprite, st->frame);
            if (tex != NULL) {
                SDL_Rect pic;
                pic.w = lr.w / 2;
                pic.h = lr.h / 2;
                pic.x = lr.x + (lr.w - pic.w) / 2;
                pic.y = lr.y + (lr.h - pic.h) / 2;
                SDL_RenderCopy(ren, tex, NULL, &pic);
                SDL_DestroyTexture(tex);
            }
        }
    }

    if (landing_desc != NULL && landing_desc[0] != '\0') {
        SDL_Rect well;
        port_dlg_item_rect(d, 6, &well);
        if (well.w > 20 && well.h > 20) {
            SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
            (void)nov_font_draw_wrapped(ren, well.x + 6, well.y + 6, well.w - 12,
                                        well.h - 12, landing_desc, 1);
        }
    }

    for (i = 0; i < d->ditl.count; i++) {
        int hub = p->item_hub[i];
        const char *lab;
        int selected = 0;
        int bi;
        if (hub < 0) {
            continue;
        }
        for (bi = 0; bi < hub_n; bi++) {
            if (hub_ids[bi] == hub && bi == hub_sel) {
                selected = 1;
                break;
            }
        }
        lab = nov_strl_get(&p->btn_labels, hub_btn_str(hub));
        if (lab[0] == '\0') {
            lab = hub_name(hub);
        }
        port_dlg_draw_btn(ren, p, d, i + 1, lab, selected);
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* Outfit: PE FUN_0048ea70 → DLOG 1002 + PICT 8502. */
static void draw_port_outfit(SDL_Renderer *ren,
                             port_ui *p,
                             int view_w,
                             int view_h,
                             const nov_port_outfit_list *outfits,
                             const nov_store *store)
{
    port_dlg *d;
    SDL_Rect list;
    SDL_Rect desc_r;
    int i;
    int show;
    int start;
    int row_h;
    nov_desc desc;
    char line[96];

    if (p == NULL || !p->outfit.loaded || outfits == NULL || outfits->count <= 0) {
        return;
    }
    d = &p->outfit;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    port_dlg_item_rect(d, NOV_OUT_LIST, &list);
    port_dlg_item_rect(d, NOV_OUT_DESC, &desc_r);

    row_h = NOV_FONT_CELL_H + 6;
    if (row_h < 14) {
        row_h = 14;
    }
    show = list.h / row_h;
    if (show < 1) {
        show = 1;
    }
    if (show > outfits->count) {
        show = outfits->count;
    }
    start = outfits->selected - show / 2;
    if (start < 0) {
        start = 0;
    }
    if (start + show > outfits->count) {
        start = outfits->count - show;
    }
    if (start < 0) {
        start = 0;
    }

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_RenderFillRect(ren, &list);
    for (i = 0; i < show; i++) {
        int idx = start + i;
        SDL_Rect row;
        row.x = list.x + 2;
        row.y = list.y + 2 + i * row_h;
        row.w = list.w - 4;
        row.h = row_h - 1;
        if (idx == outfits->selected) {
            SDL_SetRenderDrawColor(ren, 50, 90, 150, 255);
            SDL_RenderFillRect(ren, &row);
        }
        snprintf(line, sizeof(line), "%s  %d cr", outfits->items[idx].name,
                 (int)outfits->items[idx].cost);
        SDL_SetRenderDrawColor(ren, 230, 235, 245, 255);
        nov_font_draw_clip(ren, row.x + 4, row.y + 2, line, 1, row.x, row.y,
                           row.w - 2, row.h);
    }

    /* Desc in middle well; preview PICT 6000+(id-128) in item 8. */
    memset(&desc, 0, sizeof(desc));
    if (store != NULL &&
        nov_desc_load(&desc, store,
                      nov_outf_desc_id(outfits->items[outfits->selected].id)) ==
            NOV_OK) {
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
        SDL_RenderFillRect(ren, &desc_r);
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, desc_r.x + 4, desc_r.y + 4,
                                    desc_r.w - 8, desc_r.h - 8, desc.text, 1);
    }
    {
        SDL_Rect prev;
        nov_i16 pid = (nov_i16)(NOV_PICT_OUTF_BASE +
                                ((int)outfits->items[outfits->selected].id - 128));
        port_dlg_item_rect(d, NOV_OUT_PREVIEW, &prev);
        port_preview_ensure(p, ren, store, pid);
        port_preview_draw(ren, p, &prev);
    }

    port_dlg_draw_btn(ren, p, d, NOV_OUT_BUY, nov_strl_get(&p->btn_labels, NOV_BTN_BUY),
                      0);
    port_dlg_draw_btn(ren, p, d, NOV_OUT_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    port_dlg_draw_btn(ren, p, d, NOV_OUT_UP, "^", 0);
    port_dlg_draw_btn(ren, p, d, NOV_OUT_DN, "v", 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* Shipyard: PE FUN_00492f30 → DLOG 1004 + PICT 8501. */
static void draw_port_shipyard(SDL_Renderer *ren,
                               port_ui *p,
                               int view_w,
                               int view_h,
                               const nov_port_ship_list *ships,
                               const nov_store *store)
{
    port_dlg *d;
    SDL_Rect list;
    SDL_Rect desc_r;
    int i;
    int show;
    int start;
    int row_h;
    nov_desc desc;
    char line[96];

    if (p == NULL || !p->shipyard.loaded || ships == NULL || ships->count <= 0) {
        return;
    }
    d = &p->shipyard;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    port_dlg_item_rect(d, NOV_SHY_LIST, &list);
    port_dlg_item_rect(d, NOV_SHY_DESC, &desc_r);

    row_h = NOV_FONT_CELL_H + 6;
    show = list.h / row_h;
    if (show < 1) {
        show = 1;
    }
    if (show > ships->count) {
        show = ships->count;
    }
    start = ships->selected - show / 2;
    if (start < 0) {
        start = 0;
    }
    if (start + show > ships->count) {
        start = ships->count - show;
    }
    if (start < 0) {
        start = 0;
    }

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_RenderFillRect(ren, &list);
    for (i = 0; i < show; i++) {
        int idx = start + i;
        SDL_Rect row;
        row.x = list.x + 2;
        row.y = list.y + 2 + i * row_h;
        row.w = list.w - 4;
        row.h = row_h - 1;
        if (idx == ships->selected) {
            SDL_SetRenderDrawColor(ren, 140, 90, 30, 255);
            SDL_RenderFillRect(ren, &row);
        }
        snprintf(line, sizeof(line), "%s  %d cr", ships->items[idx].name,
                 (int)ships->items[idx].cost);
        SDL_SetRenderDrawColor(ren, 230, 235, 245, 255);
        nov_font_draw_clip(ren, row.x + 4, row.y + 2, line, 1, row.x, row.y,
                           row.w - 2, row.h);
    }

    memset(&desc, 0, sizeof(desc));
    if (store != NULL &&
        nov_desc_load(&desc, store,
                      nov_ship_desc_id(ships->items[ships->selected].id)) ==
            NOV_OK) {
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
        SDL_RenderFillRect(ren, &desc_r);
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, desc_r.x + 4, desc_r.y + 4,
                                    desc_r.w - 8, desc_r.h - 8, desc.text, 1);
    }

    {
        SDL_Rect prev;
        nov_i16 pid = (nov_i16)(NOV_PICT_SHIP_BASE +
                                ((int)ships->items[ships->selected].id - 128));
        port_dlg_item_rect(d, NOV_SHY_PREVIEW, &prev);
        port_preview_ensure(p, ren, store, pid);
        if (p->preview == NULL) {
            /* Fallback large ship portrait 20000+id */
            pid = (nov_i16)(20000 + (int)ships->items[ships->selected].id);
            port_preview_ensure(p, ren, store, pid);
        }
        port_preview_draw(ren, p, &prev);
    }

    port_dlg_draw_btn(ren, p, d, NOV_SHY_BUY,
                      nov_strl_get(&p->btn_labels, NOV_BTN_BUY_SHIP), 0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_UP, "^", 0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_DN, "v", 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

static void lookup_spob_name(const nov_store *store,
                             nov_i16 id,
                             char *buf,
                             size_t buf_sz);
static void misn_fill_desc_ctx(nov_desc_ctx *ctx,
                               const nov_misn *m,
                               const nov_misn_active *act,
                               const nov_store *store,
                               const char *ship_type,
                               const char *ship_name);

/* Mission BBS: PE FUN_0043c470 → DLOG 1006 + PICT 8505. */
static void draw_port_missions(SDL_Renderer *ren,
                               port_ui *p,
                               int view_w,
                               int view_h,
                               const nov_misn_offer *offers,
                               int offer_count,
                               int offer_sel,
                               const nov_misn_log *missions,
                               const nov_store *store)
{
    port_dlg *d;
    SDL_Rect list;
    int i;
    int show;
    int start;
    int row_h;
    nov_desc desc;
    char line[96];

    if (p == NULL || !p->mission.loaded) {
        return;
    }
    d = &p->mission;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    port_dlg_item_rect(d, NOV_MIS_LIST, &list);

    row_h = NOV_FONT_CELL_H + 4;
    show = list.h / row_h;
    if (show < 1) {
        show = 1;
    }
    if (offer_count <= 0) {
        SDL_SetRenderDrawColor(ren, 180, 160, 120, 255);
        nov_font_draw(ren, list.x + 4, list.y + 4, "No missions available.", 1);
    } else {
        if (show > offer_count) {
            show = offer_count;
        }
        start = offer_sel - show / 2;
        if (start < 0) {
            start = 0;
        }
        if (start + show > offer_count) {
            start = offer_count - show;
        }
        if (start < 0) {
            start = 0;
        }
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
        SDL_RenderFillRect(ren, &list);
        for (i = 0; i < show; i++) {
            int idx = start + i;
            SDL_Rect row;
            row.x = list.x + 2;
            row.y = list.y + 2 + i * row_h;
            row.w = list.w - 4;
            row.h = row_h - 1;
            if (idx == offer_sel) {
                SDL_SetRenderDrawColor(ren, 40, 100, 60, 255);
                SDL_RenderFillRect(ren, &row);
            }
            snprintf(line, sizeof(line), "%s  +%d", offers[idx].def.name,
                     (int)offers[idx].def.pay_val);
            SDL_SetRenderDrawColor(ren, 220, 240, 220, 255);
            nov_font_draw_clip(ren, row.x + 4, row.y + 1, line, 1, row.x, row.y,
                               row.w - 2, row.h);
        }
        /* Right pane: title (item 5) + briefing (item 4) — PE DITL layout. */
        {
            SDL_Rect title_r;
            SDL_Rect text_r;
            nov_desc_ctx ctx;
            char expanded[NOV_DESC_MAX];
            port_dlg_item_rect(d, NOV_MIS_TITLE, &title_r);
            port_dlg_item_rect(d, NOV_MIS_TEXT, &text_r);
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
            if (title_r.w > 4) {
                SDL_RenderFillRect(ren, &title_r);
            }
            if (text_r.w > 4) {
                SDL_RenderFillRect(ren, &text_r);
            }
            snprintf(line, sizeof(line), "%s", offers[offer_sel].def.name);
            SDL_SetRenderDrawColor(ren, 220, 240, 220, 255);
            if (title_r.w > 4) {
                nov_font_draw_clip(ren, title_r.x + 4, title_r.y + 4, line, 1,
                                   title_r.x, title_r.y, title_r.w, title_r.h);
            }
            memset(&desc, 0, sizeof(desc));
            expanded[0] = '\0';
            if (store != NULL &&
                nov_desc_load(&desc, store,
                              nov_misn_desc_id(offers[offer_sel].def.id)) ==
                    NOV_OK) {
                misn_fill_desc_ctx(&ctx, &offers[offer_sel].def, NULL, store,
                                   NULL, NULL);
                (void)nov_desc_expand(expanded, sizeof(expanded), desc.text,
                                      &ctx);
            }
            if (text_r.w > 4) {
                SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
                (void)nov_font_draw_wrapped(
                    ren, text_r.x + 4, text_r.y + 4, text_r.w - 8, text_r.h - 8,
                    expanded[0] ? expanded : "(no briefing)", 1);
            }
        }
    }

    port_dlg_draw_btn(ren, p, d, NOV_MIS_ACCEPT,
                      nov_strl_get(&p->btn_labels, NOV_BTN_ACCEPT), 0);
    port_dlg_draw_btn(ren, p, d, NOV_MIS_CANCEL,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    if (missions != NULL && missions->active_count > 0) {
        snprintf(line, sizeof(line), "Active: %d", missions->active_count);
        SDL_SetRenderDrawColor(ren, 220, 210, 140, 255);
        nov_font_draw(ren, d->ox + 8, d->oy + d->sh - 16, line, 1);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* Trade: PE FUN_0048c730 → DLOG 1001 + PICT 8510 (0x213e). */
static void draw_port_trade(SDL_Renderer *ren,
                            port_ui *p,
                            int view_w,
                            int view_h,
                            const nov_spob *spob,
                            const nov_pilot *pilot,
                            int trade_sel)
{
    port_dlg *d;
    int t;
    char line[96];
    SDL_Rect status;

    if (p == NULL || !p->trade.loaded || spob == NULL || pilot == NULL) {
        return;
    }
    d = &p->trade;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);

    for (t = 0; t < NOV_CARGO_TYPES; t++) {
        SDL_Rect row;
        int lvl = nov_trade_level(spob, t);
        int price = nov_trade_unit_price(spob, t);
        int item1 = NOV_TRD_ROW0 + t;
        port_dlg_item_rect(d, item1, &row);
        if (row.w < 4) {
            continue;
        }
        if (t == trade_sel) {
            SDL_SetRenderDrawColor(ren, 40, 70, 110, 230);
            SDL_RenderFillRect(ren, &row);
        }
        if (lvl == 0) {
            snprintf(line, sizeof(line), "%s  —", nov_trade_abbrev(t));
            SDL_SetRenderDrawColor(ren, 100, 100, 110, 255);
        } else {
            snprintf(line, sizeof(line), "%s  %d cr  hold %d  [%c]",
                     nov_trade_abbrev(t), price, pilot->cargo[t],
                     lvl == 1 ? 'L' : (lvl == 4 ? 'H' : 'M'));
            SDL_SetRenderDrawColor(ren, 220, 230, 240, 255);
        }
        nov_font_draw_clip(ren, row.x + 4, row.y + 2, line, 1, row.x, row.y,
                           row.w - 4, row.h);
    }

    port_dlg_item_rect(d, NOV_TRD_STATUS, &status);
    snprintf(line, sizeof(line), "Cargo %d/%d free  $%d",
             nov_pilot_cargo_used(pilot), pilot->cargo_cap, pilot->credits);
    SDL_SetRenderDrawColor(ren, 200, 210, 180, 255);
    if (status.w > 8) {
        nov_font_draw_clip(ren, status.x + 4, status.y + 4, line, 1, status.x,
                           status.y, status.w, status.h);
    } else {
        nov_font_draw(ren, d->ox + 12, d->oy + d->sh - 36, line, 1);
    }

    port_dlg_draw_btn(ren, p, d, NOV_TRD_BUY,
                      nov_strl_get(&p->btn_labels, NOV_BTN_BUY), 0);
    port_dlg_draw_btn(ren, p, d, NOV_TRD_SELL,
                      nov_strl_get(&p->btn_labels, NOV_BTN_SELL), 0);
    port_dlg_draw_btn(ren, p, d, NOV_TRD_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* Resolve spöb resource name (Bible stellar names). */
static void lookup_spob_name(const nov_store *store,
                             nov_i16 id,
                             char *buf,
                             size_t buf_sz)
{
    nov_type t;
    const nov_res_ref *ref;
    if (buf == NULL || buf_sz == 0) {
        return;
    }
    buf[0] = '\0';
    if (store == NULL || id < 128) {
        snprintf(buf, buf_sz, "unknown");
        return;
    }
    (void)nov_type_parse("spob", &t);
    ref = nov_store_find(store, &t, id);
    if (ref != NULL && ref->name[0] != '\0') {
        snprintf(buf, buf_sz, "%s", ref->name);
    } else {
        snprintf(buf, buf_sz, "stellar %d", (int)id);
    }
}

/* PE FUN_004444f0 / Bible: fill expand context from mission + pilot ship. */
static void misn_fill_desc_ctx(nov_desc_ctx *ctx,
                               const nov_misn *m,
                               const nov_misn_active *act,
                               const nov_store *store,
                               const char *ship_type,
                               const char *ship_name)
{
    static char dst[64], rst[64], ct[64];
    nov_i16 travel;
    nov_i16 ret;
    nov_desc_ctx_defaults(ctx);
    ctx->player_name = "Pilot";
    ctx->ship_type = ship_type ? ship_type : "ship";
    ctx->ship_name = ship_name ? ship_name : "Ship";
    if (m == NULL) {
        return;
    }
    ctx->pay = (int)m->pay_val;
    travel = act ? act->travel_spob : m->travel_stel;
    ret = act ? act->return_spob : m->return_stel;
    if (travel >= 128 && travel < 3000) {
        lookup_spob_name(store, travel, dst, sizeof(dst));
        ctx->dest_stellar = dst;
    }
    if (ret >= 128 && ret < 3000) {
        lookup_spob_name(store, ret, rst, sizeof(rst));
        ctx->return_stellar = rst;
    } else if (ret == -4) {
        ctx->return_stellar = "the offering port";
    }
    ctx->cargo_qty = (int)m->cargo_qty;
    if (m->cargo_type >= 0 && m->cargo_type < NOV_CARGO_TYPES) {
        ctx->cargo_type = nov_trade_name((int)m->cargo_type);
    } else if (m->cargo_type >= 128) {
        nov_type t;
        const nov_res_ref *ref;
        (void)nov_type_parse("junk", &t);
        ref = store ? nov_store_find(store, &t, m->cargo_type) : NULL;
        if (ref && ref->name[0]) {
            snprintf(ct, sizeof(ct), "%s", ref->name);
            if (ct[0] == '*') {
                /* Bible: * = quantityless name */
                ctx->cargo_type = ct + 1;
            } else {
                ctx->cargo_type = ct;
            }
        }
    }
}

/* Single mission offer: PE FUN_00442510 → DLOG 1016 + token expand. */
static void draw_port_offer(SDL_Renderer *ren,
                            port_ui *p,
                            int view_w,
                            int view_h,
                            const nov_misn *m,
                            const nov_store *store,
                            const char *ship_type,
                            const char *ship_name)
{
    port_dlg *d;
    nov_desc desc;
    nov_desc_ctx ctx;
    char expanded[NOV_DESC_MAX];
    SDL_Rect text;

    if (p == NULL || m == NULL) {
        return;
    }
    d = p->offer.loaded ? &p->offer : NULL;
    if (d != NULL) {
        port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
        port_dlg_item_rect(d, NOV_OFF_TEXT, &text);
    } else {
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
        {
            SDL_Rect full;
            full.x = 0;
            full.y = 0;
            full.w = view_w;
            full.h = view_h;
            SDL_RenderFillRect(ren, &full);
        }
        text.x = view_w / 10;
        text.y = view_h / 10;
        text.w = (view_w * 4) / 5;
        text.h = (view_h * 3) / 5;
        SDL_SetRenderDrawColor(ren, 12, 18, 32, 240);
        SDL_RenderFillRect(ren, &text);
    }

    memset(&desc, 0, sizeof(desc));
    expanded[0] = '\0';
    if (store != NULL) {
        (void)nov_desc_load(&desc, store, nov_misn_desc_id(m->id));
    }
    misn_fill_desc_ctx(&ctx, m, NULL, store, ship_type, ship_name);
    (void)nov_desc_expand(expanded, sizeof(expanded),
                          desc.text[0] ? desc.text : "(no briefing)", &ctx);
    {
        char hdr[80];
        snprintf(hdr, sizeof(hdr), "%s  pay %d", m->name, (int)m->pay_val);
        SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
        nov_font_draw(ren, text.x + 8, text.y + 8, hdr, 2);
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, text.x + 8, text.y + 28, text.w - 16,
                                    text.h - 80, expanded, 1);
    }

    if (d != NULL) {
        port_dlg_draw_btn(ren, p, d, NOV_OFF_ACCEPT,
                          nov_strl_get(&p->btn_labels, NOV_BTN_ACCEPT), 0);
        port_dlg_draw_btn(ren, p, d, NOV_OFF_REFUSE,
                          nov_strl_get(&p->btn_labels, NOV_BTN_CANCEL), 0);
    } else {
        SDL_SetRenderDrawColor(ren, 180, 220, 160, 255);
        nov_font_draw(ren, text.x + 8, text.y + text.h - 24,
                      "Enter Accept   Esc Refuse", 2);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Bar: PE FUN_0047c8e0 + redraw FUN_0047cfe0 + buttons FUN_004a2810.
 *
 * What actually shows (PICT 8503 @ DLOG 263×185):
 *   item 7  — desc well (bar desc / person dialogue from FUN_0047d600)
 *   item 5  — Hire Escort (top-left well; only if FUN_00468920)
 *   item 2  — Gamble     (top-right)
 *   item 3  — Holovid    (bottom-left)
 *   item 1  — Done       (bottom-right)
 *
 * FUN_004a2810 only draws items 1–6, with enable mask:
 *   [1,1,1, 0, hire?, 0] → item 4 and 6 always disabled; 4/6/8–10 sit
 *   outside DLOG height so they never appear on the chrome.
 * Items 8–10 (player/map/escorts) are hit handlers only, not bar art.
 */
static void draw_port_bar(SDL_Renderer *ren,
                          port_ui *p,
                          int view_w,
                          int view_h,
                          const nov_stellar *st,
                          const nov_misn_offer *offers,
                          int offer_count,
                          int offer_sel,
                          const nov_store *store)
{
    port_dlg *d;
    nov_desc desc;
    SDL_Rect desc_r;
    char line[96];
    /* PE FUN_004a2810 draws items 1..6; only 1,2,3,5 are enabled/in-frame. */
    static const int bar_btns[] = {
        NOV_BAR_HIRE, NOV_BAR_GAMBLE, NOV_BAR_NEWS, NOV_BAR_DONE
    };
    int n_btn = (int)(sizeof(bar_btns) / sizeof(bar_btns[0]));
    int i;
    int can_hire = 1; /* PE: FUN_00468920; we always offer hire → shipyard */

    if (p == NULL || !p->bar.loaded || st == NULL) {
        return;
    }
    d = &p->bar;
    (void)offers;
    (void)offer_sel;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);

    /* Item 7: bar description well (FUN_0047cfe0 text draw). */
    port_dlg_item_rect(d, NOV_BAR_DESC, &desc_r);
    memset(&desc, 0, sizeof(desc));
    if (store != NULL &&
        nov_desc_load(&desc, store, nov_spob_bar_desc_id(st->spob.id)) ==
            NOV_OK) {
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 160);
        if (desc_r.w > 4) {
            SDL_RenderFillRect(ren, &desc_r);
        }
        SDL_SetRenderDrawColor(ren, 220, 200, 180, 255);
        if (desc_r.w > 4) {
            (void)nov_font_draw_wrapped(ren, desc_r.x + 4, desc_r.y + 4,
                                        desc_r.w - 8, desc_r.h - 8, desc.text,
                                        1);
        }
    }

    /*
     * Bar mission (PE item 6) is outside the frame and drawn disabled.
     * When jobs exist, hint in the desc well; click desc → offer (item 6).
     */
    if (offer_count > 0 && desc_r.w > 4) {
        snprintf(line, sizeof(line),
                 "Someone wants a word… click here  (%d job%s)", offer_count,
                 offer_count == 1 ? "" : "s");
        SDL_SetRenderDrawColor(ren, 255, 210, 140, 255);
        nov_font_draw_clip(ren, desc_r.x + 6,
                           desc_r.y + desc_r.h - NOV_FONT_CELL_H - 4, line, 1,
                           desc_r.x, desc_r.y, desc_r.w, desc_r.h);
    }

    for (i = 0; i < n_btn; i++) {
        const char *lab = "";
        int item = bar_btns[i];
        if (!port_dlg_item_in_frame(d, item)) {
            continue;
        }
        if (item == NOV_BAR_HIRE && !can_hire) {
            continue; /* PE: disabled when escort slots full */
        }
        if (item == NOV_BAR_DONE) {
            lab = nov_strl_get(&p->btn_labels, NOV_BTN_DONE);
        } else if (item == NOV_BAR_GAMBLE) {
            lab = nov_strl_get(&p->btn_labels, NOV_BTN_GAMBLE);
        } else if (item == NOV_BAR_NEWS) {
            lab = nov_strl_get(&p->btn_labels, NOV_BTN_HOLOVID);
        } else if (item == NOV_BAR_HIRE) {
            lab = nov_strl_get(&p->btn_labels, NOV_BTN_HIRE);
        }
        port_dlg_draw_btn(ren, p, d, item, lab, 0);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* PE FUN_0047dc50 clean-room: stake min(cash,1000), 1/4 win, payout 4× stake. */
static void bar_gamble_play(port_ui *p, nov_pilot *pilot, int face)
{
    int bet;
    int house;
    if (p == NULL || pilot == NULL || face < 0 || face > 3) {
        return;
    }
    if (pilot->credits < 1) {
        snprintf(p->gmb.msg, sizeof(p->gmb.msg),
                 "You are broke — the dealer waves you off.");
        p->gmb.phase = 1;
        p->gmb.pick = -1;
        p->gmb.house = -1;
        return;
    }
    bet = pilot->credits;
    if (bet > 1000) {
        bet = 1000;
    }
    pilot->credits -= bet;
    house = (int)(SDL_GetTicks() + (unsigned)face * 17u) % 4;
    p->gmb.bet = bet;
    p->gmb.pick = face;
    p->gmb.house = house;
    p->gmb.phase = 1;
    if (house == face) {
        int win = bet * 4;
        pilot->credits += win;
        snprintf(p->gmb.msg, sizeof(p->gmb.msg),
                 "Winner! Face %d hits. Stake %d → payout %d. Credits %d.",
                 face + 1, bet, win, pilot->credits);
    } else {
        snprintf(p->gmb.msg, sizeof(p->gmb.msg),
                 "Face %d (you picked %d). Lost %d cr. Credits %d.", house + 1,
                 face + 1, bet, pilot->credits);
    }
}

/* PE FUN_0047dc50: four-face gamble, bet min(credits,1000), win pays 4×. */
static void draw_port_gamble(SDL_Renderer *ren,
                             port_ui *p,
                             int view_w,
                             int view_h,
                             int credits)
{
    port_dlg *d;
    int i;
    char line[96];
    SDL_Rect msg_r;

    if (p == NULL || !p->gamble.loaded) {
        return;
    }
    d = &p->gamble;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 140);

    port_dlg_draw_btn(ren, p, d, NOV_GMB_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    port_dlg_draw_btn(ren, p, d, NOV_GMB_HELP, "Rules", 0);

    for (i = 0; i < 4; i++) {
        char lab[16];
        int sel = (p->gmb.phase && p->gmb.pick == i);
        snprintf(lab, sizeof(lab), " #%d ", i + 1);
        if (p->gmb.phase && p->gmb.house == i) {
            /* House face highlight via selected chrome. */
            sel = 1;
        }
        port_dlg_draw_btn(ren, p, d, NOV_GMB_PICK0 + i, lab, sel);
    }

    msg_r.x = d->ox + 12;
    msg_r.y = d->oy + 8;
    msg_r.w = d->sw - 24;
    msg_r.h = 56;
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 160);
    SDL_RenderFillRect(ren, &msg_r);
    SDL_SetRenderDrawColor(ren, 230, 220, 180, 255);
    if (p->gmb.msg[0] != '\0') {
        (void)nov_font_draw_wrapped(ren, msg_r.x + 6, msg_r.y + 6, msg_r.w - 12,
                                    msg_r.h - 12, p->gmb.msg, 1);
    } else {
        snprintf(line, sizeof(line),
                 "Pick a face. Stake up to 1000 cr (you have %d).", credits);
        nov_font_draw(ren, msg_r.x + 6, msg_r.y + 12, line, 1);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* PE FUN_0047d180: holovid news PICT; click/Done dismisses. */
static void draw_port_news(SDL_Renderer *ren, port_ui *p, int view_w, int view_h)
{
    port_dlg *d;
    SDL_Rect done;

    if (p == NULL || !p->news.loaded) {
        return;
    }
    d = &p->news;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 140);
    /* DITL 1014 is empty in CE data — synthesize a Done strip at bottom. */
    done.x = d->ox + d->sw / 2 - 50;
    done.y = d->oy + d->sh - 36;
    done.w = 100;
    done.h = 28;
    port_draw_slice_btn(ren, p, &done, nov_strl_get(&p->btn_labels, NOV_BTN_DONE),
                        0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* PE FUN_004a3aa0 subset: pilot / ship status float over bar. */
static void draw_port_player(SDL_Renderer *ren,
                             port_ui *p,
                             int view_w,
                             int view_h,
                             const game_ship *gs,
                             const nov_pilot *pilot,
                             const nov_misn_log *missions,
                             const nov_stellar *st,
                             const nov_syst *syst)
{
    SDL_Rect box;
    char line[128];
    int y;
    int i;

    (void)p;
    box.w = view_w * 3 / 5;
    if (box.w < 320) {
        box.w = 320;
    }
    if (box.w > 520) {
        box.w = 520;
    }
    box.h = 220;
    box.x = (view_w - box.w) / 2;
    box.y = (view_h - box.h) / 2;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 140);
    {
        SDL_Rect full;
        full.x = 0;
        full.y = 0;
        full.w = view_w;
        full.h = view_h;
        SDL_RenderFillRect(ren, &full);
    }
    SDL_SetRenderDrawColor(ren, 12, 18, 32, 245);
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, 100, 160, 220, 255);
    SDL_RenderDrawRect(ren, &box);

    y = box.y + 10;
    SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
    nov_font_draw(ren, box.x + 12, y, "Pilot Info", 2);
    y += NOV_FONT_CELL_H + 10;
    SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
    if (gs != NULL) {
        snprintf(line, sizeof(line), "Ship: %s", gs->cls.name);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 4;
    }
    if (pilot != NULL) {
        snprintf(line, sizeof(line), "Credits: %d   free mass: %dt   cargo: %d/%d",
                 pilot->credits, pilot->free_mass, nov_pilot_cargo_used(pilot),
                 pilot->cargo_cap);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 4;
    }
    if (st != NULL) {
        snprintf(line, sizeof(line), "Docked: %s", st->spob.name);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 4;
    }
    if (syst != NULL) {
        snprintf(line, sizeof(line), "System: %s", syst->name);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 4;
    }
    if (missions != NULL) {
        snprintf(line, sizeof(line), "Active missions: %d",
                 missions->active_count);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 4;
        for (i = 0; i < missions->active_count && i < 4; i++) {
            if (!missions->active[i].used) {
                continue;
            }
            snprintf(line, sizeof(line), "  - %s", missions->active[i].def.name);
            nov_font_draw_clip(ren, box.x + 12, y, line, 1, box.x, box.y, box.w,
                               box.h);
            y += NOV_FONT_CELL_H + 2;
        }
    }
    SDL_SetRenderDrawColor(ren, 160, 180, 200, 255);
    nov_font_draw(ren, box.x + 12, box.y + box.h - 22, "Click or Esc — Done", 1);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* PE FUN_00499c10 subset: system / route info from the bar. */
static void draw_port_mapinfo(SDL_Renderer *ren,
                              port_ui *p,
                              int view_w,
                              int view_h,
                              const nov_syst *syst,
                              const nov_galaxy *galaxy)
{
    SDL_Rect box;
    char line[128];
    int y;
    int i;
    int fi = -1;

    (void)p;
    box.w = view_w * 3 / 5;
    if (box.w < 320) {
        box.w = 320;
    }
    if (box.w > 520) {
        box.w = 520;
    }
    box.h = 240;
    box.x = (view_w - box.w) / 2;
    box.y = (view_h - box.h) / 2;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 140);
    {
        SDL_Rect full;
        full.x = 0;
        full.y = 0;
        full.w = view_w;
        full.h = view_h;
        SDL_RenderFillRect(ren, &full);
    }
    SDL_SetRenderDrawColor(ren, 12, 18, 32, 245);
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, 100, 160, 220, 255);
    SDL_RenderDrawRect(ren, &box);

    y = box.y + 10;
    SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
    nov_font_draw(ren, box.x + 12, y, "Navigation", 2);
    y += NOV_FONT_CELL_H + 10;
    SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
    if (syst != NULL) {
        snprintf(line, sizeof(line), "Current system: %s (#%d)", syst->name,
                 (int)syst->id);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 6;
        nov_font_draw(ren, box.x + 12, y, "Hyperspace links:", 1);
        y += NOV_FONT_CELL_H + 4;
        if (galaxy != NULL) {
            fi = nov_galaxy_find(galaxy, syst->id);
        }
        if (fi >= 0) {
            for (i = 0; i < galaxy->sys[fi].link_count && i < 8; i++) {
                int di = nov_galaxy_find(galaxy, galaxy->sys[fi].links[i]);
                const char *nm =
                    di >= 0 ? galaxy->sys[di].name : "(unknown)";
                snprintf(line, sizeof(line), "  → %s", nm);
                nov_font_draw(ren, box.x + 12, y, line, 1);
                y += NOV_FONT_CELL_H + 2;
            }
            if (galaxy->sys[fi].link_count == 0) {
                nov_font_draw(ren, box.x + 12, y, "  (none)", 1);
            }
        } else {
            int nh = nov_syst_hyper_count(syst);
            for (i = 0; i < nh && i < 8; i++) {
                snprintf(line, sizeof(line), "  → syst #%d",
                         (int)syst->hyperlinks[i]);
                nov_font_draw(ren, box.x + 12, y, line, 1);
                y += NOV_FONT_CELL_H + 2;
            }
        }
    }
    SDL_SetRenderDrawColor(ren, 160, 180, 200, 255);
    nov_font_draw(ren, box.x + 12, box.y + box.h - 22,
                  "Click or Esc — Done  |  M in space for full map", 1);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* Draw a desc box (PE: landing / bar / outfit / ship / mission brief). */
static void draw_desc_box(SDL_Renderer *ren,
                          int x,
                          int y,
                          int w,
                          int h,
                          const char *title,
                          const char *body)
{
    SDL_Rect box;
    int ty;
    box.x = x;
    box.y = y;
    box.w = w;
    box.h = h;
    SDL_SetRenderDrawColor(ren, 12, 18, 32, 240);
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, 80, 120, 170, 255);
    SDL_RenderDrawRect(ren, &box);
    ty = y + 4;
    if (title != NULL && title[0] != '\0') {
        SDL_SetRenderDrawColor(ren, 180, 200, 230, 255);
        nov_font_draw_clip(ren, x + 6, ty, title, 1, x, y, w, h);
        ty += NOV_FONT_CELL_H + 4;
    }
    if (body != NULL && body[0] != '\0') {
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, x + 6, ty, w - 12, h - (ty - y) - 4,
                                    body, 1);
    } else {
        SDL_SetRenderDrawColor(ren, 120, 120, 140, 255);
        nov_font_draw(ren, x + 6, ty, "(no description)", 1);
    }
}

static void draw_landed_overlay(SDL_Renderer *ren,
                                int win_w,
                                int win_h,
                                const nov_stellar *st,
                                const game_ship *gs,
                                SDL_Texture *landscape,
                                int land_screen,
                                int hub_sel,
                                int hub_n,
                                const int *hub_ids,
                                const nov_port_outfit_list *outfits,
                                const nov_port_ship_list *ships,
                                const nov_misn_offer *misn_offers,
                                int misn_offer_count,
                                int misn_offer_sel,
                                const nov_misn_log *missions,
                                const nov_store *store,
                                port_ui *pui,
                                const nov_pilot *pilot,
                                int trade_sel,
                                int credits,
                                int free_mass,
                                const nov_syst *syst,
                                const nov_galaxy *galaxy)
{
    SDL_Rect panel;
    int i;
    nov_desc desc;
    int have_desc = 0;
    int bar_nested;

    memset(&desc, 0, sizeof(desc));
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    bar_nested = (land_screen == LAND_GAMBLE || land_screen == LAND_NEWS ||
                  land_screen == LAND_PLAYER || land_screen == LAND_MAPINFO);

    /*
     * PE: landing spaceport stays up; submenus are floating DLOG windows over it
     * (FUN_004cf760 child dialogs over the port). Bar children (gamble/news/…)
     * float over the bar itself.
     */
    if (pui != NULL && pui->spaceport.loaded) {
        char hdr[96];
        const char *ldesc = NULL;
        snprintf(hdr, sizeof(hdr), "%s  $%d  free %dt", st->spob.name, credits,
                 free_mass);
        if (store != NULL &&
            nov_desc_load(&desc, store, nov_spob_landing_desc_id(st->spob.id)) ==
                NOV_OK) {
            ldesc = desc.text;
        }
        draw_port_spaceport(ren, pui, win_w, win_h, landscape, st, ldesc, hub_sel,
                            hub_ids, hub_n);
        SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
        nov_font_draw(ren, 12, 8, hdr, 2);

        /* Floating submenu windows (not full-screen replacements). */
        if (land_screen == LAND_OUTFIT && pui->outfit.loaded && outfits != NULL &&
            outfits->count > 0) {
            draw_port_outfit(ren, pui, win_w, win_h, outfits, store);
        } else if (land_screen == LAND_SHIPYARD && pui->shipyard.loaded &&
                   ships != NULL && ships->count > 0) {
            draw_port_shipyard(ren, pui, win_w, win_h, ships, store);
        } else if (land_screen == LAND_MISSIONS && pui->mission.loaded) {
            draw_port_missions(ren, pui, win_w, win_h, misn_offers,
                               misn_offer_count, misn_offer_sel, missions, store);
        } else if ((land_screen == LAND_BAR || bar_nested) && pui->bar.loaded) {
            draw_port_bar(ren, pui, win_w, win_h, st, misn_offers,
                          misn_offer_count, misn_offer_sel, store);
            if (land_screen == LAND_GAMBLE && pui->gamble.loaded) {
                draw_port_gamble(ren, pui, win_w, win_h, credits);
            } else if (land_screen == LAND_NEWS && pui->news.loaded) {
                draw_port_news(ren, pui, win_w, win_h);
            } else if (land_screen == LAND_PLAYER) {
                draw_port_player(ren, pui, win_w, win_h, gs, pilot, missions, st,
                                 syst);
            } else if (land_screen == LAND_MAPINFO) {
                draw_port_mapinfo(ren, pui, win_w, win_h, syst, galaxy);
            }
        } else if (land_screen == LAND_TRADE && pui->trade.loaded &&
                   pilot != NULL) {
            draw_port_trade(ren, pui, win_w, win_h, &st->spob, pilot, trade_sel);
        } else if (land_screen == LAND_OFFER && misn_offers != NULL &&
                   misn_offer_count > 0 && misn_offer_sel >= 0 &&
                   misn_offer_sel < misn_offer_count) {
            draw_port_offer(ren, pui, win_w, win_h,
                            &misn_offers[misn_offer_sel].def, store,
                            gs != NULL ? gs->cls.name : "ship",
                            gs != NULL ? gs->cls.name : "Ship");
        }

        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        return;
    }

    /* Full dim */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 160);
    {
        SDL_Rect full;
        full.x = 0;
        full.y = 0;
        full.w = win_w;
        full.h = win_h;
        SDL_RenderFillRect(ren, &full);
    }

    panel.x = win_w / 10;
    panel.y = win_h / 10;
    panel.w = (win_w * 4) / 5;
    panel.h = (win_h * 4) / 5;
    SDL_SetRenderDrawColor(ren, 8, 12, 28, 230);
    SDL_RenderFillRect(ren, &panel);
    SDL_SetRenderDrawColor(ren, 100, 160, 220, 255);
    SDL_RenderDrawRect(ren, &panel);

    /* Landscape for bar. */
    if (land_screen == LAND_BAR) {
        int cx = panel.x + panel.w / 2;
        if (landscape != NULL) {
            SDL_Rect dst;
            int max_w = panel.w - 40;
            int max_h = panel.h / 4;
            int tw = 0;
            int th = 0;
            SDL_QueryTexture(landscape, NULL, NULL, &tw, &th);
            if (tw > 0 && th > 0) {
                float sc = (float)max_w / (float)tw;
                float sy = (float)max_h / (float)th;
                if (sy < sc) {
                    sc = sy;
                }
                dst.w = (int)((float)tw * sc);
                dst.h = (int)((float)th * sc);
                dst.x = cx - dst.w / 2;
                dst.y = panel.y + 12;
                SDL_SetTextureBlendMode(landscape, SDL_BLENDMODE_BLEND);
                SDL_RenderCopy(ren, landscape, NULL, &dst);
            }
        }
    }

    /* Header + service / shop rows with on-screen labels. */
    {
        int base_y = panel.y + (land_screen == LAND_BAR ? panel.h * 2 / 5
                                                        : panel.h / 8);
        int row_h = 28;
        char hdr[96];
        char line[80];

        snprintf(hdr, sizeof(hdr), "%s  $%d  free %dt", st->spob.name, credits,
                 free_mass);
        SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
        nov_font_draw(ren, panel.x + 28, base_y - 28, hdr, 2);

        if (land_screen == LAND_OUTFIT && outfits != NULL &&
                   outfits->count > 0) {
            int show = outfits->count > 8 ? 8 : outfits->count;
            int start = outfits->selected - show / 2;
            int list_h;
            const nov_outf *sel;
            if (start < 0) {
                start = 0;
            }
            if (start + show > outfits->count) {
                start = outfits->count - show;
            }
            if (start < 0) {
                start = 0;
            }
            for (i = 0; i < show; i++) {
                SDL_Rect row;
                int idx = start + i;
                int cost = (int)outfits->items[idx].cost;
                row.x = panel.x + 24;
                row.y = base_y + i * row_h;
                row.w = panel.w - 48;
                row.h = row_h - 4;
                if (idx == outfits->selected) {
                    SDL_SetRenderDrawColor(ren, 60, 120, 200, 255);
                } else {
                    SDL_SetRenderDrawColor(ren, 24, 32, 52, 255);
                }
                SDL_RenderFillRect(ren, &row);
                snprintf(line, sizeof(line), "%s  %d cr  m%d",
                         outfits->items[idx].name, cost,
                         (int)outfits->items[idx].mass);
                SDL_SetRenderDrawColor(ren, 230, 235, 245, 255);
                nov_font_draw_clip(ren, row.x + 8, row.y + 6, line, 2, row.x,
                                   row.y, row.w - 4, row.h);
            }
            /* PE: outfit dësc = 3000 + (id - 128). */
            list_h = show * row_h + 8;
            sel = &outfits->items[outfits->selected];
            if (store != NULL &&
                nov_desc_load(&desc, store, nov_outf_desc_id(sel->id)) ==
                    NOV_OK) {
                have_desc = 1;
            }
            draw_desc_box(ren, panel.x + 24, base_y + list_h, panel.w - 48,
                          panel.h - list_h - (base_y - panel.y) - 24, sel->name,
                          have_desc ? desc.text : NULL);
        } else if (land_screen == LAND_SHIPYARD && ships != NULL &&
                   ships->count > 0) {
            int show = ships->count > 8 ? 8 : ships->count;
            int start = ships->selected - show / 2;
            int list_h;
            const nov_ship_class *sel;
            if (start < 0) {
                start = 0;
            }
            if (start + show > ships->count) {
                start = ships->count - show;
            }
            if (start < 0) {
                start = 0;
            }
            for (i = 0; i < show; i++) {
                SDL_Rect row;
                int idx = start + i;
                row.x = panel.x + 24;
                row.y = base_y + i * row_h;
                row.w = panel.w - 48;
                row.h = row_h - 4;
                if (idx == ships->selected) {
                    SDL_SetRenderDrawColor(ren, 180, 120, 40, 255);
                } else {
                    SDL_SetRenderDrawColor(ren, 24, 32, 52, 255);
                }
                SDL_RenderFillRect(ren, &row);
                snprintf(line, sizeof(line), "%s  %d cr", ships->items[idx].name,
                         (int)ships->items[idx].cost);
                SDL_SetRenderDrawColor(ren, 230, 235, 245, 255);
                nov_font_draw_clip(ren, row.x + 8, row.y + 6, line, 2, row.x,
                                   row.y, row.w - 4, row.h);
            }
            /* PE: ship dësc = 13000 + (id - 128). */
            list_h = show * row_h + 8;
            sel = &ships->items[ships->selected];
            if (store != NULL &&
                nov_desc_load(&desc, store, nov_ship_desc_id(sel->id)) ==
                    NOV_OK) {
                have_desc = 1;
            }
            draw_desc_box(ren, panel.x + 24, base_y + list_h, panel.w - 48,
                          panel.h - list_h - (base_y - panel.y) - 24, sel->name,
                          have_desc ? desc.text : NULL);
        } else if (land_screen == LAND_MISSIONS) {
            int show;
            int start;
            int mrow_h = 28;
            int list_top = base_y;
            int list_h = 0;
            char sub[64];

            snprintf(sub, sizeof(sub), "Board  %d offers  active %d  Enter accept",
                     misn_offer_count,
                     missions != NULL ? missions->active_count : 0);
            SDL_SetRenderDrawColor(ren, 160, 210, 160, 255);
            nov_font_draw(ren, panel.x + 28, list_top - 18, sub, 1);

            if (misn_offers == NULL || misn_offer_count <= 0) {
                SDL_SetRenderDrawColor(ren, 180, 160, 120, 255);
                nov_font_draw(ren, panel.x + 28, list_top + 8,
                              "No missions available here.", 2);
            } else {
                show = misn_offer_count > 6 ? 6 : misn_offer_count;
                start = misn_offer_sel - show / 2;
                if (start < 0) {
                    start = 0;
                }
                if (start + show > misn_offer_count) {
                    start = misn_offer_count - show;
                }
                if (start < 0) {
                    start = 0;
                }
                for (i = 0; i < show; i++) {
                    SDL_Rect row;
                    int idx = start + i;
                    const nov_misn *m = &misn_offers[idx].def;
                    row.x = panel.x + 24;
                    row.y = list_top + i * mrow_h;
                    row.w = panel.w - 48;
                    row.h = mrow_h - 4;
                    if (idx == misn_offer_sel) {
                        SDL_SetRenderDrawColor(ren, 50, 110, 70, 255);
                    } else {
                        SDL_SetRenderDrawColor(ren, 24, 40, 28, 255);
                    }
                    SDL_RenderFillRect(ren, &row);
                    snprintf(line, sizeof(line), "%s  +%d cr", m->name,
                             (int)m->pay_val);
                    SDL_SetRenderDrawColor(ren, 220, 240, 220, 255);
                    nov_font_draw_clip(ren, row.x + 8, row.y + 6, line, 2, row.x,
                                       row.y, row.w - 4, row.h);
                }
                list_h = show * mrow_h + 8;
                /* PE FUN_00442510: offer text dësc = 4000 + missionIndex
                 * (= 4000 + (misn_id - 128)). */
                {
                    const nov_misn *m = &misn_offers[misn_offer_sel].def;
                    if (store != NULL &&
                        nov_desc_load(&desc, store, nov_misn_desc_id(m->id)) ==
                            NOV_OK) {
                        have_desc = 1;
                    }
                    draw_desc_box(ren, panel.x + 24, list_top + list_h,
                                  panel.w - 48, 110, m->name,
                                  have_desc ? desc.text : NULL);
                }
            }

            /* Active log strip at bottom of panel. */
            if (missions != NULL && missions->active_count > 0) {
                int ay = panel.y + panel.h - 12 -
                         missions->active_count * (NOV_FONT_CELL_H + 2);
                SDL_SetRenderDrawColor(ren, 200, 200, 120, 255);
                nov_font_draw(ren, panel.x + 28, ay - 12, "Active:", 1);
                for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
                    const nov_misn_active *a = &missions->active[i];
                    if (!a->used) {
                        continue;
                    }
                    snprintf(line, sizeof(line), "%s  pay %d%s", a->def.name,
                             (int)a->def.pay_val,
                             a->visited_travel ? " [return]" : " [go]");
                    SDL_SetRenderDrawColor(ren, 220, 210, 140, 255);
                    nov_font_draw(ren, panel.x + 28, ay, line, 1);
                    ay += NOV_FONT_CELL_H + 2;
                }
            }
        } else if (land_screen == LAND_BAR) {
            int list_top;
            int show;
            int start;
            int mrow_h = 28;
            /* PE FUN_004bd3c0: bar dësc = 10000 + (spob_id - 128). */
            if (store != NULL &&
                nov_desc_load(&desc, store,
                              nov_spob_bar_desc_id(st->spob.id)) == NOV_OK) {
                have_desc = 1;
            }
            draw_desc_box(ren, panel.x + 24, base_y, panel.w - 48, 70, "Bar",
                          have_desc ? desc.text : NULL);
            list_top = base_y + 80;
            SDL_SetRenderDrawColor(ren, 200, 160, 140, 255);
            snprintf(line, sizeof(line), "Jobs here: %d  Enter accept  Esc back",
                     misn_offer_count);
            nov_font_draw(ren, panel.x + 28, list_top - 14, line, 1);
            if (misn_offers == NULL || misn_offer_count <= 0) {
                SDL_SetRenderDrawColor(ren, 160, 140, 120, 255);
                nov_font_draw(ren, panel.x + 28, list_top + 8,
                              "No one is hiring right now.", 2);
            } else {
                show = misn_offer_count > 6 ? 6 : misn_offer_count;
                start = misn_offer_sel - show / 2;
                if (start < 0) {
                    start = 0;
                }
                if (start + show > misn_offer_count) {
                    start = misn_offer_count - show;
                }
                if (start < 0) {
                    start = 0;
                }
                for (i = 0; i < show; i++) {
                    SDL_Rect row;
                    int idx = start + i;
                    const nov_misn *m = &misn_offers[idx].def;
                    row.x = panel.x + 24;
                    row.y = list_top + i * mrow_h;
                    row.w = panel.w - 48;
                    row.h = mrow_h - 4;
                    if (idx == misn_offer_sel) {
                        SDL_SetRenderDrawColor(ren, 120, 70, 50, 255);
                    } else {
                        SDL_SetRenderDrawColor(ren, 40, 28, 24, 255);
                    }
                    SDL_RenderFillRect(ren, &row);
                    snprintf(line, sizeof(line), "%s  +%d cr", m->name,
                             (int)m->pay_val);
                    SDL_SetRenderDrawColor(ren, 240, 220, 200, 255);
                    nov_font_draw_clip(ren, row.x + 8, row.y + 6, line, 2, row.x,
                                       row.y, row.w - 4, row.h);
                }
                /* Selected bar job brief (same offer dësc path as board). */
                {
                    const nov_misn *m = &misn_offers[misn_offer_sel].def;
                    nov_desc brief;
                    int ok = 0;
                    memset(&brief, 0, sizeof(brief));
                    if (store != NULL &&
                        nov_desc_load(&brief, store, nov_misn_desc_id(m->id)) ==
                            NOV_OK) {
                        ok = 1;
                    }
                    draw_desc_box(ren, panel.x + 24,
                                  list_top + show * mrow_h + 8, panel.w - 48, 90,
                                  m->name, ok ? brief.text : NULL);
                }
            }
        }
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

static const char *hub_name(int id)
{
    switch (id) {
    case HUB_LEAVE:
        return "Leave";
    case HUB_OUTFIT:
        return "Outfit";
    case HUB_SHIPYARD:
        return "Shipyard";
    case HUB_BAR:
        return "Bar";
    case HUB_MISSIONS:
        return "Missions";
    case HUB_TRADE:
        return "Trade";
    default:
        return "?";
    }
}

static void land_build_hub(const nov_spob *spob, int *hub_ids, int *hub_n)
{
    int n = 0;
    if (spob == NULL || hub_ids == NULL || hub_n == NULL) {
        return;
    }
    /* Order roughly matches classic spaceport: trade → outfit → yard → bar → BBS. */
    if (nov_spob_has_trade(spob)) {
        hub_ids[n++] = HUB_TRADE;
    }
    if (nov_spob_has_outfit(spob)) {
        hub_ids[n++] = HUB_OUTFIT;
    }
    if (nov_spob_has_shipyard(spob)) {
        hub_ids[n++] = HUB_SHIPYARD;
    }
    if (nov_spob_has_bar(spob)) {
        hub_ids[n++] = HUB_BAR;
    }
    hub_ids[n++] = HUB_MISSIONS;
    hub_ids[n++] = HUB_LEAVE;
    *hub_n = n;
}

static void print_desc_preview(const char *label, const char *text)
{
    char buf[280];
    size_t n;
    if (text == NULL || text[0] == '\0') {
        printf("%s: (no description)\n", label);
        return;
    }
    n = strlen(text);
    if (n > 240u) {
        n = 240u;
    }
    memcpy(buf, text, n);
    buf[n] = '\0';
    if (strlen(text) > 240u) {
        snprintf(buf + 237, 4, "...");
    }
    printf("%s: %s\n", label, buf);
}

static int load_landscape_tex(SDL_Renderer *ren,
                              const nov_store *store,
                              nov_i16 pict_id,
                              SDL_Texture **out_tex)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;

    if (out_tex == NULL) {
        return NOV_ERR_ARG;
    }
    if (*out_tex != NULL) {
        SDL_DestroyTexture(*out_tex);
        *out_tex = NULL;
    }
    if (pict_id < 128 || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("pict", &t);
    ref = nov_store_find(store, &t, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    *out_tex = image_texture(ren, &img);
    nov_image_free(&img);
    return *out_tex != NULL ? NOV_OK : NOV_ERR_FORMAT;
}

static void enter_landed(const nov_stellar *st,
                         const nov_store *store,
                         SDL_Renderer *ren,
                         SDL_Texture **land_tex,
                         int *land_screen,
                         int *hub_ids,
                         int *hub_n,
                         int *hub_sel,
                         nov_player_vitals *vitals,
                         nov_misn_log *missions,
                         nov_pilot *pilot)
{
    nov_desc d;

    if (st == NULL) {
        return;
    }
    *land_screen = LAND_HUB;
    *hub_sel = 0;
    land_build_hub(&st->spob, hub_ids, hub_n);
    /* Caller binds port_ui slots after enter_landed when pui available. */
    vitals->fuel = vitals->max_fuel;
    vitals->shields = vitals->max_shields;
    /* Armor not auto-repaired on land (Bible: needs outfitter). */

    if (missions != NULL && pilot != NULL) {
        int ncomp = 0;
        int pay = nov_misn_on_land(missions, st->spob.id, &ncomp);
        if (pay > 0) {
            pilot->credits += pay;
            printf("  Mission pay +%d cr (credits %d)\n", pay, pilot->credits);
        }
    }

    printf("Landed on %s (tech %d)%s%s%s\n", st->spob.name,
           (int)st->spob.tech_level, nov_spob_has_bar(&st->spob) ? " [bar]" : "",
           nov_spob_has_outfit(&st->spob) ? " [outfit]" : "",
           nov_spob_has_shipyard(&st->spob) ? " [shipyard]" : "");
    if (nov_desc_load(&d, store, st->spob.id) == NOV_OK) {
        print_desc_preview("  ", d.text);
    }
    if (st->spob.cust_pic_id >= 128) {
        if (load_landscape_tex(ren, store, st->spob.cust_pic_id, land_tex) ==
            NOV_OK) {
            printf("  landscape PICT %d\n", (int)st->spob.cust_pic_id);
        }
    }
    {
        int i;
        printf("  Services:");
        for (i = 0; i < *hub_n; i++) {
            printf(" %s", hub_name(hub_ids[i]));
        }
        printf("\n  ↑↓ select  Enter open  Esc/L leave. Fuel refilled.\n");
    }
}

static void leave_landed(int *mode,
                         const nov_stellar **landed,
                         int *land_screen,
                         SDL_Texture **land_tex)
{
    *mode = MODE_SPACE;
    *landed = NULL;
    *land_screen = LAND_HUB;
    if (land_tex != NULL && *land_tex != NULL) {
        SDL_DestroyTexture(*land_tex);
        *land_tex = NULL;
    }
    printf("Lifted off.\n");
}

/* Activate a hub service (keyboard Enter or mouse DITL hit). */
static void activate_hub_service(int svc,
                                 int *mode,
                                 const nov_stellar **landed,
                                 int *land_screen,
                                 SDL_Texture **land_tex,
                                 const nov_store *store,
                                 nov_port_outfit_list *outfit_shop,
                                 nov_port_ship_list *ship_shop,
                                 game_ship *player,
                                 nov_pilot *pilot,
                                 nov_misn_offer *misn_offers,
                                 int *misn_offer_count,
                                 int *misn_offer_sel,
                                 int *misn_offer_loc,
                                 nov_misn_log *missions,
                                 const nov_world *world)
{
    if (landed == NULL || *landed == NULL) {
        return;
    }
    if (svc == HUB_LEAVE) {
        leave_landed(mode, landed, land_screen, land_tex);
        return;
    }
    if (svc == HUB_OUTFIT) {
        if (nov_port_build_outfits(outfit_shop, store, &(*landed)->spob, 0) ==
            NOV_OK) {
            *land_screen = LAND_OUTFIT;
            printf("Outfitter: %d items  free mass %d  credits %d\n",
                   outfit_shop->count, pilot->free_mass, pilot->credits);
            printf("  ↑↓ browse  Enter/B buy  Esc back  (clickable later)\n");
        } else {
            printf("Outfitter: nothing in stock.\n");
        }
        return;
    }
    if (svc == HUB_SHIPYARD) {
        if (nov_port_build_ships(ship_shop, store, &(*landed)->spob) == NOV_OK) {
            *land_screen = LAND_SHIPYARD;
            printf("Shipyard: %d hulls  credits %d  trade-in %d\n",
                   ship_shop->count, pilot->credits,
                   nov_port_trade_in_full(&player->cls, pilot, store));
            printf("  ↑↓ browse  Enter/B buy  Esc back\n");
        } else {
            printf("Shipyard: empty lot.\n");
        }
        return;
    }
    if (svc == HUB_BAR) {
        nov_desc d;
        *land_screen = LAND_BAR;
        printf("Bar on %s.\n", (*landed)->spob.name);
        if (nov_desc_load(&d, store, nov_spob_bar_desc_id((*landed)->spob.id)) ==
            NOV_OK) {
            print_desc_preview("  ", d.text);
        }
        *misn_offer_loc = NOV_MISN_LOC_BAR;
        *misn_offer_count = nov_misn_build_offers(
            misn_offers, NOV_MISN_OFFER_MAX, store, (*landed)->spob.id,
            NOV_MISN_LOC_BAR,
            (unsigned)world->syst.id * 1000u + (unsigned)(*landed)->spob.id);
        *misn_offer_sel = 0;
        printf("  Bar jobs: %d  Enter accept  Esc back\n", *misn_offer_count);
        return;
    }
    if (svc == HUB_MISSIONS) {
        *land_screen = LAND_MISSIONS;
        *misn_offer_loc = NOV_MISN_LOC_COMPUTER;
        *misn_offer_count = nov_misn_build_offers(
            misn_offers, NOV_MISN_OFFER_MAX, store, (*landed)->spob.id,
            NOV_MISN_LOC_COMPUTER,
            (unsigned)world->syst.id * 17u + (unsigned)(*landed)->spob.id + 3u);
        {
            int nb = nov_misn_build_offers(
                misn_offers + *misn_offer_count,
                NOV_MISN_OFFER_MAX - *misn_offer_count, store, (*landed)->spob.id,
                NOV_MISN_LOC_BAR,
                (unsigned)world->syst.id * 1000u +
                    (unsigned)(*landed)->spob.id);
            *misn_offer_count += nb;
        }
        *misn_offer_sel = 0;
        printf("Mission board: %d offers  active %d\n", *misn_offer_count,
               missions->active_count);
        printf("  ↑↓ select  Enter accept  Esc back\n");
        return;
    }
    if (svc == HUB_TRADE) {
        *land_screen = LAND_TRADE;
        printf("Trade Center on %s  cargo free %d/%d\n", (*landed)->spob.name,
               nov_pilot_cargo_free(pilot), pilot->cargo_cap);
        printf("  ↑↓ good  B buy  V sell  Esc done\n");
    }
}

static void refresh_nebula_tex(SDL_Renderer *ren,
                               const nov_nebu_set *nebulae,
                               const nov_syst *syst,
                               const nov_nebu **active_nebu,
                               SDL_Texture **nebu_tex,
                               int *nebu_w,
                               int *nebu_h)
{
    if (nebu_tex != NULL && *nebu_tex != NULL) {
        SDL_DestroyTexture(*nebu_tex);
        *nebu_tex = NULL;
    }
    if (nebu_w) {
        *nebu_w = 0;
    }
    if (nebu_h) {
        *nebu_h = 0;
    }
    if (active_nebu == NULL || nebulae == NULL || syst == NULL) {
        return;
    }
    *active_nebu = nov_nebu_at(nebulae, syst->galaxy_x, syst->galaxy_y);
    if (*active_nebu != NULL && (*active_nebu)->has_image && ren != NULL) {
        *nebu_tex = image_texture(ren, &(*active_nebu)->image);
        if (*nebu_tex != NULL) {
            if (nebu_w) {
                *nebu_w = (*active_nebu)->image.width;
            }
            if (nebu_h) {
                *nebu_h = (*active_nebu)->image.height;
            }
            printf("System in nebula %d \"%s\" (%dx%d art)\n",
                   (int)(*active_nebu)->id, (*active_nebu)->name,
                   (*active_nebu)->image.width, (*active_nebu)->image.height);
        }
    } else {
        printf("System outside nebulae (stars-only backdrop).\n");
    }
}

/*
 * Hyperspace jump: spend fuel, load destination system, respawn traffic,
 * place ship on the arrival edge facing the system center.
 */
static int do_hyper_jump(game_ship *player,
                         nov_world *world,
                         nov_combat *combat,
                         nov_traffic *traffic,
                         nov_player_vitals *vitals,
                         const nov_store *store,
                         const nov_nebu_set *nebulae,
                         const nov_nebu **active_nebu,
                         SDL_Renderer *ren,
                         SDL_Texture **nebu_tex,
                         int *nebu_w,
                         int *nebu_h,
                         nov_i16 dest_id)
{
    nov_i16 from_gx;
    nov_i16 from_gy;
    nov_i16 from_id;

    if (player == NULL || world == NULL || combat == NULL || traffic == NULL ||
        vitals == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        printf("Hyper: not enough fuel (%d/%d need %d).\n", vitals->fuel,
               vitals->max_fuel, NOV_FUEL_PER_JUMP);
        return NOV_ERR_ARG;
    }

    from_gx = world->syst.galaxy_x;
    from_gy = world->syst.galaxy_y;
    from_id = world->syst.id;

    if (nov_world_load_system(world, store, dest_id) != NOV_OK) {
        printf("Hyper: failed to load system %d.\n", (int)dest_id);
        return NOV_ERR_NOTFOUND;
    }

    vitals->fuel -= NOV_FUEL_PER_JUMP;
    nov_combat_clear_shots(combat);
    nov_traffic_free(traffic);
    nov_traffic_init(traffic);
    place_after_hyper(player, world, from_gx, from_gy);
    refresh_nebula_tex(ren, nebulae, &world->syst, active_nebu, nebu_tex, nebu_w,
                       nebu_h);

    printf("Jumped %d → %d \"%s\"  fuel now %d/%d\n", (int)from_id,
           (int)world->syst.id, world->syst.name, vitals->fuel,
           vitals->max_fuel);
    return NOV_OK;
}

/* Full-screen galaxy chart: all systems + nebulae + links from here. */
static void draw_galaxy_full(SDL_Renderer *ren,
                             int win_w,
                             int win_h,
                             const nov_galaxy *gal,
                             const nov_nebu_set *nebs,
                             nov_i16 here_id)
{
    int pad = 48;
    int map_x = pad;
    int map_y = pad;
    int map_w = win_w - pad * 2;
    int map_h = win_h - pad * 2;
    float min_x;
    float max_x;
    float min_y;
    float max_y;
    float span_x;
    float span_y;
    int i;
    int hi;

    if (gal == NULL || gal->count <= 0 || map_w < 10 || map_h < 10) {
        return;
    }

    min_x = (float)gal->min_x - 20.0f;
    max_x = (float)gal->max_x + 20.0f;
    min_y = (float)gal->min_y - 20.0f;
    max_y = (float)gal->max_y + 20.0f;
    span_x = max_x - min_x;
    span_y = max_y - min_y;
    if (span_x < 1.0f) {
        span_x = 1.0f;
    }
    if (span_y < 1.0f) {
        span_y = 1.0f;
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 4, 6, 16, 255);
    SDL_RenderClear(ren);

    /* Nebula regions */
    if (nebs != NULL) {
        for (i = 0; i < nebs->count; i++) {
            const nov_nebu *n = &nebs->items[i];
            SDL_Rect r;
            int x0 = map_x + (int)(((float)n->x - min_x) / span_x * (float)map_w);
            int y0 = map_y + (int)(((float)n->y - min_y) / span_y * (float)map_h);
            int x1 = map_x +
                     (int)(((float)(n->x + n->w) - min_x) / span_x * (float)map_w);
            int y1 = map_y +
                     (int)(((float)(n->y + n->h) - min_y) / span_y * (float)map_h);
            r.x = x0 < x1 ? x0 : x1;
            r.y = y0 < y1 ? y0 : y1;
            r.w = x1 > x0 ? x1 - x0 : x0 - x1;
            r.h = y1 > y0 ? y1 - y0 : y0 - y1;
            if (r.w < 2) {
                r.w = 2;
            }
            if (r.h < 2) {
                r.h = 2;
            }
            SDL_SetRenderDrawColor(ren, 40, 20, 70, 110);
            SDL_RenderFillRect(ren, &r);
            SDL_SetRenderDrawColor(ren, 90, 50, 140, 180);
            SDL_RenderDrawRect(ren, &r);
        }
    }

    hi = nov_galaxy_find(gal, here_id);

    if (hi >= 0) {
        int hx =
            map_x + (int)(((float)gal->sys[hi].gx - min_x) / span_x * (float)map_w);
        int hy =
            map_y + (int)(((float)gal->sys[hi].gy - min_y) / span_y * (float)map_h);
        for (i = 0; i < gal->sys[hi].link_count; i++) {
            int di = nov_galaxy_find(gal, gal->sys[hi].links[i]);
            int dx;
            int dy;
            if (di < 0) {
                continue;
            }
            dx = map_x +
                 (int)(((float)gal->sys[di].gx - min_x) / span_x * (float)map_w);
            dy = map_y +
                 (int)(((float)gal->sys[di].gy - min_y) / span_y * (float)map_h);
            if (di == gal->selected) {
                SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 50, 90, 140, 200);
            }
            SDL_RenderDrawLine(ren, hx, hy, dx, dy);
        }
    }

    for (i = 0; i < gal->count; i++) {
        const nov_galaxy_sys *s = &gal->sys[i];
        int sx =
            map_x + (int)(((float)s->gx - min_x) / span_x * (float)map_w);
        int sy =
            map_y + (int)(((float)s->gy - min_y) / span_y * (float)map_h);
        SDL_Rect d;
        int linked = nov_galaxy_linked(gal, here_id, s->id);
        int is_here = (i == hi);
        int is_sel = (i == gal->selected);

        d.w = is_sel ? 10 : (is_here ? 9 : 5);
        d.h = d.w;
        d.x = sx - d.w / 2;
        d.y = sy - d.h / 2;

        if (is_here) {
            SDL_SetRenderDrawColor(ren, 255, 210, 60, 255);
        } else if (is_sel) {
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        } else if (linked) {
            SDL_SetRenderDrawColor(ren, 80, 190, 255, 255);
        } else if (s->visited) {
            SDL_SetRenderDrawColor(ren, 140, 150, 180, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 50, 55, 70, 220);
        }
        SDL_RenderFillRect(ren, &d);
        if (is_sel || is_here) {
            SDL_SetRenderDrawColor(ren, 255, 255, 200, 255);
            SDL_RenderDrawRect(ren, &d);
        }
        /* Label selected / current system. */
        if (is_sel || is_here) {
            int lx = sx + 8;
            int ly = sy - 4;
            if (is_here) {
                SDL_SetRenderDrawColor(ren, 255, 210, 60, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 240, 245, 255, 255);
            }
            nov_font_draw(ren, lx, ly, s->name, 1);
        }
    }

    /* Chart header */
    {
        char hdr[96];
        if (gal->selected >= 0 && gal->selected < gal->count) {
            snprintf(hdr, sizeof(hdr), "Galaxy  %s",
                     gal->sys[gal->selected].name);
        } else {
            snprintf(hdr, sizeof(hdr), "Galaxy map");
        }
        SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
        nov_font_draw(ren, map_x, 12, hdr, 2);
        SDL_SetRenderDrawColor(ren, 120, 140, 170, 255);
        nov_font_draw(ren, map_x, 30, "Tab links/all  J jump  Esc", 1);
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

int main(int argc, char **argv)
{
    const char *root = "EV Nova";
    nov_i16 start_id = 133;
    nov_i16 syst_id = 130; /* Sol */
    nov_store store;
    nov_world world;
    nov_combat combat;
    nov_traffic traffic;
    nov_player_vitals vitals;
    nov_nebu_set nebulae;
    hyper_dests hyper;
    nov_galaxy galaxy;
    nov_misn_log missions;
    nov_misn_offer misn_offers[NOV_MISN_OFFER_MAX];
    int misn_offer_count = 0;
    int misn_offer_sel = 0;
    int misn_offer_loc = NOV_MISN_LOC_COMPUTER;
    (void)misn_offer_loc;
    nov_pilot pilot;
    nov_port_outfit_list outfit_shop;
    nov_port_ship_list ship_shop;
    const nov_nebu *active_nebu = NULL;
    game_ship player;
    SDL_Window *win = NULL;
    SDL_Renderer *ren = NULL;
    SDL_Texture *tex = NULL;
    SDL_Texture *nebu_tex = NULL;
    SDL_Texture *land_tex = NULL;
    status_bar sbar;
    port_ui pui;
    int nebu_w = 0;
    int nebu_h = 0;
    int last_frame = -1;
    int scale = 1; /* Original draws 1:1 world pixels (BaseXSize). */
    int mode = MODE_SPACE;
    int land_screen = LAND_HUB;
    float land_dwell = 0.0f;
    int map_links_only = 1;
    int hub_ids[HUB_MAX];
    int hub_n = 0;
    int hub_sel = 0;
    int trade_sel = 0;
    int running = 1;
    int rc = 0;
    int i;
    int fire_primary = 0;
    int fire_secondary = 0;
    const Uint8 *keys;
    Uint32 prev_ticks;
    char title[240];
    const nov_stellar *landed = NULL;

    for (i = 1; i < argc; i++) {
        if ((strcmp(argv[i], "--ship") == 0 || strcmp(argv[i], "-s") == 0) &&
            i + 1 < argc) {
            start_id = (nov_i16)atoi(argv[++i]);
        } else if (strcmp(argv[i], "--system") == 0 && i + 1 < argc) {
            syst_id = (nov_i16)atoi(argv[++i]);
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            fprintf(stderr,
                    "Usage: %s [game-dir] [--ship ID] [--system ID]\n"
                    "  Arrows/WASD  turn & thrust (down = flip & brake)\n"
                    "  Space        fire primary\n"
                    "  X / LShift   fire secondary\n"
                    "  L            land (green box) / lift off\n"
                    "  H            hyperspace map (↑↓ select, J jump)\n"
                    "  Landed:      ↑↓ menu  Enter open/buy  V sell  Esc back\n"
                    "  R            reset near first stellar (+ full fuel)\n"
                    "  , / .        prev / next ship (or cycle hyper dest)\n"
                    "  [/]          zoom\n"
                    "  Q / Esc      quit / close hyper / lift off\n"
                    "Default system 130 = Sol. Land refuels. Start 75k cr.\n"
                    "Nebula samples: 155 Obatta, 271 Holpa, 288 Kipa.\n",
                    argv[0]);
            return 0;
        } else if (argv[i][0] != '-') {
            root = argv[i];
        }
    }

    memset(&player, 0, sizeof(player));
    nov_store_init(&store);
    nov_world_init(&world);
    nov_combat_init(&combat);
    nov_traffic_init(&traffic);
    nov_nebu_set_init(&nebulae);
    hyper_dests_clear(&hyper);
    nov_galaxy_init(&galaxy);
    nov_misn_log_init(&missions);
    memset(&outfit_shop, 0, sizeof(outfit_shop));
    memset(&ship_shop, 0, sizeof(ship_shop));
    memset(&pilot, 0, sizeof(pilot));
    memset(&vitals, 0, sizeof(vitals));
    memset(&sbar, 0, sizeof(sbar));
    memset(&pui, 0, sizeof(pui));
    {
        int zi;
        for (zi = 0; zi < NOV_DITL_MAX_ITEMS; zi++) {
            pui.item_hub[zi] = -1;
        }
    }

    if (nov_store_load_game_dir(&store, root) != NOV_OK) {
        fprintf(stderr, "Failed to load Nova data from \"%s\"\n", root);
        nov_store_free(&store);
        return 1;
    }
    printf("Loaded %zu resources from %zu archives\n", store.ref_count,
           store.file_count);

    (void)nov_nebu_set_load(&nebulae, &store);
    (void)nov_galaxy_load(&galaxy, &store);

    if (nov_world_load_system(&world, &store, syst_id) != NOV_OK) {
        fprintf(stderr, "Could not load system %d\n", (int)syst_id);
        nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
        nov_store_free(&store);
        return 1;
    }

    /* Nebula texture created after SDL renderer is ready. */
    active_nebu =
        nov_nebu_at(&nebulae, world.syst.galaxy_x, world.syst.galaxy_y);
    if (active_nebu != NULL && active_nebu->has_image) {
        printf("System in nebula %d \"%s\" (%dx%d art)\n", (int)active_nebu->id,
               active_nebu->name, active_nebu->image.width,
               active_nebu->image.height);
    } else {
        printf("System outside nebulae (stars-only backdrop).\n");
    }
    hyper_dests_build(&hyper, &store, &world.syst);
    nov_galaxy_visit(&galaxy, world.syst.id);
    printf("Hyperlinks from %s: %d destination(s)\n", world.syst.name,
           hyper.count);

    if (game_ship_load(&player, &store, start_id) != NOV_OK) {
        fprintf(stderr, "Could not load ship %d\n", (int)start_id);
        nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
        nov_store_free(&store);
        return 1;
    }
    place_at_first_stellar(&player, &world);
    (void)nov_combat_load_ship(&combat, &store, &player.cls);
    nov_player_vitals_init(&vitals, &player.cls);
    nov_pilot_init(&pilot, &player.cls, NOV_START_CREDITS);
    nov_pilot_seed_stock(&pilot, &store, &player.cls);
    {
        float hx = (float)(player.shan.base_x_size > 0 ? player.shan.base_x_size
                                                       : 32);
        float hy = (float)(player.shan.base_y_size > 0 ? player.shan.base_y_size
                                                       : 32);
        vitals.radius = (hx < hy ? hx : hy) * 0.40f;
        if (vitals.radius < 10.0f) {
            vitals.radius = 10.0f;
        }
    }
    printf("Pilot starts with %d credits.\n", pilot.credits);

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        game_ship_clear(&player);
        nov_store_free(&store);
        return 1;
    }

    win = SDL_CreateWindow("novengine", SDL_WINDOWPOS_CENTERED,
                           SDL_WINDOWPOS_CENTERED, 1024, 768,
                           SDL_WINDOW_RESIZABLE);
    if (win == NULL) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        rc = 1;
        goto done;
    }
    ren = SDL_CreateRenderer(win, -1,
                             SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (ren == NULL) {
        ren = SDL_CreateRenderer(win, -1, 0);
    }
    if (ren == NULL) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        rc = 1;
        goto done;
    }

    if (active_nebu != NULL && active_nebu->has_image) {
        nebu_tex = image_texture(ren, &active_nebu->image);
        if (nebu_tex != NULL) {
            nebu_w = active_nebu->image.width;
            nebu_h = active_nebu->image.height;
        }
    }

    if (status_bar_load(&sbar, ren, &store, 128) != NOV_OK) {
        fprintf(stderr, "Warning: status bar (ïntf/PICT) failed to load\n");
    }
    if (port_ui_load_all(&pui, ren, &store) != NOV_OK) {
        fprintf(stderr, "Warning: port DITL/PICT dialogs failed to load\n");
    }

    printf("In %s: Space fire, L land, H hyper, S brake, W engines.\n",
           world.syst.name);
    printf("Port UI: PE DLOG+DITL+PICT chrome; mouse + keyboard.\n");
    prev_ticks = SDL_GetTicks();

    while (running) {
        SDL_Event ev;
        Uint32 now;
        float dt;
        int frames_per;
        int frame;
        int win_w = 1024;
        int win_h = 768;
        float cam_x;
        float cam_y;
        float near_dist = 0.0f;
        const nov_stellar *nearest;
        const nov_stellar *land_tgt;
        const nov_stellar *land_near;

        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                running = 0;
            } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_LEFT) {
                /* PE: DITL userItem hit-test (GetCursorPos path). */
                if (mode == MODE_LANDED && landed != NULL) {
                    int mx = ev.button.x;
                    int my = ev.button.y;
                    if (land_screen == LAND_HUB && pui.spaceport.loaded) {
                        int act = port_ui_click_hub(&pui, mx, my);
                        if (act >= 0) {
                            int hi;
                            for (hi = 0; hi < hub_n; hi++) {
                                if (hub_ids[hi] == act) {
                                    hub_sel = hi;
                                    break;
                                }
                            }
                            activate_hub_service(
                                act, &mode, &landed, &land_screen, &land_tex,
                                &store, &outfit_shop, &ship_shop, &player,
                                &pilot, misn_offers, &misn_offer_count,
                                &misn_offer_sel, &misn_offer_loc, &missions,
                                &world);
                        }
                    } else if (land_screen == LAND_OUTFIT &&
                               pui.outfit.loaded && outfit_shop.count > 0) {
                        int hit = port_dlg_hit(&pui.outfit, mx, my);
                        if (hit == NOV_OUT_DONE) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_OUT_UP) {
                            outfit_shop.selected =
                                (outfit_shop.selected + outfit_shop.count - 1) %
                                outfit_shop.count;
                        } else if (hit == NOV_OUT_DN) {
                            outfit_shop.selected =
                                (outfit_shop.selected + 1) % outfit_shop.count;
                        } else if (hit == NOV_OUT_BUY) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        } else if (hit == NOV_OUT_LIST) {
                            SDL_Rect lr;
                            int row_h;
                            int view_w = 0;
                            int view_h = 0;
                            SDL_GetWindowSize(win, &view_w, &view_h);
                            view_w = status_view_w(&sbar, view_w);
                            port_dlg_layout(&pui.outfit, view_w, view_h);
                            port_dlg_item_rect(&pui.outfit, NOV_OUT_LIST, &lr);
                            row_h = NOV_FONT_CELL_H + 6;
                            if (row_h > 0 && my >= lr.y && my < lr.y + lr.h) {
                                int row = (my - lr.y - 2) / row_h;
                                int show = lr.h / row_h;
                                int start = outfit_shop.selected - show / 2;
                                if (start < 0) {
                                    start = 0;
                                }
                                if (start + show > outfit_shop.count) {
                                    start = outfit_shop.count - show;
                                }
                                if (start < 0) {
                                    start = 0;
                                }
                                if (row >= 0 && start + row < outfit_shop.count) {
                                    outfit_shop.selected = start + row;
                                }
                            }
                        }
                    } else if (land_screen == LAND_SHIPYARD &&
                               pui.shipyard.loaded && ship_shop.count > 0) {
                        int hit = port_dlg_hit(&pui.shipyard, mx, my);
                        if (hit == NOV_SHY_DONE) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_SHY_UP) {
                            ship_shop.selected =
                                (ship_shop.selected + ship_shop.count - 1) %
                                ship_shop.count;
                        } else if (hit == NOV_SHY_DN) {
                            ship_shop.selected =
                                (ship_shop.selected + 1) % ship_shop.count;
                        } else if (hit == NOV_SHY_BUY) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        } else if (hit == NOV_SHY_LIST) {
                            SDL_Rect lr;
                            int row_h;
                            int vw = 0;
                            int vh = 0;
                            SDL_GetWindowSize(win, &vw, &vh);
                            vw = status_view_w(&sbar, vw);
                            port_dlg_layout(&pui.shipyard, vw, vh);
                            port_dlg_item_rect(&pui.shipyard, NOV_SHY_LIST, &lr);
                            row_h = NOV_FONT_CELL_H + 6;
                            if (row_h > 0 && my >= lr.y && my < lr.y + lr.h) {
                                int row = (my - lr.y - 2) / row_h;
                                int show = lr.h / row_h;
                                int start = ship_shop.selected - show / 2;
                                if (start < 0) {
                                    start = 0;
                                }
                                if (start + show > ship_shop.count) {
                                    start = ship_shop.count - show;
                                }
                                if (start < 0) {
                                    start = 0;
                                }
                                if (row >= 0 && start + row < ship_shop.count) {
                                    ship_shop.selected = start + row;
                                }
                            }
                        }
                    } else if (land_screen == LAND_MISSIONS &&
                               pui.mission.loaded) {
                        int hit = port_dlg_hit(&pui.mission, mx, my);
                        if (hit == NOV_MIS_CANCEL) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_MIS_ACCEPT &&
                                   misn_offer_count > 0) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        }
                    } else if (land_screen == LAND_GAMBLE && pui.gamble.loaded) {
                        int hit = port_dlg_hit(&pui.gamble, mx, my);
                        if (hit == NOV_GMB_DONE) {
                            land_screen = LAND_BAR;
                            memset(&pui.gmb, 0, sizeof(pui.gmb));
                            pui.gmb.pick = -1;
                            pui.gmb.house = -1;
                        } else if (hit == NOV_GMB_HELP) {
                            snprintf(pui.gmb.msg, sizeof(pui.gmb.msg),
                                     "Pick a face. Stake is min(credits,1000). "
                                     "Match the house for 4× payout.");
                            pui.gmb.phase = 1;
                        } else if (hit >= NOV_GMB_PICK0 &&
                                   hit <= NOV_GMB_PICK0 + 3) {
                            bar_gamble_play(&pui, &pilot, hit - NOV_GMB_PICK0);
                            printf("Gamble: %s\n", pui.gmb.msg);
                        }
                    } else if (land_screen == LAND_NEWS) {
                        /* Empty DITL — any click dismisses (PE item 1). */
                        land_screen = LAND_BAR;
                    } else if (land_screen == LAND_PLAYER ||
                               land_screen == LAND_MAPINFO) {
                        land_screen = LAND_BAR;
                    } else if (land_screen == LAND_BAR && pui.bar.loaded) {
                        /*
                         * PE FUN_0047c8e0: only in-frame items 1/2/3/5 are the
                         * bar chrome. Item 6 (mission) is outside the DLOG and
                         * drawn disabled — we map desc-well click → mission.
                         * Items 8–10 (info/map/escorts) are out-of-frame handlers.
                         */
                        int hit;
                        SDL_Rect desc_r;
                        {
                            int vw = 0, vh = 0;
                            SDL_GetWindowSize(win, &vw, &vh);
                            vw = status_view_w(&sbar, vw);
                            port_dlg_layout(&pui.bar, vw, vh);
                            port_dlg_item_rect(&pui.bar, NOV_BAR_DESC, &desc_r);
                        }
                        hit = port_dlg_hit(&pui.bar, mx, my);
                        /* Desc well = bar person / mission (PE item 6 path). */
                        if (misn_offer_count > 0 && desc_r.w > 0 &&
                            mx >= desc_r.x && mx < desc_r.x + desc_r.w &&
                            my >= desc_r.y && my < desc_r.y + desc_r.h) {
                            pui.offer_return = LAND_BAR;
                            land_screen = LAND_OFFER;
                            printf("Bar mission: %s\n",
                                   misn_offers[misn_offer_sel].def.name);
                        } else if (hit == NOV_BAR_DONE &&
                                   port_dlg_item_in_frame(&pui.bar, hit)) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_BAR_GAMBLE &&
                                   port_dlg_item_in_frame(&pui.bar, hit)) {
                            if (pilot.credits < 1) {
                                printf("Bar: no cash to gamble.\n");
                            } else if (pui.gamble.loaded) {
                                memset(&pui.gmb, 0, sizeof(pui.gmb));
                                pui.gmb.pick = -1;
                                pui.gmb.house = -1;
                                land_screen = LAND_GAMBLE;
                                printf("Bar: gambling table.\n");
                            } else {
                                printf("Bar: gamble dialog missing.\n");
                            }
                        } else if (hit == NOV_BAR_NEWS &&
                                   port_dlg_item_in_frame(&pui.bar, hit)) {
                            if (pui.news.loaded) {
                                land_screen = LAND_NEWS;
                                printf("Bar: holovid news.\n");
                            } else {
                                printf("Bar: no holovid available.\n");
                            }
                        } else if (hit == NOV_BAR_HIRE &&
                                   port_dlg_item_in_frame(&pui.bar, hit)) {
                            /* PE: FUN_00468920 then shipyard FUN_00492f30. */
                            activate_hub_service(
                                HUB_SHIPYARD, &mode, &landed, &land_screen,
                                &land_tex, &store, &outfit_shop, &ship_shop,
                                &player, &pilot, misn_offers, &misn_offer_count,
                                &misn_offer_sel, &misn_offer_loc, &missions,
                                &world);
                            printf("Bar: hire escort → shipyard.\n");
                        } else if (hit == NOV_BAR_PLAYER) {
                            land_screen = LAND_PLAYER;
                        } else if (hit == NOV_BAR_MAP) {
                            land_screen = LAND_MAPINFO;
                        } else if (hit == NOV_BAR_ESCORTS) {
                            printf("Bar: no escorts currently hired.\n");
                        }
                    } else if (land_screen == LAND_TRADE && pui.trade.loaded) {
                        int hit = port_dlg_hit(&pui.trade, mx, my);
                        if (hit == NOV_TRD_DONE) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_TRD_BUY) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_b;
                            SDL_PushEvent(&ke);
                        } else if (hit == NOV_TRD_SELL) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_v;
                            SDL_PushEvent(&ke);
                        } else if (hit >= NOV_TRD_ROW0 &&
                                   hit < NOV_TRD_ROW0 + NOV_CARGO_TYPES) {
                            trade_sel = hit - NOV_TRD_ROW0;
                        }
                    } else if (land_screen == LAND_OFFER && pui.offer.loaded) {
                        int hit = port_dlg_hit(&pui.offer, mx, my);
                        if (hit == NOV_OFF_REFUSE) {
                            land_screen = pui.offer_return != 0
                                              ? pui.offer_return
                                              : LAND_MISSIONS;
                            printf("Mission refused.\n");
                        } else if (hit == NOV_OFF_ACCEPT) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        }
                    }
                }
            } else if (ev.type == SDL_KEYDOWN) {
                switch (ev.key.keysym.sym) {
                case SDLK_ESCAPE:
                    if (mode == MODE_HYPER || mode == MODE_MAP) {
                        mode = MODE_SPACE;
                        printf("Map closed.\n");
                    } else if (mode == MODE_LANDED) {
                        if (land_screen == LAND_OFFER) {
                            land_screen = pui.offer_return != 0
                                              ? pui.offer_return
                                              : LAND_MISSIONS;
                            printf("Mission refused.\n");
                        } else if (land_screen == LAND_GAMBLE ||
                                   land_screen == LAND_NEWS ||
                                   land_screen == LAND_PLAYER ||
                                   land_screen == LAND_MAPINFO) {
                            land_screen = LAND_BAR;
                        } else if (land_screen != LAND_HUB) {
                            land_screen = LAND_HUB;
                            printf("Port hub.\n");
                        } else {
                            leave_landed(&mode, &landed, &land_screen,
                                         &land_tex);
                        }
                    } else {
                        running = 0;
                    }
                    break;
                case SDLK_q:
                    if (mode == MODE_HYPER || mode == MODE_MAP) {
                        mode = MODE_SPACE;
                    } else if (mode == MODE_LANDED) {
                        leave_landed(&mode, &landed, &land_screen, &land_tex);
                    } else {
                        running = 0;
                    }
                    break;
                case SDLK_m:
                    if (mode == MODE_SPACE) {
                        mode = MODE_MAP;
                        nov_galaxy_visit(&galaxy, world.syst.id);
                        map_links_only = 1;
                        nov_galaxy_select_delta(&galaxy, world.syst.id, 0, 0);
                        /* Prefer first linked dest */
                        if (galaxy.selected >= 0) {
                            int fi = nov_galaxy_find(&galaxy, world.syst.id);
                            if (fi >= 0 && galaxy.sys[fi].link_count > 0) {
                                int di = nov_galaxy_find(
                                    &galaxy, galaxy.sys[fi].links[0]);
                                if (di >= 0) {
                                    galaxy.selected = di;
                                }
                            }
                        }
                        printf("Galaxy map: %d systems. Tab=all/links  "
                               "↑↓ select  J jump if linked  Esc close\n",
                               galaxy.count);
                    } else if (mode == MODE_MAP) {
                        mode = MODE_SPACE;
                    }
                    break;
                case SDLK_TAB:
                    if (mode == MODE_MAP) {
                        map_links_only = !map_links_only;
                        printf("Map select: %s\n",
                               map_links_only ? "linked only" : "all systems");
                    }
                    break;
                case SDLK_h:
                    if (mode == MODE_SPACE) {
                        hyper_dests_build(&hyper, &store, &world.syst);
                        if (hyper.count <= 0) {
                            printf("Hyper: no destinations from %s.\n",
                                   world.syst.name);
                        } else {
                            mode = MODE_HYPER;
                            hyper_dests_print(&hyper, vitals.fuel);
                        }
                    } else if (mode == MODE_HYPER) {
                        mode = MODE_SPACE;
                        printf("Hyper cancelled.\n");
                    }
                    break;
                case SDLK_UP:
                case SDLK_w:
                    if (mode == MODE_MAP) {
                        nov_galaxy_select_delta(&galaxy, world.syst.id, -1,
                                                map_links_only);
                        if (galaxy.selected >= 0) {
                            const nov_galaxy_sys *s = &galaxy.sys[galaxy.selected];
                            int linked = nov_galaxy_linked(
                                &galaxy, world.syst.id, s->id);
                            printf("Map: %s (#%d)%s%s\n", s->name, (int)s->id,
                                   linked ? " [link]" : "",
                                   s->visited ? " [visited]" : "");
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected =
                            (hyper.selected + hyper.count - 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_LANDED) {
                        if (land_screen == LAND_HUB && hub_n > 0) {
                            hub_sel = (hub_sel + hub_n - 1) % hub_n;
                            printf("Port: %s\n", hub_name(hub_ids[hub_sel]));
                        } else if (land_screen == LAND_OUTFIT &&
                                   outfit_shop.count > 0) {
                            outfit_shop.selected =
                                (outfit_shop.selected + outfit_shop.count - 1) %
                                outfit_shop.count;
                            {
                                const nov_outf *o =
                                    &outfit_shop.items[outfit_shop.selected];
                                printf("Outfit: %s  %d cr  mass %d  tech %d  "
                                       "owned %d\n",
                                       o->name, (int)o->cost, (int)o->mass,
                                       (int)o->tech_level,
                                       nov_pilot_owned(&pilot, o->id));
                            }
                        } else if (land_screen == LAND_SHIPYARD &&
                                   ship_shop.count > 0) {
                            ship_shop.selected =
                                (ship_shop.selected + ship_shop.count - 1) %
                                ship_shop.count;
                            {
                                const nov_ship_class *c =
                                    &ship_shop.items[ship_shop.selected];
                                int net = (int)c->cost -
                                          nov_port_trade_in_full(&player.cls, &pilot, &store);
                                if (net < 0) {
                                    net = 0;
                                }
                                printf("Ship: %s  list %d  net %d cr  tech %d\n",
                                       c->name, (int)c->cost, net,
                                       (int)c->tech_level);
                            }
                        } else if ((land_screen == LAND_MISSIONS ||
                                    land_screen == LAND_BAR) &&
                                   misn_offer_count > 0) {
                            misn_offer_sel =
                                (misn_offer_sel + misn_offer_count - 1) %
                                misn_offer_count;
                            {
                                const nov_misn *m =
                                    &misn_offers[misn_offer_sel].def;
                                printf("Mission: %s  pay %d\n", m->name,
                                       (int)m->pay_val);
                            }
                        } else if (land_screen == LAND_TRADE) {
                            trade_sel = (trade_sel + NOV_CARGO_TYPES - 1) %
                                        NOV_CARGO_TYPES;
                        }
                    }
                    break;
                case SDLK_DOWN:
                case SDLK_s:
                    if (mode == MODE_MAP) {
                        nov_galaxy_select_delta(&galaxy, world.syst.id, +1,
                                                map_links_only);
                        if (galaxy.selected >= 0) {
                            const nov_galaxy_sys *s = &galaxy.sys[galaxy.selected];
                            int linked = nov_galaxy_linked(
                                &galaxy, world.syst.id, s->id);
                            printf("Map: %s (#%d)%s%s\n", s->name, (int)s->id,
                                   linked ? " [link]" : "",
                                   s->visited ? " [visited]" : "");
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected = (hyper.selected + 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_LANDED) {
                        if (land_screen == LAND_HUB && hub_n > 0) {
                            hub_sel = (hub_sel + 1) % hub_n;
                            printf("Port: %s\n", hub_name(hub_ids[hub_sel]));
                        } else if (land_screen == LAND_OUTFIT &&
                                   outfit_shop.count > 0) {
                            outfit_shop.selected =
                                (outfit_shop.selected + 1) % outfit_shop.count;
                            {
                                const nov_outf *o =
                                    &outfit_shop.items[outfit_shop.selected];
                                printf("Outfit: %s  %d cr  mass %d  tech %d  "
                                       "owned %d\n",
                                       o->name, (int)o->cost, (int)o->mass,
                                       (int)o->tech_level,
                                       nov_pilot_owned(&pilot, o->id));
                            }
                        } else if (land_screen == LAND_SHIPYARD &&
                                   ship_shop.count > 0) {
                            ship_shop.selected =
                                (ship_shop.selected + 1) % ship_shop.count;
                            {
                                const nov_ship_class *c =
                                    &ship_shop.items[ship_shop.selected];
                                int net = (int)c->cost -
                                          nov_port_trade_in_full(&player.cls, &pilot, &store);
                                if (net < 0) {
                                    net = 0;
                                }
                                printf("Ship: %s  list %d  net %d cr  tech %d\n",
                                       c->name, (int)c->cost, net,
                                       (int)c->tech_level);
                            }
                        } else if ((land_screen == LAND_MISSIONS ||
                                    land_screen == LAND_BAR) &&
                                   misn_offer_count > 0) {
                            misn_offer_sel =
                                (misn_offer_sel + 1) % misn_offer_count;
                            {
                                const nov_misn *m =
                                    &misn_offers[misn_offer_sel].def;
                                printf("Mission: %s  pay %d\n", m->name,
                                       (int)m->pay_val);
                            }
                        } else if (land_screen == LAND_TRADE) {
                            trade_sel = (trade_sel + 1) % NOV_CARGO_TYPES;
                        }
                    }
                    break;
                case SDLK_j:
                    if (mode == MODE_MAP && galaxy.selected >= 0) {
                        nov_i16 dest = galaxy.sys[galaxy.selected].id;
                        if (dest == world.syst.id) {
                            printf("Map: already in %s.\n", world.syst.name);
                        } else if (!nov_galaxy_linked(&galaxy, world.syst.id,
                                                     dest)) {
                            printf("Map: %s not linked from here (Tab for all "
                                   "view only).\n",
                                   galaxy.sys[galaxy.selected].name);
                        } else if (do_hyper_jump(
                                       &player, &world, &combat, &traffic,
                                       &vitals, &store, &nebulae, &active_nebu,
                                       ren, &nebu_tex, &nebu_w, &nebu_h,
                                       dest) == NOV_OK) {
                            nov_galaxy_visit(&galaxy, world.syst.id);
                            hyper_dests_build(&hyper, &store, &world.syst);
                            mode = MODE_SPACE;
                            if (tex != NULL) {
                                SDL_DestroyTexture(tex);
                                tex = NULL;
                            }
                            last_frame = -1;
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0) {
                        nov_i16 dest = hyper.id[hyper.selected];
                        if (do_hyper_jump(&player, &world, &combat, &traffic,
                                          &vitals, &store, &nebulae,
                                          &active_nebu, ren, &nebu_tex, &nebu_w,
                                          &nebu_h, dest) == NOV_OK) {
                            nov_galaxy_visit(&galaxy, world.syst.id);
                            hyper_dests_build(&hyper, &store, &world.syst);
                            mode = MODE_SPACE;
                            if (tex != NULL) {
                                SDL_DestroyTexture(tex);
                                tex = NULL;
                            }
                            last_frame = -1;
                        }
                    }
                    break;
                case SDLK_l:
                    if (mode == MODE_HYPER) {
                        break;
                    }
                    if (mode == MODE_LANDED) {
                        leave_landed(&mode, &landed, &land_screen, &land_tex);
                    } else if (mode == MODE_SPACE) {
                        float nd = 0.0f;
                        const nov_stellar *near;
                        const nov_stellar *transit;
                        near = nov_world_nearest(&world, player.body.x,
                                                 player.body.y, &nd);
                        transit = nov_world_transit_target(
                            &world, player.body.x, player.body.y,
                            player.body.vx, player.body.vy, 0.0f);
                        land_tgt = nov_world_land_update(
                            &world, player.body.x, player.body.y,
                            player.body.vx, player.body.vy, 0.0f, &land_dwell);
                        /* Require dwell already satisfied (updated each frame). */
                        if (land_tgt == NULL) {
                            land_tgt = nov_world_land_target(
                                &world, player.body.x, player.body.y,
                                player.body.vx, player.body.vy, 0.0f);
                            if (land_tgt != NULL &&
                                land_dwell < NOV_LAND_DWELL_S) {
                                printf("Land: hold approach over %s "
                                       "(%.2fs / %.2fs).\n",
                                       land_tgt->spob.name, (double)land_dwell,
                                       (double)NOV_LAND_DWELL_S);
                                land_tgt = NULL;
                            }
                        }
                        if (transit != NULL &&
                            nov_spob_is_hypergate(&transit->spob)) {
                            /* Hypergate: open hyper map (not a port). */
                            hyper_dests_build(&hyper, &store, &world.syst);
                            if (hyper.count > 0) {
                                mode = MODE_HYPER;
                                printf("Hypergate %s — choose destination "
                                       "(J jump).\n",
                                       transit->spob.name);
                                hyper_dests_print(&hyper, vitals.fuel);
                            } else {
                                printf("Hypergate %s: no links.\n",
                                       transit->spob.name);
                            }
                        } else if (transit != NULL &&
                                   nov_spob_is_wormhole(&transit->spob)) {
                            /* Wormhole: jump to a random hyperlink. */
                            hyper_dests_build(&hyper, &store, &world.syst);
                            if (hyper.count > 0) {
                                int pick = (int)(SDL_GetTicks() %
                                                 (Uint32)hyper.count);
                                nov_i16 dest = hyper.id[pick];
                                printf("Wormhole → %s\n", hyper.name[pick]);
                                if (do_hyper_jump(
                                        &player, &world, &combat, &traffic,
                                        &vitals, &store, &nebulae, &active_nebu,
                                        ren, &nebu_tex, &nebu_w, &nebu_h,
                                        dest) == NOV_OK) {
                                    nov_galaxy_visit(&galaxy, world.syst.id);
                                    hyper_dests_build(&hyper, &store,
                                                      &world.syst);
                                    land_dwell = 0.0f;
                                    if (tex != NULL) {
                                        SDL_DestroyTexture(tex);
                                        tex = NULL;
                                    }
                                    last_frame = -1;
                                }
                            } else {
                                printf("Wormhole: no exit links from %s.\n",
                                       world.syst.name);
                            }
                        } else if (land_tgt != NULL) {
                            mode = MODE_LANDED;
                            landed = land_tgt;
                            player.body.vx = 0.0f;
                            player.body.vy = 0.0f;
                            land_dwell = 0.0f;
                            enter_landed(land_tgt, &store, ren, &land_tex,
                                         &land_screen, hub_ids, &hub_n,
                                         &hub_sel, &vitals, &missions,
                                         &pilot);
                            port_ui_bind_hub(&pui, hub_ids, hub_n);
                        } else if (near == NULL) {
                            printf("Land: no stellar nearby.\n");
                        } else if (nov_spob_is_transit(&near->spob)) {
                            printf("Land: %s is a transit (need slow + box).\n",
                                   near->spob.name);
                        } else if ((near->spob.flags1 & NOV_SPOB_UNINHABITED) !=
                                   0u) {
                            printf("Land: %s is uninhabited.\n",
                                   near->spob.name);
                        } else if (!nov_spob_can_land(&near->spob)) {
                            printf("Land: %s is not landable.\n",
                                   near->spob.name);
                        } else {
                            float adx = player.body.x - near->wx;
                            float ady = player.body.y - near->wy;
                            float avx = player.body.vx;
                            float avy = player.body.vy;
                            if (adx < 0.0f) {
                                adx = -adx;
                            }
                            if (ady < 0.0f) {
                                ady = -ady;
                            }
                            if (avx < 0.0f) {
                                avx = -avx;
                            }
                            if (avy < 0.0f) {
                                avy = -avy;
                            }
                            if (adx >= near->radius || ady >= near->radius) {
                                printf("Land: outside %s box "
                                       "(|dx|=%.0f |dy|=%.0f need both < %.0f).\n",
                                       near->spob.name, (double)adx, (double)ady,
                                       (double)near->radius);
                            } else if (avx > NOV_LAND_VMAX_CS ||
                                       avy > NOV_LAND_VMAX_CS) {
                                printf("Land: too fast over %s "
                                       "(|vx|=%.1f |vy|=%.1f need both <= %.1f). "
                                       "Brake with S.\n",
                                       near->spob.name, (double)avx, (double)avy,
                                       (double)NOV_LAND_VMAX_CS);
                            } else {
                                printf("Land: hold approach (dwell).\n");
                            }
                        }
                    }
                    break;
                case SDLK_v:
                    /* Sell one of selected outfit (50% refund, PE DAT_00575940). */
                    if (mode == MODE_LANDED && land_screen == LAND_OUTFIT &&
                        outfit_shop.count > 0) {
                        const nov_outf *o =
                            &outfit_shop.items[outfit_shop.selected];
                        nov_i32 unit = 0;
                        int removed = nov_pilot_remove_outf(&pilot, o->id, 1, &unit);
                        if (removed <= 0) {
                            printf("Sell: not owned: %s\n", o->name);
                        } else {
                            int refund;
                            if (unit <= 0) {
                                unit = o->cost;
                            }
                            refund = nov_port_sell_refund(unit);
                            pilot.credits += refund;
                            {
                                nov_i16 sm = player.cls.mass > 0 ? player.cls.mass
                                                                 : player.cls.free_mass;
                                pilot.free_mass += nov_outf_mass_tons(o, sm);
                            }
                            printf("Sold %s for %d cr (50%%). Credits %d.\n",
                                   o->name, refund, pilot.credits);
                        }
                    } else if (mode == MODE_LANDED && land_screen == LAND_TRADE &&
                               landed != NULL) {
                        /* PE trade sell: 1 ton of selected commodity. */
                        int price =
                            nov_trade_unit_price(&landed->spob, trade_sel);
                        if (price <= 0) {
                            printf("Trade: not sold here: %s\n",
                                   nov_trade_name(trade_sel));
                        } else if (pilot.cargo[trade_sel] <= 0) {
                            printf("Trade: none of %s in hold\n",
                                   nov_trade_name(trade_sel));
                        } else {
                            pilot.cargo[trade_sel]--;
                            pilot.credits += price;
                            printf("Sold 1t %s for %d cr  hold %d  $%d\n",
                                   nov_trade_name(trade_sel), price,
                                   pilot.cargo[trade_sel], pilot.credits);
                        }
                    }
                    break;
                case SDLK_b:
                case SDLK_RETURN:
                    if (mode == MODE_HYPER && hyper.count > 0 &&
                        ev.key.keysym.sym == SDLK_RETURN) {
                        nov_i16 dest = hyper.id[hyper.selected];
                        if (do_hyper_jump(&player, &world, &combat, &traffic,
                                          &vitals, &store, &nebulae,
                                          &active_nebu, ren, &nebu_tex, &nebu_w,
                                          &nebu_h, dest) == NOV_OK) {
                            nov_galaxy_visit(&galaxy, world.syst.id);
                            hyper_dests_build(&hyper, &store, &world.syst);
                            mode = MODE_SPACE;
                            if (tex != NULL) {
                                SDL_DestroyTexture(tex);
                                tex = NULL;
                            }
                            last_frame = -1;
                        }
                    } else if (mode == MODE_LANDED && landed != NULL) {
                        if (land_screen == LAND_TRADE &&
                            (ev.key.keysym.sym == SDLK_b ||
                             ev.key.keysym.sym == SDLK_RETURN)) {
                            int price =
                                nov_trade_unit_price(&landed->spob, trade_sel);
                            if (price <= 0) {
                                printf("Trade: not available: %s\n",
                                       nov_trade_name(trade_sel));
                            } else if (nov_pilot_cargo_free(&pilot) < 1) {
                                printf("Trade: hold full (%d/%d)\n",
                                       nov_pilot_cargo_used(&pilot),
                                       pilot.cargo_cap);
                            } else if (pilot.credits < price) {
                                printf("Trade: need %d cr\n", price);
                            } else {
                                pilot.credits -= price;
                                pilot.cargo[trade_sel]++;
                                printf("Bought 1t %s for %d cr  hold %d  $%d\n",
                                       nov_trade_name(trade_sel), price,
                                       pilot.cargo[trade_sel], pilot.credits);
                            }
                        } else if (land_screen == LAND_HUB && hub_n > 0) {
                            activate_hub_service(
                                hub_ids[hub_sel], &mode, &landed, &land_screen,
                                &land_tex, &store, &outfit_shop, &ship_shop,
                                &player, &pilot, misn_offers, &misn_offer_count,
                                &misn_offer_sel, &misn_offer_loc, &missions,
                                &world);
                        } else if (land_screen == LAND_OUTFIT &&
                                   outfit_shop.count > 0) {
                            const nov_outf *o =
                                &outfit_shop.items[outfit_shop.selected];
                            int owned = nov_pilot_owned(&pilot, o->id);
                            nov_i16 smass = player.cls.mass > 0 ? player.cls.mass
                                                                : player.cls.free_mass;
                            int mass = nov_outf_mass_tons(o, smass);
                            nov_i32 price = nov_outf_price(o, smass);
                            if (o->max > 0 && owned >= (int)o->max) {
                                printf("Buy: already at max (%d) of %s.\n",
                                       (int)o->max, o->name);
                            } else if (pilot.credits < (int)price) {
                                printf("Buy: need %d cr (have %d).\n",
                                       (int)price, pilot.credits);
                            } else if (mass > pilot.free_mass) {
                                printf("Buy: need %d tons free (have %d).\n",
                                       mass, pilot.free_mass);
                            } else {
                                nov_desc d;
                                pilot.credits -= (int)price;
                                pilot.free_mass -= mass;
                                (void)nov_pilot_add_outf(&pilot, o->id, 1, price);
                                if (nov_port_apply_outf(&player.cls, o)) {
                                    /* Refresh vitals ceilings; keep current. */
                                    float sh = vitals.shields;
                                    float ar = vitals.armor;
                                    int fuel = vitals.fuel;
                                    int deaths = vitals.deaths;
                                    nov_player_vitals_init(&vitals, &player.cls);
                                    vitals.shields =
                                        sh > vitals.max_shields ? vitals.max_shields
                                                               : sh;
                                    vitals.armor =
                                        ar > vitals.max_armor ? vitals.max_armor
                                                              : ar;
                                    vitals.fuel = fuel > vitals.max_fuel
                                                      ? vitals.max_fuel
                                                      : fuel;
                                    vitals.deaths = deaths;
                                    printf("Installed %s  (−%d cr, −%d t)  "
                                           "S/A/F now %.0f/%.0f/%d\n",
                                           o->name, (int)price, mass,
                                           (double)vitals.max_shields,
                                           (double)vitals.max_armor,
                                           vitals.max_fuel);
                                } else if (o->mod_type == NOV_MOD_WEAPON ||
                                           o->mod_type == NOV_MOD_AMMO) {
                                    printf("Bought %s (inventory; weapon mount "
                                           "wiring later) −%d cr\n",
                                           o->name, (int)o->cost);
                                } else {
                                    printf("Bought %s (mod %d not applied yet) "
                                           "−%d cr\n",
                                           o->name, (int)o->mod_type,
                                           (int)o->cost);
                                }
                                if (nov_desc_load(&d, &store,
                                                  nov_outf_desc_id(o->id)) ==
                                    NOV_OK) {
                                    print_desc_preview("  ", d.text);
                                }
                            }
                        } else if (land_screen == LAND_SHIPYARD &&
                                   ship_shop.count > 0) {
                            const nov_ship_class *c =
                                &ship_shop.items[ship_shop.selected];
                            int trade = nov_port_trade_in_full(&player.cls, &pilot, &store);
                            int net = (int)c->cost - trade;
                            float px = player.body.x;
                            float py = player.body.y;
                            float ph = player.body.heading_deg;
                            if (net < 0) {
                                net = 0;
                            }
                            if (c->id == player.id) {
                                printf("Shipyard: already flying a %s.\n",
                                       c->name);
                            } else if (pilot.credits < net) {
                                printf("Shipyard: need %d cr (have %d, trade-in "
                                       "%d).\n",
                                       net, pilot.credits, trade);
                            } else if (game_ship_load(&player, &store, c->id) ==
                                       NOV_OK) {
                                pilot.credits -= net;
                                memset(pilot.inv, 0, sizeof(pilot.inv));
                                pilot.inv_count = 0;
                                pilot.free_mass =
                                    player.cls.free_mass > 0
                                        ? (int)player.cls.free_mass
                                        : 0;
                                player.body.x = px;
                                player.body.y = py;
                                player.body.heading_deg = ph;
                                player.body.vx = 0.0f;
                                player.body.vy = 0.0f;
                                (void)nov_combat_load_ship(&combat, &store,
                                                           &player.cls);
                                {
                                    int deaths = vitals.deaths;
                                    nov_player_vitals_init(&vitals, &player.cls);
                                    vitals.deaths = deaths;
                                    vitals.fuel = vitals.max_fuel;
                                }
                                if (tex != NULL) {
                                    SDL_DestroyTexture(tex);
                                    tex = NULL;
                                }
                                last_frame = -1;
                                nov_pilot_seed_stock(&pilot, &store, &player.cls);
                                {
                                    int cap = (int)player.cls.cargo;
                                    if (cap < 0) {
                                        cap = -cap;
                                    }
                                    pilot.cargo_cap = cap;
                                }
                                printf("Purchased %s for %d cr (trade-in %d). "
                                       "Credits %d.\n",
                                       player.cls.name, net, trade,
                                       pilot.credits);
                            } else {
                                printf("Shipyard: failed to load hull %d.\n",
                                       (int)c->id);
                            }
                        } else if (land_screen == LAND_MISSIONS &&
                                   misn_offer_count > 0) {
                            /* PE: open single-mission dialog before begin. */
                            pui.offer_return = LAND_MISSIONS;
                            land_screen = LAND_OFFER;
                            printf("Mission offer: %s  (Enter accept Esc refuse)\n",
                                   misn_offers[misn_offer_sel].def.name);
                        } else if (land_screen == LAND_BAR &&
                                   misn_offer_count > 0) {
                            /* PE: bar mission only via item 6; Enter mirrors it. */
                            pui.offer_return = LAND_BAR;
                            land_screen = LAND_OFFER;
                            printf("Bar mission: %s\n",
                                   misn_offers[misn_offer_sel].def.name);
                        } else if (land_screen == LAND_OFFER &&
                                   misn_offer_count > 0) {
                            /* PE FUN_00442510 → FUN_0043f100 beginning mission. */
                            const nov_misn *m =
                                &misn_offers[misn_offer_sel].def;
                            int slot = nov_misn_accept(&missions, m,
                                                       landed->spob.id, &store,
                                                       world.syst.id);
                            if (slot < 0) {
                                printf("Cannot accept (mission log full).\n");
                            } else {
                                nov_misn_active *a = &missions.active[slot];
                                printf("Accepted: %s\n", m->name);
                                printf("  travel spob %d  return spob %d  "
                                       "pay %d\n",
                                       (int)a->travel_spob, (int)a->return_spob,
                                       (int)m->pay_val);
                            }
                            land_screen = pui.offer_return != 0
                                              ? pui.offer_return
                                              : LAND_MISSIONS;
                        } else if (land_screen == LAND_BAR) {
                            land_screen = LAND_HUB;
                        }
                    } else if (mode == MODE_SPACE &&
                               ev.key.keysym.sym == SDLK_RETURN) {
                        if (land_dwell >= NOV_LAND_DWELL_S) {
                            land_tgt = nov_world_land_target(
                                &world, player.body.x, player.body.y,
                                player.body.vx, player.body.vy, 0.0f);
                            if (land_tgt != NULL) {
                                mode = MODE_LANDED;
                                landed = land_tgt;
                                player.body.vx = 0.0f;
                                player.body.vy = 0.0f;
                                land_dwell = 0.0f;
                                enter_landed(land_tgt, &store, ren, &land_tex,
                                             &land_screen, hub_ids, &hub_n,
                                             &hub_sel, &vitals, &missions,
                                             &pilot);
                                port_ui_bind_hub(&pui, hub_ids, hub_n);
                            }
                        }
                    }
                    break;
                case SDLK_r:
                    if (mode == MODE_SPACE) {
                        place_at_first_stellar(&player, &world);
                        nov_player_vitals_refill(&vitals);
                    }
                    break;
                case SDLK_LEFTBRACKET:
                    if (mode != MODE_HYPER && scale > 1) {
                        scale--;
                    }
                    break;
                case SDLK_RIGHTBRACKET:
                    if (mode != MODE_HYPER && scale < 12) {
                        scale++;
                    }
                    break;
                case SDLK_COMMA:
                    if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected =
                            (hyper.selected + hyper.count - 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_SPACE) {
                        if (tex != NULL) {
                            SDL_DestroyTexture(tex);
                            tex = NULL;
                        }
                        last_frame = -1;
                        (void)game_ship_next(&player, &store, -1);
                        (void)nov_combat_load_ship(&combat, &store, &player.cls);
                        nov_player_vitals_init(&vitals, &player.cls);
                        nov_pilot_init(&pilot, &player.cls, pilot.credits);
                        nov_pilot_seed_stock(&pilot, &store, &player.cls);
                    }
                    break;
                case SDLK_PERIOD:
                    if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected = (hyper.selected + 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_SPACE) {
                        if (tex != NULL) {
                            SDL_DestroyTexture(tex);
                            tex = NULL;
                        }
                        last_frame = -1;
                        (void)game_ship_next(&player, &store, +1);
                        (void)nov_combat_load_ship(&combat, &store, &player.cls);
                        nov_player_vitals_init(&vitals, &player.cls);
                        nov_pilot_init(&pilot, &player.cls, pilot.credits);
                        nov_pilot_seed_stock(&pilot, &store, &player.cls);
                    }
                    break;
                case SDLK_SPACE:
                    if (mode == MODE_SPACE) {
                        fire_primary = 1;
                    }
                    break;
                case SDLK_x:
                    if (mode == MODE_SPACE) {
                        fire_secondary = 1;
                    }
                    break;
                default:
                    break;
                }
            }
        }

        now = SDL_GetTicks();
        dt = (float)(now - prev_ticks) / 1000.0f;
        prev_ticks = now;
        if (dt > 0.05f) {
            dt = 0.05f;
        }
        if (dt < 0.0f) {
            dt = 0.0f;
        }

        if (mode == MODE_SPACE) {
            keys = SDL_GetKeyboardState(NULL);
            player.body.turn = 0;
            player.body.thrust = 0;
            if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) {
                player.body.turn -= 1;
            }
            if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) {
                player.body.turn += 1;
            }
            if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) {
                player.body.thrust += 1;
            }
            if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]) {
                player.body.thrust -= 1;
            }
            /* Hold-to-fire for primary/secondary. */
            if (keys[SDL_SCANCODE_SPACE]) {
                fire_primary = 1;
            }
            if (keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT] ||
                keys[SDL_SCANCODE_X]) {
                fire_secondary = 1;
            }

            nov_body_step(&player.body, &player.cls, dt);
            nov_body_wrap(&player.body, world.width, world.height);
            nov_player_vitals_recharge(&vitals, &player.cls, dt);
            (void)nov_world_land_update(&world, player.body.x, player.body.y,
                                        player.body.vx, player.body.vy, dt,
                                        &land_dwell);

            if (fire_primary && combat.primary >= 0) {
                (void)nov_combat_fire(&combat, &player.cls, &player.shan,
                                      combat.primary, player.body.x,
                                      player.body.y, player.body.heading_deg,
                                      player.body.vx, player.body.vy,
                                      NOV_TEAM_PLAYER);
            }
            if (fire_secondary && combat.secondary >= 0) {
                (void)nov_combat_fire(&combat, &player.cls, &player.shan,
                                      combat.secondary, player.body.x,
                                      player.body.y, player.body.heading_deg,
                                      player.body.vx, player.body.vy,
                                      NOV_TEAM_PLAYER);
            }
            fire_primary = 0;
            fire_secondary = 0;

            nov_combat_step(&combat, dt);
            nov_world_step(&world, dt);
            nov_traffic_step(&traffic, dt, world.width, world.height,
                             player.body.x, player.body.y);
            (void)nov_traffic_apply_hits(&traffic, &combat, &store);
            if (nov_traffic_apply_hits_player(&traffic, &vitals, player.body.x,
                                              player.body.y, &player.body.vx,
                                              &player.body.vy, &store)) {
                /* Respawn near first stellar after a beat. */
                place_at_first_stellar(&player, &world);
                nov_player_vitals_refill(&vitals);
                printf("Respawned (deaths=%d). Shields/armor/fuel restored.\n",
                       vitals.deaths);
            }
        } else if (mode == MODE_HYPER) {
            /* Freeze flight; still tick stellar animations for backdrop. */
            player.body.thrust = 0;
            player.body.turn = 0;
            fire_primary = 0;
            fire_secondary = 0;
            nov_world_step(&world, dt);
        }

        frames_per = player.shan.frames_per > 0 ? player.shan.frames_per : 36;
        frame = nov_body_frame(&player.body, frames_per);
        if (frame >= player.sprite.frame_count) {
            frame %= player.sprite.frame_count;
        }

        if (frame != last_frame || tex == NULL) {
            if (tex != NULL) {
                SDL_DestroyTexture(tex);
            }
            tex = frame_texture(ren, &player.sprite, frame);
            last_frame = frame;
        }

        SDL_GetWindowSize(win, &win_w, &win_h);
        status_bar_layout(&sbar, win_w, win_h);
        {
            int view_w = status_view_w(&sbar, win_w);
            cam_x = player.body.x - (float)view_w * 0.5f;
            cam_y = player.body.y - (float)win_h * 0.5f;
        }

        nearest =
            nov_world_nearest(&world, player.body.x, player.body.y, &near_dist);
        land_tgt = NULL;
        land_near = NULL;
        if (mode == MODE_SPACE) {
            land_near = nov_world_approach_target(
                &world, player.body.x, player.body.y, player.body.vx,
                player.body.vy, 0.0f);
            if (land_dwell >= NOV_LAND_DWELL_S) {
                land_tgt = nov_world_land_target(
                    &world, player.body.x, player.body.y, player.body.vx,
                    player.body.vy, 0.0f);
            }
        }

        if (mode == MODE_LANDED && landed != NULL) {
            if (land_screen == LAND_OUTFIT && outfit_shop.count > 0) {
                const nov_outf *o = &outfit_shop.items[outfit_shop.selected];
                snprintf(title, sizeof(title),
                         "OUTFIT %s [%d/%d] %s  %d cr  mass %d  owned %d | "
                         "credits %d free %dt | Esc back",
                         landed->spob.name, outfit_shop.selected + 1,
                         outfit_shop.count, o->name, (int)o->cost, (int)o->mass,
                         nov_pilot_owned(&pilot, o->id), pilot.credits,
                         pilot.free_mass);
            } else if (land_screen == LAND_SHIPYARD && ship_shop.count > 0) {
                const nov_ship_class *c = &ship_shop.items[ship_shop.selected];
                int net = (int)c->cost - nov_port_trade_in_full(&player.cls, &pilot, &store);
                if (net < 0) {
                    net = 0;
                }
                snprintf(title, sizeof(title),
                         "SHIPYARD %s [%d/%d] %s  net %d cr (list %d) | "
                         "credits %d | Esc back",
                         landed->spob.name, ship_shop.selected + 1,
                         ship_shop.count, c->name, net, (int)c->cost,
                         pilot.credits);
            } else if (land_screen == LAND_MISSIONS) {
                if (misn_offer_count > 0) {
                    const nov_misn *m = &misn_offers[misn_offer_sel].def;
                    snprintf(title, sizeof(title),
                             "MISSIONS %s [%d/%d] %s  pay %d  active %d | "
                             "Enter accept Esc",
                             landed->spob.name, misn_offer_sel + 1,
                             misn_offer_count, m->name, (int)m->pay_val,
                             missions.active_count);
                } else {
                    snprintf(title, sizeof(title),
                             "MISSIONS %s — no offers | Esc",
                             landed->spob.name);
                }
            } else if (land_screen == LAND_BAR) {
                snprintf(title, sizeof(title),
                         "BAR: %s — Done/Gamble/Holovid/Hire/Missions/Info "
                         "| credits %d | Esc hub",
                         landed->spob.name, pilot.credits);
            } else if (land_screen == LAND_GAMBLE) {
                snprintf(title, sizeof(title),
                         "GAMBLE — pick a face (stake ≤1000) | credits %d | "
                         "Esc back",
                         pilot.credits);
            } else if (land_screen == LAND_NEWS) {
                snprintf(title, sizeof(title),
                         "HOLOVID NEWS — click or Esc to close");
            } else if (land_screen == LAND_PLAYER) {
                snprintf(title, sizeof(title),
                         "PILOT INFO — click or Esc to close");
            } else if (land_screen == LAND_MAPINFO) {
                snprintf(title, sizeof(title),
                         "NAVIGATION — click or Esc to close");
            } else {
                snprintf(title, sizeof(title),
                         "PORT %s — %s  tech %d | credits %d fuel %d | "
                         "↑↓ Enter | L leave",
                         landed->spob.name,
                         hub_n > 0 ? hub_name(hub_ids[hub_sel]) : "-",
                         (int)landed->spob.tech_level, pilot.credits,
                         vitals.fuel);
            }
        } else if (mode == MODE_MAP && galaxy.selected >= 0) {
            const nov_galaxy_sys *gs = &galaxy.sys[galaxy.selected];
            int linked = nov_galaxy_linked(&galaxy, world.syst.id, gs->id);
            snprintf(title, sizeof(title),
                     "GALAXY from %s → %s (#%d)%s  fuel %d  "
                     "Tab %s  ↑↓  J jump  Esc",
                     world.syst.name, gs->name, (int)gs->id,
                     linked ? " [LINK]" : "",
                     vitals.fuel,
                     map_links_only ? "links" : "all");
        } else if (mode == MODE_HYPER && hyper.count > 0) {
            snprintf(title, sizeof(title),
                     "HYPER %s → [%d/%d] %s (#%d)  fuel %d/%d  "
                     "↑↓ select  J/Enter jump  Esc cancel",
                     world.syst.name, hyper.selected + 1, hyper.count,
                     hyper.name[hyper.selected], (int)hyper.id[hyper.selected],
                     vitals.fuel, vitals.max_fuel);
        } else {
            snprintf(title, sizeof(title),
                     "%s — %s  S %.0f/%.0f A %.0f/%.0f  F %d/%d  $%d  kills %d | "
                     "%s%s  [H hyper]",
                     world.syst.name, player.cls.name, (double)vitals.shields,
                     (double)vitals.max_shields, (double)vitals.armor,
                     (double)vitals.max_armor, vitals.fuel, vitals.max_fuel,
                     pilot.credits, traffic.kill_count,
                     nearest ? nearest->spob.name : "-",
                     land_tgt ? " [L]" : "");
        }
        SDL_SetWindowTitle(win, title);

        if (mode == MODE_MAP) {
            int view_w = status_view_w(&sbar, win_w);
            const char *tname = NULL;
            int tland = 0;
            if (land_tgt != NULL) {
                tname = land_tgt->spob.name;
                tland = 1;
            } else if (land_near != NULL) {
                tname = land_near->spob.name;
            } else if (nearest != NULL) {
                tname = nearest->spob.name;
            }
            draw_galaxy_full(ren, view_w, win_h, &galaxy, &nebulae,
                             world.syst.id);
            draw_status_bar(ren, &sbar, win_w, win_h, &world, &traffic, &vitals,
                            &combat, &pilot, player.cls.name, tname, tland,
                            player.body.x, player.body.y);
            SDL_RenderPresent(ren);
            continue;
        }

        {
            int view_w = status_view_w(&sbar, win_w);
            float cx = (float)view_w * 0.5f;
            float cy = (float)win_h * 0.5f;
            const char *tname = NULL;
            int tland = 0;
            if (land_tgt != NULL) {
                tname = land_tgt->spob.name;
                tland = 1;
            } else if (land_near != NULL) {
                tname = land_near->spob.name;
            } else if (nearest != NULL) {
                tname = nearest->spob.name;
            }

            SDL_SetRenderDrawColor(ren, 4, 6, 14, 255);
            SDL_RenderClear(ren);

            /*
             * When landed, PE shows only the port dialog (no flight view).
             * Drawing stellars+land boxes under the spaceport PICT leaks through
             * the PICT's transparent wells — so skip the world entirely here.
             */
            if (mode == MODE_LANDED && landed != NULL) {
                draw_landed_overlay(ren, view_w, win_h, landed, &player, land_tex,
                                    land_screen, hub_sel, hub_n, hub_ids,
                                    &outfit_shop, &ship_shop, misn_offers,
                                    misn_offer_count, misn_offer_sel, &missions,
                                    &store, &pui, &pilot, trade_sel,
                                    pilot.credits, pilot.free_mass, &world.syst,
                                    &galaxy);
            } else {
                /* Nebula first (holes transparent → deep space), then stars. */
                if (nebu_tex != NULL) {
                    draw_nebula(ren, nebu_tex, nebu_w, nebu_h, view_w, win_h,
                                cam_x, cam_y);
                }
                draw_stars(ren, view_w, win_h, player.body.x, player.body.y);
                draw_stellars(ren, &world, cam_x, cam_y, view_w, win_h,
                              land_near ? land_near : nearest, land_tgt);

                if (mode == MODE_SPACE || mode == MODE_HYPER) {
                    int ni;
                    draw_npcs(ren, &traffic, cam_x, cam_y, scale);
                    if (mode == MODE_SPACE) {
                        draw_shots(ren, &combat, cam_x, cam_y);
                        for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
                            if (traffic.npcs[ni].alive) {
                                draw_shots(ren, &traffic.npcs[ni].combat, cam_x,
                                           cam_y);
                            }
                        }
                        draw_fx(ren, &traffic, cam_x, cam_y);
                    }
                    if (mode == MODE_SPACE && player.has_glow &&
                        player.body.thrust != 0) {
                        draw_engine_glow(ren, &player.glow, player.glow_w,
                                         player.glow_h, frame, cx, cy, scale);
                    }
                    if (tex != NULL) {
                        SDL_Rect dst;
                        dst.w = player.sprite.width * scale;
                        dst.h = player.sprite.height * scale;
                        dst.x = (int)cx - dst.w / 2;
                        dst.y = (int)cy - dst.h / 2;
                        SDL_RenderCopy(ren, tex, NULL, &dst);
                    }
                }

                if (mode == MODE_HYPER) {
                    draw_hyper_map(ren, view_w, win_h, &world.syst, &hyper);
                }
            }

            draw_status_bar(ren, &sbar, win_w, win_h, &world, &traffic, &vitals,
                            &combat, &pilot, player.cls.name, tname, tland,
                            player.body.x, player.body.y);
        }

        SDL_RenderPresent(ren);
    }

done:
    port_ui_free(&pui);
    status_bar_free(&sbar);
    if (tex != NULL) {
        SDL_DestroyTexture(tex);
    }
    if (nebu_tex != NULL) {
        SDL_DestroyTexture(nebu_tex);
    }
    if (land_tex != NULL) {
        SDL_DestroyTexture(land_tex);
    }
    if (ren != NULL) {
        SDL_DestroyRenderer(ren);
    }
    if (win != NULL) {
        SDL_DestroyWindow(win);
    }
    SDL_Quit();
    nov_traffic_free(&traffic);
    nov_combat_free(&combat);
    game_ship_clear(&player);
    nov_world_clear(&world);
    nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
    nov_store_free(&store);
    return rc;
}
