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
 * tick, then exactly one of menu/map/g_sim.world frame, then present. App
 * layer only.
 */
#include "nov_outf.h"
#include "nov_pd.h"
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

/* Defined below, next to the rest of the day-to-day player state. */
static void player_destroyed(void);

/*
 * One MODE_SPACE simulation step, in the PE's order: the player's frame
 * first (UpdatePlayer), then shots, the AI and order layer, police scans,
 * asteroids, stellar animation and fire, interference and jamming,
 * reinforcements, the display pass, traffic, churn and hits.
 * docs/re/frame-order.md maps every slot.
 *
 * PE: FUN_004186b0 [FrameSimUpdate] — match. FUN_00419210 is its
 * ship-and-shot inner pass — HandleShip per live slot, HandleShot per
 * live shot, with the display-frozen byte held for the sweep — and maps
 * onto the traffic and combat steps this drives.
 */
void space_tick(float dt, int win_w, int win_h)
{
    /* Bracket convergence — PE 0042ede0 decays it at 60 px/sec. */
    if (g_disp.target_flash > 0.0f) {
        g_disp.target_flash -= dt * 60.0f;
        if (g_disp.target_flash < 0.0f) {
            g_disp.target_flash = 0.0f;
        }
    }
    if (g_disp.stellar_flash > 0.0f) {
        g_disp.stellar_flash -= dt * 60.0f;
        if (g_disp.stellar_flash < 0.0f) {
            g_disp.stellar_flash = 0.0f;
        }
    }
    /* Message line countdown — PE FUN_0042f1b0. */
    if (g_msg_time > 0.0f) {
        g_msg_time -= dt;
        if (g_msg_time < 0.0f) {
            g_msg_time = 0.0f;
        }
    }
    /*
     * Designated, not field-by-field: an omission reads as NULL rather
     * than as whatever the stack held, which is the difference between a
     * crash at the right line and a wild pointer.
     */
    player_frame pf = {
        .keys = NULL, /* filled below, once SDL has been asked */
        .km = &prefs.keys,
        .player = &g_sim.player,
        .vitals = &g_sim.vitals,
        .pilot = &g_sim.pilot,
        .combat = &g_sim.combat,
        .world = &g_sim.world,
        .traffic = &g_sim.traffic,
        .store = &store,
        .dt = dt,
        .cal = &g_sim.cal,
        .missions = &g_sim.missions,
        .escorts = &g_sim.escorts,
        .legal = &g_sim.legal,
        .hyper_state = &g_sim.hyper_state,
        .hyper = &g_sim.hyper,
        .galaxy = &galaxy,
        .nebulae = &nebulae,
        .active_nebu = &g_sim.active_nebu,
        .ranks = &ranks,
        .crons = &crons,
        .oopses = &oopses,
        .map = &map,
        .multi_jump_left = &g_tick.multi_jump_left,
        .reinforce_cooldown = &g_tick.reinforce_cooldown,
        .reinforce_blocked = &g_tick.reinforce_blocked,
        .hyper_flash = &g_disp.hyper_flash,
        .jump_flash = &g_disp.jump_flash,
        .hyper_fx = g_prefs_hyper_fx,
        .acc = &g_player_acc,
        .target = nov_target_current(),
        .stellar_target = nov_stellar_target_current(),
        .render = { ren, &nebu_tex, &nebu_w, &nebu_h, &tex, &last_frame }
    };

    /*
     * The HUD skin follows the hull; buying a ship changes it. Checked
     * here rather than at every ship-change site so none can be missed.
     */
    sync_status_bar_intf();

    nov_profile_begin(2); /* UpdatePlayer */
    pf.keys = SDL_GetKeyboardState(NULL);
    update_player(&pf);
    nov_profile_end(2);

    /*
     * The player's shot pool steps AFTER the AI (FUN_004186b0 runs
     * AI_Routines per ship at 00418e56 and the 128-slot HandleShot loop
     * only afterwards), so shots resolve against THIS frame's
     * decisions; it used to run here, a one-frame skew on every seeker.
     */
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
    assign_traffic_destinations(&g_sim.traffic, &g_sim.world, &govts);
    /* PE: the g_sim.player has no govt; hostility is g_sim.legal-record based.
     */
    nov_traffic_refresh_fof(&g_sim.traffic, &govts, &ranks, (nov_i16)-1,
                            g_sim.pilot.legal);
    {
        int ni;
        for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
            nov_npc *n = &g_sim.traffic.npcs[ni];
            float ndx;
            float ndy;
            int hostile_near;
            if (!n->alive || n->role == 1) {
                continue; /* wingmen use the escort path */
            }
            ndx = g_sim.player.body.x - n->body.x;
            ndy = g_sim.player.body.y - n->body.y;
            hostile_near = n->fof == NOV_FOF_HOSTILE && g_sim.vitals.alive;
            /*
             * PE: g_sim.hyper out only as the fallback when no stellar is
             * available — not gated on the g_sim.player's fuel.
             */
            nov_npc_ai_order_step(n, &govts, ndx, ndy, hostile_near,
                                  g_sim.vitals.alive, hostile_near,
                                  !n->has_dest,
                                  g_sim.traffic.player_scanned);
        }
    }
    /*
     * PE 00401800: an inspecting police ship that gets within
     * 100px of the g_sim.player on both axes resolves the scan (a
     * 76-in-100 roll per frame, so it lands almost at once).
     * Mission cargo whose ScanMask overlaps the government's
     * is confiscated: the mission fails, the smuggling crime
     * is queued, ScanFine (flat, or -N = N% of cash) is
     * deducted, and the ship turns on you. A clean scan just
     * marks you scanned for this system visit. Jünk cargo and
     * cloak-based unscannability are not modelled yet.
     */
    if (!g_sim.traffic.player_scanned && g_sim.vitals.alive) {
        int si;

        for (si = 0; si < NOV_MAX_NPCS; si++) {
            nov_npc *sn = &g_sim.traffic.npcs[si];
            const nov_govt *sg;
            float sdx;
            float sdy;
            int slot;

            if (!sn->alive || sn->role != 0 ||
                sn->ai_order != NOV_AIO_INSPECT) {
                continue;
            }
            sdx = g_sim.player.body.x - sn->body.x;
            sdy = g_sim.player.body.y - sn->body.y;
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
            g_sim.traffic.player_scanned = 1;
            slot = nov_misn_contraband_slot(&g_sim.missions,
                                            sg->scan_mask);
            if (slot >= 0) {
                char sl[160];
                nov_misn_world mw;
                int attack = 0;
                int fine = nov_legal_scan_fine(&govts, sn->gov,
                                               g_sim.pilot.legal, 1,
                                               g_sim.pilot.credits,
                                               &attack);

                if (nov_strl_get_one(&store, 2002, 286, sl,
                                     sizeof(sl)) == NOV_OK) {
                    char line[220];

                    snprintf(line, sizeof(line), "%s: %s", sn->name, sl);
                    nov_message_post(line);
                }
                nov_misn_world_init(&mw, &store, g_sim.world.syst.id, 0,
                                    &g_sim.cal);
                mw.ranks = &ranks;
                mw.legal = &g_sim.legal;
                mw.legal_map = &legal_map;
                mw.govts = &govts;
                /*
                 * Only a mission flagged 0x0020 fails here; the rest are
                 * confiscated and fined and carry on.
                 */
                (void)nov_misn_fail_scanned(&g_sim.missions, slot,
                                            &g_sim.pilot, &mw);
                nov_traffic_push_crime(&g_sim.traffic, sn->gov,
                                       NOV_CRIME_SMUGGLE);
                if (fine > 0) {
                    nov_log("You have been fined %d credits.\n",
                           fine);
                    g_sim.pilot.credits -= fine;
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
                                          g_sim.pilot.legal, 0,
                                          g_sim.pilot.credits, &attack);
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
    /* PE CalcAIOdds context: govt pools + rating-scaled g_sim.player. */
    /*
     * Asteroids (PE frame slots 15 and 23: spawn 00421830, update
     * 00436910). The field re-fills toward the system's Asteroids
     * count and each rock drifts and spins.
     */
    if (g_tick.roid_syst != g_sim.world.syst.id) {
        int fill;

        g_tick.roid_syst = g_sim.world.syst.id;
        nov_asteroid_field_enter(&g_sim.roids, &store, &g_sim.world.syst);
        /* Initial fill: scatter the whole screen at once (box arm). */
        for (fill = 0; fill < NOV_ROID_MAX; fill++) {
            nov_asteroid_spawn(&g_sim.roids, g_sim.player.body.x,
                               g_sim.player.body.y,
                               nov_status_view_w(&sbar, win_w), win_h,
                               star_rnd, 0);
        }
    }
    /* Per-frame top-up drifts in from the view edge. */
    nov_asteroid_spawn(&g_sim.roids, g_sim.player.body.x, g_sim.player.body.y,
                       nov_status_view_w(&sbar, win_w), win_h,
                       star_rnd, 1);
    nov_asteroid_step(&g_sim.roids, dt);
    /*
     * PE 0042cd10 also owns stellar animation: AnimDelay paces
     * it, Frame0Bias holds frame 0, and Flags2 0x0080 flips
     * which state moves.
     */
    {
        int si2;

        for (si2 = 0; si2 < g_sim.world.stellar_count; si2++) {
            nov_stellar_anim_step(&g_sim.world.stellars[si2], dt,
                                  star_rnd);
        }
    }
    /*
     * The g_sim.player's guided shots track their target, and the
     * target's jamming gets a roll against each new seeker
     * (Bible gövt InhJam vs wëap JamVuln).
     */
    /* A ship that went through a gate lights it as it passes. */
    {
        nov_i16 gu = nov_traffic_take_gate_used(&g_sim.traffic);

        if (gu >= 128) {
            int gi;

            for (gi = 0; gi < g_sim.world.stellar_count; gi++) {
                if (g_sim.world.stellars[gi].spob.id == gu) {
                    g_sim.world.stellars[gi].gate_active = NOV_GATE_LIT_S;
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
        (int)g_sim.world.syst.interference, g_sim.pilot.interference_mod,
        jam_roll);
    sbar.radar_interf = nov_interf_effective(
        (int)g_sim.world.syst.interference, g_sim.pilot.interference_mod);
    /*
     * ModType 32: chain into the next hop of the course while the
     * multi-jump allowance lasts.
     */
    if (g_tick.multi_jump_left > 0 && !g_sim.hyper_state.active &&
        mode == MODE_SPACE) {
        nov_i16 nxt =
            nov_map_dest_syst(&map, g_sim.world.syst.hyperlinks);

        if (nxt < 0 || begin_hyper_jump(&g_sim.hyper_state, &g_sim.player,
                                        &g_sim.vitals, &g_sim.world,
                                        &g_sim.pilot, &store, nxt) != NOV_OK) {
            g_tick.multi_jump_left = 0;
        }
    }
    /* Seeker 0x0008: static confuses guided weapons too. */
    (void)nov_combat_apply_interference(
        &g_sim.combat,
        nov_interf_effective((int)g_sim.world.syst.interference,
                             g_sim.pilot.interference_mod),
        jam_roll);
    /*
     * Bible ModType 48 "IFF scrambler": any government carrying
     * this class value is fooled into treating the g_sim.player as
     * friendly, so its ships stop shooting.
     */
    if (g_sim.pilot.iff_scramble >= 0) {
        int si4;

        for (si4 = 0; si4 < NOV_MAX_NPCS; si4++) {
            nov_npc *sn = &g_sim.traffic.npcs[si4];

            if (sn->alive && sn->role == 0 &&
                nov_govt_has_class(&govts, sn->gov,
                                   g_sim.pilot.iff_scramble)) {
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
     * the g_sim.player's ModType 44 inhibitor silences it.
     */
    /*
     * A called fleet arrives after ReinfTime frames, not instantly:
     * count the transit down and spawn when it lands.
     */
    if (g_tick.reinforce_cooldown > 0.0f) {
        g_tick.reinforce_cooldown -= dt;
        if (g_tick.reinforce_cooldown <= 0.0f &&
            g_sim.world.syst.reinforce_fleet >= 128) {
            const nov_flet *rf =
                (g_sim.world.syst.reinforce_fleet - 128 >= 0 &&
                 g_sim.world.syst.reinforce_fleet - 128 < NOV_FLET_MAX &&
                 flets.loaded[g_sim.world.syst.reinforce_fleet - 128])
                    ? &flets.f[g_sim.world.syst.reinforce_fleet - 128]
                    : NULL;

            if (rf != NULL) {
                nov_i16 ships[32];
                int rn2 = nov_flet_roster(
                    rf, ships, (int)(sizeof(ships) / sizeof(ships[0])),
                    flet_rnd);
                int k;

                for (k = 0; k < rn2; k++) {
                    int slot = nov_traffic_spawn_special(
                        &g_sim.traffic, &store, ships[k],
                        g_sim.player.body.x + (float)(nov_rnd(800) - 400),
                        g_sim.player.body.y + (float)(nov_rnd(800) - 400),
                        (float)nov_rnd(360), NOV_FOF_HOSTILE, 0);

                    if (slot < 0) {
                        break;
                    }
                    g_sim.traffic.npcs[slot].gov = rf->govt;
                }
            }
        }
    }
    if (g_sim.world.syst.reinforce_fleet >= 128) {
        int ri2;

        for (ri2 = 0; ri2 < NOV_MAX_NPCS; ri2++) {
            const nov_npc *rn = &g_sim.traffic.npcs[ri2];
            nov_reinforce_req rq;
            const nov_flet *rf;
            int blocked = 0;

            if (!rn->alive || rn->fof != NOV_FOF_HOSTILE ||
                rn->role != 0) {
                continue;
            }
            rf = (g_sim.world.syst.reinforce_fleet - 128 >= 0 &&
                  g_sim.world.syst.reinforce_fleet - 128 < NOV_FLET_MAX &&
                  flets.loaded[g_sim.world.syst.reinforce_fleet - 128])
                     ? &flets.f[g_sim.world.syst.reinforce_fleet - 128]
                     : NULL;
            memset(&rq, 0, sizeof(rq));
            rq.npc_gov = rn->gov;
            rq.fleet_id = g_sim.world.syst.reinforce_fleet;
            rq.fleet_gov = rf != NULL ? rf->govt : (nov_i16)-1;
            rq.odds = rn->odds;
            /*
             * The PE waits until the odds pass HALF the fleet
             * government's MaxOdds (fleetgovt +0x60 x 0.5, 0x00575038)
             * — not zero, which called reinforcements for every losing
             * ship of an allied government.
             */
            {
                const nov_govt *fg =
                    rq.fleet_gov >= 128
                        ? nov_govt_get(&govts, rq.fleet_gov)
                        : NULL;

                rq.odds_threshold =
                    fg != NULL ? nov_govt_max_odds_ratio(fg) * 0.5f : 0.0f;
            }
            /*
             * The regeneration gate is the persistent per-system DAY
             * counter (sÿst +0xc4, Bible ReinfIntrval) — not a frame
             * timer. A transit already under way also blocks a re-call.
             */
            {
                int si = (int)g_sim.world.syst.id - 128;

                rq.cooldown_left =
                    (si >= 0 && si < 0x800 &&
                     g_sim.pilot.reinf_days[si] > 0) ||
                            g_tick.reinforce_cooldown > 0.0f
                        ? 1.0f
                        : 0.0f;
            }
            rq.already_blocked = g_tick.reinforce_blocked;
            rq.inhibit_class = g_sim.pilot.reinf_inhibit;

            if (!nov_reinforce_can_call(&govts, &rq, &blocked)) {
                if (blocked) {
                    g_tick.reinforce_blocked = 1;
                }
                continue;
            }
            if (rf != NULL) {
                /*
                 * The call goes out: the fleet arrives after ReinfTime
                 * frames (Bible: 30 = one second), and the system's
                 * ReinfIntrval in days must pass before another call.
                 */
                g_tick.reinforce_cooldown =
                    (float)g_sim.world.syst.reinforce_time / NOV_TICK_HZ;
                if (g_tick.reinforce_cooldown <= 0.0f) {
                    g_tick.reinforce_cooldown = 0.01f;
                }
                {
                    int si = (int)g_sim.world.syst.id - 128;

                    if (si >= 0 && si < 0x800) {
                        g_sim.pilot.reinf_days[si] =
                            g_sim.world.syst.reinforce_interval;
                    }
                }
                nov_log("Sensors detect a %s reinforcement fleet "
                       "approaching.\n",
                       rf->name);
            }
            break;
        }
    }
    /* Publish the g_sim.player's own jamming for incoming seekers. */
    nov_traffic_set_player_jam(&g_sim.traffic, g_sim.pilot.jam, nov_rnd);
    {
        int ti2 =
            nov_traffic_nearest_hostile_at(&g_sim.traffic, g_sim.player.body.x,
                                           g_sim.player.body.y, -1, NULL);

        if (ti2 >= 0 && g_sim.traffic.npcs[ti2].alive) {
            const nov_npc *tn2 = &g_sim.traffic.npcs[ti2];
            int tjam[NOV_JAM_TYPES] = {0, 0, 0, 0};

            nov_combat_seek(&g_sim.combat, dt, tn2->body.x, tn2->body.y, 1);
            /* A disabled target jams nothing (FUN_00464810's first arm). */
            if (!tn2->disabled) {
                nov_jam_strength(tn2->gov >= 128
                                     ? nov_govt_get(&govts, tn2->gov)
                                     : NULL,
                                 &tn2->cls, &store, tjam);
            }
            (void)nov_combat_apply_jamming(&g_sim.combat, tjam, nov_rnd);
        }
    }
    /*
     * Bible ModType 49 "repair system": "will occasionally repair
     * the ship when it's disabled". Rolled on the same one-second
     * tick as the bomb, and it lifts the hull just past the
     * disable threshold so the ship comes back under control.
     */
    if (g_sim.pilot.has_repair_sys && !g_sim.vitals.alive &&
        nov_rnd(20) == 0) {
        float need = g_sim.vitals.max_armor *
                     nov_ship_disable_armor_frac(&g_sim.player.cls);

        if (g_sim.vitals.armor < need) {
            g_sim.vitals.armor = need + 1.0f;
        }
        g_sim.vitals.alive = 1;
        nov_log("Repair droids bring the ship back online.\n");
    }
    if (check_bombs(&g_sim.pilot, &store, &g_sim.traffic, &g_sim.vitals,
                    g_sim.player.body.x, g_sim.player.body.y, &g_tick.bomb,
                    dt)) {
        player_destroyed();
    }
    /*
     * Stellar gravity (PE StellarGravityStep 0043adb0). Bible:
     * "mostly here for laughs. It severely confuses the AI."
     * No CE stellar sets it; a plug-in can.
     */
    (void)nov_world_gravity_step(
        &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
        &g_sim.player.body.vx, &g_sim.player.body.vy, dt,
        nov_world_grav_exempt(
            (g_sim.player.cls.shop_flags & NOV_SHIP_SHOP_GRAV_EXEMPT) != 0u,
            nov_ship_inertialess(&g_sim.player.cls, 1,
                                 g_sim.pilot.has_inertial_damp),
            g_sim.pilot.has_grav_resist));
    {
        int gi;

        for (gi = 0; gi < NOV_MAX_NPCS; gi++) {
            nov_npc *gn = &g_sim.traffic.npcs[gi];

            if (!gn->alive) {
                continue;
            }
            /*
             * An NPC is exempt only through its hull: FUN_0046df70
             * returns 0 for anyone but the player before it ever looks
             * at outfits, so ModType 38 cannot help it. Passing 0 here
             * would also miss the hull flag, which does apply.
             */
            (void)nov_world_gravity_step(
                &g_sim.world, gn->body.x, gn->body.y, &gn->body.vx,
                &gn->body.vy, dt,
                nov_world_grav_exempt(
                    (gn->cls.shop_flags & NOV_SHIP_SHOP_GRAV_EXEMPT) != 0u,
                    nov_ship_inertialess(&gn->cls, 0, 0), 0));
        }
    }
    /*
     * Bible Flags2 0x0100: "stellar is deadly - all ships that
     * touch it are destroyed immediately." ModType 42 resists it.
     */
    if (g_sim.vitals.alive && !g_sim.pilot.has_deadly_resist) {
        int si2;

        for (si2 = 0; si2 < g_sim.world.stellar_count; si2++) {
            const nov_stellar *ws = &g_sim.world.stellars[si2];
            float ddx;
            float ddy;

            if (!ws->valid ||
                (ws->spob.flags2 & NOV_SPOB2_DEADLY) == 0u) {
                continue;
            }
            ddx = g_sim.player.body.x - ws->wx;
            ddy = g_sim.player.body.y - ws->wy;
            if (ddx * ddx + ddy * ddy >
                ws->radius * ws->radius) {
                continue;
            }
            nov_log("*** %s consumed your ship ***\n",
                   ws->spob.name);
            (void)nov_traffic_spawn_explosion(&g_sim.traffic, &store,
                                              g_sim.player.body.x,
                                              g_sim.player.body.y, 5, 0);
            g_sim.vitals.shields = 0.0f;
            g_sim.vitals.armor = 0.0f;
            g_sim.vitals.alive = 0;
            g_sim.vitals.deaths++;
            break;
        }
    }
    {
        int ri;

        for (ri = 0; ri < NOV_MAX_SHOTS; ri++) {
            const nov_shot *sh = &g_sim.combat.shots[ri];
            int hit;
            int si;

            if (!sh->alive) {
                continue;
            }
            /*
             * Stellars take damage too (PE 00437e20). A destroyed
             * one runs its OnDestroy bit string and costs the
             * g_sim.player the destroy crime TEN times over.
             *
             * Only a planet-type weapon (wëap Flags2 0x0400) can
             * touch a stellar at all — CE ships none, so in the
             * shipping scenario worlds are simply not shootable.
             */
            for (si = 0; sh->planet_type && si < g_sim.world.stellar_count;
                 si++) {
                const nov_stellar *ws = &g_sim.world.stellars[si];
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
                        &g_sim.world, si,
                        (nov_i32)sh->mass_damage +
                            (nov_i32)sh->energy_damage)) {
                    int ci;

                    nov_log("%s destroyed.\n", ws->spob.name);
                    /* The galaxy-wide life map keeps it dead elsewhere. */
                    nov_pilot_set_spob_dead(
                        &g_sim.pilot, ws->spob.id,
                        ws->spob.dead_time < 0
                            ? (nov_i16)-1
                            : (nov_i16)(ws->spob.dead_time + 1));
                    if (ws->spob.on_destroy[0] != '\0') {
                        (void)nov_bits_apply(&g_sim.pilot.bits,
                                             ws->spob.on_destroy);
                    }
                    for (ci = 0; ci < NOV_STELLAR_DESTROY_CRIMES;
                         ci++) {
                        (void)nov_legal_apply(
                            &g_sim.legal, &legal_map, &govts,
                            g_sim.world.syst.id, ws->spob.government,
                            NOV_CRIME_KILL);
                    }
                    g_sim.pilot.legal =
                        nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
                }
                g_sim.combat.shots[ri].alive = 0;
                break;
            }
            if (!g_sim.combat.shots[ri].alive) {
                continue;
            }
            hit = nov_asteroid_find(&g_sim.roids, sh->x, sh->y, 24.0f);
            if (hit < 0) {
                continue;
            }
            {
                nov_roid_debris deb;

                /*
                 * What the weapon actually does, not a flat twenty. The
                 * projectile path takes EnergyDamage off the rock and
                 * the beam path takes MassDamage, with Flags2 0x8000
                 * multiplying whichever one applies by ten.
                 */
                int rd = nov_weap_asteroid_damage(
                    (int)sh->mass_damage, (int)sh->energy_damage,
                    (unsigned)sh->weap_flags2, sh->beam_len > 0);

                if (nov_asteroid_hit(&g_sim.roids, hit, rd, &deb,
                                     star_rnd) >= 0) {
                    int b;

                    /* Each box is one unit of the yield cargo. */
                    for (b = 0; b < deb.yield_qty && b < 8; b++) {
                        (void)nov_traffic_spawn_ore(
                            &g_sim.traffic, deb.x + (float)(b * 7 - 14),
                            deb.y + (float)(b * 5 - 10), 1, 30.0f,
                            deb.yield_type);
                    }
                    if (g_prefs_weapon_fx && deb.explode_type >= 0) {
                        (void)nov_traffic_spawn_explosion(
                            &g_sim.traffic, &store, deb.x, deb.y,
                            deb.explode_type, 0);
                    }
                    nov_log("Asteroid destroyed%s%s\n",
                           deb.yield_qty > 0 ? " — ore scattered" : "",
                           deb.frag_count > 0 ? " — it breaks up" : "");
                }
                g_sim.combat.shots[ri].alive = 0;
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
        int level = nov_starfield_brightness(g_sim.world.syst.murk +
                                             g_sim.pilot.murk_mod);

        /*
         * The camera for this frame's placements. The draw pass
         * recomputes it after SDL_GetWindowSize; without this the
         * placements read an uninitialized (in practice one frame
         * stale) camera.
         */
        g_disp.cam_x = g_sim.player.body.x - (float)vw * 0.5f;
        g_disp.cam_y = g_sim.player.body.y - (float)win_h * 0.5f;

        nov_disp_clear(g_disp.stellar, NOV_WORLD_MAX_STELLARS);
        nov_disp_clear(g_disp.roid, NOV_ROID_MAX);
        nov_disp_clear(g_disp.star, NOV_STARFIELD_MAX);
        nov_disp_clear(g_disp.ship, NOV_MAX_NPCS);

        /* Slot 17: ships. */
        for (di = 0; di < NOV_MAX_NPCS; di++) {
            const nov_npc *n = &g_sim.traffic.npcs[di];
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
        for (di = 0; di < g_sim.world.stellar_count; di++) {
            const nov_stellar *ws = &g_sim.world.stellars[di];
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
        nov_disp_cull(g_disp.stellar, g_sim.world.stellar_count, vw, win_h,
                      80);

        /* Slot 22 shares its updater with the mini-asteroids. */
        for (di = 0; di < NOV_ROID_MAX; di++) {
            const nov_asteroid *a = &g_sim.roids.rock[di];
            int fr = 0;

            if (!a->active || !g_sim.roids.have_sprite[a->type]) {
                continue;
            }
            if (g_sim.roids.sprite[a->type].frame_count > 0) {
                fr = (int)a->frame % g_sim.roids.sprite[a->type].frame_count;
                if (fr < 0) {
                    fr += g_sim.roids.sprite[a->type].frame_count;
                }
            }
            nov_disp_place(&g_disp.roid[di], a->x, a->y, g_disp.cam_x,
                           g_disp.cam_y, g_sim.roids.sprite[a->type].width,
                           g_sim.roids.sprite[a->type].height, fr);
        }
        nov_disp_cull(g_disp.roid, NOV_ROID_MAX, vw, win_h, 64);

        /* Slot 20: the g_sim.starfield, already wrapped above. */
        for (di = 0; di < NOV_STARFIELD_MAX; di++) {
            int sx;
            int sy;

            if (!g_sim.starfield.stars[di].active ||
                !g_sim.starfield.has_sprite) {
                continue;
            }
            nov_starfield_screen_pos(&g_sim.starfield, di, vw, win_h,
                                     g_sim.player.body.x, g_sim.player.body.y,
                                     &sx, &sy);
            g_disp.star[di].visible = 1;
            g_disp.star[di].x = sx;
            g_disp.star[di].y = sy;
            g_disp.star[di].frame = g_sim.starfield.stars[di].frame;
            nov_disp_shade(&g_disp.star[di], level);
        }
    }
    nov_profile_end(4);

    nov_profile_begin(3); /* Traffic */
    nov_traffic_set_bits(&g_sim.traffic, &g_sim.pilot.bits);
    nov_traffic_set_player_info(&g_sim.traffic, &govts,
                                g_sim.player.cls.strength,
                                base_ship_strength);
    /*
     * ModVal 0x1000, "area cloak - ships in formation with a ship
     * carrying this cloaking device will also be cloaked". The pilot's
     * escorts are the pilot's formation, so they go under with them —
     * and they go under free, without a device of their own and without
     * paying anybody's drain.
     */
    {
        int area = g_sim.vitals.has_cloak &&
                   ((unsigned)g_sim.vitals.cloak_mod_val & NOV_CLOAK_AREA) != 0 &&
                   nov_player_cloaked(&g_sim.vitals);
        int ai;

        for (ai = 0; ai < NOV_MAX_NPCS; ai++) {
            nov_npc *an = &g_sim.traffic.npcs[ai];

            an->cloak_forced = (area && an->alive && an->role == 1) ? 1 : 0;
        }
    }
    nov_traffic_step_v(&g_sim.traffic, dt, g_sim.world.width,
                       g_sim.world.height, g_sim.player.body.x,
                       g_sim.player.body.y, g_sim.player.body.heading_deg,
                       g_sim.player.body.vx, g_sim.player.body.vy, &store);
    /* Shots resolve after the AI has decided (PE frame order). */
    nov_combat_step(&g_sim.combat, dt);
    nov_profile_end(3);
    /* Player scoops floating cargo it flies over. */
    {
        float pd = 0.0f;
        int pi = nov_traffic_nearest_pickup(
            &g_sim.traffic, g_sim.player.body.x, g_sim.player.body.y, &pd);
        if (pi >= 0 && pd < 40.0f) {
            const nov_pickup *pk = &g_sim.traffic.pickups[pi];
            int free_hold = nov_pilot_cargo_free(&g_sim.pilot);
            int got = pk->tons;

            /*
             * Bible röid YieldQty: a resource box is granted
             * "when a scoop-equipped ship runs over it" — an
             * asteroid box needs ModType 31. Jettisoned cargo
             * does not.
             */
            if (pk->from_asteroid && !g_sim.pilot.has_mining_scoop) {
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

                (void)nov_traffic_take_pickup(&g_sim.traffic, pi);
                g_sim.pilot.cargo[slot] += got;
                nov_log("Scooped %d tons of %s.\n", got,
                       nov_trade_name(slot));
            }
        }
    }
    /*
     * PE assistance arrival: a ship dispatched with Refuel or
     * Repair tops the g_sim.player up once it reaches them, prints
     * STR# 2002 idx 0x180 "Repairs complete", then leaves.
     */
    {
        int ai2;
        for (ai2 = 0; ai2 < NOV_MAX_NPCS; ai2++) {
            nov_npc *an = &g_sim.traffic.npcs[ai2];
            float adx;
            float ady;
            if (!an->alive || !an->assist_target) {
                continue;
            }
            adx = an->body.x - g_sim.player.body.x;
            ady = an->body.y - g_sim.player.body.y;
            if (adx * adx + ady * ady > 160.0f * 160.0f) {
                continue;
            }
            if (an->ai_order == NOV_AIO_REPAIR) {
                /* PE tops armour up until not disabled. */
                float need = g_sim.vitals.max_armor *
                             nov_ship_disable_armor_frac(&g_sim.player.cls);
                char msg[120];
                if (g_sim.vitals.armor < need) {
                    g_sim.vitals.armor = need + 1.0f;
                }
                g_sim.vitals.alive = 1;
                if (nov_strl_get_one(&store, 2002, 0x180, msg,
                                     sizeof(msg)) == NOV_OK) {
                    char line[220];

                    snprintf(line, sizeof(line), "%s: %s", an->name, msg);
                    nov_message_post(line);
                }
            } else {
                int add = g_sim.vitals.max_fuel - g_sim.vitals.fuel;
                if (add > 0) {
                    g_sim.vitals.fuel = g_sim.vitals.max_fuel;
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
     * Centred on the SYSTEM, not the g_sim.player — g_sim.player-centred
     * reaping despawned docked ships the moment the g_sim.player flew
     * off, and never collected leavers while the g_sim.player was
     * parked next to them.
     */
    (void)nov_traffic_hyper_churn(&g_sim.traffic, &store, g_sim.world.syst.id,
                                  g_sim.world.width * 0.5f,
                                  g_sim.world.height * 0.5f, dt,
                                  18.0f, 8, &g_tick.traffic_arrival);
    /* Whole fleets drop in far less often than single traders. */
    g_tick.fleet += dt;
    if (g_tick.fleet >= 90.0f) {
        g_tick.fleet = 0.0f;
        if (flets.count > 0 && nov_rnd(3) == 0) {
            spawn_fleet(&g_sim.traffic, &store, &g_sim.world, &govts, &flets,
                        &ranks, &g_sim.pilot.bits, g_sim.pilot.legal,
                        g_sim.player.body.x, g_sim.player.body.y);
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
                if (g_sim.traffic.npcs[hi].alive &&
                    g_sim.traffic.npcs[hi].is_hector) {
                    have = 1;
                    break;
                }
            }
            if (have) {
                continue;
            }
            odds = g_sim.cal.day < 15   ? 25000
                   : g_sim.cal.day < 30 ? 10000
                   : g_sim.cal.day < 60 ? 4000
                                  : 500;
            if (nov_rnd(odds) != 0) {
                continue;
            }
            {
                int mult = g_sim.cal.day > 90   ? 5
                           : g_sim.cal.day > 60 ? 3
                           : g_sim.cal.day > 40 ? 2
                                          : 1;
                float ang = (float)nov_rnd(360) *
                            (float)(M_PI / 180.0);
                float dist = 500.0f + (float)nov_rnd(300);
                nov_i16 hship = hector_ship_id(&store, g_sim.player.id);
                if (nov_traffic_spawn_hector(
                        &g_sim.traffic, &store, hship,
                        g_sim.player.body.x + sinf(ang) * dist,
                        g_sim.player.body.y - cosf(ang) * dist,
                        mult) >= 0) {
                    if (g_sim.cal.day >= 30) {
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
    /*
     * Point defence runs before the hit pass, so a missile shot down
     * this frame never lands. PE FUN_0043a310 is one ship's pass and the
     * frame runs it for everybody; the pools it looks through are every
     * combatant's but the defender's own.
     */
    {
        nov_combat *pools[NOV_MAX_NPCS + 1];
        int np = 0;
        int pi;

        pools[np++] = &g_sim.combat;
        for (pi = 0; pi < NOV_MAX_NPCS && np < (int)(sizeof pools /
                                                     sizeof pools[0]); pi++) {
            if (g_sim.traffic.npcs[pi].alive) {
                pools[np++] = &g_sim.traffic.npcs[pi].combat;
            }
        }
        /*
         * Whoever is hidden cannot shoot, so the pools learn about it
         * before anything this frame asks them to fire.
         */
        nov_combat_set_cloaked(&g_sim.combat,
                               nov_player_cloaked(&g_sim.vitals));
        nov_combat_set_ionized(&g_sim.combat,
                               nov_ion_full(g_sim.vitals.ion,
                                            g_sim.vitals.ionize_max));
        for (pi = 0; pi < NOV_MAX_NPCS; pi++) {
            nov_npc *pn = &g_sim.traffic.npcs[pi];

            nov_combat_set_cloaked(&pn->combat,
                                   pn->alive ? nov_npc_cloaked(pn) : 0);
            nov_combat_set_ionized(
                &pn->combat,
                pn->alive &&
                    nov_ion_full(pn->ion, (int)pn->cls.ionize_max));
        }

        /*
         * The ships point defence may shoot at when nothing is incoming.
         * Built once and shared: the hostility answer differs per
         * defender only in that a ship is never hostile to itself, which
         * the scan already handles by position.
         */
        static nov_pd_ship pdships[NOV_MAX_NPCS];
        int ns = 0;

        for (pi = 0; pi < NOV_MAX_NPCS; pi++) {
            nov_npc *pn = &g_sim.traffic.npcs[pi];

            pdships[ns].cls = &pn->cls;
            pdships[ns].x = pn->body.x;
            pdships[ns].y = pn->body.y;
            pdships[ns].alive = pn->alive;
            pdships[ns].disabled = nov_npc_is_disabled(pn);
            pdships[ns].hostile = pn->fof == NOV_FOF_HOSTILE;
            ns++;
        }
        if (g_sim.vitals.alive) {
            int pdslot = -1;
            float pdbear = 0.0f;

            if (nov_pd_run(&g_sim.combat, &g_sim.player.cls,
                           NOV_TEAM_PLAYER, g_sim.player.body.x,
                           g_sim.player.body.y,
                           g_sim.player.body.heading_deg,
                           nov_player_cloaked(&g_sim.vitals), pools, np,
                           pdships, ns, &pdslot, &pdbear) == 1 &&
                pdslot >= 0) {
                (void)nov_combat_fire_aimed(
                    &g_sim.combat, &g_sim.player.cls, &g_sim.player.shan,
                    pdslot, g_sim.player.body.x, g_sim.player.body.y,
                    g_sim.player.body.heading_deg, g_sim.player.body.vx,
                    g_sim.player.body.vy, NOV_TEAM_PLAYER, pdbear, 1);
            }
        }
        for (pi = 0; pi < NOV_MAX_NPCS; pi++) {
            nov_npc *pn = &g_sim.traffic.npcs[pi];
            int pdslot = -1;
            float pdbear = 0.0f;
            int team;

            if (!pn->alive) {
                continue;
            }
            team = pn->role == 1 ? NOV_TEAM_PLAYER : NOV_TEAM_ENEMY;
            /* Its own entry is never a target: it is not hostile to itself. */
            pdships[pi].hostile = 0;
            if (nov_pd_run(&pn->combat, &pn->cls, team, pn->body.x,
                           pn->body.y, pn->body.heading_deg,
                           nov_npc_cloaked(pn), pools, np, pdships, ns,
                           &pdslot, &pdbear) == 1 &&
                pdslot >= 0) {
                (void)nov_combat_fire_aimed(
                    &pn->combat, &pn->cls, &pn->shan, pdslot, pn->body.x,
                    pn->body.y, pn->body.heading_deg, pn->body.vx,
                    pn->body.vy, team, pdbear, 1);
            }
            pdships[pi].hostile = pn->fof == NOV_FOF_HOSTILE;
        }
        /* And the rounds already in flight meet what they were sent at. */
        (void)nov_pd_resolve(pools, np, &g_sim.traffic, &store);
    }

    (void)nov_traffic_apply_hits(&g_sim.traffic, &g_sim.combat, &store,
                                 &g_sim.vitals, g_sim.player.body.x,
                                 g_sim.player.body.y);
    /*
     * PE ApplyShotDamage → FUN_00466fc0: kills and disables the
     * g_sim.player causes update the per-system g_sim.legal record, which
     * spreads to allies/enemies (docs/re/g_sim.legal-record.md).
     */
    if (g_sim.traffic.crime_count > 0) {
        int ci;
        for (ci = 0; ci < g_sim.traffic.crime_count; ci++) {
            nov_i16 vg = g_sim.traffic.crimes[ci].victim_govt;
            const nov_govt *vgv =
                vg >= 128 ? nov_govt_get(&govts, vg) : NULL;
            int no_record =
                vgv != NULL && (vgv->flags & NOV_GOVT_NO_RECORD) != 0u;

            (void)nov_legal_apply(&g_sim.legal, &legal_map, &govts,
                                  g_sim.world.syst.id, vg,
                                  g_sim.traffic.crimes[ci].crime);
            /*
             * The same crime can cost a rank (PE 00466fc0's rank half):
             * flag 0x0040 revokes on any crime, 0x0004 on disabling or
             * destroying an affiliated ship. A no-record government's
             * crime revokes nothing.
             */
            nov_rank_on_crime(&ranks, g_sim.traffic.crimes[ci].crime, 0,
                              no_record);
        }
        nov_traffic_clear_crimes(&g_sim.traffic);
        /* Existing gates read g_sim.pilot.legal for the current system. */
        g_sim.pilot.legal = nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
        nov_log("Legal record in %s: %d\n", g_sim.world.syst.name,
               g_sim.pilot.legal);
    }
    {
        /* PE post-knockback clamp cap: GetMaxSpeed ×1.5 (×1.8 AB). */
        float knock_cap = 0.0f;
        nov_ship_motion_params(&g_sim.player.cls, &knock_cap, NULL, NULL);
        knock_cap *= NOV_PLAYER_SPEED_BONUS *
                     (g_player_acc.afterburning ? NOV_AFTERBURN_SPEED_MULT
                                                : 1.0f);
        /*
         * Stellars with a Weapon shoot back (PE 0042d890). They
         * only bother when the g_sim.player's standing makes them
         * hostile — or, with Flags2 0x0200, once a demand for
         * tribute has provoked them.
         */
        {
            int si3;

            (void)nov_world_stellar_fire(
                &g_sim.world, dt, g_sim.player.body.x, g_sim.player.body.y,
                g_sim.vitals.alive && g_sim.pilot.legal < 0);
            for (si3 = 0; si3 < g_sim.world.stellar_count; si3++) {
                nov_stellar *ws = &g_sim.world.stellars[si3];

                if (!ws->has_weapon) {
                    continue;
                }
                nov_combat_step(&ws->combat, dt);
                if (nov_traffic_apply_combat_hits_player(
                        &g_sim.traffic, &ws->combat, NULL, ws->spob.name, 0,
                        1, 0,
                        &g_sim.vitals, g_sim.player.body.x,
                        g_sim.player.body.y, &g_sim.player.body.vx,
                        &g_sim.player.body.vy, (float)g_sim.player.cls.mass,
                        knock_cap, &store)) {
                    player_destroyed();
                }
            }
        }
        /*
         * PE hyper-countdown knockback suppression: while a jump is
         * spinning up, a hit still damages but must not shove the player
         * off the departure vector. Passing NULL velocity pointers
         * suppresses every knockback and tractor nudge for the frame.
         */
        float *kvx = g_sim.hyper_state.active ? NULL : &g_sim.player.body.vx;
        float *kvy = g_sim.hyper_state.active ? NULL : &g_sim.player.body.vy;

        if (nov_traffic_apply_hits_player(
                &g_sim.traffic, &g_sim.vitals, g_sim.player.body.x,
                g_sim.player.body.y, kvx, kvy,
                (float)g_sim.player.cls.mass, knock_cap, &store)) {
            player_destroyed();
        }
    }
    {
        nov_misn_world mw;
        /* Bible g_sim.combat rating tracks kills; g_sim.legal +1 per new
         * kill (MVP). */
        if (g_sim.traffic.kill_count > g_sim.pilot.combat_rating) {
            int dk =
                g_sim.traffic.kill_count - g_sim.pilot.combat_rating;
            g_sim.pilot.combat_rating = g_sim.traffic.kill_count;
            g_sim.pilot.legal += dk;
        }
        /* Keep the lifetime strength sum with the g_sim.pilot, not the
         * pool. */
        if (g_sim.traffic.rating_points > g_sim.pilot.rating_points) {
            g_sim.pilot.rating_points = g_sim.traffic.rating_points;
        }
        nov_misn_world_init(&mw, &store, g_sim.world.syst.id, 0,
                            &g_sim.cal);
        mw.ranks = &ranks;
        mw.legal = &g_sim.legal;
        mw.legal_map = &legal_map;
        mw.govts = &govts;
        /*
         * PE slot 10, FUN_00443760: sixteen calls to FUN_00443c60, one
         * per mission slot, each checking that slot's ship goal and
         * logging "mission ship goal complete". frame-order.md had it
         * down as tiny with no counterpart; it is the goal tick, and
         * this is ours.
         */
        nov_misn_update_special_goals(&g_sim.missions, &g_sim.traffic,
                                      &g_sim.pilot, &mw);
    }
}

/*
 * The player has been destroyed. Nova does not respawn you: a strict
 * pilot is dead for good, and an ordinary one reopens the pilot file
 * and resumes from the last save. Either way we leave space for the
 * main screen rather than handing back a repaired ship.
 *
 * PE: none — the state change under the PE's own death modal.
 */
static void player_destroyed(void)
{
    int final = player_died(&g_sim.pilot, &store);

    /*
     * A strict death has to reach the disk or it never happened: the PE
     * writes the pilot file from its death tail only under strict play
     * (0044d371, gated on DAT_00596d2f, calls 004c7db0 at 0044da30), so
     * reopening the file finds the pilot dead. An ordinary pilot is NOT
     * saved — resuming from the last takeoff save is the whole point.
     */
    if (final && autosave_pilot(&g_sim, &store) != NOV_OK) {
        printf("Autosave failed: %s\n", pilot_file);
    }
    g_sim.vitals.alive = 0;
    mode = MODE_MENU;
}

/* MODE_MENU frame: splash / main screen art, dialogs, present. */
