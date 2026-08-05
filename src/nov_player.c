/*
 * The player's frame (PE UpdatePlayer 0044aa70): input, afterburner,
 * physics, hyperspace departure, vitals recharge and fuel regeneration,
 * in the PE's order. Works through the player_frame bundle on purpose: it
 * takes what it needs as arguments, so a caller other than the game can
 * supply them.
 *
 * The bundle is now the whole story. This header used to say the file did
 * not see the app globals — it did, through four hand-written externs and
 * one reach into the rank table via nov_app.h, all of which bypassed the
 * bundle entirely. Those come through pf now. The file still includes
 * nov_app.h for the types, so aliases of state that is also global are
 * named apart from it rather than shadowing. App layer only.
 */
#include "nov_app.h"
#include "nov_ai_move.h"
#include "nov_ion.h"

#include <stdio.h>
#include <math.h>

/*
 * Is the key bound to `a` held down? The binding table stores keycodes;
 * SDL's held-key state is indexed by scancode, so this converts.
 *
 * PE: none — SDL glue. PE's binding globals are set-1 scancodes already
 * and index its own pressed-key array (FUN_004f1900, docs/re/keys.md), so
 * there is nothing to convert there.
 */
static int held(const Uint8 *state, const nov_keymap *km, nov_key_action a)
{
    int code;
    SDL_Scancode sc;

    if (state == NULL || km == NULL) {
        return 0;
    }
    code = km->key[a];
    if (code == 0) {
        return 0; /* deliberately unbound */
    }
    sc = SDL_GetScancodeFromKey((SDL_Keycode)code);
    return (sc != SDL_SCANCODE_UNKNOWN && state[sc]) ? 1 : 0;
}



/*
 * The player's whole frame: held controls, the turn-toward override,
 * afterburner drain, ionization decay, physics, the hyperspace departure
 * and its arrival work, vitals recharge, fuel regeneration, the landing
 * dwell and weapon fire — in that order.
 *
 * PE: FUN_0044aa70 [UpdatePlayer] — subset, and the classification is
 * honest rather than modest: this is a several-hundred-line routine with
 * a 0x29c stack frame that Ghidra declines to decompile, so a
 * statement-by-statement match cannot be claimed for it. Its opening,
 * read from the listing:
 *
 *   0044aa81 MOV byte ptr [0x007354ab],0x0
 *   0044aa88 CMP byte ptr [0x005914d8],0x0 / JNZ 0044ab7c
 *   0044aa95 CMP byte ptr [0x005914e0],0x0 / JNZ 0044ab7c
 *   0044aaa2 CMP byte ptr [0x00596d3c],0x0 / JNZ 0044ab7c
 *
 * An earlier pass read those three tests as skipping the whole
 * control-handling body. They do not: 0044ab7c is where the ship-target
 * handling starts, so what they skip is only the hyperspace gamma-flash
 * block at 0044aaaf..0044ab7b, which this function now carries (see the
 * bookkeeping below). DAT_005914e0 is the Hyperspace Effects pref
 * (inverted), DAT_005914d8 a second prefs-file byte the engine does not
 * keep, and DAT_00596d3c the keys-disabled flag nov_keys_gate_allows
 * models as a pure predicate.
 */
