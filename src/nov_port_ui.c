#include "nov_map.h"
#include "nov_legal.h"
#include "nov_port_ui.h"
#include "nov_bits.h"
#include "nov_desc_expand.h"
#include "nov_font.h"
#include "nov_pict.h"
#include "nov_rmap.h"
#include "nov_strl.h"
#include "nov_junk.h"
#include "nov_playerinfo.h"
#include "nov_rank.h"
#include "nov_oops.h"
#include "nov_trade.h"
#include "nov_rle.h"
#include "nov_rnd.h"
#include "nov_spob.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* Local aliases so extracted code keeps short names. */
typedef nov_port_dlg port_dlg;
typedef nov_port_ui port_ui;
typedef nov_bar_gamble bar_gamble;


/*
 * Wrap a decoded image as a renderer texture.
 *
 * PE: none — SDL plumbing; PE blits out of a Mac GWorld.
 */
static SDL_Texture *port_image_texture(SDL_Renderer *ren, const nov_image *img)
{
    SDL_Surface *surf;
    SDL_Texture *tex;
    if (img == NULL || img->pixels == NULL) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)img->pixels, img->width, img->height, 32, img->width * 4,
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
/*
 * Spaceport service slots (1-based DITL 1000). PE's draw and hit-test walk
 * a fixed 7-entry table: left column Bar / Mission BBS / Trade Center, right
 * column Shipyard / Outfitter / Recharge / Leave. Item 13 exists in the
 * resource but no PE code ever touches it, and item 1's rect sits below the
 * 517-pixel window, so Leave is item 12 rather than item 1.
 *
 * Each service owns its item outright — the PE never re-flows the hub,
 * so a stellar that has no shipyard still leaves item 9 where it is and
 * draws it greyed.
 */
static const int k_spob_leave_item = 12;

/*
 * Which DITL item each service lives in, or -1 for one we do not draw.
 *
 * PE: FUN_004a0220 — match, the fixed seven-entry table it walks.
 */
static int spob_item_for_hub(int id)
{
    switch (id) {
    case HUB_BAR:
        return 11;
    case HUB_MISSIONS:
        return 10;
    case HUB_TRADE:
        return 7;
    case HUB_SHIPYARD:
        return 9;
    case HUB_OUTFIT:
        return 8;
    case HUB_RECHARGE:
        return 4;
    case HUB_LEAVE:
        return k_spob_leave_item;
    default:
        return -1;
    }
}

/*
 * Last-resort button label when STR# 150 did not load.
 *
 * PE: none — PE indexes the string list unconditionally (004a0220).
 */
static const char *hub_name(int id)
{
    switch (id) {
    case HUB_LEAVE: return "Leave";
    case HUB_OUTFIT: return "Outfit";
    case HUB_SHIPYARD: return "Shipyard";
    case HUB_BAR: return "Bar";
    case HUB_MISSIONS: return "Missions";
    case HUB_TRADE: return "Trade";
    default: return "?";
    }
}

/*
 * One sprite frame as a texture.
 *
 * PE: none — SDL plumbing.
 */
static SDL_Texture *frame_texture(SDL_Renderer *ren, const nov_sprite *sp, int frame)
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






/*
 * Drop a three-slice panel's textures.
 *
 * PE: FUN_00442510's teardown loop over DAT_007742d8 — close.
 */
static void slice_panel_free(nov_slice_panel *sp)
{
    if (sp == NULL) {
        return;
    }
    if (sp->top != NULL) {
        SDL_DestroyTexture(sp->top);
    }
    if (sp->mid != NULL) {
        SDL_DestroyTexture(sp->mid);
    }
    if (sp->bot != NULL) {
        SDL_DestroyTexture(sp->bot);
    }
    memset(sp, 0, sizeof(*sp));
}

/*
 * Drop a dialog's chrome texture and forget it.
 *
 * PE: none — SDL teardown; PE disposes the Mac dialog record.
 */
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

/*
 * Drop every dialog and the shared button art.
 *
 * PE: none — we hold the dialogs open for the session; PE builds and
 * disposes each one around its modal loop.
 */
void nov_port_ui_free(port_ui *p)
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
    port_dlg_free(&p->escorts);
    port_dlg_free(&p->shipinfo);
    port_dlg_free(&p->shipinfo_plain);
    port_dlg_free(&p->plunder);
    port_dlg_free(&p->comm);
    port_dlg_free(&p->desc_dlg);
    slice_panel_free(&p->offer_art);
    slice_panel_free(&p->brief_art);
    if (p->btn_c_l) { SDL_DestroyTexture(p->btn_c_l); p->btn_c_l = NULL; }
    if (p->btn_c_m) { SDL_DestroyTexture(p->btn_c_m); p->btn_c_m = NULL; }
    if (p->btn_c_r) { SDL_DestroyTexture(p->btn_c_r); p->btn_c_r = NULL; }
    if (p->btn_g_l) { SDL_DestroyTexture(p->btn_g_l); p->btn_g_l = NULL; }
    if (p->btn_g_m) { SDL_DestroyTexture(p->btn_g_m); p->btn_g_m = NULL; }
    if (p->btn_g_r) { SDL_DestroyTexture(p->btn_g_r); p->btn_g_r = NULL; }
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
    {
        int i;

        for (i = 0; i < NOV_PORT_GRID_CELLS; i++) {
            if (p->cell_tex[i]) {
                SDL_DestroyTexture(p->cell_tex[i]);
            }
        }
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

/*
 * Decode a PICT into an opaque texture, for chrome and picture wells.
 *
 * PE: FUN_004b9050 [PictLoad] — close, PE keeps a Mac picture handle;
 * we force alpha because the decoder punches nebula-style holes in dark
 * pixels, which is wrong for UI art.
 */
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
    tex = port_image_texture(ren, &img);
    if (out_w) {
        *out_w = img.width;
    }
    if (out_h) {
        *out_h = img.height;
    }
    nov_image_free(&img);
    return tex;
}

/*
 * Load one dialog: DLOG bounds, DITL items and the chrome PICT.
 *
 * PE: FUN_004cf760 [NewDialogFromRes] — close, PE takes draw and filter
 * procs at the same time and loads the PICT separately.
 */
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
    d->bg = port_image_texture(ren, &img);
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

/*
 * Load a dialog whose chrome is not a single PICT: DLOG bounds and DITL
 * items only. The pictless offer (DLOG 1016) and the generic briefing
 * (DLOG 3003) are dressed from three-slice art instead.
 *
 * PE: FUN_004cf760 [NewDialogFromRes] — close; the PE loads its slice
 * PICTs separately too (FUN_00442510 / FUN_004982a0).
 */
static int port_dlg_load_nopict(port_dlg *d,
                                const nov_store *store,
                                nov_i16 dlog_id)
{
    if (d == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    port_dlg_free(d);
    if (nov_dlog_load(&d->dlog, store, dlog_id) != NOV_OK) {
        return NOV_ERR_NOTFOUND;
    }
    if (nov_ditl_load(&d->ditl, store, dlog_id) != NOV_OK) {
        return NOV_ERR_NOTFOUND;
    }
    d->dlog_id = dlog_id;
    d->pict_id = -1;
    d->loaded = 1;
    return NOV_OK;
}

/*
 * Load one three-slice panel's art.
 *
 * PE: FUN_00442510 loads 0x2149-0x214b, FUN_004982a0 0x214c-0x214e —
 * close.
 */
static void slice_panel_load(nov_slice_panel *sp,
                             SDL_Renderer *ren,
                             const nov_store *store,
                             nov_i16 top_id,
                             nov_i16 mid_id,
                             nov_i16 bot_id)
{
    int w = 0;

    if (sp == NULL) {
        return;
    }
    slice_panel_free(sp);
    sp->top = load_pict_tex(ren, store, top_id, &w, &sp->top_h);
    if (w > sp->w) {
        sp->w = w;
    }
    sp->mid = load_pict_tex(ren, store, mid_id, &w, &sp->mid_h);
    if (w > sp->w) {
        sp->w = w;
    }
    sp->bot = load_pict_tex(ren, store, bot_id, &w, &sp->bot_h);
    if (w > sp->w) {
        sp->w = w;
    }
}

/*
 * Draw a three-slice panel into a rect: upper strip at the top, lower
 * strip pinned to the bottom, the middle band cropped to the space
 * between. Falls back to a flat panel when the art is missing, so a
 * fixture-only build still shows a window.
 *
 * PE: FUN_00447680 [MisnOfferDraw] pictless arm / FUN_00499870 — close,
 * the slice placement; the PE clips the middle rather than scaling and
 * so do we (vertically; width scales with the fitted window).
 */
static void draw_slice_panel(SDL_Renderer *ren,
                             const nov_slice_panel *sp,
                             const SDL_Rect *panel)
{
    int top_h;
    int bot_h;

    if (ren == NULL || panel == NULL || panel->w < 2 || panel->h < 2) {
        return;
    }
    if (sp == NULL || sp->top == NULL || sp->mid == NULL || sp->bot == NULL ||
        sp->w <= 0 || sp->top_h <= 0 || sp->mid_h <= 0 || sp->bot_h <= 0) {
        SDL_SetRenderDrawColor(ren, 12, 18, 32, 240);
        SDL_RenderFillRect(ren, (const SDL_Rect *)panel);
        SDL_SetRenderDrawColor(ren, 120, 140, 180, 255);
        SDL_RenderDrawRect(ren, (const SDL_Rect *)panel);
        return;
    }
    /* Slice heights follow the horizontal fit, as the whole window does. */
    top_h = (sp->top_h * panel->w) / sp->w;
    bot_h = (sp->bot_h * panel->w) / sp->w;
    if (top_h + bot_h > panel->h) {
        top_h = panel->h / 2;
        bot_h = panel->h - top_h;
    }
    {
        SDL_Rect dst;

        dst.x = panel->x;
        dst.y = panel->y;
        dst.w = panel->w;
        dst.h = top_h;
        SDL_RenderCopy(ren, sp->top, NULL, &dst);
        dst.y = panel->y + panel->h - bot_h;
        dst.h = bot_h;
        SDL_RenderCopy(ren, sp->bot, NULL, &dst);
        dst.y = panel->y + top_h;
        dst.h = panel->h - top_h - bot_h;
        if (dst.h > 0) {
            SDL_Rect src;
            int need;

            /* Crop the band to the height the window needs (PE clips). */
            need = (dst.h * sp->w) / (panel->w > 0 ? panel->w : 1);
            src.x = 0;
            src.y = 0;
            src.w = sp->w;
            src.h = need > 0 && need <= sp->mid_h ? need : sp->mid_h;
            SDL_RenderCopy(ren, sp->mid, &src, &dst);
        }
    }
}

/*
 * Preload every port dialog once.
 *
 * PE: none — PE opens each dialog only while it is on screen; we hold
 * them all so a frame never blocks on the resource fork.
 */
int nov_port_ui_load_all(port_ui *p, SDL_Renderer *ren, const nov_store *store)
{
    int i;
    int n_ok = 0;
    if (p == NULL) {
        return NOV_ERR_ARG;
    }
    nov_port_ui_free(p);
    for (i = 0; i < NOV_DITL_MAX_ITEMS; i++) {
        p->item_hub[i] = -1;
    }
    (void)nov_strl_load(&p->btn_labels, store, NOV_STR_BUTTONS);
    if (port_dlg_load(&p->spaceport, ren, store, NOV_DLOG_SPACEPORT,
                      NOV_PICT_SPACEPORT) == NOV_OK) {
        n_ok++;
    }
    (void)port_dlg_load(&p->map, ren, store, NOV_DLOG_MAP, NOV_PICT_MAP);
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
    /*
     * The offer we show is always the pictless DLOG 1016 variant (no
     * mission-picture parsing yet), whose chrome is the 8521-8523
     * slices — PICT 8528 belongs to DLOG 1020 and is not loaded.
     */
    if (port_dlg_load_nopict(&p->offer, store, NOV_DLOG_OFFER) == NOV_OK) {
        n_ok++;
    }
    slice_panel_load(&p->offer_art, ren, store, NOV_PICT_OFFER_TOP,
                     NOV_PICT_OFFER_MID, NOV_PICT_OFFER_BOT);
    /* Generic text/briefing dialog: DLOG 3003 over the 8524-8526 slices. */
    if (port_dlg_load_nopict(&p->desc_dlg, store, NOV_DLOG_DESC) == NOV_OK) {
        n_ok++;
    }
    slice_panel_load(&p->brief_art, ren, store, NOV_PICT_BRIEF_TOP,
                     NOV_PICT_BRIEF_MID, NOV_PICT_BRIEF_BOT);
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
    /* PE FUN_00446150 escort fleet dialog */
    if (port_dlg_load(&p->escorts, ren, store, NOV_DLOG_ESCORTS,
                      NOV_PICT_ESCORTS) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->shipinfo, ren, store, NOV_DLOG_SHIPINFO,
                      NOV_PICT_SHIPINFO) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->shipinfo_plain, ren, store,
                      NOV_DLOG_SHIPINFO_PLAIN,
                      NOV_PICT_SHIPINFO_PLAIN) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->plunder, ren, store, NOV_DLOG_PLUNDER,
                      NOV_PICT_PLUNDER) == NOV_OK) {
        n_ok++;
    }
    if (port_dlg_load(&p->comm, ren, store, NOV_DLOG_COMM, NOV_PICT_COMM) ==
        NOV_OK) {
        n_ok++;
    }
    p->escort_sel = 0;
    p->btn_l = load_pict_tex(ren, store, 7500, &p->btn_lw, &p->btn_h);
    p->btn_m = load_pict_tex(ren, store, 7501, &p->btn_mw, NULL);
    p->btn_r = load_pict_tex(ren, store, 7502, &p->btn_rw, NULL);
    /* The click and grey rows: PICT 7503-05 and 7506-08. */
    p->btn_c_l = load_pict_tex(ren, store, 7503, NULL, NULL);
    p->btn_c_m = load_pict_tex(ren, store, 7504, NULL, NULL);
    p->btn_c_r = load_pict_tex(ren, store, 7505, NULL, NULL);
    p->btn_g_l = load_pict_tex(ren, store, 7506, NULL, NULL);
    p->btn_g_m = load_pict_tex(ren, store, 7507, NULL, NULL);
    p->btn_g_r = load_pict_tex(ren, store, 7508, NULL, NULL);
    p->bar_can_hire = 1;
    if (p->btn_m != NULL && p->btn_h <= 0) {
        int th = 0;
        SDL_QueryTexture(p->btn_m, NULL, NULL, NULL, &th);
        p->btn_h = th;
    }
    p->offer_return = LAND_MISSIONS;
    memset(&p->gmb, 0, sizeof(p->gmb));
    p->gmb.pick = -1;
    p->gmb.house = -1;
    printf("Port UI: loaded %d dialogs (DLOG+DITL+PICT)  STR# %d labels=%d  "
           "btns %s  gamble=%s news=%s escorts=%s\n",
           n_ok, NOV_STR_BUTTONS, p->btn_labels.count,
           (p->btn_l && p->btn_m && p->btn_r) ? "7500-02" : "fallback",
           p->gamble.loaded ? "ok" : "no", p->news.loaded ? "ok" : "no",
           p->escorts.loaded ? "ok" : "no");
    return n_ok > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * Map the available hub services onto spaceport DITL slots, left column
 * then right, and clamp the selection to the new list. The hub list is
 * rebuilt mid-visit — recharging to full drops the Recharge entry — so a
 * selection past the new end has to be pulled back here.
 *
 * PE: FUN_004a0220 — match, its fixed seven-entry table: every service
 * keeps its own DITL rect whether or not the stellar offers it.
 */
