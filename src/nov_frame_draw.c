/*
 * novengine draw frames: menu, map and g_sim.world, plus the main-menu modal
 * results. main() keeps the dispatch — tick, then exactly one of these,
 * then present. The simulation step lives in nov_frame_sim.c. App layer
 * only.
 */
/*
 * novengine per-mode frames: the simulation tick and the draw pass for
 * each mode, carved out of main()'s loop. main() keeps the dispatch:
 * tick, then exactly one of menu/map/g_sim.world frame, then present. App
 * layer only.
 */
#include "nov_app.h"
#include "nov_app_state.h"

#include "nov_font.h"
#include "nov_bits.h"
#include "nov_board.h"
#include "nov_desc.h"
#include "nov_dominate.h"
#include "nov_dude.h"
#include "nov_hail.h"
#include "nov_intf.h"
#include "nov_jam.h"
#include "nov_interf.h"
#include "nov_ion.h"
#include "nov_pers.h"
#include "nov_plt.h"
#include "nov_trade.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/*
 * Commit main-menu modal results — each 00486ed0 branch acts once its
 * dialog returns.
 *
 * PE: FUN_00488650 has ONE exit — item 1 saves and closes — and every
 * checkbox mutates its global on click, so there is no Cancel and no
 * discard path. Our Cancel reloads from disk, undoing changes the
 * original keeps; recorded as a divergence. The button/hotkey dispatch
 * that opens the dialogs is menu_keydown in nov_events.c.
 */
