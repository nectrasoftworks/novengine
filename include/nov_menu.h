#ifndef NOV_MENU_H
#define NOV_MENU_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * PE main-screen action set (FUN_00486ed0 param / FUN_004872a0 hotkeys).
 * Docs: docs/re/PLAY-GAPS-INVENTORY.md § main menu.
 *
 *   0 n  New pilot
 *   1 o  Open pilot
 *   2 q  Quit
 *   3 e  Resume / enter game when pilot loaded (FUN_00489210)
 *   4 p  Preferences (FUN_00488650 / DLOG 0xfa3)
 *   5 a  About / extra main-screen action (FUN_00486120)
 */
enum {
    NOV_MENU_NEW = 0,
    NOV_MENU_OPEN = 1,
    NOV_MENU_QUIT = 2,
    NOV_MENU_RESUME = 3, /* hotkey e */
    NOV_MENU_PREFS = 4,  /* hotkey p */
    NOV_MENU_ABOUT = 5,  /* hotkey a */
    NOV_MENU_ACTION_COUNT = 6
};

/*
 * PE main-screen art (Nova Bible spin reserved IDs + FUN_0048bc90 / 004ad960):
 *   spïn 600–605  main menu buttons (rleD, 2 frames idle/selected)
 *   spïn 606      main screen logo (PICT strip, animated)
 *   spïn 607      main screen rollover
 *   spïn 608–610  main screen sliding buttons (PICT grids)
 *   PICT 8000     title background (FUN_00488380)
 *   PICT 131      splash (FUN_004aaf60)
 *   cölr 128      button + logo/slide positions (@+0x72, @+0xe0)
 * Port DITL chrome PICT 7500–02 is for dialogs only — not main menu buttons.
 */
enum {
    NOV_MENU_PICT_TITLE = 8000,
    NOV_MENU_PICT_SPLASH = 131, /* 0x83 */
    NOV_MENU_SPIN_BTN0 = 600,
    NOV_MENU_SPIN_BTN_COUNT = 6,
    NOV_MENU_SPIN_LOGO = 606,   /* 0x25e */
    NOV_MENU_SPIN_ROLLOVER = 607,
    NOV_MENU_SPIN_SLIDE0 = 608, /* 0x260 */
    NOV_MENU_SPIN_SLIDE_COUNT = 3,
    NOV_MENU_COLR_ID = 128,
    /* Dialog chrome (land/port only; not main screen). */
    NOV_MENU_PICT_BTN_L = 7500,
    NOV_MENU_PICT_BTN_M = 7501,
    NOV_MENU_PICT_BTN_R = 7502
};

/* CE spin resource: 6× BE i16 (Bible SpritesID/MasksID/xSize/ySize/xTiles/yTiles). */
typedef struct nov_menu_spin {
    nov_i16 sprites_id;
    nov_i16 masks_id;
    nov_i16 x_size;
    nov_i16 y_size;
    nov_i16 x_tiles;
    nov_i16 y_tiles;
} nov_menu_spin;

/*
 * Parse spin blob (12 bytes). Returns NOV_OK.
 *
 * PE: Bible "The spïn resource" — match.
 */
int nov_menu_spin_parse(nov_menu_spin *out, const nov_u8 *data, size_t size);

/* Load spin by id from store (type spïn). PE: FUN_004ad960 — subset. */
int nov_menu_spin_load(nov_menu_spin *out, const nov_store *store, nov_i16 spin_id);

/* Default NOVP slot path segment under Pilots/ (engine multi-session). */
/* PE: none — the PE names pilot files through the system file dialog. */
#define NOV_MENU_SAVE_SLOT "novslot0.npil"

/* Axis-aligned button target in view pixels (left/top origin). */
typedef struct nov_menu_btn_rect {
    int x;
    int y;
    int w;
    int h;
} nov_menu_btn_rect;

/*
 * PE cölr 128 layout (read at 004c6750 → DAT_007d24cc / 2524 family).
 * Offsets are relative to title origin (view center − 512, center − 384)
 * on a 1024×768 design rect — on full-bleed 1024×768 they are absolute.
 */
typedef struct nov_menu_colr_layout {
    int btn_x[6];
    int btn_y[6];
    int logo_x;
    int logo_y;
    /* Extra rect from cölr +0xe4/+0xe6 (drawn with logo path). */
    int logo2_x;
    int logo2_y;
    int slide_x[3];
    int slide_y[3];
    /*
     * The pilot panel's two text colours, as 0x00RRGGBB quads at +0x4e and
     * +0x52 — bright for the values, dim for the labels above them. The
     * shipped scenario sets them to full and half red, which is what gives
     * the main screen's readout its colour.
     */
    nov_u32 text_bright;
    nov_u32 text_dim;
    int loaded;
} nov_menu_colr_layout;