void nov_port_ui_bind_hub(port_ui *p, const int *hub_ids, int hub_n,
                          int *hub_sel)
{
    int i;

    /*
     * The list is a fixed seven now, so a selection can only fall off
     * the end when there is no list at all — which is what a harness
     * hands in.
     */
    if (hub_sel != NULL && *hub_sel >= hub_n) {
        *hub_sel = hub_n > 0 ? hub_n - 1 : 0;
    }
    if (p == NULL) {
        return;
    }
    for (i = 0; i < NOV_DITL_MAX_ITEMS; i++) {
        p->item_hub[i] = -1;
    }
    for (i = 0; i < hub_n; i++) {
        int item = spob_item_for_hub(hub_ids[i]);

        if (item > 0 && item - 1 < NOV_DITL_MAX_ITEMS) {
            p->item_hub[item - 1] = hub_ids[i];
        }
    }
}

/*
 * Fit a dialog to the window. Size comes from the DLOG rect only: DITL
 * items are allowed to sit outside it (bar items 4/6/8-10, the
 * spaceport's off-window pseudo-items) and are not part of the chrome.
 *
 * PE: none — PE's window is the DLOG rect at 1:1; the fit-to-view scale
 * is ours.
 */
void nov_port_dlg_layout(port_dlg *d, int view_w, int view_h)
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

/*
 * 1 when a DITL item's centre falls inside the DLOG frame, i.e. it is
 * drawn chrome rather than an off-window pseudo-item.
 *
 * PE: none — PE hardcodes which items each dialog draws (the bar's mask
 * is inside FUN_004a2810); we derive it from the rect.
 */
int nov_port_dlg_item_in_frame(const port_dlg *d, int item1)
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

/*
 * Screen rect of a 1-based DITL item under the current layout.
 *
 * PE: FUN_004cf960 [GetDialogItem] — close, PE hands back the rect in
 * window coordinates; we map it through the fit scale.
 */
void nov_port_dlg_item_rect(const port_dlg *d, int item1, SDL_Rect *r)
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

/*
 * Topmost DITL item under the cursor, or 0.
 *
 * PE: none — the Mac Dialog Manager hit-tests for PE; each screen's
 * filter proc then maps the item to an action (spaceport: FUN_0049fe10).
 */
int nov_port_dlg_hit(const port_dlg *d, int mx, int my)
{
    int i;
    if (d == NULL || !d->loaded) {
        return 0;
    }
    for (i = d->ditl.count; i >= 1; i--) {
        SDL_Rect r;

        /*
         * Do NOT gate on the DITL enabled flag here. EV Nova draws its
         * dialog controls as custom userItems and hit-tests their rects
         * in its own filter procs; the Mac Dialog Manager's
         * report-only-enabled rule never governs them. The whole "Single
         * Mission" DITL 1016 is disabled userItems, so gating on the flag
         * made every click — Accept and Cancel included — a dead miss.
         * The callers already act only on the button ordinals, so a hit
         * on a static text or picture well is a harmless no-op.
         */
        nov_port_dlg_item_rect(d, i, &r);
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
 * Draw a dialog's PICT into its DLOG rect. dim_alpha 0 means no backdrop
 * dim, which is what the base spaceport wants; submenus dim lightly so
 * the landing screen still reads behind the float.
 *
 * PE: FUN_004b9070 [DrawPictInRect] — close, PE blits to the DLOG rect
 * and has no dim at all; ours exists because our submenus float over a
 * live spaceport instead of covering it.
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
    nov_port_dlg_layout(d, view_w, view_h);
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

/*
 * Keep one decoded picture around for the picture wells.
 *
 * PE: none — a texture cache; PE holds the Mac picture handle in a
 * global.
 */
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

/*
 * Blit the cached preview into a well, letterboxed.
 *
 * PE: none — SDL plumbing.
 */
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

/* PE FUN_0047b7a0('PICT', id): does the picture resource exist at all? */
static int port_pict_exists(const nov_store *store, nov_i16 id)
{
    nov_type t;

    if (store == NULL) {
        return 0;
    }
    memcpy(t.bytes, "PICT", 4);
    return nov_store_find(store, &t, id) != NULL;
}

/*
 * First visible index of a shop grid window holding `selected`. The PE
 * keeps a persistent row base (DAT_007d4baa) that its arrows move by 4;
 * we derive an equivalent row-aligned base from the selection so the
 * selected cell stays in the middle rows of the window.
 *
 * PE: FUN_0048ea70 / FUN_0049f3f0 — close, their 4-by-5 window.
 */
int nov_port_grid_first(int selected, int count)
{
    int row = selected / NOV_PORT_GRID_COLS;
    int rows_total = (count + NOV_PORT_GRID_COLS - 1) / NOV_PORT_GRID_COLS;
    int first_row = row - NOV_PORT_GRID_ROWS / 2;

    if (first_row > rows_total - NOV_PORT_GRID_ROWS) {
        first_row = rows_total - NOV_PORT_GRID_ROWS;
    }
    if (first_row < 0) {
        first_row = 0;
    }
    return first_row * NOV_PORT_GRID_COLS;
}

/*
 * One shop-grid cell icon, cached per visible slot.
 *
 * PE: FUN_00497b70 — close, the PE's per-pict cache handle keyed the
 * same way (pict id per cell).
 */
static SDL_Texture *port_cell_ensure(port_ui *p,
                                     SDL_Renderer *ren,
                                     const nov_store *store,
                                     int slot,
                                     nov_i16 pict_id,
                                     int *out_w,
                                     int *out_h)
{
    if (p == NULL || slot < 0 || slot >= NOV_PORT_GRID_CELLS) {
        return NULL;
    }
    if (p->cell_tex[slot] == NULL || p->cell_id[slot] != pict_id) {
        if (p->cell_tex[slot] != NULL) {
            SDL_DestroyTexture(p->cell_tex[slot]);
            p->cell_tex[slot] = NULL;
        }
        p->cell_id[slot] = pict_id;
        p->cell_w[slot] = 0;
        p->cell_h[slot] = 0;
        if (pict_id >= 128 && store != NULL && ren != NULL) {
            p->cell_tex[slot] = load_pict_tex(ren, store, pict_id,
                                              &p->cell_w[slot],
                                              &p->cell_h[slot]);
        }
    }
    if (out_w != NULL) {
        *out_w = p->cell_w[slot];
    }
    if (out_h != NULL) {
        *out_h = p->cell_h[slot];
    }
    return p->cell_tex[slot];
}

/*
 * One cell of the 4-by-5 shop grid: the icon centred, an optional count
 * top-right, the (short) name centred on the cell's bottom edge, a cell
 * frame, and a highlight frame when selected.
 *
 * PE: FUN_00490c70 / FUN_004948b0 — close, their per-cell draw; the
 * PE's two-line name split is a single clipped line here.
 */
static void port_grid_cell(SDL_Renderer *ren,
                           port_ui *p,
                           const nov_store *store,
                           const SDL_Rect *cell,
                           int slot,
                           nov_i16 pict_id,
                           const char *name,
                           int count,
                           int selected)
{
    SDL_Texture *tex;
    int tw = 0;
    int th = 0;

    tex = port_cell_ensure(p, ren, store, slot, pict_id, &tw, &th);
    if (tex != NULL && tw > 0 && th > 0) {
        SDL_Rect dst;
        float sc = (float)(cell->w - 6) / (float)tw;
        float sy = (float)(cell->h - 18) / (float)th;

        if (sy < sc) {
            sc = sy;
        }
        if (sc > 1.0f) {
            sc = 1.0f;
        }
        dst.w = (int)((float)tw * sc);
        dst.h = (int)((float)th * sc);
        dst.x = cell->x + (cell->w - dst.w) / 2;
        dst.y = cell->y + (cell->h - 14 - dst.h) / 2;
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
        SDL_RenderCopy(ren, tex, NULL, &dst);
    }
    /* Owned count top-right (PE: y = top+12, right-aligned inset 3). */
    if (count > 0) {
        char num[16];
        int w;

        snprintf(num, sizeof(num), "%d", count);
        w = nov_font_text_w(num, 1);
        SDL_SetRenderDrawColor(ren, 255, 220, 120, 255);
        nov_font_draw(ren, cell->x + cell->w - w - 3, cell->y + 3, num, 1);
    }
    /*
     * Name centred on the bottom edge. A ShortName may carry a literal
     * backslash-n; the PE's FUN_0046e6d0 splits it there and draws two
     * lines (baselines bottom-14 and bottom-3), one line at bottom-6
     * otherwise.
     */
    if (name != NULL && name[0] != '\0') {
        char l1[64];
        char l2[64];
        const char *nl = strstr(name, "\\n");
        int w;

        SDL_SetRenderDrawColor(ren, 230, 235, 245, 255);
        if (nl != NULL) {
            size_t n1 = (size_t)(nl - name);

            if (n1 >= sizeof(l1)) {
                n1 = sizeof(l1) - 1;
            }
            memcpy(l1, name, n1);
            l1[n1] = '\0';
            snprintf(l2, sizeof(l2), "%s", nl + 2);
            w = nov_font_text_w(l1, 1);
            nov_font_draw_clip(ren, cell->x + (cell->w - w) / 2,
                               cell->y + cell->h - 2 * NOV_FONT_CELL_H - 3,
                               l1, 1, cell->x + 2, cell->y, cell->w - 4,
                               cell->h);
            w = nov_font_text_w(l2, 1);
            nov_font_draw_clip(ren, cell->x + (cell->w - w) / 2,
                               cell->y + cell->h - NOV_FONT_CELL_H - 1, l2,
                               1, cell->x + 2, cell->y, cell->w - 4,
                               cell->h);
        } else {
            w = nov_font_text_w(name, 1);
            if (w > cell->w - 4) {
                w = cell->w - 4;
            }
            nov_font_draw_clip(ren, cell->x + (cell->w - w) / 2,
                               cell->y + cell->h - NOV_FONT_CELL_H - 2, name,
                               1, cell->x + 2, cell->y, cell->w - 4,
                               cell->h);
        }
    }
    SDL_SetRenderDrawColor(ren, 90, 100, 120, 255);
    SDL_RenderDrawRect(ren, cell);
    if (selected) {
        SDL_Rect s = *cell;

        /* The PE frames the selected cell in the hilite colour. */
        SDL_SetRenderDrawColor(ren, 200, 60, 60, 255);
        SDL_RenderDrawRect(ren, &s);
        s.x += 1;
        s.y += 1;
        s.w -= 2;
        s.h -= 2;
        SDL_RenderDrawRect(ren, &s);
    }
}

/* Rect of one grid cell inside the list well. */
static void port_grid_cell_rect(const SDL_Rect *list, int cell, SDL_Rect *r)
{
    int col = cell % NOV_PORT_GRID_COLS;
    int row = cell / NOV_PORT_GRID_COLS;

    r->w = list->w / NOV_PORT_GRID_COLS;
    r->h = list->h / NOV_PORT_GRID_ROWS;
    r->x = list->x + col * r->w;
    r->y = list->y + row * r->h;
}

/*
 * Draw a three-slice button into a rect, label centred, middle slice
 * tiled at its native height rather than stretched. The mode picks the
 * art row: bright (PICT 7500-02), click (7503-05) or grey (7506-08) —
 * and NOV_PORT_BTN_ERASE draws nothing at all, which is how the
 * spaceport removes a button rather than disabling it.
 *
 * PE: FUN_004a3340 [DrawButton] — match, its three modes.
 */
void nov_port_draw_slice_btn(SDL_Renderer *ren,
                             const nov_port_ui *pui,
                             const SDL_Rect *r,
                             const char *label,
                             int mode)
{
    SDL_Texture *tl;
    SDL_Texture *tm;
    SDL_Texture *tr;
    int have_row;

    if (r == NULL || r->w < 4 || r->h < 4) {
        return;
    }
    if (mode < 0) {
        return; /* -2: restored from the background; no button at all */
    }
    tl = pui != NULL ? pui->btn_l : NULL;
    tm = pui != NULL ? pui->btn_m : NULL;
    tr = pui != NULL ? pui->btn_r : NULL;
    have_row = 0;
    if (pui != NULL && mode == NOV_PORT_BTN_HILITE && pui->btn_c_l != NULL &&
        pui->btn_c_m != NULL && pui->btn_c_r != NULL) {
        tl = pui->btn_c_l;
        tm = pui->btn_c_m;
        tr = pui->btn_c_r;
        have_row = 1;
    }
    if (pui != NULL && mode == NOV_PORT_BTN_GREY && pui->btn_g_l != NULL &&
        pui->btn_g_m != NULL && pui->btn_g_r != NULL) {
        tl = pui->btn_g_l;
        tm = pui->btn_g_m;
        tr = pui->btn_g_r;
        have_row = 1;
    }
    if (pui != NULL && tl != NULL && tm != NULL && tr != NULL &&
        pui->btn_lw > 0 && pui->btn_mw > 0 && pui->btn_rw > 0) {
        int mid_w = r->w - pui->btn_lw - pui->btn_rw;
        SDL_Rect dl, dm, dr;
        int x = r->x;
        /* Pin height to native PICT 7500–08 (25px); do not stretch. */
        int bh = (pui->btn_h > 0) ? pui->btn_h : r->h;
        int y = r->y + (r->h - bh) / 2;
        if (bh > r->h) {
            y = r->y;
            bh = r->h;
        }
        if (mid_w < 1) {
            mid_w = 1;
        }
        dl.x = x;
        dl.y = y;
        dl.w = pui->btn_lw;
        dl.h = bh;
        dm.x = x + pui->btn_lw;
        dm.y = y;
        dm.w = mid_w;
        dm.h = bh;
        dr.x = dm.x + mid_w;
        dr.y = y;
        dr.w = pui->btn_rw;
        dr.h = bh;
        SDL_SetTextureBlendMode(tl, SDL_BLENDMODE_BLEND);
        SDL_SetTextureBlendMode(tm, SDL_BLENDMODE_BLEND);
        SDL_SetTextureBlendMode(tr, SDL_BLENDMODE_BLEND);
        /* Colour mods only stand in when the real art row is missing. */
        if (!have_row && mode == NOV_PORT_BTN_HILITE) {
            SDL_SetTextureColorMod(tl, 180, 255, 180);
            SDL_SetTextureColorMod(tm, 180, 255, 180);
            SDL_SetTextureColorMod(tr, 180, 255, 180);
        } else if (!have_row && mode == NOV_PORT_BTN_GREY) {
            SDL_SetTextureColorMod(tl, 120, 120, 120);
            SDL_SetTextureColorMod(tm, 120, 120, 120);
            SDL_SetTextureColorMod(tr, 120, 120, 120);
        } else {
            SDL_SetTextureColorMod(tl, 255, 255, 255);
            SDL_SetTextureColorMod(tm, 255, 255, 255);
            SDL_SetTextureColorMod(tr, 255, 255, 255);
        }
        SDL_RenderCopy(ren, tl, NULL, &dl);
        /* Tile middle slice at native height only. */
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
                tile.h = bh;
                {
                    SDL_Rect src;
                    src.x = 0;
                    src.y = 0;
                    src.w = tw;
                    src.h = pui->btn_h > 0 ? pui->btn_h : bh;
                    SDL_RenderCopy(ren, tm, &src, &tile);
                }
                mx += pui->btn_mw;
            }
        }
        SDL_RenderCopy(ren, tr, NULL, &dr);
    } else {
        if (mode == NOV_PORT_BTN_HILITE) {
            SDL_SetRenderDrawColor(ren, 70, 130, 90, 230);
        } else if (mode == NOV_PORT_BTN_GREY) {
            SDL_SetRenderDrawColor(ren, 40, 42, 48, 210);
        } else {
            SDL_SetRenderDrawColor(ren, 30, 36, 48, 210);
        }
        SDL_RenderFillRect(ren, r);
        SDL_SetRenderDrawColor(ren, mode == 1 ? 180 : 120,
                               mode == 1 ? 220 : 160, mode == 1 ? 160 : 100,
                               255);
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
        if (mode == NOV_PORT_BTN_GREY) {
            SDL_SetRenderDrawColor(ren, 140, 140, 148, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 240, 240, 250, 255);
        }
        nov_font_draw_clip(ren, tx, ty, label, 1, r->x, r->y, r->w, r->h);
    }
}

