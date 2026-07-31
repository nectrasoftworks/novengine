/*
 * The novengine app state: the definitions behind src/nov_app_state.h.
 *
 * These sat in main.c beside main() itself, which meant no test binary
 * could ever link them — a harness cannot link a translation unit that
 * defines main. Splitting them out changes nothing about the program and
 * makes the app layer reachable from a harness for the first time.
 *
 * File scope on purpose, mirroring the PE's own globals (player
 * @DAT_005912a0, prefs @DAT_005914xx).
 */
#include "nov_char.h"
#include "nov_cron.h"
#include "nov_flet.h"
#include "nov_asteroid.h"
#include "nov_combat.h"
#include "nov_desc.h"
#include "nov_display.h"
#include "nov_desc_expand.h"
#include "nov_ditl.h"
#include "nov_escort.h"
#include "nov_font.h"
#include "nov_govt.h"
#include "nov_hail.h"
#include "nov_interf.h"
#include "nov_ion.h"
#include "nov_jam.h"
#include "nov_keys.h"
#include "nov_hyper.h"
#include "nov_legal.h"
#include "nov_map.h"
#include "nov_menu.h"
#include "nov_dialog.h"
#include "nov_plt.h"
#include "nov_prefs.h"
#include "nov_rank.h"
#include "nov_save.h"
#include "nov_sound.h"
#include "nov_galaxy.h"
#include "nov_intf.h"
#include "nov_misn.h"
#include "nov_nebu.h"
#include "nov_path.h"
#include "nov_phys.h"
#include "nov_pers.h"
#include "nov_pict.h"
#include "nov_pilotlog.h"
#include "nov_profile.h"
#include "nov_validate.h"
#include "nov_port.h"
#include "nov_rle.h"
#include "nov_rmap.h"
#include "nov_shan.h"
#include "nov_ship.h"
#include "nov_starfield.h"
#include "nov_spob.h"
#include "nov_store.h"
#include "nov_strl.h"
#include "nov_trade.h"
#include "nov_traffic.h"
#include "nov_world.h"

#include "nov_port_ui.h"
#include "nov_status.h"

#include "nov_app.h"
#include "nov_app_state.h"

#include <SDL.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <dirent.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


/*
 * Live pref mirrors: the draw/sim paths read these instead of threading
 * nov_prefs everywhere (PE keeps its prefs in DAT_005914xx globals).
 */
int g_prefs_glows = 1;
float g_prefs_bright = 1.0f;
/*
 * Preference toggles that gate optional effects. The dialog stores all
 * of them; these are the ones the engine acts on.
 */
int g_prefs_running_lights = 1;
int g_prefs_weapon_fx = 1;
int g_prefs_ambient_snd = 1;


/*
 * Rank table. The PE keeps this as a global (DAT_005914c4) consulted from
 * the spaceport, the crime handler, the daily tick and the hail path, so a
 * file-scope table matches how it is used.
 */
nov_rank_table ranks;

/*
 * crön — the timed events that move the universe's story on. Evaluated
 * once per game day, alongside rank salary and tribute.
 */
nov_cron_table crons;

/*
 * flët — whole fleets that drop into a system together. A flagship plus
 * its escorts, gated by LinkSyst and AppearOn.
 */
nov_flet_table flets;

/*
 * The galaxy map. File-scope because hyperspace arrival happens inside a
 * helper that must advance a plotted route, the same reason ranks, govts
 * and the legal tables live here.
 */
nov_map_state map;

/*
 * Jumps still owed by oütf ModType 32 after the current one lands. The
 * main loop chains into the next hop of the plotted course while this is
 * positive.
 */
int g_multi_jump_left;

/*
 * Reinforcement state for the system the player is in (PE keeps these on
 * the sÿst runtime record at +0xc4 and +0xc8): the cooldown before
 * another call is possible, and the flag the engine sets once a call has
 * been inhibited so it stops trying.
 */
float g_reinforce_cooldown;
int   g_reinforce_blocked;
float          flet_accum;

/*
 * PE 0047f9c0: every refused repair/refuel fee raises the next demand
 * by 1000 credits. Cleared when a fee is actually paid.
 */
int g_assist_refusals;

/*
 * Which system holds the stellar the player has dominated, for the map's
 * green ring. The pilot only records the spöb id, so the map answers this
 * through a lookup the main loop keeps current.
 */
nov_i16 g_dominated_syst = -1;

nov_govt_table govts;

/*
 * Legal records and the system topology they propagate over — PE keeps
 * these as globals (DAT_00733bc8), and mission failure needs them from
 * inside the landing helpers.
 */
nov_legal legal;
nov_legal_map legal_map;