/* Load cölr 128 button/logo/slide positions. PE: 004c6750 — subset. */
int nov_menu_colr_load(nov_menu_colr_layout *out, const nov_store *store);

/*
 * Layout six PE main-menu buttons.
 * If colr is loaded, uses PE offsets scaled from 1024×768 design to view.
 * Else falls back to stacked New/Open/Quit + right-column Resume/Prefs/About
 * using sizes[] (from spin xSize/ySize) or PE-typical defaults.
 *
 * PE: FUN_004873b0 [MainScreenCompose] — close, the PE never scales.
 */
void nov_menu_layout_buttons6(int view_w,
                              int view_h,
                              const nov_menu_colr_layout *colr,
                              const int (*sizes)[2],
                              nov_menu_btn_rect out_rects[6]);

/*
 * Return NOV_MENU_* if (mx,my) is inside a button, else -1.
 *
 * PE: FUN_00475e20 [SpritePtInMask] — close, the PE tests the pixel mask.
 */
/*
 * Which button is under the cursor. With `sprites`, the hit is tested
 * against the button art's pixel mask — the PE's SpritePtInMask
 * (FUN_00475e20) — so the gaps between the shaped buttons are misses.
 * NULL sprites (or a button with no art) fall back to the rectangle.
 */
struct nov_sprite;
int nov_menu_hit_button6(int mx,
                         int my,
                         const nov_menu_btn_rect rects[6],
                         const struct nov_sprite *sprites);

/*
 * Map PE-style lowercase hotkey to NOV_MENU_* or -1.
 * n/o/c/q/e/p/a (c = Continue alias for open).
 *
 * PE: FUN_004872a0 [MainScreenHotkeys] — close, `c` is ours.
 */
int nov_menu_hotkey_to_action(int ch);

/* Wrap selection in [0, n_items). delta ±1. PE: none — keyboard aid. */
int nov_menu_nav(int selected, int delta, int n_items);

/*
 * Pure PE action decision (no I/O, no SDL).
 *
 * pilot_loaded  — PE DAT_00596d28: pilot already in memory
 * save_exists   — on-disk pilot file present (or file dialog would succeed)
 * confirm_new   — user confirmed New when pilot_loaded (PE STR# 0x8c idx 8)
 *
 * PE: FUN_00486ed0 [MainScreenAction] — subset, the decision half.
 */
typedef struct nov_menu_decision {
    int quit;                /* exit process / leave main screen */
    int enter_space;         /* leave menu into play */
    int start_new;           /* reset to fresh pilot then enter_space */
    int open_save;           /* load save then enter_space */
    int wait_confirm_new;    /* New blocked until confirm_new */
    int open_failed_no_save; /* Open with no file — stay on menu */
    int resume;              /* e: enter with already-loaded pilot */
    int resume_blocked;      /* e with no pilot — stay, PE beeps */
    int open_prefs;          /* p: show prefs UI */
    int open_about;          /* a: show about / calendar path */
} nov_menu_decision;

void nov_menu_decide(int action,
                     int pilot_loaded,
                     int save_exists,
                     int confirm_new,
                     nov_menu_decision *out);

/* Build absolute path to default save under root/Pilots/. PE: none. */
void nov_menu_save_path(char *out, size_t out_sz, const char *game_root);

/* 1 if default save file exists and is readable. PE: none. */
int nov_menu_save_exists(const char *game_root);

/*
 * Slide-in / logo animation (MainScreenLoadAnims 0048bc90 +
 * MainScreenAnimTick 0048bfb0). All PE timing is in Mac ticks (1/60 s).
 *
 * The PE staggers start frames (slide0 = -1, next = rint(prev − frames*0.5)),
 * advances one frame per tick (60 fps) on all three slides; the logo picks a
 * random frame (≠ previous) every 5 ticks. Buttons i and i+3 appear when
 * slide i frame >= max (MainScreenCompose 004873b0).
 * docs/re/main-menu.md.
 *
 * PE: FUN_0048bc90 + FUN_0048bfb0 — match.
 */
