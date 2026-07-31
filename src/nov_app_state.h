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
extern nov_i16 start_id;
extern nov_i16 ship_override;
extern nov_i16 syst_id;
extern nov_store store;
extern nov_world world;
extern nov_combat combat;
extern nov_traffic traffic;
extern nov_player_vitals vitals;
extern nov_nebu_set nebulae;
extern hyper_dests hyper;
extern nov_galaxy galaxy;
extern nov_hyper hyper_state;
extern nov_asteroid_field roids;
extern nov_disp disp_stellar[NOV_WORLD_MAX_STELLARS];
extern nov_disp disp_roid[NOV_ROID_MAX];
extern nov_disp disp_star[NOV_STARFIELD_MAX];
extern nov_disp disp_ship[NOV_MAX_NPCS];
extern nov_i16 roid_syst;
extern int fps_show;
extern int fps_frames;
extern Uint32 fps_since;
extern nov_dialog map_find_dlg;
extern int map_find_open;
extern char map_find_text[64];
extern nov_starfield starfield;
extern float star_prev_x;
extern float star_prev_y;
extern nov_i16 star_syst;
extern nov_misn_log missions;
extern nov_misn_offer misn_offers[NOV_MISN_OFFER_MAX];
extern int misn_offer_count;
extern int misn_offer_sel;
extern int misn_offer_loc;
extern nov_calendar cal;
extern nov_escort_fleet escorts;
extern nov_pilot pilot;
extern nov_port_outfit_list outfit_shop;
extern nov_port_ship_list ship_shop;
extern const nov_nebu *active_nebu;
extern game_ship player;
extern SDL_Window *win;
extern SDL_Renderer *ren;
extern SDL_Texture *tex;
extern SDL_Texture *nebu_tex;
extern SDL_Texture *land_tex;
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
extern int hector_on;
extern float hector_accum;
extern float bomb_accum;
extern int base_ship_strength;
extern nov_misn pending_misn;
extern nov_i16 pending_misn_id;
extern int escort_hail_npc;
extern int open_sel;
extern char open_names[16][64];
extern int open_count;
extern int confirm_kind;
extern char confirm_msg[256];
extern int menu_dlg_action;
extern int keys_injected;
extern Uint32 menu_splash_until;
extern SDL_Texture *menu_title_tex;
extern SDL_Texture *menu_splash_tex;
extern int menu_title_w;
extern int menu_title_h;
extern int menu_splash_w;
extern int menu_splash_h;
extern nov_menu_btn_rect menu_btns[6];
extern nov_sprite menu_btn_sp[6];
extern SDL_Texture *menu_btn_tex[6][2];
extern int menu_btn_sizes[6][2];
extern int menu_btn_loaded;
extern nov_menu_colr_layout menu_colr;
extern nov_menu_anim menu_anim;
extern SDL_Texture *menu_logo_tex[16];
extern int menu_logo_n;
extern int menu_logo_cw;
extern int menu_logo_ch;
extern SDL_Texture *menu_slide_tex[3][16];
extern int menu_slide_n[3];
extern int menu_slide_cw[3];
extern int menu_slide_ch[3];
extern nov_sprite menu_roll_sp;
extern SDL_Texture *menu_roll_tex[16];
extern int menu_roll_n;
extern int menu_roll_cw;
extern int menu_roll_ch;
extern nov_menu_hover menu_hover;
extern nov_menu_xform menu_xf;
extern int menu_pressed;
extern int menu_press_off;
extern int menu_kb_nav;
extern char menu_pnl_lbl[7][48];
extern char menu_pnl_nopilot[128];
extern int land_screen;
extern float land_dwell;
extern float ambient_timer;
extern int map_links_only;
extern int hub_ids[HUB_MAX];
extern int hub_n;
extern int hub_sel;
extern int trade_sel;
extern int running;
extern int fire_primary;
extern int fire_secondary;
extern int afterburning;
extern float ab_drain;
extern float fuel_regen_accum;
extern int fuel_tenths;
extern float traffic_arrival_accum;
extern Uint32 prev_ticks;
extern char title[320];
extern const nov_stellar *landed;
extern const nov_stellar *land_tgt;
extern float cam_x;
extern float cam_y;
extern nov_map_state map;
extern int g_multi_jump_left;
extern float g_reinforce_cooldown;
extern int g_reinforce_blocked;
extern float flet_accum;
extern int g_assist_refusals;

/* main.c: PE SpritePtInMask hit-test, shared with the mouse handlers. */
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
