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
#include "nov_rnd.h"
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
/* PE DAT_005914e0 inverted; factory default on (FUN_004b4320 writes 0). */
int g_prefs_hyper_fx = 1;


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
nov_oops_table oopses;
nov_junk_table junks;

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

/*
 * Reinforcement state for the system the player is in (PE keeps these on
 * the sÿst runtime record at +0xc4 and +0xc8): the cooldown before
 * another call is possible, and the flag the engine sets once a call has
 * been inhibited so it stops trying.
 */

/*
 * PE 0047f9c0: every refused repair/refuel fee raises the next demand
 * by 1000 credits. Cleared when a fee is actually paid.
 */
int g_assist_refusals;

/*
 * The bribe escalation (PE DAT_007d17e4's permanent +1000 per insult):
 * every walked-away bribe raises the next demand for the rest of the
 * session.
 */
int g_bribe_extra;

/*
 * Which system holds the stellar the player has dominated, for the map's
 * green ring. The pilot only records the spöb id, so the map answers this
 * through a lookup the main loop keeps current.
 */
nov_i16 g_dominated_syst = -1;

/* The player's per-frame intents and counters, as one thing. */
player_accum g_player_acc;

/* Main-screen art, loaded once at boot. */
menu_art g_menu_art;

/* Where everything landed on screen this frame. */
display_pass g_disp;

/* The tick's occasional-work timers. */
tick_scratch g_tick;

/* Everything a playthrough changes. */
sim_state g_sim;

/*
 * The bottom-left message line — PE FUN_0047e2d0 writes the text to
 * DAT_0073130c and arms DAT_00597a12 with 240 ticks (eight seconds at
 * 30 Hz); FUN_0042f1b0 counts it down and erases the line. One slot, no
 * queue: a new message simply replaces the old one, as in the PE.
 */
char  g_msg_text[256];
float g_msg_time;

static int g_msg_suppressed;

/*
 * The suppression gate is the PE's DAT_007354aa: with it raised the
 * presenter returns immediately and the message line stays silent
 * wholesale — this is that byte's writer.
 *
 * PE: none — writer for the message-suppression gate.
 */
void nov_message_suppress(int on)
{
    g_msg_suppressed = on ? 1 : 0;
}

/*
 * Replace the message line and re-arm its timer.
 *
 * PE: FUN_0047e2d0 — subset. That function is the whole message
 * presenter: it takes seven parameters, stashes the text in two buffers
 * (0xff and 0xfe wide), converts Pascal to C, sets the font, size and
 * face from its arguments, optionally adds a style, draws through the
 * offscreen port and blits. This keeps the text and a timer, which is
 * ours — the PE holds no timer here at all.
 */
void nov_message_post(const char *text)
{
    if (g_msg_suppressed) {
        return; /* DAT_007354aa: the line is switched off wholesale */
    }
    if (text == NULL || text[0] == '\0') {
        return;
    }
    snprintf(g_msg_text, sizeof(g_msg_text), "%s", text);
    g_msg_time = 8.0f;
    printf("%s\n", text);
}

/*
 * "Launching from Earth on July 9th, 1177 NC." — STR# 2002: a lead
 * fragment picked at random from [55..59] (they all mean the same thing;
 * the PE varies them for flavour), the stellar, [60] "on", the date.
 * nov_rnd keeps the pick reproducible under a pinned sequence.
 *
 * PE: FUN_00455e10 — subset, only the line PE composes on takeoff: STR#
 * 2002 0x37 + random(5), the stellar name, 0x3c, then FormatDate, posted
 * through 0047e2d0.
 */
void post_launch_message(const nov_store *st,
                         const char *spob_name,
                         const nov_calendar *cal)
{
    char lead[64];
    char on[16];
    char date[96];
    char line[256];

    if (st == NULL || spob_name == NULL) {
        return;
    }
    if (nov_strl_get_one(st, 2002, 55 + nov_rnd(5), lead, sizeof(lead)) !=
            NOV_OK ||
        nov_strl_get_one(st, 2002, 60, on, sizeof(on)) != NOV_OK) {
        return;
    }
    nov_calendar_format(cal, st, date, sizeof(date));
    snprintf(line, sizeof(line), "%s %s %s %s.", lead, spob_name, on, date);
    nov_message_post(line);
}

/*
 * "Jumping into the Sol system on ..." — lead by how you arrived:
 * STR# 2002 [43] normal entry, [44] hyperjump, [45] plain arrival, [46]
 * hypergate, [47] wormhole; then the system, [48] "system on", the date.
 *
 * PE: FUN_0044f3d0 — subset, only the arrival line. The PE's lead is
 * NOT chosen by how you arrived: it is rnd(3) over STR# 2002 43/44/45,
 * and entries 46/47 are never used on this path. System name, 0x30,
 * FormatDate, posted through 0047e2d0.
 */
void post_arrival_message(const nov_store *st,
                          const char *syst_name,
                          const nov_calendar *cal,
                          int how)
{
    char lead[64];
    char mid[32];
    char date[96];
    char line[256];

    if (st == NULL || syst_name == NULL) {
        return;
    }
    if (how < 43 || how > 47) {
        how = 44;
    }
    if (nov_strl_get_one(st, 2002, how, lead, sizeof(lead)) != NOV_OK ||
        nov_strl_get_one(st, 2002, 48, mid, sizeof(mid)) != NOV_OK) {
        return;
    }
    nov_calendar_format(cal, st, date, sizeof(date));
    snprintf(line, sizeof(line), "%s %s %s %s.", lead, syst_name, mid, date);
    nov_message_post(line);
}