typedef struct nov_menu_anim {
    int slide_frame[3]; /* current; may be negative while staggered */
    int slide_max[3];   /* y_tiles from spïn 608–610 */
    int logo_frame;
    int logo_max;       /* y_tiles from spïn 606 */
    int slide_done;     /* 1 when all slides finished */
    unsigned last_slide_ms;
    unsigned last_logo_ms;
} nov_menu_anim;

/*
 * Init from slide/logo frame counts (y_tiles). zeros if counts invalid.
 *
 * PE: FUN_0048bc90 [MainScreenLoadAnims] — match.
 */
void nov_menu_anim_init(nov_menu_anim *a,
                        const int slide_max[3],
                        int logo_max);

/*
 * Slide edge events from one tick call (for snd 602/603 cues).
 *
 * PE: FUN_0048bfb0 [MainScreenAnimTick] — match, the PE plays the cues
 * from the same two edges.
 */
typedef struct nov_menu_anim_ev {
    int slide_started[3];  /* frame reached 0 this call */
    int slide_finished[3]; /* frame reached max this call */
} nov_menu_anim_ev;

/*
 * Advance animation using ms clock; PE rates (slides 60 fps, logo 5 ticks).
 * skip_anim=1 jumps all slides to done (PE click snap; no events emitted).
 * ev may be NULL.
 *
 * PE: FUN_0048bfb0 [MainScreenAnimTick] — close, we run off a ms clock.
 */
void nov_menu_anim_tick_ev(nov_menu_anim *a,
                           unsigned now_ms,
                           int skip_anim,
                           nov_menu_anim_ev *ev);

/* Back-compat wrapper for nov_menu_anim_tick_ev. PE: none. */
void nov_menu_anim_tick(nov_menu_anim *a, unsigned now_ms, int skip_anim);

/*
 * Rollover glow fade (MainScreenHoverTick 0048c210 +
 * MainScreenRolloverDraw 0048c580).
 *
 * spïn 607 frame i = glow for button i; frame count−1 = neutral (none).
 * Level 0..32 in ±4 steps, at most one step per tick: fade in on the
 * current target, fade out before switching targets, switch at level 0.
 * Draw alpha = level/32 (PE 16-bit blend path).
 *
 * PE: FUN_0048c210 + FUN_0048c580 — close, the PE only fades out in
 * 16-bit colour.
 */
enum { NOV_MENU_HOVER_MAX = 32, NOV_MENU_HOVER_STEP = 4 };

typedef struct nov_menu_hover {
    int cur;   /* rollover frame currently shown (button 0..5 or neutral) */
    int level; /* 0..32 */
    unsigned last_ms;
} nov_menu_hover;

/* lit=1 pre-lights cur at full level. PE: FUN_0048c210 — subset. */
void nov_menu_hover_init(nov_menu_hover *h, int neutral_frame, int lit);

/*
 * One PE hover evaluation (rate-limited to one step per 1/60 s).
 * hit = hovered button 0..5, or -1 for none (target becomes
 * neutral_frame). `slides_done` gates the rollover: the PE suppresses it
 * (level 0, no advance) until all three slides have finished.
 *
 * PE: FUN_0048c210 [MainScreenHoverTick] — match; the PE hit-tests too.
 */
void nov_menu_hover_tick(nov_menu_hover *h,
                         unsigned now_ms,
                         int hit,
                         int neutral_frame,
                         int slides_done);

/*
 * Uniform art transform. PE never scales: origin = window center −
 * (512, 384) (MainScreenTitleDraw 00488380). The engine scales the
 * 1024×768 art uniformly to cover the view; every element (logo, slides,
 * buttons, rollover) must use this same transform or it drifts off the art.
 *
 * PE: none — the PE never scales the art.
 */
typedef struct nov_menu_xform {
    float scale;
    float ox;
    float oy;
} nov_menu_xform;

void nov_menu_xform_cover(int view_w, int view_h, nov_menu_xform *out);
void nov_menu_xform_apply(const nov_menu_xform *x,
                          int pe_x,
                          int pe_y,
                          int *out_x,
                          int *out_y);

/* 1 if button 0..5 should be drawn. PE: FUN_004873b0 — match. */
int nov_menu_anim_btn_visible(const nov_menu_anim *a, int btn_index);

/* Clamp logo frame for drawing. PE: FUN_0048c3c0 — subset. */
int nov_menu_anim_logo_frame(const nov_menu_anim *a);

/* Slide frame for drawing, or -1. PE: FUN_0048c3c0 — match. */
int nov_menu_anim_slide_draw_frame(const nov_menu_anim *a, int slide_index);

#ifdef __cplusplus
}
#endif

#endif /* NOV_MENU_H */