void update_player(player_frame *pf)
{
    const Uint8 *keys = pf->keys;
    const nov_keymap *km = pf->km;
    game_ship *player = pf->player;
    nov_player_vitals *vitals = pf->vitals;
    nov_pilot *pilot = pf->pilot;
    nov_combat *combat = pf->combat;
    nov_world *world = pf->world;
    nov_traffic *traffic = pf->traffic;
    const nov_store *store = pf->store;
    float dt = pf->dt;
    nov_calendar *cal = pf->cal;
    nov_misn_log *missions = pf->missions;
    nov_escort_fleet *escorts = pf->escorts;
    nov_legal *lg = pf->legal;
    nov_hyper *hyper_state = pf->hyper_state;
    hyper_dests *hyper = pf->hyper;
    nov_galaxy *galaxy = pf->galaxy;
    const nov_nebu_set *nebulae = pf->nebulae;
    const nov_nebu **active_nebu = pf->active_nebu;
    SDL_Renderer *ren = pf->render.ren;
    SDL_Texture **nebu_tex = pf->render.nebu_tex;
    int *nebu_w = pf->render.nebu_w;
    int *nebu_h = pf->render.nebu_h;
    SDL_Texture **tex = pf->render.tex;
    int *last_frame = pf->render.last_frame;
    int *fire_primary = &pf->acc->fire_primary;
    int *fire_secondary = &pf->acc->fire_secondary;
    int *afterburning = &pf->acc->afterburning;
    float *ab_drain = &pf->acc->ab_drain;
    float *fuel_regen_accum = &pf->acc->fuel_regen_accum;
    int *fuel_tenths = &pf->acc->fuel_tenths;
    float *land_dwell = &pf->acc->land_dwell;
    /*
     * These came through hand-written externs until the bundle carried
     * them. Named apart from the globals they replace, because this file
     * does include the app header and an alias of the same name would
     * shadow — which is the trap the aliases below were meant to avoid.
     */
    const nov_rank_table *rank_tbl = pf->ranks;
    nov_cron_table *cron_tbl = pf->crons;
    nov_oops_table *oops_tbl = pf->oopses;
    nov_map_state *map = pf->map;
    int *multi_jump_left = pf->multi_jump_left;
    float *reinforce_cooldown = pf->reinforce_cooldown;
    int *reinforce_blocked = pf->reinforce_blocked;
    float *hyper_flash = pf->hyper_flash;
    int *jump_flash = pf->jump_flash;

    /*
     * Hyperspace gamma-flash bookkeeping — the first thing UpdatePlayer
     * does. While a jump is running (ship +0x50 > 0, our active flag)
     * the stored level (PE DAT_007354a0) is folded into 0..100 — the
     * idle marker -1 becomes 0 (0044abd1), anything past 100 is pulled
     * back to 100 (0044abe0) — and the truncated value goes to the
     * per-frame screen-gamma setter; our draw layer reads the variable
     * instead, that setter (FUN_00467e60) being a bare RET in the
     * Windows PE. The first frame with no jump running restores the
     * gamma instantly — FUN_00467d60(100, 0) — and parks the marker at
     * -1 (0044ab67). The whole block sits behind the "Hyperspace
     * Effects" pref (DAT_005914e0 checked at 0044aa95; DAT_005914d8 and
     * the keys-disabled byte 00596d3c gate it too, neither of which the
     * engine keeps).
     *
     * PE: 0044aa81..0044ab7b, inside FUN_0044aa70 [UpdatePlayer] —
     * close; the level's visible meaning (percent toward white) is
     * inferred, the Windows PE's setter being a stub.
     */
    if (hyper_flash != NULL && pf->hyper_fx) {
        if (pf->hyper_state != NULL && pf->hyper_state->active) {
            if (*hyper_flash < 0.0f) {
                *hyper_flash = 0.0f;
            }
            if (*hyper_flash > NOV_HYPER_FLASH_MAX) {
                *hyper_flash = NOV_HYPER_FLASH_MAX;
            }
        } else if (*hyper_flash >= 0.0f) {
            *hyper_flash = -1.0f;
        }
    }

            keys = SDL_GetKeyboardState(NULL);
            player->body.turn = 0;
            player->body.thrust = 0;
            /*
             * Held controls go through the binding table (nov_keys), so a
             * remap in the Key Settings dialog actually takes effect —
             * these are read as scancodes rather than through the event
             * switch, so they need looking up rather than canonicalising.
             * The bound key is the ONLY key, as in the PE: the old fixed
             * alternates (WASD arrows both live, RShift/X as extra
             * secondary triggers) are gone with the switch to the PE's
             * own defaults.
             */
            if (held(keys, km, NOV_KEY_LEFT)) {
                player->body.turn -= 1;
            }
            if (held(keys, km, NOV_KEY_RIGHT)) {
                player->body.turn += 1;
            }
            /*
             * PE 0044c0b1: while the turn-toward key is held the frame
             * steers to face the selection — the targeted ship, or the
             * selected stellar when no ship is targeted. Held, not a
             * one-shot, so releasing it simply hands control back.
             * Steering by hand wins while it is held.
             */
            pf->acc->turn_to = -1.0f;
            if (held(keys, km, NOV_KEY_TURN_TO)) {
                float tx = 0.0f;
                float ty = 0.0f;
                int have = 0;

                if (pf->target >= 0 && pf->target < NOV_MAX_NPCS &&
                    traffic->npcs[pf->target].alive) {
                    tx = traffic->npcs[pf->target].body.x;
                    ty = traffic->npcs[pf->target].body.y;
                    have = 1;
                } else if (pf->stellar_target >= 0 &&
                           pf->stellar_target < world->stellar_count) {
                    tx = world->stellars[pf->stellar_target].wx;
                    ty = world->stellars[pf->stellar_target].wy;
                    have = 1;
                }
                if (have) {
                    float deg = atan2f(tx - player->body.x,
                                       -(ty - player->body.y)) *
                                (float)(180.0 / M_PI);

                    while (deg < 0.0f) {
                        deg += 360.0f;
                    }
                    pf->acc->turn_to = deg;
                }
            }
            if (player->body.turn == 0 && pf->acc->turn_to >= 0.0f) {
                float turn_dps = 30.0f;

                nov_ship_motion_params(&player->cls, NULL, NULL, &turn_dps);
                (void)nov_ai_face(&player->body, pf->acc->turn_to, turn_dps,
                                  dt, 0.0f);
            }
            if (held(keys, km, NOV_KEY_THRUST)) {
                player->body.thrust += 1;
            }
            if (held(keys, km, NOV_KEY_REVERSE)) {
                player->body.thrust -= 1;
            }
            /* Hold-to-fire for primary/secondary. */
            if (held(keys, km, NOV_KEY_FIRE)) {
                (*fire_primary) = 1;
            }
            if (held(keys, km, NOV_KEY_SECONDARY)) {
                (*fire_secondary) = 1;
            }
            /*
             * PE 0044c92e: with a jump running, the turn keys are not read
             * at all — the steer override owns the heading for the whole
             * departure. Thrust likewise: phase 1 does its own retro-burn.
             */
            if (hyper_state->active) {
                player->body.turn = 0;
                player->body.thrust = 0;
            }

            /*
             * Afterburner (docs/re/afterburner.md): key held + burner outfit
             * + fuel ≥ one tick of drain → thrust target ×1.8, drain
             * ModVal units/sec. PE gates on hyper spin-up / control loss;
             * engine equivalent is MODE_SPACE-only input.
             */
            (*afterburning) = 0;
            if (held(keys, km, NOV_KEY_AFTERBURNER) &&
                player->body.thrust > 0) {
                int ab_rate = nov_pilot_afterburn_rate(pilot, store);
                if (ab_rate > 0 &&
                    (float)vitals->fuel >= (float)ab_rate * dt) {
                    (*afterburning) = 1;
                    (*ab_drain) += (float)ab_rate * dt;
                    while ((*ab_drain) >= 1.0f && vitals->fuel > 0) {
                        vitals->fuel -= 1;
                        (*ab_drain) -= 1.0f;
                    }
                }
            }
            /*
             * Ionization bleeds off at the hull's Deionize rate (plus any
             * ModType 39 dissipator) and, while it lasts, leaves the ship
             * "nearly immobilized" — the same factor NPCs get.
             */
            /*
             * Bible ModType 39 adds deionization on the same 100-per-point
             * scale, and 40 adds ionization capacity. Folded in each frame
             * so a refit takes effect immediately.
             */
            vitals->ionize_max =
                (int)player->cls.ionize_max + pilot->ion_capacity;
            vitals->deionize =
                (player->cls.deionize > 0 ? (int)player->cls.deionize : 100) +
                pilot->ion_dissipate;
            vitals->ion = nov_ion_decay(vitals->ion, vitals->deionize, dt);
            /*
             * The cloak, from whichever ModType 17 device is aboard.
             * Refreshed each frame for the same reason the ion figures
             * are: a refit takes effect at once.
             */
            vitals->has_cloak = pilot->cloak_mod_val != 0;
            vitals->cloak_mod_val = pilot->cloak_mod_val;
            vitals->cloak_fuel_drain =
                nov_outf_cloak_fuel_drain((nov_i16)pilot->cloak_mod_val);
            vitals->cloak_shield_drain =
                nov_outf_cloak_shield_drain((nov_i16)pilot->cloak_mod_val);
            nov_player_cloak_step(vitals, dt);
            /* PE GetMaxSpeed: player ×1.5 (strict play off), AB ×1.8 on top.
             */
            nov_body_step_boost(&player->body, &player->cls, dt,
                                NOV_PLAYER_SPEED_BONUS *
                                    ((*afterburning) ? NOV_AFTERBURN_SPEED_MULT
                                                  : 1.0f) *
                                    nov_ion_mobility(vitals->ion,
                                                     vitals->ionize_max));
            nov_body_wrap(&player->body, world->width, world->height);
            /*
             * Hyperspace departure. PE FUN_0044aa70 runs this alongside the
             * normal physics: braking and alignment first, then a stretch
             * that advances the POSITION by up to 50 px/frame until the
             * warp-up sound ends. Being disabled kills a running jump.
             */
            if (hyper_state->active) {
                if (!vitals->alive) {
                    nov_hyper_cancel(hyper_state);
                    printf("Hyperspace jump aborted.\n");
                } else {
                    float ms = 0.0f;
                    float ac = 0.0f;
                    float tr = 0.0f;
                    float dest_head;
                    nov_hyper_status hs;
                    nov_i16 dst = hyper_state->dest_id;
                    float gx = 0.0f;
                    float gy = 0.0f;

                    nov_ship_motion_params(&player->cls, &ms, &ac, &tr);
                    ms *= NOV_PLAYER_SPEED_BONUS;
                    {
                        int gi = nov_galaxy_find(galaxy, dst);
                        if (gi >= 0) {
                            gx = (float)galaxy->sys[gi].gx;
                            gy = (float)galaxy->sys[gi].gy;
                        }
                    }
                    dest_head = nov_hyper_map_heading(
                        (float)world->syst.galaxy_x,
                        (float)world->syst.galaxy_y, gx, gy);
                    hs = nov_hyper_step(
                        hyper_state, &player->body, dt, dest_head,
                        nov_hyper_jump_speed(player->cls.flags), ms, ac, tr,
                        nov_hyper_has_fast_jump(player->cls.flags2,
                                                pilot->has_fastjump));
                    /*
                     * The departure flash level is stored from the same
                     * frame's stretch advance, and only while the pref is
                     * on (PE 0044cf34) and the advance has crossed zero.
                     * The x2 selector carries the one-frame skew the
                     * advance itself already has.
                     *
                     * PE: 004505e0 store into DAT_007354a0 — match.
                     */
                    if (hs == NOV_HYPER_JUMPING && hyper_flash != NULL &&
                        pf->hyper_fx) {
                        float lvl;

                        if (nov_hyper_flash_level(
                                hyper_state->ticks,
                                nov_hyper_jump_speed(player->cls.flags),
                                hyper_state->x2, &lvl)) {
                            *hyper_flash = lvl;
                        }
                    }
                    if (hs == NOV_HYPER_ARRIVED) {
                        nov_hyper_cancel(hyper_state);
                        if (do_hyper_jump(player, world, combat, traffic,
                                          vitals, pilot, store, nebulae,
                                          active_nebu, ren, nebu_tex,
                                          nebu_w, nebu_h, dst) == NOV_OK) {
                            /*
                             * The arrival white frame: the PE's arrival
                             * work sets its erase colour to solid white
                             * (48-bit ffff/ffff/ffff at 00575ad0), fills
                             * the window frame, restores the colour and
                             * presents — one all-white frame between the
                             * two systems. The CE build gates the colour
                             * behind the Hyperspace Effects pref (hook
                             * 00872384 at 0044f729).
                             *
                             * PE: 0044f717..0044f74e, inside the arrival
                             * worker FUN_0044f3d0 — close; latched here
                             * and painted by the next world_frame rather
                             * than presented synchronously.
                             */
                            if (jump_flash != NULL && pf->hyper_fx) {
                                *jump_flash = 1;
                            }
                            after_hyper_calendar(missions, cal, pilot,
                                                 store, world->syst.id);
                            pilot->legal =
                                nov_legal_get(lg, world->syst.id);
                            respawn_system_traffic(traffic, store,
                                                   world->syst.id,
                                                   player->body.x,
                                                   player->body.y);
                            respawn_escorts(escorts, traffic, store,
                                            player->body.x, player->body.y,
                                            pilot->strict);
                            respawn_mission_specials(missions, traffic,
                                                     store, world->syst.id,
                                                     player->body.x,
                                                     player->body.y);
                            nov_galaxy_visit(galaxy, world->syst.id);
                            /*
                             * Bible ModType 32 "multi-jump": "number of
                             * extra jumps to perform when the user
                             * initiates a hyperspace jump". Consume one
                             * of the allowance; the main loop chains
                             * straight into the next hop while any
                             * remain and a course is still plotted.
                             */
                            if ((*multi_jump_left) > 0) {
                                (*multi_jump_left)--;
                            }
                            /* Reinforcement state is per system. */
                            (*reinforce_cooldown) = 0.0f;
                            (*reinforce_blocked) = 0;
                            /* ModType 16 keeps the chart current. */
                            if (pilot->map_jumps > 0) {
                                (void)nov_galaxy_reveal(galaxy,
                                                        world->syst.id,
                                                        pilot->map_jumps);
                            }
                            /*
                             * Bible shïp Mass: a jump takes 1, 2 or 3 days
                             * by hull mass, adjusted by oütf ModType 22
                             * and never under one. Each day runs the full
                             * daily tick.
                             */
                            {
                                int jd = nov_ship_jump_days(
                                    (int)player->cls.mass,
                                    pilot->hyper_speed_mod);
                                int k;

                                for (k = 0; k < jd; k++) {
                                    nov_calendar_add_days(cal, 1);
                                    pilot->credits += nov_rank_daily_salary(
                                        rank_tbl, pilot->credits);
                                    if (pilot->credits < 0) {
                                        pilot->credits = 0;
                                    }
                                    (void)pay_daily_tribute(store, pilot);
                                    {
                                        nov_u32 base[2] = {0, 0};

                                        nov_port_player_contribute(
                                            store, &player->cls, pilot,
                                            rank_tbl, base);
                                        run_cron_day(cron_tbl, oops_tbl,
                                                     world, store, cal, pilot,
                                                     base[0], base[1]);
                                    }
                                }
                                printf("  jump took %d day%s\n", jd,
                                       jd == 1 ? "" : "s");
                            }
                            /*
                             * Consume this hop so the next J continues the
                             * plotted course instead of stopping here.
                             */
                            (void)nov_map_route_arrive(
                                map, world->syst.id,
                                world->syst.hyperlinks, galaxy, store);
                            hyper_dests_build(hyper, store, &world->syst);
                            /* "Jumping into the Sol system on ..." */
                            post_arrival_message(store, world->syst.name, cal,
                                                 44);
                            (*land_dwell) = 0.0f;
                            /*
                             * A headless caller passes a zeroed render
                             * bundle; there is no texture to retire and
                             * no cached frame index to invalidate.
                             */
                            if (tex != NULL && *tex != NULL) {
                                SDL_DestroyTexture(*tex);
                                *tex = NULL;
                            }
                            if (last_frame != NULL) {
                                (*last_frame) = -1;
                            }
                        }
                    }
                }
            }
            nov_player_vitals_recharge(vitals, &player->cls, dt);
            /* PE GetFuelRegen 00463b30: scoop hull / ramscoop outfits. */
            {
                float fr =
                    nov_pilot_fuel_regen_rate(pilot, store, &player->cls);
                if (fr > 0.0f && vitals->fuel < vitals->max_fuel) {
                    (*fuel_regen_accum) += fr * dt;
                    while ((*fuel_regen_accum) >= 1.0f &&
                           vitals->fuel < vitals->max_fuel) {
                        vitals->fuel += 1;
                        (*fuel_regen_accum) -= 1.0f;
                    }
                }
            }
            (void)nov_world_land_update(world, player->body.x, player->body.y,
                                        player->body.vx, player->body.vy, dt,
                                        land_dwell);

            /*
             * Player turrets aim at the nearest hostile (Bible Guidance
             * 3/4/7/8/9/10); fixed guns keep firing along the nose.
             */
            {
                float aim_bearing = 0.0f;
                int aim_have = 0;
                int ti = nov_traffic_nearest_hostile_at(
                    traffic, player->body.x, player->body.y, -1, NULL);
                if (ti >= 0) {
                    float adx = traffic->npcs[ti].body.x - player->body.x;
                    float ady = traffic->npcs[ti].body.y - player->body.y;
                    aim_bearing = atan2f(adx, -ady) * (float)(180.0 / M_PI);
                    aim_have = 1;
                }
                /* Bible AmmoType: stores come from the pilot's inventory. */
                {
                    int wi;
                    for (wi = 0; wi < NOV_SHIP_MAX_WEAPONS; wi++) {
                        if (!combat->weapons[wi].loaded) {
                            continue;
                        }
                        nov_combat_set_ammo(
                            combat, wi,
                            nov_pilot_ammo_for_weapon(
                                pilot, store, &combat->weapons[wi].def));
                    }
                }
                /*
                 * "Pressing the primary trigger key will fire all
                 * primary weapons at once" (manual, Weapon Systems). A
                 * primary weapon is any mounted weapon that does not
                 * carry Flags 0x0002 — the trigger is a property of the
                 * weapon, not of which slot it happens to sit in.
                 */
                if (*fire_primary) {
                    int pi;
                    for (pi = 0; pi < NOV_SHIP_MAX_WEAPONS; pi++) {
                        int pre;
                        if (!combat->weapons[pi].loaded ||
                            nov_weap_is_secondary(&combat->weapons[pi].def)) {
                            continue;
                        }
                        pre = nov_combat_get_ammo(combat, pi);
                        if (nov_combat_fire_aimed(
                                combat, &player->cls, &player->shan, pi,
                                player->body.x, player->body.y,
                                player->body.heading_deg, player->body.vx,
                                player->body.vy, NOV_TEAM_PLAYER,
                                aim_bearing, aim_have) > 0) {
                            int post = nov_combat_get_ammo(combat, pi);
                            play_weapon_sound(combat, pi);
                            (*fuel_tenths) +=
                                nov_combat_fuel_cost_tenths(combat, pi);
                            /* PE spends rounds from the owned ammo outfit. */
                            if (pre > 0 && post >= 0 && post < pre) {
                                (void)nov_pilot_consume_ammo(
                                    pilot, store, &combat->weapons[pi].def,
                                    pre - post);
                            }
                        }
                    }
                }
                if ((*fire_secondary) && combat->secondary >= 0) {
                    int pre = nov_combat_get_ammo(combat, combat->secondary);
                    if (nov_combat_fire_aimed(
                            combat, &player->cls, &player->shan,
                            combat->secondary, player->body.x, player->body.y,
                            player->body.heading_deg, player->body.vx,
                            player->body.vy, NOV_TEAM_PLAYER, aim_bearing,
                            aim_have) > 0) {
                        int post =
                            nov_combat_get_ammo(combat, combat->secondary);
                        play_weapon_sound(combat, combat->secondary);
                        (*fuel_tenths) += nov_combat_fuel_cost_tenths(
                            combat, combat->secondary);
                        if (pre > 0 && post >= 0 && post < pre) {
                            (void)nov_pilot_consume_ammo(
                                pilot, store,
                                &combat->weapons[combat->secondary].def,
                                pre - post);
                        }
                    }
                }
                /*
                 * AmmoType <= -1000 burns fuel per shot
                 * (abs(AmmoType+1000)/10 units).
                 */
                while ((*fuel_tenths) >= 10 && vitals->fuel > 0) {
                    vitals->fuel--;
                    (*fuel_tenths) -= 10;
                }
            }
            (*fire_primary) = 0;
            (*fire_secondary) = 0;

}