/*
 * The HUD skin — PE FUN_004cda50. Seven ïntf resources ship, one per
 * storyline, and the game picks by the *hull the player is flying*: the
 * ship's inherent combat government, else its inherent attributes
 * government, supplies a gövt whose Interface field names the ïntf. The
 * Bible says it outright — "ID of an ntf resource to use when the player
 * is flying a ship whose inherent attributes govt or inherent combat
 * govt is equal to this govt type" — and the shipped data agrees exactly:
 * Federation hulls give ïntf 130 "Federation Status bar", pirate hulls
 * 133 "Pirate status bar". Anything unresolved falls back to 128.
 *
 * PE: FUN_004cda50 — subset. That function is the ïntf PARSER, which
 * nov_intf_parse already anchors; the id derivation modelled here is
 * the caller's, class+0x9f6 else class+0x9f4 then gövt+0x42, floored at
 * 128.
 *
 * Note the order: the PE tries +0x9f6, the ATTRIBUTES government,
 * before +0x9f4, the combat one — which is inherent_govt then
 * inherent_combat_govt now that the parser fills the bands the
 * loader's way round.
 */
void sync_status_bar_intf(void)
{
    nov_i16 want = 128;
    nov_i16 g = g_sim.player.cls.inherent_govt;

    if (g < 0) {
        g = g_sim.player.cls.inherent_combat_govt;
    }
    if (g >= 0) {
        const nov_govt *gv = nov_govt_get(&govts, (nov_i16)(g + 128));

        if (gv != NULL && gv->interface_id >= 128) {
            want = gv->interface_id;
        }
    }
    if (want == sbar.intf_id && sbar.loaded) {
        return;
    }
    if (nov_status_bar_load(&sbar, ren, &store, want) != NOV_OK &&
        want != 128) {
        /* A scenario can name an ïntf it does not ship; 128 always exists. */
        (void)nov_status_bar_load(&sbar, ren, &store, 128);
    }
}

/* The spaceport screen and what it is showing. */
port_state g_port;

nov_govt_table govts;
/*
 * AvailRandom's per-mission rolls. The Bible re-rolls these on every
 * warp into a system, which is what keeps the bar's contents moving;
 * they are deliberately not saved.
 */
nov_misn_rolls misn_rolls;
/*
 * The one available-mission list. Rebuilt on landing and when a mission
 * changes state, exactly as the PE rebuilds its own; every port surface
 * reads its own AvailLoc out of it rather than sweeping the resources
 * again (nov_misn.h, FUN_0043cf00).
 */
nov_misn_pool misn_pool;

/*
 * Legal records and the system topology they propagate over — PE keeps
 * these as globals (DAT_00733bc8), and mission failure needs them from
 * inside the landing helpers.
 */
nov_legal_map legal_map;

/*
 * PE SpritePtInMask (FUN_00475e20): main-screen buttons hit-test against the
 * sprite's pixel mask, not the bounding rect — the art is rounded so corner
 * clicks must fall through. Maps the window point back into frame-0 pixels
 * (buttons are drawn scaled by the cover transform) and tests alpha.
 * Sprites missing → rect test (text-fallback menu).
 *
 * PE: FUN_00475e20 [SpritePtInMask] — close, PE's predicate takes one
 * sprite; this walks the six main-screen buttons and adds the rect
 * fallback for when the rlëDs are absent.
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
nov_nebu_set nebulae;
nov_galaxy galaxy;
/*
 * PE's display state, filled by the updater pass inside the frame and
 * consumed by the blit. One array per object kind, matching the
 * per-kind updaters at slots 3 and 16-22.
 */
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
nov_dialog trade_qty_dlg;
int trade_qty_open = 0;
int trade_qty_mode = 0;
int trade_qty_max = 0;
char trade_qty_text[16];
SDL_Window *win = NULL;
SDL_Renderer *ren = NULL;
SDL_Texture *tex = NULL;
SDL_Texture *nebu_tex = NULL;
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
int base_ship_strength = 1; /* shïp 128 Strength (CalcAIOdds scale) */
/* Pending hail mission offer (PE 00442510 accept/decline). */
int open_sel = 0;
char open_names[16][64];
int open_count = 0;
int confirm_kind = 0; /* 1=new pilot over existing, 2=quit */
char confirm_msg[256];
int menu_dlg_action = NOV_DLG_ACT_NONE;
Uint32 menu_splash_until = 0;
nov_menu_btn_rect menu_btns[6];
/* PE spïn 600–605 → rleD main-menu button sprites (2 frames each). */
/* PE spïn 606 logo + 608–610 slides (PICT strips) + cölr layout. */
nov_menu_colr_layout menu_colr;
nov_menu_anim menu_anim;
/*
 * PE spïn 607 rollover panel: a fixed-position icon display (cölr
 * +0xe4), frame i = full icon art for button i (DNA-person, up-arrow
 * figure, …), last frame = neutral glyphs shown when nothing is
 * hovered. Cross-faded by level/32 — not a per-button glow overlay.
 */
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
/* Ambient spaceport sound: replay timer in seconds, <= 0 means play. */
float ambient_timer = 0.0f;
int running = 1;

