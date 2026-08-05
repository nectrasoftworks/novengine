#ifndef NOV_PORT_UI_H
#define NOV_PORT_UI_H

#include "nov_desc.h"
#include "nov_ditl.h"
#include "nov_escort.h"
#include "nov_galaxy.h"
#include "nov_misn.h"
#include "nov_board.h"
#include "nov_port.h"
#include "nov_store.h"
#include "nov_strl.h"
#include "nov_syst.h"
#include "nov_world.h"

#include <SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

/* PE DLOG / PICT resource IDs. */
enum {
    NOV_DLOG_SPACEPORT = 1000,
    NOV_DLOG_MAP = 2000,
    NOV_DLOG_TRADE = 1001,
    NOV_DLOG_OUTFIT = 1002,
    NOV_DLOG_SHIPYARD = 1004,
    NOV_DLOG_MISSION = 1006,
    NOV_DLOG_BAR = 1013,
    NOV_DLOG_OFFER = 1016,
    NOV_DLOG_GAMBLE = 1023,
    NOV_DLOG_NEWS = 1014,
    /* PE FUN_00446150: FUN_004cf760(0x3f4)=1012, FUN_004b9050(0x2145)=8517 */
    NOV_DLOG_ESCORTS = 1012,
    NOV_PICT_ESCORTS = 8517,
    /* Shipyard "Info": DLOG 1019 "Shipyard Info + photo" + PICT 8507. */
    NOV_DLOG_SHIPINFO = 1019,
    NOV_PICT_SHIPINFO = 8507,
    /* The portrait-less variant (PE FUN_004956a0's fallback arm). */
    NOV_DLOG_SHIPINFO_PLAIN = 1005,
    NOV_PICT_SHIPINFO_PLAIN = 8506,
    /* Plunder: DLOG 1011 + PICT 8515, PE FUN_00482940. */
    NOV_DLOG_PLUNDER = 1011,
    NOV_PICT_PLUNDER = 8515,
    /* Ship-to-ship comms: DLOG 1007 + PICT 8511. */
    NOV_DLOG_COMM = 1007,
    NOV_PICT_COMM = 8511,
    NOV_PICT_SPACEPORT = 8500,
    NOV_PICT_SHIPYARD = 8501,
    NOV_PICT_OUTFIT = 8502,
    NOV_PICT_MAP = 8509,
    NOV_PICT_BAR = 8503,
    NOV_PICT_MISSION = 8505,
    NOV_PICT_TRADE = 8510,
    NOV_PICT_OFFER = 8528,
    /*
     * The pictless offer (DLOG 1016) is dressed from the three-slice
     * "Mission offer" art, and the generic text/briefing dialog (DLOG
     * 3003) from its own triple — PE FUN_00442510 loads 8521-8523,
     * FUN_004982a0 loads 8524-8526, upper/middle/lower.
     */
    NOV_PICT_OFFER_TOP = 8521,
    NOV_PICT_OFFER_MID = 8522,
    NOV_PICT_OFFER_BOT = 8523,
    NOV_PICT_BRIEF_TOP = 8524,
    NOV_PICT_BRIEF_MID = 8525,
    NOV_PICT_BRIEF_BOT = 8526,
    /* Generic text dialog (PE 0xbbb in FUN_004982a0). */
    NOV_DLOG_DESC = 3003,
    NOV_PICT_GAMBLE = 8529,
    NOV_PICT_NEWS = 9000,
    NOV_STR_BUTTONS = 150,
    NOV_PICT_OUTF_BASE = 6000,
    NOV_PICT_SHIP_BASE = 5000
};

/* Landed sub-screens. */
enum {
    LAND_HUB = 0,
    LAND_OUTFIT = 1,
    LAND_SHIPYARD = 2,
    LAND_BAR = 3,
    LAND_MISSIONS = 4,
    LAND_TRADE = 5,
    LAND_OFFER = 6,
    LAND_GAMBLE = 7,
    LAND_NEWS = 8,
    LAND_PLAYER = 9,
    LAND_MAPINFO = 10,
    LAND_ESCORTS = 11,
    LAND_SHIPINFO = 12,
    LAND_BRIEF = 13,
    /*
     * The bar's Hire Escort page. The PE runs it through the SHIPYARD
     * dialog with its hire flag raised (DAT_007d4bae in FUN_004948b0):
     * same DLOG 1004, item 1 captioned "Hire Escort", and a one-row
     * price block instead of the three-row purchase one.
     */
    LAND_HIRE = 14
};