/*
 * PE SpritePtInMask (FUN_00475e20): main-screen buttons hit-test against the
 * sprite's pixel mask, not the bounding rect — the art is rounded so corner
 * clicks must fall through. Maps the window point back into frame-0 pixels
 * (buttons are drawn scaled by the cover transform) and tests alpha.
 * Sprites missing → rect test (text-fallback menu).
 */
int menu_hit_mask6(int mx,
                          int my,
                          const nov_menu_btn_rect rects[6],
                          const nov_sprite sprites[6])
{
    int i;
    if (rects == NULL) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        const nov_sprite *sp;
        const nov_u8 *fr;
        int sx;
        int sy;
        if (rects[i].w <= 0 || rects[i].h <= 0 || mx < rects[i].x ||
            my < rects[i].y || mx >= rects[i].x + rects[i].w ||
            my >= rects[i].y + rects[i].h) {
            continue;
        }
        sp = sprites != NULL ? &sprites[i] : NULL;
        if (sp == NULL || sp->pixels == NULL || sp->width <= 0 ||
            sp->height <= 0 ||
            (fr = nov_sprite_frame(sp, 0)) == NULL) {
            return i; /* no mask available — rect hit */
        }
        sx = (mx - rects[i].x) * sp->width / rects[i].w;
        sy = (my - rects[i].y) * sp->height / rects[i].h;
        if (sx >= 0 && sx < sp->width && sy >= 0 && sy < sp->height &&
            fr[((size_t)sy * (size_t)sp->width + (size_t)sx) * 4u + 3u] != 0) {
            return i;
        }
    }
    return -1;
}


/*
 * The app state. File scope, like the PE's own globals
 * (player @DAT_005912a0, prefs @DAT_005914xx): every mode handler
 * reads and writes these directly instead of threading ~130 locals
 * through every call.
 */
const char *root = "EV Nova";
/*
 * The hull shown before a pilot is chosen, from the scenario's default
 * chär, so it matches what a new pilot actually flies. Only --ship
 * overrides it.
 */
nov_i16 ship_override = -1;
nov_store store;
nov_world world;
nov_combat combat;
nov_traffic traffic;
nov_player_vitals vitals;
nov_nebu_set nebulae;
hyper_dests hyper;
nov_galaxy galaxy;
nov_hyper hyper_state;
nov_asteroid_field roids;
/*
 * PE's display state, filled by the updater pass inside the frame and
 * consumed by the blit. One array per object kind, matching the
 * per-kind updaters at slots 3 and 16-22.
 */
nov_disp disp_stellar[NOV_WORLD_MAX_STELLARS];
nov_disp disp_roid[NOV_ROID_MAX];
nov_disp disp_star[NOV_STARFIELD_MAX];
nov_disp disp_ship[NOV_MAX_NPCS];
nov_i16 roid_syst = -1;
/*
 * FPS readout (PE GameLoop 00417600, toggled by DAT_0073548d): count
 * frames and every 0x78 ticks report frames * 60 / elapsed. Strings are
 * STR# 2002 idx 282 "Calculating FPS..." and 283 "fps".
 */
int fps_show = 0;
int fps_frames = 0;
Uint32 fps_since = 0;
nov_dialog map_find_dlg;
int map_find_open = 0;
char map_find_text[64];
nov_starfield starfield;
nov_misn_log missions;
nov_misn_offer misn_offers[NOV_MISN_OFFER_MAX];
int misn_offer_count = 0;
int misn_offer_sel = 0;
int misn_offer_loc = NOV_MISN_LOC_COMPUTER;
nov_calendar cal;
nov_escort_fleet escorts;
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
nov_status_bar sbar;
nov_port_ui pui;
int nebu_w = 0;
int nebu_h = 0;
int last_frame = -1;
int scale = 1; /* Original draws 1:1 world pixels (BaseXSize). */
int mode = MODE_MENU; /* PE main screen before space (FUN_00486880) */
int menu_sel = 0;     /* NOV_MENU_* 0..5 — PE params */
int menu_pilot_loaded = 0; /* PE DAT_00596d28 */
int menu_confirm_new = 0;  /* PE New confirm after pilot loaded */
int menu_phase = 0; /* 0=splash PICT 131, 1=main screen (PE boot order) */
/*
 * PE main-screen modals (00486ed0): 1=prefs (DLOG 4003 / 00488650),
 * 2=about (00486120), 3=new pilot (0048a7e0), 4=open pilot
 * (004c9e90 file dialog), 5=confirm (ALRT STR# 140).
 */