/*
 * Draw a button into a DITL item's rect.
 *
 * PE: none — a wrapper that resolves the rect first.
 */
static void port_dlg_draw_btn(SDL_Renderer *ren,
                              const port_ui *pui,
                              const port_dlg *d,
                              int item1,
                              const char *label,
                              int selected)
{
    SDL_Rect r;
    nov_port_dlg_item_rect(d, item1, &r);
    nov_port_draw_slice_btn(ren, pui, &r, label, selected);
}


/*
 * Screen click → hub action, or -1.
 *
 * PE: FUN_0049fe10 [SpaceportHitTest] — subset, PE also tracks the press
 * (redrawing the button hilited while it is held, un-hiliting on drag
 * off, returning -1 if released elsewhere) and refuses a disabled button
 * rather than never drawing one.
 */
int nov_port_ui_click_hub(const port_ui *p, int mx, int my)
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
        nov_port_dlg_item_rect(&p->spaceport, i + 1, &r);
        if (mx >= r.x && mx < r.x + r.w && my >= r.y && my < r.y + r.h) {
            return p->item_hub[i];
        }
    }
    return -1;
}

/*
 * STR# 150 index for a hub service.
 *
 * PE: FUN_004a0220 [SpaceportButtonsDraw] — match, its per-button index
 * table.
 */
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

/*
 * Whether the hub list says this service is offered here.
 *
 * PE: none — the PE reads its availability straight off the spöb at
 * draw time; we carry the answer alongside the id list.
 */
static int hub_on_for(const int *ids, const int *on, int n, int id)
{
    int k;

    for (k = 0; k < n; k++) {
        if (ids[k] == id) {
            return on[k];
        }
    }
    return 1;
}

/*
 * The landed hub: chrome, landscape well (item 5), description well
 * (item 6) and the service buttons.
 *
 * PE: FUN_00492c40 [SpaceportDraw] — subset, PE also draws the stellar
 * name into item 3 and hands the buttons to FUN_004a0220, which paints
 * all seven in fixed rects with the unavailable ones greyed.
 */