/*
 * PE DITL 1019 "Shipyard Info + photo": a full-bleed beauty shot over a
 * title bar, two stat blocks and a Done button.
 */
enum {
    NOV_SINF_DONE = 1,
    NOV_SINF_TITLE = 3,
    NOV_SINF_STATS = 5,
    NOV_SINF_PIC = 7,
    NOV_SINF_WEAPONS = 8
};

/*
 * PE DITL 1007 "Communications": the hailed ship's message top-left, a
 * Class/Status box under it, three stacked reply buttons, and the ship's
 * portrait filling the right half.
 */
enum {
    NOV_COMM_CLOSE = 1,
    NOV_COMM_ASSIST = 2,
    NOV_COMM_GREET = 3,
    NOV_COMM_BRIBE = 4, /* only in the bribeable set {1,4,2} */
    NOV_COMM_MSG = 10,
    NOV_COMM_PORTRAIT = 11,
    NOV_COMM_IDENT = 12
};

/*
 * PE DITL 1011 "Plunder Dialog": a text panel over two rows of take
 * buttons, then Capture Ship and Abort. Item numbers are the dialog's,
 * not reading order — the rows run 6/2/4 then 3/7, with Abort below.
 */
enum {
    NOV_PLN_ABORT = 1,
    NOV_PLN_CARGO = 2,
    NOV_PLN_CREDITS = 3,
    NOV_PLN_AMMO = 4,
    NOV_PLN_PANEL = 5,
    NOV_PLN_ENERGY = 6,
    NOV_PLN_CAPTURE = 7
};

/* PE DITL 1012 item indices (FUN_00446150 hit local_12). */
enum {
    NOV_ESC_DONE = 1,
    NOV_ESC_LIST = 2,
    NOV_ESC_TITLE = 3,
    NOV_ESC_INFO = 4,
    NOV_ESC_DISMISS = 5
};

enum {
    HUB_LEAVE = 0,
    HUB_OUTFIT = 1,
    HUB_SHIPYARD = 2,
    HUB_BAR = 3,
    HUB_MISSIONS = 4,
    HUB_TRADE = 5,
    /*
     * PE spaceport dialog 00491f30, DITL 1000 item 4, STR# 150 index 6.
     * Gated on the stellar being inhabited, the player having credits and
     * the tank not being full.
     */
    HUB_RECHARGE = 6,
    HUB_MAX = 7
};

/* DITL 1-based item indices used by main input. */
enum {
    /*
     * PE FUN_0049fbb0 draws items {1,7,4,10,11} with captions
     * {Done,Buy,Sell,up,down}: item 1 (the rightmost button) is DONE
     * and item 7 (the leftmost of the three) is BUY. These were
     * inverted, which put Done where Buy belongs and vice versa.
     */
    NOV_OUT_DONE = 1,
    NOV_OUT_SELL = 4,
    NOV_OUT_LIST = 5,
    NOV_OUT_DESC = 6,
    NOV_OUT_BUY = 7,
    NOV_OUT_PREVIEW = 8,
    NOV_OUT_UP = 10,
    NOV_OUT_DN = 11,
    /*
     * Item 3 is a 29px-wide userItem the PE never draws into; the
     * "Can't have any more!" status line (STR# 2002 219-222) is drawn
     * INSIDE the stats box, at item9.top + 0x5d (FUN_00490c70).
     */
    NOV_OUT_STATS = 9   /* Item Price / You Have / Item Mass / Available */
};

/* The shop lists are 4-wide, 5-tall icon GRIDS (PE scrolls them by 4). */
enum { NOV_PORT_GRID_COLS = 4, NOV_PORT_GRID_ROWS = 5,
       NOV_PORT_GRID_CELLS = 20 };

/*
 * First visible list index for a shop grid window holding `selected`,
 * row-aligned the way the PE's DAT_007d4baa scroll base is.
 */
