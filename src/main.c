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

/* Which system holds this stellar, or -1. */

nov_govt_table govts;

/*
 * Legal records and the system topology they propagate over — PE keeps
 * these as globals (DAT_00733bc8), and mission failure needs them from
 * inside the landing helpers.
 */
nov_legal legal;
nov_legal_map legal_map;

#include "nov_port_ui.h"
#include "nov_status.h"

#include "nov_app.h"
#include "nov_app_state.h"


/* Original: |vx|,|vy| each ≤ 0.75/frame @ 30 Hz → 22.5 px/s continuous. */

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
 * through every call. Visible to this translation unit only.
 */
const char *root = "EV Nova";
/*
 * The hull shown before a pilot is chosen. Taken from the scenario's
 * default chär below, so it matches what a new pilot actually flies;
 * this used to be a hardcoded 133 (Starbridge), which is why the
 * pre-pilot view showed a ship the player would never get. -1 until
 * the chär is read, and only overridden by the --ship argument.
 */
/* Boot-only config: the live values are world.syst.id and player.id. */
static nov_i16 start_id = -1;
nov_i16 ship_override = -1; /* --ship, also applied to a new pilot */
static nov_i16 syst_id = 130; /* Sol */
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
static float star_prev_x = 0.0f;
static float star_prev_y = 0.0f;
static nov_i16 star_syst = -1;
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
static int keys_injected = 0;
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
static nov_sprite menu_roll_sp;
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
static Uint32 prev_ticks;
static char title[320];
const nov_stellar *landed = NULL;
const nov_stellar *land_tgt;
float cam_x;
float cam_y;