int menu_overlay = MENU_OVL_NONE;
nov_dialog menu_dlg;
nov_prefs prefs;
nov_ditl prefs_ditl;
int prefs_ditl_ok = 0;
/* Key Settings overlay (5): DITL 4002, plus the row awaiting a key. */
nov_ditl keys_ditl;
int keys_ditl_ok = 0;
int keys_armed = -1;
/*
 * Development-only keys (ship cycling, teleport). The original has no
 * such controls, so they stay off unless NOV_DEBUG is set.
 */
int debug_keys;
nov_keymap keys_backup;
char newp_name[32];
char newp_ship[32];
char newp_file[48]; /* PE FUN_00497900 file-name entry */
int newp_gender = 1;
int newp_strict = 0;
/* Active pilot file (Pilots/<name>); F5/F9 stick to it (PE behavior). */
char pilot_file[80];
/* Captain Hector (flag-gated): prefs "hector" or NOV_HECTOR env. */
int hector_on = 0;
float hector_accum = 0.0f;
float bomb_accum = 0.0f;
int base_ship_strength = 1; /* shïp 128 Strength (CalcAIOdds scale) */
/* Pending hail mission offer (PE 00442510 accept/decline). */
nov_misn pending_misn;
nov_i16 pending_misn_id = -1;
int escort_hail_npc = -1; /* escort awaiting a dismissal order */
int open_sel = 0;
char open_names[16][64];
int open_count = 0;
int confirm_kind = 0; /* 1=new pilot over existing, 2=quit */
char confirm_msg[256];
int menu_dlg_action = NOV_DLG_ACT_NONE;
Uint32 menu_splash_until = 0;
SDL_Texture *menu_title_tex = NULL;
SDL_Texture *menu_splash_tex = NULL;
int menu_title_w = 0;
int menu_title_h = 0;
int menu_splash_w = 0;
int menu_splash_h = 0;
nov_menu_btn_rect menu_btns[6];
/* PE spïn 600–605 → rleD main-menu button sprites (2 frames each). */
nov_sprite menu_btn_sp[6];
SDL_Texture *menu_btn_tex[6][2]; /* [btn][frame] idle/selected */
int menu_btn_sizes[6][2];
int menu_btn_loaded = 0;
/* PE spïn 606 logo + 608–610 slides (PICT strips) + cölr layout. */
nov_menu_colr_layout menu_colr;
nov_menu_anim menu_anim;
SDL_Texture *menu_logo_tex[16];
int menu_logo_n = 0;
int menu_logo_cw = 0;
int menu_logo_ch = 0;
SDL_Texture *menu_slide_tex[3][16];
int menu_slide_n[3];
int menu_slide_cw[3];
int menu_slide_ch[3];
/*
 * PE spïn 607 rollover panel: a fixed-position icon display (cölr
 * +0xe4), frame i = full icon art for button i (DNA-person, up-arrow
 * figure, …), last frame = neutral glyphs shown when nothing is
 * hovered. Cross-faded by level/32 — not a per-button glow overlay.
 */
SDL_Texture *menu_roll_tex[16];
int menu_roll_n = 0;
int menu_roll_cw = 0;
int menu_roll_ch = 0;
nov_menu_hover menu_hover;
nov_menu_xform menu_xf;
int menu_pressed = -1; /* button held by mouse (PE MainScreenClickTrack) */
int menu_press_off = 0; /* held but dragged off all buttons (snd 601) */
int menu_kb_nav = 0;    /* arrows drive rollover; mouse motion clears */
char menu_pnl_lbl[7][48]; /* STR# 2002 labels 251/255/256/278/279/254/252 */
char menu_pnl_nopilot[128]; /* STR# 2002 idx 0x114 no-pilot notice */
/*
 * PE pilot-panel ship thumbnail: target picture PICT 3000+idx
 * (FUN_004aeda0 table DAT_00596d44), drawn additively (QuickDraw
 * addOver) centered on art cx, top at cy+280 (004873b0).
 */
int land_screen = LAND_HUB;
float land_dwell = 0.0f;
/* Ambient spaceport sound: replay timer in seconds, <= 0 means play. */
float ambient_timer = 0.0f;
int hub_ids[HUB_MAX];
int hub_n = 0;
int hub_sel = 0;
int trade_sel = 0;
int running = 1;
int fire_primary = 0;
int fire_secondary = 0;
int afterburning = 0;
float ab_drain = 0.0f;
float fuel_regen_accum = 0.0f; /* PE GetFuelRegen (scoop/ramscoop) */
int fuel_tenths = 0;
float traffic_arrival_accum = 0.0f;
const nov_stellar *landed = NULL;
const nov_stellar *land_tgt;
float cam_x;
float cam_y;