int nov_port_grid_first(int selected, int count);

enum {
    NOV_SHY_BUY = 1,
    NOV_SHY_LIST = 5,
    NOV_SHY_DESC = 6,
    NOV_SHY_DONE = 7,
    NOV_SHY_INFO = 10,
    NOV_SHY_PREVIEW = 8,
    NOV_SHY_UP = 12,
    NOV_SHY_DN = 13,
    NOV_SHY_STATS = 9 /* the [225]-[227] price block */
};

enum {
    NOV_MIS_ACCEPT = 1,
    NOV_MIS_LIST = 2,
    NOV_MIS_SCROLL = 3,
    NOV_MIS_TEXT = 4,
    NOV_MIS_TITLE = 5,
    NOV_MIS_CANCEL = 7,
    /* FUN_00441620 draws these two itself: the header line and the date. */
    NOV_MIS_HEADER = 8,
    NOV_MIS_DATE = 11
};

enum {
    NOV_BAR_DONE = 1,
    NOV_BAR_GAMBLE = 2,
    NOV_BAR_NEWS = 3,
    NOV_BAR_HIRE = 5,
    NOV_BAR_MISSION = 6,
    NOV_BAR_DESC = 7,
    NOV_BAR_PLAYER = 8,
    NOV_BAR_MAP = 9,
    NOV_BAR_ESCORTS = 10
};

enum {
    NOV_TRD_DONE = 1,
    NOV_TRD_ROW0 = 4,
    /* The seated jünk pair (PE rows 6/7 of DAT_005979a4). */
    NOV_TRD_JROW0 = 10,
    NOV_TRD_JROW1 = 11,
    NOV_TRD_BUY = 13,
    NOV_TRD_SELL = 14,
    NOV_TRD_STATUS = 15
};

/*
 * PE DITL 1016 "Single Mission" (1020 with a picture well at item 8).
 * Items 1/2 are the Accept/Refuse pair; item 6 is the single centred
 * button a can't-refuse mission shows instead (PE FUN_004a1670 swaps
 * its rect in for item 1's). Items 4/5/7 sit below the DLOG frame and
 * are the map/info/escorts hotkey handlers; 9/10 are the text scroll
 * arrows (captions STR# 150 [19]"^" / [20]"&").
 */
enum {
    NOV_OFF_ACCEPT = 1,
    NOV_OFF_REFUSE = 2,
    NOV_OFF_TEXT = 3,
    NOV_OFF_MAP = 4,
    NOV_OFF_INFO = 5,
    NOV_OFF_OKAY = 6,
    NOV_OFF_ESCORTS = 7,
    NOV_OFF_PICT = 8,
    NOV_OFF_UP = 9,
    NOV_OFF_DOWN = 10
};

/* PE DITL 3003 "Desc Dialog" — the generic text/briefing window. */
enum {
    NOV_DSC_OKAY = 1,
    NOV_DSC_TEXT = 3,
    NOV_DSC_UP = 5,
    NOV_DSC_DOWN = 6
};

enum {
    NOV_GMB_DONE = 1,
    NOV_GMB_HELP = 2,
    NOV_GMB_PICK0 = 3
};

typedef struct nov_port_dlg {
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
} nov_port_dlg;

/*
 * The PE's three-slice stretchable panel: an upper strip, a middle band
 * cropped to whatever height the window needs, and a lower strip pinned
 * to the window bottom (FUN_00447680's pictless arm).
 */
typedef struct nov_slice_panel {
    SDL_Texture *top;
    SDL_Texture *mid;
    SDL_Texture *bot;
    int          w;
    int          top_h;
    int          mid_h;
    int          bot_h;
} nov_slice_panel;

typedef struct nov_bar_gamble {
    int  bet;
    int  pick;
    int  house;
    int  phase;
    /*
     * The previous draw (PE DAT_007d17a8): the next card is rerolled
     * whenever it repeats — and the reroll can never land on the
     * player's pick, the house's own edge. Persists across visits to
     * the table, exactly as the PE's static does.
     */
    int  last;
    /* The face awaiting the wager prompt, -1 idle. */
    int  pending_face;
    char msg[160];
} nov_bar_gamble;

