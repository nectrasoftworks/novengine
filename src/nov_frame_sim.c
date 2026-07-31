/*
 * The MODE_SPACE simulation step. Split from the draw frames so a harness
 * can link the simulation without dragging in the menu, map and status
 * state the draw pass needs — the whole point of separating them.
 *
 * One SDL call in here (SDL_GetKeyboardState, for held controls); the
 * display pass below it is pure arithmetic over nov_disp, which novcore
 * already owns. App layer only.
 */
/*
 * novengine per-mode frames: the simulation tick and the draw pass for
 * each mode, carved out of main()'s loop. main() keeps the dispatch:
 * tick, then exactly one of menu/map/world frame, then present. App
 * layer only.
 */
#include "nov_app.h"
#include "nov_app_state.h"

#include "nov_font.h"
#include "nov_log.h"
#include "nov_rnd.h"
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
void space_tick(float dt, int win_w, int win_h)
{
    /*
     * Designated, not field-by-field: an omission reads as NULL rather
     * than as whatever the stack held, which is the difference between a
     * crash at the right line and a wild pointer.
     */
    player_frame pf = {
        .keys = NULL, /* filled below, once SDL has been asked */
        .km = &prefs.keys,
        .player = &player,
        .vitals = &vitals,
        .pilot = &pilot,
        .combat = &combat,
        .world = &world,
        .traffic = &traffic,
        .store = &store,
        .dt = dt,
        .cal = &cal,
        .missions = &missions,
        .escorts = &escorts,
        .legal = &legal,
        .hyper_state = &hyper_state,
        .hyper = &hyper,
        .galaxy = &galaxy,
        .nebulae = &nebulae,
        .active_nebu = &active_nebu,
        .ranks = &ranks,
        .crons = &crons,
        .map = &map,
        .multi_jump_left = &g_tick.multi_jump_left,
        .reinforce_cooldown = &g_tick.reinforce_cooldown,
        .reinforce_blocked = &g_tick.reinforce_blocked,
        .acc = &g_player_acc,
        .render = { ren, &nebu_tex, &nebu_w, &nebu_h, &tex, &last_frame }
    };

    nov_profile_begin(2); /* UpdatePlayer */
    pf.keys = SDL_GetKeyboardState(NULL);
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
    assign_traffic_destinations(&traffic, &world, &govts);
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
            if (nov_rnd(100) > 75) {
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
                    nov_log("%s: %s\n", sn->name, sl);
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
                    nov_log("You have been fined %d credits.\n",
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
                    nov_log("%s scans your ship and moves on.\n",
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
    if (g_tick.roid_syst != world.syst.id) {
        g_tick.roid_syst = world.syst.id;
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
    if (g_tick.multi_jump_left > 0 && !hyper_state.active &&
        mode == MODE_SPACE) {
        nov_i16 nxt =
            nov_map_dest_syst(&map, world.syst.hyperlinks);

        if (nxt < 0 ||
            begin_hyper_jump(&hyper_state, &player, &vitals, &world,
                             &pilot, &store, nxt) != NOV_OK) {
            g_tick.multi_jump_left = 0;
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
    if (g_tick.reinforce_cooldown > 0.0f) {
        g_tick.reinforce_cooldown -= dt;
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
            rq.cooldown_left = g_tick.reinforce_cooldown;
            rq.already_blocked = g_tick.reinforce_blocked;
            rq.inhibit_class = pilot.reinf_inhibit;

            if (!nov_reinforce_can_call(&govts, &rq, &blocked)) {
                if (blocked) {
                    g_tick.reinforce_blocked = 1;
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
                        player.body.x + (float)(nov_rnd(800) - 400),
                        player.body.y + (float)(nov_rnd(800) - 400),
                        (float)nov_rnd(360), NOV_FOF_HOSTILE, 0);

                    if (slot < 0) {
                        break;
                    }
                    traffic.npcs[slot].gov = rf->govt;
                    up++;
                }
                if (up > 0) {
                    nov_log("Sensors detect a %s reinforcement fleet "
                           "approaching.\n",
                           rf->name);
                }
            }
            /* PE resets the cooldown from the system's interval. */
            g_tick.reinforce_cooldown =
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
    if (pilot.has_repair_sys && !vitals.alive && nov_rnd(20) == 0) {
        float need = vitals.max_armor *
                     nov_ship_disable_armor_frac(&player.cls);

        if (vitals.armor < need) {
            vitals.armor = need + 1.0f;
        }
        vitals.alive = 1;
        nov_log("Repair droids bring the ship back online.\n");
    }
    if (check_bombs(&pilot, &store, &traffic, &vitals,
                    player.body.x, player.body.y, &g_tick.bomb, dt)) {
        (void)player_escape_pod(&pilot, &store);
        place_at_first_stellar(&player, &world);
        nov_player_vitals_refill(&vitals);
        nov_log("Respawned (deaths=%d).\n", vitals.deaths);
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
            nov_log("*** %s consumed your ship ***\n",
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
            nov_log("%s has regenerated.\n",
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

                    nov_log("%s destroyed.\n", ws->spob.name);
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
                    nov_log("Asteroid destroyed%s%s\n",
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
        g_disp.cam_x = player.body.x - (float)vw * 0.5f;
        g_disp.cam_y = player.body.y - (float)win_h * 0.5f;

        nov_disp_clear(g_disp.stellar, NOV_WORLD_MAX_STELLARS);
        nov_disp_clear(g_disp.roid, NOV_ROID_MAX);
        nov_disp_clear(g_disp.star, NOV_STARFIELD_MAX);
        nov_disp_clear(g_disp.ship, NOV_MAX_NPCS);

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
            nov_disp_place(&g_disp.ship[di], n->body.x, n->body.y,
                           g_disp.cam_x, g_disp.cam_y, sw, sh,
                           npc_display_frame(n));
            /* A cloaked ship fades rather than vanishing. */
            if (nov_npc_cloaked(n)) {
                g_disp.ship[di].alpha = NOV_DISP_FULL / 4;
            }
        }
        nov_disp_cull(g_disp.ship, NOV_MAX_NPCS, vw, win_h, 96);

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
            nov_disp_place(&g_disp.stellar[di], ws->wx, ws->wy, g_disp.cam_x,
                           g_disp.cam_y, sw, sh, ws->frame);
        }
        nov_disp_cull(g_disp.stellar, world.stellar_count, vw, win_h,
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
            nov_disp_place(&g_disp.roid[di], a->x, a->y, g_disp.cam_x, g_disp.cam_y,
                           roids.sprite[a->type].width,
                           roids.sprite[a->type].height, fr);
        }
        nov_disp_cull(g_disp.roid, NOV_ROID_MAX, vw, win_h, 64);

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
            g_disp.star[di].visible = 1;
            g_disp.star[di].x = sx;
            g_disp.star[di].y = sy;
            g_disp.star[di].frame = starfield.stars[di].frame;
            nov_disp_shade(&g_disp.star[di], level);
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
                nov_log("Scooped %d tons of %s.\n", got,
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
                    nov_log("%s: %s\n", an->name, msg);
                }
            } else {
                int add = vitals.max_fuel - vitals.fuel;
                if (add > 0) {
                    vitals.fuel = vitals.max_fuel;
                    nov_log("%s transferred %d fuel.\n", an->name,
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
                                  18.0f, 8, &g_tick.traffic_arrival);
    /* Whole fleets drop in far less often than single traders. */
    g_tick.fleet += dt;
    if (g_tick.fleet >= 90.0f) {
        g_tick.fleet = 0.0f;
        if (flets.count > 0 && nov_rnd(3) == 0) {
            spawn_fleet(&traffic, &store, &world, &govts, &flets,
                        &ranks, &pilot.bits, pilot.legal, player.body.x,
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
    if (g_tick.hector_on) {
        g_tick.hector += dt;
        while (g_tick.hector >= 1.0f / 30.0f) {
            int odds;
            int hi;
            int have = 0;
            g_tick.hector -= 1.0f / 30.0f;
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
            if (nov_rnd(odds) != 0) {
                continue;
            }
            {
                int mult = cal.day > 90   ? 5
                           : cal.day > 60 ? 3
                           : cal.day > 40 ? 2
                                          : 1;
                float ang = (float)nov_rnd(360) *
                            (float)(M_PI / 180.0);
                float dist = 500.0f + (float)nov_rnd(300);
                nov_i16 hship = hector_ship_id(&store, player.id);
                if (nov_traffic_spawn_hector(
                        &traffic, &store, hship,
                        player.body.x + sinf(ang) * dist,
                        player.body.y - cosf(ang) * dist,
                        mult) >= 0) {
                    if (cal.day >= 30) {
                        char taunt[200];
                        if (nov_strl_get_one(&store, 30000,
                                             5 + nov_rnd(3), taunt,
                                             sizeof(taunt)) ==
                            NOV_OK) {
                            nov_log("%s\n", taunt);
                        }
                    }
                    nov_log("Captain Hector has arrived!\n");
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
        nov_log("Legal record in %s: %d\n", world.syst.name,
               pilot.legal);
    }
    {
        /* PE post-knockback clamp cap: GetMaxSpeed ×1.5 (×1.8 AB). */
        float knock_cap = 0.0f;
        nov_ship_motion_params(&player.cls, &knock_cap, NULL, NULL);
        knock_cap *= NOV_PLAYER_SPEED_BONUS *
                     (g_player_acc.afterburning ? NOV_AFTERBURN_SPEED_MULT
                                                : 1.0f);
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
                    nov_log("Respawned (deaths=%d).\n",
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
            nov_log("Respawned (deaths=%d). "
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
