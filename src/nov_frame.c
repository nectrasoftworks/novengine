/*
 * novengine per-mode frames: the simulation tick and the draw pass for
 * each mode, carved out of main()'s loop. main() keeps the dispatch:
 * tick, then exactly one of menu/map/world frame, then present. App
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
 * Commit main-menu modal results (PE: each 00486ed0 branch acts after
 * its dialog returns). OK applies, Cancel discards; both close.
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
    } else if (ovl == MENU_OVL_NEW_PILOT) { /* New pilot */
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
        menu_overlay = MENU_OVL_NONE;
        SDL_StopTextInput();
    } else if (ovl == MENU_OVL_OPEN_PILOT) { /* Open pilot */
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
            menu_overlay = MENU_OVL_NONE;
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
                /* Carry the pilot's record into the pool it will fly in. */
                nov_traffic_set_player_record(&traffic, pilot.combat_rating,
                                              pilot.rating_points);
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

/* One MODE_SPACE simulation step (PE FrameSimUpdate order). */
void space_tick(float dt, int win_w, int win_h)
{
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
    /*
     * Stellar animation is driven below, per stellar and with a random
     * source. Calling nov_world_step here as well advanced every strip
     * twice per tick.
     */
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
        int ti2 = nov_traffic_nearest_hostile_at(
            &traffic, player.body.x, player.body.y, -1, NULL);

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
            /* Keep the lifetime strength sum with the pilot, not the pool. */
            if (traffic.rating_points > pilot.rating_points) {
                pilot.rating_points = traffic.rating_points;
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
}

/* MODE_MENU frame: splash / main screen art, dialogs, present. */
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
            menu_overlay == MENU_OVL_NONE) {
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
                    menu_overlay == MENU_OVL_OPEN_PILOT ? (const char (*)[64])open_names
                                      : NULL,
                    menu_overlay == MENU_OVL_OPEN_PILOT ? open_count : 0);
    } else if (menu_title_tex == NULL) {
        /* Text-fallback menu only — PE draws no hint bar. */
        SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
        nov_font_draw(ren, 40, win_h - 36,
                      "N/O/Q/E/P/A  |  Enter  |  click buttons", 1);
    }
    present_frame(ren, win_w, win_h, &running);
    
}

/* MODE_MAP frame: the galaxy chart plus status bar, present. */
void map_frame(int win_w, int win_h,
               const nov_stellar *nearest,
               const nov_stellar *land_near)
{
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
    
}

/* Space / landed frame: world render, overlays and the status bar. */
void world_frame(int win_w, int win_h, int frame,
                 const nov_stellar *nearest,
                 const nov_stellar *land_near)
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