static void draw_port_spaceport(SDL_Renderer *ren,
                                port_ui *p,
                                int view_w,
                                int view_h,
                                SDL_Texture *landscape,
                                const nov_stellar *st,
                                const char *landing_desc,
                                int pressed_hub,
                                const int *hub_ids,
                                const int *hub_on,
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
        nov_port_dlg_item_rect(d, 5, &lr);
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
        nov_port_dlg_item_rect(d, 6, &well);
        if (well.w > 20 && well.h > 20) {
            SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
            (void)nov_font_draw_wrapped(ren, well.x + 6, well.y + 6, well.w - 12,
                                        well.h - 12, landing_desc, 1);
        }
    }

    for (i = 0; i < d->ditl.count; i++) {
        int hub = p->item_hub[i];
        const char *lab;
        if (hub < 0) {
            continue;
        }
        lab = nov_strl_get(&p->btn_labels, hub_btn_str(hub));
        if (lab[0] == '\0') {
            lab = hub_name(hub);
        }
        /*
         * FUN_004a0220 passes -2 for a service this stellar does not
         * offer: the rect is restored from the background and NO
         * button is drawn — not a greyed one. And the only hilite is
         * the button under the held mouse; the PE has no persistent
         * selection.
         */
        if (hub_on != NULL && !hub_on_for(hub_ids, hub_on, hub_n, hub)) {
            port_dlg_draw_btn(ren, p, d, i + 1, lab, NOV_PORT_BTN_ERASE);
        } else {
            port_dlg_draw_btn(ren, p, d, i + 1, lab,
                              hub == pressed_hub ? NOV_PORT_BTN_HILITE
                                                 : NOV_PORT_BTN_NORMAL);
        }
    }

    /*
     * FUN_00492c40 draws the stellar's name into DITL item 3 in its own
     * face; the item used to be blank here.
     */
    {
        SDL_Rect nm;

        nov_port_dlg_item_rect(d, 3, &nm);
        if (nm.w > 4 && st != NULL) {
            SDL_SetRenderDrawColor(ren, 235, 225, 200, 255);
            nov_font_draw_clip(ren, nm.x + 2, nm.y + 2, st->spob.name, 2,
                               nm.x, nm.y, nm.w, nm.h);
        }
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Outfitter — DLOG 1002 over PICT 8502: the 4-by-5 icon grid (item 5),
 * description well, picture well (PICT 6000 + index), and the stats
 * block (item 9) with its four rows and the status line at +0x5d.
 *
 * PE: FUN_00490c70 [OutfitShopDraw] — close, the draw proc FUN_0048ea70
 * hands to the dialog; the PE's two-line cell-name split is a single
 * clipped line here. The grey the PE computes per row is
 * nov_port_outfit_can_buy (00491950); the buy action runs it.
 */
static void draw_port_outfit(SDL_Renderer *ren,
                             port_ui *p,
                             int view_w,
                             int view_h,
                             const nov_port_outfit_list *outfits,
                             const nov_store *store,
                             const nov_bits *bits,
                             const nov_pilot *pilot)
{
    port_dlg *d;
    SDL_Rect list;
    SDL_Rect desc_r;
    int i;
    int show;
    int start;
    nov_desc desc;
    char line[96];
    char expanded[NOV_DESC_MAX];
    nov_desc_ctx dctx;

    if (p == NULL || !p->outfit.loaded || outfits == NULL || outfits->count <= 0) {
        return;
    }
    d = &p->outfit;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    nov_port_dlg_item_rect(d, NOV_OUT_LIST, &list);
    nov_port_dlg_item_rect(d, NOV_OUT_DESC, &desc_r);

    /*
     * The list well is a 4-by-5 GRID of outfit icons, not a text list:
     * PE FUN_00490c70 draws PICT 6000+index in each cell with the
     * owned count top-right and the short name on the bottom edge, and
     * FUN_0048ea70 scrolls the window by rows of 4.
     */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_RenderFillRect(ren, &list);
    start = nov_port_grid_first(outfits->selected, outfits->count);
    show = outfits->count - start;
    if (show > NOV_PORT_GRID_CELLS) {
        show = NOV_PORT_GRID_CELLS;
    }
    for (i = 0; i < show; i++) {
        int idx = start + i;
        const nov_outf *o = &outfits->items[idx];
        SDL_Rect cell;
        int owned = pilot != NULL ? nov_pilot_owned(pilot, o->id) : 0;

        port_grid_cell_rect(&list, i, &cell);
        port_grid_cell(ren, p, store, &cell, i,
                       (nov_i16)(NOV_PICT_OUTF_BASE + ((int)o->id - 128)),
                       o->short_name[0] != '\0' ? o->short_name : o->name,
                       owned, idx == outfits->selected);
    }

    /* Desc in middle well; preview PICT 6000+(id-128) in item 8.
     * Expand Bible {bN}/{G}/{P} dual-strings (PLAY-GAPS R20). */
    memset(&desc, 0, sizeof(desc));
    expanded[0] = '\0';
    if (store != NULL &&
        nov_desc_load(&desc, store,
                      nov_outf_desc_id(outfits->items[outfits->selected].id)) ==
            NOV_OK) {
        nov_desc_ctx_defaults(&dctx);
        dctx.bits = bits;
        (void)nov_desc_expand(expanded, sizeof(expanded), desc.text, &dctx);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
        SDL_RenderFillRect(ren, &desc_r);
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, desc_r.x + 4, desc_r.y + 4,
                                    desc_r.w - 8, desc_r.h - 8,
                                    expanded[0] ? expanded : desc.text, 1);
    }
    {
        SDL_Rect prev;
        nov_i16 pid = (nov_i16)(NOV_PICT_OUTF_BASE +
                                ((int)outfits->items[outfits->selected].id - 128));
        nov_port_dlg_item_rect(d, NOV_OUT_PREVIEW, &prev);
        port_preview_ensure(p, ren, store, pid);
        port_preview_draw(ren, p, &prev);
    }

    /*
     * The PE greys Buy and Sell from its per-selection flags
     * (DAT_007d4c00/01) and the scroll arrows from the window position;
     * our stand-ins are the same facts we can compute here — at-max for
     * Buy, owned-none for Sell, and the list window for the arrows.
     */
    {
        const nov_outf *sel = &outfits->items[outfits->selected];
        int owned = pilot != NULL ? nov_pilot_owned(pilot, sel->id) : 0;
        int buy_grey = sel->max > 0 && owned >= sel->max;

        port_dlg_draw_btn(ren, p, d, NOV_OUT_BUY,
                          nov_strl_get(&p->btn_labels, NOV_BTN_BUY),
                          buy_grey ? NOV_PORT_BTN_GREY
                                   : NOV_PORT_BTN_NORMAL);
        port_dlg_draw_btn(ren, p, d, NOV_OUT_SELL,
                          nov_strl_get(&p->btn_labels, NOV_BTN_SELL),
                          owned > 0 ? NOV_PORT_BTN_NORMAL
                                    : NOV_PORT_BTN_GREY);
    }
    /*
     * The stats block (DITL item 9) — STR# 2002 [215] Item Price, [217]
     * You Have, [216] Item Mass, [218] Available — and the status line
     * (item 3), [219] when the hull will not take another.
     */
    {
        const nov_outf *sel = &outfits->items[outfits->selected];
        SDL_Rect st_r;
        char lbl[48];
        int sy;
        int owned = pilot != NULL ? nov_pilot_owned(pilot, sel->id) : 0;
        struct {
            int idx;
            int val;
        } rows[4];
        int k;

        nov_port_dlg_item_rect(d, NOV_OUT_STATS, &st_r);
        /*
         * [217] "You Have:" is the player's CREDITS and [218]
         * "Available:" the free cargo space in tons; the mass pair is
         * drawn only for an outfit with a Mass at all (FUN_00490c70).
         */
        rows[0].idx = 215;
        rows[0].val = (int)sel->cost;
        rows[1].idx = 217;
        rows[1].val = pilot != NULL ? (int)pilot->credits : 0;
        rows[2].idx = sel->mass > 0 ? 216 : -1;
        rows[2].val = (int)sel->mass;
        rows[3].idx = sel->mass > 0 ? 218 : -1;
        rows[3].val = pilot != NULL ? pilot->free_mass : 0;
        /*
         * PE row layout inside item 9: labels at the box's left edge,
         * values at +0x46, rows at top+0xc/+0x18/+0x30/+0x3c.
         */
        {
            static const int ys[4] = { 0xc, 0x18, 0x30, 0x3c };

            for (k = 0; k < 4; k++) {
                if (rows[k].idx < 0 ||
                    nov_strl_get_one(store, 2002, rows[k].idx, lbl,
                                     sizeof(lbl)) != NOV_OK) {
                    continue;
                }
                sy = st_r.y + ys[k];
                SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
                nov_font_draw_clip(ren, st_r.x + 2, sy, lbl, 1, st_r.x,
                                   st_r.y, st_r.w, st_r.h);
                snprintf(line, sizeof(line), "%d", rows[k].val);
                nov_font_draw_clip(ren, st_r.x + 0x46, sy, line, 1, st_r.x,
                                   st_r.y, st_r.w, st_r.h);
            }
        }
        /*
         * The status line is FOUR-way: at max, [219] with some owned
         * and [220] with none; not at max but too heavy for the free
         * space, [221] / [222] the same way. The PE draws it INSIDE the
         * stats box at top+0x5d (FUN_00490c70), not in item 3.
         */
        {
            int status = 0;

            if (sel->max > 0 && owned >= sel->max) {
                status = owned < 1 ? 220 : 219;
            } else if (sel->mass > 0 && pilot != NULL &&
                       pilot->free_mass < (int)sel->mass) {
                status = owned < 1 ? 222 : 221;
            }
            if (status != 0 &&
                nov_strl_get_one(store, 2002, status, lbl, sizeof(lbl)) ==
                    NOV_OK) {
                SDL_SetRenderDrawColor(ren, 235, 170, 90, 255);
                nov_font_draw_clip(ren, st_r.x + 2, st_r.y + 0x5d, lbl, 1,
                                   st_r.x, st_r.y, st_r.w, st_r.h);
            }
        }
    }

    port_dlg_draw_btn(ren, p, d, NOV_OUT_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    port_dlg_draw_btn(ren, p, d, NOV_OUT_UP, "^",
                      start > 0 ? NOV_PORT_BTN_NORMAL : NOV_PORT_BTN_GREY);
    port_dlg_draw_btn(ren, p, d, NOV_OUT_DN, "v",
                      start + show < outfits->count ? NOV_PORT_BTN_NORMAL
                                                    : NOV_PORT_BTN_GREY);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * The post-accept mission briefing (Bible BriefText) and anything else
 * that is just prose plus an Okay: DLOG 3003 dressed from the 8524-8526
 * "Generic text/briefing" slices, shrunk to the text, an Okay button
 * (STR# 150 [27]) in item 1's rect. The PE dialog draws no title; ours
 * keeps it only in the resource-less fallback box.
 *
 * PE: FUN_004982a0 [DescDialog] — subset, the pictless DLOG 3003 arm
 * with its shrink-to-text pass; the DLOG 3004 picture variant and the
 * scroll arrows (items 5/6) are not carried, so over-long text clips.
 */
void nov_port_ui_draw_brief(SDL_Renderer *ren,
                            nov_port_ui *p,
                            int view_w,
                            int view_h,
                            const char *title,
                            const char *body)
{
    SDL_Rect box;
    SDL_Rect btn;
    const char *okay;
    int tw;

    if (ren == NULL || body == NULL) {
        return;
    }
    okay = p != NULL ? nov_strl_get(&p->btn_labels, NOV_BTN_OKAY) : "Okay";
    if (okay == NULL || okay[0] == '\0') {
        okay = "Okay";
    }
    if (p != NULL && p->desc_dlg.loaded) {
        port_dlg *d = &p->desc_dlg;
        SDL_Rect text;
        SDL_Rect panel;
        int shrink;
        int dy_top;
        int dy_btn;
        int bw;

        nov_port_dlg_layout(d, view_w, view_h);
        nov_port_dlg_item_rect(d, NOV_DSC_TEXT, &text);
        nov_port_dlg_item_rect(d, NOV_DSC_OKAY, &btn);
        panel.x = d->ox;
        panel.y = d->oy;
        panel.w =
            d->sw > 0 ? d->sw : (int)((float)d->dlog.width * d->sx + 0.5f);
        panel.h =
            d->sh > 0 ? d->sh : (int)((float)d->dlog.height * d->sy + 0.5f);

        /* The same shrink-to-text pass as the offer (PE FUN_004982a0). */
        shrink = 0;
        if (text.w > 8) {
            int want = nov_font_wrap_h(text.w, body, 1);
            int min_h = (int)(48.0f * d->sy);

            if (want < min_h) {
                want = min_h;
            }
            shrink = text.h - want - (int)(16.0f * d->sy);
            if (shrink < 0) {
                shrink = 0;
            }
        }
        dy_top = shrink / 2;
        dy_btn = shrink - dy_top;
        panel.y += dy_top;
        panel.h -= shrink;
        text.y += dy_top;
        text.h -= shrink;
        btn.y -= dy_btn;
        /* Okay keeps its centre; width follows the caption, floor 100. */
        bw = nov_font_text_w(okay, 1) + (int)(40.0f * d->sx);
        if (bw < (int)(100.0f * d->sx)) {
            bw = (int)(100.0f * d->sx);
        }
        btn.x = btn.x + btn.w / 2 - bw / 2;
        btn.w = bw;

        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 110);
        {
            SDL_Rect full;

            full.x = 0;
            full.y = 0;
            full.w = view_w;
            full.h = view_h;
            SDL_RenderFillRect(ren, &full);
        }
        draw_slice_panel(ren, &p->brief_art, &panel);
        SDL_SetRenderDrawColor(ren, 200, 212, 230, 255);
        (void)nov_font_draw_wrapped(ren, text.x, text.y, text.w, text.h, body,
                                    1);
        nov_port_draw_slice_btn(ren, p, &btn, okay, NOV_PORT_BTN_NORMAL);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        return;
    }

    box.w = (view_w * 3) / 4;
    box.h = (view_h * 3) / 5;
    box.x = (view_w - box.w) / 2;
    box.y = (view_h - box.h) / 2;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 10, 14, 26, 236);
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, 120, 140, 180, 255);
    SDL_RenderDrawRect(ren, &box);

    if (title != NULL && title[0] != '\0') {
        SDL_SetRenderDrawColor(ren, 225, 235, 250, 255);
        nov_font_draw_clip(ren, box.x + 12, box.y + 10, title, 2, box.x, box.y,
                           box.w - 24, 24);
    }
    SDL_SetRenderDrawColor(ren, 200, 212, 230, 255);
    (void)nov_font_draw_wrapped(ren, box.x + 12, box.y + 40, box.w - 24,
                                box.h - 90, body, 1);

    /* Okay is STR# 150 [27]; centred on the panel's bottom edge. */
    tw = nov_font_text_w(okay, 1);
    btn.w = tw + 28;
    btn.h = 22;
    btn.x = box.x + (box.w - btn.w) / 2;
    btn.y = box.y + box.h - btn.h - 12;
    SDL_SetRenderDrawColor(ren, 60, 24, 24, 255);
    SDL_RenderFillRect(ren, &btn);
    SDL_SetRenderDrawColor(ren, 190, 90, 90, 255);
    SDL_RenderDrawRect(ren, &btn);
    SDL_SetRenderDrawColor(ren, 235, 220, 220, 255);
    nov_font_draw(ren, btn.x + 14, btn.y + 7, okay, 1);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Ship-to-ship comms — PE DLOG 1007 over PICT 8511. The hailed ship's
 * reply sits top-left (item 10), its class and status in the box under
 * that (item 12), the three replies stack below (items 3/2/1) and the
 * portrait fills the right half (item 11), which is the PICT 5000+ art
 * the shipyard preview already uses.
 *
 * Status draws green, as the screenshots show; the PE reserves that
 * colour for it and leaves the class line in the ordinary text colour.
 *
 * The button set is not fixed (FUN_004a0bc0). A target whose government
 * carries Flags2 bit 0 — it takes bribes — switches the items from
 * {1,2,3} to {1,4,2}: Offer Bribe appears at item 4 and the Greetings
 * button is not drawn at all. Otherwise the middle button's label
 * follows the target: Request Assistance with no target or by default,
 * Beg For Mercy when it is attacking you, Release for your own escort.
 * Nothing here is ever greyed — the old note claiming the PE greys a
 * disabled button described something it does not do.
 *
 * PE: FUN_0047fb70 [CommDialogDraw] — close, plus FUN_004a0bc0's item
 * selection; PE also fills the ship-identifier static text.
 */
void nov_port_ui_draw_comm(SDL_Renderer *ren,
                           nov_port_ui *p,
                           int view_w,
                           int view_h,
                           const char *msg,
                           const char *klass,
                           const char *status,
                           nov_i16 portrait_pict,
                           int bribeable,
                           int middle_label,
                           const nov_store *store)
{
    port_dlg *d;
    SDL_Rect r;

    if (p == NULL || !p->comm.loaded) {
        return;
    }
    d = &p->comm;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);

    if (portrait_pict >= 128) {
        nov_port_dlg_item_rect(d, NOV_COMM_PORTRAIT, &r);
        port_preview_ensure(p, ren, store, portrait_pict);
        port_preview_draw(ren, p, &r);
    }

    nov_port_dlg_item_rect(d, NOV_COMM_MSG, &r);
    if (msg != NULL && msg[0] != '\0') {
        SDL_SetRenderDrawColor(ren, 225, 235, 250, 255);
        (void)nov_font_draw_wrapped(ren, r.x + 4, r.y + 2, r.w - 8, r.h - 4,
                                    msg, 1);
    }

    nov_port_dlg_item_rect(d, NOV_COMM_IDENT, &r);
    if (klass != NULL && klass[0] != '\0') {
        SDL_SetRenderDrawColor(ren, 210, 220, 235, 255);
        nov_font_draw_clip(ren, r.x + 4, r.y + 4, klass, 1, r.x, r.y, r.w,
                           r.h);
    }
    if (status != NULL && status[0] != '\0') {
        SDL_SetRenderDrawColor(ren, 120, 230, 130, 255);
        nov_font_draw_clip(ren, r.x + 4, r.y + 4 + NOV_FONT_CELL_H + 3, status,
                           1, r.x, r.y, r.w, r.h);
    }

    if (middle_label <= 0) {
        middle_label = NOV_BTN_REQUEST_ASSIST;
    }
    if (bribeable) {
        /* Items {1,4,2}: no Greetings; Offer Bribe joins the stack. */
        port_dlg_draw_btn(ren, p, d, NOV_COMM_BRIBE,
                          nov_strl_get(&p->btn_labels, NOV_BTN_OFFER_BRIBE),
                          0);
    } else {
        port_dlg_draw_btn(ren, p, d, NOV_COMM_GREET,
                          nov_strl_get(&p->btn_labels, NOV_BTN_GREETINGS),
                          0);
    }
    port_dlg_draw_btn(ren, p, d, NOV_COMM_ASSIST,
                      nov_strl_get(&p->btn_labels, middle_label), 0);
    port_dlg_draw_btn(ren, p, d, NOV_COMM_CLOSE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_CLOSE_CHANNEL), 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * The plunder dialog — PE FUN_00482940, DLOG 1011 over PICT 8515.
 *
 * A boarding is a conversation rather than one roll: the panel lists what
 * this ship turned out to be carrying, and each thing you take raises the
 * chance its crew scuttles it under you. Buttons for a category the ship
 * has none of are drawn greyed rather than hidden, which is what the PE
 * does everywhere (see the spaceport hub).
 *
 * Strings are STR# 2002 [109] "Select what to plunder from this ship:",
 * [110] Cargo:, [111] Ammo:, [112] Capture Odds:, [7] Energy:, and the
 * button labels are STR# 150 [40]-[44] with [35] Abort.
 *
 * PE: FUN_00484d30 [PlunderDialogDraw] — subset, the draw proc
 * FUN_00482940 hands to the dialog; PE's danger counter is not shown,
 * only felt.
 */
void nov_port_ui_draw_plunder(SDL_Renderer *ren,
                              nov_port_ui *p,
                              int view_w,
                              int view_h,
                              const nov_board_loot *loot,
                              int capture_pct,
                              const nov_store *store)
{
    port_dlg *d;
    SDL_Rect panel;
    char buf[96];
    char line[160];
    int y;
    int row_h = NOV_FONT_CELL_H + 4;

    if (p == NULL || !p->plunder.loaded || loot == NULL) {
        return;
    }
    d = &p->plunder;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    nov_port_dlg_item_rect(d, NOV_PLN_PANEL, &panel);

    y = panel.y + 2;
    SDL_SetRenderDrawColor(ren, 235, 240, 250, 255);
    if (nov_strl_get_one(store, 2002, 109, buf, sizeof(buf)) == NOV_OK) {
        nov_font_draw_clip(ren, panel.x + 4, y, buf, 1, panel.x, panel.y,
                           panel.w, panel.h);
    }
    y += row_h + 2;
    SDL_SetRenderDrawColor(ren, 200, 215, 235, 255);
    if (nov_strl_get_one(store, 2002, 110, buf, sizeof(buf)) == NOV_OK) {
        snprintf(line, sizeof(line), "%s %d", buf,
                 loot->cargo_type >= 0 ? loot->cargo_qty : 0);
        nov_font_draw_clip(ren, panel.x + 4, y, line, 1, panel.x, panel.y,
                           panel.w, panel.h);
    }
    y += row_h;
    /* STR# 150 [41] is the Credits button label; reused as the row label. */
    snprintf(line, sizeof(line), "%s %d",
             nov_strl_get(&p->btn_labels, NOV_BTN_CREDITS),
             loot->credits > 0 ? loot->credits : 0);
    nov_font_draw_clip(ren, panel.x + 4, y, line, 1, panel.x, panel.y, panel.w,
                       panel.h);
    y += row_h;
    if (nov_strl_get_one(store, 2002, 111, buf, sizeof(buf)) == NOV_OK) {
        snprintf(line, sizeof(line), "%s %d", buf,
                 loot->outfit_id >= 0 ? loot->outfit_count : 0);
        nov_font_draw_clip(ren, panel.x + 4, y, line, 1, panel.x, panel.y,
                           panel.w, panel.h);
    }
    y += row_h;
    if (nov_strl_get_one(store, 2002, 7, buf, sizeof(buf)) == NOV_OK) {
        snprintf(line, sizeof(line), "%s %d", buf, loot->fuel);
        nov_font_draw_clip(ren, panel.x + 4, y, line, 1, panel.x, panel.y,
                           panel.w, panel.h);
    }
    y += row_h;
    if (nov_strl_get_one(store, 2002, 112, buf, sizeof(buf)) == NOV_OK) {
        snprintf(line, sizeof(line), "%s %d%%", buf, capture_pct);
        SDL_SetRenderDrawColor(ren, 235, 240, 250, 255);
        nov_font_draw_clip(ren, panel.x + 4, y, line, 1, panel.x, panel.y,
                           panel.w, panel.h);
    }

    /* An empty category is GREYED, not hilited — these used to pass the
     * unavailability as the selected flag, the exact inverse. */
    port_dlg_draw_btn(ren, p, d, NOV_PLN_ENERGY,
                      nov_strl_get(&p->btn_labels, NOV_BTN_ENERGY),
                      loot->fuel <= 0 ? NOV_PORT_BTN_GREY
                                      : NOV_PORT_BTN_NORMAL);
    port_dlg_draw_btn(ren, p, d, NOV_PLN_CARGO,
                      nov_strl_get(&p->btn_labels, NOV_BTN_CARGO),
                      loot->cargo_type < 0 || loot->cargo_qty <= 0
                          ? NOV_PORT_BTN_GREY
                          : NOV_PORT_BTN_NORMAL);
    port_dlg_draw_btn(ren, p, d, NOV_PLN_AMMO,
                      nov_strl_get(&p->btn_labels, NOV_BTN_AMMO),
                      loot->outfit_id < 0 || loot->outfit_count <= 0
                          ? NOV_PORT_BTN_GREY
                          : NOV_PORT_BTN_NORMAL);
    port_dlg_draw_btn(ren, p, d, NOV_PLN_CREDITS,
                      nov_strl_get(&p->btn_labels, NOV_BTN_CREDITS),
                      loot->credits <= 0 ? NOV_PORT_BTN_GREY
                                         : NOV_PORT_BTN_NORMAL);
    port_dlg_draw_btn(ren, p, d, NOV_PLN_CAPTURE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_CAPTURE_SHIP),
                      capture_pct <= 0 ? NOV_PORT_BTN_GREY
                                       : NOV_PORT_BTN_NORMAL);
    port_dlg_draw_btn(ren, p, d, NOV_PLN_ABORT,
                      nov_strl_get(&p->btn_labels, NOV_BTN_ABORT),
                      NOV_PORT_BTN_NORMAL);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Ship info — the beauty shot over a title bar, a three-column stats
 * block (item 5) and the standard weapons (item 8). Labels are
 * STR# 2002 [229]-[241].
 *
 * PE: FUN_004956a0 [ShipInfoDialog] — subset, PE picks DLOG 1005 over
 * PICT 8506 when the hull has no portrait and 1019 over 8507 when it
 * has; we always use the portrait variant, and PE also shows Length.
 */
static void draw_port_shipinfo(SDL_Renderer *ren,
                               port_ui *p,
                               int view_w,
                               int view_h,
                               const nov_ship_class *cls,
                               const nov_store *store)
{
    port_dlg *d;
    SDL_Rect pic;
    SDL_Rect title;
    SDL_Rect stats;
    SDL_Rect weap;
    char line[320];
    int col_w;
    int row_h = NOV_FONT_CELL_H + 4;
    int i;

    int have_portrait = 0;

    if (p == NULL || cls == NULL) {
        return;
    }
    /*
     * The PE picks the dialog from the LOAD RESULT of the portrait
     * (FUN_004956a0): DLOG 1019 over PICT 8507 when it loads, DLOG 1005
     * over 8506 when it does not — a portrait id that names a missing
     * PICT still falls to the plain variant.
     */
    {
        nov_type t;
        const nov_res_ref *ref = NULL;

        if (store != NULL && nov_type_parse("PICT", &t) == NOV_OK) {
            ref = nov_store_find(store, &t,
                                 (nov_i16)(20000 + (int)cls->id));
        }
        have_portrait = ref != NULL;
    }
    if (have_portrait && p->shipinfo.loaded) {
        d = &p->shipinfo;
        p->shipinfo_plain_active = 0;
    } else if (p->shipinfo_plain.loaded) {
        d = &p->shipinfo_plain;
        p->shipinfo_plain_active = 1;
    } else if (p->shipinfo.loaded) {
        d = &p->shipinfo;
        p->shipinfo_plain_active = 0;
    } else {
        return;
    }
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    nov_port_dlg_item_rect(d, NOV_SINF_PIC, &pic);
    nov_port_dlg_item_rect(d, NOV_SINF_TITLE, &title);
    nov_port_dlg_item_rect(d, NOV_SINF_STATS, &stats);
    nov_port_dlg_item_rect(d, NOV_SINF_WEAPONS, &weap);

    /* Beauty shot: PICT 20000 + id — only the portrait variant has it. */
    if (have_portrait) {
        port_preview_ensure(p, ren, store, (nov_i16)(20000 + (int)cls->id));
        port_preview_draw(ren, p, &pic);
    }

    SDL_SetRenderDrawColor(ren, 235, 240, 250, 255);
    nov_font_draw_clip(ren, title.x + 6, title.y + 4, cls->name, 2, title.x,
                       title.y, title.w, title.h);

    /*
     * Three columns. The PE lays these out from the dialog rect rather
     * than at fixed pixels, so a plug-in that resizes the item still
     * gets a grid.
     */
    col_w = stats.w / 3;
    for (i = 0; i < 3; i++) {
        static const int lbl[3][7] = {
            { 229, 230, 231, 11, 16, 232, 233 },  /* Speed..Turrets */
            /*
             * Space, Cargo, Energy, Mass, Crew. The PE also shows
             * Length ([235], in metres [244]); we do not parse a length
             * field, and showing Mass under both labels would be worse
             * than showing neither.
             */
            { 234, 110, 7, 236, 237, -1, -1 },
            { -1, -1, -1, -1, -1, -1, -1 }
        };
        int r;

        if (i == 2) {
            break;
        }
        for (r = 0; r < 7; r++) {
            char lbuf[48];
            int x = stats.x + i * col_w + 4;
            int y = stats.y + 2 + r * row_h;
            int val = 0;

            if (lbl[i][r] < 0) {
                continue;
            }
            if (nov_strl_get_one(store, 2002, lbl[i][r], lbuf, sizeof(lbuf)) !=
                NOV_OK) {
                continue;
            }
            switch (lbl[i][r]) {
            case 229: val = cls->speed; break;
            case 230: val = cls->accel; break;
            case 231: val = cls->turn; break;
            case 11:  val = cls->shields; break;
            case 16:  val = cls->armor; break;
            case 232: val = cls->max_gun; break;
            case 233: val = cls->max_tur; break;
            case 234: val = cls->free_mass; break;
            case 110: val = cls->cargo < 0 ? -cls->cargo : cls->cargo; break;
            case 7:   val = cls->fuel; break;
            case 236: val = cls->mass; break;
            case 237: val = cls->crew; break;
            default: break;
            }
            snprintf(line, sizeof(line), "%s %d", lbuf, val);
            SDL_SetRenderDrawColor(ren, 200, 215, 235, 255);
            nov_font_draw_clip(ren, x, y, line, 1, stats.x, stats.y, stats.w,
                               stats.h);
        }
    }

    /* Standard weapons: [241] heading, [242] when the hull carries none. */
    {
        char head[48];
        int y = weap.y + 2;
        int any = 0;

        if (nov_strl_get_one(store, 2002, 241, head, sizeof(head)) == NOV_OK) {
            SDL_SetRenderDrawColor(ren, 235, 240, 250, 255);
            nov_font_draw_clip(ren, weap.x + 4, y, head, 1, weap.x, weap.y,
                               weap.w, weap.h);
            y += row_h;
        }
        SDL_SetRenderDrawColor(ren, 200, 215, 235, 255);
        for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
            nov_type tw;
            const nov_res_ref *wref;

            if (cls->weapons[i].weap_id < 128 || cls->weapons[i].count <= 0) {
                continue;
            }
            /* The wëap resource's own name is the display name. */
            (void)nov_type_parse("weap", &tw);
            wref = nov_store_find(store, &tw, cls->weapons[i].weap_id);
            if (wref == NULL) {
                continue;
            }
            snprintf(line, sizeof(line), "%d %s", (int)cls->weapons[i].count,
                     wref->name);
            nov_font_draw_clip(ren, weap.x + 4, y, line, 1, weap.x, weap.y,
                               weap.w, weap.h);
            y += row_h;
            any = 1;
        }
        if (!any &&
            nov_strl_get_one(store, 2002, 242, head, sizeof(head)) == NOV_OK) {
            nov_font_draw_clip(ren, weap.x + 4, y, head, 1, weap.x, weap.y,
                               weap.w, weap.h);
        }
    }

    port_dlg_draw_btn(ren, p, d, NOV_SINF_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Shipyard — DLOG 1004 over PICT 8501: hull list, description, preview,
 * Buy Ship / Info / Done.
 *
 * PE: FUN_004948b0 [ShipyardDraw] — subset, the draw proc FUN_00492f30
 * hands to the dialog; the trade-in line and the scroll state are not
 * drawn.
 */
static void draw_port_shipyard(SDL_Renderer *ren,
                               port_ui *p,
                               int view_w,
                               int view_h,
                               const nov_port_ship_list *ships,
                               const nov_store *store,
                               int trade_in,
                               int credits,
                               const nov_bits *bits,
                               int hire)
{
    port_dlg *d;
    SDL_Rect list;
    SDL_Rect desc_r;
    int i;
    int show;
    int start;
    nov_desc desc;
    char line[96];
    char expanded[NOV_DESC_MAX];
    nov_desc_ctx dctx;

    if (p == NULL || !p->shipyard.loaded || ships == NULL || ships->count <= 0) {
        return;
    }
    d = &p->shipyard;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);
    nov_port_dlg_item_rect(d, NOV_SHY_LIST, &list);
    nov_port_dlg_item_rect(d, NOV_SHY_DESC, &desc_r);

    /*
     * The list well is the same 4-by-5 GRID the outfitter uses: PE
     * FUN_004948b0 draws each hull's shipyard PICT (5000 + index) in a
     * cell with its name on the bottom edge, scrolled by rows of 4.
     */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 200);
    SDL_RenderFillRect(ren, &list);
    start = nov_port_grid_first(ships->selected, ships->count);
    show = ships->count - start;
    if (show > NOV_PORT_GRID_CELLS) {
        show = NOV_PORT_GRID_CELLS;
    }
    for (i = 0; i < show; i++) {
        int idx = start + i;
        const nov_ship_class *c = &ships->items[idx];
        SDL_Rect cell;
        nov_i16 pid = (nov_i16)(NOV_PICT_SHIP_BASE + ((int)c->id - 128));

        /*
         * A variant without its own PICT falls back to another hull's:
         * PE FUN_004aeda0 stores 5000 + the fallback index (+0xa08)
         * when PICT 5000+own is absent. The first same-name hull is
         * that fallback in the shipped data.
         */
        if (!port_pict_exists(store, pid)) {
            int k2;

            for (k2 = 0; k2 < ships->count; k2++) {
                if (k2 != idx &&
                    strcmp(ships->items[k2].name, c->name) == 0) {
                    nov_i16 alt = (nov_i16)(NOV_PICT_SHIP_BASE +
                                            ((int)ships->items[k2].id -
                                             128));

                    if (port_pict_exists(store, alt)) {
                        pid = alt;
                        break;
                    }
                }
            }
        }
        port_grid_cell_rect(&list, i, &cell);
        port_grid_cell(ren, p, store, &cell, i, pid, c->name, 0,
                       idx == ships->selected);
    }

    memset(&desc, 0, sizeof(desc));
    expanded[0] = '\0';
    if (store != NULL &&
        nov_desc_load(&desc, store,
                      nov_ship_desc_id(ships->items[ships->selected].id)) ==
            NOV_OK) {
        nov_desc_ctx_defaults(&dctx);
        dctx.bits = bits;
        (void)nov_desc_expand(expanded, sizeof(expanded), desc.text, &dctx);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
        SDL_RenderFillRect(ren, &desc_r);
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, desc_r.x + 4, desc_r.y + 4,
                                    desc_r.w - 8, desc_r.h - 8,
                                    expanded[0] ? expanded : desc.text, 1);
    }

    {
        SDL_Rect prev;
        const nov_ship_class *sc = &ships->items[ships->selected];
        nov_i16 pid = (nov_i16)(NOV_PICT_SHIP_BASE + ((int)sc->id - 128));

        /* The preview reads the same +0xa0a pict the grid cell does. */
        if (!port_pict_exists(store, pid)) {
            int k2;

            for (k2 = 0; k2 < ships->count; k2++) {
                if (k2 != ships->selected &&
                    strcmp(ships->items[k2].name, sc->name) == 0) {
                    nov_i16 alt = (nov_i16)(NOV_PICT_SHIP_BASE +
                                            ((int)ships->items[k2].id -
                                             128));

                    if (port_pict_exists(store, alt)) {
                        pid = alt;
                        break;
                    }
                }
            }
        }
        nov_port_dlg_item_rect(d, NOV_SHY_PREVIEW, &prev);
        port_preview_ensure(p, ren, store, pid);
        port_preview_draw(ren, p, &prev);
    }

    /*
     * The price block the PE shows before the purchase: [225] "Ship
     * Price:", [226] "Trade-In:" (the current hull plus half of every
     * sellable outfit), and [227] "Final Price:" — the number actually
     * about to be paid.
     */
    {
        SDL_Rect st_r;
        char lbl[48];
        int cost = (int)ships->items[ships->selected].cost;
        struct {
            int idx;
            int val;
        } rows[3];
        int k;
        int sy;

        /*
         * PE rows (FUN_004948b0) inside item 9, labels at the left edge
         * and values at +0x46: [225] Ship Price at +0xc, [226] Trade-In
         * at +0x18, [227] Cost at +0x30, and [217] the player's credits
         * at +0x48.
         */
        static const int buy_ys[4] = { 0xc, 0x18, 0x30, 0x48 };
        /*
         * Hire mode (FUN_004948b0's DAT_007d4bae arm) shows only two
         * rows: [228] "Hiring Price:" — the hull's cost times the double
         * 0.1 at 0x00575950 — at +0xc, and [217] "You Have:" at +0x24.
         */
        static const int hire_ys[4] = { 0xc, 0x24, 0, 0 };
        const int *ys = hire ? hire_ys : buy_ys;
        int nrows = hire ? 2 : 4;
        int vals[4];

        rows[0].idx = hire ? 228 : 225;
        rows[0].val = hire ? (int)((double)cost * 0.1) : cost;
        rows[1].idx = hire ? 217 : 226;
        rows[1].val = hire ? credits : trade_in;
        rows[2].idx = 227;
        rows[2].val = cost - trade_in > 0 ? cost - trade_in : 0;
        nov_port_dlg_item_rect(d, NOV_SHY_STATS, &st_r);
        if (st_r.w < 4) {
            /* No DITL slot: sit under the description well. */
            st_r.x = desc_r.x;
            st_r.y = desc_r.y + desc_r.h + 4;
            st_r.w = desc_r.w;
            st_r.h = 4 * (NOV_FONT_CELL_H + 3) + 4;
        }
        vals[0] = rows[0].val;
        vals[1] = rows[1].val;
        vals[2] = rows[2].val;
        vals[3] = credits;
        for (k = 0; k < nrows; k++) {
            int idx2 = k < 3 ? rows[k].idx : 217;

            if (nov_strl_get_one(store, 2002, idx2, lbl,
                                 sizeof(lbl)) != NOV_OK) {
                snprintf(lbl, sizeof(lbl), "%s",
                         k == 0   ? (hire ? "Hiring Price:" : "Ship Price:")
                         : k == 1 ? (hire ? "You Have:" : "Trade-In:")
                         : k == 2 ? "Final Price:"
                                  : "You Have:");
            }
            sy = st_r.y + ys[k];
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            nov_font_draw_clip(ren, st_r.x + 2, sy, lbl, 1, st_r.x, st_r.y,
                               st_r.w, st_r.h);
            snprintf(line, sizeof(line), "%d", vals[k]);
            nov_font_draw_clip(ren, st_r.x + 0x46, sy, line, 1, st_r.x,
                               st_r.y, st_r.w, st_r.h);
        }
    }

    /*
     * Item 1's caption is conditional — nov_pe_row_shipyard's
     * NOV_PE_CAPTION_HIRE_ESCORT: "Buy Ship" buying, "Hire Escort"
     * hiring (STR# 150 [4] and [13]).
     */
    port_dlg_draw_btn(ren, p, d, NOV_SHY_BUY,
                      nov_strl_get(&p->btn_labels,
                                   hire ? NOV_BTN_HIRE : NOV_BTN_BUY_SHIP),
                      0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_DONE,
                      nov_strl_get(&p->btn_labels, NOV_BTN_DONE), 0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_INFO,
                      nov_strl_get(&p->btn_labels, NOV_BTN_INFO), 0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_UP, "^", 0);
    port_dlg_draw_btn(ren, p, d, NOV_SHY_DN, "v", 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * A briefing has to name the planet the mission will actually send you
 * to, and the offer list has already worked that out. This dresses an
 * offer as the minimal active record misn_fill_desc_ctx reads, so both
 * the BBS and the accept dialog quote the resolved destination rather
 * than the band code that chose it.
 *
 * PE: FUN_0043d240 — match, the offer slot it fills at DAT_00776b04 and
 * the briefing reads back.
 */
static const nov_misn_active *offer_as_active(const nov_misn_offer *o,
                                              nov_misn_active *tmp)
{
    if (o == NULL || tmp == NULL) {
        return NULL;
    }
    memset(tmp, 0, sizeof(*tmp));
    tmp->used = 1;
    tmp->travel_spob = o->travel_spob;
    tmp->return_spob = o->return_spob;
    tmp->cargo_type = o->cargo_type;
    tmp->cargo_qty = o->cargo_qty;
    return tmp;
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

/*
 * Mission BBS — DLOG 1006 over PICT 8505: offer list (item 2), title
 * (item 5) and briefing (item 4).
 *
 * PE: FUN_00441620 [MissionBBSDraw] — subset, the draw proc for the
 * dialog FUN_0043c470 opens; PE's list is a real scrolling control.
 */
static void draw_port_missions(SDL_Renderer *ren,
                               port_ui *p,
                               int view_w,
                               int view_h,
                               const nov_misn_offer *offers,
                               int offer_count,
                               int offer_sel,
                               const nov_misn_log *missions,
                               const nov_store *store,
                               const nov_calendar *cal)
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

    /*
     * The header bar (item 8) and the date (item 11), which the PE draws
     * before anything else: FUN_00441620 puts STR# 2002 [0x167] "The
     * following missions are available here:" at (item8.left,
     * item8.top + 0xc) and the FormatDate string (FUN_00468450, our
     * nov_calendar_format) at (item11.left, item11.bottom) in a dimmer
     * colour of its own (DAT_00733b5c vs DAT_00733b50).
     */
    {
        SDL_Rect hdr;
        char buf[96];

        nov_port_dlg_item_rect(d, NOV_MIS_HEADER, &hdr);
        if (hdr.w > 4 &&
            nov_strl_get_one(store, 2002, 359, buf, sizeof(buf)) == NOV_OK) {
            SDL_SetRenderDrawColor(ren, 225, 232, 245, 255);
            nov_font_draw_clip(ren, hdr.x + 2, hdr.y + 2, buf, 1, hdr.x,
                               hdr.y, hdr.w, hdr.h);
        }
        nov_port_dlg_item_rect(d, NOV_MIS_DATE, &hdr);
        if (hdr.w > 4 && cal != NULL) {
            buf[0] = '\0';
            (void)nov_calendar_format(cal, store, buf, sizeof(buf));
            if (buf[0] != '\0') {
                SDL_SetRenderDrawColor(ren, 150, 156, 168, 255);
                nov_font_draw_clip(ren, hdr.x + 2,
                                   hdr.y + hdr.h - NOV_FONT_CELL_H - 1, buf,
                                   1, hdr.x, hdr.y, hdr.w, hdr.h);
            }
        }
    }
    nov_port_dlg_item_rect(d, NOV_MIS_LIST, &list);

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
                /* The PE's list hilite is the same red the buttons use. */
                SDL_SetRenderDrawColor(ren, 150, 20, 20, 255);
                SDL_RenderFillRect(ren, &row);
            }
            /* The PE lists the mission NAME alone; pay is in the brief. */
            snprintf(line, sizeof(line), "%.90s", offers[idx].def.name);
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
            nov_port_dlg_item_rect(d, NOV_MIS_TITLE, &title_r);
            nov_port_dlg_item_rect(d, NOV_MIS_TEXT, &text_r);
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 180);
            if (title_r.w > 4) {
                SDL_RenderFillRect(ren, &title_r);
            }
            if (text_r.w > 4) {
                SDL_RenderFillRect(ren, &text_r);
            }
            snprintf(line, sizeof(line), "%.95s", offers[offer_sel].def.name);
            SDL_SetRenderDrawColor(ren, 235, 242, 250, 255);
            if (title_r.w > 4) {
                /* The PE sets a LARGER face for the title well. */
                nov_font_draw_clip(ren, title_r.x + 4, title_r.y + 2, line, 2,
                                   title_r.x, title_r.y, title_r.w, title_r.h);
            }
            memset(&desc, 0, sizeof(desc));
            expanded[0] = '\0';
            if (store != NULL &&
                nov_desc_load(&desc, store,
                              nov_misn_desc_id(offers[offer_sel].def.id)) ==
                    NOV_OK) {
                {
                    nov_misn_active oa;

                    misn_fill_desc_ctx(&ctx, &offers[offer_sel].def,
                                       offer_as_active(&offers[offer_sel],
                                                       &oa),
                                       store, NULL, NULL);
                }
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

    /*
     * The BBS button row is {1: Accept, 7: Leave} — nov_pe_row_bbs, from
     * FUN_004a1290's table, captions 25 and 0 (STR# 150 [26] and [1]).
     * Item 7 was captioned "Done", which is a different string.
     */
    port_dlg_draw_btn(ren, p, d, NOV_MIS_ACCEPT,
                      nov_strl_get(&p->btn_labels, NOV_BTN_ACCEPT), 0);
    port_dlg_draw_btn(ren, p, d, NOV_MIS_CANCEL,
                      nov_strl_get(&p->btn_labels, NOV_BTN_LEAVE), 0);
    if (missions != NULL && missions->active_count > 0) {
        snprintf(line, sizeof(line), "Active: %d", missions->active_count);
        SDL_SetRenderDrawColor(ren, 220, 210, 140, 255);
        nov_font_draw(ren, d->ox + 8, d->oy + d->sh - 16, line, 1);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Trade Center — DLOG 1001 over PICT 8510: six commodity rows from
 * item 4, then the status line (item 15).
 *
 * PE: FUN_0048d6f0 [TradeCenterDraw] — subset, the draw proc for the
 * dialog FUN_0048c730 opens; PE names each row from STR# 4000/4002 and
 * spells the price level out in words.
 */
static void draw_port_trade(SDL_Renderer *ren,
                            port_ui *p,
                            int view_w,
                            int view_h,
                            const nov_spob *spob,
                            const nov_pilot *pilot,
                            int trade_sel,
                            const nov_oops_table *oops,
                            const nov_junk_table *junk_tbl,
                            int junk_bought_row,
                            int junk_sold_row,
                            const nov_store *store)
{
    port_dlg *d;
    int t;
    char line[160];
    SDL_Rect status;

    if (p == NULL || !p->trade.loaded || spob == NULL || pilot == NULL) {
        return;
    }
    d = &p->trade;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);

    for (t = 0; t < NOV_CARGO_TYPES; t++) {
        SDL_Rect row;
        int lvl = nov_trade_level(spob, t);
        /* PE gives criminals a thinner spread (FUN_0048c730). */
        int price = nov_trade_unit_price_mult(
            spob, t, pilot->legal, nov_pilot_spob_dominated(pilot, spob->id));
        /* A running disaster prices the row at base + delta (öops). */
        const nov_oops *dis = nov_oops_active_at(oops, spob->id, t);
        int item1 = NOV_TRD_ROW0 + t;

        price = nov_oops_price_override(oops, spob->id, t, price);
        nov_port_dlg_item_rect(d, item1, &row);
        if (row.w < 4) {
            continue;
        }
        if (t == trade_sel) {
            SDL_SetRenderDrawColor(ren, 40, 70, 110, 230);
            SDL_RenderFillRect(ren, &row);
        }
        /*
         * The PE names each row from STR# 4000 and writes the level as
         * a word — [201] Low / [202] Med / [203] High — not an
         * abbreviation and a bracketed letter.
         */
        {
            char cname[48];

            if (store == NULL ||
                nov_strl_get_one(store, 4000, t + 1, cname, sizeof(cname)) !=
                    NOV_OK ||
                cname[0] == '\0') {
                snprintf(cname, sizeof(cname), "%s", nov_trade_name(t));
            }
            if (lvl == 0) {
                snprintf(line, sizeof(line), "%s  —", cname);
                SDL_SetRenderDrawColor(ren, 100, 100, 110, 255);
            } else if (dis != NULL) {
                /*
                 * The öops resource's name replaces the level while
                 * the disaster runs ("A minor drought").
                 */
                snprintf(line, sizeof(line), "%s  %d cr  hold %d  %.40s",
                         cname, price, pilot->cargo[t], dis->name);
                SDL_SetRenderDrawColor(ren, 240, 210, 150, 255);
            } else {
                char lw[24];

                if (store == NULL ||
                    nov_strl_get_one(store, 2002,
                                     lvl == 1 ? 201 : (lvl == 4 ? 203 : 202),
                                     lw, sizeof(lw)) != NOV_OK) {
                    snprintf(lw, sizeof(lw), "%s",
                             lvl == 1 ? "Low" : (lvl == 4 ? "High" : "Med"));
                }
                snprintf(line, sizeof(line), "%s  %d cr  hold %d  %s", cname,
                         price, pilot->cargo[t], lw);
                SDL_SetRenderDrawColor(ren, 220, 230, 240, 255);
            }
        }
        nov_font_draw_clip(ren, row.x + 4, row.y + 2, line, 1, row.x, row.y,
                           row.w - 4, row.h);
    }

    /*
     * The seated jünk pair under the six standard rows (PE rows 6/7):
     * bought-here sells dear at base × spread, sold-here buys cheap at
     * base ÷ spread; both truncate.
     */
    if (junk_tbl != NULL) {
        float spread = nov_trade_mult(
            spob->government == -1 ? 0 : pilot->legal,
            nov_pilot_spob_dominated(pilot, spob->id));
        int jr;

        for (jr = 0; jr < 2; jr++) {
            int rec = jr == 0 ? junk_bought_row : junk_sold_row;
            SDL_Rect row;

            if (rec < 0 || rec >= NOV_JUNK_MAX || !junk_tbl->loaded[rec]) {
                continue;
            }
            nov_port_dlg_item_rect(d, jr == 0 ? NOV_TRD_JROW0 : NOV_TRD_JROW1,
                                   &row);
            if (row.w < 4) {
                continue;
            }
            if (trade_sel == 6 + jr) {
                SDL_SetRenderDrawColor(ren, 40, 70, 110, 230);
                SDL_RenderFillRect(ren, &row);
            }
        {
            char lw[24];

            /* [204] "Higher" for the row this port sells dear, [205]
             * "Lower" for the one it buys cheap. */
            if (store == NULL ||
                nov_strl_get_one(store, 2002, jr == 0 ? 204 : 205, lw,
                                 sizeof(lw)) != NOV_OK) {
                snprintf(lw, sizeof(lw), "%s",
                         jr == 0 ? "Higher" : "Lower");
            }
            snprintf(line, sizeof(line), "%s  %d cr  hold %d  %s",
                     junk_tbl->def[rec].name,
                     nov_junk_price(junk_tbl->def[rec].base_price, spread,
                                    jr == 0),
                     (int)pilot->junk[rec], lw);
        }
            SDL_SetRenderDrawColor(ren, 220, 230, 240, 255);
            nov_font_draw_clip(ren, row.x + 4, row.y + 2, line, 1, row.x,
                               row.y, row.w - 4, row.h);
        }
    }

    nov_port_dlg_item_rect(d, NOV_TRD_STATUS, &status);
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

/*
 * Resolve a stellar's display name.
 *
 * PE: none — PE reads the name out of the spöb runtime record (+0x48);
 * we go back to the resource.
 */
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
        snprintf(buf, buf_sz, "%.*s", (int)buf_sz - 1, ref->name);
    } else {
        snprintf(buf, buf_sz, "stellar %d", (int)id);
    }
}

