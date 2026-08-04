/*
 * The novengine app state: main.c's former locals at file scope, the
 * shape of the PE's own globals. Defined in main.c; the event handlers
 * (nov_events.c) read and write them directly. App layer only —
 * include after nov_app.h.
 */
#ifndef NOV_APP_STATE_H
#define NOV_APP_STATE_H

#include "nov_app.h"
#include "nov_menu.h"
#include "nov_status.h"

extern const char *root;
extern nov_i16 ship_override;
extern nov_store store;
extern nov_nebu_set nebulae;
extern nov_galaxy galaxy;
extern nov_misn_rolls misn_rolls;
extern nov_misn_pool misn_pool;
extern int fps_show;
extern int fps_frames;
extern Uint32 fps_since;
extern nov_dialog map_find_dlg;
extern int map_find_open;
extern char map_find_text[64];
/*
 * The trade amount prompt (PE DLOG 1003, runner FUN_0049e8e0), opened
 * over the trade center by a modified Buy/Sell. Modal while open; the
 * field starts holding the cap, and a refused entry is refilled and
 * asked again rather than silently clamped.
 */
extern nov_dialog trade_qty_dlg;
extern int trade_qty_open;
extern int trade_qty_mode; /* 0 buy, 1 sell (PE param_2) */
extern int trade_qty_max;
extern char trade_qty_text[16];
extern SDL_Window *win;
extern SDL_Renderer *ren;
extern SDL_Texture *tex;
extern SDL_Texture *nebu_tex;
extern nov_status_bar sbar;
extern nov_port_ui pui;
extern int nebu_w;
extern int nebu_h;
extern int last_frame;
extern int scale;
extern int mode;
extern int menu_sel;
extern int menu_pilot_loaded;
extern int menu_confirm_new;
extern int menu_phase;
/*
 * Which modal is up over the main menu. These were bare literals spread
 * across nov_events.c and nov_frame.c until Confirm and Key Settings were
 * found sharing the value 5, which left the Confirm branch unreachable.
 */
enum {
    MENU_OVL_NONE = 0,
    MENU_OVL_PREFS = 1,
    MENU_OVL_ABOUT = 2,
    MENU_OVL_NEW_PILOT = 3,
    MENU_OVL_OPEN_PILOT = 4,
    MENU_OVL_KEYS = 5,
    MENU_OVL_CONFIRM = 6
};
extern int menu_overlay;
extern nov_dialog menu_dlg;
extern nov_prefs prefs;
extern nov_ditl prefs_ditl;
extern int prefs_ditl_ok;
extern nov_ditl keys_ditl;
extern int keys_ditl_ok;
extern int keys_armed;
extern int debug_keys;
extern nov_keymap keys_backup;
extern char newp_name[32];
extern char newp_ship[32];
extern char newp_file[48];
extern int newp_gender;
extern int newp_strict;
extern char pilot_file[80];
extern int base_ship_strength;
extern int open_sel;
extern char open_names[16][64];
extern int open_count;
extern int confirm_kind;
extern char confirm_msg[256];
extern int menu_dlg_action;
extern Uint32 menu_splash_until;
extern nov_menu_btn_rect menu_btns[6];
extern nov_menu_colr_layout menu_colr;
extern nov_menu_anim menu_anim;
extern nov_menu_hover menu_hover;
extern nov_menu_xform menu_xf;
extern int menu_pressed;
extern int menu_press_off;
extern int menu_kb_nav;
extern char menu_pnl_lbl[7][48];
extern char menu_pnl_nopilot[128];
extern float ambient_timer;
extern int running;
extern nov_map_state map;
extern int g_assist_refusals;
extern int g_bribe_extra;

/*
 * PE SpritePtInMask hit-test over the six main-screen buttons, shared
 * with the mouse handlers.
 *
 * PE: FUN_00475e20 [SpritePtInMask] — close, PE's predicate takes one
 * sprite; this walks the six and falls back to the rect.
 */
int menu_hit_mask6(int mx,
                   int my,
                   const nov_menu_btn_rect rects[6],
                   const nov_sprite sprites[6]);

/* nov_frame.c: per-mode simulation tick and draw frames. */
void menu_commit_dialogs(void);
void space_tick(float dt, int win_w, int win_h);
void menu_frame(int win_w, int win_h);
void map_frame(int win_w, int win_h,
               const nov_stellar *nearest,
               const nov_stellar *land_near);
void world_frame(int win_w, int win_h, int frame,
                 const nov_stellar *nearest,
                 const nov_stellar *land_near);

/* nov_events.c: one handler per SDL event type. */
void app_on_mouse_down(SDL_Event ev, int win_w, int win_h);
void app_on_text_input(SDL_Event ev);
void app_on_mouse_up(SDL_Event ev);
void app_on_mouse_motion(SDL_Event ev);
void app_on_keydown(SDL_Event ev);

#endif /* NOV_APP_STATE_H */