int main(int argc, char **argv)
{
    int rc = 0;
    int i;
    debug_keys = getenv("NOV_DEBUG") != NULL;

    for (i = 1; i < argc; i++) {
        if ((strcmp(argv[i], "--ship") == 0 || strcmp(argv[i], "-s") == 0) &&
            i + 1 < argc) {
            start_id = (nov_i16)atoi(argv[++i]);
            ship_override = start_id;
        } else if (strcmp(argv[i], "--system") == 0 && i + 1 < argc) {
            syst_id = (nov_i16)atoi(argv[++i]);
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            fprintf(stderr,
                    "Usage: %s [game-dir] [--ship ID] [--system ID]\n"
                    "  Arrows/WASD  turn & thrust (down = flip & brake)\n"
                    "  Tab          afterburner (needs burner outfit + fuel)\n"
                    "  Space        fire primary\n"
                    "  X / LShift   fire secondary\n"
                    "  L            land (green box) / lift off\n"
                    "  H            hyperspace map (↑↓ select, J jump)\n"
                    "  Landed:      ↑↓ menu  Enter open/buy  V sell  Esc back\n"
                    "  R            reset near first stellar (+ full fuel)\n"
                    "  , / .        prev / next ship (or cycle hyper dest)\n"
                    "  [/]          zoom\n"
                    "  A            abort active mission (landed)\n"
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
    nov_calendar_init(&cal);
    nov_escort_init(&escorts);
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

    /*
     * PE's loader emits these while building its tables; they are how
     * plug-in authors find broken references. Quiet on a clean scenario.
     */
    {
        int nw = nov_validate_run(&store, NULL, NULL);

        if (nw > 0) {
            printf("  scenario: %d data warning(s)\n", nw);
        }
    }
    /*
     * PE registers named profiler slots and brackets each phase of the
     * frame with Begin/End (0046fde0 / 0046fe20 / 0046fe80). Same slots,
     * same nesting.
     */
    nov_profile_reset();
    nov_profile_register(0, "GameLoop");
    nov_profile_register(1, "FrameSimUpdate");
    nov_profile_register(2, "UpdatePlayer");
    nov_profile_register(3, "Traffic");
    nov_profile_register(4, "Display");
    nov_rank_table_init(&ranks);
    {
        int nr = nov_rank_table_load(&ranks, &store);
        printf("  ränks: %d loaded\n", nr);
    }
    {
        int nc = nov_cron_load(&crons, &store);
        printf("  cröns: %d timed events\n", nc);
    }
    {
        int nf = nov_flet_load(&flets, &store);
        printf("  flëts: %d fleets\n", nf);
    }
    nov_map_init(&map);
    nov_asteroid_field_init(&roids);
    map_find_text[0] = '\0';
    memset(&map_find_dlg, 0, sizeof(map_find_dlg));
    nov_hyper_init(&hyper_state);
    nov_starfield_init(&starfield);
    if (nov_starfield_load(&starfield, &store) != NOV_OK) {
        printf("  starfield: spïn %d unavailable\n", NOV_STARFIELD_SPIN);
    } else {
        printf("  starfield: spïn %d → %dx%d × %d frames\n",
               NOV_STARFIELD_SPIN, starfield.sprite.width,
               starfield.sprite.height, starfield.sprite.frame_count);
    }
    if (nov_world_load_system(&world, &store, syst_id) != NOV_OK) {
        fprintf(stderr, "Could not load system %d\n", (int)syst_id);
        nov_galaxy_free(&galaxy);
    nov_starfield_free(&starfield);
    nov_asteroid_field_free(&roids);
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

    if (start_id < 128) {
        /* The scenario's own starting hull, not a hardcoded one. */
        nov_char sc;

        if (nov_char_default(&sc, &store) == NOV_OK) {
            start_id = (nov_i16)(128 + sc.ship_index);
        } else {
            start_id = 128;
        }
    }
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
    nov_pilot_init(&pilot, &player.cls, 0);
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

    (void)nov_sound_init(); /* PE "loading sounds" MVP — docs/re/audio.md */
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

    if (nov_status_bar_load(&sbar, ren, &store, 128) != NOV_OK) {
        fprintf(stderr, "Warning: status bar (ïntf/PICT) failed to load\n");
    }
    if (nov_port_ui_load_all(&pui, ren, &store) != NOV_OK) {
        fprintf(stderr, "Warning: port DITL/PICT dialogs failed to load\n");
    }

    printf("Main screen (PE FUN_00486ed0): N=New O/C=Open Q=Quit E=Resume "
           "P=Prefs A=About.\n");
    printf("In space: Space fire, L land, H hyper, S brake, W engines.\n");
    printf("Port UI: PE DLOG+DITL+PICT chrome; mouse + keyboard.\n");
    /* PE FUN_004aaf60 splash PICT 131 then FUN_00488380 title 8000. */
    memset(&menu_colr, 0, sizeof(menu_colr));
    memset(&menu_anim, 0, sizeof(menu_anim));
    memset(menu_logo_tex, 0, sizeof(menu_logo_tex));
    memset(menu_slide_tex, 0, sizeof(menu_slide_tex));
    memset(menu_slide_n, 0, sizeof(menu_slide_n));
    if (load_landscape_tex(ren, &store, (nov_i16)NOV_MENU_PICT_SPLASH,
                           &menu_splash_tex) == NOV_OK &&
        menu_splash_tex != NULL) {
        SDL_QueryTexture(menu_splash_tex, NULL, NULL, &menu_splash_w,
                         &menu_splash_h);
        printf("  splash PICT %d (%dx%d)\n", NOV_MENU_PICT_SPLASH, menu_splash_w,
               menu_splash_h);
        menu_phase = 0;
        menu_splash_until = SDL_GetTicks() + 1500u; /* brief PE splash */
    } else {
        printf("  splash PICT %d not loaded — skip to main screen\n",
               NOV_MENU_PICT_SPLASH);
        menu_phase = 1;
        menu_splash_until = 0;
    }
    if (load_landscape_tex(ren, &store, (nov_i16)NOV_MENU_PICT_TITLE,
                           &menu_title_tex) == NOV_OK &&
        menu_title_tex != NULL) {
        SDL_QueryTexture(menu_title_tex, NULL, NULL, &menu_title_w,
                         &menu_title_h);
        printf("  main screen title PICT %d (%dx%d)\n", NOV_MENU_PICT_TITLE,
               menu_title_w, menu_title_h);
    } else {
        printf("  title PICT %d not loaded (text menu fallback)\n",
               NOV_MENU_PICT_TITLE);
    }
    /* PE cölr 128 button/logo/slide positions (FUN_004bd3c0). */
    if (nov_menu_colr_load(&menu_colr, &store) == NOV_OK) {
        printf("  cölr %d layout: btn0=(%d,%d) logo=(%d,%d) slide0=(%d,%d)\n",
               NOV_MENU_COLR_ID, menu_colr.btn_x[0], menu_colr.btn_y[0],
               menu_colr.logo_x, menu_colr.logo_y, menu_colr.slide_x[0],
               menu_colr.slide_y[0]);
    } else {
        printf("  cölr %d not loaded — fallback button layout\n",
               NOV_MENU_COLR_ID);
    }
    /* PE spïn 600–605 main menu buttons (Bible + FUN_004ad960), not port 7500. */
    {
        int bi;
        memset(menu_btn_sp, 0, sizeof(menu_btn_sp));
        memset(menu_btn_tex, 0, sizeof(menu_btn_tex));
        menu_btn_loaded = 0;
        for (bi = 0; bi < NOV_MENU_SPIN_BTN_COUNT; bi++) {
            nov_menu_spin spn;
            menu_btn_sizes[bi][0] = 0;
            menu_btn_sizes[bi][1] = 0;
            if (nov_menu_spin_load(&spn, &store,
                                  (nov_i16)(NOV_MENU_SPIN_BTN0 + bi)) !=
                NOV_OK) {
                continue;
            }
            menu_btn_sizes[bi][0] = spn.x_size > 0 ? spn.x_size : 100;
            menu_btn_sizes[bi][1] = spn.y_size > 0 ? spn.y_size : 60;
            if (load_glow_sprite(&store, spn.sprites_id, &menu_btn_sp[bi], NULL,
                                 NULL) == NOV_OK) {
                int fr;
                int nfr = menu_btn_sp[bi].frame_count;
                if (nfr > 2) {
                    nfr = 2;
                }
                for (fr = 0; fr < nfr; fr++) {
                    menu_btn_tex[bi][fr] =
                        frame_texture(ren, &menu_btn_sp[bi], fr);
                }
                if (menu_btn_tex[bi][0] != NULL) {
                    menu_btn_loaded++;
                    printf("  main menu button spin %d → rle %d (%dx%d, %d fr)\n",
                           NOV_MENU_SPIN_BTN0 + bi, (int)spn.sprites_id,
                           menu_btn_sizes[bi][0], menu_btn_sizes[bi][1],
                           menu_btn_sp[bi].frame_count);
                }
            }
        }
        if (menu_btn_loaded < NOV_MENU_SPIN_BTN_COUNT) {
            printf("  main menu buttons: %d/%d PE spins loaded\n",
                   menu_btn_loaded, NOV_MENU_SPIN_BTN_COUNT);
        }
    }
    /* PE spïn 606 logo + 608–610 slides (FUN_0048bc90 PICT strips). */
    {
        nov_menu_spin lsp;
        int slide_max[3] = {1, 1, 1};
        int logo_max = 1;
        int si;
        if (nov_menu_spin_load(&lsp, &store, (nov_i16)NOV_MENU_SPIN_LOGO) ==
                NOV_OK &&
            lsp.sprites_id > 0 && lsp.y_size > 0) {
            logo_max = lsp.y_tiles > 0 ? lsp.y_tiles : 1;
            if (load_pict_strip_frames(ren, &store, lsp.sprites_id, lsp.y_size,
                                       16, menu_logo_tex, &menu_logo_n,
                                       &menu_logo_cw, &menu_logo_ch) ==
                NOV_OK) {
                logo_max = menu_logo_n > 0 ? menu_logo_n : logo_max;
                printf("  logo spin %d → PICT %d (%dx%d × %d fr)\n",
                       NOV_MENU_SPIN_LOGO, (int)lsp.sprites_id, menu_logo_cw,
                       menu_logo_ch, menu_logo_n);
            }
        }
        for (si = 0; si < NOV_MENU_SPIN_SLIDE_COUNT; si++) {
            nov_menu_spin ssp;
            if (nov_menu_spin_load(
                    &ssp, &store,
                    (nov_i16)(NOV_MENU_SPIN_SLIDE0 + si)) != NOV_OK) {
                continue;
            }
            slide_max[si] = ssp.y_tiles > 0 ? ssp.y_tiles : 1;
            if (ssp.sprites_id > 0 && ssp.y_size > 0 &&
                load_pict_strip_frames(ren, &store, ssp.sprites_id, ssp.y_size,
                                       16, menu_slide_tex[si], &menu_slide_n[si],
                                       &menu_slide_cw[si],
                                       &menu_slide_ch[si]) == NOV_OK) {
                slide_max[si] =
                    menu_slide_n[si] > 0 ? menu_slide_n[si] : slide_max[si];
                printf("  slide spin %d → PICT %d (%dx%d × %d fr)\n",
                       NOV_MENU_SPIN_SLIDE0 + si, (int)ssp.sprites_id,
                       menu_slide_cw[si], menu_slide_ch[si], menu_slide_n[si]);
            }
        }
        nov_menu_anim_init(&menu_anim, slide_max, logo_max);
    }
    /* PE spïn 607 rollover glow (rlëD 8020/8021, 7 fr; MainScreenRolloverDraw). */
    {
        nov_menu_spin rsp;
        memset(&menu_roll_sp, 0, sizeof(menu_roll_sp));
        memset(menu_roll_tex, 0, sizeof(menu_roll_tex));
        if (nov_menu_spin_load(&rsp, &store,
                               (nov_i16)NOV_MENU_SPIN_ROLLOVER) == NOV_OK &&
            load_glow_sprite(&store, rsp.sprites_id, &menu_roll_sp, NULL,
                             NULL) == NOV_OK) {
            int fr;
            menu_roll_n = menu_roll_sp.frame_count;
            if (menu_roll_n > 16) {
                menu_roll_n = 16;
            }
            for (fr = 0; fr < menu_roll_n; fr++) {
                menu_roll_tex[fr] = frame_texture(ren, &menu_roll_sp, fr);
            }
            menu_roll_cw = rsp.x_size > 0 ? rsp.x_size : 136;
            menu_roll_ch = rsp.y_size > 0 ? rsp.y_size : 98;
            printf("  rollover spin %d → rle %d (%dx%d × %d fr)\n",
                   NOV_MENU_SPIN_ROLLOVER, (int)rsp.sprites_id, menu_roll_cw,
                   menu_roll_ch, menu_roll_n);
        }
    }
    nov_menu_hover_init(&menu_hover, menu_roll_n > 0 ? menu_roll_n - 1 : 0, 0);
    /* PE prefs dialog: DLOG/DITL 4003 layout + saved settings. */
    memset(&menu_dlg, 0, sizeof(menu_dlg));
    (void)nov_prefs_load(&prefs, root);
    prefs_ditl_ok = (nov_ditl_load(&prefs_ditl, &store, 4003) == NOV_OK &&
                     prefs_ditl.count > 0);
    keys_ditl_ok = (nov_ditl_load(&keys_ditl, &store, 4002) == NOV_OK &&
                    keys_ditl.count > 0);
    apply_prefs(&prefs, win);
    /* Governments drive FOF, MaxOdds retreats and legal records. */
    nov_govt_table_init(&govts);
    /* Per-system legal records seeded from each govt's InitialRec. */
    (void)nov_legal_map_load(&legal_map, &store);
    if (nov_govt_table_load(&govts, &store) == NOV_OK) {
        const nov_govt *g0 = nov_govt_get(&govts, 128);
        nov_legal_init(&legal, &legal_map, &govts);
        printf("  govts: %d loaded%s%s; legal map %d systems\n", govts.count,
               g0 != NULL ? ", 128=" : "", g0 != NULL ? g0->name : "",
               legal_map.count);
    }
    /*
     * PE CalcAIOdds player term scales rating by shïp 128 Strength × 6400
     * (DAT_005912a4 + 0xc with no index = class slot 0).
     */
    {
        nov_type t_ship;
        const nov_res_ref *sref;
        base_ship_strength = 1;
        (void)nov_type_parse("ship", &t_ship);
        sref = nov_store_find(&store, &t_ship, 128);
        if (sref != NULL) {
            nov_u32 blen = 0;
            const nov_u8 *bd = nov_store_data(&store, sref, &blen);
            nov_ship_class scls;
            if (bd != NULL &&
                nov_ship_parse(&scls, 128, sref->name, bd, blen) == NOV_OK &&
                scls.strength > 0) {
                base_ship_strength = scls.strength;
            }
        }
    }
    printf("  prefs: DITL 4003 %s, volume %d, brightness %d\n",
           prefs_ditl_ok ? "loaded" : "absent (grid layout)", prefs.volume,
           prefs.brightness);
    hector_on = prefs.hector != 0 || getenv("NOV_HECTOR") != NULL;
    if (hector_on) {
        printf("  Captain Hector is on patrol. Pay your shareware fee!\n");
    }
    /* PE MainScreenCompose pilot-panel labels (STR# 2002, 1-based). */
    {
        static const int ids[7] = {251, 255, 256, 278, 279, 254, 252};
        int li;
        for (li = 0; li < 7; li++) {
            (void)nov_strl_get_one(&store, 2002, ids[li], menu_pnl_lbl[li],
                                   sizeof(menu_pnl_lbl[li]));
        }
        /* 0x114 "no pilot" notice, shown centered when none is loaded. */
        if (nov_strl_get_one(&store, 2002, 0x114, menu_pnl_nopilot,
                             sizeof(menu_pnl_nopilot)) != NOV_OK) {
            menu_pnl_nopilot[0] = '\0';
        }
    }
    snprintf(pilot_file, sizeof(pilot_file), "%s", NOV_MENU_SAVE_SLOT);
    {
        char boot_names[16][64];
        int boot_saves = scan_pilot_files(root, boot_names, 16);
        if (boot_saves > 0) {
            menu_sel = NOV_MENU_OPEN; /* highlight Open when saves exist */
            printf("  %d pilot file(s) in Pilots/ — Open available.\n",
                   boot_saves);
        } else {
            menu_sel = NOV_MENU_NEW;
            printf("  No save yet — choose New Pilot.\n");
        }
    }
    menu_pilot_loaded = 0;
    menu_confirm_new = 0;
    menu_overlay = MENU_OVL_NONE;
    /* Traffic spawns when leaving menu into space (not at boot). */
    prev_ticks = SDL_GetTicks();

    while (running) {
        SDL_Event ev;
        Uint32 now;
        float dt;
        int frames_per;

        nov_profile_begin(0); /* GameLoop */
        int frame;
        int win_w;
        int win_h;
        float near_dist = 0.0f;
        const nov_stellar *nearest;
        const nov_stellar *land_near;

        /*
         * Hit-testing needs the true size before any click is dispatched:
         * dialog_origin centres on it, and the draw pass centres on the
         * real one, so a stale guess puts every button in the wrong place.
         */
        SDL_GetWindowSize(win, &win_w, &win_h);

        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                running = 0;
            } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_LEFT) {
                app_on_mouse_down(ev, win_w, win_h);
            } else if (ev.type == SDL_TEXTINPUT) {
                app_on_text_input(ev);
            } else if (ev.type == SDL_MOUSEBUTTONUP &&
                       ev.button.button == SDL_BUTTON_LEFT) {
                app_on_mouse_up(ev);
            } else if (ev.type == SDL_MOUSEMOTION) {
                app_on_mouse_motion(ev);
            } else if (ev.type == SDL_KEYDOWN) {
                app_on_keydown(ev);
            }
        }

        /*
         * Debug: NOV_KEYS="p" injects hotkeys, one per frame, so headless
         * captures can drive the UI (screenshot/CI only). It runs on the
         * main menu and, once a game is under way, in flight — which is
         * what lets an in-flight key like J be checked without a display.
         */
        if (menu_phase == 1 || mode == MODE_SPACE) {
            const char *inject = getenv("NOV_KEYS");
            /* One key per frame: modals consume input the frame they open. */
            if (inject != NULL && keys_injected < (int)strlen(inject)) {
                char c = inject[keys_injected];

                /* '.' is a no-op tick, to wait for a screen to settle. */
                if (c != '.') {
                    SDL_Event ke;

                    memset(&ke, 0, sizeof(ke));
                    ke.type = SDL_KEYDOWN;
                    ke.key.keysym.sym = (SDL_Keycode)c;
                    SDL_PushEvent(&ke);
                }
                keys_injected++;
            }
        }

        menu_commit_dialogs();

        now = SDL_GetTicks();
        dt = (float)(now - prev_ticks) / 1000.0f;
        prev_ticks = now;
        if (dt > 0.05f) {
            dt = 0.05f;
        }
        if (dt < 0.0f) {
            dt = 0.0f;
        }

        nov_sound_tick(dt);

        /*
         * PE reports every 0x78 ticks of its 60 Hz clock, i.e. two seconds,
         * as frames * 60 / elapsed_ticks rounded.
         */
        if (fps_show) {
            Uint32 fnow = SDL_GetTicks();

            fps_frames++;
            if (fnow - fps_since >= 2000u) {
                char fbuf[32];
                int n = (int)((float)fps_frames * 1000.0f /
                                  (float)(fnow - fps_since) +
                              0.5f);

                if (nov_strl_get_one(&store, 2002, 283, fbuf,
                                     sizeof(fbuf)) != NOV_OK) {
                    snprintf(fbuf, sizeof(fbuf), "%s", "fps");
                }
                printf("%d %s\n", n, fbuf);
                fps_frames = 0;
                fps_since = fnow;
            }
        }

        /*
         * Ambient spaceport sound upkeep. A looped sound (timer 0) is
         * restarted whenever it has stopped; a timed one replays every
         * 8-16 s. A negative timer means this stellar has no ambient.
         */
        if (mode == MODE_LANDED && landed != NULL &&
            landed->spob.cust_snd_id >= 128 && ambient_timer >= 0.0f) {
            char tag[32];

            snprintf(tag, sizeof(tag), "snd-%d",
                     (int)landed->spob.cust_snd_id);
            if (ambient_timer == 0.0f) {
                /*
                 * Looped (spöb Flags2 0x0010): PE restarts the sound
                 * whenever FUN_004d6770 reports it has stopped. The sound
                 * layer now tracks how long each cue lasts, taken from the
                 * snd resource, so the same test works here.
                 */
                if (!nov_sound_playing(tag)) {
                    (void)nov_sound_play_for(
                        tag, snd_duration(&store, landed->spob.cust_snd_id));
                }
            } else {
                ambient_timer -= dt;
                if (ambient_timer <= 0.0f) {
                    (void)nov_sound_play(tag);
                    ambient_timer = (float)(480 + rand() % 480) / 60.0f;
                }
            }
        }

        if (mode == MODE_SPACE) {
            space_tick(dt, win_w, win_h);
        } else if (mode == MODE_HYPER) {
            /* Freeze flight; still tick stellar animations for backdrop. */
            player.body.thrust = 0;
            player.body.turn = 0;
            fire_primary = 0;
            fire_secondary = 0;
            nov_world_step(&world, dt);
        }

        frames_per = player.shan.frames_per > 0 ? player.shan.frames_per : 36;
        frame = (player.shan.flags & NOV_SHAN_SKEW_FIX) != 0u
                    ? nov_shan_skew_frame(&player.shan,
                                          player.body.heading_deg)
                    : nov_body_frame(&player.body, frames_per);
        /* Bible shän Flags 0x0001 banking sets / 0x0008 sequence. */
        {
            int set = nov_shan_bank_row(&player.shan, player.body.bank);
            if (set == 0) {
                set = nov_shan_seq_set(&player.shan,
                                       (float)SDL_GetTicks() / 1000.0f);
            }
            if (set > 0 &&
                player.sprite.frame_count >= (set + 1) * frames_per) {
                frame += set * frames_per;
            }
        }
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

        nov_status_bar_layout(&sbar, win_w, win_h);
        {
            int view_w = nov_status_view_w(&sbar, win_w);
            cam_x = player.body.x - (float)view_w * 0.5f;
            cam_y = player.body.y - (float)win_h * 0.5f;
            /*
             * PE re-seeds the field on every system entry (FUN_0046ebf0)
             * and then, each frame, scrolls by the camera delta and wraps
             * (FUN_0046ee50 / FUN_0042e590).
             */
            /* The map's green ring needs the dominated stellar's system. */
            {
                int di;
                int any_here = 0;

                for (di = 0; di < world.stellar_count; di++) {
                    if (world.stellars[di].valid &&
                        nov_pilot_spob_dominated(&pilot,
                                                 world.stellars[di].spob.id)) {
                        any_here = 1;
                        break;
                    }
                }
                g_dominated_syst = any_here ? world.syst.id : -1;
            }
            if (star_syst != world.syst.id) {
                star_syst = world.syst.id;
                nov_starfield_seed(&starfield, view_w, win_h, player.body.x,
                                   player.body.y,
                                   world.syst.murk + pilot.murk_mod,
                                   prefs.parallax, star_rnd);
                star_prev_x = player.body.x;
                star_prev_y = player.body.y;
            }
            {
                /*
                 * PE GameLoop 00417aa3: the star scroll delta is DOUBLED
                 * (_DAT_005751f8 = 2.0) while DAT_00596d34 is set, which
                 * is the "x2 warp" selector — true whenever the longer
                 * Warp up.x2 sound is the one playing, i.e. during a
                 * hyperspace departure that is still more than 10 degrees
                 * off its departure vector. It makes the field streak
                 * harder exactly while the ship is swinging round.
                 */
                float sdx = star_prev_x - player.body.x;
                float sdy = star_prev_y - player.body.y;

                if (hyper_state.active && hyper_state.x2) {
                    sdx *= 2.0f;
                    sdy *= 2.0f;
                }
                nov_starfield_scroll(&starfield, sdx, sdy);
            }
            star_prev_x = player.body.x;
            star_prev_y = player.body.y;
            nov_starfield_wrap(&starfield, view_w, win_h, player.body.x,
                               player.body.y, star_rnd);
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
                         "OUTFIT %.60s [%d/%d] %.60s  %d cr  mass %d  owned %d | "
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
                         "SHIPYARD %.60s [%d/%d] %.60s  net %d cr (list %d) | "
                         "credits %d | Esc back",
                         landed->spob.name, ship_shop.selected + 1,
                         ship_shop.count, c->name, net, (int)c->cost,
                         pilot.credits);
            } else if (land_screen == LAND_MISSIONS) {
                if (misn_offer_count > 0) {
                    const nov_misn *m = &misn_offers[misn_offer_sel].def;
                    snprintf(title, sizeof(title),
                             "MISSIONS %.60s [%d/%d] %.60s  pay %d  active %d | "
                             "Enter accept Esc",
                             landed->spob.name, misn_offer_sel + 1,
                             misn_offer_count, m->name, (int)m->pay_val,
                             missions.active_count);
                } else {
                    snprintf(title, sizeof(title),
                             "MISSIONS %.60s — no offers | Esc",
                             landed->spob.name);
                }
            } else if (land_screen == LAND_BAR) {
                snprintf(title, sizeof(title),
                         "BAR: %.60s — Done/Gamble/Holovid/Hire/Missions/Info "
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
            } else if (land_screen == LAND_ESCORTS) {
                snprintf(title, sizeof(title),
                         "ESCORTS (%d/%d) — list/Dismiss/Done | Esc bar",
                         escorts.count, NOV_ESCORT_MAX);
            } else {
                snprintf(title, sizeof(title),
                         "PORT %.60s — %s  tech %d | credits %d fuel %d | "
                         "↑↓ Enter | L leave",
                         landed->spob.name,
                         hub_n > 0 ? hub_name(hub_ids[hub_sel]) : "-",
                         (int)landed->spob.tech_level, pilot.credits,
                         vitals.fuel);
            }
        } else if (mode == MODE_MENU) {
            snprintf(title, sizeof(title),
                     "EV Nova — Main Menu  ↑↓ Enter  N/O/Q/E/P/A");
        } else if (mode == MODE_MAP && galaxy.selected >= 0) {
            const nov_galaxy_sys *gs = &galaxy.sys[galaxy.selected];
            int linked = nov_galaxy_linked(&galaxy, world.syst.id, gs->id);
            snprintf(title, sizeof(title),
                     "GALAXY from %.60s → %s (#%d)%s  fuel %d  "
                     "Tab %s  ↑↓  J jump  Esc",
                     world.syst.name, gs->name, (int)gs->id,
                     linked ? " [LINK]" : "",
                     vitals.fuel, "links");
        } else if (mode == MODE_HYPER && hyper.count > 0) {
            snprintf(title, sizeof(title),
                     "HYPER %.60s → [%d/%d] %s (#%d)  fuel %d/%d  "
                     "↑↓ select  J/Enter jump  Esc cancel",
                     world.syst.name, hyper.selected + 1, hyper.count,
                     hyper.name[hyper.selected], (int)hyper.id[hyper.selected],
                     vitals.fuel, vitals.max_fuel);
        } else {
            snprintf(title, sizeof(title),
                     "%.60s — %.60s  day %d  S %.0f/%.0f A %.0f  F %d  $%d  "
                     "misn %d | %.60s%s  [H hyper]",
                     world.syst.name, player.cls.name, cal.day + 1,
                     (double)vitals.shields, (double)vitals.max_shields,
                     (double)vitals.armor, vitals.fuel, pilot.credits,
                     missions.active_count,
                     nearest ? nearest->spob.name : "-",
                     land_tgt ? " [L]" : "");
        }
        SDL_SetWindowTitle(win, title);

        if (mode == MODE_MENU) {
            menu_frame(win_w, win_h);
            continue;
        }
        if (mode == MODE_MAP) {
            map_frame(win_w, win_h, nearest, land_near);
            continue;
        }
        world_frame(win_w, win_h, frame, nearest, land_near);
        present_frame(ren, win_w, win_h, &running);
    }

done:
    nov_port_ui_free(&pui);
    nov_status_bar_free(&sbar);
    if (tex != NULL) {
        SDL_DestroyTexture(tex);
    }
    if (nebu_tex != NULL) {
        SDL_DestroyTexture(nebu_tex);
    }
    if (land_tex != NULL) {
        SDL_DestroyTexture(land_tex);
    }
    if (menu_title_tex != NULL) {
        SDL_DestroyTexture(menu_title_tex);
    }
    if (menu_splash_tex != NULL) {
        SDL_DestroyTexture(menu_splash_tex);
    }
    nov_draw_texcache_clear();
    {
        int bi, fr;
        for (bi = 0; bi < (int)(sizeof(menu_btn_sp) / sizeof(menu_btn_sp[0]));
             bi++) {
            for (fr = 0; fr < 2; fr++) {
                if (menu_btn_tex[bi][fr] != NULL) {
                    SDL_DestroyTexture(menu_btn_tex[bi][fr]);
                }
            }
            nov_sprite_free(&menu_btn_sp[bi]);
        }
    }
    if (ren != NULL) {
        SDL_DestroyRenderer(ren);
    }
    if (win != NULL) {
        SDL_DestroyWindow(win);
    }
    nov_sound_shutdown();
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