/*
 * Fill the desc-expansion context from a mission and the pilot's ship.
 *
 * PE: FUN_004444f0 [ExpandDescTags] — subset, the mission-side tags
 * only; the rank and player tags are elsewhere.
 */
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
    /*
     * <DL> the deadline and <SN> the special ship's name — both only
     * meaningful once the mission is running, which is when the PE has
     * them too. 69 CE briefings write <DL>, 43 write <SN>.
     */
    if (act != NULL) {
        if (act->deadline_day >= 0) {
            static char dl[64];
            nov_calendar dcal;

            nov_calendar_init(&dcal);
            dcal.day = act->deadline_day;
            (void)nov_calendar_format(&dcal, store, dl, sizeof(dl));
            ctx->deadline = dl;
        }
        if (act->ship_name[0] != '\0') {
            ctx->special_ship = act->ship_name;
        }
    }
    ctx->cargo_qty = act != NULL ? act->cargo_qty : (int)m->cargo_qty;
    if (m->cargo_type >= 0 && m->cargo_type < NOV_CARGO_TYPES) {
        ctx->cargo_type = nov_trade_name((int)m->cargo_type);
    } else if (m->cargo_type >= 128) {
        nov_type t;
        const nov_res_ref *ref;
        (void)nov_type_parse("junk", &t);
        ref = store ? nov_store_find(store, &t, m->cargo_type) : NULL;
        if (ref && ref->name[0]) {
            snprintf(ct, sizeof(ct), "%.63s", ref->name);
            if (ct[0] == '*') {
                /* Bible: * = quantityless name */
                ctx->cargo_type = ct + 1;
            } else {
                ctx->cargo_type = ct;
            }
        }
    }
}