typedef struct nov_port_ui {
    nov_port_dlg   spaceport;
    nov_port_dlg   outfit;
    nov_port_dlg   shipyard;
    nov_port_dlg   mission;
    nov_port_dlg   bar;
    nov_port_dlg   trade;
    nov_port_dlg   offer;
    nov_port_dlg   gamble;
    nov_port_dlg   news;
    nov_port_dlg   escorts; /* PE DLOG 1012 */
    nov_port_dlg   shipinfo;       /* PE DLOG 1019, hull with portrait */
    nov_port_dlg   shipinfo_plain; /* PE DLOG 1005, portrait failed */
    /* Which variant the last draw used, so the hit test asks the same. */
    int            shipinfo_plain_active;
    nov_port_dlg   plunder;  /* PE DLOG 1011 */
    nov_port_dlg   comm;     /* PE DLOG 1007 */
    nov_port_dlg   map;     /* PE DLOG 2000, chrome PICT 8509 */
    /* Generic text/briefing dialog (PE DLOG 3003; chrome is slices). */
    nov_port_dlg   desc_dlg;
    /* Offer / briefing slice art (PICT 8521-8523 / 8524-8526). */
    nov_slice_panel offer_art;
    nov_slice_panel brief_art;
    /*
     * The offer buttons the last draw put on screen — the PE mutates its
     * DITL rects at open (FUN_00442510) and hit-tests only those
     * (FUN_004a1670); we cache the equivalent so clicks test what was
     * drawn, never the raw DITL.
     */
    SDL_Rect       off_yes_r;
    SDL_Rect       off_no_r;
    int            off_two;       /* 1 = Accept+Refuse, 0 = single Okay */
    int            off_hit_valid;
    int            escort_sel; /* selected used-index 0..count-1 */
    nov_strl       btn_labels;
    /* The three art rows of DrawButton 004a3340: bright, click, grey. */
    SDL_Texture   *btn_l;
    SDL_Texture   *btn_m;
    SDL_Texture   *btn_r;
    SDL_Texture   *btn_c_l;
    SDL_Texture   *btn_c_m;
    SDL_Texture   *btn_c_r;
    SDL_Texture   *btn_g_l;
    SDL_Texture   *btn_g_m;
    SDL_Texture   *btn_g_r;
    /* FUN_00468920 at the bar: room for one more escort. */
    int            bar_can_hire;
    int            btn_lw;
    int            btn_mw;
    int            btn_rw;
    int            btn_h;
    SDL_Texture   *preview;
    nov_i16        preview_id;
    int            preview_w;
    int            preview_h;
    /* The 20 shop-grid cell icons (outfitter/shipyard, one at a time). */
    SDL_Texture   *cell_tex[NOV_PORT_GRID_CELLS];
    nov_i16        cell_id[NOV_PORT_GRID_CELLS];
    int            cell_w[NOV_PORT_GRID_CELLS];
    int            cell_h[NOV_PORT_GRID_CELLS];
    nov_bar_gamble gmb;
    int            offer_return;
    int            item_hub[NOV_DITL_MAX_ITEMS];
} nov_port_ui;

void nov_port_ui_free(nov_port_ui *p);
int nov_port_ui_load_all(nov_port_ui *p, SDL_Renderer *ren, const nov_store *store);
/*
 * Rebuild the hub click map, and clamp the selection to the new list.
 * Call after anything that rebuilds hub_ids/hub_n.
 *
 * PE: none — PE never re-flows the hub (FUN_004a0220 draws fixed rects).
 */
void nov_port_ui_bind_hub(nov_port_ui *p, const int *hub_ids, int hub_n,
                          int *hub_sel);

/*
 * A generic wrapped-text modal with a single Okay button — the PE builds
 * these from the three-slice PICT 8524-8526 "Generic text/briefing" art,
 * sized to the text. Used for the post-accept mission briefing (Bible
 * BriefText).
 *
 * PE: none — PE sizes its panel to the text; ours is a fixed box.
 */
void nov_port_ui_draw_brief(SDL_Renderer *ren,
                            nov_port_ui *p,
                            int view_w,
                            int view_h,
                            const char *title,
                            const char *body);

