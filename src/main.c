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
nov_i16 start_id = -1;
nov_i16 ship_override = -1; /* --ship, also applied to a new pilot */
nov_i16 syst_id = 130; /* Sol */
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
float star_prev_x = 0.0f;
float star_prev_y = 0.0f;
nov_i16 star_syst = -1;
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
int menu_overlay = 0;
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
int keys_injected = 0;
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
nov_sprite menu_roll_sp;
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
int map_links_only = 1;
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
Uint32 prev_ticks;
char title[320];
const nov_stellar *landed = NULL;
const nov_stellar *land_tgt;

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
    menu_overlay = 0;
    /* Traffic spawns when leaving menu into space (not at boot). */
    prev_ticks = SDL_GetTicks();

    while (running) {
        SDL_Event ev;
        Uint32 now;
        float dt;
        int frames_per;

        nov_profile_begin(0); /* GameLoop */
        int frame;
        int win_w = 1024;
        int win_h = 768;
        float cam_x;
        float cam_y;
        float near_dist = 0.0f;
        const nov_stellar *nearest;
        const nov_stellar *land_near;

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

        /*
         * Commit modal results (PE: each 00486ed0 branch acts after its
         * dialog returns). OK applies, Cancel discards; both close.
         */
        if (mode == MODE_MENU && menu_overlay != 0 &&
            menu_dlg_action != NOV_DLG_ACT_NONE) {
            int act = menu_dlg_action;
            int ovl = menu_overlay;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            (void)nov_sound_play("snd-601");

            if (ovl == 1 && act == NOV_DLG_ACT_KEYS) {
                /* "Key Settings" swaps the prefs dialog for DITL 4002. */
                keys_backup = prefs.keys;
                keys_armed = -1;
                build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                                  keys_ditl_ok, keys_armed);
                menu_overlay = 5;
            } else if (ovl == 5) { /* Key Settings */
                if (act == NOV_DLG_ACT_KEYS) {
                    /* "Set Default" restores the built-in bindings. */
                    nov_keys_defaults(&prefs.keys);
                    keys_armed = -1;
                    build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                                      keys_ditl_ok, keys_armed);
                } else {
                    if (act == NOV_DLG_ACT_OK) {
                        (void)nov_prefs_save(&prefs, root);
                        printf("Key settings saved.\n");
                    } else {
                        prefs.keys = keys_backup;
                        printf("Key settings cancelled.\n");
                    }
                    keys_armed = -1;
                    build_prefs_dialog(&menu_dlg, &prefs, &prefs_ditl,
                                       prefs_ditl_ok, &store);
                    menu_overlay = 1;
                }
            } else if (ovl == 1) { /* Preferences */
                if (act == NOV_DLG_ACT_OK) {
                    (void)nov_prefs_save(&prefs, root);
                    apply_prefs(&prefs, win);
                    printf("Preferences saved (volume %d, brightness %d, "
                           "glows %s, windowed %s).\n",
                           prefs.volume, prefs.brightness,
                           prefs.engine_glows ? "on" : "off",
                           prefs.windowed ? "yes" : "no");
                } else {
                    (void)nov_prefs_load(&prefs, root); /* discard edits */
                    apply_prefs(&prefs, win);
                    printf("Preferences cancelled.\n");
                }
                menu_overlay = 0;
                SDL_StopTextInput();
            } else if (ovl == 2) { /* About */
                menu_overlay = 0;
            } else if (ovl == 3) { /* New pilot */
                if (act == NOV_DLG_ACT_OK) {
                    nov_char start_char;
                    nov_pilot_init(&pilot, &player.cls, 0);
                    snprintf(pilot.name, sizeof(pilot.name), "%s",
                             newp_name[0] != '\0' ? newp_name : "Captain");
                    snprintf(pilot.ship_name, sizeof(pilot.ship_name), "%s",
                             newp_ship[0] != '\0' ? newp_ship : "Starbird");
                    pilot.gender = newp_gender != 0;
                    pilot.strict = newp_strict != 0;
                    nov_misn_log_init(&missions);
                    nov_escort_init(&escorts);
                    nov_calendar_init(&cal);
                    /*
                     * PE NewPilot 00489d70 seeds everything from the chär
                     * template; with no chär in the scenario nov_char_default
                     * hands back the engine's own fallbacks instead.
                     */
                    if (nov_char_default(&start_char, &store) != NOV_OK) {
                        printf("No chär resource; using built-in start.\n");
                    }
                    /*
                     * --ship overrides the template's hull, for looking at
                     * a specific ship without hunting for a pilot that
                     * flies one.
                     */
                    if (ship_override >= 128) {
                        start_char.ship_index =
                            (nov_i16)(ship_override - 128);
                        printf("Starting ship overridden to %d.\n",
                               (int)ship_override);
                    }
                    apply_char_start(&start_char, &store, &pilot, &player,
                                     &world, &hyper, &cal, &legal, &legal_map,
                                     &govts);
                    nov_pilot_seed_stock(&pilot, &store, &player.cls);
                    (void)nov_port_rebuild_ship(&player.cls, &store, player.id,
                                                &pilot);
                    nov_combat_free(&combat);
                    nov_combat_init(&combat);
                    (void)nov_combat_load_ship(&combat, &store, &player.cls);
                    nov_player_vitals_init(&vitals, &player.cls);
                    /* PE phase 0: the OnStart bit string runs last. */
                    if (start_char.on_start[0] != '\0') {
                        (void)nov_bits_apply(&pilot.bits, start_char.on_start);
                    }
                    menu_pilot_loaded = 1;
                    menu_sel = NOV_MENU_RESUME;
                    /*
                     * PE NewPilot writes the pilot file right away (name
                     * from FUN_00497900); F5/F9 then stick to it.
                     */
                    {
                        nov_save_blob blob;
                        char path[600];
                        const char *base;
                        ensure_pilots_dir(root);
                        pilot_file_path_new(path, sizeof(path), root,
                                            newp_file);
                        base = strrchr(path, '/');
                        snprintf(pilot_file, sizeof(pilot_file), "%.79s",
                                 base != NULL ? base + 1 : path);
                        build_save_blob(&blob, &pilot, &player, &vitals,
                                        &cal, world.syst.id, &escorts,
                                        &legal, &missions);
                        if (nov_save_write(path, &blob) == NOV_OK) {
                            printf("Pilot file created: %s\n", path);
                        } else {
                            printf("Pilot file save FAILED: %s\n", path);
                        }
                    }
                    {
                        char datebuf[96];
                        nov_calendar_format(&cal, &store, datebuf,
                                            sizeof(datebuf));
                        printf("New pilot %s aboard %s (%s%s) — $%d, %s, "
                               "%s in %s. Enter Ship (E) to fly.\n",
                               pilot.name, pilot.ship_name,
                               pilot.gender ? "male" : "female",
                               pilot.strict ? ", strict" : "",
                               pilot.credits, player.cls.name, datebuf,
                               world.syst.name);
                    }
                } else {
                    printf("New pilot cancelled.\n");
                }
                menu_overlay = 0;
                SDL_StopTextInput();
            } else if (ovl == 4) { /* Open pilot */
                if (act == NOV_DLG_ACT_OK && open_count > 0 &&
                    open_sel >= 0 && open_sel < open_count &&
                    strstr(open_names[open_sel], ".plt") != NULL) {
                    /* CE .plt import (PilotFileRead 004cb260 port). */
                    char path[600];
                    static nov_plt plt;
                    snprintf(path, sizeof(path), "%s/Pilots/%s", root,
                             open_names[open_sel]);
                    if (nov_plt_load(&plt, path) == NOV_OK &&
                        game_ship_load(&player, &store,
                                       (nov_i16)(128 + plt.ship_class)) ==
                            NOV_OK) {
                        int oi;
                        nov_pilot_init(&pilot, &player.cls, plt.credits);
                        pilot.credits = plt.credits;
                        for (oi = 0; oi < 6; oi++) {
                            pilot.cargo[oi] = plt.cargo[oi];
                        }
                        for (oi = 0; oi < 0x200; oi++) {
                            if (plt.outfits[oi] > 0) {
                                (void)nov_pilot_add_outf(
                                    &pilot, (nov_i16)(128 + oi),
                                    plt.outfits[oi], 0);
                            }
                        }
                        pilot.bits = plt.bits;
                        pilot.combat_rating = plt.rating;
                        {
                            int vi;
                            for (vi = 0; vi < 0x800; vi++) {
                                if (plt.visited[vi] != 0) {
                                    nov_pilot_spob_mark_visited(
                                        &pilot, (nov_i16)(128 + vi));
                                }
                            }
                        }
                        {
                            nov_ship_class rebuilt;
                            if (nov_port_rebuild_ship(&rebuilt, &store,
                                                      player.id,
                                                      &pilot) == NOV_OK) {
                                player.cls = rebuilt;
                            }
                        }
                        nov_player_vitals_init(&vitals, &player.cls);
                        nov_misn_log_init(&missions);
                        nov_escort_init(&escorts);
                        nov_calendar_init(&cal);
                        nov_legal_init(&legal, &legal_map, &govts);
                        place_at_first_stellar(&player, &world);
                        menu_pilot_loaded = 1;
                        menu_sel = NOV_MENU_RESUME;
                        snprintf(pilot_file, sizeof(pilot_file), "%s",
                                 open_names[open_sel]);
                        printf("Imported CE pilot %s — ship %d, $%d, "
                               "%d outfit stacks. Enter Ship (E).\n",
                               open_names[open_sel], (int)player.id,
                               pilot.credits, pilot.inv_count);
                    } else {
                        printf("CE pilot import failed: %s\n", path);
                    }
                    menu_overlay = 0;
                } else if (act == NOV_DLG_ACT_OK && open_count > 0 &&
                    open_sel >= 0 && open_sel < open_count) {
                    char path[600];
                    nov_save_blob blob;
                    snprintf(path, sizeof(path), "%s/Pilots/%s", root,
                             open_names[open_sel]);
                    if (nov_save_read(path, &blob) == NOV_OK) {
                        apply_save_blob(&blob, &pilot, &player, &vitals,
                                        &combat, &missions, &escorts, &cal,
                                        &world, &store, &hyper);
                        nov_legal_init(&legal, &legal_map, &govts);
                        nov_save_unpack_legal(&blob, &legal);
                        pilot.legal = nov_legal_get(&legal, world.syst.id);
                        menu_pilot_loaded = 1;
                        menu_sel = NOV_MENU_RESUME;
                        /* F5/F9 keep saving to the opened file (PE). */
                        snprintf(pilot_file, sizeof(pilot_file), "%s",
                                 open_names[open_sel]);
                        printf("Opened %s — %s $%d day %d. Enter Ship (E).\n",
                               open_names[open_sel],
                               pilot.name[0] ? pilot.name : "(unnamed)",
                               pilot.credits, cal.day + 1);
                    } else {
                        printf("Open pilot: failed to read %s\n", path);
                    }
                } else if (act == NOV_DLG_ACT_OK) {
                    printf("Open pilot: no file selected.\n");
                }
                menu_overlay = 0;
            } else if (ovl == 5) { /* Confirm (ALRT STR# 140) */
                menu_overlay = 0;
                if (act == NOV_DLG_ACT_OK && confirm_kind == 1) {
                    menu_confirm_new = 1; /* next N press starts fresh */
                    /* PE re-rolls STR# 128 defaults on every entry. */
                    if (nov_strl_get_one(&store, 128, rand() % 3 + 1,
                                         newp_name,
                                         sizeof(newp_name)) != NOV_OK) {
                        snprintf(newp_name, sizeof(newp_name), "%s",
                                 "Captain");
                    }
                    if (nov_strl_get_one(&store, 128, rand() % 3 + 4,
                                         newp_ship,
                                         sizeof(newp_ship)) != NOV_OK) {
                        snprintf(newp_ship, sizeof(newp_ship), "%s",
                                 "Starbird");
                    }
                    if (nov_strl_get_one(&store, 128, rand() % 3 + 7,
                                         newp_file,
                                         sizeof(newp_file)) != NOV_OK) {
                        snprintf(newp_file, sizeof(newp_file), "%s",
                                 "New Pilot");
                    }
                    newp_gender = 1;
                    newp_strict = 0;
                    build_new_pilot_dialog(&menu_dlg, newp_name,
                                           sizeof(newp_name), newp_ship,
                                           sizeof(newp_ship), newp_file,
                                           sizeof(newp_file), &newp_gender,
                                           &newp_strict);
                    menu_overlay = 3;
                    SDL_StartTextInput();
                } else if (act == NOV_DLG_ACT_OK && confirm_kind == 2) {
                    running = 0;
                }
                confirm_kind = 0;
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
            player_frame pf;

            nov_profile_begin(2); /* UpdatePlayer */
            pf.keys = SDL_GetKeyboardState(NULL);
            pf.km = &prefs.keys;
            pf.player = &player; pf.vitals = &vitals; pf.pilot = &pilot;
            pf.combat = &combat; pf.world = &world; pf.traffic = &traffic;
            pf.store = &store; pf.dt = dt; pf.cal = &cal;
            pf.missions = &missions; pf.escorts = &escorts; pf.legal = &legal;
            pf.hyper_state = &hyper_state; pf.hyper = &hyper;
            pf.galaxy = &galaxy; pf.nebulae = &nebulae;
            pf.active_nebu = &active_nebu; pf.ren = ren;
            pf.nebu_tex = &nebu_tex; pf.nebu_w = &nebu_w; pf.nebu_h = &nebu_h;
            pf.fire_primary = &fire_primary;
            pf.fire_secondary = &fire_secondary;
            pf.afterburning = &afterburning; pf.ab_drain = &ab_drain;
            pf.fuel_regen_accum = &fuel_regen_accum;
            pf.fuel_tenths = &fuel_tenths; pf.land_dwell = &land_dwell;
            pf.tex = &tex; pf.last_frame = &last_frame;
            update_player(&pf);
            nov_profile_end(2);

            nov_combat_step(&combat, dt);
            nov_world_step(&world, dt);
            /*
             * PE AI layer: govt-derived FOF, then the per-AiType order
             * decision (docs/re/ai-and-npcs.md) before motion/steering.
             */
            /*
             * Destinations first: an idle ship must see "a stellar is
             * available" so it picks GoStel instead of leaving the system.
             */
            assign_traffic_destinations(&traffic, &world);
            /* PE: the player has no govt; hostility is legal-record based. */
            nov_traffic_refresh_fof(&traffic, &govts, &ranks, (nov_i16)-1,
                                    pilot.legal);
            {
                int ni;
                for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
                    nov_npc *n = &traffic.npcs[ni];
                    float ndx;
                    float ndy;
                    int hostile_near;
                    if (!n->alive || n->role == 1) {
                        continue; /* wingmen use the escort path */
                    }
                    ndx = player.body.x - n->body.x;
                    ndy = player.body.y - n->body.y;
                    hostile_near = n->fof == NOV_FOF_HOSTILE && vitals.alive;
                    /*
                     * PE: hyper out only as the fallback when no stellar is
                     * available — not gated on the player's fuel.
                     */
                    nov_npc_ai_order_step(n, &govts, ndx, ndy, hostile_near,
                                          vitals.alive, hostile_near,
                                          !n->has_dest,
                                          traffic.player_scanned);
                }
            }
            /*
             * PE 00401800: an inspecting police ship that gets within
             * 100px of the player on both axes resolves the scan (a
             * 76-in-100 roll per frame, so it lands almost at once).
             * Mission cargo whose ScanMask overlaps the government's
             * is confiscated: the mission fails, the smuggling crime
             * is queued, ScanFine (flat, or -N = N% of cash) is
             * deducted, and the ship turns on you. A clean scan just
             * marks you scanned for this system visit. Jünk cargo and
             * cloak-based unscannability are not modelled yet.
             */
            if (!traffic.player_scanned && vitals.alive) {
                int si;

                for (si = 0; si < NOV_MAX_NPCS; si++) {
                    nov_npc *sn = &traffic.npcs[si];
                    const nov_govt *sg;
                    float sdx;
                    float sdy;
                    int slot;

                    if (!sn->alive || sn->role != 0 ||
                        sn->ai_order != NOV_AIO_INSPECT) {
                        continue;
                    }
                    sdx = player.body.x - sn->body.x;
                    sdy = player.body.y - sn->body.y;
                    if (fabsf(sdx) > 100.0f || fabsf(sdy) > 100.0f) {
                        continue;
                    }
                    if (rand() % 100 > 75) {
                        continue;
                    }
                    sg = nov_govt_get(&govts, sn->gov);
                    if (sg == NULL) {
                        continue;
                    }
                    traffic.player_scanned = 1;
                    slot = nov_misn_contraband_slot(&missions,
                                                    sg->scan_mask);
                    if (slot >= 0) {
                        char sl[160];
                        nov_misn_world mw;
                        int attack = 0;
                        int fine = nov_legal_scan_fine(&govts, sn->gov,
                                                       pilot.legal, 1,
                                                       pilot.credits,
                                                       &attack);

                        if (nov_strl_get_one(&store, 2002, 286, sl,
                                             sizeof(sl)) == NOV_OK) {
                            printf("%s: %s\n", sn->name, sl);
                        }
                        nov_misn_world_init(&mw, &store, world.syst.id, 0,
                                            &cal);
                        mw.ranks = &ranks;
                        mw.legal = &legal;
                        mw.legal_map = &legal_map;
                        nov_misn_fail_scanned(&missions, slot, &pilot,
                                              &mw);
                        nov_traffic_push_crime(&traffic, sn->gov,
                                               NOV_CRIME_SMUGGLE);
                        if (fine > 0) {
                            printf("You have been fined %d credits.\n",
                                   fine);
                            pilot.credits -= fine;
                        }
                        /*
                         * PE: the scanner turns on you (order 4). The
                         * grudge flag keeps it hostile through the
                         * per-frame FOF refresh.
                         */
                        sn->fof = NOV_FOF_HOSTILE;
                        sn->ai_state = NOV_AI_ENGAGE;
                        sn->took_damage = 1;
                    } else {
                        int attack = 0;

                        (void)nov_legal_scan_fine(&govts, sn->gov,
                                                  pilot.legal, 0,
                                                  pilot.credits, &attack);
                        if (attack) {
                            sn->fof = NOV_FOF_HOSTILE;
                            sn->ai_state = NOV_AI_ENGAGE;
                            sn->took_damage = 1;
                        } else {
                            printf("%s scans your ship and moves on.\n",
                                   sn->name);
                        }
                    }
                    break;
                }
            }
            /* PE CalcAIOdds context: govt pools + rating-scaled player. */
            /*
             * Asteroids (PE frame slots 15 and 23: spawn 00421830, update
             * 00436910). The field re-fills toward the system's Asteroids
             * count and each rock drifts and spins.
             */
            if (roid_syst != world.syst.id) {
                roid_syst = world.syst.id;
                nov_asteroid_field_enter(&roids, &store, &world.syst);
            }
            nov_asteroid_spawn(&roids, player.body.x, player.body.y,
                               nov_status_view_w(&sbar, win_w), win_h,
                               star_rnd);
            nov_asteroid_step(&roids, dt);
            /*
             * PE 0042cd10 also owns stellar animation: AnimDelay paces
             * it, Frame0Bias holds frame 0, and Flags2 0x0080 flips
             * which state moves.
             */
            {
                int si2;

                for (si2 = 0; si2 < world.stellar_count; si2++) {
                    nov_stellar_anim_step(&world.stellars[si2], dt,
                                          star_rnd);
                }
            }
            /*
             * The player's guided shots track their target, and the
             * target's jamming gets a roll against each new seeker
             * (Bible gövt InhJam vs wëap JamVuln).
             */
            /* A ship that went through a gate lights it as it passes. */
            {
                nov_i16 gu = nov_traffic_take_gate_used(&traffic);

                if (gu >= 128) {
                    int gi;

                    for (gi = 0; gi < world.stellar_count; gi++) {
                        if (world.stellars[gi].spob.id == gu) {
                            world.stellars[gi].gate_active = NOV_GATE_LIT_S;
                            break;
                        }
                    }
                }
            }
            /*
             * Sensor interference: one roll per frame decides whether the
             * scope is blanked (PE 0045d030), with ModType 24 subtracting
             * from the system's Interference.
             */
            sbar.radar_blank = nov_interf_blank(
                (int)world.syst.interference, pilot.interference_mod,
                jam_roll);
            /*
             * ModType 32: chain into the next hop of the course while the
             * multi-jump allowance lasts.
             */
            if (g_multi_jump_left > 0 && !hyper_state.active &&
                mode == MODE_SPACE) {
                nov_i16 nxt =
                    nov_map_dest_syst(&map, world.syst.hyperlinks);

                if (nxt < 0 ||
                    begin_hyper_jump(&hyper_state, &player, &vitals, &world,
                                     &pilot, &store, nxt) != NOV_OK) {
                    g_multi_jump_left = 0;
                }
            }
            /* Seeker 0x0008: static confuses guided weapons too. */
            (void)nov_combat_apply_interference(
                &combat,
                nov_interf_effective((int)world.syst.interference,
                                     pilot.interference_mod),
                jam_roll);
            /*
             * Bible ModType 48 "IFF scrambler": any government carrying
             * this class value is fooled into treating the player as
             * friendly, so its ships stop shooting.
             */
            if (pilot.iff_scramble >= 0) {
                int si4;

                for (si4 = 0; si4 < NOV_MAX_NPCS; si4++) {
                    nov_npc *sn = &traffic.npcs[si4];

                    if (sn->alive && sn->role == 0 &&
                        nov_govt_has_class(&govts, sn->gov,
                                           pilot.iff_scramble)) {
                        sn->fof = NOV_FOF_FRIENDLY;
                        if (sn->ai_state == NOV_AI_ENGAGE) {
                            sn->ai_state = NOV_AI_CRUISE;
                        }
                    }
                }
            }
            /*
             * Reinforcements (PE CanCallReinforcements 00413610): a
             * hostile that is losing calls in the system's flët, unless
             * the player's ModType 44 inhibitor silences it.
             */
            if (g_reinforce_cooldown > 0.0f) {
                g_reinforce_cooldown -= dt;
            }
            if (world.syst.reinforce_fleet >= 128) {
                int ri2;

                for (ri2 = 0; ri2 < NOV_MAX_NPCS; ri2++) {
                    const nov_npc *rn = &traffic.npcs[ri2];
                    nov_reinforce_req rq;
                    const nov_flet *rf;
                    int blocked = 0;

                    if (!rn->alive || rn->fof != NOV_FOF_HOSTILE ||
                        rn->role != 0) {
                        continue;
                    }
                    rf = (world.syst.reinforce_fleet - 128 >= 0 &&
                          world.syst.reinforce_fleet - 128 < NOV_FLET_MAX &&
                          flets.loaded[world.syst.reinforce_fleet - 128])
                             ? &flets.f[world.syst.reinforce_fleet - 128]
                             : NULL;
                    memset(&rq, 0, sizeof(rq));
                    rq.npc_gov = rn->gov;
                    rq.fleet_id = world.syst.reinforce_fleet;
                    rq.fleet_gov = rf != NULL ? rf->govt : (nov_i16)-1;
                    rq.odds = rn->odds;
                    rq.odds_threshold = 0.0f;
                    rq.cooldown_left = g_reinforce_cooldown;
                    rq.already_blocked = g_reinforce_blocked;
                    rq.inhibit_class = pilot.reinf_inhibit;

                    if (!nov_reinforce_can_call(&govts, &rq, &blocked)) {
                        if (blocked) {
                            g_reinforce_blocked = 1;
                        }
                        continue;
                    }
                    if (rf != NULL) {
                        nov_i16 ships[32];
                        int rn2 = nov_flet_roster(
                            rf, ships,
                            (int)(sizeof(ships) / sizeof(ships[0])),
                            flet_rnd);
                        int k;
                        int up = 0;

                        for (k = 0; k < rn2; k++) {
                            int slot = nov_traffic_spawn_special(
                                &traffic, &store, ships[k],
                                player.body.x + (float)(rand() % 800 - 400),
                                player.body.y + (float)(rand() % 800 - 400),
                                (float)(rand() % 360), NOV_FOF_HOSTILE, 0);

                            if (slot < 0) {
                                break;
                            }
                            traffic.npcs[slot].gov = rf->govt;
                            up++;
                        }
                        if (up > 0) {
                            printf("Sensors detect a %s reinforcement fleet "
                                   "approaching.\n",
                                   rf->name);
                        }
                    }
                    /* PE resets the cooldown from the system's interval. */
                    g_reinforce_cooldown =
                        (float)world.syst.reinforce_interval / NOV_TICK_HZ;
                    break;
                }
            }
            /* Publish the player's own jamming for incoming seekers. */
            nov_traffic_set_player_jam(&traffic, pilot.jam, jam_roll);
            {
                int ti2 = nov_traffic_nearest_hostile(&traffic, -1, NULL);

                if (ti2 >= 0 && traffic.npcs[ti2].alive) {
                    const nov_npc *tn2 = &traffic.npcs[ti2];
                    int tjam[NOV_JAM_TYPES];

                    nov_combat_seek(&combat, dt, tn2->body.x, tn2->body.y, 1);
                    nov_jam_from_govt(
                        tn2->gov >= 128 ? nov_govt_get(&govts, tn2->gov)
                                        : NULL,
                        tn2->ai_type, tjam);
                    (void)nov_combat_apply_jamming(&combat, tjam, jam_roll);
                }
            }
            /*
             * Bible ModType 49 "repair system": "will occasionally repair
             * the ship when it's disabled". Rolled on the same one-second
             * tick as the bomb, and it lifts the hull just past the
             * disable threshold so the ship comes back under control.
             */
            if (pilot.has_repair_sys && !vitals.alive && (rand() % 20) == 0) {
                float need = vitals.max_armor *
                             nov_ship_disable_armor_frac(&player.cls);

                if (vitals.armor < need) {
                    vitals.armor = need + 1.0f;
                }
                vitals.alive = 1;
                printf("Repair droids bring the ship back online.\n");
            }
            if (check_bombs(&pilot, &store, &traffic, &vitals,
                            player.body.x, player.body.y, &bomb_accum, dt)) {
                (void)player_escape_pod(&pilot, &store);
                place_at_first_stellar(&player, &world);
                nov_player_vitals_refill(&vitals);
                printf("Respawned (deaths=%d).\n", vitals.deaths);
            }
            /*
             * Stellar gravity (PE StellarGravityStep 0043adb0). Bible:
             * "mostly here for laughs. It severely confuses the AI."
             * No CE stellar sets it; a plug-in can.
             */
            (void)nov_world_gravity_step(
                &world, player.body.x, player.body.y, &player.body.vx,
                &player.body.vy, dt,
                nov_world_grav_exempt(pilot.has_inertial_damp,
                                      pilot.has_grav_resist));
            {
                int gi;

                for (gi = 0; gi < NOV_MAX_NPCS; gi++) {
                    nov_npc *gn = &traffic.npcs[gi];

                    if (!gn->alive) {
                        continue;
                    }
                    (void)nov_world_gravity_step(&world, gn->body.x,
                                                 gn->body.y, &gn->body.vx,
                                                 &gn->body.vy, dt, 0);
                }
            }
            /*
             * Bible Flags2 0x0100: "stellar is deadly - all ships that
             * touch it are destroyed immediately." ModType 42 resists it.
             */
            if (vitals.alive && !pilot.has_deadly_resist) {
                int si2;

                for (si2 = 0; si2 < world.stellar_count; si2++) {
                    const nov_stellar *ws = &world.stellars[si2];
                    float ddx;
                    float ddy;

                    if (!ws->valid ||
                        (ws->spob.flags2 & NOV_SPOB2_DEADLY) == 0u) {
                        continue;
                    }
                    ddx = player.body.x - ws->wx;
                    ddy = player.body.y - ws->wy;
                    if (ddx * ddx + ddy * ddy >
                        ws->radius * ws->radius) {
                        continue;
                    }
                    printf("*** %s consumed your ship ***\n",
                           ws->spob.name);
                    (void)nov_traffic_spawn_explosion(&traffic, &store,
                                                      player.body.x,
                                                      player.body.y, 5);
                    vitals.shields = 0.0f;
                    vitals.armor = 0.0f;
                    vitals.alive = 0;
                    vitals.deaths++;
                    break;
                }
            }
            {
                int rg = nov_world_regen_step(&world, dt);

                if (rg >= 0) {
                    printf("%s has regenerated.\n",
                           world.stellars[rg].spob.name);
                    if (world.stellars[rg].spob.on_regen[0] != '\0') {
                        (void)nov_bits_apply(
                            &pilot.bits, world.stellars[rg].spob.on_regen);
                    }
                }
            }
            {
                int ri;

                for (ri = 0; ri < NOV_MAX_SHOTS; ri++) {
                    const nov_shot *sh = &combat.shots[ri];
                    int hit;
                    int si;

                    if (!sh->alive) {
                        continue;
                    }
                    /*
                     * Stellars take damage too (PE 00437e20). A destroyed
                     * one runs its OnDestroy bit string and costs the
                     * player the destroy crime TEN times over.
                     *
                     * Only a planet-type weapon (wëap Flags2 0x0400) can
                     * touch a stellar at all — CE ships none, so in the
                     * shipping scenario worlds are simply not shootable.
                     */
                    for (si = 0; sh->planet_type && si < world.stellar_count;
                         si++) {
                        const nov_stellar *ws = &world.stellars[si];
                        float sdx;
                        float sdy;

                        if (!ws->valid || ws->destroyed ||
                            ws->spob.strength <= 0) {
                            continue;
                        }
                        sdx = sh->x - ws->wx;
                        sdy = sh->y - ws->wy;
                        if (sdx * sdx + sdy * sdy >
                            ws->radius * ws->radius) {
                            continue;
                        }
                        /*
                         * Bible Strength: "combined mass and energy
                         * damage"; PE subtracts exactly that sum.
                         */
                        if (nov_world_damage_stellar(
                                &world, si,
                                (nov_i32)sh->mass_damage +
                                    (nov_i32)sh->energy_damage)) {
                            int ci;

                            printf("%s destroyed.\n", ws->spob.name);
                            if (ws->spob.on_destroy[0] != '\0') {
                                (void)nov_bits_apply(&pilot.bits,
                                                     ws->spob.on_destroy);
                            }
                            for (ci = 0; ci < NOV_STELLAR_DESTROY_CRIMES;
                                 ci++) {
                                (void)nov_legal_apply(
                                    &legal, &legal_map, &govts,
                                    world.syst.id, ws->spob.government,
                                    NOV_CRIME_KILL);
                            }
                            pilot.legal =
                                nov_legal_get(&legal, world.syst.id);
                        }
                        combat.shots[ri].alive = 0;
                        break;
                    }
                    if (!combat.shots[ri].alive) {
                        continue;
                    }
                    hit = nov_asteroid_find(&roids, sh->x, sh->y, 24.0f);
                    if (hit < 0) {
                        continue;
                    }
                    {
                        nov_roid_debris deb;

                        if (nov_asteroid_hit(&roids, hit, 20, &deb,
                                             star_rnd) >= 0) {
                            int b;

                            /* Each box is one unit of the yield cargo. */
                            for (b = 0; b < deb.yield_qty && b < 8; b++) {
                                (void)nov_traffic_spawn_ore(
                                    &traffic, deb.x + (float)(b * 7 - 14),
                                    deb.y + (float)(b * 5 - 10), 1, 30.0f,
                                    deb.yield_type);
                            }
                            if (g_prefs_weapon_fx && deb.explode_type >= 0) {
                                (void)nov_traffic_spawn_explosion(
                                    &traffic, &store, deb.x, deb.y,
                                    deb.explode_type);
                            }
                            printf("Asteroid destroyed%s%s\n",
                                   deb.yield_qty > 0 ? " — ore scattered" : "",
                                   deb.frag_count > 0 ? " — it breaks up" : "");
                        }
                        combat.shots[ri].alive = 0;
                    }
                }
            }
            /*
             * Display pass (PE FrameSimUpdate slots 16, 20 and 22): compute
             * each object's visibility, screen position and frame here,
             * inside the simulation tick. The blit later only reads this.
             */
            nov_profile_begin(4); /* Display */
            {
                int di;
                int vw = nov_status_view_w(&sbar, win_w);
                int level = nov_starfield_brightness(world.syst.murk + pilot.murk_mod);

                /*
                 * The camera for this frame's placements. The draw pass
                 * recomputes it after SDL_GetWindowSize; without this the
                 * placements read an uninitialized (in practice one frame
                 * stale) camera.
                 */
                cam_x = player.body.x - (float)vw * 0.5f;
                cam_y = player.body.y - (float)win_h * 0.5f;

                nov_disp_clear(disp_stellar, NOV_WORLD_MAX_STELLARS);
                nov_disp_clear(disp_roid, NOV_ROID_MAX);
                nov_disp_clear(disp_star, NOV_STARFIELD_MAX);
                nov_disp_clear(disp_ship, NOV_MAX_NPCS);

                /* Slot 17: ships. */
                for (di = 0; di < NOV_MAX_NPCS; di++) {
                    const nov_npc *n = &traffic.npcs[di];
                    int sw;
                    int sh;

                    if (!n->alive) {
                        continue;
                    }
                    sw = n->sprite.width > 0 ? n->sprite.width : 32;
                    sh = n->sprite.height > 0 ? n->sprite.height : 32;
                    nov_disp_place(&disp_ship[di], n->body.x, n->body.y,
                                   cam_x, cam_y, sw, sh,
                                   npc_display_frame(n));
                    /* A cloaked ship fades rather than vanishing. */
                    if (nov_npc_cloaked(n)) {
                        disp_ship[di].alpha = NOV_DISP_FULL / 4;
                    }
                }
                nov_disp_cull(disp_ship, NOV_MAX_NPCS, vw, win_h, 96);

                /* Slot 16: stellars. */
                for (di = 0; di < world.stellar_count; di++) {
                    const nov_stellar *ws = &world.stellars[di];
                    int sw;
                    int sh;

                    if (!ws->valid) {
                        continue;
                    }
                    sw = 0;
                    sh = 0;
                    (void)nov_stellar_current_sprite(ws, &sw, &sh);
                    if (sw <= 0) {
                        sw = 32;
                    }
                    if (sh <= 0) {
                        sh = 32;
                    }
                    nov_disp_place(&disp_stellar[di], ws->wx, ws->wy, cam_x,
                                   cam_y, sw, sh, ws->frame);
                }
                nov_disp_cull(disp_stellar, world.stellar_count, vw, win_h,
                              80);

                /* Slot 22 shares its updater with the mini-asteroids. */
                for (di = 0; di < NOV_ROID_MAX; di++) {
                    const nov_asteroid *a = &roids.rock[di];
                    int fr = 0;

                    if (!a->active || !roids.have_sprite[a->type]) {
                        continue;
                    }
                    if (roids.sprite[a->type].frame_count > 0) {
                        fr = (int)a->frame % roids.sprite[a->type].frame_count;
                        if (fr < 0) {
                            fr += roids.sprite[a->type].frame_count;
                        }
                    }
                    nov_disp_place(&disp_roid[di], a->x, a->y, cam_x, cam_y,
                                   roids.sprite[a->type].width,
                                   roids.sprite[a->type].height, fr);
                }
                nov_disp_cull(disp_roid, NOV_ROID_MAX, vw, win_h, 64);

                /* Slot 20: the starfield, already wrapped above. */
                for (di = 0; di < NOV_STARFIELD_MAX; di++) {
                    int sx;
                    int sy;

                    if (!starfield.stars[di].active || !starfield.has_sprite) {
                        continue;
                    }
                    nov_starfield_screen_pos(&starfield, di, vw, win_h,
                                             player.body.x, player.body.y,
                                             &sx, &sy);
                    disp_star[di].visible = 1;
                    disp_star[di].x = sx;
                    disp_star[di].y = sy;
                    disp_star[di].frame = starfield.stars[di].frame;
                    nov_disp_shade(&disp_star[di], level);
                }
            }
            nov_profile_end(4);

            nov_profile_begin(3); /* Traffic */
            nov_traffic_set_player_info(&traffic, &govts,
                                        player.cls.strength,
                                        base_ship_strength);
            nov_traffic_step_v(&traffic, dt, world.width, world.height,
                               player.body.x, player.body.y,
                               player.body.heading_deg, player.body.vx,
                               player.body.vy, &store);
            nov_profile_end(3);
            /* Player scoops floating cargo it flies over. */
            {
                float pd = 0.0f;
                int pi = nov_traffic_nearest_pickup(&traffic, player.body.x,
                                                    player.body.y, &pd);
                if (pi >= 0 && pd < 40.0f) {
                    const nov_pickup *pk = &traffic.pickups[pi];
                    int free_hold = nov_pilot_cargo_free(&pilot);
                    int got = pk->tons;

                    /*
                     * Bible röid YieldQty: a resource box is granted
                     * "when a scoop-equipped ship runs over it" — an
                     * asteroid box needs ModType 31. Jettisoned cargo
                     * does not.
                     */
                    if (pk->from_asteroid && !pilot.has_mining_scoop) {
                        got = 0;
                    }
                    if (got > free_hold) {
                        got = free_hold;
                    }
                    if (got > 0) {
                        int slot = (pk->commodity >= 0 &&
                                    pk->commodity < 6)
                                       ? pk->commodity
                                       : 0;

                        (void)nov_traffic_take_pickup(&traffic, pi);
                        pilot.cargo[slot] += got;
                        printf("Scooped %d tons of %s.\n", got,
                               nov_trade_name(slot));
                    }
                }
            }
            /*
             * PE assistance arrival: a ship dispatched with Refuel or
             * Repair tops the player up once it reaches them, prints
             * STR# 2002 idx 0x180 "Repairs complete", then leaves.
             */
            {
                int ai2;
                for (ai2 = 0; ai2 < NOV_MAX_NPCS; ai2++) {
                    nov_npc *an = &traffic.npcs[ai2];
                    float adx;
                    float ady;
                    if (!an->alive || !an->assist_target) {
                        continue;
                    }
                    adx = an->body.x - player.body.x;
                    ady = an->body.y - player.body.y;
                    if (adx * adx + ady * ady > 160.0f * 160.0f) {
                        continue;
                    }
                    if (an->ai_order == NOV_AIO_REPAIR) {
                        /* PE tops armour up until not disabled. */
                        float need = vitals.max_armor *
                                     nov_ship_disable_armor_frac(&player.cls);
                        char msg[120];
                        if (vitals.armor < need) {
                            vitals.armor = need + 1.0f;
                        }
                        vitals.alive = 1;
                        if (nov_strl_get_one(&store, 2002, 0x180, msg,
                                             sizeof(msg)) == NOV_OK) {
                            printf("%s: %s\n", an->name, msg);
                        }
                    } else {
                        int add = vitals.max_fuel - vitals.fuel;
                        if (add > 0) {
                            vitals.fuel = vitals.max_fuel;
                            printf("%s transferred %d fuel.\n", an->name,
                                   add);
                        }
                    }
                    /* PE: the helper leaves afterwards (order 0xE). */
                    an->assist_target = 0;
                    an->ai_order = NOV_AIO_HYPOUT;
                }
            }
            /*
             * PE HypOut/JumpIn churn: ships leave and new ones arrive.
             * Centred on the SYSTEM, not the player — player-centred
             * reaping despawned docked ships the moment the player flew
             * off, and never collected leavers while the player was
             * parked next to them.
             */
            (void)nov_traffic_hyper_churn(&traffic, &store, world.syst.id,
                                          world.width * 0.5f,
                                          world.height * 0.5f, dt,
                                          18.0f, 8, &traffic_arrival_accum);
            /* Whole fleets drop in far less often than single traders. */
            flet_accum += dt;
            if (flet_accum >= 90.0f) {
                flet_accum = 0.0f;
                if (flets.count > 0 && (rand() % 3) == 0) {
                    spawn_fleet(&traffic, &store, &world, &govts,
                                &pilot.bits, pilot.legal, player.body.x,
                                player.body.y);
                }
            }
            /*
             * Captain Hector (PE FUN_0046ac50; flag-gated engine feature).
             * PE rolls once per 30 Hz frame: odds 1/25000 (<15 days),
             * 1/10000 (<30), 1/4000 (<60), 1/500 after; only one alive.
             * Damage tier ×2/3/5 past 40/60/90 days. Spawn taunt STR#
             * 30000 idx 5+rand(3) from day 30.
             */
            if (hector_on) {
                hector_accum += dt;
                while (hector_accum >= 1.0f / 30.0f) {
                    int odds;
                    int hi;
                    int have = 0;
                    hector_accum -= 1.0f / 30.0f;
                    for (hi = 0; hi < NOV_MAX_NPCS; hi++) {
                        if (traffic.npcs[hi].alive &&
                            traffic.npcs[hi].is_hector) {
                            have = 1;
                            break;
                        }
                    }
                    if (have) {
                        continue;
                    }
                    odds = cal.day < 15   ? 25000
                           : cal.day < 30 ? 10000
                           : cal.day < 60 ? 4000
                                          : 500;
                    if (rand() % odds != 0) {
                        continue;
                    }
                    {
                        int mult = cal.day > 90   ? 5
                                   : cal.day > 60 ? 3
                                   : cal.day > 40 ? 2
                                                  : 1;
                        float ang = (float)(rand() % 360) *
                                    (float)(M_PI / 180.0);
                        float dist = 500.0f + (float)(rand() % 300);
                        nov_i16 hship = hector_ship_id(&store, player.id);
                        if (nov_traffic_spawn_hector(
                                &traffic, &store, hship,
                                player.body.x + sinf(ang) * dist,
                                player.body.y - cosf(ang) * dist,
                                mult) >= 0) {
                            if (cal.day >= 30) {
                                char taunt[200];
                                if (nov_strl_get_one(&store, 30000,
                                                     5 + rand() % 3, taunt,
                                                     sizeof(taunt)) ==
                                    NOV_OK) {
                                    printf("%s\n", taunt);
                                }
                            }
                            printf("Captain Hector has arrived!\n");
                        }
                    }
                }
            }
            (void)nov_traffic_apply_hits(&traffic, &combat, &store);
            /*
             * PE ApplyShotDamage → FUN_00466fc0: kills and disables the
             * player causes update the per-system legal record, which
             * spreads to allies/enemies (docs/re/legal-record.md).
             */
            if (traffic.crime_count > 0) {
                int ci;
                for (ci = 0; ci < traffic.crime_count; ci++) {
                    (void)nov_legal_apply(&legal, &legal_map, &govts,
                                          world.syst.id,
                                          traffic.crimes[ci].victim_govt,
                                          traffic.crimes[ci].crime);
                }
                nov_traffic_clear_crimes(&traffic);
                /* Existing gates read pilot.legal for the current system. */
                pilot.legal = nov_legal_get(&legal, world.syst.id);
                printf("Legal record in %s: %d\n", world.syst.name,
                       pilot.legal);
            }
            {
                /* PE post-knockback clamp cap: GetMaxSpeed ×1.5 (×1.8 AB). */
                float knock_cap = 0.0f;
                nov_ship_motion_params(&player.cls, &knock_cap, NULL, NULL);
                knock_cap *= NOV_PLAYER_SPEED_BONUS *
                             (afterburning ? NOV_AFTERBURN_SPEED_MULT : 1.0f);
                /*
                 * Stellars with a Weapon shoot back (PE 0042d890). They
                 * only bother when the player's standing makes them
                 * hostile — or, with Flags2 0x0200, once a demand for
                 * tribute has provoked them.
                 */
                {
                    int si3;

                    (void)nov_world_stellar_fire(
                        &world, dt, player.body.x, player.body.y,
                        vitals.alive && pilot.legal < 0);
                    for (si3 = 0; si3 < world.stellar_count; si3++) {
                        nov_stellar *ws = &world.stellars[si3];

                        if (!ws->has_weapon) {
                            continue;
                        }
                        nov_combat_step(&ws->combat, dt);
                        if (nov_traffic_apply_combat_hits_player(
                                &traffic, &ws->combat, ws->spob.name, 0, 1, 0,
                                &vitals, player.body.x, player.body.y,
                                &player.body.vx, &player.body.vy,
                                (float)player.cls.mass, knock_cap, &store)) {
                            (void)player_escape_pod(&pilot, &store);
                            place_at_first_stellar(&player, &world);
                            nov_player_vitals_refill(&vitals);
                            printf("Respawned (deaths=%d).\n",
                                   vitals.deaths);
                        }
                    }
                }
                if (nov_traffic_apply_hits_player(
                        &traffic, &vitals, player.body.x, player.body.y,
                        &player.body.vx, &player.body.vy,
                        (float)player.cls.mass, knock_cap, &store)) {
                    /* Respawn near first stellar after a beat. */
                    (void)player_escape_pod(&pilot, &store);
                    place_at_first_stellar(&player, &world);
                    nov_player_vitals_refill(&vitals);
                    printf("Respawned (deaths=%d). "
                           "Shields/armor/fuel restored.\n",
                           vitals.deaths);
                }
            }
            {
                int ei;
                /* 0 = no living wingman (also when none hired). */
                int escort_alive = 0;
                for (ei = 0; ei < NOV_MAX_NPCS; ei++) {
                    if (traffic.npcs[ei].alive && traffic.npcs[ei].role == 1) {
                        escort_alive = 1;
                        break;
                    }
                }
                {
                    nov_misn_world mw;
                    /* Bible combat rating tracks kills; legal +1 per new kill (MVP). */
                    if (traffic.kill_count > pilot.combat_rating) {
                        int dk =
                            traffic.kill_count - pilot.combat_rating;
                        pilot.combat_rating = traffic.kill_count;
                        pilot.legal += dk;
                    }
                    nov_misn_world_init(&mw, &store, world.syst.id, 0, &cal);
                    mw.ranks = &ranks;
            mw.legal = &legal;
            mw.legal_map = &legal_map;
                    nov_misn_update_combat_goals(&missions, traffic.kill_count,
                                                 escort_alive, &pilot, &mw);
                    nov_misn_update_special_goals(&missions, &traffic, &pilot,
                                                  &mw);
                }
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

        SDL_GetWindowSize(win, &win_w, &win_h);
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
                     vitals.fuel,
                     map_links_only ? "links" : "all");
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
            static const char *items[6] = {
                "New Pilot", "Open Pilot", "Quit",
                "Resume", "Preferences", "About"};
            int yi;
            int si;
            Uint32 menu_now = SDL_GetTicks();
            /* Splash auto-advance (PE FUN_004aaf60 then main screen). */
            if (menu_phase == 0 && menu_splash_until != 0 &&
                menu_now >= menu_splash_until) {
                menu_phase = 1;
                printf("  main screen (after splash)\n");
            }
            SDL_SetRenderDrawColor(ren, 8, 10, 22, 255);
            SDL_RenderClear(ren);
            if (menu_phase == 0 && menu_splash_tex != NULL) {
                /*
                 * PE SplashDraw 004aaf60: PICT 131 centered UNSCALED on
                 * black. Downscale uniformly only if the window is smaller.
                 */
                SDL_Rect dst;
                float sc = 1.0f;
                if (menu_splash_w > win_w || menu_splash_h > win_h) {
                    float sx = (float)win_w /
                               (float)(menu_splash_w > 0 ? menu_splash_w : 1);
                    float sy = (float)win_h /
                               (float)(menu_splash_h > 0 ? menu_splash_h : 1);
                    sc = sx < sy ? sx : sy;
                }
                dst.w = (int)((float)menu_splash_w * sc + 0.5f);
                dst.h = (int)((float)menu_splash_h * sc + 0.5f);
                dst.x = (win_w - dst.w) / 2;
                dst.y = (win_h - dst.h) / 2;
                SDL_RenderCopy(ren, menu_splash_tex, NULL, &dst);
                /* PE draws nothing over the splash art. */
                present_frame(ren, win_w, win_h, &running);
                continue;
            }
            /* PE MainScreenAnimTick: slides 60 fps + logo flicker + snd cues. */
            {
                nov_menu_anim_ev aev;
                nov_menu_anim_tick_ev(&menu_anim, menu_now, 0, &aev);
                for (si = 0; si < 3; si++) {
                    if (aev.slide_started[si]) {
                        (void)nov_sound_play("snd-602"); /* slide start, 50 */
                    }
                    if (aev.slide_finished[si]) {
                        (void)nov_sound_play("snd-603"); /* slide end, 50 */
                    }
                }
            }
            /*
             * One uniform art transform (MainScreenTitleDraw origin; engine
             * scales to cover). Art and every cölr position share it.
             */
            nov_menu_xform_cover(win_w, win_h, &menu_xf);
            if (menu_title_tex != NULL && menu_title_w > 0 && menu_title_h > 0) {
                SDL_Rect dst;
                dst.x = (int)(menu_xf.ox + 0.5f);
                dst.y = (int)(menu_xf.oy + 0.5f);
                dst.w = (int)(1024.0f * menu_xf.scale + 0.5f);
                dst.h = (int)(768.0f * menu_xf.scale + 0.5f);
                SDL_RenderCopy(ren, menu_title_tex, NULL, &dst);
            }
            /* Logo spïn 606: random-flicker frame (MainScreenDrawAnims). */
            if (menu_logo_n > 0) {
                int lf = nov_menu_anim_logo_frame(&menu_anim);
                SDL_Texture *ltx =
                    (lf >= 0 && lf < menu_logo_n) ? menu_logo_tex[lf] : NULL;
                if (ltx != NULL) {
                    SDL_Rect dst;
                    nov_menu_xform_apply(&menu_xf,
                                         menu_colr.loaded ? menu_colr.logo_x
                                                          : 191,
                                         menu_colr.loaded ? menu_colr.logo_y
                                                          : 162,
                                         &dst.x, &dst.y);
                    dst.w = (int)((float)menu_logo_cw * menu_xf.scale + 0.5f);
                    dst.h = (int)((float)menu_logo_ch * menu_xf.scale + 0.5f);
                    SDL_SetTextureBlendMode(ltx, SDL_BLENDMODE_BLEND);
                    SDL_RenderCopy(ren, ltx, NULL, &dst);
                }
            }
            /* Slides spïn 608–610 while animating (MainScreenDrawAnims). */
            for (si = 0; si < 3; si++) {
                int sf = nov_menu_anim_slide_draw_frame(&menu_anim, si);
                if (sf < 0 || sf >= menu_slide_n[si]) {
                    continue;
                }
                if (menu_slide_tex[si][sf] == NULL) {
                    continue;
                }
                {
                    SDL_Rect dst;
                    nov_menu_xform_apply(&menu_xf,
                                         menu_colr.loaded
                                             ? menu_colr.slide_x[si]
                                             : 343,
                                         menu_colr.loaded
                                             ? menu_colr.slide_y[si]
                                             : 399 + si * 63,
                                         &dst.x, &dst.y);
                    dst.w = (int)((float)menu_slide_cw[si] * menu_xf.scale +
                                  0.5f);
                    dst.h = (int)((float)menu_slide_ch[si] * menu_xf.scale +
                                  0.5f);
                    SDL_SetTextureBlendMode(menu_slide_tex[si][sf],
                                            SDL_BLENDMODE_BLEND);
                    SDL_RenderCopy(ren, menu_slide_tex[si][sf], NULL, &dst);
                }
            }
            /* Button rects from cölr via the shared transform. */
            if (menu_colr.loaded) {
                for (yi = 0; yi < 6; yi++) {
                    nov_menu_xform_apply(&menu_xf, menu_colr.btn_x[yi],
                                         menu_colr.btn_y[yi], &menu_btns[yi].x,
                                         &menu_btns[yi].y);
                    menu_btns[yi].w = (int)((float)(menu_btn_sizes[yi][0] > 0
                                                        ? menu_btn_sizes[yi][0]
                                                        : 100) *
                                                menu_xf.scale +
                                            0.5f);
                    menu_btns[yi].h = (int)((float)(menu_btn_sizes[yi][1] > 0
                                                        ? menu_btn_sizes[yi][1]
                                                        : 60) *
                                                menu_xf.scale +
                                            0.5f);
                }
            } else {
                nov_menu_layout_buttons6(
                    win_w, win_h, NULL,
                    menu_btn_loaded ? (const int (*)[2])menu_btn_sizes : NULL,
                    menu_btns);
            }
            /*
             * PE buttons (spïn 600–605): frame 0 always; frame 1 only while
             * mouse-pressed on the button (MainScreenClickTrack). Hover is
             * shown by the rollover sprite, never by the button art.
             */
            {
                int mx0;
                int my0;
                Uint32 mstate = SDL_GetMouseState(&mx0, &my0);
                int over = menu_hit_mask6(mx0, my0, menu_btns, menu_btn_sp);
                if (menu_pressed >= 0 &&
                    (mstate & SDL_BUTTON(SDL_BUTTON_LEFT)) == 0) {
                    menu_pressed = -1; /* release landed outside window */
                    menu_press_off = 0;
                } else if (menu_pressed >= 0) {
                    /*
                     * PE MainScreenClickTrack drag: sliding onto a different
                     * button re-presses it (snd 600, frame 1 moves); sliding
                     * off all buttons plays snd 601 once (cancel-feel).
                     */
                    if (over >= 0 &&
                        nov_menu_anim_btn_visible(&menu_anim, over)) {
                        if (over != menu_pressed) {
                            menu_pressed = over;
                            (void)nov_sound_play("snd-600");
                        }
                        menu_press_off = 0;
                    } else if (!menu_press_off) {
                        menu_press_off = 1;
                        (void)nov_sound_play("snd-601");
                    }
                }
                for (yi = 0; yi < 6; yi++) {
                    SDL_Rect r;
                    int fr =
                        (yi == menu_pressed && over == menu_pressed) ? 1 : 0;
                    if (!nov_menu_anim_btn_visible(&menu_anim, yi)) {
                        continue;
                    }
                    r.x = menu_btns[yi].x;
                    r.y = menu_btns[yi].y;
                    r.w = menu_btns[yi].w;
                    r.h = menu_btns[yi].h;
                    if (menu_btn_tex[yi][0] != NULL) {
                        SDL_Texture *tx = menu_btn_tex[yi][fr];
                        if (tx == NULL) {
                            tx = menu_btn_tex[yi][0];
                        }
                        SDL_SetTextureBlendMode(tx, SDL_BLENDMODE_BLEND);
                        SDL_RenderCopy(ren, tx, NULL, &r);
                    } else {
                        nov_port_draw_slice_btn(ren, &pui, &r, items[yi],
                                                yi == menu_sel);
                    }
                }
                /*
                 * Rollover spïn 607 (MainScreenHoverTick + RolloverDraw):
                 * frame = hovered button (keyboard selection counts as
                 * hover), neutral last frame otherwise; alpha = level/32.
                 */
                if (menu_roll_n > 0 && menu_anim.slide_done &&
                    menu_overlay == 0) {
                    int neutral = menu_roll_n - 1;
                    /*
                     * PE: no mouse hit → neutral glyph frame. Arrow-key
                     * navigation (engine aid; PE has hotkeys only) shows the
                     * selected button's icon until the mouse moves again.
                     */
                    int target = over >= 0 ? over
                                 : menu_kb_nav ? menu_sel
                                               : -1;
                    nov_menu_hover_tick(&menu_hover, menu_now, target,
                                        neutral);
                    if (menu_hover.level > 0 && menu_hover.cur >= 0 &&
                        menu_hover.cur < menu_roll_n &&
                        menu_roll_tex[menu_hover.cur] != NULL) {
                        SDL_Rect dst;
                        SDL_Texture *rtx = menu_roll_tex[menu_hover.cur];
                        nov_menu_xform_apply(&menu_xf,
                                             menu_colr.loaded
                                                 ? menu_colr.logo2_x
                                                 : 444,
                                             menu_colr.loaded
                                                 ? menu_colr.logo2_y
                                                 : 335,
                                             &dst.x, &dst.y);
                        dst.w = (int)((float)menu_roll_cw * menu_xf.scale +
                                      0.5f);
                        dst.h = (int)((float)menu_roll_ch * menu_xf.scale +
                                      0.5f);
                        SDL_SetTextureBlendMode(rtx, SDL_BLENDMODE_BLEND);
                        SDL_SetTextureAlphaMod(
                            rtx, (Uint8)(menu_hover.level * 255 /
                                         NOV_MENU_HOVER_MAX));
                        SDL_RenderCopy(ren, rtx, NULL, &dst);
                        SDL_SetTextureAlphaMod(rtx, 255);
                    }
                }
            }
            /*
             * PE MainScreenCompose pilot panel (pilot loaded): STR# 2002
             * labels at art (cx−190/cx+120), values at (cx−185/cx+125),
             * rows y = cy+250…cy+346. Values limited to engine state
             * (pilot name / subtitle / thumbnail are residuals).
             */
            if (menu_pilot_loaded && menu_anim.slide_done) {
                char valbuf[64];
                int px;
                int py;
                /*
                 * Pilot-panel ship image.
                 *
                 * The PE draws the target-display pict (PICT 3000+id−128)
                 * here, and it comes out wrong: that art is a 128x64
                 * schematic with the ship sitting off to one side of a
                 * striped panel, so on the menu it reads as a squashed
                 * sliver pushed left of centre. The original has the same
                 * problem — its PICT 3000+ uses live in the outfitter
                 * (FUN_0048ea70) and shipyard (FUN_004903c0), where that
                 * framing suits the target display it was drawn for.
                 *
                 * This is a deliberate departure: draw the hull the way
                 * the game draws it in space, centred in the gap between
                 * the two columns of panel text.
                 */
                {
                    int fr = 0;
                    SDL_Texture *stex;

                    if (player.sprite.frame_count > 0) {
                        stex = frame_texture(ren, &player.sprite, fr);
                        if (stex != NULL) {
                            SDL_Rect dst;
                            int lw = 0;
                            int gap_l;
                            int cx;
                            int cy;
                            int tx;
                            int ty;
                            int k;
                            const char *lt[3];

                            /* Widest thing in the left column. */
                            lt[0] = pilot.name;
                            lt[1] = pilot.ship_name;
                            lt[2] = player.cls.name;
                            for (k = 0; k < 3; k++) {
                                int w = nov_font_text_w(
                                    lt[k] != NULL ? lt[k] : "", 1);

                                if (w > lw) {
                                    lw = w;
                                }
                            }
                            for (k = 0; k < 3; k++) {
                                int w = nov_font_text_w(menu_pnl_lbl[k], 1);

                                if (w > lw) {
                                    lw = w;
                                }
                            }
                            /* Centre between the columns, and on the rows. */
                            gap_l = 327 + lw;
                            cx = (gap_l + 632) / 2;
                            cy = (634 + 730) / 2;
                            nov_menu_xform_apply(&menu_xf, cx, cy, &tx, &ty);
                            dst.w = (int)((float)player.sprite.width *
                                              menu_xf.scale + 0.5f);
                            dst.h = (int)((float)player.sprite.height *
                                              menu_xf.scale + 0.5f);
                            dst.x = tx - dst.w / 2;
                            dst.y = ty - dst.h / 2;
                            SDL_SetTextureBlendMode(stex, SDL_BLENDMODE_BLEND);
                            SDL_RenderCopy(ren, stex, NULL, &dst);
                            SDL_DestroyTexture(stex);
                        }
                    }
                }
                SDL_SetRenderDrawColor(ren, 190, 200, 220, 255);
#define MENU_PNL(axc, ayc, s)                                            \
    do {                                                                 \
        nov_menu_xform_apply(&menu_xf, (axc), (ayc), &px, &py);          \
        nov_font_draw(ren, px, py, (s), 1);                              \
    } while (0)
                MENU_PNL(322, 634, menu_pnl_lbl[0]); /* 251 pilot label */
                MENU_PNL(327, 646,
                         pilot.name[0] != '\0' ? pilot.name : "(unnamed)");
                MENU_PNL(322, 670, menu_pnl_lbl[1]); /* 255 ship label */
                MENU_PNL(327, 682,
                         pilot.ship_name[0] != '\0' ? pilot.ship_name
                                                    : player.cls.name);
                MENU_PNL(322, 706, menu_pnl_lbl[2]); /* 256 class label */
                MENU_PNL(327, 718, player.cls.name);
                MENU_PNL(632, 634, menu_pnl_lbl[3]); /* 278 system label */
                MENU_PNL(637, 646, menu_pnl_lbl[4]); /* 279 (2nd line) */
                MENU_PNL(637, 658, world.syst.name);
                MENU_PNL(632, 682, menu_pnl_lbl[5]); /* 254 rating label */
                snprintf(valbuf, sizeof(valbuf), "%d", pilot.combat_rating);
                MENU_PNL(637, 694, valbuf);
                MENU_PNL(632, 718, menu_pnl_lbl[6]); /* 252 date label */
                snprintf(valbuf, sizeof(valbuf), "Day %d", cal.day + 1);
                MENU_PNL(637, 730, valbuf);
#undef MENU_PNL
            } else if (!menu_pilot_loaded && menu_anim.slide_done &&
                       menu_pnl_nopilot[0] != '\0' && menu_title_tex != NULL) {
                /*
                 * PE MainScreenCompose, no pilot: STR# 2002 idx 0x114 in a
                 * centered box at (cx±150, cy+310) — art (512, 694).
                 */
                int px;
                int py;
                nov_menu_xform_apply(&menu_xf, 512, 694, &px, &py);
                SDL_SetRenderDrawColor(ren, 190, 200, 220, 255);
                nov_font_draw(ren,
                              px - (int)strlen(menu_pnl_nopilot) *
                                       NOV_FONT_CELL_W / 2,
                              py, menu_pnl_nopilot, 1);
            }
            if (menu_overlay != 0) {
                int ox;
                int oy;
                int mx0;
                int my0;
                int hov;
                SDL_GetMouseState(&mx0, &my0);
                dialog_origin(&menu_dlg, win_w, win_h, &ox, &oy);
                hov = nov_dialog_hit(&menu_dlg, mx0 - ox, my0 - oy);
                draw_dialog(ren, &menu_dlg, win_w, win_h, hov,
                            menu_overlay == 4 ? (const char (*)[64])open_names
                                              : NULL,
                            menu_overlay == 4 ? open_count : 0);
            } else if (menu_title_tex == NULL) {
                /* Text-fallback menu only — PE draws no hint bar. */
                SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
                nov_font_draw(ren, 40, win_h - 36,
                              "N/O/Q/E/P/A  |  Enter  |  click buttons", 1);
            }
            present_frame(ren, win_w, win_h, &running);
            continue;
        }

        if (mode == MODE_MAP) {
            int view_w = nov_status_view_w(&sbar, win_w);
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
                             world.syst.id, &map, &world.syst, &pui, &legal,
                             map_dominated_syst, &govts, &missions);
            if (map_find_open) {
                draw_dialog(ren, &map_find_dlg, win_w, win_h, -1, NULL, 0);
            }
            nov_status_draw(ren, &sbar, win_w, win_h, &world, &traffic, &vitals,
                            &combat, &pilot, player.cls.name, tname, tland,
                            player.body.x, player.body.y, map.nav_mode,
                            map_syst_name(&galaxy,
                                          nov_map_dest_syst(
                                              &map, world.syst.hyperlinks)),
                            hyper_jump_ready(&player, &vitals, &world, &pilot, &store));
            present_frame(ren, win_w, win_h, &running);
            continue;
        }

        {
            int view_w = nov_status_view_w(&sbar, win_w);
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

            /* Bible sÿst BkgndColor: RRGGBB, zero meaning pure black. */
            SDL_SetRenderDrawColor(ren,
                                   (Uint8)((world.syst.bkgnd_color >> 16) &
                                           0xffu),
                                   (Uint8)((world.syst.bkgnd_color >> 8) &
                                           0xffu),
                                   (Uint8)(world.syst.bkgnd_color & 0xffu),
                                   255);
            SDL_RenderClear(ren);

            /*
             * When landed, PE shows only the port dialog (no flight view).
             * Drawing stellars+land boxes under the spaceport PICT leaks through
             * the PICT's transparent wells — so skip the world entirely here.
             */
            if (mode == MODE_LANDED && landed != NULL) {
                nov_draw_landed_overlay(ren, view_w, win_h, landed, land_tex,
                                    land_screen, hub_sel, hub_n, hub_ids,
                                    &outfit_shop, &ship_shop, misn_offers,
                                    misn_offer_count, misn_offer_sel, &missions,
                                    &store, &pui, &pilot, trade_sel,
                                    pilot.credits, pilot.free_mass, &world.syst,
                                    &galaxy, &escorts, player.cls.name,
                                    player.cls.name);
            } else {
                /*
                 * No in-flight nebula bitmap: the Bible says nëbu images are
                 * "displayed in the background of the star map" and have no
                 * effect in game, and the PE flight path draws only
                 * BkgndColor plus the star sprites.
                 */
                /*
                 * The PE's "camera" for stars is the player position
                 * itself (ship +0x18/+0x1c), not the view's top-left —
                 * nov_starfield_screen_pos re-adds the viewport centre.
                 * Passing cam_x here would offset the draw from the wrap
                 * band by half a screen and stars would blink out mid-view.
                 */
                draw_stars(ren, &starfield, disp_star);
                /*
                 * Nebula art sits over the starfield and under everything
                 * else — its transparent holes are what let the stars
                 * show through. The texture was already being loaded per
                 * system; it just was never drawn.
                 */
                draw_nebula(ren, nebu_tex, nebu_w, nebu_h, view_w, win_h,
                            cam_x, cam_y);
                /* Asteroids sit between the stars and the stellars. */
                {
                    int ai;

                    for (ai = 0; ai < NOV_ROID_MAX; ai++) {
                        const nov_asteroid *a = &roids.rock[ai];
                        SDL_Texture *at;
                        SDL_Rect ad;

                        if (!disp_roid[ai].visible) {
                            continue;
                        }
                        at = frame_texture(ren,
                                           (nov_sprite *)&roids.sprite[a->type],
                                           disp_roid[ai].frame);
                        if (at == NULL) {
                            continue;
                        }
                        ad.w = roids.sprite[a->type].width;
                        ad.h = roids.sprite[a->type].height;
                        ad.x = disp_roid[ai].x;
                        ad.y = disp_roid[ai].y;
                        SDL_SetTextureBlendMode(at, SDL_BLENDMODE_BLEND);
                        SDL_RenderCopy(ren, at, NULL, &ad);
                        SDL_DestroyTexture(at);
                    }
                }
                draw_stellars(ren, &world, cam_x, cam_y, view_w, win_h,
                              land_near ? land_near : nearest, land_tgt,
                              disp_stellar);

                if (mode == MODE_SPACE || mode == MODE_HYPER) {
                    int ni;
                    draw_npcs(ren, &traffic, cam_x, cam_y, scale,
                              disp_ship);
                    if (mode == MODE_SPACE) {
                        draw_shots(ren, &combat, cam_x, cam_y);
                        for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
                            if (traffic.npcs[ni].alive) {
                                draw_shots(ren, &traffic.npcs[ni].combat, cam_x,
                                           cam_y);
                            }
                        }
                        /* Stellar weapons shoot from their own pools. */
                        for (ni = 0; ni < world.stellar_count; ni++) {
                            if (world.stellars[ni].has_weapon) {
                                draw_shots(ren, &world.stellars[ni].combat,
                                           cam_x, cam_y);
                            }
                        }
                        draw_fx(ren, &traffic, cam_x, cam_y);
                    }
                    /* Bible shän 0x0001|0x0002: glow whenever turning. */
                    if (mode == MODE_SPACE && player.has_glow &&
                        g_prefs_glows &&
                        (player.body.thrust != 0 ||
                         (player.body.turn != 0 &&
                          nov_shan_glow_on_turn(&player.shan)))) {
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

            nov_status_draw(ren, &sbar, win_w, win_h, &world, &traffic, &vitals,
                            &combat, &pilot, player.cls.name, tname, tland,
                            player.body.x, player.body.y, map.nav_mode,
                            map_syst_name(&galaxy,
                                          nov_map_dest_syst(
                                              &map, world.syst.hyperlinks)),
                            hyper_jump_ready(&player, &vitals, &world, &pilot, &store));
        }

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
    {
        int bi, fr;
        for (bi = 0; bi < 3; bi++) {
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