/*
 * A custom Bible AcceptButton/RefuseButton caption only counts when it
 * opens with a letter; anything else falls back to the stock label.
 *
 * PE: FUN_00442510 — match, its first-character tolower a..z gate.
 */
static int offer_caption_ok(const char *s)
{
    unsigned char c;

    if (s == NULL || s[0] == '\0') {
        return 0;
    }
    c = (unsigned char)s[0] | 0x20u;
    return c >= (unsigned char)'a' && c <= (unsigned char)'z';
}

/*
 * See nov_port_ui.h. This is the PE's open-time DITL mutation pass for
 * DLOG 1016: caption choice, button widths, the single centred Okay for
 * a can't-refuse mission, and the vertical shrink to the offer text.
 *
 * PE: FUN_00442510 [MisnOfferDialog] — close (the layout pass only; the
 * modal loop and its map/info/escort side doors live in the caller and
 * are subset there).
 */
int nov_port_ui_offer_layout(nov_port_ui *p,
                             int view_w,
                             int view_h,
                             const nov_misn *m,
                             const char *text,
                             SDL_Rect *panel_r,
                             SDL_Rect *text_r,
                             char *yes,
                             size_t yes_sz,
                             char *no,
                             size_t no_sz)
{
    port_dlg *d;
    SDL_Rect r1;
    SDL_Rect r2;
    SDL_Rect r6;
    SDL_Rect r3;
    SDL_Rect panel;
    int refusable;
    int shrink;
    int dy_top;
    int dy_btn;
    int bw;
    char ybuf[64];
    char nbuf[64];

    if (p != NULL) {
        p->off_hit_valid = 0;
    }
    if (p == NULL || m == NULL || !p->offer.loaded) {
        return -1;
    }
    d = &p->offer;
    nov_port_dlg_layout(d, view_w, view_h);
    refusable = nov_misn_can_refuse(m);

    /*
     * Captions: the mission's own words when they pass the PE's gate,
     * else STR# 150 [50]"Yes"/[51]"No" — or [27]"Okay" alone when the
     * mission cannot be refused (PE indexes 0x32/0x33/0x1b, 1-based).
     */
    snprintf(ybuf, sizeof(ybuf), "%s",
             offer_caption_ok(m->accept_button)
                 ? m->accept_button
                 : nov_strl_get(&p->btn_labels,
                                refusable ? NOV_BTN_YES : NOV_BTN_OKAY));
    snprintf(nbuf, sizeof(nbuf), "%s",
             offer_caption_ok(m->refuse_button)
                 ? m->refuse_button
                 : nov_strl_get(&p->btn_labels, NOV_BTN_NO));
    if (yes != NULL && yes_sz > 0) {
        snprintf(yes, yes_sz, "%s", ybuf);
    }
    if (no != NULL && no_sz > 0) {
        snprintf(no, no_sz, "%s", nbuf);
    }

    nov_port_dlg_item_rect(d, NOV_OFF_ACCEPT, &r1);
    nov_port_dlg_item_rect(d, NOV_OFF_REFUSE, &r2);
    nov_port_dlg_item_rect(d, NOV_OFF_OKAY, &r6);
    nov_port_dlg_item_rect(d, NOV_OFF_TEXT, &r3);
    panel.x = d->ox;
    panel.y = d->oy;
    panel.w = d->sw > 0 ? d->sw : (int)((float)d->dlog.width * d->sx + 0.5f);
    panel.h = d->sh > 0 ? d->sh : (int)((float)d->dlog.height * d->sy + 0.5f);

    /*
     * Vertical shrink (PE, pictless arm): the window gives back the
     * text box's slack less a 16px margin, the text never dropping
     * under 48px, and items 1/2/6 slide up by all of it. The PE then
     * moves its window down by 0.3×shrink from the fixed DLOG origin
     * (the double at 00575518); our base layout centres the window in
     * the view instead, so the recentre here is 0.5×shrink.
     */
    shrink = 0;
    if (text != NULL && r3.w > 8) {
        int want = nov_font_wrap_h(r3.w, text, 1);
        int min_h = (int)(48.0f * d->sy);

        if (want < min_h) {
            want = min_h;
        }
        shrink = r3.h - want - (int)(16.0f * d->sy);
        if (shrink < 0) {
            shrink = 0;
        }
    }
    dy_top = shrink / 2;
    dy_btn = shrink - dy_top;
    panel.y += dy_top;
    panel.h -= shrink;
    r3.y += dy_top;
    r3.h -= shrink;
    r1.y -= dy_btn;
    r2.y -= dy_btn;
    r6.y -= dy_btn;

    /*
     * Button widths: the wider caption plus 40, floored at 100 (virtual
     * pixels; scaled with the window). Accept keeps its left edge and
     * grows right, Refuse keeps its right edge and grows left, the
     * single Okay stays centred on item 6's midpoint.
     */
    bw = nov_font_text_w(ybuf, 1);
    if (refusable) {
        int nw = nov_font_text_w(nbuf, 1);

        if (nw > bw) {
            bw = nw;
        }
    }
    bw += (int)(40.0f * d->sx);
    if (bw < (int)(100.0f * d->sx)) {
        bw = (int)(100.0f * d->sx);
    }
    if (refusable) {
        r1.w = bw;
        r2.x = r2.x + r2.w - bw;
        r2.w = bw;
        p->off_yes_r = r1;
        p->off_no_r = r2;
    } else {
        r6.x = r6.x + r6.w / 2 - bw / 2;
        r6.w = bw;
        p->off_yes_r = r6;
        memset(&p->off_no_r, 0, sizeof(p->off_no_r));
    }
    p->off_two = refusable ? 1 : 0;
    p->off_hit_valid = 1;
    if (panel_r != NULL) {
        *panel_r = panel;
    }
    if (text_r != NULL) {
        *text_r = r3;
    }
    return refusable ? 1 : 0;
}

/*
 * See nov_port_ui.h.
 *
 * PE: FUN_004a1670 [OfferButtonTrack] — subset; only the button rects
 * answer, so the disabled userItems around them (the old topmost-first
 * DITL walk let item 6's rect eat half of both buttons) cannot swallow
 * a click.
 */
int nov_port_ui_offer_hit(const nov_port_ui *p, int mx, int my)
{
    if (p == NULL || !p->off_hit_valid) {
        return 0;
    }
    if (mx >= p->off_yes_r.x && mx < p->off_yes_r.x + p->off_yes_r.w &&
        my >= p->off_yes_r.y && my < p->off_yes_r.y + p->off_yes_r.h) {
        return NOV_OFF_ACCEPT;
    }
    if (p->off_two && mx >= p->off_no_r.x &&
        mx < p->off_no_r.x + p->off_no_r.w && my >= p->off_no_r.y &&
        my < p->off_no_r.y + p->off_no_r.h) {
        return NOV_OFF_REFUSE;
    }
    return 0;
}

/*
 * A single mission offer, with its briefing tokens expanded: the
 * three-slice "Mission offer" panel sized to the text, the offer dësc
 * alone in the text well (the PE draws no title or pay line), and
 * either the Accept/Refuse pair or the single centred Okay.
 *
 * PE: FUN_00447680 [MisnOfferDraw] — close, the pictless DLOG 1016 arm;
 * the DLOG 1020 mission-picture variant and the text scroll arrows
 * (items 9/10, FUN_00499270) are not carried, so over-long text clips.
 */
