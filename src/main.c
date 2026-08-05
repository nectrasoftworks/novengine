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
#include "nov_audio_sdl.h"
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

#include "nov_app.h"
#include "nov_log.h"
#include "nov_notify.h"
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
 * main()'s own state: the loop's cursors and scratch. These never
 * left this file, so they stay with the loop that owns them rather
 * than joining the shared app state.
 */
static nov_i16 start_id = -1;
static nov_i16 syst_id = 130; /* Sol */
static float star_prev_x = 0.0f;
static float star_prev_y = 0.0f;
static nov_i16 star_syst = -1;
static int keys_injected = 0;
static nov_sprite menu_roll_sp;
static Uint32 prev_ticks;
static char title[320];

/*
 * Boot, then the game loop. The loop drains the OS event queue, ticks the
 * simulation, draws exactly one mode's frame and presents it, bracketed by
 * profiler slot 0; the star scroll (doubled during an x2 warp) and the two
 * second FPS report are GameLoop's own work.
 *
 * PE: FUN_00417600 [GameLoop] — close, the loop body matches, but main()
 * also carries PE's boot — resource load, scenario validation, art and
 * cölr layout, prefs — which in the PE runs before GameLoop is entered.
 */
int main(int argc, char **argv)
{
    int rc = 0;
    int i;
    int audio_mode = MODE_MENU;
    debug_keys = getenv("NOV_DEBUG") != NULL;

    for (i = 1; i < argc; i++) {
        if ((strcmp(argv[i], "--ship") == 0 || strcmp(argv[i], "-s") == 0) &&
            i + 1 < argc) {
            start_id = (nov_i16)atoi(argv[++i]);
            ship_override = start_id;
        } else if (strcmp(argv[i], "--system") == 0 && i + 1 < argc) {
            syst_id = (nov_i16)atoi(argv[++i]);
        } else if (strcmp(argv[i], "-h") == 0 ||
                   strcmp(argv[i], "--help") == 0) {
            fprintf(
                stderr,
                "Usage: %s [game-dir] [--ship ID] [--system ID]\n"
                "  Arrows       turn & thrust (down = flip & brake)\n"
                "  Z            afterburner (needs burner outfit + fuel)\n"
                "  Space        fire primary\n"
                "  LCtrl        fire secondary\n"
                "  ` / R / N    target next / nearest / clear (PE keys)\n"
                "  \\            cycle hyperspace destination\n"
                "  L            land / lift off\n"
                "  H / M        star map (arrows pan, J jump)\n"
                "  Landed:      ↑↓ menu  Enter open/buy  V sell  Esc back\n"
                "  , / .        prev / next ship\n"
                "  [/]          zoom\n"
                "  A            abort active mission (landed)\n"
                "  Q / Esc      quit / close the map / lift off\n"
                "Default system 130 = Sol. Land refuels. Start 75k cr.\n"
                "Nebula samples: 155 Obatta, 271 Holpa, 288 Kipa.\n",
                argv[0]);
            return 0;
        } else if (argv[i][0] != '-') {
            root = argv[i];
        }
    }

    memset(&g_sim.player, 0, sizeof(g_sim.player));
    nov_store_init(&store);
    nov_world_init(&g_sim.world);
    nov_combat_init(&g_sim.combat);
    nov_traffic_init(&g_sim.traffic);
    g_sim.target = -1; /* 0 is a real slot; "none" has to be said */
    g_sim.stellar_target = -1;
    g_port.board_npc = -1; /* 0 is a real NPC slot */
    g_port.comm_npc = -1;
    nov_nebu_set_init(&nebulae);
    hyper_dests_clear(&g_sim.hyper);
    /*
     * Give the core rules somewhere to speak. Mission completions and
     * the like were reaching stdout and nowhere the player could see.
     */
    nov_notify_set(nov_message_post);
    /*
     * And somewhere to act. Five set-expression operators change the
     * ship, the system or a stellar, which core cannot reach on its own.
     */
    install_scriptfx();
    nov_galaxy_init(&galaxy);
    /* The first system counts as an arrival: roll every mission once. */
    nov_misn_reroll_availability(&misn_rolls);
    nov_misn_log_init(&g_sim.missions);
    nov_calendar_init(&g_sim.cal);
    nov_escort_init(&g_sim.escorts);
    /*
     * The displayed date starts from the scenario's chär, not from the
     * engine's fallback. nov_calendar_init seeds 1 January 2250, which
     * is what the PE uses when a scenario ships no chär at all
     * (FUN_004cd4b0's defaults) — stock Nova ships one saying the 23rd
     * of June 1177, with " NC" as its suffix. Leaving the fallback in
     * place meant the main screen read "Jan. 1st, 2250" before a pilot
     * existed, and again after loading one, since a save carries only
     * the elapsed day count and replays it on top of whatever the
     * calendar was seeded with.
     */
    {
        nov_char dc;

        if (nov_char_default(&dc, &store) == NOV_OK) {
            nov_calendar_set_start(&g_sim.cal, dc.start_day, dc.start_month,
                                   dc.start_year, dc.date_prefix,
                                   dc.date_suffix);
        }
    }
    g_port.hub_pressed = -1;
    memset(&g_port.outfit_shop, 0, sizeof(g_port.outfit_shop));
    /* Slot 0 is a real jünk record; the empty seat is -1. */
    g_port.junk_bought_row = -1;
    g_port.junk_sold_row = -1;
    g_port.capture_ask = 0;
    g_port.capture_npc = -1;
    memset(&g_port.ship_shop, 0, sizeof(g_port.ship_shop));
    memset(&g_sim.pilot, 0, sizeof(g_sim.pilot));
    memset(&g_sim.vitals, 0, sizeof(g_sim.vitals));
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

    /*
     * Text. The game directory holds Geneva.ttf and Charcoal.ttf, which
     * are the faces the original draws with; without them we are on the
     * built-in 5x7 glyphs, which is a placeholder and looks like one.
     */
    if (nov_font_init(root)) {
        printf("Text: Geneva and Charcoal from \"%s\"\n", root);
    } else {
        printf("Text: built-in fallback font (no Geneva.ttf in \"%s\")\n",
               root);
    }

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
     * frame with Begin/End (0046fde0 / 0046fe20 / 0046fe80). The PE names
     * 21 slots; we bracket the five that matter for our loop shape, with
     * the same nesting for those five.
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
        int no = nov_oops_table_load(&oopses, &store);
        printf("  öops: %d disasters\n", no);
    }
    {
        int nj = nov_junk_table_load(&junks, &store);
        printf("  jünk: %d specialised commodities\n", nj);
    }
    {
        int nf = nov_flet_load(&flets, &store);
        printf("  flëts: %d fleets\n", nf);
    }
    nov_map_init(&map);
    nov_asteroid_field_init(&g_sim.roids);
    map_find_text[0] = '\0';
    memset(&map_find_dlg, 0, sizeof(map_find_dlg));
    nov_hyper_init(&g_sim.hyper_state);
    nov_starfield_init(&g_sim.starfield);
    if (nov_starfield_load(&g_sim.starfield, &store) != NOV_OK) {
        printf("  starfield: spïn %d unavailable\n", NOV_STARFIELD_SPIN);
    } else {
        printf("  starfield: spïn %d → %dx%d × %d frames\n",
               NOV_STARFIELD_SPIN, g_sim.starfield.sprite.width,
               g_sim.starfield.sprite.height,
               g_sim.starfield.sprite.frame_count);
    }
    if (nov_world_load_system(&g_sim.world, &store, syst_id, &g_sim.pilot) != NOV_OK) {
        fprintf(stderr, "Could not load system %d\n", (int)syst_id);
        nov_galaxy_free(&galaxy);
    nov_starfield_free(&g_sim.starfield);
    nov_asteroid_field_free(&g_sim.roids);
    nov_nebu_set_free(&nebulae);
        nov_store_free(&store);
        return 1;
    }

    /* Nebula texture created after SDL renderer is ready. */
    g_sim.active_nebu = nov_nebu_at(&nebulae, g_sim.world.syst.galaxy_x,
                                    g_sim.world.syst.galaxy_y);
    if (g_sim.active_nebu != NULL && g_sim.active_nebu->has_image) {
        printf("System in nebula %d \"%s\" (%dx%d art)\n",
               (int)g_sim.active_nebu->id, g_sim.active_nebu->name,
               g_sim.active_nebu->image.width,
               g_sim.active_nebu->image.height);
    } else {
        printf("System outside nebulae (stars-only backdrop).\n");
    }
    hyper_dests_build(&g_sim.hyper, &store, &g_sim.world.syst);
    nov_galaxy_visit(&galaxy, g_sim.world.syst.id);
    printf("Hyperlinks from %s: %d destination(s)\n", g_sim.world.syst.name,
           g_sim.hyper.count);

    if (start_id < 128) {
        /* The scenario's own starting hull, not a hardcoded one. */
        nov_char sc;

        if (nov_char_default(&sc, &store) == NOV_OK) {
            start_id = (nov_i16)(128 + sc.ship_index);
        } else {
            start_id = 128;
        }
    }
    if (game_ship_load(&g_sim.player, &store, start_id) != NOV_OK) {
        fprintf(stderr, "Could not load ship %d\n", (int)start_id);
        nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
        nov_store_free(&store);
        return 1;
    }
    place_at_first_stellar(&g_sim.player, &g_sim.world);
    (void)nov_combat_load_ship(&g_sim.combat, &store, &g_sim.player.cls);
    nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
    nov_pilot_init(&g_sim.pilot, &g_sim.player.cls, 0);
    nov_pilot_seed_stock(&g_sim.pilot, &store, &g_sim.player.cls);
    {
        float hx = (float)(g_sim.player.shan.base_x_size > 0
                               ? g_sim.player.shan.base_x_size
                               : 32);
        float hy = (float)(g_sim.player.shan.base_y_size > 0
                               ? g_sim.player.shan.base_y_size
                               : 32);
        g_sim.vitals.radius = (hx < hy ? hx : hy) * 0.40f;
        if (g_sim.vitals.radius < 10.0f) {
            g_sim.vitals.radius = 10.0f;
        }
    }
    printf("Pilot starts with %d credits.\n", g_sim.pilot.credits);

    (void)nov_sound_init(); /* PE "loading sounds" (FUN_00416100) */
    nov_sound_bind_store(&store); /* snd-N cues resolve from the store */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        game_ship_clear(&g_sim.player);
        nov_store_free(&store);
        return 1;
    }
    /* Audio-device failure is non-fatal (headless and no-device systems). */
    (void)nov_audio_sdl_init();

    win = SDL_CreateWindow("novengine", SDL_WINDOWPOS_CENTERED,
                           SDL_WINDOWPOS_CENTERED, 1024, 768,
                           SDL_WINDOW_RESIZABLE);
    if (win == NULL) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        rc = 1;
        goto done;
    }
    ren = SDL_CreateRenderer(
        win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (ren == NULL) {
        ren = SDL_CreateRenderer(win, -1, 0);
    }
    if (ren == NULL) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        rc = 1;
        goto done;
    }

    if (g_sim.active_nebu != NULL && g_sim.active_nebu->has_image) {
        nebu_tex = image_texture(ren, &g_sim.active_nebu->image);
        if (nebu_tex != NULL) {
            nebu_w = g_sim.active_nebu->image.width;
            nebu_h = g_sim.active_nebu->image.height;
        }
    }

    if (nov_status_bar_load(&sbar, ren, &store, 128) != NOV_OK) {
        fprintf(stderr, "Warning: status bar (ïntf/PICT) failed to load\n");
    }
    if (nov_port_ui_load_all(&pui, ren, &store) != NOV_OK) {
        fprintf(stderr, "Warning: port DITL/PICT dialogs failed to load\n");
    }
    nov_draw_load_brackets(ren, &store);

    printf("Main screen (PE FUN_00486ed0): N=New O/C=Open Q=Quit E=Resume "
           "P=Prefs A=About.\n");
    printf(
        "In space: Space fire, L land, H map, arrows fly, Z burner, "
        "` / R target.\n");
    printf("Port UI: PE DLOG+DITL+PICT chrome; mouse + keyboard.\n");
    /* PE FUN_004aaf60 splash PICT 131 then FUN_00488380 title 8000. */
    memset(&menu_colr, 0, sizeof(menu_colr));
    memset(&menu_anim, 0, sizeof(menu_anim));
    memset(&g_menu_art.logo, 0, sizeof(g_menu_art.logo));
    memset(g_menu_art.slide, 0, sizeof(g_menu_art.slide));
    if (load_landscape_tex(ren, &store, (nov_i16)NOV_MENU_PICT_SPLASH,
                           &g_menu_art.splash.tex) == NOV_OK &&
        g_menu_art.splash.tex != NULL) {
        SDL_QueryTexture(g_menu_art.splash.tex, NULL, NULL,
                         &g_menu_art.splash.w, &g_menu_art.splash.h);
        printf("  splash PICT %d (%dx%d)\n", NOV_MENU_PICT_SPLASH,
               g_menu_art.splash.w, g_menu_art.splash.h);
        menu_phase = 0;
        menu_splash_until = SDL_GetTicks() + 1500u; /* brief PE splash */
    } else {
        printf("  splash PICT %d not loaded — skip to main screen\n",
               NOV_MENU_PICT_SPLASH);
        menu_phase = 1;
        menu_splash_until = 0;
    }
    if (load_landscape_tex(ren, &store, (nov_i16)NOV_MENU_PICT_TITLE,
                           &g_menu_art.title.tex) == NOV_OK &&
        g_menu_art.title.tex != NULL) {
        SDL_QueryTexture(g_menu_art.title.tex, NULL, NULL, &g_menu_art.title.w,
                         &g_menu_art.title.h);
        printf("  main screen title PICT %d (%dx%d)\n", NOV_MENU_PICT_TITLE,
               g_menu_art.title.w, g_menu_art.title.h);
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
    /* PE spïn 600–605 main menu buttons (Bible + FUN_004ad960), not port 7500.
     */
    {
        int bi;
        memset(g_menu_art.btn_sp, 0, sizeof(g_menu_art.btn_sp));
        memset(g_menu_art.btn_tex, 0, sizeof(g_menu_art.btn_tex));
        g_menu_art.btn_loaded = 0;
        for (bi = 0; bi < NOV_MENU_SPIN_BTN_COUNT; bi++) {
            nov_menu_spin spn;
            g_menu_art.btn_sizes[bi][0] = 0;
            g_menu_art.btn_sizes[bi][1] = 0;
            if (nov_menu_spin_load(&spn, &store,
                                  (nov_i16)(NOV_MENU_SPIN_BTN0 + bi)) !=
                NOV_OK) {
                continue;
            }
            g_menu_art.btn_sizes[bi][0] = spn.x_size > 0 ? spn.x_size : 100;
            g_menu_art.btn_sizes[bi][1] = spn.y_size > 0 ? spn.y_size : 60;
            if (load_glow_sprite(&store, spn.sprites_id,
                                 &g_menu_art.btn_sp[bi], NULL,
                                 NULL) == NOV_OK) {
                int fr;
                int nfr = g_menu_art.btn_sp[bi].frame_count;
                if (nfr > 2) {
                    nfr = 2;
                }
                for (fr = 0; fr < nfr; fr++) {
                    g_menu_art.btn_tex[bi][fr] =
                        frame_texture(ren, &g_menu_art.btn_sp[bi], fr);
                }
                if (g_menu_art.btn_tex[bi][0] != NULL) {
                    g_menu_art.btn_loaded++;
                    printf(
                        "  main menu button spin %d → rle %d (%dx%d, %d fr)\n",
                        NOV_MENU_SPIN_BTN0 + bi, (int)spn.sprites_id,
                        g_menu_art.btn_sizes[bi][0],
                        g_menu_art.btn_sizes[bi][1],
                        g_menu_art.btn_sp[bi].frame_count);
                }
            }
        }
        if (g_menu_art.btn_loaded < NOV_MENU_SPIN_BTN_COUNT) {
            printf("  main menu buttons: %d/%d PE spins loaded\n",
                   g_menu_art.btn_loaded, NOV_MENU_SPIN_BTN_COUNT);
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
                                       16, g_menu_art.logo.tex,
                                       &g_menu_art.logo.n, &g_menu_art.logo.cw,
                                       &g_menu_art.logo.ch) == NOV_OK) {
                logo_max =
                    g_menu_art.logo.n > 0 ? g_menu_art.logo.n : logo_max;
                printf("  logo spin %d → PICT %d (%dx%d × %d fr)\n",
                       NOV_MENU_SPIN_LOGO, (int)lsp.sprites_id,
                       g_menu_art.logo.cw, g_menu_art.logo.ch,
                       g_menu_art.logo.n);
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
                                       16, g_menu_art.slide[si].tex,
                                       &g_menu_art.slide[si].n,
                                       &g_menu_art.slide[si].cw,
                                       &g_menu_art.slide[si].ch) == NOV_OK) {
                slide_max[si] = g_menu_art.slide[si].n > 0
                                    ? g_menu_art.slide[si].n
                                    : slide_max[si];
                printf("  slide spin %d → PICT %d (%dx%d × %d fr)\n",
                       NOV_MENU_SPIN_SLIDE0 + si, (int)ssp.sprites_id,
                       g_menu_art.slide[si].cw, g_menu_art.slide[si].ch,
                       g_menu_art.slide[si].n);
            }
        }
        nov_menu_anim_init(&menu_anim, slide_max, logo_max);
    }
    /* PE spïn 607 rollover glow (rlëD 8020/8021, 7 fr;
     * MainScreenRolloverDraw). */
    {
        nov_menu_spin rsp;
        memset(&menu_roll_sp, 0, sizeof(menu_roll_sp));
        memset(g_menu_art.roll.tex, 0, sizeof(g_menu_art.roll.tex));
        if (nov_menu_spin_load(&rsp, &store,
                               (nov_i16)NOV_MENU_SPIN_ROLLOVER) == NOV_OK &&
            load_glow_sprite(&store, rsp.sprites_id, &menu_roll_sp, NULL,
                             NULL) == NOV_OK) {
            int fr;
            g_menu_art.roll.n = menu_roll_sp.frame_count;
            if (g_menu_art.roll.n > 16) {
                g_menu_art.roll.n = 16;
            }
            for (fr = 0; fr < g_menu_art.roll.n; fr++) {
                g_menu_art.roll.tex[fr] =
                    frame_texture(ren, &menu_roll_sp, fr);
            }
            g_menu_art.roll.cw = rsp.x_size > 0 ? rsp.x_size : 136;
            g_menu_art.roll.ch = rsp.y_size > 0 ? rsp.y_size : 98;
            printf("  rollover spin %d → rle %d (%dx%d × %d fr)\n",
                   NOV_MENU_SPIN_ROLLOVER, (int)rsp.sprites_id,
                   g_menu_art.roll.cw, g_menu_art.roll.ch, g_menu_art.roll.n);
        }
    }
    nov_menu_hover_init(&menu_hover,
                        g_menu_art.roll.n > 0 ? g_menu_art.roll.n - 1 : 0, 0);
    /* PE prefs dialog: DLOG/DITL 4003 layout + saved settings. */
    memset(&menu_dlg, 0, sizeof(menu_dlg));
    (void)nov_prefs_load(&prefs, root);
    prefs_ditl_ok = (nov_ditl_load(&prefs_ditl, &store, 4003) == NOV_OK &&
                     prefs_ditl.count > 0);
    keys_ditl_ok = (nov_ditl_load(&keys_ditl, &store, 4002) == NOV_OK &&
                    keys_ditl.count > 0);
    apply_prefs(&prefs, win);
    /* PE FUN_004ab5d0: one external intro track, nonfatal when absent. */
    if (nov_music_open(root, prefs.intro_music) == 0) {
        printf("Music: Nova Music.mp3 found under \"%s\"\n", root);
    } else {
        printf("Music: no intro track (nonfatal)\n");
    }
    /* Governments drive FOF, MaxOdds retreats and g_sim.legal records. */
    nov_govt_table_init(&govts);
    /* Per-system g_sim.legal records seeded from each govt's InitialRec. */
    (void)nov_legal_map_load(&legal_map, &store);
    if (nov_govt_table_load(&govts, &store) == NOV_OK) {
        const nov_govt *g0 = nov_govt_get(&govts, 128);
        nov_legal_init(&g_sim.legal, &legal_map, &govts);
        printf("  govts: %d loaded%s%s; g_sim.legal map %d systems\n",
               govts.count, g0 != NULL ? ", 128=" : "",
               g0 != NULL ? g0->name : "", legal_map.count);
    }
    /*
     * PE CalcAIOdds g_sim.player term scales rating by shïp 128 Strength ×
     * 6400 (DAT_005912a4 + 0xc with no index = class slot 0).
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
    g_tick.hector_on = prefs.hector != 0 || getenv("NOV_HECTOR") != NULL;
    if (g_tick.hector_on) {
        printf("  Captain Hector is on patrol. Pay your shareware fee!\n");
    }
    /* PE MainScreenCompose g_sim.pilot-panel labels (STR# 2002, 1-based). */
    {
        static const int ids[7] = {251, 255, 256, 278, 279, 254, 252};
        int li;
        for (li = 0; li < 7; li++) {
            (void)nov_strl_get_one(&store, 2002, ids[li], menu_pnl_lbl[li],
                                   sizeof(menu_pnl_lbl[li]));
        }
        /* 0x114 "no g_sim.pilot" notice, shown centered when none is loaded.
         */
        if (nov_strl_get_one(&store, 2002, 0x114, menu_pnl_nopilot,
                             sizeof(menu_pnl_nopilot)) != NOV_OK) {
            menu_pnl_nopilot[0] = '\0';
        }
    }
    snprintf(pilot_file, sizeof(pilot_file), "%s", NOV_MENU_SAVE_SLOT);
    menu_pilot_loaded = 0;
    /*
     * The last pilot opens itself (PE 004ca120): the menu comes up with
     * Resume already available rather than making the player find their
     * own save. A .plt import needs the CE reader, so only our own
     * NOVP saves auto-open; the rest is what Open is for.
     */
    {
        char last[64];

        if (newest_pilot_file(root, last, sizeof(last)) &&
            strstr(last, ".npil") != NULL) {
            char path[600];
            nov_save_blob blob;

            snprintf(path, sizeof(path), "%s/Pilots/%s", root, last);
            if (nov_save_read(path, &blob) == NOV_OK) {
                apply_save_blob(&blob, &g_sim, &store);
                nov_legal_init(&g_sim.legal, &legal_map, &govts);
                nov_save_unpack_legal(&blob, &g_sim.legal);
                g_sim.pilot.legal =
                    nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
                nov_traffic_set_player_record(&g_sim.traffic,
                                              g_sim.pilot.combat_rating,
                                              g_sim.pilot.rating_points);
                menu_pilot_loaded = 1;
                menu_sel = NOV_MENU_RESUME;
                snprintf(pilot_file, sizeof(pilot_file), "%s", last);
                printf("  Opened last pilot %s — %s, $%d.\n", last,
                       g_sim.pilot.name[0] ? g_sim.pilot.name : "(unnamed)",
                       g_sim.pilot.credits);
            }
        }
    }
    if (!menu_pilot_loaded) {
        char boot_names[16][64];
        int boot_saves = scan_pilot_files(root, boot_names, 16);

        if (boot_saves > 0) {
            menu_sel = NOV_MENU_OPEN; /* highlight Open when saves exist */
            printf("  %d g_sim.pilot file(s) in Pilots/ — Open available.\n",
                   boot_saves);
        } else {
            menu_sel = NOV_MENU_NEW;
            printf("  No save yet — choose New Pilot.\n");
        }
    }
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
         * main menu, in flight, and while landed — the landed screens are
         * half the UI and were unreachable to a capture until they were
         * included here.
         */
        if (menu_phase == 1 || mode == MODE_SPACE || mode == MODE_LANDED) {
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
         * PE FUN_00497cf0/00497d50: the intro track plays on the main
         * screen and stops when gameplay begins.
         */
        if (mode != audio_mode) {
            if (mode == MODE_MENU) {
                nov_music_main_screen();
            } else {
                nov_music_enter_game();
            }
            audio_mode = mode;
        }
        nov_audio_sdl_pump();

        /*
         * PE reports every 0x78 ticks of its 60 Hz clock, i.e. two seconds,
         * as frames * 60 / elapsed_ticks rounded.
         */
        if (fps_show) {
            Uint32 fnow = SDL_GetTicks();

            fps_frames++;
            if (fnow - fps_since >= 2000u) {
                char fbuf[32];
                /* The PE TRUNCATES the FPS figure, not rounds it. */
                int n = (int)((float)fps_frames * 1000.0f /
                              (float)(fnow - fps_since));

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
        /*
         * Somebody comes over with a job. Five screens do this — the
         * spaceport, bar, trade centre, outfitter and shipyard — each
         * firing MisnOfferOne from its own dialog's null events once
         * the deadline passes (the bar's is at 0047cdb0). Only the
         * mission computer shows a browsable list.
         */
        if (mode == MODE_LANDED && g_sim.landed != NULL) {
            int oloc = -1;

            switch (g_port.screen) {
            case LAND_HUB:
                oloc = NOV_MISN_LOC_SPACEPORT;
                break;
            case LAND_BAR:
                oloc = NOV_MISN_LOC_BAR;
                break;
            case LAND_TRADE:
                oloc = NOV_MISN_LOC_TRADE;
                break;
            case LAND_SHIPYARD:
                oloc = NOV_MISN_LOC_SHIPYARD;
                break;
            case LAND_OUTFIT:
                oloc = NOV_MISN_LOC_OUTFIT;
                break;
            default:
                break;
            }
            if (oloc >= 0 &&
                port_tick_offer(&g_port, oloc, &store, &g_sim)) {
                pui.offer_return = g_port.screen;
                g_port.screen = LAND_OFFER;
                nov_log("A job is offered: %s\n", g_port.offers[0].def.name);
            }
        }

        if (mode == MODE_LANDED && g_sim.landed != NULL &&
            g_sim.landed->spob.cust_snd_id >= 128 && ambient_timer >= 0.0f) {
            char tag[32];

            snprintf(tag, sizeof(tag), "snd-%d",
                     (int)g_sim.landed->spob.cust_snd_id);
            if (ambient_timer == 0.0f) {
                /*
                 * Looped (spöb Flags2 0x0010): PE restarts the sound
                 * whenever FUN_004d6770 reports it has stopped. The sound
                 * layer now tracks how long each cue lasts, taken from the
                 * snd resource, so the same test works here.
                 */
                if (!nov_sound_playing(tag)) {
                    (void)nov_sound_play_for(
                        tag,
                        snd_duration(&store, g_sim.landed->spob.cust_snd_id));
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
        }

        frames_per = g_sim.player.shan.frames_per > 0
                         ? g_sim.player.shan.frames_per
                         : 36;
        frame = (g_sim.player.shan.flags & NOV_SHAN_SKEW_FIX) != 0u
                    ? nov_shan_skew_frame(&g_sim.player.shan,
                                          g_sim.player.body.heading_deg)
                    : nov_body_frame(&g_sim.player.body, frames_per);
        /* Bible shän Flags 0x0001 banking sets / 0x0008 sequence. */
        {
            int set =
                nov_shan_bank_row(&g_sim.player.shan, g_sim.player.body.bank);
            if (set == 0) {
                set = nov_shan_seq_set(&g_sim.player.shan,
                                       (float)SDL_GetTicks() / 1000.0f);
            }
            if (set > 0 &&
                g_sim.player.sprite.frame_count >= (set + 1) * frames_per) {
                frame += set * frames_per;
            }
        }
        if (frame >= g_sim.player.sprite.frame_count) {
            frame %= g_sim.player.sprite.frame_count;
        }

        if (frame != last_frame || tex == NULL) {
            if (tex != NULL) {
                SDL_DestroyTexture(tex);
            }
            tex = frame_texture(ren, &g_sim.player.sprite, frame);
            last_frame = frame;
        }

        nov_status_bar_layout(&sbar, win_w, win_h);
        {
            int view_w = nov_status_view_w(&sbar, win_w);
            g_disp.cam_x = g_sim.player.body.x - (float)view_w * 0.5f;
            g_disp.cam_y = g_sim.player.body.y - (float)win_h * 0.5f;
            /*
             * PE re-seeds the field on every system entry (FUN_0046ebf0)
             * and then, each frame, scrolls by the camera delta and wraps
             * (FUN_0046ee50 / FUN_0042e590).
             */
            /* The map's green ring needs the dominated stellar's system. */
            {
                int di;
                int any_here = 0;

                for (di = 0; di < g_sim.world.stellar_count; di++) {
                    if (g_sim.world.stellars[di].valid &&
                        nov_pilot_spob_dominated(
                            &g_sim.pilot, g_sim.world.stellars[di].spob.id)) {
                        any_here = 1;
                        break;
                    }
                }
                g_dominated_syst = any_here ? g_sim.world.syst.id : -1;
            }
            if (star_syst != g_sim.world.syst.id) {
                star_syst = g_sim.world.syst.id;
                nov_starfield_seed(&g_sim.starfield, view_w, win_h,
                                   g_sim.player.body.x, g_sim.player.body.y,
                                   g_sim.world.syst.murk +
                                       g_sim.pilot.murk_mod,
                                   prefs.parallax, star_rnd);
                star_prev_x = g_sim.player.body.x;
                star_prev_y = g_sim.player.body.y;
            }
            {
                /*
                 * PE GameLoop 00417aa3: the star scroll delta is DOUBLED
                 * (_DAT_005751f8 = 2.0) while DAT_00596d34 is set, which
                 * is the "x2 warp" selector — true during a hyperspace
                 * departure still more than 10 degrees off its vector.
                 *
                 * The PE does MORE than double the streak: it runs a
                 * SECOND whole FrameSimUpdate(0) that frame, so the world
                 * itself advances twice. We only streak the stars, so a
                 * departure covers half the sim time the original does;
                 * recorded here as the gap to close when the frame sim is
                 * safely re-entrant from this loop.
                 */
                float sdx = star_prev_x - g_sim.player.body.x;
                float sdy = star_prev_y - g_sim.player.body.y;

                if (g_sim.hyper_state.active && g_sim.hyper_state.x2) {
                    sdx *= 2.0f;
                    sdy *= 2.0f;
                }
                nov_starfield_scroll(&g_sim.starfield, sdx, sdy);
            }
            star_prev_x = g_sim.player.body.x;
            star_prev_y = g_sim.player.body.y;
            nov_starfield_wrap(&g_sim.starfield, view_w, win_h,
                               g_sim.player.body.x, g_sim.player.body.y,
                               star_rnd);
        }

        nearest = nov_world_nearest(&g_sim.world, g_sim.player.body.x,
                                    g_sim.player.body.y, &near_dist);
        g_sim.land_tgt = NULL;
        land_near = NULL;
        if (mode == MODE_SPACE) {
            land_near = nov_world_approach_target(
                &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
                g_sim.player.body.vx, g_sim.player.body.vy, 0.0f);
            if (g_player_acc.land_dwell >= NOV_LAND_DWELL_S) {
                g_sim.land_tgt = nov_world_land_target(
                    &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
                    g_sim.player.body.vx, g_sim.player.body.vy, 0.0f);
            }
        }

        if (mode == MODE_LANDED && g_sim.landed != NULL) {
            if (g_port.screen == LAND_OUTFIT && g_port.outfit_shop.count > 0) {
                const nov_outf *o =
                    &g_port.outfit_shop.items[g_port.outfit_shop.selected];
                snprintf(
                    title, sizeof(title),
                    "OUTFIT %.60s [%d/%d] %.60s  %d cr  mass %d  owned %d | "
                    "credits %d free %dt | Esc back",
                    g_sim.landed->spob.name, g_port.outfit_shop.selected + 1,
                    g_port.outfit_shop.count, o->name, (int)o->cost,
                    (int)o->mass, nov_pilot_owned(&g_sim.pilot, o->id),
                    g_sim.pilot.credits, g_sim.pilot.free_mass);
            } else if (g_port.screen == LAND_SHIPYARD &&
                       g_port.ship_shop.count > 0) {
                const nov_ship_class *c =
                    &g_port.ship_shop.items[g_port.ship_shop.selected];
                int net = (int)c->cost -
                          nov_port_trade_in_full(&g_sim.player.cls,
                                                 &g_sim.pilot, &store);
                if (net < 0) {
                    net = 0;
                }
                snprintf(title, sizeof(title),
                         "SHIPYARD %.60s [%d/%d] %.60s  net %d cr (list %d) | "
                         "credits %d | Esc back",
                         g_sim.landed->spob.name,
                         g_port.ship_shop.selected + 1, g_port.ship_shop.count,
                         c->name, net, (int)c->cost, g_sim.pilot.credits);
            } else if (g_port.screen == LAND_MISSIONS) {
                if (g_port.offer_count > 0) {
                    const nov_misn *m = &g_port.offers[g_port.offer_sel].def;
                    snprintf(
                        title, sizeof(title),
                        "MISSIONS %.60s [%d/%d] %.60s  pay %d  active %d | "
                        "Enter accept Esc",
                        g_sim.landed->spob.name, g_port.offer_sel + 1,
                        g_port.offer_count, m->name, (int)m->pay_val,
                        g_sim.missions.active_count);
                } else {
                    snprintf(title, sizeof(title),
                             "MISSIONS %.60s — no offers | Esc",
                             g_sim.landed->spob.name);
                }
            } else if (g_port.screen == LAND_BAR) {
                snprintf(title, sizeof(title),
                         "BAR: %.60s — Done/Gamble/Holovid/Hire/Missions/Info "
                         "| credits %d | Esc hub",
                         g_sim.landed->spob.name, g_sim.pilot.credits);
            } else if (g_port.screen == LAND_GAMBLE) {
                snprintf(title, sizeof(title),
                         "GAMBLE — pick a face (stake ≤1000) | credits %d | "
                         "Esc back",
                         g_sim.pilot.credits);
            } else if (g_port.screen == LAND_NEWS) {
                snprintf(title, sizeof(title),
                         "HOLOVID NEWS — click or Esc to close");
            } else if (g_port.screen == LAND_PLAYER) {
                snprintf(title, sizeof(title),
                         "PILOT INFO — click or Esc to close");
            } else if (g_port.screen == LAND_MAPINFO) {
                snprintf(title, sizeof(title),
                         "NAVIGATION — click or Esc to close");
            } else if (g_port.screen == LAND_ESCORTS) {
                snprintf(title, sizeof(title),
                         "ESCORTS (%d/%d) — list/Dismiss/Done | Esc bar",
                         g_sim.escorts.count, NOV_ESCORT_MAX);
            } else {
                snprintf(title, sizeof(title),
                         "PORT %.60s — %s  tech %d | credits %d fuel %d | "
                         "↑↓ Enter | L leave",
                         g_sim.landed->spob.name,
                         g_port.hub_n > 0
                             ? hub_name(g_port.hub_ids[g_port.hub_sel])
                             : "-",
                         (int)g_sim.landed->spob.tech_level,
                         g_sim.pilot.credits, g_sim.vitals.fuel);
            }
        } else if (mode == MODE_MENU) {
            snprintf(title, sizeof(title),
                     "EV Nova — Main Menu  ↑↓ Enter  N/O/Q/E/P/A");
        } else if (mode == MODE_MAP && galaxy.selected >= 0) {
            const nov_galaxy_sys *gs = &galaxy.sys[galaxy.selected];
            int linked =
                nov_galaxy_linked(&galaxy, g_sim.world.syst.id, gs->id);
            snprintf(title, sizeof(title),
                     "GALAXY from %.60s → %s (#%d)%s  fuel %d  "
                     "Tab %s  ↑↓  J jump  Esc",
                     g_sim.world.syst.name, gs->name, (int)gs->id,
                     linked ? " [LINK]" : "",
                     g_sim.vitals.fuel, "links");
        } else {
            snprintf(title, sizeof(title),
                     "%.60s — %.60s  day %d  S %.0f/%.0f A %.0f  F %d  $%d  "
                     "misn %d | %.60s%s  [M map]",
                     g_sim.world.syst.name, g_sim.player.cls.name,
                     g_sim.cal.day + 1, (double)g_sim.vitals.shields,
                     (double)g_sim.vitals.max_shields,
                     (double)g_sim.vitals.armor, g_sim.vitals.fuel,
                     g_sim.pilot.credits, g_sim.missions.active_count,
                     nearest ? nearest->spob.name : "-",
                     g_sim.land_tgt ? " [L]" : "");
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
    if (g_port.tex != NULL) {
        SDL_DestroyTexture(g_port.tex);
    }
    if (g_menu_art.title.tex != NULL) {
        SDL_DestroyTexture(g_menu_art.title.tex);
    }
    if (g_menu_art.splash.tex != NULL) {
        SDL_DestroyTexture(g_menu_art.splash.tex);
    }
    nov_draw_texcache_clear();
    {
        int bi, fr;
        for (bi = 0; bi < (int)(sizeof(g_menu_art.btn_sp) /
                                sizeof(g_menu_art.btn_sp[0]));
             bi++) {
            for (fr = 0; fr < 2; fr++) {
                if (g_menu_art.btn_tex[bi][fr] != NULL) {
                    SDL_DestroyTexture(g_menu_art.btn_tex[bi][fr]);
                }
            }
            nov_sprite_free(&g_menu_art.btn_sp[bi]);
        }
    }
    if (ren != NULL) {
        SDL_DestroyRenderer(ren);
    }
    if (win != NULL) {
        SDL_DestroyWindow(win);
    }
    nov_audio_sdl_shutdown();
    nov_sound_shutdown();
    SDL_Quit();
    nov_traffic_free(&g_sim.traffic);
    nov_combat_free(&g_sim.combat);
    game_ship_clear(&g_sim.player);
    nov_world_clear(&g_sim.world);
    nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
    nov_store_free(&store);
    return rc;
}