/*
 * The comms dialog, over the flight view while hailing (PE DLOG 1007 +
 * PICT 8511). `status` is drawn in green, as the screenshots show.
 *
 * PE: FUN_0047fb70 [CommDialogDraw] — subset.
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
                           const nov_store *store);

/*
 * The plunder dialog, drawn over the flight view while a boarding is in
 * progress (PE DLOG 1011 + PICT 8515).
 *
 * PE: FUN_00484d30 [PlunderDialogDraw] — subset.
 */
void nov_port_ui_draw_plunder(SDL_Renderer *ren,
                              nov_port_ui *p,
                              int view_w,
                              int view_h,
                              const nov_board_loot *loot,
                              int capture_pct,
                              const nov_store *store);

void nov_port_dlg_layout(nov_port_dlg *d, int view_w, int view_h);
void nov_port_dlg_item_rect(const nov_port_dlg *d, int item1, SDL_Rect *r);
int nov_port_dlg_hit(const nov_port_dlg *d, int mx, int my);

/*
 * Lay the mission-offer dialog out for this mission and its expanded
 * offer text: pick the captions (Bible AcceptButton/RefuseButton over
 * STR# 150 [50]"Yes"/[51]"No", or [27]"Okay" when the mission cannot be
 * refused), size the buttons to the wider caption, shrink the window to
 * the text and cache the button rects for nov_port_ui_offer_hit.
 * Returns 1 for the Accept/Refuse pair, 0 for the single Okay, -1 when
 * the dialog resources are absent (caller falls back; no rects cached).
 *
 * PE: FUN_00442510 [MisnOfferDialog] — close, its DITL-mutation pass
 * (button widths, item 6 centring, the pictless vertical shrink).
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
                             size_t no_sz);

/*
 * Which offer button a click lands on: NOV_OFF_ACCEPT, NOV_OFF_REFUSE
 * or 0. Tests only the rects the last draw cached — a can't-refuse
 * mission has a single button and it accepts.
 *
 * PE: FUN_004a1670 [OfferButtonTrack] — subset, its rect set and item
 * mapping; the PE also tracks the press until release and highlights.
 */
int nov_port_ui_offer_hit(const nov_port_ui *p, int mx, int my);

/*
 * Draw the star map's dialog chrome (PICT 8509 over DLOG 2000) and its six
 * buttons, and hand back the canvas rect (DITL item 3) for the caller to
 * plot systems into. `borders_on` picks STR# 150 "Hide Borders" over
 * "Show Borders". Returns 0 when the dialog is not loaded, in which case
 * the caller should fall back to a full-window canvas.
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, its chrome and button row.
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
                          SDL_Rect *out_panel);
int nov_port_dlg_item_in_frame(const nov_port_dlg *d, int item1);
int nov_port_ui_click_hub(const nov_port_ui *p, int mx, int my);

/*
 * Shared CE 3-slice button (PICT 7500/7501/7502) — same geometry/draw as port
 * dialogs. Used by main menu so chrome matches land buttons.
 *
 * PE: FUN_004a3340 [DrawButton] — close, no greyed mode.
 */
/*
 * DrawButton's modes (PE FUN_004a3340 param_4/param_5): 0 and 1 draw
 * the bright and click art rows, 2 the grey row, and NOV_PORT_BTN_ERASE
 * draws nothing at all — the spaceport's way of removing a button.
 */
enum {
    NOV_PORT_BTN_NORMAL = 0,
    NOV_PORT_BTN_HILITE = 1,
    NOV_PORT_BTN_GREY = 2,
    NOV_PORT_BTN_ERASE = -2
};

void nov_port_draw_slice_btn(SDL_Renderer *ren,
                             const nov_port_ui *pui,
                             const SDL_Rect *r,
                             const char *label,
                             int selected);

void nov_bar_gamble_play(nov_port_ui *p, nov_pilot *pilot, int face, int bet);

struct nov_oops_table;
struct nov_junk_table;
struct nov_rank_table;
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
                             nov_port_ui *pui,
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
                             const struct nov_rank_table *ranks,
                             int trade_in,
                             const nov_calendar *cal);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PORT_UI_H */