static void draw_port_offer(SDL_Renderer *ren,
                            port_ui *p,
                            int view_w,
                            int view_h,
                            const nov_misn_offer *off,
                            const nov_store *store,
                            const char *ship_type,
                            const char *ship_name)
{
    nov_desc desc;
    nov_desc_ctx ctx;
    nov_misn_active oa;
    const nov_misn *m = off != NULL ? &off->def : NULL;
    char expanded[NOV_DESC_MAX];
    char yes[64];
    char no[64];
    SDL_Rect panel;
    SDL_Rect text;
    int two;

    if (p == NULL || m == NULL) {
        return;
    }
    memset(&desc, 0, sizeof(desc));
    expanded[0] = '\0';
    if (store != NULL) {
        (void)nov_desc_load(&desc, store, nov_misn_desc_id(m->id));
    }
    misn_fill_desc_ctx(&ctx, m, offer_as_active(off, &oa), store, ship_type,
                       ship_name);
    (void)nov_desc_expand(expanded, sizeof(expanded),
                          desc.text[0] ? desc.text : "(no briefing)", &ctx);

    two = nov_port_ui_offer_layout(p, view_w, view_h, m, expanded, &panel,
                                   &text, yes, sizeof(yes), no, sizeof(no));
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    if (two < 0) {
        /* No dialog resources: keyboard-only fallback box. */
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
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        (void)nov_font_draw_wrapped(ren, text.x + 8, text.y + 8, text.w - 16,
                                    text.h - 40, expanded, 1);
        SDL_SetRenderDrawColor(ren, 180, 220, 160, 255);
        nov_font_draw(ren, text.x + 8, text.y + text.h - 24,
                      "Enter Accept   Esc Refuse", 2);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        return;
    }

    /* Ours: dim the port behind the float (the PE covers it). */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 110);
    {
        SDL_Rect full;
        full.x = 0;
        full.y = 0;
        full.w = view_w;
        full.h = view_h;
        SDL_RenderFillRect(ren, &full);
    }
    draw_slice_panel(ren, &p->offer_art, &panel);
    SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
    (void)nov_font_draw_wrapped(ren, text.x, text.y, text.w, text.h, expanded,
                                1);
    nov_port_draw_slice_btn(ren, p, &p->off_yes_r, yes, NOV_PORT_BTN_NORMAL);
    if (two > 0) {
        nov_port_draw_slice_btn(ren, p, &p->off_no_r, no,
                                NOV_PORT_BTN_NORMAL);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Bar — DLOG 1013 over PICT 8503. What shows: the desc well (item 7),
 * Hire Escort (5), Gamble (2), Holovid (3), Done (1). Items 4 and 6 are
 * always disabled, and 4/6/8-10 sit outside the DLOG height so they
 * never appear on the chrome; 8-10 are the player/map/escorts hit
 * handlers, not bar art.
 *
 * PE: FUN_0047cfe0 [BarRedraw] — subset, PE also draws the person
 * portrait into item 8 of the DLOG 1021 variant, and gates Hire Escort
 * on FUN_00468920 rather than always offering it.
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
    int can_hire = p != NULL ? p->bar_can_hire : 1; /* FUN_00468920 */

    if (p == NULL || !p->bar.loaded || st == NULL) {
        return;
    }
    d = &p->bar;
    (void)offers;
    (void)offer_sel;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 110);

    /* Item 7: bar description well (FUN_0047cfe0 text draw). */
    nov_port_dlg_item_rect(d, NOV_BAR_DESC, &desc_r);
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
        if (!nov_port_dlg_item_in_frame(d, item)) {
            continue;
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
        /* Hire Escort is GREYED, not hidden, when the roster is full. */
        port_dlg_draw_btn(ren, p, d, item, lab,
                          (item == NOV_BAR_HIRE && !can_hire)
                              ? NOV_PORT_BTN_GREY
                              : NOV_PORT_BTN_NORMAL);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Play one round at the bar's table: the wager comes off up front, the
 * house draws one of four cards, and a match pays the wager back four
 * times over. The draw is rerolled whenever it repeats the previous
 * card — and that reroll skips the player's pick too, which is the
 * house's edge in the shipped game.
 *
 * PE: FUN_0047dc50 [GambleDialog] — match, its bet/draw/payout loop;
 * the card art (PICT 8530+) and STR# 2002 [370] phrasing are drawn in
 * our own chrome.
 */
void nov_bar_gamble_play(port_ui *p, nov_pilot *pilot, int face, int bet)
{
    int house;
    if (p == NULL || pilot == NULL || face < 0 || face > 3) {
        return;
    }
    if (bet > pilot->credits) {
        bet = pilot->credits;
    }
    if (bet < 1) {
        snprintf(p->gmb.msg, sizeof(p->gmb.msg),
                 "You are broke — the dealer waves you off.");
        p->gmb.phase = 1;
        p->gmb.pick = -1;
        p->gmb.house = -1;
        return;
    }
    pilot->credits -= bet;
    house = nov_rnd(4);
    if (house == p->gmb.last) {
        do {
            do {
                house = nov_rnd(4);
            } while (house == p->gmb.last);
        } while (house == face);
    }
    p->gmb.last = house;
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

/*
 * The gambling table — DLOG 1023 over PICT 8529.
 *
 * PE: FUN_0047e1e0 [GambleDraw] — subset, the card art is not drawn.
 */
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

/*
 * Escort roster — DLOG 1012 over PICT 8517: Done (item 1), the list
 * (item 2) and Dismiss (item 5).
 *
 * PE: FUN_00446e00 [EscortDialogDraw] — subset, the draw proc
 * FUN_00446150 hands to the dialog; PE's roster is a list control and
 * shows each escort's status.
 */
static void draw_port_escorts(SDL_Renderer *ren,
                              port_ui *p,
                              int view_w,
                              int view_h,
                              const nov_escort_fleet *fleet)
{
    port_dlg *d;
    SDL_Rect list_r;
    SDL_Rect done_r;
    SDL_Rect dis_r;
    char line[96];
    int y;
    int n;
    int i;

    if (p == NULL) {
        return;
    }
    if (p->escorts.loaded) {
        d = &p->escorts;
        port_dlg_draw_chrome(ren, d, view_w, view_h, 160);
        nov_port_dlg_item_rect(d, NOV_ESC_LIST, &list_r);
        nov_port_dlg_item_rect(d, NOV_ESC_DONE, &done_r);
        nov_port_dlg_item_rect(d, NOV_ESC_DISMISS, &dis_r);
    } else {
        /* Fallback panel if PICT missing */
        list_r.w = 360;
        list_r.h = 140;
        list_r.x = (view_w - list_r.w) / 2;
        list_r.y = (view_h - list_r.h) / 2;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 12, 18, 32, 245);
        SDL_RenderFillRect(ren, &list_r);
        done_r = list_r;
        done_r.y = list_r.y + list_r.h - 30;
        done_r.h = 24;
        done_r.w = 80;
        done_r.x = list_r.x + 20;
        dis_r = done_r;
        dis_r.x = list_r.x + list_r.w - 100;
        d = NULL;
        (void)d;
    }

    SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
    nov_font_draw(ren, list_r.x + 6, list_r.y - 14, "Escorts (DLOG 1012)", 1);
    y = list_r.y + 4;
    n = 0;
    if (fleet == NULL || fleet->count <= 0) {
        SDL_SetRenderDrawColor(ren, 180, 180, 180, 255);
        nov_font_draw(ren, list_r.x + 8, y, "(none hired)", 1);
    } else {
        for (i = 0; i < NOV_ESCORT_MAX; i++) {
            if (!fleet->slots[i].used) {
                continue;
            }
            snprintf(line, sizeof(line), "%s%s  #%d",
                     (n == p->escort_sel) ? "> " : "  ",
                     fleet->slots[i].name, (int)fleet->slots[i].ship_id);
            if (n == p->escort_sel) {
                SDL_SetRenderDrawColor(ren, 255, 230, 120, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
            }
            nov_font_draw(ren, list_r.x + 8, y, line, 1);
            y += NOV_FONT_CELL_H + 2;
            n++;
        }
    }
    nov_port_draw_slice_btn(ren, p, &done_r, "Done", 0);
    nov_port_draw_slice_btn(ren, p, &dis_r, "Dismiss", 0);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Holovid news — DLOG 1014 over its PICT.
 *
 * PE: FUN_0047d370 [HolovidDraw] — subset, DITL 1014 is empty in CE
 * data, so the Done strip here is synthesized.
 */
static void draw_port_news(SDL_Renderer *ren,
                           port_ui *p,
                           int view_w,
                           int view_h,
                           const char *head,
                           const char *text,
                           const nov_store *store,
                           nov_i16 news_pict)
{
    port_dlg *d;

    if (p == NULL || !p->news.loaded) {
        return;
    }
    d = &p->news;
    port_dlg_draw_chrome(ren, d, view_w, view_h, 140);
    /*
     * Holovid: the owning government's NewsPic behind the story (PE
     * 0047d180 loads it, 0047d370 blits it under the two text fields).
     */
    if (store != NULL && news_pict >= 128) {
        SDL_Rect back;

        back.x = d->ox;
        back.y = d->oy;
        back.w = d->sw;
        back.h = d->sh;
        port_preview_ensure(p, ren, store, news_pict);
        port_preview_draw(ren, p, &back);
    }
    /*
     * The composed page sits in TWO TextEdit fields whose rects
     * FUN_0047d370 builds from the dialog's own rect, in this order:
     *
     *   field 1  (left+10, top+0x8c, right-10, top+0xb4)
     *   field 2  (left+10, top+0xaa, right-10, bottom-4)
     *
     * — so the story starts 140px down, under the government's NewsPic,
     * rather than at the top of the panel where the headline used to be
     * stamped over the art. DLOG 1014 is 300x230 and carries NO DITL
     * items at all, which is why there is no button to draw: the PE's
     * filter proc dismisses the page on any click, as our caller does.
     */
    {
        SDL_Rect f;

        if (head != NULL && head[0] != '\0') {
            f.x = d->ox + (int)(10.0f * d->sx);
            f.y = d->oy + (int)(140.0f * d->sy);
            f.w = d->sw - (int)(20.0f * d->sx);
            f.h = (int)(40.0f * d->sy);
            SDL_SetRenderDrawColor(ren, 235, 235, 240, 255);
            (void)nov_font_draw_wrapped(ren, f.x, f.y, f.w, f.h, head, 1);
        }
        if (text != NULL && text[0] != '\0') {
            f.x = d->ox + (int)(10.0f * d->sx);
            f.y = d->oy + (int)(170.0f * d->sy);
            f.w = d->sw - (int)(20.0f * d->sx);
            f.h = d->sh - (int)(174.0f * d->sy);
            SDL_SetRenderDrawColor(ren, 235, 235, 240, 255);
            (void)nov_font_draw_wrapped(ren, f.x, f.y, f.w, f.h, text, 1);
        }
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Pilot info float.
 *
 * PE: FUN_0049a540 [PlayerInfoDraw] — subset, the draw proc
 * FUN_00499c10 hands to DLOG 1017; its four tabs and the
 * Income/Expenses lines are not drawn. (00499c10 opens the player-info
 * dialog and FUN_004a3aa0 opens the map's DLOG 2000 — the two are
 * listed the other way round in docs/re/spaceport.md.)
 */
enum { NOV_PI_HONORS = 8 };

/*
 * The player-info screen (PE DLOG 2000 over PICT 8527).
 *
 * PE: FUN_004982a0 [PlayerInfoDialog] — subset: the PE's tabbed panel
 * and financial rows are not drawn; the three paragraphs under the
 * header are the ones 0049c050 composes, through nov_playerinfo and
 * nov_rank_honors_text.
 */
static void draw_port_player(SDL_Renderer *ren,
                             port_ui *p,
                             int view_w,
                             int view_h,
                             const char *ship_type, const char *ship_name,
                             const nov_pilot *pilot,
                             const nov_misn_log *missions,
                             const nov_stellar *st,
                             const nov_syst *syst,
                             const nov_store *store,
                             const nov_junk_table *junk_tbl,
                             const nov_rank_table *ranks,
                             const nov_escort_fleet *fleet,
                             int trade_in)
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
    box.h = view_h * 3 / 4;
    if (box.h > 420) {
        box.h = 420;
    }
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

    /*
     * The PE's stats pane (0049a540's DAT_007d4ba4 == 1 arm) is two
     * columns of label/value pairs: identity and standing on the left,
     * the ship on the right. The labels are its own STR# 2002 entries
     * rather than words we invented.
     */
    {
        const int lx = box.x + 12;
        const int lv = box.x + 12 + 96;
        const int rx = box.x + box.w / 2 + 4;
        const int rv = box.x + box.w / 2 + 4 + 90;
        int ry = y;
        char lab[64];

#define PI_LABEL(px, py, idx, fallback)                                       \
    do {                                                                      \
        if (store == NULL ||                                                  \
            nov_strl_get_one(store, 2002, (idx), lab, sizeof(lab)) != NOV_OK  \
            || lab[0] == '\0') {                                              \
            snprintf(lab, sizeof(lab), "%s", (fallback));                     \
        }                                                                     \
        SDL_SetRenderDrawColor(ren, 150, 168, 196, 255);                      \
        nov_font_draw(ren, (px), (py), lab, 1);                               \
        SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);                      \
    } while (0)

        /* Left column. */
        PI_LABEL(lx, y, 251, "Pilot Name:");
        nov_font_draw(ren, lv, y,
                      (pilot != NULL && pilot->name[0] != '\0') ? pilot->name
                                                                : "-",
                      1);
        y += NOV_FONT_CELL_H + 4;

        PI_LABEL(lx, y, 253, "System:");
        nov_font_draw(ren, lv, y, syst != NULL ? syst->name : "-", 1);
        y += NOV_FONT_CELL_H + 4;

        /*
         * STR# 134 "Legal Status", indexed by nov_legal_status_index —
         * the same eighteen-entry ladder the PE names the record with.
         */
        PI_LABEL(lx, y, 326, "Legal Status:");
        {
            int rec = pilot != NULL ? pilot->legal : 0;
            int idx = nov_legal_status_index(
                rec, 0, pilot != NULL ? nov_pilot_dominates_any(pilot) : 0, 0,
                0);

            line[0] = '\0';
            if (store == NULL ||
                nov_strl_get_one(store, 134, idx + 1, line, sizeof(line)) !=
                    NOV_OK ||
                line[0] == '\0') {
                snprintf(line, sizeof(line), "%d", rec);
            }
        }
        nov_font_draw(ren, lv, y, line, 1);
        y += NOV_FONT_CELL_H + 4;

        /*
         * STR# 138 "Combat Ratings", eleven entries indexed by the
         * thresholds in nov_pilot_rating_index. The original never shows
         * the number — it shows the word, "Worthy of Note" and so on —
         * and the number it would be derived from is rating points, not
         * the kill count this used to print.
         */
        PI_LABEL(lx, y, 254, "Combat Rating:");
        {
            int pts = pilot != NULL ? pilot->rating_points : 0;
            int idx = nov_pilot_rating_index(pts);

            line[0] = '\0';
            if (store == NULL ||
                nov_strl_get_one(store, 138, idx + 1, line, sizeof(line)) !=
                    NOV_OK ||
                line[0] == '\0') {
                snprintf(line, sizeof(line), "%d", pts);
            }
        }
        nov_font_draw(ren, lv, y, line, 1);
        y += NOV_FONT_CELL_H + 4;

        if (st != NULL) {
            SDL_SetRenderDrawColor(ren, 150, 168, 196, 255);
            nov_font_draw(ren, lx, y, "Docked:", 1);
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            nov_font_draw(ren, lv, y, st->spob.name, 1);
            y += NOV_FONT_CELL_H + 4;
        }

        /* Right column. */
        PI_LABEL(rx, ry, 255, "Ship Name:");
        nov_font_draw(ren, rv, ry, ship_name != NULL ? ship_name : "-", 1);
        ry += NOV_FONT_CELL_H + 4;

        PI_LABEL(rx, ry, 256, "Ship Class:");
        nov_font_draw(ren, rv, ry, ship_type != NULL ? ship_type : "-", 1);
        ry += NOV_FONT_CELL_H + 4;

        if (pilot != NULL) {
            SDL_SetRenderDrawColor(ren, 150, 168, 196, 255);
            nov_font_draw(ren, rx, ry, "Credits:", 1);
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            (void)nov_fmt_credits(pilot->credits, line, sizeof(line));
            nov_font_draw(ren, rv, ry, line, 1);
            ry += NOV_FONT_CELL_H + 4;

            SDL_SetRenderDrawColor(ren, 150, 168, 196, 255);
            nov_font_draw(ren, rx, ry, "Free mass:", 1);
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            snprintf(line, sizeof(line), "%d t", pilot->free_mass);
            nov_font_draw(ren, rv, ry, line, 1);
            ry += NOV_FONT_CELL_H + 4;

            SDL_SetRenderDrawColor(ren, 150, 168, 196, 255);
            nov_font_draw(ren, rx, ry, "Cargo:", 1);
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            snprintf(line, sizeof(line), "%d / %d",
                     nov_pilot_cargo_used(pilot), pilot->cargo_cap);
            nov_font_draw(ren, rv, ry, line, 1);
            ry += NOV_FONT_CELL_H + 4;
        }
        if (ry > y) {
            y = ry;
        }
#undef PI_LABEL
    }

    /*
     * The finance line under the two columns, which the PE draws last
     * in this pane.
     */
    if (nov_playerinfo_finance_line(
            line, sizeof(line), store,
            nov_playerinfo_daily_income(store, pilot, ranks),
            nov_playerinfo_daily_expenses(fleet, store)) == 0 &&
        line[0] != '\0') {
        y += 2;
        SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 6;
    }

    if (missions != NULL && missions->active_count > 0) {
        int listed = 0;

        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            if (missions->active[i].used &&
                (missions->active[i].def.flags & NOV_MISN_FLAG_INVISIBLE) ==
                    0u) {
                listed++;
            }
        }
        SDL_SetRenderDrawColor(ren, 200, 210, 220, 255);
        snprintf(line, sizeof(line), "Active missions: %d", listed);
        nov_font_draw(ren, box.x + 12, y, line, 1);
        y += NOV_FONT_CELL_H + 4;
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            if (!missions->active[i].used) {
                continue;
            }
            /*
             * Flags 0x0400: it is running, it is just not the player's
             * business. 88 CE missions say so.
             */
            if ((missions->active[i].def.flags & NOV_MISN_FLAG_INVISIBLE) !=
                0u) {
                continue;
            }
            snprintf(line, sizeof(line), "  - %s", missions->active[i].def.name);
            nov_font_draw_clip(ren, box.x + 12, y, line, 1, box.x, box.y, box.w,
                               box.h);
            y += NOV_FONT_CELL_H + 2;
        }
    }
    /*
     * The PE's three paragraphs (0049c050): what you carry, what you
     * have installed, and the ranks and honors under it.
     */
    if (pilot != NULL) {
        char para[512];
        int fleet_cap = pilot->cargo_cap +
                        nov_escort_cargo_capacity(fleet, store);

        if (fleet_cap > 32000) {
            fleet_cap = 32000;
        }
        y += 4;
        if (nov_playerinfo_cargo(para, sizeof(para), store, pilot, junk_tbl,
                                 missions, fleet_cap) == 0 &&
            para[0] != '\0') {
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            y += nov_font_draw_wrapped(ren, box.x + 12, y, box.w - 24,
                                       box.h - (y - box.y) - 26, para, 1);
            y += 4;
        }
        if (nov_playerinfo_extras(para, sizeof(para), store, pilot,
                                  trade_in) == 0 &&
            para[0] != '\0') {
            SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
            y += nov_font_draw_wrapped(ren, box.x + 12, y, box.w - 24,
                                       box.h - (y - box.y) - 26, para, 1);
            y += 4;
        }
        if (ranks != NULL) {
            char honors[NOV_PI_HONORS][64];
            const char *hp[NOV_PI_HONORS];
            int nh = nov_playerinfo_honor_outfits(store, pilot, honors,
                                                  NOV_PI_HONORS);
            int hi;

            for (hi = 0; hi < nh; hi++) {
                hp[hi] = honors[hi];
            }
            if (nov_rank_honors_text(ranks, hp, nh, para, sizeof(para)) == 0 &&
                para[0] != '\0') {
                char head[96];

                if (store == NULL ||
                    nov_strl_get_one(store, 2002, 274, head, sizeof(head)) !=
                        NOV_OK) {
                    snprintf(head, sizeof(head), "Your ranks and honors:");
                }
                SDL_SetRenderDrawColor(ren, 235, 225, 200, 255);
                nov_font_draw_clip(ren, box.x + 12, y, head, 1, box.x, box.y,
                                   box.w - 24, 20);
                y += NOV_FONT_CELL_H + 2;
                SDL_SetRenderDrawColor(ren, 205, 218, 238, 255);
                (void)nov_font_draw_wrapped(ren, box.x + 12, y, box.w - 24,
                                            box.h - (y - box.y) - 26, para, 1);
            }
        }
    }
    SDL_SetRenderDrawColor(ren, 160, 180, 200, 255);
    nov_font_draw(ren, box.x + 12, box.y + box.h - 22, "Click or Esc — Done", 1);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/*
 * Where you are and what it connects to, as text.
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, PE plots the whole galaxy into
 * DLOG 2000; this is a summary of the current system's links.
 */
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
        snprintf(line, sizeof(line), "Current system: %.80s (#%d)", syst->name,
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

/*
 * A titled prose panel, for the fallback layout that runs when the
 * dialog resources are missing.
 *
 * PE: none — PE's description text goes straight into a DITL well.
 */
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

/*
 * One frame of the landed screen: the spaceport underneath, then
 * whichever submenu is open floating over it, and a plain-panel
 * fallback for when the dialog resources did not load.
 *
 * PE: none — a frame router. PE's submenus are modal: FUN_00491f30
 * calls each child dialog and does not come back until it closes.
 */
void nov_draw_landed_overlay(SDL_Renderer *ren,
                             int win_w,
                             int win_h,
                             const nov_stellar *st,
                             SDL_Texture *landscape,
                             int land_screen,
                             int pressed_hub,
                             int hub_n,
                             const int *hub_ids,
                             const int *hub_on,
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
                             const nov_galaxy *galaxy,
                             const nov_escort_fleet *escort_fleet,
                             const char *ship_type,
                             const char *ship_name,
                             const struct nov_oops_table *oops,
                             const struct nov_junk_table *junk_tbl,
                             int junk_bought_row,
                             int junk_sold_row,
                             const char *news_head,
                             const char *news_text,
                             nov_i16 news_pict,
                             const nov_rank_table *ranks,
                             int trade_in,
                             const nov_calendar *cal)
{
    SDL_Rect panel;
    int i;
    nov_desc desc;
    int have_desc = 0;
    int bar_nested;

    /*
     * There is no landed screen without a stellar to be landed on, and
     * the header dereferences it before anything else. Saying so here
     * beats crashing three lines down.
     */
    if (ren == NULL || st == NULL) {
        return;
    }
    memset(&desc, 0, sizeof(desc));
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    bar_nested = (land_screen == LAND_GAMBLE || land_screen == LAND_NEWS ||
                  land_screen == LAND_PLAYER || land_screen == LAND_MAPINFO ||
                  land_screen == LAND_ESCORTS);

    /*
     * PE keeps the landing spaceport up; submenus are floating DLOG windows
     * (FUN_004cf760 child dialogs over the port). Bar children (gamble/news/…)
     * float over the bar itself.
     */
    if (pui != NULL && pui->spaceport.loaded) {
        char hdr[96];
        const char *ldesc = NULL;
        snprintf(hdr, sizeof(hdr), "%.60s  $%d  free %dt", st->spob.name, credits,
                 free_mass);
        if (store != NULL &&
            nov_desc_load(&desc, store, nov_spob_landing_desc_id(st->spob.id)) ==
                NOV_OK) {
            ldesc = desc.text;
        }
        draw_port_spaceport(ren, pui, win_w, win_h, landscape, st, ldesc,
                            pressed_hub, hub_ids, hub_on, hub_n);
        SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
        nov_font_draw(ren, 12, 8, hdr, 2);

        /* Floating submenu windows (not full-screen replacements). */
        if (land_screen == LAND_OUTFIT && pui->outfit.loaded && outfits != NULL &&
            outfits->count > 0) {
            draw_port_outfit(ren, pui, win_w, win_h, outfits, store,
                             pilot != NULL ? &pilot->bits : NULL, pilot);
        } else if ((land_screen == LAND_SHIPYARD ||
                    land_screen == LAND_HIRE) &&
                   pui->shipyard.loaded && ships != NULL &&
                   ships->count > 0) {
            draw_port_shipyard(ren, pui, win_w, win_h, ships, store, trade_in,
                               credits,
                               pilot != NULL ? &pilot->bits : NULL,
                               land_screen == LAND_HIRE);
        } else if (land_screen == LAND_SHIPINFO && ships != NULL &&
                   ships->count > 0 && ships->selected >= 0 &&
                   ships->selected < ships->count) {
            /* The shipyard stays behind it; this is a modal over it. */
            draw_port_shipyard(ren, pui, win_w, win_h, ships, store, trade_in,
                               credits,
                               pilot != NULL ? &pilot->bits : NULL, 0);
            draw_port_shipinfo(ren, pui, win_w, win_h,
                               &ships->items[ships->selected], store);
        } else if (land_screen == LAND_MISSIONS && pui->mission.loaded) {
            draw_port_missions(ren, pui, win_w, win_h, misn_offers,
                               misn_offer_count, misn_offer_sel, missions,
                               store, cal);
        } else if ((land_screen == LAND_BAR || bar_nested) && pui->bar.loaded) {
            pui->bar_can_hire =
                escort_fleet != NULL ? nov_escort_can_hire(escort_fleet) : 1;
            draw_port_bar(ren, pui, win_w, win_h, st, misn_offers,
                          misn_offer_count, misn_offer_sel, store);
            if (land_screen == LAND_GAMBLE && pui->gamble.loaded) {
                draw_port_gamble(ren, pui, win_w, win_h, credits);
            } else if (land_screen == LAND_NEWS && pui->news.loaded) {
                draw_port_news(ren, pui, win_w, win_h, news_head, news_text,
                               store, news_pict);
            } else if (land_screen == LAND_PLAYER) {
                draw_port_player(ren, pui, win_w, win_h, ship_type,
                                 ship_name, pilot, missions, st, syst, store,
                                 junk_tbl, ranks, escort_fleet, trade_in);
            } else if (land_screen == LAND_MAPINFO) {
                draw_port_mapinfo(ren, pui, win_w, win_h, syst, galaxy);
            } else if (land_screen == LAND_ESCORTS) {
                draw_port_escorts(ren, pui, win_w, win_h, escort_fleet);
            }
        } else if (land_screen == LAND_TRADE && pui->trade.loaded &&
                   pilot != NULL) {
            draw_port_trade(ren, pui, win_w, win_h, &st->spob, pilot,
                            trade_sel, oops, junk_tbl, junk_bought_row,
                            junk_sold_row, store);
        } else if (land_screen == LAND_OFFER && misn_offers != NULL &&
                   misn_offer_count > 0 && misn_offer_sel >= 0 &&
                   misn_offer_sel < misn_offer_count) {
            draw_port_offer(ren, pui, win_w, win_h,
                            &misn_offers[misn_offer_sel], store,
                            ship_type != NULL ? ship_type : "ship",
                            ship_name != NULL ? ship_name : "Ship");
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

        snprintf(hdr, sizeof(hdr), "%.60s  $%d  free %dt", st->spob.name, credits,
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
            /* PE reads outfit dësc = 3000 + (id - 128). */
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
            /* PE reads ship dësc = 13000 + (id - 128). */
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

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_outfit(nov_port_ui *p) { return p ? &p->outfit : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_shipyard(nov_port_ui *p) { return p ? &p->shipyard : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_mission(nov_port_ui *p) { return p ? &p->mission : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_bar(nov_port_ui *p) { return p ? &p->bar : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_trade(nov_port_ui *p) { return p ? &p->trade : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_offer(nov_port_ui *p) { return p ? &p->offer : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_gamble(nov_port_ui *p) { return p ? &p->gamble : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_news(nov_port_ui *p) { return p ? &p->news : NULL; }

/* PE: none — accessor. */
nov_port_dlg *nov_port_ui_spaceport(nov_port_ui *p) { return p ? &p->spaceport : NULL; }

/*
 * Draw the star map's dialog chrome (PICT 8509 over DLOG 2000) and its
 * six buttons, and hand back the canvas, infobar and panel rects for the
 * caller to plot into.
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, its chrome and button row; the
 * system plot, the borders and the route are the caller's.
 */
int nov_port_ui_map_frame(SDL_Renderer *ren,
                          nov_port_ui *p,
                          int view_w,
                          int view_h,
                          int borders_on,
                          int zoom_in_ok,
                          int zoom_out_ok,
                          int have_route,
                          SDL_Rect *out_canvas,
                          SDL_Rect *out_infobar,
                          SDL_Rect *out_panel)
{
    static const struct {
        int item;
        int label; /* STR# 150 index */
    } k_buttons[] = {
        { NOV_MAP_ITEM_BORDERS, 56 },     /* label swaps to 57 when on */
        { NOV_MAP_ITEM_CLEAR_ROUTE, 49 },
        { NOV_MAP_ITEM_FIND, 60 },
        { NOV_MAP_ITEM_ZOOM_OUT, 17 },
        { NOV_MAP_ITEM_ZOOM_IN, 18 },
        { NOV_MAP_ITEM_DONE, 5 }
    };
    size_t i;

    if (ren == NULL || p == NULL || !p->map.loaded) {
        return 0;
    }
    port_dlg_draw_chrome(ren, &p->map, view_w, view_h, 0);

    if (out_canvas != NULL) {
        nov_port_dlg_item_rect(&p->map, NOV_MAP_ITEM_CANVAS, out_canvas);
    }
    if (out_infobar != NULL) {
        nov_port_dlg_item_rect(&p->map, NOV_MAP_ITEM_INFOBAR, out_infobar);
    }
    if (out_panel != NULL) {
        nov_port_dlg_item_rect(&p->map, NOV_MAP_ITEM_PANEL, out_panel);
    }

    for (i = 0; i < sizeof(k_buttons) / sizeof(k_buttons[0]); i++) {
        SDL_Rect r;
        char label[64];
        int idx = k_buttons[i].label;

        if (k_buttons[i].item == NOV_MAP_ITEM_BORDERS && borders_on) {
            idx = 57; /* "Hide Borders" */
        }
        nov_port_dlg_item_rect(&p->map, k_buttons[i].item, &r);
        if (r.w <= 1 || r.h <= 1) {
            continue;
        }
        {
            const char *t = nov_strl_get(&p->btn_labels, idx);

            snprintf(label, sizeof(label), "%s",
                     (t != NULL && t[0] != '\0') ? t : "?");
        }
        /*
         * PE 0049f1f0 greys the zoom buttons at the ladder's gates and
         * Clear Route when there is no route; the others are always live.
         */
        {
            int on = 1;

            if (k_buttons[i].item == NOV_MAP_ITEM_ZOOM_IN) {
                on = zoom_in_ok;
            } else if (k_buttons[i].item == NOV_MAP_ITEM_ZOOM_OUT) {
                on = zoom_out_ok;
            } else if (k_buttons[i].item == NOV_MAP_ITEM_CLEAR_ROUTE) {
                on = have_route;
            }
            SDL_SetRenderDrawColor(ren, on ? 120 : 60, on ? 140 : 70,
                                   on ? 170 : 85, 255);
            SDL_RenderDrawRect(ren, &r);
            SDL_SetRenderDrawColor(ren, on ? 210 : 100, on ? 220 : 108,
                                   on ? 240 : 120, 255);
        }
        nov_font_draw(ren, r.x + r.w / 2 -
                               (int)(strlen(label) * 3),
                      r.y + r.h / 2 - 4, label, 1);
    }
    return 1;
}