void menu_commit_dialogs(void)
{
if (mode == MODE_MENU && menu_overlay != MENU_OVL_NONE &&
    menu_dlg_action != NOV_DLG_ACT_NONE) {
    int act = menu_dlg_action;
    int ovl = menu_overlay;
    menu_dlg_action = NOV_DLG_ACT_NONE;
    (void)nov_sound_play("snd-601");

    if (ovl == MENU_OVL_PREFS && act == NOV_DLG_ACT_KEYS) {
        /* "Key Settings" swaps the prefs dialog for DITL 4002. */
        keys_backup = prefs.keys;
        keys_armed = -1;
        build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                          keys_ditl_ok, keys_armed);
        menu_overlay = MENU_OVL_KEYS;
    } else if (ovl == MENU_OVL_KEYS) { /* Key Settings */
        if (act == NOV_DLG_ACT_KEYS) {
            /* "Set Default" restores the built-in bindings. */
            nov_keys_defaults(&prefs.keys);
            keys_armed = -1;
            build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                              keys_ditl_ok, keys_armed);
        } else {
            if (act == NOV_DLG_ACT_OK) {
                /*
                 * PE 0048b280: OK sweeps the rows for a duplicated key
                 * and refuses to close on the first one, selecting that
                 * row and beeping instead of saving a map where two
                 * actions share a key.
                 */
                nov_key_action bad = nov_keys_first_conflict(&prefs.keys);

                if (bad != NOV_KEY_COUNT) {
                    keys_armed = (int)bad;
                    build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                                      keys_ditl_ok, keys_armed);
                    (void)nov_sound_play("snd-602");
                    printf("Key settings: %s is bound twice.\n",
                           nov_keys_action_name(bad));
                    return;
                }
                (void)nov_prefs_save(&prefs, root);
                printf("Key settings saved.\n");
            } else {
                prefs.keys = keys_backup;
                printf("Key settings cancelled.\n");
            }
            keys_armed = -1;
            build_prefs_dialog(&menu_dlg, &prefs, &prefs_ditl,
                               prefs_ditl_ok, &store);
            menu_overlay = MENU_OVL_PREFS;
        }
    } else if (ovl == MENU_OVL_PREFS) { /* Preferences */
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
        menu_overlay = MENU_OVL_NONE;
        SDL_StopTextInput();
    } else if (ovl == MENU_OVL_ABOUT) { /* About */
        menu_overlay = MENU_OVL_NONE;
    } else if (ovl == MENU_OVL_NEW_PILOT) { /* New g_sim.pilot */
        if (act == NOV_DLG_ACT_OK) {
            nov_char start_char;
            nov_pilot_init(&g_sim.pilot, &g_sim.player.cls, 0);
            snprintf(g_sim.pilot.name, sizeof(g_sim.pilot.name), "%s",
                     newp_name[0] != '\0' ? newp_name : "Captain");
            snprintf(g_sim.pilot.ship_name, sizeof(g_sim.pilot.ship_name),
                     "%s", newp_ship[0] != '\0' ? newp_ship : "Starbird");
            g_sim.pilot.gender = newp_gender != 0;
            g_sim.pilot.strict = newp_strict != 0;
            nov_misn_log_init(&g_sim.missions);
            nov_escort_init(&g_sim.escorts);
            nov_calendar_init(&g_sim.cal);
            /*
             * A new pilot starts with a blank map, no ränks and no
             * running crön events (PE resets its globals on this path,
             * 00489d70). Left over from the previous pilot, all three
             * were now being written into the fresh file.
             */
            {
                int gi;

                for (gi = 0; gi < galaxy.count; gi++) {
                    galaxy.sys[gi].visited = 0;
                }
                memset(ranks.active, 0, sizeof(ranks.active));
                for (gi = 0; gi < NOV_CRON_MAX; gi++) {
                    crons.st[gi].phase = NOV_CRON_IDLE;
                    crons.st[gi].days_left = 0;
                }
            }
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
             * a specific ship without hunting for a g_sim.pilot that
             * flies one.
             */
            if (ship_override >= 128) {
                start_char.ship_index =
                    (nov_i16)(ship_override - 128);
                printf("Starting ship overridden to %d.\n",
                       (int)ship_override);
            }
            apply_char_start(&start_char, &store, &g_sim.pilot, &g_sim.player,
                             &g_sim.world, &g_sim.hyper, &g_sim.cal,
                             &g_sim.legal, &legal_map, &govts);
            /* Home is on the map from day one. */
            nov_galaxy_visit(&galaxy, g_sim.world.syst.id);
            nov_pilot_seed_stock(&g_sim.pilot, &store, &g_sim.player.cls);
            (void)nov_port_rebuild_ship(&g_sim.player.cls, &store,
                                        g_sim.player.id, &g_sim.pilot);
            nov_combat_free(&g_sim.combat);
            nov_combat_init(&g_sim.combat);
            (void)nov_combat_load_ship(&g_sim.combat, &store,
                                       &g_sim.player.cls);
            nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
            /* PE phase 0: the OnStart bit string runs last. */
            if (start_char.on_start[0] != '\0') {
                (void)nov_bits_apply(&g_sim.pilot.bits, start_char.on_start);
            }
            menu_pilot_loaded = 1;
            menu_sel = NOV_MENU_RESUME;
            /*
             * PE NewPilot writes the g_sim.pilot file right away (name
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
                build_save_blob(&blob, &g_sim.pilot, &g_sim.player,
                                &g_sim.vitals, &g_sim.cal, g_sim.world.syst.id,
                                &g_sim.escorts, &g_sim.legal, &g_sim.missions);
                if (nov_save_write(path, &blob) == NOV_OK) {
                    printf("Pilot file created: %s\n", path);
                } else {
                    printf("Pilot file save FAILED: %s\n", path);
                }
            }
            {
                char datebuf[96];
                nov_calendar_format(&g_sim.cal, &store, datebuf,
                                    sizeof(datebuf));
                printf("New g_sim.pilot %s aboard %s (%s%s) — $%d, %s, "
                       "%s in %s. Enter Ship (E) to fly.\n",
                       g_sim.pilot.name, g_sim.pilot.ship_name,
                       g_sim.pilot.gender ? "male" : "female",
                       g_sim.pilot.strict ? ", strict" : "",
                       g_sim.pilot.credits, g_sim.player.cls.name, datebuf,
                       g_sim.world.syst.name);
            }
        } else {
            printf("New g_sim.pilot cancelled.\n");
        }
        menu_overlay = MENU_OVL_NONE;
        SDL_StopTextInput();
    } else if (ovl == MENU_OVL_OPEN_PILOT) { /* Open g_sim.pilot */
        if (act == NOV_DLG_ACT_OK && open_count > 0 &&
            open_sel >= 0 && open_sel < open_count &&
            strstr(open_names[open_sel], ".plt") != NULL) {
            /* CE .plt import (PilotFileRead 004cb260 port). */
            char path[600];
            static nov_plt plt;
            snprintf(path, sizeof(path), "%s/Pilots/%s", root,
                     open_names[open_sel]);
            if (nov_plt_load(&plt, path) == NOV_OK &&
                game_ship_load(&g_sim.player, &store,
                               (nov_i16)(128 + plt.ship_class)) ==
                    NOV_OK) {
                int oi;
                nov_pilot_init(&g_sim.pilot, &g_sim.player.cls, plt.credits);
                g_sim.pilot.credits = plt.credits;
                for (oi = 0; oi < 6; oi++) {
                    g_sim.pilot.cargo[oi] = plt.cargo[oi];
                }
                for (oi = 0; oi < 0x200; oi++) {
                    if (plt.outfits[oi] > 0) {
                        (void)nov_pilot_add_outf(
                            &g_sim.pilot, (nov_i16)(128 + oi),
                            plt.outfits[oi], 0);
                    }
                }
                g_sim.pilot.bits = plt.bits;
                /* 004cc1ab writes this to the rating accumulator. */
                g_sim.pilot.rating_points = plt.rating;
                {
                    int vi;
                    for (vi = 0; vi < 0x800; vi++) {
                        if (plt.visited[vi] != 0) {
                            nov_pilot_spob_mark_visited(
                                &g_sim.pilot, (nov_i16)(128 + vi));
                        }
                    }
                }
                {
                    nov_ship_class rebuilt;
                    if (nov_port_rebuild_ship(&rebuilt, &store,
                                              g_sim.player.id,
                                              &g_sim.pilot) == NOV_OK) {
                        g_sim.player.cls = rebuilt;
                    }
                }
                nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
                nov_misn_log_init(&g_sim.missions);
                /*
                 * Import the active missions the .plt carried (#46). Each
                 * def is re-parsed from the store and re-accepted, so the
                 * mission is present and progressable rather than silently
                 * dropped. Its destinations re-roll (the per-instance
                 * runtime state in the 0x8e6 image is not yet mapped), so
                 * a scripted mid-leg mission may point somewhere new; the
                 * campaign no longer vanishes on import, which was the
                 * reported failure.
                 */
                {
                    nov_type mt;
                    int mi;

                    (void)nov_type_parse("misn", &mt);
                    for (mi = 0; mi < plt.misn_count; mi++) {
                        const nov_res_ref *mr =
                            nov_store_find(&store, &mt, plt.misn_id[mi]);
                        const nov_u8 *mb;
                        nov_u32 ml = 0;
                        nov_misn mdef;

                        if (mr == NULL ||
                            (mb = nov_store_data(&store, mr, &ml)) == NULL ||
                            nov_misn_parse(&mdef, plt.misn_id[mi], mr->name,
                                           mb, (size_t)ml) != NOV_OK) {
                            continue;
                        }
                        (void)nov_misn_accept(
                            &g_sim.missions, &mdef, &g_sim.pilot,
                            &(nov_misn_world){.store = &store,
                                              .spob_id = (nov_i16)128,
                                              .syst_id = (nov_i16)128,
                                              .cal = NULL});
                    }
                }
                nov_escort_init(&g_sim.escorts);
                /*
                 * The imported pilot carries its own date. Calling
                 * nov_calendar_init alone left the engine's no-chär
                 * fallback of 1 January 2250 on screen; the prefix and
                 * suffix still come from the scenario's chär, since the
                 * pilot record does not carry them.
                 */
                {
                    nov_char dc;

                    nov_calendar_init(&g_sim.cal);
                    if (nov_char_default(&dc, &store) == NOV_OK) {
                        nov_calendar_set_start(&g_sim.cal, dc.start_day,
                                               dc.start_month, dc.start_year,
                                               dc.date_prefix, dc.date_suffix);
                    }
                    if (plt.year > 0 && plt.month >= 1 && plt.month <= 12 &&
                        plt.day >= 1) {
                        nov_calendar_set_start(&g_sim.cal, plt.day, plt.month,
                                               plt.year, g_sim.cal.prefix,
                                               g_sim.cal.suffix);
                    }
                }
                nov_legal_init(&g_sim.legal, &legal_map, &govts);
                place_at_first_stellar(&g_sim.player, &g_sim.world);
                menu_pilot_loaded = 1;
                menu_sel = NOV_MENU_RESUME;
                snprintf(pilot_file, sizeof(pilot_file), "%s",
                         open_names[open_sel]);
                printf("Imported CE g_sim.pilot %s — ship %d, $%d, "
                       "%d outfit stacks. Enter Ship (E).\n",
                       open_names[open_sel], (int)g_sim.player.id,
                       g_sim.pilot.credits, g_sim.pilot.inv_count);
            } else {
                printf("CE g_sim.pilot import failed: %s\n", path);
            }
            menu_overlay = MENU_OVL_NONE;
        } else if (act == NOV_DLG_ACT_OK && open_count > 0 &&
            open_sel >= 0 && open_sel < open_count) {
            char path[600];
            nov_save_blob blob;
            snprintf(path, sizeof(path), "%s/Pilots/%s", root,
                     open_names[open_sel]);
            if (nov_save_read(path, &blob) == NOV_OK) {
                /* Legal, map, ränks and cröns all restore inside. */
                apply_save_blob(&blob, &g_sim, &store);
                /* Carry the g_sim.pilot's record into the pool it will fly in.
                 */
                nov_traffic_set_player_record(&g_sim.traffic,
                                              g_sim.pilot.combat_rating,
                                              g_sim.pilot.rating_points);
                menu_pilot_loaded = 1;
                menu_sel = NOV_MENU_RESUME;
                /* F5/F9 keep saving to the opened file (PE). */
                snprintf(pilot_file, sizeof(pilot_file), "%s",
                         open_names[open_sel]);
                printf("Opened %s — %s $%d day %d. Enter Ship (E).\n",
                       open_names[open_sel],
                       g_sim.pilot.name[0] ? g_sim.pilot.name : "(unnamed)",
                       g_sim.pilot.credits, g_sim.cal.day + 1);
            } else {
                printf("Open pilot: failed to read %s\n", path);
            }
        } else if (act == NOV_DLG_ACT_OK) {
            printf("Open pilot: no file selected.\n");
        }
        menu_overlay = MENU_OVL_NONE;
    } else if (ovl == MENU_OVL_CONFIRM) { /* Confirm (ALRT STR# 140) */
        menu_overlay = MENU_OVL_NONE;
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
            menu_overlay = MENU_OVL_NEW_PILOT;
            SDL_StartTextInput();
        } else if (act == NOV_DLG_ACT_OK && confirm_kind == 2) {
            running = 0;
        }
        confirm_kind = 0;
    }
}
}

/*
 * MODE_MENU frame: splash PICT 131 until it times out, then the title
 * art, the logo flicker and slide-in, the rollover panel, the six
 * buttons, the pilot status panel and any modal over it, then present.
 *
 * PE: FUN_00486880 [MainScreenLoop] — close, one iteration of PE's modal
 * main-screen loop (anim tick 0048bfb0 + compose 004873b0); ours returns
 * to the outer frame instead of spinning, and has no idle throttle.
 */
void menu_frame(int win_w, int win_h)
{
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
    if (menu_phase == 0 && g_menu_art.splash.tex != NULL) {
        /*
         * PE SplashDraw 004aaf60: PICT 131 centered UNSCALED on
         * black. Downscale uniformly only if the window is smaller.
         */
        SDL_Rect dst;
        float sc = 1.0f;
        if (g_menu_art.splash.w > win_w || g_menu_art.splash.h > win_h) {
        float sx = (float)win_w /
                   (float)(g_menu_art.splash.w > 0 ? g_menu_art.splash.w : 1);
        float sy = (float)win_h /
                   (float)(g_menu_art.splash.h > 0 ? g_menu_art.splash.h : 1);
        sc = sx < sy ? sx : sy;
        }
        dst.w = (int)((float)g_menu_art.splash.w * sc + 0.5f);
        dst.h = (int)((float)g_menu_art.splash.h * sc + 0.5f);
        dst.x = (win_w - dst.w) / 2;
        dst.y = (win_h - dst.h) / 2;
        SDL_RenderCopy(ren, g_menu_art.splash.tex, NULL, &dst);
        /* PE draws nothing over the splash art. */
        present_frame(ren, win_w, win_h, &running);
        return;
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
    if (g_menu_art.title.tex != NULL && g_menu_art.title.w > 0 &&
        g_menu_art.title.h > 0) {
        SDL_Rect dst;
        dst.x = (int)(menu_xf.ox + 0.5f);
        dst.y = (int)(menu_xf.oy + 0.5f);
        dst.w = (int)(1024.0f * menu_xf.scale + 0.5f);
        dst.h = (int)(768.0f * menu_xf.scale + 0.5f);
        SDL_RenderCopy(ren, g_menu_art.title.tex, NULL, &dst);
    }
    /* Logo spïn 606: random-flicker frame (MainScreenDrawAnims). */
    if (g_menu_art.logo.n > 0) {
        int lf = nov_menu_anim_logo_frame(&menu_anim);
        SDL_Texture *ltx = (lf >= 0 && lf < g_menu_art.logo.n)
                               ? g_menu_art.logo.tex[lf]
                               : NULL;
        if (ltx != NULL) {
            SDL_Rect dst;
            nov_menu_xform_apply(&menu_xf,
                                 menu_colr.loaded ? menu_colr.logo_x
                                                  : 191,
                                 menu_colr.loaded ? menu_colr.logo_y
                                                  : 162,
                                 &dst.x, &dst.y);
            dst.w = (int)((float)g_menu_art.logo.cw * menu_xf.scale + 0.5f);
            dst.h = (int)((float)g_menu_art.logo.ch * menu_xf.scale + 0.5f);
            SDL_SetTextureBlendMode(ltx, SDL_BLENDMODE_BLEND);
            SDL_RenderCopy(ren, ltx, NULL, &dst);
        }
    }
    /* Slides spïn 608–610 while animating (MainScreenDrawAnims). */
    for (si = 0; si < 3; si++) {
        int sf = nov_menu_anim_slide_draw_frame(&menu_anim, si);
        if (sf < 0 || sf >= g_menu_art.slide[si].n) {
            continue;
        }
        if (g_menu_art.slide[si].tex[sf] == NULL) {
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
            dst.w = (int)((float)g_menu_art.slide[si].cw * menu_xf.scale +
                          0.5f);
            dst.h = (int)((float)g_menu_art.slide[si].ch * menu_xf.scale +
                          0.5f);
            SDL_SetTextureBlendMode(g_menu_art.slide[si].tex[sf],
                                    SDL_BLENDMODE_BLEND);
            SDL_RenderCopy(ren, g_menu_art.slide[si].tex[sf], NULL, &dst);
        }
    }
    /* Button rects from cölr via the shared transform. */
    if (menu_colr.loaded) {
        for (yi = 0; yi < 6; yi++) {
            nov_menu_xform_apply(&menu_xf, menu_colr.btn_x[yi],
                                 menu_colr.btn_y[yi], &menu_btns[yi].x,
                                 &menu_btns[yi].y);
            menu_btns[yi].w = (int)((float)(g_menu_art.btn_sizes[yi][0] > 0
                                                ? g_menu_art.btn_sizes[yi][0]
                                                : 100) *
                                        menu_xf.scale +
                                    0.5f);
            menu_btns[yi].h = (int)((float)(g_menu_art.btn_sizes[yi][1] > 0
                                                ? g_menu_art.btn_sizes[yi][1]
                                                : 60) *
                                        menu_xf.scale +
                                    0.5f);
        }
    } else {
        nov_menu_layout_buttons6(win_w, win_h, NULL,
                                 g_menu_art.btn_loaded
                                     ? (const int(*)[2])g_menu_art.btn_sizes
                                     : NULL,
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
        int over = menu_hit_mask6(mx0, my0, menu_btns, g_menu_art.btn_sp);
        if (menu_pressed >= 0 &&
            (mstate & SDL_BUTTON(SDL_BUTTON_LEFT)) == 0) {
            menu_pressed = -1; /* release g_sim.landed outside window */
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
            if (g_menu_art.btn_tex[yi][0] != NULL) {
                SDL_Texture *tx = g_menu_art.btn_tex[yi][fr];
                if (tx == NULL) {
                    tx = g_menu_art.btn_tex[yi][0];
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
        if (g_menu_art.roll.n > 0 && menu_anim.slide_done &&
            menu_overlay == MENU_OVL_NONE) {
            int neutral = g_menu_art.roll.n - 1;
            /*
             * PE: no mouse hit → neutral glyph frame. Arrow-key
             * navigation (engine aid; PE has hotkeys only) shows the
             * selected button's icon until the mouse moves again.
             */
            int target = over >= 0 ? over
                         : menu_kb_nav ? menu_sel
                                       : -1;
            nov_menu_hover_tick(&menu_hover, menu_now, target, neutral,
                                menu_anim.slide_done);
            if (menu_hover.level > 0 && menu_hover.cur >= 0 &&
                menu_hover.cur < g_menu_art.roll.n &&
                g_menu_art.roll.tex[menu_hover.cur] != NULL) {
                SDL_Rect dst;
                SDL_Texture *rtx = g_menu_art.roll.tex[menu_hover.cur];
                nov_menu_xform_apply(&menu_xf,
                                     menu_colr.loaded
                                         ? menu_colr.logo2_x
                                         : 444,
                                     menu_colr.loaded
                                         ? menu_colr.logo2_y
                                         : 335,
                                     &dst.x, &dst.y);
                dst.w = (int)((float)g_menu_art.roll.cw * menu_xf.scale +
                              0.5f);
                dst.h = (int)((float)g_menu_art.roll.ch * menu_xf.scale +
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
     * PE MainScreenCompose g_sim.pilot panel (g_sim.pilot loaded): STR# 2002
     * labels at art (cx−190/cx+120), values at (cx−185/cx+125),
     * rows y = cy+250…cy+346. Values limited to engine state
     * (g_sim.pilot name / subtitle / thumbnail are residuals).
     */
    if (menu_pilot_loaded && menu_anim.slide_done) {
        char valbuf[64];
        int px;
        int py;
        /*
         * Pilot-panel ship image: the target-display picture, PICT
         * 3000 + id − 128, which is what the PE draws here and what the
         * shipyard (FUN_004903c0) and outfitter (FUN_0048ea70) show.
         *
         * This used to draw the flight sprite instead, on the grounds
         * that the target picture was "a schematic with the ship off to
         * one side" and read as a squashed sliver. That description was
         * of a decode bug rather than of the art: packType 4 stores the
         * row as colour planes and we were reading it as pixels, so the
         * image came out as noise bunched into the left of the canvas.
         * Decoded properly the ship is a red three-quarter view filling
         * most of its 128x64 frame, which is exactly what belongs here.
         */
        {
            static SDL_Texture *ship_tex;
            static nov_i16 ship_tex_id = -1;
            SDL_Texture *stex = NULL;

            if (g_sim.player.id >= 128) {
                if (ship_tex_id != g_sim.player.id) {
                    if (ship_tex != NULL) {
                        SDL_DestroyTexture(ship_tex);
                        ship_tex = NULL;
                    }
                    (void)load_landscape_tex(
                        ren, &store,
                        (nov_i16)(3000 + g_sim.player.id - 128), &ship_tex);
                    ship_tex_id = g_sim.player.id;
                }
                stex = ship_tex;
            }
            {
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
                    lt[0] = g_sim.pilot.name;
                    lt[1] = g_sim.pilot.ship_name;
                    lt[2] = g_sim.player.cls.name;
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
                    {
                        int iw = 0;
                        int ih = 0;

                        SDL_QueryTexture(stex, NULL, NULL, &iw, &ih);
                        dst.w = (int)((float)iw * menu_xf.scale + 0.5f);
                        dst.h = (int)((float)ih * menu_xf.scale + 0.5f);
                    }
                    dst.x = tx - dst.w / 2;
                    dst.y = ty - dst.h / 2;
                    /*
                     * The art marks transparency with black rather than
                     * with alpha, so it has to be added to the panel
                     * rather than laid over it — otherwise the ship
                     * arrives inside a black rectangle. Adding also suits
                     * what it is: a lit readout glowing on the console.
                     */
                    SDL_SetTextureBlendMode(stex, SDL_BLENDMODE_ADD);
                    SDL_RenderCopy(ren, stex, NULL, &dst);
                }
            }
        }
        /*
         * The panel is a red readout, not white text: cölr carries a
         * bright colour for the values and a dimmer one for the labels
         * above them, and the shipped scenario sets those to full and half
         * red. Falling back to the same pair keeps the look if a plug-in
         * ships a cölr too short to hold them.
         */
        {
            nov_u32 bright = menu_colr.loaded && menu_colr.text_bright != 0u
                                 ? menu_colr.text_bright
                                 : 0x00ff0000u;
            nov_u32 dim = menu_colr.loaded && menu_colr.text_dim != 0u
                              ? menu_colr.text_dim
                              : 0x00800000u;
#define MENU_COL(c)                                                          \
    SDL_SetRenderDrawColor(ren, (Uint8)(((c) >> 16) & 0xffu),                \
                           (Uint8)(((c) >> 8) & 0xffu), (Uint8)((c) & 0xffu),\
                           255)
#define MENU_PNL(axc, ayc, s)                                                \
    do {                                                                     \
        nov_menu_xform_apply(&menu_xf, (axc), (ayc), &px, &py);              \
        nov_font_draw(ren, px, py, (s), 1);                                  \
    } while (0)
#define MENU_LBL(axc, ayc, s)                                                \
    do {                                                                     \
        MENU_COL(dim);                                                       \
        MENU_PNL((axc), (ayc), (s));                                         \
    } while (0)
#define MENU_VAL(axc, ayc, s)                                                \
    do {                                                                     \
        MENU_COL(bright);                                                    \
        MENU_PNL((axc), (ayc), (s));                                         \
    } while (0)
            MENU_LBL(322, 634, menu_pnl_lbl[0]); /* 251 pilot label */
            MENU_VAL(327, 646, g_sim.pilot.name[0] != '\0' ? g_sim.pilot.name
                                                           : "(unnamed)");
            MENU_LBL(322, 670, menu_pnl_lbl[1]); /* 255 ship label */
            MENU_VAL(327, 682,
                     g_sim.pilot.ship_name[0] != '\0' ? g_sim.pilot.ship_name
                                                      : g_sim.player.cls.name);
            MENU_LBL(322, 706, menu_pnl_lbl[2]); /* 256 class label */
            MENU_VAL(327, 718, g_sim.player.cls.name);
            MENU_LBL(632, 634, menu_pnl_lbl[3]); /* 278 system label */
            MENU_LBL(637, 646, menu_pnl_lbl[4]); /* 279 (2nd line) */
            /*
             * The label reads "Legal status in current system", so the
             * value is the status WORD for the record here — STR# 134
             * indexed by the same eighteen-rung ladder the map panel
             * uses. It used to print the system's name, which is what
             * the label is about rather than what it asks for.
             */
            {
                int rec = nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
                int idx = nov_legal_status_index(
                    rec, 0, nov_pilot_dominates_any(&g_sim.pilot), 0, 0);

                valbuf[0] = '\0';
                if (nov_strl_get_one(&store, 134, idx + 1, valbuf,
                                     sizeof(valbuf)) != NOV_OK ||
                    valbuf[0] == '\0') {
                    snprintf(valbuf, sizeof(valbuf), "%d", rec);
                }
            }
            MENU_VAL(637, 658, valbuf);
            MENU_LBL(632, 682, menu_pnl_lbl[5]); /* 254 rating label */
            /*
             * And the rating is a word too — STR# 138 "Combat Ratings",
             * eleven entries, indexed by the thresholds in
             * nov_pilot_rating_index and fed by RATING POINTS rather
             * than the kill count.
             */
            {
                int idx = nov_pilot_rating_index(g_sim.pilot.rating_points);

                valbuf[0] = '\0';
                if (nov_strl_get_one(&store, 138, idx + 1, valbuf,
                                     sizeof(valbuf)) != NOV_OK ||
                    valbuf[0] == '\0') {
                    snprintf(valbuf, sizeof(valbuf), "%d",
                             g_sim.pilot.rating_points);
                }
            }
            MENU_VAL(637, 694, valbuf);
            MENU_LBL(632, 718, menu_pnl_lbl[6]); /* 252 date label */
            (void)nov_calendar_format(&g_sim.cal, &store, valbuf,
                                      sizeof(valbuf));
            MENU_VAL(637, 730, valbuf);
#undef MENU_VAL
#undef MENU_LBL
#undef MENU_PNL
#undef MENU_COL
        }
    } else if (!menu_pilot_loaded && menu_anim.slide_done &&
               menu_pnl_nopilot[0] != '\0' && g_menu_art.title.tex != NULL) {
        /*
         * PE MainScreenCompose, no pilot: STR# 2002 idx 0x114 in a
         * centered box at (cx±150, cy+310) — art (512, 694).
         */
        int px;
        int py;
        nov_menu_xform_apply(&menu_xf, 512, 694, &px, &py);
        SDL_SetRenderDrawColor(ren, 190, 200, 220, 255);
        nov_font_draw(ren, px - nov_font_text_w(menu_pnl_nopilot, 1) / 2, py,
                      menu_pnl_nopilot, 1);
    }
    if (menu_overlay != MENU_OVL_NONE) {
        int ox;
        int oy;
        int mx0;
        int my0;
        int hov;
        SDL_GetMouseState(&mx0, &my0);
        dialog_origin(&menu_dlg, win_w, win_h, &ox, &oy);
        hov = nov_dialog_hit(&menu_dlg, mx0 - ox, my0 - oy);
        draw_dialog(ren, &menu_dlg, win_w, win_h, hov,
                    menu_overlay == MENU_OVL_OPEN_PILOT
                        ? (const char(*)[64])open_names
                        : NULL,
                    menu_overlay == MENU_OVL_OPEN_PILOT ? open_count : 0);
    } else if (g_menu_art.title.tex == NULL) {
        /* Text-fallback menu only — PE draws no hint bar. */
        SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
        nov_font_draw(ren, 40, win_h - 36,
                      "N/O/Q/E/P/A  |  Enter  |  click buttons", 1);
    }
    present_frame(ren, win_w, win_h, &running);
    
}

/*
 * The bottom-left message line, in flight and on the map (white 12pt).
 *
 * PE: none for the draw. FUN_0042f1b0 is the COUNTDOWN-and-erase — it
 * has no text drawing in it at all, the message being painted once when
 * posted. Our countdown lives in space_tick and the draw is here; the
 * old note had the two exactly inverted.
 */
static void draw_message_line(int win_h)
{
    if (g_msg_time <= 0.0f || g_msg_text[0] == '\0') {
        return;
    }
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    nov_font_draw(ren, 8, win_h - NOV_FONT_CELL_H * 2 - 4, g_msg_text, 2);
}

/*
 * Resolve the selected target into what the status bar's target display
 * shows (PE FUN_0045f530 fields; docs/re/keys.md). Owns a one-slot cache
 * of the target picture texture, PICT 3000 + id − 128, keyed by ship id.
 *
 * PE: FUN_0045f530 — subset, the name chain, shields/armour, the corner
 * label and the picture; PE's first name step reads a mission ship's own
 * name out of the mïsn runtime record, which we do not carry.
 */
static void resolve_status_target(nov_status_target *tg)
{
    static SDL_Texture *pict_tex;
    static nov_i16 pict_tex_id = -1;
    int ti = nov_target_current();
    const nov_npc *n;

    memset(tg, 0, sizeof(*tg));
    if (ti < 0) {
        return;
    }
    n = &g_sim.traffic.npcs[ti];
    tg->valid = 1;
    tg->name = n->name;
    /*
     * PE 0045f530's subtitle chain: the mission ship's ShipSubtitle
     * first, then the përs or hull subtitle. The name chain above it is
     * the same shape — a mission ship carries its ShipNameID string in
     * `name` from the moment it spawns, so the story ship reads as
     * itself rather than as its hull.
     */
    tg->subtitle =
        n->subtitle[0] != '\0' ? n->subtitle : n->cls.subtitle;
    /*
     * Cached by id — the panel redraws every frame and this would
     * otherwise re-read the resource each time.
     */
    if (n->pers_id >= 128) {
        static nov_pers pers_cache;
        static nov_i16 pers_cache_id = -1;

        if (pers_cache_id != n->pers_id) {
            if (nov_pers_load(&pers_cache, &store, n->pers_id) == NOV_OK) {
                pers_cache_id = n->pers_id;
            } else {
                pers_cache.name[0] = '\0';
                pers_cache_id = n->pers_id;
            }
        }
        if (pers_cache.name[0] != '\0') {
            tg->name = pers_cache.name;
        }
    }
    tg->shields = n->shields;
    tg->max_shields = n->max_shields;
    tg->armor = n->armor;
    tg->max_armor = n->max_armor;
    tg->disabled = n->disabled;
    tg->hector = n->is_hector;
    tg->hide_status = (n->cls.flags & NOV_SHIP_FLAG_HIDE_STATUS) != 0;
    tg->armor_disp = (n->cls.flags & NOV_SHIP_FLAG_ARMOR_DISP) != 0;
    if (n->gov >= 128) {
        const nov_govt *g = nov_govt_get(&govts, n->gov);

        tg->corner = g != NULL ? g->name : NULL;
    } else if (n->role == 1) {
        tg->corner = n->parent >= 0 ? "Fighter" : "Escort";
    }
    if (n->ship_id >= 128) {
        if (pict_tex_id != n->ship_id) {
            (void)load_landscape_tex(ren, &store,
                                     (nov_i16)(3000 + n->ship_id - 128),
                                     &pict_tex);
            pict_tex_id = n->ship_id;
        }
        if (pict_tex != NULL) {
            int w = 0;
            int h = 0;

            SDL_QueryTexture(pict_tex, NULL, NULL, &w, &h);
            tg->pict = pict_tex;
            tg->pict_w = w;
            tg->pict_h = h;
        }
    }
}

/*
 * MODE_MAP frame: the galaxy chart plus status bar, present.
 *
 * PE: FUN_004a3aa0 [MapDialog] — subset, one frame of PE's modal chart.
 * The chart body is draw_galaxy_full, the Find box is nov_dialog, and the
 * input half lives in nov_events.c.
 */
void map_frame(int win_w, int win_h,
               const nov_stellar *nearest,
               const nov_stellar *land_near)
{
    int view_w = nov_status_view_w(&sbar, win_w);

    (void)nearest;
    (void)land_near;
    draw_galaxy_full(ren, view_w, win_h, &galaxy, &nebulae,
                     g_sim.world.syst.id, &map, &g_sim.world.syst, &pui,
                     &g_sim.legal, map_dominated_syst, &govts,
                     &g_sim.missions, &store, &g_sim.cal);
    if (map_find_open) {
        draw_dialog(ren, &map_find_dlg, win_w, win_h, -1, NULL, 0);
    }
    if (g_port.capture_ask) {
        draw_dialog(ren, &trade_qty_dlg, win_w, win_h, -1, NULL, 0);
    }
    draw_message_line(win_h);
    {
        nov_status_target tg;

        resolve_status_target(&tg);
        nov_status_draw(
            ren, &sbar, win_w, win_h, &g_sim.world, &g_sim.traffic,
            &g_sim.vitals, &g_sim.combat, &g_sim.pilot,
            g_sim.player.cls.name, &tg, g_sim.player.body.x,
            g_sim.player.body.y,
            /*
             * A selected stellar owns the nav readout (PE nav mode 2);
             * otherwise it shows the hyperspace destination, as before.
             */
            nov_stellar_target() != NULL ? NOV_NAV_STELLAR : map.nav_mode,
            nov_stellar_target() != NULL
                ? nov_stellar_target()->spob.name
                : map_syst_name(&galaxy,
                                nov_map_dest_syst(
                                    &map, g_sim.world.syst.hyperlinks)),
            hyper_jump_ready(&g_sim.player, &g_sim.vitals, &g_sim.world,
                             &g_sim.pilot, &store));
    }
    present_frame(ren, win_w, win_h, &running);
    
}

/*
 * Space / g_sim.landed frame: g_sim.world render, overlays and the status
 * bar. Reads the display records space_tick filled and blits them in PE's
 * layer order — stars, nebula, asteroids, stellars, ships, shots, FX,
 * player — or, when landed, the port chrome instead of the flight view.
 *
 * PE: FUN_00478480 [SWAnimateSpriteWorld] — close, PE blits through its
 * sprite library from the same per-object records; we walk them directly
 * and finish with the status bar (0045d320) and the modal overlays.
 */
void world_frame(int win_w, int win_h, int frame,
                 const nov_stellar *nearest,
                 const nov_stellar *land_near)
{
    int view_w = nov_status_view_w(&sbar, win_w);
    float cx = (float)view_w * 0.5f;
    float cy = (float)win_h * 0.5f;

    (void)nearest;
    (void)land_near;

    /* Bible sÿst BkgndColor: RRGGBB, zero meaning pure black. */
    SDL_SetRenderDrawColor(ren,
                           (Uint8)((g_sim.world.syst.bkgnd_color >> 16) &
                                   0xffu),
                           (Uint8)((g_sim.world.syst.bkgnd_color >> 8) &
                                   0xffu),
                           (Uint8)(g_sim.world.syst.bkgnd_color & 0xffu),
                           255);
    SDL_RenderClear(ren);

    /*
     * When g_sim.landed, PE shows only the port dialog (no flight view).
     * Drawing stellars+land boxes under the spaceport PICT leaks through
     * the PICT's transparent wells — so skip the g_sim.world entirely here.
     */
    if (mode == MODE_LANDED && g_sim.landed != NULL) {
        nov_draw_landed_overlay(
            ren, view_w, win_h, g_sim.landed, g_port.tex, g_port.screen,
            g_port.hub_pressed, g_port.hub_n, g_port.hub_ids, g_port.hub_on,
            &g_port.outfit_shop,
            &g_port.ship_shop, g_port.offers, g_port.offer_count,
            g_port.offer_sel, &g_sim.missions, &store, &pui, &g_sim.pilot,
            g_port.trade_sel, g_sim.pilot.credits, g_sim.pilot.free_mass,
            &g_sim.world.syst, &galaxy, &g_sim.escorts, g_sim.player.cls.name,
            g_sim.player.cls.name, &oopses, &junks,
            g_port.junk_bought_row, g_port.junk_sold_row,
            g_port.news_head, g_port.news_text,
            nov_govt_news_pict(&govts,
                               g_sim.landed != NULL
                                   ? g_sim.landed->spob.government
                                   : (nov_i16)-1),
            &ranks,
            nov_port_trade_in_full(&g_sim.player.cls, &g_sim.pilot,
                                   &store),
            &g_sim.cal);
        /* The post-accept briefing sits over whatever screen is up. */
        if (g_port.screen == LAND_BRIEF) {
            nov_port_ui_draw_brief(ren, &pui, view_w, win_h,
                                   g_port.brief_title, g_port.brief_text);
        }
        /* The trade amount prompt (PE DLOG 1003) is modal over it all. */
        if (trade_qty_open) {
            draw_dialog(ren, &trade_qty_dlg, win_w, win_h, -1, NULL, 0);
        }
        /* The capture prompt (PE DLOG 1018) can be up in any mode. */
        if (g_port.capture_ask) {
            draw_dialog(ren, &trade_qty_dlg, win_w, win_h, -1, NULL, 0);
        }
    } else {
        /*
         * No in-flight nebula bitmap: the Bible says nëbu images are
         * "displayed in the background of the star map" and have no
         * effect in game, and the PE flight path draws only
         * BkgndColor plus the star sprites.
         */
        /*
         * The PE's "camera" for stars is the g_sim.player position
         * itself (ship +0x18/+0x1c), not the view's top-left —
         * nov_starfield_screen_pos re-adds the viewport centre.
         * Passing g_disp.cam_x here would offset the draw from the wrap
         * band by half a screen and stars would blink out mid-view.
         */
        draw_stars(ren, &g_sim.starfield, g_disp.star);
        /*
         * Nebula art sits over the g_sim.starfield and under everything
         * else — its transparent holes are what let the stars
         * show through. The texture was already being loaded per
         * system; it just was never drawn.
         */
        draw_nebula(ren, nebu_tex, nebu_w, nebu_h, view_w, win_h,
                    g_disp.cam_x, g_disp.cam_y);
        /* Asteroids sit between the stars and the stellars. */
        {
            int ai;

            for (ai = 0; ai < NOV_ROID_MAX; ai++) {
                const nov_asteroid *a = &g_sim.roids.rock[ai];
                SDL_Texture *at;
                SDL_Rect ad;

                if (!g_disp.roid[ai].visible) {
                    continue;
                }
                at = frame_texture_cached(
                    ren, (nov_sprite *)&g_sim.roids.sprite[a->type],
                    g_disp.roid[ai].frame);
                if (at == NULL) {
                    continue;
                }
                ad.w = g_sim.roids.sprite[a->type].width;
                ad.h = g_sim.roids.sprite[a->type].height;
                ad.x = g_disp.roid[ai].x;
                ad.y = g_disp.roid[ai].y;
                SDL_SetTextureBlendMode(at, SDL_BLENDMODE_BLEND);
                SDL_RenderCopy(ren, at, NULL, &ad);
            }
        }
        draw_stellars(ren, &g_sim.world, g_disp.cam_x, g_disp.cam_y, view_w,
                      win_h, nov_stellar_target(), g_disp.stellar);

        if (mode == MODE_SPACE) {
            int ni;
            draw_npcs(ren, &g_sim.traffic, g_disp.cam_x, g_disp.cam_y, scale,
                      g_disp.ship);
            if (mode == MODE_SPACE) {
                draw_target_brackets(ren, &store, &g_sim.traffic,
                                     nov_target_current(), g_disp.cam_x,
                                     g_disp.cam_y, scale);
            }
            if (mode == MODE_SPACE) {
                draw_shots(ren, &g_sim.combat, g_disp.cam_x, g_disp.cam_y);
                for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
                    if (g_sim.traffic.npcs[ni].alive) {
                        draw_shots(ren, &g_sim.traffic.npcs[ni].combat,
                                   g_disp.cam_x, g_disp.cam_y);
                    }
                }
                /* Stellar weapons shoot from their own pools. */
                for (ni = 0; ni < g_sim.world.stellar_count; ni++) {
                    if (g_sim.world.stellars[ni].has_weapon) {
                        draw_shots(ren, &g_sim.world.stellars[ni].combat,
                                   g_disp.cam_x, g_disp.cam_y);
                    }
                }
                draw_fx(ren, &g_sim.traffic, g_disp.cam_x, g_disp.cam_y);
            }
            /* Bible shän 0x0001|0x0002: glow whenever turning. */
            if (mode == MODE_SPACE && g_sim.player.has_glow &&
                g_prefs_glows &&
                (g_sim.player.body.thrust != 0 ||
                 (g_sim.player.body.turn != 0 &&
                  nov_shan_glow_on_turn(&g_sim.player.shan)))) {
                draw_engine_glow(ren, &g_sim.player.glow, g_sim.player.glow_w,
                                 g_sim.player.glow_h, frame, cx, cy, scale);
            }
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = g_sim.player.sprite.width * scale;
                dst.h = g_sim.player.sprite.height * scale;
                dst.x = (int)cx - dst.w / 2;
                dst.y = (int)cy - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
            }
        }
    }

    if (mode == MODE_SPACE && g_port.comm_npc >= 0) {
        nov_port_ui_draw_comm(ren, &pui, view_w, win_h, g_port.comm_msg,
                              g_port.comm_class, g_port.comm_status,
                              g_port.comm_pict, g_port.comm_bribe,
                              g_port.comm_middle, &store);
    }
    /* The plunder dialog sits over the flight view while boarding. */
    if (mode == MODE_SPACE && g_port.board_npc >= 0) {
        nov_port_ui_draw_plunder(ren, &pui, view_w, win_h, &g_port.board_loot,
                                 g_port.board_loot.capture_pct, &store);
    }
    draw_message_line(win_h);
    {
        nov_status_target tg;

        resolve_status_target(&tg);
        nov_status_draw(
            ren, &sbar, win_w, win_h, &g_sim.world, &g_sim.traffic,
            &g_sim.vitals, &g_sim.combat, &g_sim.pilot,
            g_sim.player.cls.name, &tg, g_sim.player.body.x,
            g_sim.player.body.y,
            /*
             * A selected stellar owns the nav readout (PE nav mode 2);
             * otherwise it shows the hyperspace destination, as before.
             */
            nov_stellar_target() != NULL ? NOV_NAV_STELLAR : map.nav_mode,
            nov_stellar_target() != NULL
                ? nov_stellar_target()->spob.name
                : map_syst_name(&galaxy,
                                nov_map_dest_syst(
                                    &map, g_sim.world.syst.hyperlinks)),
            hyper_jump_ready(&g_sim.player, &g_sim.vitals, &g_sim.world,
                             &g_sim.pilot, &store));
    }

    /*
     * Hyperspace screen flashes, over everything just drawn.
     *
     * The arrival white frame: the PE sets its erase colour to solid
     * white, fills the whole window frame, presents, and puts the colour
     * back — so the one frame between the two systems is pure white,
     * status bar and all (the bar is repainted before the next present,
     * 00448090 right after the fill). Latched by the arrival, hypergate
     * and wormhole paths; consumed here, once.
     *
     * The departure ramp: while the jump runs, UpdatePlayer hands
     * clamp(0.3 * T - 15, 0, 100) to its per-frame screen-gamma setter,
     * a whole-display effect. That setter is a bare RET in the Windows
     * PE, so the ramp is invisible there; the level and its clamps are
     * the PE's own, the whiteward rendering of them is ours (the Mac
     * build set the display gamma, which SDL frames cannot).
     *
     * PE: 0044f717..0044f74e (arrival fill, FUN_0044f3d0) and
     * 0044aaf4..0044ab4d (departure level → FUN_00467e60) — close.
     */
    if (g_disp.jump_flash > 0) {
        SDL_Rect all;

        all.x = 0;
        all.y = 0;
        all.w = win_w;
        all.h = win_h;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_RenderFillRect(ren, &all);
        g_disp.jump_flash = 0;
    } else if (g_prefs_hyper_fx && g_disp.hyper_flash > 0.0f) {
        float lvl = g_disp.hyper_flash;
        SDL_Rect all;

        if (lvl > NOV_HYPER_FLASH_MAX) {
            lvl = NOV_HYPER_FLASH_MAX;
        }
        all.x = 0;
        all.y = 0;
        all.w = win_w;
        all.h = win_h;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 255, 255, 255,
                               (Uint8)(lvl * 2.55f + 0.5f));
        SDL_RenderFillRect(ren, &all);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
    }
}
