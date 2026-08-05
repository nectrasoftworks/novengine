/*
 * novengine event handlers: the poll-loop branches that were the 5.3k-
 * line switch in main() — one handler per SDL event type, reading the
 * app state (nov_app_state.h). `return` here means what `continue`
 * meant in the loop: done with this event. App layer only.
 */
#include "nov_app.h"
#include "nov_rnd.h"
#include "nov_app_state.h"

#include "nov_bits.h"
#include "nov_board.h"
#include "nov_desc.h"
#include "nov_desc_expand.h"
#include "nov_dude.h"
#include "nov_news.h"
#include "nov_font.h"
#include "nov_hail.h"
#include "nov_intf.h"
#include "nov_pers.h"
#include "nov_plt.h"
#include "nov_trade.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Defined below, next to the rest of the boarding logic. */
static void plunder_action(int item);

/*
 * Move the hub selection, skipping the services this stellar does not
 * offer. The PE greys those buttons rather than removing them, so the
 * cursor has to step over them instead of landing on one.
 *
 * PE: none. FUN_004a0220 is the hub DRAW (seven rects, three-way paint)
 * and carries no cursor at all — the PE selects by mouse rollover
 * (FUN_0049fe10), so this keyboard cursor is an engine addition with no
 * PE counterpart to be close to.
 */
static void hub_step(int dir)
{
    int tries;

    if (g_port.hub_n <= 0) {
        return;
    }
    for (tries = 0; tries < g_port.hub_n; tries++) {
        g_port.hub_sel =
            (g_port.hub_sel + dir + g_port.hub_n) % g_port.hub_n;
        if (g_port.hub_on[g_port.hub_sel]) {
            return;
        }
    }
}

/*
 * The trade center's free hold counts the freighter escorts' capacity.
 *
 * PE: FUN_00469760 / FUN_0046a5d0 — subset, the hold-space total the
 * trade dialog shows.
 */
static int trade_free_hold(void)
{
    return nov_pilot_cargo_free_fleet(
        &g_sim.pilot, nov_escort_cargo_capacity(&g_sim.escorts, &store));
}

/*
 * The end of a successful capture, the way BoardDialog 00482940 ends
 * it. The DEFAULT is that the captured ship becomes your escort — the
 * PE stamps escort AI state, parent 0, government -1 and përs -1 onto
 * the prize and you keep flying what you arrived in. Only when the
 * prompt (FUN_00497eb0, reachable only with a hull Strength above
 * zero) said otherwise does FUN_00423fa0 move you across: the prize
 * takes a default name of its class plus three random digits 1-9, and
 * your old hull becomes the escort — unless no ship slot is free, in
 * which case the PE posts STR# 2002 305 and the transfer simply does
 * not happen.
 *
 * PE: FUN_00482940 [BoardDialog] — match, its capture arm.
 */
static void capture_finish(int take_prize)
{
    char msg[160];
    nov_i16 prize = g_port.capture_prize;
    int bi = g_port.capture_npc;

    if (!take_prize) {
        /* The prize joins the fleet; you stay where you are. */
        int cr = g_sim.pilot.credits;
        int slot = nov_escort_hire(&g_sim.escorts, &store, prize, 0, &cr);

        if (slot >= 0) {
            g_sim.pilot.credits = cr + g_sim.escorts.slots[slot].hire_cost;
            g_sim.escorts.slots[slot].hire_cost = 0;
            if (bi >= 0 && bi < NOV_MAX_NPCS) {
                snprintf(msg, sizeof(msg), "Captured %s as an escort.",
                         g_sim.traffic.npcs[bi].name);
                nov_message_post(msg);
                nov_traffic_despawn(&g_sim.traffic, bi);
            }
        }
        g_port.capture_ask = 0;
        g_port.capture_npc = -1;
        g_port.board_npc = -1;
        return;
    }

    /* Moving across. The old hull becomes the escort, or nothing moves. */
    {
        int cr = g_sim.pilot.credits;
        int slot = nov_escort_hire(&g_sim.escorts, &store, g_sim.player.id, 0,
                                   &cr);

        if (slot < 0) {
            /* STR# 2002 [305] — and the PE does NOT transfer. */
            nov_message_post("You were unable to retain your old ship "
                             "as an escort.");
            g_port.capture_ask = 0;
            g_port.capture_npc = -1;
            g_port.board_npc = -1;
            return;
        }
        g_sim.pilot.credits = cr + g_sim.escorts.slots[slot].hire_cost;
        g_sim.escorts.slots[slot].hire_cost = 0;
    }
    if (bi >= 0 && bi < NOV_MAX_NPCS) {
        snprintf(msg, sizeof(msg), "Captured %s.",
                 g_sim.traffic.npcs[bi].name);
        nov_message_post(msg);
        /*
         * The PE offers a rename with "<class name> NNN" prefilled, the
         * digits each rnd(9)+1 so a zero never appears. We stamp the
         * default; there is no text-entry surface out here yet.
         */
        snprintf(g_sim.pilot.ship_name, sizeof(g_sim.pilot.ship_name),
                 "%s %d%d%d", g_sim.traffic.npcs[bi].cls.name,
                 nov_rnd(9) + 1, nov_rnd(9) + 1, nov_rnd(9) + 1);
    }
    g_sim.player.id = prize;
    /*
     * The Bible puts a capture under the same rule as a purchase: only
     * outfits flagged 0x0004 come across. We carried the whole rack
     * onto the prize, which turned every capture into a free transfer
     * of everything you owned.
     */
    (void)nov_pilot_keep_persistent(&g_sim.pilot, &store, 0);
    if (nov_port_rebuild_ship(&g_sim.player.cls, &store, prize,
                              &g_sim.pilot) == NOV_OK) {
        nov_combat_free(&g_sim.combat);
        nov_combat_init(&g_sim.combat);
        (void)nov_combat_load_ship(&g_sim.combat, &store, &g_sim.player.cls);
        nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
        sync_status_bar_intf();
    }
    if (bi >= 0 && bi < NOV_MAX_NPCS) {
        nov_traffic_despawn(&g_sim.traffic, bi);
    }
    g_port.capture_ask = 0;
    g_port.capture_npc = -1;
    g_port.board_npc = -1;
}

/*
 * Resolve a spöb id to its name for the news line.
 *
 * PE: none — the PE indexes its resident spöb table (+0x48) directly.
 */
static const char *news_spob_name(void *user, nov_i16 spob_id)
{
    static nov_spob sp;
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    (void)user;
    if (nov_type_parse("spob", &t) != NOV_OK) {
        return NULL;
    }
    ref = nov_store_find(&store, &t, spob_id);
    if (ref == NULL) {
        return NULL;
    }
    blob = nov_store_data(&store, ref, &len);
    if (blob == NULL ||
        nov_spob_parse(&sp, spob_id, ref->name, blob, (size_t)len) != NOV_OK) {
        return NULL;
    }
    return sp.name;
}
static void trade_qty_ok(void);
static void trade_qty_close(void);
static void outfitter_checkout(void);
static void outfit_apply_buy(int qty);
static void outfit_apply_sell(int qty);
static void capture_finish(int keep_old);

/*
 * Left mouse-down, routed by mode: the star map's chrome and canvas, the
 * main screen's splash/buttons/modals, the comms and plunder dialogs, and
 * every landed screen's DITL items.
 *
 * PE: none — SDL event plumbing. PE has no single mouse handler; each of
 * its modal loops polls the cursor for itself, and the branches here cite
 * those loops (004861b0 main screen, 004a3aa0 map, 00491f30 spaceport).
 */
void app_on_mouse_down(SDL_Event ev, int win_w, int win_h)
{
    /* The capture prompt is modal over the flight view. */
    if (g_port.capture_ask) {
        int ox;
        int oy;
        int hit;

        dialog_origin(&trade_qty_dlg, win_w, win_h, &ox, &oy);
        hit = nov_dialog_hit(&trade_qty_dlg, ev.button.x - ox,
                             ev.button.y - oy);
        if (hit >= 0) {
            int act = nov_dialog_click(&trade_qty_dlg, hit,
                                       ev.button.x - ox, ev.button.y - oy,
                                       DLG_LIST_ROW_H);
            if (act == NOV_DLG_ACT_OK) {
                capture_finish(1);
            } else if (act == NOV_DLG_ACT_CANCEL) {
                capture_finish(0);
            }
        }
        return;
    }
    /* The trade amount prompt is modal over the trade center. */
    if (mode == MODE_LANDED && trade_qty_open) {
        int ox;
        int oy;
        int hit;

        dialog_origin(&trade_qty_dlg, win_w, win_h, &ox, &oy);
        hit = nov_dialog_hit(&trade_qty_dlg, ev.button.x - ox,
                             ev.button.y - oy);
        if (hit >= 0) {
            int act = nov_dialog_click(&trade_qty_dlg, hit,
                                       ev.button.x - ox, ev.button.y - oy,
                                       DLG_LIST_ROW_H);
            if (act == NOV_DLG_ACT_OK) {
                trade_qty_ok();
            } else if (act == NOV_DLG_ACT_CANCEL) {
                trade_qty_close();
            }
        }
        return;
    }
    /*
     * Star map: buttons first, then a click on the canvas
     * selects the nearest system within the PE's 20x20 hit box.
     * Shift-click appends to the route instead.
     */
    if (mode == MODE_MAP && map_find_open) {
        int ox;
        int oy;
        int hit;

        dialog_origin(&map_find_dlg, win_w, win_h, &ox, &oy);
        hit = nov_dialog_hit(&map_find_dlg, ev.button.x - ox,
                             ev.button.y - oy);
        if (hit >= 0) {
            int act = nov_dialog_click(&map_find_dlg, hit,
                                       ev.button.x - ox,
                                       ev.button.y - oy,
                                       DLG_LIST_ROW_H);
            if (act == NOV_DLG_ACT_OK) {
                map_find_apply(&map, &galaxy, map_find_text,
                               g_sim.world.syst.hyperlinks);
                map_find_open = 0;
                SDL_StopTextInput();
            } else if (act == NOV_DLG_ACT_CANCEL) {
                map_find_open = 0;
                SDL_StopTextInput();
            }
        }
        return;
    }
    if (mode == MODE_MAP) {
        int mx = ev.button.x;
        int my = ev.button.y;
        int item = nov_port_dlg_hit(&pui.map, mx, my);
        int handled = 1;

        switch (item) {
        case NOV_MAP_ITEM_DONE:
            if (map.gate_mode) {
                /*
                 * PE: nav mode 4 with a destination teleports
                 * through the gate; anything else just closes.
                 */
                nov_i16 gdst =
                    (map.nav_mode == NOV_NAV_HYPERGATE)
                        ? (nov_i16)map.nav_index
                        : (nov_i16)-1;

                nov_map_gate_end(&map);
                mode = MODE_SPACE;
                if (gdst >= 0 &&
                    do_hyper_jump(&g_sim.player, &g_sim.world, &g_sim.combat,
                                  &g_sim.traffic, &g_sim.vitals, &g_sim.pilot,
                                  &store,
                                  &nebulae, &g_sim.active_nebu, ren,
                                  &nebu_tex, &nebu_w, &nebu_h,
                                  gdst) == NOV_OK) {
                    /*
                     * The gate transit paints one white frame, exactly
                     * like a hyperspace arrival (white erase colour,
                     * fill, present, colour back), behind the same
                     * Hyperspace Effects pref.
                     *
                     * PE: 00456755..00456791, inside HypergateUse
                     * FUN_00456480, with the CE pref hook 00872384 at
                     * 00456767 — close (latched, not presented inline).
                     */
                    if (g_prefs_hyper_fx) {
                        g_disp.jump_flash = 1;
                    }
                    after_hyper_calendar(&g_sim.missions, &g_sim.cal,
                                         &g_sim.pilot, &store,
                                         g_sim.world.syst.id);
                    g_sim.pilot.legal =
                        nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
                    /*
                     * PE FUN_0041ba80 scatters the fill around the SYSTEM
                     * ORIGIN, not the player — the ±750 box belongs to the
                     * system.
                     */
                    respawn_system_traffic(&g_sim.traffic, &store,
                                           g_sim.world.syst.id,
                                           g_sim.world.origin_x,
                                           g_sim.world.origin_y);
                    respawn_escorts(&g_sim.escorts, &g_sim.traffic, &store,
                                    g_sim.player.body.x, g_sim.player.body.y,
                                    g_sim.pilot.strict);
                    nov_galaxy_visit(&galaxy, g_sim.world.syst.id);
                    hyper_dests_build(&g_sim.hyper, &store,
                                      &g_sim.world.syst);
                    g_player_acc.land_dwell = 0.0f;
                }
                break;
            }
            nov_map_route_commit(&map, g_sim.world.syst.hyperlinks,
                                 &galaxy, &store);
            mode = MODE_SPACE;
            break;
        case NOV_MAP_ITEM_ZOOM_IN:
            (void)nov_map_zoom_in(&map);
            break;
        case NOV_MAP_ITEM_ZOOM_OUT:
            (void)nov_map_zoom_out(&map);
            break;
        case NOV_MAP_ITEM_BORDERS:
            map.show_borders = !map.show_borders;
            nov_map_borders_restart(&map);
            break;
        case NOV_MAP_ITEM_CLEAR_ROUTE:
            if (map.route_len > 0) {
                nov_map_route_clear(&map);
                printf("Route cleared.\n");
            }
            break;
        case NOV_MAP_ITEM_FIND:
            build_map_find_dialog(&map_find_dlg, map_find_text,
                                  sizeof(map_find_text));
            map_find_open = 1;
            SDL_StartTextInput();
            break;
        default:
            handled = 0;
            break;
        }
        if (!handled) {
            SDL_Rect canvas;
            int cx;
            int cy;
            int best = -1;
            int best_d = 0;
            int gi;

            nov_port_dlg_item_rect(&pui.map, NOV_MAP_ITEM_CANVAS,
                                   &canvas);
            if (canvas.w <= 1) {
                canvas.x = 0;
                canvas.y = 0;
                canvas.w = win_w;
                canvas.h = win_h;
            }
            cx = canvas.x + ((canvas.w + 1) >> 1);
            cy = canvas.y + ((canvas.h + 1) >> 1);
            for (gi = 0; gi < galaxy.count; gi++) {
                int sx;
                int sy;
                int dx;
                int dy;
                int d2;

                nov_map_project(&map, cx, cy, galaxy.sys[gi].gx,
                                galaxy.sys[gi].gy, &sx, &sy);
                dx = sx - mx;
                dy = sy - my;
                /* PE uses a 20x20 box around the dot. */
                if (dx < -10 || dx > 10 || dy < -10 || dy > 10) {
                    continue;
                }
                d2 = dx * dx + dy * dy;
                if (best < 0 || d2 < best_d) {
                    best = gi;
                    best_d = d2;
                }
            }
            if (best >= 0) {
                nov_i16 sid = galaxy.sys[best].id;

                if ((SDL_GetModState() & KMOD_SHIFT) != 0) {
                    if (nov_map_route_add(&map, sid)) {
                        printf("Route + %s (%d hops)\n",
                               map_syst_name(&galaxy, sid),
                               map.route_len);
                    }
                } else if (map.gate_mode) {
                    if (nov_map_gate_select(&map, sid)) {
                        printf("Hypergate destination: %s\n",
                               map_syst_name(&galaxy, sid));
                    } else {
                        printf("%s is not reachable from this "
                               "hypergate.\n",
                               map_syst_name(&galaxy, sid));
                    }
                } else {
                    nov_map_select(&map, sid,
                                   g_sim.world.syst.hyperlinks);
                    printf("Selected %s%s\n",
                           map_syst_name(&galaxy, sid),
                           nov_map_dest_syst(
                               &map, g_sim.world.syst.hyperlinks) == sid
                               ? " (destination)"
                               : "");
                }
            }
        }
        return;
    }
    /* PE main screen: splash dismiss or button hit (004861b0 path). */
    if (mode == MODE_MENU) {
        int mx = ev.button.x;
        int my = ev.button.y;
        if (menu_phase == 0) {
            menu_phase = 1;
            menu_splash_until = 0;
            printf("  main screen (splash dismissed)\n");
        } else if (menu_overlay != MENU_OVL_NONE) {
            int ox;
            int oy;
            int hit;
            dialog_origin(&menu_dlg, win_w, win_h, &ox, &oy);
            hit = nov_dialog_hit(&menu_dlg, mx - ox, my - oy);
            if (hit >= 0) {
                int act = nov_dialog_click(&menu_dlg, hit, mx - ox,
                                           my - oy,
                                           DLG_LIST_ROW_H);
                (void)nov_sound_play("snd-600");
                if (menu_overlay == MENU_OVL_KEYS &&
                    act == NOV_DLG_ACT_NONE &&
                    hit < NOV_KEY_COUNT) {
                    /* Arm this row; the next key binds it. */
                    keys_armed = hit;
                    build_keys_dialog(&menu_dlg, &prefs.keys,
                                      &keys_ditl, keys_ditl_ok,
                                      keys_armed);
                } else if (act != NOV_DLG_ACT_NONE) {
                    menu_dlg_action = act;
                } else if (menu_overlay == MENU_OVL_PREFS) {
                    /* Prefs labels track stepper values live. */
                    build_prefs_dialog(&menu_dlg, &prefs,
                                       &prefs_ditl, prefs_ditl_ok,
                                       &store);
                }
            }
        } else {
            /*
             * PE MainScreenClickTrack: a click while sliding
             * snaps the slides done, then still hit-tests.
             * Press is tracked; the action fires on release.
             */
            int hit;
            if (!menu_anim.slide_done) {
                nov_menu_anim_tick(&menu_anim, SDL_GetTicks(), 1);
            }
            hit = menu_hit_mask6(mx, my, menu_btns, g_menu_art.btn_sp);
            if (hit >= 0 &&
                nov_menu_anim_btn_visible(&menu_anim, hit)) {
                menu_pressed = hit;
                menu_press_off = 0;
                menu_sel = hit;
                menu_kb_nav = 0;
                (void)nov_sound_play("snd-600"); /* press, vol 10 */
            }
        }
    } else if (mode == MODE_SPACE && g_port.comm_npc >= 0) {
        /* Any of the three replies closes the channel for now. */
        if (nov_port_dlg_hit(&pui.comm, ev.button.x, ev.button.y) > 0) {
            g_port.comm_npc = -1;
        }
    } else if (mode == MODE_SPACE && g_port.board_npc >= 0) {
        /* The plunder dialog is modal over the flight view. */
        plunder_action(nov_port_dlg_hit(&pui.plunder, ev.button.x,
                                        ev.button.y));
    } else if (mode == MODE_LANDED && g_sim.landed != NULL) {
    /* PE: DITL userItem hit-test (GetCursorPos path). */
        int mx = ev.button.x;
        int my = ev.button.y;
        if (g_port.screen == LAND_HUB && pui.spaceport.loaded) {
            /*
             * The PE's hit-test (FUN_0049fe10) answers only for an
             * AVAILABLE service — an erased one is not there to press —
             * and nothing happens until the release lands on the same
             * button (app_on_mouse_up).
             */
            int act = nov_port_ui_click_hub(&pui, mx, my);
            if (act >= 0) {
                int hi;
                for (hi = 0; hi < g_port.hub_n; hi++) {
                    if (g_port.hub_ids[hi] == act) {
                        if (g_port.hub_on[hi]) {
                            g_port.hub_sel = hi;
                            g_port.hub_pressed = act;
                        }
                        break;
                    }
                }
            }
        } else if (g_port.screen == LAND_OUTFIT &&
                   pui.outfit.loaded && g_port.outfit_shop.count > 0) {
            int hit = nov_port_dlg_hit(&pui.outfit, mx, my);
            if (hit == NOV_OUT_DONE) {
                outfitter_checkout();
                g_port.screen = LAND_HUB;
            } else if (hit == NOV_OUT_UP) {
                /* PE scrolls the 4-wide grid by one ROW. */
                if (g_port.outfit_shop.selected >= 4) {
                    g_port.outfit_shop.selected -= 4;
                }
            } else if (hit == NOV_OUT_DN) {
                if (g_port.outfit_shop.selected + 4 <
                    g_port.outfit_shop.count) {
                    g_port.outfit_shop.selected += 4;
                }
            } else if (hit == NOV_OUT_SELL) {
                /* PE item 4: the outfitter's Sell button. */
                outfit_apply_sell(1);
            } else if (hit == NOV_OUT_BUY) {
                SDL_Event ke;
                memset(&ke, 0, sizeof(ke));
                ke.type = SDL_KEYDOWN;
                ke.key.keysym.sym = SDLK_RETURN;
                SDL_PushEvent(&ke);
            } else if (hit == NOV_OUT_LIST) {
                /* The list is the PE's 4-by-5 icon grid. */
                SDL_Rect lr;
                int view_w = 0;
                int view_h = 0;
                SDL_GetWindowSize(win, &view_w, &view_h);
                view_w = nov_status_view_w(&sbar, view_w);
                nov_port_dlg_layout(&pui.outfit, view_w, view_h);
                nov_port_dlg_item_rect(&pui.outfit, NOV_OUT_LIST, &lr);
                if (lr.w > 0 && lr.h > 0) {
                    int col = (mx - lr.x) * NOV_PORT_GRID_COLS / lr.w;
                    int row = (my - lr.y) * NOV_PORT_GRID_ROWS / lr.h;
                    int start = nov_port_grid_first(
                        g_port.outfit_shop.selected,
                        g_port.outfit_shop.count);
                    int idx;

                    if (col >= 0 && col < NOV_PORT_GRID_COLS && row >= 0 &&
                        row < NOV_PORT_GRID_ROWS) {
                        idx = start + row * NOV_PORT_GRID_COLS + col;
                        if (idx < g_port.outfit_shop.count) {
                            g_port.outfit_shop.selected = idx;
                        }
                    }
                }
            }
        } else if (g_port.screen == LAND_BRIEF) {
            /* Single Okay button; any click dismisses it. */
            g_port.screen = g_port.brief_return;
        } else if (g_port.screen == LAND_SHIPINFO) {
            /* Modal: Done, or anywhere off the dialog, returns. */
            if (nov_port_dlg_hit(pui.shipinfo_plain_active
                                     ? &pui.shipinfo_plain
                                     : &pui.shipinfo,
                                 mx, my) == NOV_SINF_DONE) {
                g_port.screen = LAND_SHIPYARD;
            }
        } else if ((g_port.screen == LAND_SHIPYARD ||
                    g_port.screen == LAND_HIRE) &&
                   pui.shipyard.loaded && g_port.ship_shop.count > 0) {
            int hiring = g_port.screen == LAND_HIRE;
            int hit = nov_port_dlg_hit(&pui.shipyard, mx, my);
            if (hit == NOV_SHY_DONE) {
                g_port.screen = hiring ? LAND_BAR : LAND_HUB;
            } else if (hit == NOV_SHY_INFO) {
                g_port.screen = LAND_SHIPINFO;
            } else if (hit == NOV_SHY_UP) {
                /* PE scrolls the 4-wide grid by one ROW. */
                if (g_port.ship_shop.selected >= 4) {
                    g_port.ship_shop.selected -= 4;
                }
            } else if (hit == NOV_SHY_DN) {
                if (g_port.ship_shop.selected + 4 < g_port.ship_shop.count) {
                    g_port.ship_shop.selected += 4;
                }
            } else if (hit == NOV_SHY_BUY) {
                if (hiring) {
                    const nov_ship_class *sc =
                        &g_port.ship_shop.items[g_port.ship_shop.selected];
                    int slot = nov_escort_hire(&g_sim.escorts, &store,
                                               sc->id, 0,
                                               &g_sim.pilot.credits);

                    if (slot < 0) {
                        printf("Hire: cannot hire %s (cash or roster).\n",
                               sc->name);
                    } else {
                        printf("Hire: %s joins for %d cr (%d/%d).\n",
                               g_sim.escorts.slots[slot].name,
                               g_sim.escorts.slots[slot].hire_cost,
                               g_sim.escorts.count, NOV_ESCORT_MAX);
                        if (!nov_escort_can_hire(&g_sim.escorts)) {
                            g_port.screen = LAND_BAR;
                        }
                    }
                } else {
                    SDL_Event ke;
                    memset(&ke, 0, sizeof(ke));
                    ke.type = SDL_KEYDOWN;
                    ke.key.keysym.sym = SDLK_RETURN;
                    SDL_PushEvent(&ke);
                }
            } else if (hit == NOV_SHY_LIST) {
                /* The list is the PE's 4-by-5 icon grid. */
                SDL_Rect lr;
                int vw = 0;
                int vh = 0;
                SDL_GetWindowSize(win, &vw, &vh);
                vw = nov_status_view_w(&sbar, vw);
                nov_port_dlg_layout(&pui.shipyard, vw, vh);
                nov_port_dlg_item_rect(&pui.shipyard, NOV_SHY_LIST, &lr);
                if (lr.w > 0 && lr.h > 0) {
                    int col = (mx - lr.x) * NOV_PORT_GRID_COLS / lr.w;
                    int row = (my - lr.y) * NOV_PORT_GRID_ROWS / lr.h;
                    int start = nov_port_grid_first(
                        g_port.ship_shop.selected, g_port.ship_shop.count);
                    int idx;

                    if (col >= 0 && col < NOV_PORT_GRID_COLS && row >= 0 &&
                        row < NOV_PORT_GRID_ROWS) {
                        idx = start + row * NOV_PORT_GRID_COLS + col;
                        if (idx < g_port.ship_shop.count) {
                            g_port.ship_shop.selected = idx;
                        }
                    }
                }
            }
        } else if (g_port.screen == LAND_MISSIONS &&
                   pui.mission.loaded) {
            int hit = nov_port_dlg_hit(&pui.mission, mx, my);
            if (hit == NOV_MIS_CANCEL) {
                g_port.screen = LAND_HUB;
            } else if (hit == NOV_MIS_ACCEPT &&
                       g_port.offer_count > 0) {
                SDL_Event ke;
                memset(&ke, 0, sizeof(ke));
                ke.type = SDL_KEYDOWN;
                ke.key.keysym.sym = SDLK_RETURN;
                SDL_PushEvent(&ke);
            }
        } else if (g_port.screen == LAND_GAMBLE && pui.gamble.loaded) {
            int hit = nov_port_dlg_hit(&pui.gamble, mx, my);
            if (hit == NOV_GMB_DONE) {
                int last = pui.gmb.last;

                g_port.screen = LAND_BAR;
                memset(&pui.gmb, 0, sizeof(pui.gmb));
                pui.gmb.pick = -1;
                pui.gmb.house = -1;
                pui.gmb.pending_face = -1;
                pui.gmb.last = last; /* the PE's static survives */
            } else if (hit == NOV_GMB_HELP) {
                snprintf(pui.gmb.msg, sizeof(pui.gmb.msg),
                         "Pick a face. Stake is min(credits,1000). "
                         "Match the house for 4× payout.");
                pui.gmb.phase = 1;
            } else if (hit >= NOV_GMB_PICK0 &&
                       hit <= NOV_GMB_PICK0 + 3) {
                /*
                 * The play is guarded (PE 0047dc50): only with no pick
                 * showing does a click play — a second click while the
                 * result is on the table CLEARS the pick and the house
                 * card instead of playing another round.
                 */
                if (pui.gmb.pick != -1 && pui.gmb.phase != 0) {
                    pui.gmb.pick = -1;
                    pui.gmb.house = -1;
                    return;
                }
                /*
                 * PE 0047dc50: a plain pick wagers min(credits, 1000);
                 * with the modifier held the amount prompt opens at up
                 * to min(credits, 10000).
                 */
                if ((SDL_GetModState() & (KMOD_SHIFT | KMOD_ALT)) != 0 &&
                    g_sim.pilot.credits > 1) {
                    int max = g_sim.pilot.credits;

                    if (max > 10000) {
                        max = 10000;
                    }
                    pui.gmb.pending_face = hit - NOV_GMB_PICK0;
                    snprintf(trade_qty_text, sizeof(trade_qty_text), "%d",
                             max);
                    {
                        /*
                         * The one place the PE really does use [372]
                         * "Amount to bet:" — FUN_0047dc50 is the only
                         * caller passing mode 2 — and the one place we
                         * had an English sentence hard-coded instead.
                         */
                        char bcap[64];

                        if (nov_strl_get_one(&store, 2002, 372, bcap,
                                             sizeof(bcap)) != NOV_OK ||
                            bcap[0] == '\0') {
                            snprintf(bcap, sizeof(bcap), "Amount to bet:");
                        }
                        build_trade_qty_dialog(&trade_qty_dlg, bcap,
                                               trade_qty_text,
                                               sizeof(trade_qty_text));
                    }
                    trade_qty_mode = 4;
                    trade_qty_max = max;
                    trade_qty_open = 1;
                    SDL_StartTextInput();
                } else {
                    int bet = g_sim.pilot.credits;

                    if (bet > 1000) {
                        bet = 1000;
                    }
                    nov_bar_gamble_play(&pui, &g_sim.pilot,
                                        hit - NOV_GMB_PICK0, bet);
                    printf("Gamble: %s\n", pui.gmb.msg);
                }
            }
        } else if (g_port.screen == LAND_NEWS) {
            /* Empty DITL — any click dismisses (PE item 1). */
            g_port.screen = LAND_BAR;
        } else if (g_port.screen == LAND_PLAYER ||
                   g_port.screen == LAND_MAPINFO) {
            g_port.screen = LAND_BAR;
        } else if (g_port.screen == LAND_ESCORTS) {
            /* PE FUN_00446150: item1 Done, item5 Dismiss, item2 list. */
            int hit = pui.escorts.loaded
                          ? nov_port_dlg_hit(&pui.escorts, mx, my)
                          : NOV_ESC_DONE;
            if (hit == NOV_ESC_DONE) {
                g_port.screen = LAND_BAR;
            } else if (hit == NOV_ESC_DISMISS) {
                if (nov_escort_dismiss_nth(&g_sim.escorts, pui.escort_sel)) {
                    printf("Dismissed escort; %d left.\n",
                           g_sim.escorts.count);
                    if (g_sim.escorts.count <= 0) {
                        pui.escort_sel = 0;
                    } else if (pui.escort_sel >= g_sim.escorts.count) {
                        pui.escort_sel = g_sim.escorts.count - 1;
                    }
                }
            } else if (hit == NOV_ESC_LIST && g_sim.escorts.count > 0) {
                pui.escort_sel =
                    (pui.escort_sel + 1) % g_sim.escorts.count;
            } else if (hit == 0) {
                g_port.screen = LAND_BAR;
            }
        } else if (g_port.screen == LAND_BAR && pui.bar.loaded) {
            /*
             * PE FUN_0047c8e0: only in-frame items 1/2/3/5 are the
             * bar chrome. Item 6 (mission) is outside the DLOG and
             * drawn disabled. Item 6 is the mission offer, and nothing
             * clicks it: the dialog's filter proc raises it from a null
             * event once the approach timer expires (0047cdb0).
             * Items 8–10 (info/map/g_sim.escorts) are out-of-frame handlers.
             */
            int hit;
            {
                int vw = 0, vh = 0;
                SDL_GetWindowSize(win, &vw, &vh);
                vw = nov_status_view_w(&sbar, vw);
                nov_port_dlg_layout(&pui.bar, vw, vh);
            }
            hit = nov_port_dlg_hit(&pui.bar, mx, my);
            /*
             * The desc well is not a mission button in the PE — the
             * offer arrives on its own timer, from the filter proc.
             * Clicking here just does nothing.
             */
            if (hit == NOV_BAR_DONE &&
                       nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                g_port.screen = LAND_HUB;
            } else if (hit == NOV_BAR_GAMBLE &&
                       nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                if (g_sim.pilot.credits < 1) {
                    printf("Bar: no cash to gamble.\n");
                } else if (pui.gamble.loaded) {
                    int last = pui.gmb.last;

                    memset(&pui.gmb, 0, sizeof(pui.gmb));
                    pui.gmb.pick = -1;
                    pui.gmb.house = -1;
                    pui.gmb.pending_face = -1;
                    pui.gmb.last = last;
                    g_port.screen = LAND_GAMBLE;
                    printf("Bar: gambling table.\n");
                } else {
                    printf("Bar: gamble dialog missing.\n");
                }
            } else if (hit == NOV_BAR_NEWS &&
                       nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                if (pui.news.loaded) {
                    g_port.screen = LAND_NEWS;
                    /* PE 0047d600 composes the page as the dialog opens. */
                    (void)nov_news_header(g_port.news_head,
                                          sizeof(g_port.news_head), &store);
                    (void)nov_news_compose(
                        g_port.news_text, sizeof(g_port.news_text), &store,
                        &oopses, &crons, &govts,
                        g_sim.landed != NULL ? g_sim.landed->spob.id
                                             : (nov_i16)-1,
                        g_sim.landed != NULL ? g_sim.landed->spob.government
                                             : (nov_i16)-1,
                        news_spob_name, NULL);
                    printf("Bar: holovid news.\n");
                } else {
                    printf("Bar: no holovid available.\n");
                }
            } else if (hit == NOV_BAR_HIRE &&
                       nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                /* PE 0047c8e0 item5 + 00468920 can-hire. */
                if (!nov_escort_can_hire(&g_sim.escorts)) {
                    printf("Bar: escort roster full (%d).\n",
                           g_sim.escorts.count);
                } else {
                    /*
                     * The PE opens the SHIPYARD dialog with its hire
                     * flag raised and the list built from HireRandom,
                     * rather than hiring an unseen hull outright.
                     */
                    nov_u32 contrib[2];

                    nov_port_player_contribute(&store, &g_sim.player.cls,
                                               &g_sim.pilot, &ranks,
                                               contrib);
                    (void)nov_port_build_ships(
                        &g_port.ship_shop, &store,
                        &g_sim.landed->spob, &g_sim.pilot.bits,
                        nov_rank_price_mult(&ranks, &govts,
                                            g_sim.landed->spob.government),
                        contrib, 1);
                    g_port.ship_shop.selected = 0;
                    if (g_port.ship_shop.count > 0) {
                        g_port.screen = LAND_HIRE;
                    } else {
                        /* STR# 2002 [224]: nobody is recruiting today. */
                        printf("Bar: there are no ships available for "
                               "hire.\n");
                    }
                }
            } else if (hit == NOV_BAR_PLAYER) {
                g_port.screen = LAND_PLAYER;
            } else if (hit == NOV_BAR_MAP) {
                g_port.screen = LAND_MAPINFO;
            } else if (hit == NOV_BAR_ESCORTS) {
                /* PE FUN_00446150: open DLOG 1012 escort fleet. */
                g_port.screen = LAND_ESCORTS;
                pui.escort_sel = 0;
                printf("Escorts dialog: %d wingmen (Done/Dismiss).\n",
                       g_sim.escorts.count);
            }
        } else if (g_port.screen == LAND_TRADE && pui.trade.loaded) {
            int hit = nov_port_dlg_hit(&pui.trade, mx, my);
            if (hit == NOV_TRD_DONE) {
                g_port.screen = LAND_HUB;
            } else if (hit == NOV_TRD_BUY) {
                SDL_Event ke;
                memset(&ke, 0, sizeof(ke));
                ke.type = SDL_KEYDOWN;
                ke.key.keysym.sym = SDLK_b;
                SDL_PushEvent(&ke);
            } else if (hit == NOV_TRD_SELL) {
                SDL_Event ke;
                memset(&ke, 0, sizeof(ke));
                ke.type = SDL_KEYDOWN;
                ke.key.keysym.sym = SDLK_v;
                SDL_PushEvent(&ke);
            } else if (hit >= NOV_TRD_ROW0 &&
                       hit < NOV_TRD_ROW0 + NOV_CARGO_TYPES) {
                g_port.trade_sel = hit - NOV_TRD_ROW0;
            } else if (hit == NOV_TRD_JROW0 && g_port.junk_bought_row >= 0) {
                g_port.trade_sel = 6;
            } else if (hit == NOV_TRD_JROW1 && g_port.junk_sold_row >= 0) {
                g_port.trade_sel = 7;
            }
        } else if (g_port.screen == LAND_OFFER) {
            /*
             * PE FUN_004a1670: only the offer's button rects answer a
             * click — never the surrounding disabled userItems. The old
             * generic DITL walk here returned item 6 (the can't-refuse
             * Okay rect, which overlaps the inner half of BOTH buttons)
             * for clicks left-of-centre on Accept, so accepting by
             * mouse failed half the button.
             */
            int hit = nov_port_ui_offer_hit(&pui, mx, my);
            if (hit == NOV_OFF_REFUSE) {
                if (g_port.offer_count > 0 &&
                    g_port.offer_sel >= 0 &&
                    g_port.offer_sel < g_port.offer_count) {
                    nov_misn_world mw;
                    nov_misn_world_init(
                        &mw, &store, g_sim.world.syst.id,
                        g_sim.landed ? g_sim.landed->spob.id : 0, &g_sim.cal);
                    mw.ranks = &ranks;
                    mw.legal = &g_sim.legal;
                    mw.legal_map = &legal_map;
                    mw.govts = &govts;
                    /*
                     * A mission the Bible marks non-refusable has no
                     * Refuse button in the PE's dialog, so every way of
                     * reaching one here has to accept it instead.
                     */
                    if (!nov_misn_refuse(
                            &g_sim.missions,
                            &g_port.offers[g_port.offer_sel].def,
                            &g_sim.pilot, &mw)) {
                        (void)nov_misn_accept_offer(
                            &g_sim.missions,
                            &g_port.offers[g_port.offer_sel],
                            &g_sim.pilot, &mw);
                        nov_misn_pool_remove(
                            &misn_pool,
                            g_port.offers[g_port.offer_sel].def.id);
                    } else {
                        /*
                         * Turned down here, so not offered here again
                         * until you go somewhere else (PE's
                         * DAT_00773eed).
                         */
                        nov_misn_offer_mark_refused(
                            &g_port.offer_state,
                            g_port.offers[g_port.offer_sel].def.id);
                    }
                    g_port.offer_count = 0;
                }
                g_port.screen = pui.offer_return != 0
                                  ? pui.offer_return
                                  : LAND_MISSIONS;
            } else if (hit == NOV_OFF_ACCEPT) {
                SDL_Event ke;
                memset(&ke, 0, sizeof(ke));
                ke.type = SDL_KEYDOWN;
                ke.key.keysym.sym = SDLK_RETURN;
                SDL_PushEvent(&ke);
            }
        }
    }
}

/*
 * Typed characters, to whichever dialog is open.
 *
 * PE: none — SDL text input; PE's edit fields belong to the Mac Dialog
 * Manager and never see a separate text event.
 */
void app_on_text_input(SDL_Event ev)
{
    if (mode == MODE_MENU && menu_overlay != MENU_OVL_NONE) {
        nov_dialog_text_input(&menu_dlg, ev.text.text);
    } else if (mode == MODE_MAP && map_find_open) {
        nov_dialog_text_input(&map_find_dlg, ev.text.text);
    } else if (mode == MODE_LANDED && trade_qty_open) {
        nov_dialog_text_input(&trade_qty_dlg, ev.text.text);
    }
}

/*
 * Left mouse-up: the main screen's action fires only if the release
 * lands on the button that was pressed.
 *
 * PE: FUN_004861b0 [MainScreenClickTrack] — subset, the release half of
 * PE's press/drag/release tracking loop; the drag re-press and the
 * drag-off cue are in the mouse-down and motion handlers.
 */
void app_on_mouse_up(SDL_Event ev)
{
    /*
     * The spaceport commits on release, and only if the release still
     * sits on the pressed button (PE FUN_0049fe10's track loop returns
     * -1 for anything else).
     */
    if (mode == MODE_LANDED && g_port.screen == LAND_HUB &&
        g_port.hub_pressed >= 0) {
        int act = nov_port_ui_click_hub(&pui, ev.button.x, ev.button.y);

        if (act == g_port.hub_pressed) {
            activate_hub_service(act, &g_sim, &g_port, &store, &mode,
                                 &pui.offer_return);
            /* The service may have rebuilt the hub list. */
            nov_port_ui_bind_hub(&pui, g_port.hub_ids, g_port.hub_n,
                                 &g_port.hub_sel);
        }
        g_port.hub_pressed = -1;
        return;
    }
    /* PE MainScreenClickTrack release: act only if still on it. */
    if (mode == MODE_MENU && menu_pressed >= 0) {
        int hit = menu_hit_mask6(ev.button.x, ev.button.y,
                                 menu_btns, g_menu_art.btn_sp);
        if (hit == menu_pressed) {
            SDL_Event ke;
            (void)nov_sound_play("snd-601"); /* release, vol 10 */
            menu_sel = hit;
            memset(&ke, 0, sizeof(ke));
            ke.type = SDL_KEYDOWN;
            ke.key.keysym.sym = SDLK_RETURN;
            SDL_PushEvent(&ke);
        }
        menu_pressed = -1;
        menu_press_off = 0;
    }
}

/*
 * Mouse motion: the only thing it means today is that the mouse takes
 * the rollover panel back from the arrow keys.
 *
 * PE: none — SDL motion event, and the keyboard rollover it cancels is
 * ours: PE's main screen drives the panel from the cursor only.
 */
void app_on_mouse_motion(SDL_Event ev)
{
    (void)ev; /* only the mode matters for motion today */
    if (mode == MODE_MENU) {
        menu_kb_nav = 0; /* mouse reclaims the rollover panel */
    }
}

/*
 * MODE_MENU keys: the PE main screen (FUN_00486ed0 / 004872a0) and its
 * modal dialogs. Fully consumes the event.
 *
 * PE: FUN_004872a0 [MainScreenHotkeys] — close, PE's n/o/q/e/p/a set;
 * ours also carries the modals' keys (Enter/Esc/Tab/arrows/typing), which
 * PE takes through ModalDialog, and arrow selection of the buttons, which
 * PE has no equivalent of.
 */
static void menu_keydown(SDL_Event ev)
{
        int action = -1;
        int confirm = menu_confirm_new;
        nov_menu_decision dec;
        int sym = (int)ev.key.keysym.sym;

        /* Any key ends splash (PE click-through). */
        if (menu_phase == 0) {
            menu_phase = 1;
            menu_splash_until = 0;
            printf("  main screen (splash dismissed)\n");
            return;
        }
        /*
         * Modal keys (PE ModalDialog): Enter = default button
         * (item 1 / OK), Esc = Cancel, Tab cycles fields,
         * arrows drive lists and steppers, typing edits fields.
         */
        /*
         * With a key row armed, the very next keypress is the
         * new binding rather than a dialog command — except
         * Escape, which cancels the capture.
         */
        if (menu_overlay == MENU_OVL_KEYS && keys_armed >= 0) {
            if (sym != SDLK_ESCAPE) {
                nov_keys_bind(&prefs.keys,
                              (nov_key_action)keys_armed, sym);
            }
            keys_armed = -1;
            build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                              keys_ditl_ok, keys_armed);
            return;
        }
        if (menu_overlay != MENU_OVL_NONE) {
            switch (sym) {
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
                menu_dlg_action = NOV_DLG_ACT_OK;
                break;
            case SDLK_ESCAPE:
                menu_dlg_action = NOV_DLG_ACT_CANCEL;
                break;
            case SDLK_BACKSPACE:
                nov_dialog_backspace(&menu_dlg);
                break;
            case SDLK_TAB: {
                int step;
                int n = menu_dlg.count;
                for (step = 1; step <= n; step++) {
                    int idx = (menu_dlg.focus + step) % n;
                    if (menu_dlg.items[idx].kind ==
                            NOV_DLG_ITEM_EDIT ||
                        menu_dlg.items[idx].kind ==
                            NOV_DLG_ITEM_LIST) {
                        menu_dlg.focus = idx;
                        break;
                    }
                }
                break;
            }
            case SDLK_UP:
            case SDLK_DOWN: {
                int delta = (sym == SDLK_DOWN) ? 1 : -1;
                if (menu_overlay == MENU_OVL_OPEN_PILOT) {
                    nov_dialog_list_move(&menu_dlg, delta,
                                         open_count, 8);
                }
                break;
            }
            case SDLK_LEFT:
            case SDLK_RIGHT:
                if (menu_overlay == MENU_OVL_PREFS) {
                    /* Adjust volume with ←/→ (PE arrow items). */
                    int step = (sym == SDLK_RIGHT) ? 1 : -1;
                    prefs.volume += step;
                    if (prefs.volume < 0) {
                        prefs.volume = 0;
                    }
                    if (prefs.volume > NOV_PREFS_VOLUME_MAX) {
                        prefs.volume = NOV_PREFS_VOLUME_MAX;
                    }
                    build_prefs_dialog(&menu_dlg, &prefs,
                                       &prefs_ditl, prefs_ditl_ok,
                                       &store);
                }
                break;
            case SDLK_SPACE:
                /* Space toggles the focused checkbox row. */
                break;
            default:
                break;
            }
            return;
        }
        /* Skip remaining slide-in on first key (PE click-through). */
        if (!menu_anim.slide_done) {
            nov_menu_anim_tick(&menu_anim, SDL_GetTicks(), 1);
        }

        switch (ev.key.keysym.sym) {
        case SDLK_UP:
            menu_sel = nov_menu_nav(menu_sel, -1, 6);
            menu_kb_nav = 1;
            menu_confirm_new = 0;
            break;
        case SDLK_DOWN:
            menu_sel = nov_menu_nav(menu_sel, 1, 6);
            menu_kb_nav = 1;
            menu_confirm_new = 0;
            break;
        case SDLK_n:
        case SDLK_o:
        case SDLK_c:
        case SDLK_q:
        case SDLK_e:
        case SDLK_p:
        case SDLK_a:
            action = nov_menu_hotkey_to_action(
                sym == SDLK_n   ? 'n'
                : sym == SDLK_o ? 'o'
                : sym == SDLK_c ? 'c'
                : sym == SDLK_q ? 'q'
                : sym == SDLK_e ? 'e'
                : sym == SDLK_p ? 'p'
                                : 'a');
            if (action >= 0) {
                menu_sel = action;
            }
            break;
        case SDLK_RETURN:
        case SDLK_SPACE:
        case SDLK_y: /* confirm New when PE would show dialog */
            if (menu_confirm_new &&
                (ev.key.keysym.sym == SDLK_y ||
                 ev.key.keysym.sym == SDLK_RETURN ||
                 ev.key.keysym.sym == SDLK_SPACE)) {
                confirm = 1;
                action = NOV_MENU_NEW;
            } else {
                action = menu_sel;
            }
            break;
        case SDLK_ESCAPE:
            if (menu_confirm_new) {
                menu_confirm_new = 0;
                printf("New cancelled.\n");
            } else {
                action = NOV_MENU_QUIT;
            }
            break;
        default:
            break;
        }

        if (action < 0) {
            return;
        }

        nov_menu_decide(action, menu_pilot_loaded,
                        pilot_save_exists(root), confirm, &dec);

        if (dec.wait_confirm_new) {
            /* PE ALRT STR# 140 idx 8 before FUN_00489d70. */
            menu_confirm_new = 1;
            confirm_kind = 1;
            if (nov_strl_get_one(&store, 140, 8, confirm_msg,
                                 sizeof(confirm_msg)) != NOV_OK ||
                confirm_msg[0] == '\0') {
                snprintf(confirm_msg, sizeof(confirm_msg),
                         "There's already a g_sim.pilot file loaded. "
                         "Create a new one?");
            }
            build_confirm_dialog(&menu_dlg, confirm_msg);
            menu_overlay = MENU_OVL_CONFIRM;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            return;
        }
        menu_confirm_new = 0;

        if (dec.quit) {
            running = 0;
            return;
        }

        if (dec.open_failed_no_save && !dec.open_save) {
            printf("Open pilot: no save at Pilots/%s\n",
                   NOV_MENU_SAVE_SLOT);
            return;
        }

        if (dec.resume_blocked) {
            printf("Resume (E): no g_sim.pilot loaded — New or Open "
                   "first.\n");
            return;
        }

        if (dec.open_prefs) {
            /* PE param 4 → 00488650 (DLOG/DITL 4003). */
            build_prefs_dialog(&menu_dlg, &prefs, &prefs_ditl,
                               prefs_ditl_ok, &store);
            menu_overlay = MENU_OVL_PREFS;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            SDL_StartTextInput();
            return;
        }

        if (dec.open_about) {
            build_about_dialog(&menu_dlg);
            menu_overlay = MENU_OVL_ABOUT;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            return;
        }

        if (dec.start_new) {
            /*
             * PE FUN_00489d70 opens the new-g_sim.pilot dialog
             * (0048a7e0) for names / gender / strict play.
             * Defaults re-roll on every entry: g_sim.pilot name =
             * STR# 128 idx random(3)+1, ship name = idx
             * random(3)+4 (GameRandom picks from three
             * candidates each; never the loaded g_sim.pilot's name).
             */
            if (nov_strl_get_one(&store, 128, rand() % 3 + 1,
                                 newp_name,
                                 sizeof(newp_name)) != NOV_OK) {
                snprintf(newp_name, sizeof(newp_name), "%s",
                         "Captain");
            }
            if (nov_strl_get_one(&store, 128, rand() % 3 + 4,
                                 newp_ship,
                                 sizeof(newp_ship)) != NOV_OK) {
                snprintf(newp_ship, sizeof(newp_ship), "%.31s",
                         g_sim.player.cls.name[0] != '\0'
                             ? g_sim.player.cls.name
                             : "Starbird");
            }
            /* Pilot-file default: STR# 128 idx random(3)+7. */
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
                                   sizeof(newp_file),
                                   &newp_gender, &newp_strict);
            menu_overlay = MENU_OVL_NEW_PILOT;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            SDL_StartTextInput();
            return;
        }

        if (dec.resume) {
            /* PE e / FUN_00489210: enter with in-memory g_sim.pilot. */
            printf("Resume g_sim.pilot — entering space.\n");
        }

        if (dec.open_save) {
            /*
             * PE opens the system file dialog (004c9e90); the
             * engine lists *.npil under Pilots in a custom picker.
             */
            open_count = scan_pilot_files(root, open_names, 16);
            open_sel = 0;
            build_open_pilot_dialog(&menu_dlg, &open_sel,
                                    open_count);
            menu_overlay = MENU_OVL_OPEN_PILOT;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            printf("Open pilot: %d file(s) in Pilots/\n",
                   open_count);
            return;
        }

        if (dec.enter_space && running) {
            mode = MODE_SPACE;
            nov_traffic_free(&g_sim.traffic);
            nov_traffic_init(&g_sim.traffic);
            g_sim.target = -1; /* fresh pool: the slot means someone else */
            g_sim.stellar_target = -1; /* and a fresh stellar list */
            g_port.board_npc = -1;
            g_port.comm_npc = -1;
            respawn_system_traffic(&g_sim.traffic, &store, g_sim.world.syst.id,
                                   g_sim.world.origin_x, g_sim.world.origin_y);
            respawn_escorts(&g_sim.escorts, &g_sim.traffic, &store,
                            g_sim.player.body.x, g_sim.player.body.y,
                            g_sim.pilot.strict);
            respawn_mission_specials(&g_sim.missions, &g_sim.traffic, &store,
                                     g_sim.world.syst.id, g_sim.player.body.x,
                                     g_sim.player.body.y);
            printf("Entering space in %s.\n", g_sim.world.syst.name);
        }
        return; /* menu keys only */
}

/*
 * Spaceport hub hot-keys (PE 0049fe10): r/f Recharge, c/t Trade,
 * o Outfitter, s Shipyard, n Mission BBS, b Bar. Returns 1 when a
 * service this stellar offers was activated.
 *
 * PE: FUN_0049fe10 — close, PE walks the seven DITL 1000 items, matches
 * the typed key against each item's own key equivalent and gates it on
 * the same spöb service flags; our letters are hardcoded.
 */
static int landed_hub_hotkey(SDL_Event ev)
{
    int want = -1;

    switch (ev.key.keysym.sym) {
    case SDLK_r:
    case SDLK_f:
        want = HUB_RECHARGE;
        break;
    case SDLK_c:
    case SDLK_t:
        want = HUB_TRADE;
        break;
    case SDLK_o:
        want = HUB_OUTFIT;
        break;
    case SDLK_s:
        want = HUB_SHIPYARD;
        break;
    case SDLK_n:
        want = HUB_MISSIONS;
        break;
    case SDLK_b:
        want = HUB_BAR;
        break;
    default:
        break;
    }
    if (want >= 0) {
        int hi;

        for (hi = 0; hi < g_port.hub_n; hi++) {
            if (g_port.hub_ids[hi] == want) {
                if (!g_port.hub_on[hi]) {
                    nov_message_post("Not available here.");
                    break;
                }
                g_port.hub_sel = hi;
                activate_hub_service(want, &g_sim, &g_port, &store, &mode,
                                     &pui.offer_return);
                /* The service may have rebuilt the hub list. */
                nov_port_ui_bind_hub(&pui, g_port.hub_ids, g_port.hub_n,
                                     &g_port.hub_sel);
                break;
            }
        }
        if (hi < g_port.hub_n) {
            return 1;
        }
    }
    return 0;
}
/*
 * The exchange's spread multiplier at the landed stellar (the criminal
 * narrowing gated on a governed spöb, domination widening).
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its preamble doubles.
 */
static float trade_spread(void)
{
    int rec = g_sim.pilot.legal;

    if (g_sim.landed == NULL) {
        return NOV_TRADE_MULT_DEFAULT;
    }
    if (g_sim.landed->spob.government == -1) {
        rec = 0;
    }
    return nov_trade_mult(
        rec, nov_pilot_spob_dominated(&g_sim.pilot, g_sim.landed->spob.id));
}

/*
 * Unit price of an exchange row: the six standard commodities with
 * their level, disaster and spread rules, or a seated jünk row (slot 6
 * bought-here at base × spread, slot 7 sold-here at base ÷ spread).
 * Zero when the row trades nothing here.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its price-table build
 * (DAT_005979c6[0..5] and the DAT_005979d2/D4 pair behind it).
 */
static int trade_row_price(int sel)
{
    if (g_sim.landed == NULL) {
        return 0;
    }
    if (sel < NOV_CARGO_TYPES) {
        int price = nov_trade_unit_price_mult(
            &g_sim.landed->spob, sel, g_sim.pilot.legal,
            nov_pilot_spob_dominated(&g_sim.pilot, g_sim.landed->spob.id));

        return nov_oops_price_override(&oopses, g_sim.landed->spob.id, sel,
                                       price);
    }
    if (sel == 6 && g_port.junk_bought_row >= 0) {
        return nov_junk_price(junks.def[g_port.junk_bought_row].base_price,
                              trade_spread(), 1);
    }
    if (sel == 7 && g_port.junk_sold_row >= 0) {
        return nov_junk_price(junks.def[g_port.junk_sold_row].base_price,
                              trade_spread(), 0);
    }
    return 0;
}

/*
 * PE: none — accessor over the row seating (PE reads DAT_005979a4's
 * row straight into the player/jünk tables).
 */
static int trade_row_junk(int sel)
{
    if (sel == 6) {
        return g_port.junk_bought_row;
    }
    if (sel == 7) {
        return g_port.junk_sold_row;
    }
    return -1;
}

/*
 * PE: none — the same accessor, for the row's display name.
 */
static const char *trade_row_name(int sel)
{
    int j = trade_row_junk(sel);

    if (sel < NOV_CARGO_TYPES) {
        return nov_trade_name(sel);
    }
    return j >= 0 ? junks.def[j].name : "?";
}

/*
 * PE: none — accessor; PE indexes player +0x7a or the jünk table by the
 * selected row (FUN_00465ea0 is its shape).
 */
static int trade_row_held(int sel)
{
    int j = trade_row_junk(sel);

    if (sel < NOV_CARGO_TYPES) {
        return g_sim.pilot.cargo[sel];
    }
    return j >= 0 ? (int)g_sim.pilot.junk[j] : 0;
}

/*
 * PE: none — the matching mutator.
 */
static void trade_row_add(int sel, int qty)
{
    int j = trade_row_junk(sel);

    if (sel < NOV_CARGO_TYPES) {
        g_sim.pilot.cargo[sel] += qty;
    } else if (j >= 0) {
        g_sim.pilot.junk[j] = (nov_i16)(g_sim.pilot.junk[j] + qty);
    }
}

/*
 * Apply an accepted trade-center amount: the whole quantity moves at the
 * unit price, atomically — the PE adjusts the hold and the purse from
 * the same accepted number. Rows 6 and 7 are the seated jünk pair.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its items 0xd / 0xe
 * apply step.
 */
static void trade_apply(int selling, int qty)
{
    int price;

    if (qty <= 0 || g_sim.landed == NULL) {
        return;
    }
    price = trade_row_price(g_port.trade_sel);
    if (price <= 0) {
        return;
    }
    if (selling) {
        if (qty > trade_row_held(g_port.trade_sel)) {
            qty = trade_row_held(g_port.trade_sel);
        }
        if (qty <= 0) {
            return;
        }
        trade_row_add(g_port.trade_sel, -qty);
        g_sim.pilot.credits += price * qty;
        printf("Sold %dt %s for %d cr  hold %d  $%d\n", qty,
               trade_row_name(g_port.trade_sel), price * qty,
               trade_row_held(g_port.trade_sel), g_sim.pilot.credits);
    } else {
        int freeh = trade_free_hold();

        if (qty > freeh) {
            qty = freeh;
        }
        /*
         * Clamp rather than refuse, as nov_trade_click_qty does: the PE
         * never silently drops a transaction for being one credit over.
         */
        if (qty > g_sim.pilot.credits / price) {
            qty = g_sim.pilot.credits / price;
        }
        if (qty <= 0) {
            return;
        }
        trade_row_add(g_port.trade_sel, qty);
        g_sim.pilot.credits -= price * qty;
        printf("Bought %dt %s for %d cr  hold %d  $%d\n", qty,
               trade_row_name(g_port.trade_sel), price * qty,
               trade_row_held(g_port.trade_sel), g_sim.pilot.credits);
    }
}

/*
 * Rebuild the player's hull, combat block and vitals from the inventory
 * after a refit, keeping the current charge levels.
 *
 * PE: FUN_00463260 [RebuildPlayerStats] — close, the engine's rebuild
 * path shared by buy and sell.
 */
static void player_refit_rebuild(void)
{
    float sh = g_sim.vitals.shields;
    float ar = g_sim.vitals.armor;
    int fuel = g_sim.vitals.fuel;
    int deaths = g_sim.vitals.deaths;

    if (nov_port_rebuild_ship(&g_sim.player.cls, &store, g_sim.player.id,
                              &g_sim.pilot) != NOV_OK) {
        return;
    }
    nov_combat_free(&g_sim.combat);
    nov_combat_init(&g_sim.combat);
    (void)nov_combat_load_ship(&g_sim.combat, &store, &g_sim.player.cls);
    /*
     * The PE's refit rebuild (FUN_00463260) touches only the weapon and
     * ammo arrays and the owned-outfit re-add — it never re-inits or
     * clamps shields, armour or fuel. Re-init gives us the new maxes,
     * but the CURRENT charges are restored exactly as they were, without
     * a clamp: selling an armour or shield outfit does not truncate what
     * you are carrying (the surplus bleeds off naturally).
     */
    nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
    g_sim.vitals.shields = sh;
    g_sim.vitals.armor = ar;
    g_sim.vitals.fuel = fuel;
    g_sim.vitals.deaths = deaths;
}

/*
 * Sell `qty` of the selected outfit, unit by unit like the PE: the
 * dependents guards run before every unit, an item still at or above
 * the door snapshot refunds the FULL shelf price (a same-visit undo)
 * and only below it takes the 50% cut (DAT_00575940), OnSell runs per
 * unit, and the refit rebuild settles the hull afterwards.
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — close, its item-4 sell loop;
 * the PE rebuilds inside the loop, we settle once after it.
 */
static void outfit_apply_sell(int qty)
{
    const nov_outf *o;
    int sold = 0;
    int i;

    if (g_port.outfit_shop.count < 1) {
        return;
    }
    o = &g_port.outfit_shop.items[g_port.outfit_shop.selected];
    for (i = 0; i < qty; i++) {
        nov_i16 dep = -1;
        nov_i16 sm = g_sim.player.cls.mass > 0 ? g_sim.player.cls.mass
                                               : g_sim.player.cls.free_mass;
        int unit_price = (int)nov_outf_price(o, sm);
        nov_port_sell_verdict v = nov_port_outfit_can_sell(
            &store, &g_sim.player.cls, &g_sim.pilot, o, 1, &dep);
        int owned;
        int slot;
        int refund;

        if (v != NOV_SELL_OK) {
            switch (v) {
            case NOV_SELL_PERMANENT:
                printf("Sell: %s cannot be sold.\n", o->name);
                break;
            case NOV_SELL_NOT_OWNED:
                printf("Sell: not owned: %s\n", o->name);
                break;
            case NOV_SELL_NO_ROOM:
                /* STR# 2002 [207]: no room to take the expansion out. */
                printf("Sell: not enough free space to remove %s.\n",
                       o->name);
                break;
            case NOV_SELL_RAISED_IN_USE:
                printf("Sell: sell the extra items it allows first "
                       "(outfit %d).\n", (int)dep);
                break;
            case NOV_SELL_AMMO_LOADED:
                if (dep >= 0) {
                    printf("Sell: unload its ammunition first "
                           "(outfit %d).\n", (int)dep);
                } else {
                    printf("Sell: its bay is not empty.\n");
                }
                break;
            default:
                break;
            }
            break;
        }
        owned = nov_pilot_owned(&g_sim.pilot, o->id);
        slot = (int)o->id - 128;
        /*
         * The refund: full shelf price while still above the door
         * snapshot, half below it. The price is the ADJUSTED one the
         * shelf shows today, not what was once paid.
         */
        /*
         * The refund is the MASS-SCALED price (FUN_0046e910), the same
         * function buying uses — a Flags 0x0200 outfit refunds cost x
         * ship mass, not the raw cost. Full above the door snapshot,
         * half below it (DAT_00575940).
         */
        if (slot >= 0 && slot < 0x200 &&
            owned > (int)g_port.outfit_open_owned[slot]) {
            refund = unit_price;
        } else {
            refund = (int)((float)unit_price * 0.5f);
        }
        (void)nov_pilot_remove_outf(&g_sim.pilot, o->id, 1, NULL);
        g_sim.pilot.credits += refund;
        if (o->on_sell[0] != '\0') {
            (void)nov_bits_apply(&g_sim.pilot.bits, o->on_sell);
        }
        sold++;
        printf("Sold %s for %d cr. Credits %d.\n", o->name, refund,
               g_sim.pilot.credits);
    }
    if (sold > 0) {
        player_refit_rebuild();
    }
}

/*
 * Buy `qty` of the selected outfit, unit by unit like the PE: the whole
 * predicate (00491950) runs again before every unit, the purchase-apply
 * rules (00427770) run per unit, and a failed refit refunds.
 *
 * The PE does NOT re-price with AdjustPrice — this comment said so and
 * it is the third place the same dead call has been misread. 0048f889
 * calls it and 0048f894 clobbers EAX unread; the price actually charged
 * comes from FUN_0046e910 at 0048f8bc. Our shelf price is the raw one
 * now, which is what the PE spends, so the figures agree.
 *
 * One arm is still missing: on cash underflow the PE clamps credits to
 * zero and FORGIVES the shortfall, still evaluating OnBuy for that unit.
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — close, its item-7 buy loop.
 */
static void outfit_apply_buy(int qty)
{
    int u;

    for (u = 0; u < qty; u++) {
        const nov_outf *o;
        nov_i16 smass;
        nov_i32 price;
        nov_port_buy_verdict verdict;

        if (g_port.outfit_shop.count < 1) {
            return;
        }
        o = &g_port.outfit_shop.items[g_port.outfit_shop.selected];
        smass = g_sim.player.cls.mass > 0 ? g_sim.player.cls.mass
                                          : g_sim.player.cls.free_mass;
        price = nov_outf_price(o, smass);
        verdict = nov_port_outfit_can_buy(
            &store, &g_sim.landed->spob, &g_sim.player.cls, &g_sim.pilot,
            &g_sim.pilot.bits, &govts, &ranks, o, price,
            g_port.outfit_bought_map, g_port.outfit_cleaned_record);
        if (verdict != NOV_BUY_OK) {
            return; /* the PE's loop stops quietly mid-batch */
        }
        {
                    nov_desc d;
                    float sh = g_sim.vitals.shields;
                    float ar = g_sim.vitals.armor;
                    int fuel = g_sim.vitals.fuel;
                    int deaths = g_sim.vitals.deaths;
                    /*
                     * PE 00427770 [ApplyOutfitPurchase]: maps, paint jobs
                     * and record cleaners are CONSUMED — their effect
                     * fires now and the item never enters the inventory.
                     * Everything else is inventoried. The chain mirrors
                     * the PE's: a map or paint job suppresses the
                     * record-clean and the count; the record-clean
                     * suppresses the count.
                     */
                    nov_i16 map_val = 0;
                    nov_i16 clean_val = 0;
                    int is_map = nov_outf_find_mod(o, NOV_MOD_MAP, &map_val);
                    int is_paint =
                        nov_outf_find_mod(o, NOV_MOD_PAINT, NULL);
                    int is_clean = nov_outf_find_mod(o, NOV_MOD_CLEAN_RECORD,
                                                     &clean_val);
                    int inventoried = !is_map && !is_paint && !is_clean;

                    g_sim.pilot.credits -= (int)price;
                    if (is_map) {
                        if (map_val > 0) {
                            int n = nov_galaxy_reveal(&galaxy,
                                                      g_sim.world.syst.id,
                                                      (int)map_val);
                            printf("Chart updated: %d system%s revealed.\n",
                                   n, n == 1 ? "" : "s");
                        } else if (map_val == -1) {
                            /* PE: every visible system (FUN_00468af0). */
                            int gi;
                            for (gi = 0; gi < galaxy.count; gi++) {
                                galaxy.sys[gi].visited = 1;
                            }
                            printf("Chart updated: whole galaxy.\n");
                        } else if (map_val < -999) {
                            /*
                             * PE: systems whose government lists class
                             * -(ModVal+1000) (00427770's govt-class walk).
                             */
                            nov_i16 want =
                                (nov_i16)(-((int)map_val + 1000));
                            int gi;
                            int n = 0;
                            for (gi = 0; gi < galaxy.count; gi++) {
                                const nov_govt *gv = nov_govt_get(
                                    &govts, galaxy.sys[gi].govt);
                                int ci;
                                if (gv == NULL) {
                                    continue;
                                }
                                for (ci = 0; ci < 4; ci++) {
                                    if (gv->class_id[ci] == want) {
                                        if (!galaxy.sys[gi].visited) {
                                            galaxy.sys[gi].visited = 1;
                                            n++;
                                        }
                                        break;
                                    }
                                }
                            }
                            printf("Chart updated: %d system%s revealed.\n",
                                   n, n == 1 ? "" : "s");
                        }
                        g_port.outfit_bought_map = 1;
                    } else if (!is_paint && is_clean) {
                        /*
                         * Bible ModType 21 "clean legal record": ModVal is
                         * the government to clear with, or -1 for all. It
                         * fires once, on purchase, rather than standing.
                         */
                        int sy;
                        int cleared = 0;

                        for (sy = 0; sy < NOV_LEGAL_MAX_SYST;
                             sy++) {
                            nov_i16 sg = legal_map.syst[sy].govt;

                            if (sg < -1) {
                                continue;
                            }
                            if (clean_val >= 0 && sg != clean_val) {
                                continue;
                            }
                            if (nov_legal_get(&g_sim.legal,
                                              (nov_i16)sy) < 0) {
                                nov_legal_set(&g_sim.legal,
                                              (nov_i16)sy, 0);
                                cleared++;
                            }
                        }
                        g_sim.pilot.legal =
                            nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
                        printf("Record cleared in %d system%s.\n",
                               cleared, cleared == 1 ? "" : "s");
                        g_port.outfit_cleaned_record = 1;
                    }
                    if (inventoried) {
                        (void)nov_pilot_add_outf(&g_sim.pilot, o->id, 1,
                                                 price);
                    } else if (is_paint) {
                        /*
                         * PE 00427770 also reads a paint job's 15-bit RGB
                         * into the player tint globals (DAT_00733b4a..4e);
                         * the engine has no player tint yet, so the coat
                         * of paint is bought and burned. DEFERRED with the
                         * shot at the sprite tint path.
                         */
                        printf("A fresh coat of paint.\n");
                    }
                    /* PE FUN_0048ea70: run OnPurchase set expression. */
                    if (o->on_purchase[0] != '\0') {
                        nov_bits_ctx bctx;
                        int gi;
                        nov_bits_ctx_init(&bctx);
                        (void)nov_bits_apply_ctx(&g_sim.pilot.bits,
                                                 o->on_purchase,
                                                 &bctx);
                        for (gi = 0; gi < bctx.n_grant_outf; gi++) {
                            (void)nov_pilot_add_outf(
                                &g_sim.pilot, (nov_i16)bctx.grant_outf[gi],
                                1, 0);
                        }
                        for (gi = 0; gi < bctx.n_delete_outf; gi++) {
                            (void)nov_pilot_remove_outf(
                                &g_sim.pilot, (nov_i16)bctx.delete_outf[gi],
                                1, NULL);
                        }
                    }
                    /* PE FUN_0048ea70 path: rebuild hull+weapons from inv. */
                    if (nov_port_rebuild_ship(&g_sim.player.cls, &store,
                                              g_sim.player.id, &g_sim.pilot) ==
                        NOV_OK) {
                        nov_combat_free(&g_sim.combat);
                        nov_combat_init(&g_sim.combat);
                        (void)nov_combat_load_ship(&g_sim.combat, &store,
                                                   &g_sim.player.cls);
                        nov_player_vitals_init(&g_sim.vitals,
                                               &g_sim.player.cls);
                        g_sim.vitals.shields = sh > g_sim.vitals.max_shields
                                                   ? g_sim.vitals.max_shields
                                                   : sh;
                        g_sim.vitals.armor = ar > g_sim.vitals.max_armor
                                                 ? g_sim.vitals.max_armor
                                                 : ar;
                        g_sim.vitals.fuel = fuel > g_sim.vitals.max_fuel
                                          ? g_sim.vitals.max_fuel
                                          : fuel;
                        g_sim.vitals.deaths = deaths;
                        printf("Installed %s  (−%d cr, free %d t)  "
                               "S/A/F %.0f/%.0f/%d spd %d weap %d\n",
                               o->name, (int)price, g_sim.pilot.free_mass,
                               (double)g_sim.vitals.max_shields,
                               (double)g_sim.vitals.max_armor,
                               g_sim.vitals.max_fuel,
                               (int)g_sim.player.cls.speed,
                               g_sim.player.cls.weapon_count);
                    } else if (inventoried) {
                        /*
                         * The rebuild is what installs every ModType we
                         * act on, so a failure here means the purchase
                         * did nothing. Refund and take the item back
                         * rather than charging for a modification that
                         * was not applied — the PE never reaches this
                         * because its ship table is resident and cannot
                         * fail to rebuild. A consumed item (map, paint,
                         * record cleaner) has already had its effect and
                         * touched no inventory, so it takes no refund.
                         */
                        (void)nov_pilot_remove_outf(&g_sim.pilot, o->id, 1,
                                                    NULL);
                        g_sim.pilot.credits += (int)price;
                        printf("Could not install %s — nothing was "
                               "charged.\n", o->name);
                    }
                    if (nov_desc_load(&d, &store,
                                      nov_outf_desc_id(o->id)) ==
                        NOV_OK) {
                        print_desc_preview("  ", d.text);
                    }
        }
    }
}

/*
 * Leaving the outfitter: every owned oütf with Flags 0x0010 — permits
 * and other intangibles — is taken away, and the hull resettled.
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — match, its close path's
 * flag-0x10 sweep (the fuel/shield/armor clamp is the rebuild here).
 */
static void outfitter_checkout(void)
{
    int i;
    int swept = 0;

    for (i = 0; i < g_sim.pilot.inv_count; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf o;

        if (g_sim.pilot.inv[i].count <= 0 ||
            nov_type_parse("outf", &t) != NOV_OK) {
            continue;
        }
        ref = nov_store_find(&store, &t, g_sim.pilot.inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(&store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&o, g_sim.pilot.inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if ((o.flags & 0x0010) != 0) {
            (void)nov_pilot_remove_outf(&g_sim.pilot, o.id,
                                        g_sim.pilot.inv[i].count, NULL);
            swept++;
            i--;
        }
    }
    if (swept > 0) {
        player_refit_rebuild();
    }
}

/*
 * PE: none — SDL modal teardown; the PE's dialog loop just returns.
 */
static void trade_qty_close(void)
{
    trade_qty_open = 0;
    SDL_StopTextInput();
}

/*
 * The prompt's OK: one round of the accept loop. A refused entry is
 * refilled in place and the dialog stays up, exactly the PE's re-ask.
 *
 * PE: FUN_0049e8e0 [TradeQuantityPrompt] — match via
 * nov_trade_prompt_filter.
 */
static void trade_qty_ok(void)
{
    char refill[16];
    int n = nov_trade_prompt_filter(trade_qty_text, trade_qty_max, refill,
                                    sizeof(refill));

    if (n < 0) {
        snprintf(trade_qty_text, sizeof(trade_qty_text), "%s", refill);
        return;
    }
    trade_qty_close();
    if (trade_qty_mode == 2) {
        outfit_apply_sell(n);
    } else if (trade_qty_mode == 3) {
        outfit_apply_buy(n);
    } else if (trade_qty_mode == 4) {
        if (pui.gmb.pending_face >= 0) {
            nov_bar_gamble_play(&pui, &g_sim.pilot, pui.gmb.pending_face, n);
            pui.gmb.pending_face = -1;
            printf("Gamble: %s\n", pui.gmb.msg);
        }
    } else {
        trade_apply(trade_qty_mode, n);
    }
}

/*
 * Open the amount prompt over the trade center, prefilled with the cap:
 * buying, min(affordable, free hold, 32000); selling, min(held, 32000).
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its option-click arms of
 * items 0xd / 0xe (Mac optionKey 0x800; ours is Shift or Alt).
 */
static void trade_qty_start(int selling)
{
    int price;
    int max;
    char caption[96];

    if (g_sim.landed == NULL) {
        return;
    }
    price = trade_row_price(g_port.trade_sel);
    if (price <= 0) {
        printf("Trade: not available: %s\n",
               trade_row_name(g_port.trade_sel));
        return;
    }
    if (selling) {
        max = trade_row_held(g_port.trade_sel);
        if (max <= 0) {
            printf("Trade: none of %s in hold\n",
                   trade_row_name(g_port.trade_sel));
            return;
        }
    } else {
        int freeh = trade_free_hold();
        int afford = g_sim.pilot.credits / price;

        if (freeh < 1) {
            printf("Trade: hold full (%d/%d)\n",
                   nov_pilot_cargo_used(&g_sim.pilot), g_sim.pilot.cargo_cap);
            return;
        }
        max = afford < freeh ? afford : freeh;
    }
    if (max > 32000) {
        max = 32000; /* PE clamp before the dialog */
    }
    if (max < 0) {
        max = 0;
    }
    /*
     * PE caption: STR# 2002 [371] "Enter quantity:" for BOTH buying and
     * selling. FUN_0049e8e0 picks [372] "Amount to bet:" only when its
     * second argument is 2, and the only caller that passes 2 is the
     * bar's gamble (0047de03). The trade centre passes 0 and 1, the
     * outfitter 0 and 1. Selling used to be captioned by the casino.
     */
    if (nov_strl_get_one(&store, 2002, 371, caption,
                         sizeof(caption)) != NOV_OK) {
        snprintf(caption, sizeof(caption), "How many do you want to %s?",
                 selling ? "sell" : "buy");
    }
    snprintf(trade_qty_text, sizeof(trade_qty_text), "%d", max);
    build_trade_qty_dialog(&trade_qty_dlg, caption, trade_qty_text,
                           sizeof(trade_qty_text));
    trade_qty_mode = selling;
    trade_qty_max = max;
    trade_qty_open = 1;
    SDL_StartTextInput();
}

/*
 * PE: FUN_0049e8e0 [TradeQuantityPrompt] — subset, its OK / Cancel item
 * dispatch as key events; the OK arm is trade_qty_ok above.
 */
static void trade_qty_keydown(SDL_Event ev)
{
    if (ev.key.keysym.sym == SDLK_RETURN ||
        ev.key.keysym.sym == SDLK_KP_ENTER) {
        trade_qty_ok();
    } else if (ev.key.keysym.sym == SDLK_ESCAPE) {
        trade_qty_close();
    } else if (ev.key.keysym.sym == SDLK_BACKSPACE) {
        nov_dialog_backspace(&trade_qty_dlg);
    }
}

/*
 * The star map's Find box swallows every key while it is open.
 *
 * PE: FUN_004aab30 [SystemFinder] — subset, only Find / Cancel /
 * backspace; the prefix search behind them is map_find_apply.
 */
static void map_find_keydown(SDL_Event ev)
{
        if (ev.key.keysym.sym == SDLK_RETURN ||
            ev.key.keysym.sym == SDLK_KP_ENTER) {
            map_find_apply(&map, &galaxy, map_find_text,
                           g_sim.world.syst.hyperlinks);
            map_find_open = 0;
            SDL_StopTextInput();
        } else if (ev.key.keysym.sym == SDLK_ESCAPE) {
            map_find_open = 0;
            SDL_StopTextInput();
        } else if (ev.key.keysym.sym == SDLK_BACKSPACE) {
            nov_dialog_backspace(&map_find_dlg);
        }
        return;
}

/*
 * The selected target, revalidated. Slots are reused as ships come and
 * go, so a stored index can quietly come to mean a different ship; every
 * read goes through here and clears the stale one rather than trusting
 * a despawn hook to have fired.
 *
 * PE: none — PE's selection is ship+0x70 and every reader re-validates it
 * in place (docs/re/keys.md); we do that once, here.
 */
int nov_target_current(void)
{
    if (!nov_traffic_target_valid(&g_sim.traffic, g_sim.target)) {
        g_sim.target = -1;
    }
    return g_sim.target;
}

/*
 * The selected stellar's index, bounds-checked against the system that is
 * loaded now — reloading a system rebuilds the array under it.
 *
 * PE: none — the same discipline for PE's nav mode 2 (ship+0x6a/+0x6c).
 */
int nov_stellar_target_current(void)
{
    if (g_sim.stellar_target >= 0 &&
        (g_sim.stellar_target >= g_sim.world.stellar_count ||
         !g_sim.world.stellars[g_sim.stellar_target].valid)) {
        g_sim.stellar_target = -1;
    }
    return g_sim.stellar_target;
}

/*
 * The selected stellar itself, or NULL.
 *
 * PE: none — accessor over nov_stellar_target_current.
 */
const nov_stellar *nov_stellar_target(void)
{
    int i = nov_stellar_target_current();

    return i < 0 ? NULL : &g_sim.world.stellars[i];
}

/*
 * The landing refusals — PE TryLandOrDock 00457580, STR# 2002. Each
 * family is four consecutive entries picked by what the stellar is:
 * hypergate, wormhole, station, planet, in that order.
 *   [65] too far    [69] moving too fast    [73] disengage cloak
 */
enum { NOV_MSG_TOO_FAR = 65, NOV_MSG_TOO_FAST = 69, NOV_MSG_CLOAKED = 73 };

/*
 * Post the refusal for `base`, picking the entry that matches what the
 * stellar is.
 *
 * PE: FUN_00457580 [TryLandOrDock] — subset, only the refusal strings;
 * the gates that decide which one applies are nov_world_land_target.
 */
static void land_refuse(const nov_spob *sp, int base)
{
    char line[200];
    int off;

    if (sp == NULL) {
        return;
    }
    off = nov_spob_is_hypergate(sp)  ? 0
          : nov_spob_is_wormhole(sp) ? 1
          : (sp->flags1 & NOV_SPOB_STATION) != 0u ? 2
                                                  : 3;
    if (nov_strl_get_one(&store, 2002, base + off, line, sizeof(line)) ==
        NOV_OK) {
        nov_message_post(line);
    }
}

/*
 * One press in the plunder dialog — PE FUN_00482940's loop body. Each
 * take rolls the pre-action risk first: the crew can scuttle the ship
 * before you get the goods, and the odds rise with everything already
 * taken (nov_board_danger_mult).
 *
 * PE: FUN_00482940 — subset, one press of PE's plunder loop; PE stays in
 * its dialog until Abort, ours returns to the frame between presses.
 */
static void plunder_action(int item)
{
    nov_board_loot *lt = &g_port.board_loot;
    int bi = g_port.board_npc;
    char msg[160];
    unsigned roll;

    if (bi < 0 || bi >= NOV_MAX_NPCS) {
        g_port.board_npc = -1;
        return;
    }
    if (item == NOV_PLN_ABORT) {
        g_port.board_npc = -1;
        return;
    }
    roll = (unsigned)SDL_GetTicks() + (unsigned)item * 7u;

    if (item == NOV_PLN_CAPTURE) {
        if (lt->capture_pct <= 0) {
            return;
        }
        if ((int)(roll % 100u) < lt->capture_pct) {
            /*
             * One capture in ten ends with nothing: on a SUCCESSFUL
             * roll the PE rolls rnd(10) and, on zero, zeroes the
             * prize's shields, armour and fuel and posts STR# 2002 113
             * — the crew scuttling the ship rather than surrender it.
             */
            if (nov_rnd(10) == 0) {
                nov_npc *pn = &g_sim.traffic.npcs[bi];
                char line[160];

                pn->shields = 0.0f;
                pn->armor = 0.0f;
                line[0] = '\0';
                (void)nov_strl_get_one(&store, 2002, 113, line,
                                       sizeof(line));
                if (line[0] == '\0') {
                    snprintf(line, sizeof(line),
                             "The ship's crew destroys their ship rather "
                             "than let you have it.");
                }
                nov_message_post(line);
                g_port.board_npc = -1;
                return;
            }
            g_port.capture_prize = g_sim.traffic.npcs[bi].ship_id;
            g_port.capture_npc = bi;
            /*
             * Which ship you end up flying is the PLAYER's choice, not
             * an automatic swap (PE 00482940 → FUN_00497eb0): the
             * default is that the PRIZE becomes your escort and you
             * keep flying what you arrived in. Only when your own hull
             * has a Strength above zero does the PE even ask about
             * moving across.
             */
            if (g_sim.player.cls.strength > 0) {
                g_port.capture_ask = 1;
                build_confirm_dialog(&trade_qty_dlg,
                                     "Transfer to the captured ship?");
            } else {
                capture_finish(0);
            }
        } else {
            nov_message_post("Your boarding party was repelled.");
            nov_traffic_despawn(&g_sim.traffic, bi);
            g_port.board_npc = -1;
        }
        return;
    }

    /*
     * A greyed category never delivers its click in the PE — and in
     * particular it must not reach the risk roll: pressing an empty
     * button cannot get you scuttled.
     */
    if ((item == NOV_PLN_CREDITS && lt->credits <= 0) ||
        (item == NOV_PLN_CARGO &&
         (lt->cargo_type < 0 || lt->cargo_qty <= 0)) ||
        (item == NOV_PLN_AMMO &&
         (lt->outfit_id < 0 || lt->outfit_count <= 0)) ||
        (item == NOV_PLN_ENERGY && lt->fuel <= 0)) {
        return;
    }

    /* Risk check before the take, as the PE does. */
    if (nov_board_risk_triggers(g_port.board_danger, roll)) {
        char line[160];

        if (nov_strl_get_one(&store, 2002, 113, line, sizeof(line)) == NOV_OK) {
            nov_message_post(line); /* the security self-destruct */
        }
        nov_traffic_despawn(&g_sim.traffic, bi);
        g_port.board_npc = -1;
        return;
    }

    switch (item) {
    case NOV_PLN_CREDITS:
        if (lt->credits > 0) {
            g_sim.pilot.credits += lt->credits;
            snprintf(msg, sizeof(msg), "You took %d credits.", lt->credits);
            nov_message_post(msg);
            lt->credits = 0;
            g_port.board_danger *=
                nov_board_danger_mult(NOV_BOARD_TAKE_MONEY);
            g_port.board_took = 1;
        }
        break;
    case NOV_PLN_CARGO:
        if (lt->cargo_type >= 0 && lt->cargo_qty > 0) {
            int room = g_sim.pilot.free_mass;
            int take = lt->cargo_qty < room ? lt->cargo_qty : room;

            if (take <= 0) {
                if (nov_strl_get_one(&store, 2002, 114, msg, sizeof(msg)) ==
                    NOV_OK) {
                    nov_message_post(msg);
                }
                break;
            }
            g_sim.pilot.cargo[lt->cargo_type] += take;
            g_sim.pilot.free_mass -= take;
            snprintf(msg, sizeof(msg), "You took %d tons of cargo.", take);
            nov_message_post(msg);
            lt->cargo_qty = 0;
            lt->cargo_type = -1;
            g_port.board_danger *=
                nov_board_danger_mult(NOV_BOARD_TAKE_CARGO);
            g_port.board_took = 1;
        }
        break;
    case NOV_PLN_AMMO:
        if (lt->outfit_id >= 0 && lt->outfit_count > 0) {
            snprintf(msg, sizeof(msg), "You took %d rounds of ammunition.",
                     lt->outfit_count);
            nov_message_post(msg);
            (void)nov_pilot_add_outf(&g_sim.pilot, lt->outfit_id,
                                     lt->outfit_count, 0);
            lt->outfit_count = 0;
            lt->outfit_id = -1;
            g_port.board_danger *=
                nov_board_danger_mult(NOV_BOARD_TAKE_OUTFIT);
            g_port.board_took = 1;
        }
        break;
    case NOV_PLN_ENERGY:
        if (lt->fuel > 0) {
            int room = g_sim.vitals.max_fuel - g_sim.vitals.fuel;
            int take = lt->fuel < room ? lt->fuel : room;

            g_sim.vitals.fuel += take;
            snprintf(msg, sizeof(msg), "You took %d units of fuel.", take);
            nov_message_post(msg);
            lt->fuel = 0;
            g_port.board_danger *= nov_board_danger_mult(NOV_BOARD_TAKE_FUEL);
            g_port.board_took = 1;
        }
        break;
    default:
        break;
    }
}

/*
 * Show the post-accept briefing if the mission has one (Bible
 * BriefText). The dësc is expanded here, while the mission's
 * substitution context is still to hand, and the modal only holds text.
 *
 * PE: FUN_0043f100 [MisnBegin] — subset. After claiming the slot it
 * loads the runtime BriefText dësc (+0x35), expands it (FUN_004444f0)
 * and shows the generic text dialog FUN_004982a0 — which is what
 * LAND_BRIEF renders. Not carried from that site: the Flags 0x100
 * destination highlight it arms for the map behind the dialog, and the
 * LoadCargText dësc (+0x39) it shows when pickup mode 0 loads cargo on
 * the spot.
 */
static void show_mission_brief(const nov_misn *m)
{
    nov_desc dc;
    nov_desc_ctx ctx;

    g_port.brief_text[0] = '\0';
    if (m == NULL || m->brief_text < 128) {
        return;
    }
    memset(&dc, 0, sizeof(dc));
    if (nov_desc_load(&dc, &store, m->brief_text) != NOV_OK ||
        dc.text[0] == '\0') {
        return;
    }
    nov_desc_ctx_defaults(&ctx);
    ctx.player_name = g_sim.pilot.name;
    ctx.ship_type = g_sim.player.cls.name;
    ctx.ship_name = g_sim.pilot.ship_name;
    if (nov_desc_expand(g_port.brief_text, sizeof(g_port.brief_text), dc.text,
                        &ctx) != NOV_OK) {
        snprintf(g_port.brief_text, sizeof(g_port.brief_text), "%s", dc.text);
    }
    snprintf(g_port.brief_title, sizeof(g_port.brief_title), "%s", m->name);
    if (mode == MODE_LANDED) {
        g_port.brief_return = g_port.screen;
        g_port.screen = LAND_BRIEF;
    }
}

/*
 * Name the selected stellar, or say there is none.
 *
 * PE: none — a console aid; PE shows the selection in the nav readout.
 */
static void stellar_announce(void)
{
    const nov_stellar *st = nov_stellar_target();

    if (st == NULL) {
        printf("No stellar selected.\n");
        return;
    }
    printf("Destination: %s.\n", st->spob.name);
}

/*
 * Announce the selection the way the PE's status panel names it.
 *
 * PE: none — a console aid; the panel itself is resolve_status_target.
 */
static void target_announce(void)
{
    int ti = nov_target_current();

    if (ti < 0) {
        printf("No target.\n");
        return;
    }
    printf("Target: %s%s.\n", g_sim.traffic.npcs[ti].name,
           g_sim.traffic.npcs[ti].disabled ? " (disabled)" : "");
}

/*
 * Keys shared by flight, the maps and the g_sim.landed screens. Rebindable
 * controls: a remapped key is translated to the action's built-in key,
 * so every case keeps reading naturally while honouring the g_sim.player's
 * bindings. Keys bound to nothing pass through unchanged.
 *
 * PE: FUN_0044b120 — subset. The anchor is not a key dispatcher: it is
 * the whole per-frame player-ship update, with key tests interleaved
 * with GetMaxSpeed/GetAccel/AddPolar. Two behaviours it carries and we
 * do not: every action is EDGE-LATCHED on a per-key DAT_007cabXX byte,
 * so press-and-hold cannot repeat; and the read honours a global
 * keys-disabled flag and blacklists the five escort-group keys while a
 * menu is up (nov_keys_gate_allows models the predicate, not the latch).
 * The per-key sites are tabulated in docs/re/keys.md.
 */
static void game_keydown(SDL_Event ev)
{
    int canon = nov_keys_canonical(&prefs.keys, (int)ev.key.keysym.sym);

    switch (canon) {
    case SDLK_ESCAPE:
        if (mode == MODE_MAP) {
            /* PE FUN_004a8080: hop 1 becomes the destination. */
            nov_map_route_commit(&map, g_sim.world.syst.hyperlinks,
                                 &galaxy, &store);
            mode = MODE_SPACE;
            printf("Map closed.\n");
        } else if (mode == MODE_LANDED) {
            if (g_port.screen == LAND_OFFER) {
                if (g_port.offer_count > 0 &&
                    g_port.offer_sel >= 0 &&
                    g_port.offer_sel < g_port.offer_count) {
                    nov_misn_world mw;
                    nov_misn_world_init(
                        &mw, &store, g_sim.world.syst.id,
                        g_sim.landed ? g_sim.landed->spob.id : 0, &g_sim.cal);
                    mw.ranks = &ranks;
                    mw.legal = &g_sim.legal;
                    mw.legal_map = &legal_map;
                    mw.govts = &govts;
                    /*
                     * A mission the Bible marks non-refusable has no
                     * Refuse button in the PE's dialog, so every way of
                     * reaching one here has to accept it instead.
                     */
                    if (!nov_misn_refuse(
                            &g_sim.missions,
                            &g_port.offers[g_port.offer_sel].def,
                            &g_sim.pilot, &mw)) {
                        (void)nov_misn_accept_offer(
                            &g_sim.missions,
                            &g_port.offers[g_port.offer_sel],
                            &g_sim.pilot, &mw);
                        nov_misn_pool_remove(
                            &misn_pool,
                            g_port.offers[g_port.offer_sel].def.id);
                    } else {
                        /*
                         * Turned down here, so not offered here again
                         * until you go somewhere else (PE's
                         * DAT_00773eed).
                         */
                        nov_misn_offer_mark_refused(
                            &g_port.offer_state,
                            g_port.offers[g_port.offer_sel].def.id);
                    }
                    g_port.offer_count = 0;
                }
                g_port.screen = pui.offer_return != 0
                                  ? pui.offer_return
                                  : LAND_MISSIONS;
            } else if (g_port.screen == LAND_BRIEF) {
                g_port.screen = g_port.brief_return;
            } else if (g_port.screen == LAND_SHIPINFO) {
                g_port.screen = LAND_SHIPYARD;
            } else if (g_port.screen == LAND_GAMBLE ||
                       g_port.screen == LAND_NEWS ||
                       g_port.screen == LAND_PLAYER ||
                       g_port.screen == LAND_MAPINFO ||
                       g_port.screen == LAND_ESCORTS ||
                       g_port.screen == LAND_HIRE) {
                g_port.screen = LAND_BAR;
            } else if (g_port.screen != LAND_HUB) {
                if (g_port.screen == LAND_OUTFIT) {
                    /* PE 0048ea70 close path: the flag-0x10 sweep. */
                    outfitter_checkout();
                }
                g_port.screen = LAND_HUB;
                printf("Port hub.\n");
            } else {
                leave_and_form_escorts(&g_sim, &g_port, &store, &mode);
            }
        } else {
            running = 0;
        }
        break;
    case SDLK_q:
        if (mode == MODE_MAP) {
            mode = MODE_SPACE;
        } else if (mode == MODE_LANDED) {
            leave_and_form_escorts(&g_sim, &g_port, &store, &mode);
        } else {
            running = 0;
        }
        break;
    case SDLK_m:
        if (mode == MODE_SPACE) {
            mode = MODE_MAP;
            nov_galaxy_visit(&galaxy, g_sim.world.syst.id);
            map.pan_x = g_sim.world.syst.galaxy_x;
            map.pan_y = g_sim.world.syst.galaxy_y;
nov_map_borders_restart(&map);
            map.selected = g_sim.world.syst.id;
            printf("Star map: %d systems at %.0f%%. Tab cycles "
                   "the jump destination, +/- zoom, arrows pan, "
                   "Esc closes.\n",
                   galaxy.count, nov_map_zoom_percent(&map));
        } else if (mode == MODE_MAP) {
            mode = MODE_SPACE;
        }
        break;
    case SDLK_TAB:
        /*
         * The PE's map dialog accepts Tab as a hardwired
         * alternate for cycling the destination (004a78b6); in
         * flight only the bound key does it, which is the
         * backslash case below.
         */
        if (mode == MODE_MAP) {
            nov_i16 d;

            nov_map_cycle_dest(&map, g_sim.world.syst.hyperlinks, +1);
            d = nov_map_dest_syst(&map, g_sim.world.syst.hyperlinks);
            if (d >= 0) {
                map.selected = d;
                printf("Destination: %s\n", map_syst_name(&galaxy, d));
            } else {
                printf("No hyperlinks from %s.\n",
                       g_sim.world.syst.name);
            }
        }
        break;
    case SDLK_BACKSLASH:
        /*
         * PE slot 7 (0044b8b9): cycle the hyperspace destination
         * over syst.links[], in flight and on the map alike.
         */
        if (mode == MODE_MAP || mode == MODE_SPACE) {
            nov_i16 d;

            nov_map_cycle_dest(&map, g_sim.world.syst.hyperlinks, +1);
            d = nov_map_dest_syst(&map, g_sim.world.syst.hyperlinks);
            if (d >= 0) {
                if (mode == MODE_MAP) {
                    map.selected = d;
                }
                printf("Destination: %s\n", map_syst_name(&galaxy, d));
            } else {
                printf("No hyperlinks from %s.\n",
                       g_sim.world.syst.name);
            }
        }
        break;
    case SDLK_F10:
        fps_show = !fps_show;
        fps_frames = 0;
        fps_since = SDL_GetTicks();
        if (fps_show) {
            char fbuf[64];

            if (nov_strl_get_one(&store, 2002, 282, fbuf,
                                 sizeof(fbuf)) != NOV_OK) {
                snprintf(fbuf, sizeof(fbuf), "%s",
                         "Calculating FPS...");
            }
            printf("%s\n", fbuf);
        }
        break;
    case SDLK_F11:
        nov_profile_dump(NULL);
        break;
    case SDLK_F12:
        /*
         * PE FUN_004ca2c0 dumps the current g_sim.pilot to
         * pilotlog.txt beside the game data.
         */
        {
            char lp[600];

            snprintf(lp, sizeof(lp), "%s/pilotlog.txt", root);
            if (nov_pilotlog_write(lp, &g_sim.pilot, &g_sim.vitals,
                                   &g_sim.player.cls, &g_sim.world.syst,
                                   &g_sim.cal, &g_sim.missions,
                                   &store) == NOV_OK) {
                printf("Pilot log written: %s\n", lp);
            } else {
                printf("Pilot log FAILED: %s\n", lp);
            }
        }
        break;
    case SDLK_c:
        if (mode == MODE_MAP) {
            nov_map_route_clear(&map);
            printf("Route cleared.\n");
        }
        /*
         * The cloaking device. HandleShip 00434260 runs the level up and
         * down and charges the two ModVal nibbles for it; while it is up
         * the fire predicate FUN_00468990 refuses every weapon that is
         * not marked Flags2 0x4000.
         */
        if (mode == MODE_SPACE) {
            if (!g_sim.vitals.has_cloak) {
                nov_message_post("You have no cloaking device.");
            } else {
                g_sim.vitals.cloak_want = !g_sim.vitals.cloak_want;
                nov_message_post(g_sim.vitals.cloak_want
                                     ? "Cloaking device engaged."
                                     : "Cloaking device disengaged.");
            }
        }
        break;
    case SDLK_f:
        if (mode == MODE_MAP && !map_find_open) {
            build_map_find_dialog(&map_find_dlg, map_find_text,
                                  sizeof(map_find_text));
            map_find_open = 1;
            SDL_StartTextInput();
        }
        break;
    case SDLK_EQUALS:
    case SDLK_PLUS:
        if (mode == MODE_MAP && nov_map_zoom_in(&map)) {
            printf("Map zoom %.0f%%\n", nov_map_zoom_percent(&map));
        }
        break;
    case SDLK_MINUS:
        if (mode == MODE_MAP && nov_map_zoom_out(&map)) {
            printf("Map zoom %.0f%%\n", nov_map_zoom_percent(&map));
        }
        break;
    case SDLK_h:
        /*
         * PE has ONE map screen and it is the destination
         * picker: there is no separate hyperspace window
         * anywhere in the binary. H and M open the same thing;
         * the jump itself is a flight action.
         */
        if (mode == MODE_SPACE) {
            mode = MODE_MAP;
            nov_galaxy_visit(&galaxy, g_sim.world.syst.id);
            map.pan_x = g_sim.world.syst.galaxy_x;
            map.pan_y = g_sim.world.syst.galaxy_y;
nov_map_borders_restart(&map);
            map.selected = g_sim.world.syst.id;
            printf("Map: Tab cycles the jump destination, "
                   "+/- zoom (%.0f%%), Esc closes.\n",
                   nov_map_zoom_percent(&map));
        } else if (mode == MODE_MAP) {
            mode = MODE_SPACE;
        }
        break;
    case SDLK_LEFT:
    case SDLK_RIGHT:
        if (mode == MODE_MAP) {
            /* PE 004a74f0: arrows pan both axes. */
            int step = (int)(40.0f * map.scale);

            map.pan_x = (nov_i16)(map.pan_x +
                                  (canon == SDLK_RIGHT ? step : -step));
nov_map_borders_restart(&map);
        }
        break;
    case SDLK_UP:
        if (mode == MODE_MAP) {
            /* PE: arrows pan the map; they do not move a
             * selection cursor. Step by a tenth of a screen. */
            map.pan_y = (nov_i16)(map.pan_y -
                                  (int)(40.0f * map.scale));
nov_map_borders_restart(&map);
            break;
        }
        if (mode == MODE_LANDED) {
            if (g_port.screen == LAND_HUB && g_port.hub_n > 0) {
                hub_step(-1);
                printf("Port: %s\n", hub_name(g_port.hub_ids[g_port.hub_sel]));
            } else if (g_port.screen == LAND_OUTFIT &&
                       g_port.outfit_shop.count > 0) {
                g_port.outfit_shop.selected = (g_port.outfit_shop.selected +
                                               g_port.outfit_shop.count - 1) %
                                              g_port.outfit_shop.count;
                {
                    const nov_outf *o =
                        &g_port.outfit_shop.items[g_port.outfit_shop.selected];
                    printf("Outfit: %s  %d cr  mass %d  tech %d  "
                           "owned %d\n",
                           o->name, (int)o->cost, (int)o->mass,
                           (int)o->tech_level,
                           nov_pilot_owned(&g_sim.pilot, o->id));
                }
            } else if ((g_port.screen == LAND_SHIPYARD ||
                        g_port.screen == LAND_HIRE) &&
                       g_port.ship_shop.count > 0) {
                g_port.ship_shop.selected =
                    (g_port.ship_shop.selected + g_port.ship_shop.count - 1) %
                    g_port.ship_shop.count;
                {
                    const nov_ship_class *c =
                        &g_port.ship_shop.items[g_port.ship_shop.selected];
                    int net = (int)c->cost -
                              nov_port_trade_in_full(&g_sim.player.cls,
                                                     &g_sim.pilot, &store);
                    if (net < 0) {
                        net = 0;
                    }
                    printf("Ship: %s  list %d  net %d cr  tech %d\n",
                           c->name, (int)c->cost, net,
                           (int)c->tech_level);
                }
            } else if ((g_port.screen == LAND_MISSIONS ||
                        g_port.screen == LAND_BAR) &&
                       g_port.offer_count > 0) {
                g_port.offer_sel =
                    (g_port.offer_sel + g_port.offer_count - 1) %
                    g_port.offer_count;
                {
                    const nov_misn *m =
                        &g_port.offers[g_port.offer_sel].def;
                    printf("Mission: %s  pay %d\n", m->name,
                           (int)m->pay_val);
                }
            } else if (g_port.screen == LAND_TRADE) {
                do {
                    g_port.trade_sel = (g_port.trade_sel + 7) % 8;
                } while (trade_row_junk(g_port.trade_sel) < 0 &&
                         g_port.trade_sel >= NOV_CARGO_TYPES);
            }
        }
        break;
    case SDLK_DOWN:
        if (mode == MODE_MAP) {
            /* PE: arrows pan the map; they do not move a
             * selection cursor. Step by a tenth of a screen. */
            map.pan_y = (nov_i16)(map.pan_y +
                                  (int)(40.0f * map.scale));
nov_map_borders_restart(&map);
            break;
        }
        if (mode == MODE_LANDED) {
            if (g_port.screen == LAND_HUB && g_port.hub_n > 0) {
                hub_step(1);
                printf("Port: %s\n", hub_name(g_port.hub_ids[g_port.hub_sel]));
            } else if (g_port.screen == LAND_OUTFIT &&
                       g_port.outfit_shop.count > 0) {
                g_port.outfit_shop.selected =
                    (g_port.outfit_shop.selected + 1) %
                    g_port.outfit_shop.count;
                {
                    const nov_outf *o =
                        &g_port.outfit_shop.items[g_port.outfit_shop.selected];
                    printf("Outfit: %s  %d cr  mass %d  tech %d  "
                           "owned %d\n",
                           o->name, (int)o->cost, (int)o->mass,
                           (int)o->tech_level,
                           nov_pilot_owned(&g_sim.pilot, o->id));
                }
            } else if ((g_port.screen == LAND_SHIPYARD ||
                        g_port.screen == LAND_HIRE) &&
                       g_port.ship_shop.count > 0) {
                g_port.ship_shop.selected =
                    (g_port.ship_shop.selected + 1) % g_port.ship_shop.count;
                {
                    const nov_ship_class *c =
                        &g_port.ship_shop.items[g_port.ship_shop.selected];
                    int net = (int)c->cost -
                              nov_port_trade_in_full(&g_sim.player.cls,
                                                     &g_sim.pilot, &store);
                    if (net < 0) {
                        net = 0;
                    }
                    printf("Ship: %s  list %d  net %d cr  tech %d\n",
                           c->name, (int)c->cost, net,
                           (int)c->tech_level);
                }
            } else if ((g_port.screen == LAND_MISSIONS ||
                        g_port.screen == LAND_BAR) &&
                       g_port.offer_count > 0) {
                g_port.offer_sel =
                    (g_port.offer_sel + 1) % g_port.offer_count;
                {
                    const nov_misn *m =
                        &g_port.offers[g_port.offer_sel].def;
                    printf("Mission: %s  pay %d\n", m->name,
                           (int)m->pay_val);
                }
            } else if (g_port.screen == LAND_TRADE) {
                do {
                    g_port.trade_sel = (g_port.trade_sel + 1) % 8;
                } while (trade_row_junk(g_port.trade_sel) < 0 &&
                         g_port.trade_sel >= NOV_CARGO_TYPES);
            }
        }
        break;
    case SDLK_j:
        /*
         * The map never jumps (docs/re/map.md §12 row 15): picking a
         * system only arms the nav (+0x6a = 3, +0x6c = link index), and
         * the jump is a flight action. We used to jump straight out of
         * the map, which made J mean two different things depending on
         * which screen was up.
         */
        if (mode == MODE_SPACE) {
            /*
             * In flight, J jumps to the destination the map
             * committed — nov_map.h: "on closing the map, hop
             * 1 becomes the jump destination". Without this
             * branch the key only worked from inside the map
             * or the H overlay.
             */
            nov_i16 dest =
                nov_map_dest_syst(&map, g_sim.world.syst.hyperlinks);

            if (dest < 0) {
                printf("No hyperspace destination set — open the "
                       "map (M) and pick one.\n");
            } else if (begin_hyper_jump(&g_sim.hyper_state, &g_sim.player,
                                        &g_sim.vitals, &g_sim.world,
                                        &g_sim.pilot, &store,
                                        dest) == NOV_OK) {
                /*
                 * PE FUN_0046cdd0 returns the TOTAL number of hops, which
                 * is 1 + the summed ModVal of every ModType 32 outfit,
                 * floored at 1. pilot.multi_jump is that sum, and the hop
                 * we are starting here is the leading 1, so the hops still
                 * owed afterwards is the sum unchanged.
                 */
                g_tick.multi_jump_left = g_sim.pilot.multi_jump;
                /*
                 * Jumping out auto-aborts every Flags 0x0001 mission —
                 * PE FUN_00447d90 per slot. This is where the Flags
                 * 0x0008 fuel charge and Flags2 0x0002 consolation pay
                 * actually happen.
                 */
                {
                    int aborted = nov_misn_auto_abort_all(
                        &g_sim.missions, &g_sim.pilot, NULL,
                        &g_sim.vitals.fuel, &g_sim.cal);

                    if (aborted > 0) {
                        printf("%d mission%s auto-aborted on jump.\n",
                               aborted, aborted == 1 ? "" : "s");
                    }
                }
            }
        }
        break;
    case SDLK_l:
        if (mode == MODE_LANDED) {
            leave_and_form_escorts(&g_sim, &g_port, &store, &mode);
        } else if (mode == MODE_SPACE) {
            float nd = 0.0f;
            const nov_stellar *near;
            const nov_stellar *transit;
            /*
             * PE 0044bda6: L acts on the *selected* stellar, and when
             * nothing is selected it selects the nearest usable one
             * first (0044e8c0 → FUN_00462db0) and lands on that. So
             * pressing L near a planet still works without a selection,
             * and the selection leads when there is one.
             */
            if (nov_stellar_target() == NULL) {
                g_sim.stellar_target = nov_world_select_best(
                    &g_sim.world, g_sim.player.body.x, g_sim.player.body.y);
                if (g_sim.stellar_target >= 0) {
                    g_disp.stellar_flash = 256.0f;
                }
            }
            near = nov_stellar_target();
            if (near == NULL) {
                near = nov_world_nearest(&g_sim.world, g_sim.player.body.x,
                                         g_sim.player.body.y, &nd);
            }
            transit = nov_world_transit_target(
                &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
                g_sim.player.body.vx, g_sim.player.body.vy, 0.0f);
            g_sim.land_tgt = nov_world_land_update(
                &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
                g_sim.player.body.vx, g_sim.player.body.vy, 0.0f,
                &g_player_acc.land_dwell);
            /* Require dwell already satisfied (updated each frame). */
            if (g_sim.land_tgt == NULL) {
                g_sim.land_tgt = nov_world_land_target(
                    &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
                    g_sim.player.body.vx, g_sim.player.body.vy, 0.0f);
                if (g_sim.land_tgt != NULL &&
                    g_player_acc.land_dwell < NOV_LAND_DWELL_S) {
                    printf("Land: hold approach over %s "
                           "(%.2fs / %.2fs).\n",
                           g_sim.land_tgt->spob.name,
                           (double)g_player_acc.land_dwell,
                           (double)NOV_LAND_DWELL_S);
                    g_sim.land_tgt = NULL;
                }
            }
            if (transit != NULL &&
                (nov_spob_is_hypergate(&transit->spob) ||
                 nov_spob_is_wormhole(&transit->spob)) &&
                !land_status_ok(&transit->spob, &g_sim.missions,
                                &ranks, &govts, g_sim.pilot.legal,
                                nov_pilot_spob_dominated(&g_sim.pilot,
                                                         transit->spob.id))) {
                /*
                 * PE TryLandOrDock: the MinStatus gate runs
                 * before the dispatch on stellar type, so a
                 * hypergate (STR# 2002 81) or wormhole can
                 * refuse you exactly like a landing.
                 */
                land_status_deny(&store, &transit->spob);
            } else if (transit != NULL &&
                nov_spob_is_hypergate(&transit->spob)) {
                /* Using a gate lights it; only then does it
                 * run its opening/closing animation. */
                {
                    int gi;

                    for (gi = 0; gi < g_sim.world.stellar_count; gi++) {
                        if (&g_sim.world.stellars[gi] == transit) {
                            g_sim.world.stellars[gi].gate_active =
                                NOV_GATE_LIT_S;
                            break;
                        }
                    }
                }
                /* Hypergate: open g_sim.hyper map (not a port). */
                /*
                 * PE HypergateUse 00456480 clears the nav
                 * selection and opens the SAME map dialog in
                 * gate mode; the gate's own HyperLink targets
                 * are the only valid destinations.
                 */
                nov_i16 gd[8];
                int gn = 0;
                int gk;

                for (gk = 0; gk < 8; gk++) {
                    nov_i16 sid = map_spob_syst(
                        &galaxy, transit->spob.hyper_links[gk]);

                    if (transit->spob.hyper_links[gk] >= 128 &&
                        sid >= 0) {
                        gd[gn++] = sid;
                    }
                }
                if (gn > 0 && nov_map_gate_begin(&map, gd, gn) == 0) {
                    mode = MODE_MAP;
                    map.pan_x = g_sim.world.syst.galaxy_x;
                    map.pan_y = g_sim.world.syst.galaxy_y;
                    nov_map_borders_restart(&map);
                    printf(" - Please select a hypergate "
                           "destination - \n");
                } else {
                    printf("Hypergate %s: no links.\n",
                           transit->spob.name);
                }
            } else if (transit != NULL &&
                       nov_spob_is_wormhole(&transit->spob)) {
                /*
                 * Wormhole travel — PE FUN_00456ca0. A wormhole with its
                 * own HyperLink entries goes to a random one of THOSE;
                 * one without goes to a random other wormhole anywhere
                 * in the galaxy. It never reads the current system's
                 * hyperlinks, which is what this branch used to do.
                 */
                nov_i16 dest = nov_galaxy_wormhole_dest(
                    &galaxy, &store, &transit->spob, g_sim.world.syst.id,
                    flet_rnd);
                if (dest < 0) {
                    /* The PE's "wormhole is not connected" dialog. */
                    printf("This wormhole doesn't seem to lead "
                           "anywhere.\n");
                } else {
                    printf("Wormhole → system %d\n", (int)dest);
                    if (do_hyper_jump(&g_sim.player, &g_sim.world,
                                      &g_sim.combat, &g_sim.traffic,
                                      &g_sim.vitals, &g_sim.pilot, &store,
                                      &nebulae,
                                      &g_sim.active_nebu, ren, &nebu_tex,
                                      &nebu_w, &nebu_h, dest) == NOV_OK) {
                        /*
                         * The wormhole transit's white frame — same
                         * mechanism, same pref gate as the hypergate's.
                         *
                         * PE: 00456f15..00456f4e, inside WormholeUse
                         * FUN_00456ca0, CE pref hook 00872384 at
                         * 00456f27 — close (latched, not presented
                         * inline).
                         */
                        if (g_prefs_hyper_fx) {
                            g_disp.jump_flash = 1;
                        }
                        after_hyper_calendar(&g_sim.missions, &g_sim.cal,
                                             &g_sim.pilot, &store,
                                             g_sim.world.syst.id);
                        /* Legal standing is per system (PE DAT_00733bc8). */
                        g_sim.pilot.legal =
                            nov_legal_get(&g_sim.legal, g_sim.world.syst.id);
                        respawn_system_traffic(
                            &g_sim.traffic, &store, g_sim.world.syst.id,
                            g_sim.world.origin_x, g_sim.world.origin_y);
                        respawn_escorts(&g_sim.escorts, &g_sim.traffic, &store,
                                        g_sim.player.body.x,
                                        g_sim.player.body.y,
                                        g_sim.pilot.strict);
                        respawn_mission_specials(
                            &g_sim.missions, &g_sim.traffic, &store,
                            g_sim.world.syst.id, g_sim.player.body.x,
                            g_sim.player.body.y);
                        nov_galaxy_visit(&galaxy, g_sim.world.syst.id);
                        hyper_dests_build(&g_sim.hyper, &store,
                                          &g_sim.world.syst);
                        g_player_acc.land_dwell = 0.0f;
                        if (tex != NULL) {
                            SDL_DestroyTexture(tex);
                            tex = NULL;
                        }
                        last_frame = -1;
                    }
                }
            } else if (g_sim.land_tgt != NULL &&
                       !land_status_ok(&g_sim.land_tgt->spob, &g_sim.missions,
                                       &ranks, &govts,
                                       g_sim.pilot.legal,
                                       nov_pilot_spob_dominated(
                                           &g_sim.pilot,
                                           g_sim.land_tgt->spob.id))) {
                /*
                 * PE TryLandOrDock: status below MinStatus →
                 * denial line and no approach.
                 */
                land_status_deny(&store, &g_sim.land_tgt->spob);
            } else if (g_sim.land_tgt != NULL &&
                       g_sim.land_tgt->spob.land_fee > 0 &&
                       !nov_pilot_spob_visited(&g_sim.pilot,
                                               g_sim.land_tgt->spob.id) &&
                       g_sim.pilot.credits < g_sim.land_tgt->spob.land_fee) {
                /*
                 * PE TryLandOrDock: not enough credits for the
                 * fee → refused (STR# 2002 0x3d + 0x3f/0x40).
                 */
                {
                    char lead[96];
                    char tail[96];
                    char line[280];
                    const nov_spob *fs = &g_sim.land_tgt->spob;
                    int tidx = nov_spob_is_hypergate(fs)  ? 62
                               : (fs->flags1 & NOV_SPOB_STATION) != 0u ? 63
                                                                       : 64;

                    if (nov_strl_get_one(&store, 2002, 61, lead,
                                         sizeof(lead)) == NOV_OK &&
                        nov_strl_get_one(&store, 2002, tidx, tail,
                                         sizeof(tail)) == NOV_OK) {
                        snprintf(line, sizeof(line), "%s %d credits %s", lead,
                                 fs->land_fee - g_sim.pilot.credits, tail);
                        nov_message_post(line);
                    }
                }
            } else if (g_sim.land_tgt != NULL) {
                mode = MODE_LANDED;
                g_sim.landed = g_sim.land_tgt;
                g_sim.player.body.vx = 0.0f;
                g_sim.player.body.vy = 0.0f;
                g_player_acc.land_dwell = 0.0f;
                /* PE charges the fee once, on first landing. */
                if (g_sim.land_tgt->spob.land_fee > 0 &&
                    !nov_pilot_spob_visited(&g_sim.pilot,
                                            g_sim.land_tgt->spob.id)) {
                    g_sim.pilot.credits -= g_sim.land_tgt->spob.land_fee;
                    if (g_sim.pilot.credits < 0) {
                        g_sim.pilot.credits = 0;
                    }
                    printf("Paid a $%d %s fee at %s.\n",
                           g_sim.land_tgt->spob.land_fee,
                           (g_sim.land_tgt->spob.flags1 &
                            NOV_SPOB_STATION) != 0u
                               ? "docking"
                               : "landing",
                           g_sim.land_tgt->spob.name);
                }
                nov_pilot_spob_mark_visited(&g_sim.pilot,
                                            g_sim.land_tgt->spob.id);
                enter_landed(g_sim.land_tgt, &g_sim, &g_port, &store, ren,
                                 &ambient_timer);
                nov_port_ui_bind_hub(&pui, g_port.hub_ids, g_port.hub_n,
                                     &g_port.hub_sel);
            } else if (near == NULL) {
                nov_message_post("No stellar objects present.");
            } else if (nov_spob_is_transit(&near->spob)) {
                land_refuse(&near->spob, NOV_MSG_TOO_FAR);
            } else if (!nov_spob_can_land_state(&near->spob,
                                                near->destroyed)) {
                /*
                 * TryLandOrDock applies FUN_0046e3f0 and nothing more —
                 * no uninhabited filter. An uninhabited stellar that
                 * sets CanLand is landable in the original, and the
                 * explicit UNINHABITED rejection that used to be here
                 * refused it.
                 */
                /*
                 * PE composes "Your ship is unable to <land on|dock at>
                 * <name>." from STR# 2002 [84] + [87|88] + name.
                 */
                char lead[96];
                char verb[64];
                char line[420];

                if (nov_strl_get_one(&store, 2002, 84, lead, sizeof(lead)) ==
                        NOV_OK &&
                    nov_strl_get_one(&store, 2002,
                                     (near->spob.flags1 & NOV_SPOB_STATION) !=
                                             0u
                                         ? 87
                                         : 88,
                                     verb, sizeof(verb)) == NOV_OK) {
                    snprintf(line, sizeof(line), "%s %s%s.", lead, verb,
                             near->spob.name);
                    nov_message_post(line);
                }
            } else {
                float adx = g_sim.player.body.x - near->wx;
                float ady = g_sim.player.body.y - near->wy;
                float avx = g_sim.player.body.vx;
                float avy = g_sim.player.body.vy;
                if (adx < 0.0f) {
                    adx = -adx;
                }
                if (ady < 0.0f) {
                    ady = -ady;
                }
                if (avx < 0.0f) {
                    avx = -avx;
                }
                if (avy < 0.0f) {
                    avy = -avy;
                }
                if (adx >= near->radius || ady >= near->radius) {
                    land_refuse(&near->spob, NOV_MSG_TOO_FAR);
                } else if (avx > NOV_LAND_VMAX_CS ||
                           avy > NOV_LAND_VMAX_CS) {
                    land_refuse(&near->spob, NOV_MSG_TOO_FAST);
                }
                /*
                 * Inside the box and slow enough: the approach dwell is
                 * still counting. The PE has no message for that state
                 * and neither do we — the brackets are the feedback.
                 */
            }
        }
        break;
    case SDLK_v:
        /*
         * Sell the selected outfit (PE 0048ea70 item 4): guards, the
         * same-visit full refund, OnSell and the refit rebuild live in
         * outfit_apply_sell; the modifier opens the amount prompt.
         */
        if (mode == MODE_LANDED && g_port.screen == LAND_OUTFIT &&
            g_port.outfit_shop.count > 0) {
            if ((ev.key.keysym.mod & (KMOD_SHIFT | KMOD_ALT)) != 0) {
                const nov_outf *o =
                    &g_port.outfit_shop.items[g_port.outfit_shop.selected];
                int max = nov_pilot_owned(&g_sim.pilot, o->id);

                if (max > 32000) {
                    max = 32000;
                }
                if (max > 1) {
                    char caption[96];

                    /* Selling outfits is mode 1 in the PE, so [371]. */
                    if (nov_strl_get_one(&store, 2002, 371, caption,
                                         sizeof(caption)) != NOV_OK) {
                        snprintf(caption, sizeof(caption),
                                 "How many do you want to sell?");
                    }
                    snprintf(trade_qty_text, sizeof(trade_qty_text), "%d",
                             max);
                    build_trade_qty_dialog(&trade_qty_dlg, caption,
                                           trade_qty_text,
                                           sizeof(trade_qty_text));
                    trade_qty_mode = 2;
                    trade_qty_max = max;
                    trade_qty_open = 1;
                    SDL_StartTextInput();
                } else {
                    outfit_apply_sell(1);
                }
            } else {
                outfit_apply_sell(1);
            }
        } else if (mode == MODE_LANDED && g_port.screen == LAND_TRADE &&
                   g_sim.landed != NULL) {
            /*
             * PE 0048c730 item 0xe: a plain Sell moves ten units (or the
             * whole hold when smaller); the modifier opens the amount
             * prompt.
             */
            if ((ev.key.keysym.mod & (KMOD_SHIFT | KMOD_ALT)) != 0) {
                trade_qty_start(1);
            } else {
                int price = trade_row_price(g_port.trade_sel);
                int held = trade_row_held(g_port.trade_sel);

                if (price <= 0) {
                    printf("Trade: not sold here: %s\n",
                           trade_row_name(g_port.trade_sel));
                } else if (held <= 0) {
                    printf("Trade: none of %s in hold\n",
                           trade_row_name(g_port.trade_sel));
                } else {
                    trade_apply(1, nov_trade_click_qty(held, held, 0));
                }
            }
        }
        break;
    case SDLK_x:
        /*
         * Eject (PE key slot 27, 004510b9). The hull stays where it is,
         * disabled, with the shields and armour it had left — you can
         * go back and board your own ship — and you fly off in ship
         * 895, "Escape Pod".
         */
        if (mode == MODE_SPACE) {
            nov_i16 pod = -1;

            if (!player_eject(&g_sim.pilot, &g_sim.traffic, &store,
                              g_sim.player.body.x, g_sim.player.body.y,
                              g_sim.player.body.vx, g_sim.player.body.vy,
                              g_sim.player.body.heading_deg, g_sim.player.id,
                              g_sim.vitals.shields, g_sim.vitals.armor,
                              &pod)) {
                nov_message_post("You have no escape pod.");
            } else {
                g_sim.player.id = pod;
                if (nov_port_rebuild_ship(&g_sim.player.cls, &store, pod,
                                          &g_sim.pilot) == NOV_OK) {
                    nov_combat_free(&g_sim.combat);
                    nov_combat_init(&g_sim.combat);
                    (void)nov_combat_load_ship(&g_sim.combat, &store,
                                               &g_sim.player.cls);
                    nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
                    sync_status_bar_intf();
                }
                nov_message_post("You eject in your escape pod.");
            }
        }
        break;
    case SDLK_k:
        /*
         * Jettison (PE key slot 26, 00451907): dump the hold overboard.
         * The PE reads Alt at the same site to decide whether mission
         * cargo goes with it — and that aborts those missions.
         */
        if (mode == MODE_SPACE) {
            nov_misn_world mw;
            int lost = 0;
            int tons;
            int with_misn = (ev.key.keysym.mod & KMOD_ALT) != 0;

            nov_misn_world_init(&mw, &store, g_sim.world.syst.id,
                                g_sim.landed ? g_sim.landed->spob.id : 0,
                                &g_sim.cal);
            mw.ranks = &ranks;
            mw.legal = &g_sim.legal;
            mw.legal_map = &legal_map;
            mw.govts = &govts;
            tons = jettison_cargo(&g_sim.pilot, &g_sim.traffic,
                                  &g_sim.missions, &mw, g_sim.player.body.x,
                                  g_sim.player.body.y, g_sim.player.body.vx,
                                  g_sim.player.body.vy,
                                  g_sim.player.body.heading_deg, with_misn,
                                  &lost);
            if (tons <= 0) {
                nov_message_post("There is nothing in your hold to dump.");
            } else {
                char line[160];

                snprintf(line, sizeof(line),
                         lost > 0 ? "Jettisoned %d tons — %d mission%s lost."
                                  : "Jettisoned %d tons.",
                         tons, lost, lost == 1 ? "" : "s");
                nov_message_post(line);
            }
        }
        break;
    case SDLK_d:
        /*
         * PE 0047e470 epilogue: dismissing an escort clears
         * its parent, restores the hull's default AiType and
         * sends it out of the system (00410670).
         */
        if (mode == MODE_SPACE && g_port.escort_hail_npc >= 0 &&
            g_port.escort_hail_npc < NOV_MAX_NPCS &&
            g_sim.traffic.npcs[g_port.escort_hail_npc].alive) {
            nov_npc *en = &g_sim.traffic.npcs[g_port.escort_hail_npc];
            printf("%s has been dismissed.\n", en->name);
            en->parent = -1;
            en->role = 0;
            en->ai_type = NOV_AITYPE_WIMPY_TRADER;
            en->ai_order = NOV_AIO_HYPOUT;
            en->ai_state = NOV_AI_CRUISE;
            en->fof = NOV_FOF_NEUTRAL;
            g_port.escort_hail_npc = -1;
        }
        break;
    case SDLK_n:
        /* Decline a pending hail offer (PE runs OnRefuse). */
        if (mode == MODE_SPACE && g_port.pending_misn_id >= 128) {
            nov_misn_world mw;
            nov_misn_world_init(&mw, &store, g_sim.world.syst.id, 0,
                                &g_sim.cal);
            mw.ranks = &ranks;
            mw.legal = &g_sim.legal;
            mw.legal_map = &legal_map;
            mw.govts = &govts;
            if (nov_misn_refuse(&g_sim.missions, &g_port.pending_misn,
                                &g_sim.pilot, &mw)) {
                printf("Job declined.\n");
            } else {
                (void)nov_misn_accept(&g_sim.missions, &g_port.pending_misn,
                                      &g_sim.pilot, &mw);
                printf("This one cannot be refused.\n");
            }
            g_port.pending_misn_id = -1;
        } else if (mode == MODE_SPACE) {
            /*
             * PE: alt-N drops the target (0044b824), plain N the
             * hyperspace destination (0044de40) — one key, two
             * clears, split by the modifier.
             */
            if ((SDL_GetModState() & KMOD_ALT) != 0) {
                g_sim.target = -1;
                printf("Target cleared.\n");
            } else {
                map.nav_mode = NOV_NAV_OFF;
                map.nav_index = -1;
                printf("Destination cleared.\n");
            }
        }
        break;
    case SDLK_y:
        /* Accept a pending offer, else hail (00454910). */
        if (mode == MODE_SPACE && g_port.pending_misn_id >= 128) {
            nov_misn_world mw;
            nov_misn_world_init(&mw, &store, g_sim.world.syst.id, 0,
                                &g_sim.cal);
            mw.ranks = &ranks;
            mw.legal = &g_sim.legal;
            mw.legal_map = &legal_map;
            mw.govts = &govts;
if (nov_misn_accept(&g_sim.missions, &g_port.pending_misn, &g_sim.pilot,
                    &mw) >= 0) {
                printf("Mission %d accepted.\n",
                       (int)g_port.pending_misn_id);
                /*
                 * Flags 0x0008 used to be charged here, on acceptance.
                 * The PE charges it in the auto-abort function
                 * (FUN_00447d90) and nowhere else — the flag reads
                 * "takes 100 units of fuel ON AUTO-ABORT". Moved there.
                 */
} else {
                printf("Cannot accept: no room for the "
                       "cargo.\n");
}
            g_port.pending_misn_id = -1;
            break;
        }
        if (mode == MODE_SPACE) {
            nov_hail_in hin;
            nov_hail_out hout;
            /*
             * PE 00454910 hails whatever the player has targeted, friend
             * or foe. That target now exists, so the old "nearest ship"
             * stand-in is gone; with nothing selected there is nothing
             * to hail, which is what the PE does too.
             */
            int ti = nov_target_current();
            memset(&hin, 0, sizeof(hin));
            hin.self_cloaked = 0;
            hin.self_disabled = !g_sim.vitals.alive;
            hin.self_jumping = g_sim.hyper_state.active;
            if (ti >= 0) {
                const nov_npc *tn = &g_sim.traffic.npcs[ti];
                const nov_govt *tg =
                    tn->gov >= 128
                        ? nov_govt_get(&govts, tn->gov)
                        : NULL;
                hin.has_target = 1;
                hin.target_disabled = tn->disabled;
                hin.target_is_hector = tn->is_hector;
                hin.target_is_player_escort = (tn->role == 1);
                hin.target_govt_flags =
                    tg != NULL ? tg->flags : 0u;
                {
                    /* The hull type's inherent govt, for the two-govt
                     * no-comm test (class +0x9f6 → gövt Flags). */
                    nov_i16 ig = tn->cls.inherent_govt;
                    const nov_govt *ihg =
                        ig >= 0 ? nov_govt_get(&govts, (nov_i16)(ig + 128))
                                : NULL;

                    hin.target_hull_govt_flags =
                        ihg != NULL ? ihg->flags : 0u;
                }
                hin.target_govt_flags2 =
                    tg != NULL ? tg->flags2 : 0u;
                hin.target_hostile =
                    tn->ai_state == NOV_AI_ENGAGE;
                hin.target_fof = tn->fof;
                hin.target_ai_type = tn->ai_type;
                hin.player_respected =
                    g_sim.pilot.combat_rating > 100 && g_sim.pilot.legal >= 0;
            }
            nov_hail_try(&hin, &hout);
            if (hout.result == NOV_HAIL_OK) {
                char line[220];
                const nov_npc *tn = &g_sim.traffic.npcs[ti];
                int shifted =
                    (SDL_GetModState() & KMOD_SHIFT) != 0;
                if (nov_hail_message(&store, hout.msg,
                                     rand() % 5, line,
                                     sizeof(line)) == NOV_OK &&
                    line[0] != '\0') {
                    printf("%s: %s\n", tn->name, line);
                    /*
                     * PE DLOG 1007: the reply opens the comms dialog
                     * rather than only being narrated.
                     */
                    snprintf(g_port.comm_msg, sizeof(g_port.comm_msg), "%s",
                             line);
                    {
                        const nov_govt *cg =
                            tn->gov >= 128 ? nov_govt_get(&govts, tn->gov)
                                           : NULL;

                        snprintf(g_port.comm_class,
                                 sizeof(g_port.comm_class), "%s%s%s%s",
                                 tn->cls.name, cg != NULL ? " (" : "",
                                 cg != NULL ? cg->name : "",
                                 cg != NULL ? ")" : "");
                    }
                    snprintf(g_port.comm_status, sizeof(g_port.comm_status),
                             "%s",
                             tn->disabled      ? "Disabled"
                             : tn->role == 1   ? "Escort"
                             : tn->fof == NOV_FOF_HOSTILE ? "Hostile"
                                                          : "Neutral");
                    g_port.comm_pict =
                        tn->ship_id >= 128
                            ? (nov_i16)(5000 + tn->ship_id - 128)
                            : (nov_i16)-1;
                    /*
                     * FUN_004a0bc0's item selection: a bribe-taking
                     * government swaps the set, and the middle label
                     * follows the target's state.
                     */
                    g_port.comm_bribe =
                        (hin.target_govt_flags2 & 0x0001u) != 0u;
                    if (hin.target_hostile) {
                        g_port.comm_middle = NOV_BTN_BEG_MERCY;
                    } else if (nov_hail_is_own_escort(tn->role == 1,
                                                      tn->ai_type, 0)) {
                        g_port.comm_middle = NOV_BTN_RELEASE;
                    } else {
                        g_port.comm_middle = NOV_BTN_REQUEST_ASSIST;
                    }
                    g_port.comm_npc = ti;
                }
                /*
                 * Alt+Y = comm button 3, "ask for info".
                 * Your own escort gets PE's command menu
                 * instead, where D dismisses it.
                 */
                if ((SDL_GetModState() & KMOD_ALT) != 0) {
                    if (nov_hail_is_own_escort(tn->role == 1,
                                               tn->ai_type, 0)) {
                        printf("%s awaits orders. Press D to "
                               "dismiss it.\n", tn->name);
                        g_port.escort_hail_npc = ti;
                    } else {
                        int imsg = nov_hail_info(
                            tn->disabled,
                            (hin.target_govt_flags2 &
                             0x0001u) != 0u,
                            hin.target_hostile,
                            tn->fof != NOV_FOF_HOSTILE);
                        if (imsg == NOV_HAIL_MSG_GREETING) {
                            printf("%s: %s\n", tn->name,
                                   "(transmits its "
                                   "identification)");
                        } else if (nov_hail_message(
                                       &store, imsg,
                                       rand() % 5, line,
                                       sizeof(line)) ==
                                   NOV_OK) {
                            printf("%s: %s\n", tn->name, line);
                        }
                    }
                    (void)nov_sound_play("comm");
                    break;
                }
                /*
                 * Ctrl+Y = the comm dialog's bribe path
                 * (0047e470): an attacker that takes
                 * bribes names a price scaled by its mood.
                 */
                if ((SDL_GetModState() & KMOD_CTRL) != 0 &&
                    hin.target_hostile) {
                    float mood = nov_hail_mood(rand(), rand(),
                                               rand());
                    int bribable = nov_hail_bribable(
                        tn->gov, hin.target_govt_flags,
                        tn->ai_type, tn->is_hector);
                    /*
                     * The demand is the shared player-wealth figure
                     * (PE DAT_007d17e4), plus 1000 for every earlier
                     * insult this session — not a per-ship price.
                     */
                    int demand = nov_hail_assist_price(
                                     g_sim.pilot.credits, mood,
                                     (hin.target_govt_flags &
                                      NOV_GOVT_GREEDY_BRIBE) != 0u,
                                     rand(), 0) +
                                 g_bribe_extra;
                    /* Headless: accept when affordable, else haggle. */
                    int accept = g_sim.pilot.credits >= demand;
                    nov_hail_bribe_result br = nov_hail_bribe_resolve(
                        bribable, accept, rand() % 100, &demand,
                        g_sim.pilot.credits);
                    if (bribable) {
                        printf("%s demands %d credits.\n",
                               tn->name, demand);
                    }
                    if (nov_hail_message(
                            &store, nov_hail_bribe_msg(br),
                            rand() % 5, line,
                            sizeof(line)) == NOV_OK &&
                        line[0] != '\0') {
                        printf("%s: %s\n", tn->name, line);
                    }
                    if (br == NOV_HAIL_BRIBE_PAID) {
                        /* PE: pay, it turns AiType 1 and
                         * g_sim.hyper-outs. */
                        g_sim.pilot.credits -= demand;
                        g_bribe_extra = 0;
                        g_sim.traffic.npcs[ti].ai_type =
                            NOV_AITYPE_WIMPY_TRADER;
                        g_sim.traffic.npcs[ti].ai_order =
                            NOV_AIO_HYPOUT;
                        g_sim.traffic.npcs[ti].ai_state =
                            NOV_AI_CRUISE;
                        g_sim.traffic.npcs[ti].took_damage = 0;
                    } else if (br ==
                               NOV_HAIL_BRIBE_INSULTED) {
                        /* PE FUN_00410700: it attacks, and the next
                         * demand rises 1000 for good. */
                        g_sim.traffic.npcs[ti].ai_state =
                            NOV_AI_ENGAGE;
                        g_sim.traffic.npcs[ti].fof =
                            NOV_FOF_HOSTILE;
                        g_bribe_extra += 1000;
                    }
                    (void)nov_sound_play("comm");
                    break;
                }
                /*
                 * Shift+Y = the comm dialog's "request
                 * assistance" button (0047e470 item 2):
                 * PE rolls a mood multiplier when the
                 * channel opens and answers from it.
                 */
                if (shifted) {
                    nov_hail_assist_in ain;
                    int amsg;
                    int assist_always;
                    int assist_free;
                    memset(&ain, 0, sizeof(ain));
                    ain.target_disabled = tn->disabled;
                    /* Flags2 0x0008 answers with silence, not a refusal. */
                    ain.target_no_greet =
                        (hin.target_govt_flags2 & 0x0008u) != 0u;
                    ain.target_ai_type = tn->ai_type;
                    ain.target_hostile = hin.target_hostile;
                    /* PE: low fuel (with a real tank) or
                     * a disabled g_sim.player — not hull damage. */
                    ain.player_in_trouble =
                        (g_sim.vitals.fuel < (int)NOV_HAIL_FUEL_LOW &&
                         g_sim.vitals.max_fuel > 0) ||
                        !g_sim.vitals.alive;
                    /* PE IsBusy: order outside {0,1,2,7,0x14}. */
                    ain.target_busy =
                        tn->ai_order != NOV_AIO_HIJACK &&
                        tn->ai_order != NOV_AIO_GOSTEL &&
                        tn->ai_order != NOV_AIO_HYPOUT &&
                        tn->ai_order != NOV_AIO_INSPECT;
                    ain.player_credits = g_sim.pilot.credits;
                    ain.accepts = (rand() % 5) != 0;
                    ain.mood = nov_hail_mood(rand(), rand(),
                                             rand());
                    /*
                     * Rank 0x0400 (PE HailShip 0047ecb1):
                     * assistance can always be requested —
                     * skip the willingness and pay/refuse
                     * path entirely and also summon the
                     * ship's reinforcements. Rank 0x0800 /
                     * gövt Flags2 0x0010 (0047ecc1/ecbf):
                     * the help itself is free.
                     */
                    assist_always = nov_rank_grants(
                        &ranks, &govts, tn->gov,
                        NOV_RANK_F_ALWAYS_ASSIST);
                    assist_free =
                        assist_always ||
                        nov_rank_grants(
                            &ranks, &govts, tn->gov,
                            NOV_RANK_F_FREE_REPAIR) ||
                        (hin.target_govt_flags2 &
                         NOV_GOVT2_ROADSIDE_ASSIST) != 0u;
                    if (assist_always) {
                        ain.accepts = 1;
                        ain.target_no_greet = 0;
                        ain.target_busy = 0;
                    }
                    amsg = nov_hail_assist(&ain);
                    if (amsg == NOV_HAIL_MSG_ON_MY_WAY &&
                        !assist_free) {
                        int fee = nov_hail_assist_price(
                            g_sim.pilot.credits, ain.mood,
                            (hin.target_govt_flags &
                             NOV_GOVT_GREEDY_BRIBE) != 0u,
                            rand(), g_assist_refusals);
                        if (g_sim.pilot.credits < fee) {
                            amsg = NOV_HAIL_MSG_PAY_FIRST;
                            g_assist_refusals++;
                        } else {
                            printf("%s charges %d credits "
                                   "for the service.\n",
                                   tn->name, fee);
                            g_sim.pilot.credits -= fee;
                            g_assist_refusals = 0;
                        }
                    }
                    if (nov_hail_message(&store, amsg,
                                         rand() % 5, line,
                                         sizeof(line)) ==
                            NOV_OK &&
                        line[0] != '\0') {
                        printf("%s: %s\n", tn->name, line);
                    }
                    if (amsg == NOV_HAIL_MSG_ON_MY_WAY) {
                        /*
                         * PE 00410c30 / 00410c70: clear the
                         * grudge, target the g_sim.player, and
                         * take Refuel (9) — or Repair (0xF)
                         * when the g_sim.player is disabled.
                         */
                        nov_npc *an = &g_sim.traffic.npcs[ti];
                        /*
                         * The PE dispatches Repair on IsDisabled(player),
                         * not on death — a disabled-but-alive hulk (armour
                         * at or below zero) needs the repair ship, not a
                         * refueller. Passing "not alive" gave a live hulk
                         * the wrong helper.
                         */
                        nov_hail_dispatch dsp = nov_hail_dispatch_for(
                            !g_sim.vitals.alive ||
                            g_sim.vitals.armor <= 0.0f);
                        an->took_damage = 0;
                        an->ai_state = NOV_AI_CRUISE;
                        an->fof = NOV_FOF_FRIENDLY;
                        an->has_dest = 0;
                        an->ai_order =
                            dsp == NOV_HAIL_DISPATCH_REPAIR
                                ? NOV_AIO_REPAIR
                                : NOV_AIO_REFUEL;
                        an->assist_target = 1;
                        /*
                         * Rank 0x0400 also summons the
                         * ship's reinforcements to help
                         * (PE 00413610(ship, 1)). They
                         * spawn on the ship's own side;
                         * FOF sorts out whom they fight.
                         */
                        if (assist_always &&
                            g_sim.world.syst.reinforce_fleet >= 128) {
                            int rfi =
                                g_sim.world.syst.reinforce_fleet - 128;
                            const nov_flet *rf =
                                (rfi >= 0 &&
                                 rfi < NOV_FLET_MAX &&
                                 flets.loaded[rfi])
                                    ? &flets.f[rfi]
                                    : NULL;
                            nov_i16 ships[32];
                            int rn2 = rf != NULL
                                ? nov_flet_roster(
                                      rf, ships,
                                      (int)(sizeof(ships) /
                                            sizeof(ships[0])),
                                      flet_rnd)
                                : 0;
                            int k;
                            int up = 0;
                            for (k = 0; k < rn2; k++) {
                                int slot =
                                    nov_traffic_spawn_special(
                                        &g_sim.traffic, &store,
                                        ships[k],
                                        g_sim.player.body.x +
                                            (float)(rand() %
                                                    800 - 400),
                                        g_sim.player.body.y +
                                            (float)(rand() %
                                                    800 - 400),
                                        (float)(rand() % 360),
                                        NOV_FOF_FRIENDLY, 0);
                                if (slot < 0) {
                                    break;
                                }
                                g_sim.traffic.npcs[slot].gov =
                                    rf->govt;
                                up++;
                            }
                            if (up > 0) {
                                printf("%s summons a %s "
                                       "escort to assist "
                                       "you.\n",
                                       tn->name, rf->name);
                            }
                        }
                    }
                }
                /*
                 * PE 00454910: a përs ship with a
                 * LinkMission and without flag 0x0200
                 * offers that mission when hailed.
                 * Accepting applies flag 0x0100 (retire
                 * the përs) and 0x0800 (it g_sim.hyper-outs).
                 */
                if (tn->pers_id >= 128) {
                    nov_pers pr;
                    if (nov_pers_load(&pr, &store,
                                      tn->pers_id) == NOV_OK &&
                        nov_pers_offers_mission(&pr)) {
                        nov_misn_world mw;
                        nov_misn def;
                        nov_misn_world_init(&mw, &store,
                                            g_sim.world.syst.id, 0,
                                            &g_sim.cal);
                        mw.ranks = &ranks;
                        mw.legal = &g_sim.legal;
                        mw.legal_map = &legal_map;
                        mw.govts = &govts;
                        nov_type mt;
                        const nov_res_ref *mref;
                        nov_u32 mlen = 0;
                        const nov_u8 *mblob = NULL;
                        (void)nov_type_parse("misn", &mt);
                        mref = nov_store_find(&store, &mt,
                                              pr.link_mission);
                        if (mref != NULL) {
                            mblob = nov_store_data(&store, mref,
                                                   &mlen);
                        }
                        nov_u32 hail_contrib[2];

                        player_contrib_mask(&store, &g_sim, hail_contrib);
                        /*
                         * The PE gates a hailed ship's mission through
                         * MisnAvail in ship-offer mode before it says a
                         * word (00454c73). We used to offer it on sight,
                         * so a përs handed over its job whatever your
                         * bits, record, rating or hold said — and again
                         * every time you hailed it.
                         */
                        if (mblob != NULL &&
                            nov_misn_parse(&def,
                                           pr.link_mission,
                                           mref->name, mblob,
                                           (size_t)mlen) ==
                                NOV_OK &&
                            nov_misn_offer_from_ship_ok(
                                &def,
                                &(nov_misn_avail){
                                    .bits = &g_sim.pilot.bits,
                                    .pilot = &g_sim.pilot,
                                    .contrib = hail_contrib,
                                    .log = &g_sim.missions,
                                    .fuel = g_sim.vitals.fuel,
                                    .hull_ai =
                                        g_sim.player.cls.inherent_ai,
                                    .hull = &g_sim.player.cls,
                                    .govts = &govts})) {
                            /*
                             * PE 00442510: the briefing is
                             * dësc 4000+index, and Bible
                             * Flags 0x0004 "Can't refuse
                             * the mission" hides Cancel —
                             * such offers are accepted at
                             * once, the rest wait for Y/N.
                             */
                            nov_desc brief;
                            if (nov_desc_load(
                                    &brief, &store,
                                    nov_misn_desc_id(
                                        pr.link_mission)) ==
                                NOV_OK) {
                                printf("%s: %s\n", tn->name,
                                       brief.text);
                            }
                            if (!nov_misn_can_refuse(&def)) {
                                (void)nov_misn_accept(
                                    &g_sim.missions, &def, &g_sim.pilot,
                                    &mw);
                                printf("Mission %d accepted "
                                       "(cannot be "
                                       "refused).\n",
                                       (int)pr.link_mission);
                            } else {
                                g_port.pending_misn = def;
                                g_port.pending_misn_id =
                                    pr.link_mission;
                                printf("Accept this job? "
                                       "(Y / N)\n");
                            }
                            if ((pr.flags &
                                 NOV_PERS_FLAG_HYPER_AFTER) !=
                                0u) {
                                g_sim.traffic.npcs[ti].ai_order =
                                    NOV_AIO_HYPOUT;
                            }
                            if ((pr.flags &
                                 NOV_PERS_FLAG_DISABLE_AFTER) !=
                                0u) {
                                g_sim.traffic.npcs[ti].pers_id = -1;
                                /*
                                 * "Deactivate ship after accepting its
                                 * LinkMission" has to outlive the
                                 * session, or the person is back the
                                 * next time the pilot is loaded.
                                 */
                                nov_pers_retire(g_sim.pilot.pers_retired,
                                                pr.id);
                            }
                            /*
                             * PE 0041cf40: with përs flag
                             * 0x0040 and a one-ship
                             * mission, the person's hull
                             * is replaced by the mission's
                             * dëde ship, inheriting motion.
                             */
                            if ((pr.flags &
                                 NOV_PERS_FLAG_SHIP_SWAP) !=
                                    0u &&
                                def.ship_count == 1 &&
                                def.ship_dude >= 128) {
                                int ns =
                                    nov_traffic_swap_mission_ship(
                                        &g_sim.traffic, &store, ti,
                                        def.ship_dude,
                                        def.ship_behav == 0
                                            ? NOV_FOF_HOSTILE
                                            : NOV_FOF_FRIENDLY);
                                if (ns >= 0) {
                                    /*
                                     * This përs path really does replace
                                     * its hull, so the caller retires the
                                     * old one — the spawner itself no
                                     * longer despawns (PE FUN_0041cf40).
                                     */
                                    nov_traffic_despawn(&g_sim.traffic, ti);
                                    printf("%s's ship is "
                                           "replaced by the "
                                           "mission ship.\n",
                                           pr.name);
                                }
                            }
                        }
                    }
                }
                (void)nov_sound_play("comm");
            } else if (hout.result == NOV_HAIL_TARGET_JUMPING ||
                       hout.result == NOV_HAIL_NO_RESPONSE) {
                char line[220];
                int idx = hout.result == NOV_HAIL_TARGET_JUMPING
                              ? 0x36
                              : 0x35;
                if (nov_strl_get_one(&store, 2002, idx, line,
                                     sizeof(line)) == NOV_OK) {
                    nov_message_post(line);
                }
            } else if (hout.result == NOV_HAIL_ERR_NO_TARGET) {
                /*
                 * PE 00454910 stellar branch: with no ship
                 * selected the hail goes to the nearest
                 * stellar, which opens the stellar comm
                 * dialog 00480030. Its option 3 is the
                 * demand for tribute.
                 */
                const nov_stellar *cws =
                    nov_world_nearest(&g_sim.world, g_sim.player.body.x,
                                      g_sim.player.body.y, NULL);
                nov_stellar *ws =
                    cws != NULL
                        ? &g_sim.world.stellars[cws - g_sim.world.stellars]
                        : NULL;

                if (ws == NULL || !ws->valid) {
                    printf("Hail: nothing in range.\n");
                } else if ((ws->spob.flags1 &
                            NOV_SPOB_UNINHABITED) != 0u ||
                           nov_spob_is_transit(&ws->spob)) {
                    /* PE refuses: nobody is listening. */
                    char line[220];
                    if (nov_strl_get_one(&store, 2002, 0x35,
                                         line,
                                         sizeof(line)) == NOV_OK) {
                        nov_message_post(line);
                    }
                } else {
                    demand_tribute(ws, &g_sim.traffic, &store, &g_sim.pilot,
                                   &g_sim.legal, &legal_map, &govts,
                                   g_sim.world.syst.id, &g_dominated_syst);
                }
            } else {
                printf("Hail: unable to transmit.\n");
            }
        }
        break;
    /*
     * Target selection (PE FUN_00461bd0 / 00462bd0, docs/re/keys.md).
     * Shift walks the cycle backwards and ctrl lets it see the player's
     * own escorts; alt lets the nearest search see disabled ships, which
     * is how you pick a derelict to board.
     */
    case SDLK_BACKQUOTE:
        if (mode == MODE_SPACE) {
            SDL_Keymod km = SDL_GetModState();

            g_sim.target = nov_traffic_target_cycle(
                &g_sim.traffic, nov_target_current(),
                (km & KMOD_CTRL) != 0, (km & KMOD_SHIFT) != 0);
            /*
             * PE 0044bc08: brackets converge from 256 px out when the
             * new lock is off-screen; an on-screen pick snaps tight.
             */
            g_disp.target_flash =
                (g_sim.target >= 0 && !g_disp.ship[g_sim.target].visible)
                    ? 256.0f
                    : 0.0f;
            target_announce();
        }
        break;
    /*
     * Stellar selection — PE nav mode 2 (0044ba04 … 0044df50). The
     * number keys and F1-F4 pick the system's nth stellar; the PE's F5
     * picks the nearest landable one (FUN_00462db0).
     *
     * F5 is this engine's quick-save, so "select nearest" is on `5`
     * instead — the one deliberate deviation here. `5` is otherwise
     * unused in flight: it belongs to the block the PE suppresses while
     * the escort menu is up, and only 1-4 drive stellar slots.
     */
    case SDLK_1:
    case SDLK_2:
    case SDLK_3:
    case SDLK_4:
    case SDLK_F1:
    case SDLK_F2:
    case SDLK_F3:
    case SDLK_F4:
    case SDLK_5:
        if (mode == MODE_SPACE) {
            int slot;

            switch (canon) {
            case SDLK_1: case SDLK_F1: slot = 0; break;
            case SDLK_2: case SDLK_F2: slot = 1; break;
            case SDLK_3: case SDLK_F3: slot = 2; break;
            case SDLK_4: case SDLK_F4: slot = 3; break;
            default:                   slot = -1; break;
            }
            g_sim.stellar_target =
                slot >= 0 ? nov_world_stellar_slot(&g_sim.world, slot)
                          : nov_world_select_best(&g_sim.world,
                                                  g_sim.player.body.x,
                                                  g_sim.player.body.y);
            /*
             * The stellar brackets converge like the ship ones, from
             * their own copy of the offset (PE DAT_00735490).
             */
            g_disp.stellar_flash = g_sim.stellar_target >= 0 ? 256.0f : 0.0f;
            stellar_announce();
        }
        break;
    case SDLK_b:
    case SDLK_RETURN:
        if (mode == MODE_MAP && ev.key.keysym.sym == SDLK_b) {
            map.show_borders = !map.show_borders;
            printf("Borders %s.\n",
                   map.show_borders ? "shown" : "hidden");
            break;
        }
        if (mode == MODE_SPACE && ev.key.keysym.sym == SDLK_b) {
            /* PE FUN_00482940 boarding; disable thr Bible 33%/10%. */
            int bi =
                nov_traffic_find_boardable(&g_sim.traffic, g_sim.player.body.x,
                                           g_sim.player.body.y, 200.0f);
            if (bi < 0) {
                nov_message_post("No disabled ship in range.");
            } else {
                /*
                 * Open the plunder dialog rather than resolving the whole
                 * boarding on the keypress. The PE rolls what the victim
                 * carries once, then lets you take things one at a time,
                 * each raising the odds its crew scuttles the ship.
                 */
                nov_npc *bn = &g_sim.traffic.npcs[bi];
                nov_board_in *in = &g_port.board_in;

                memset(in, 0, sizeof(*in));
                in->target = &bn->cls;
                in->booty = bn->booty;
                in->carried_credits = bn->credits;
                in->capturable = bn->cls.crew > 0;
                in->escort_roster_full = !nov_escort_can_hire(&g_sim.escorts);
                in->player_crew = g_sim.player.cls.crew > 0
                                      ? (int)g_sim.player.cls.crew
                                      : 5;
                in->player_strength = g_sim.player.cls.strength > 0
                                          ? (int)g_sim.player.cls.strength
                                          : 100;
                in->player_marines = g_sim.pilot.marines;
                in->player_marines_flat = g_sim.pilot.marines_flat;
                /*
                 * Escorts help, but only the warships: the PE's sweep
                 * counts a wingman towards the crew and strength totals
                 * only when its hull's AiType is above 2.
                 */
                {
                    nov_type ety;
                    int ei;

                    (void)nov_type_parse("ship", &ety);
                    for (ei = 0; ei < NOV_ESCORT_MAX; ei++) {
                        const nov_escort_slot *es =
                            &g_sim.escorts.slots[ei];
                        const nov_res_ref *erf;
                        const nov_u8 *ebl;
                        nov_u32 eln = 0;
                        nov_ship_class ecl;

                        if (!es->used) {
                            continue;
                        }
                        erf = nov_store_find(&store, &ety, es->ship_id);
                        if (erf == NULL) {
                            continue;
                        }
                        ebl = nov_store_data(&store, erf, &eln);
                        if (ebl == NULL ||
                            nov_ship_parse(&ecl, es->ship_id, erf->name,
                                           ebl, (size_t)eln) != NOV_OK) {
                            continue;
                        }
                        if (ecl.inherent_ai <= 2) {
                            continue;
                        }
                        in->escort_crew += (int)ecl.crew;
                        in->escort_strength += (int)ecl.strength;
                    }
                }
                in->roll = (unsigned)SDL_GetTicks() + (unsigned)bi * 17u;
                nov_board_roll(in, &g_port.board_loot);
                /*
                 * A përs hands over its own GrantClass outfit on top of
                 * the hull loot (Bible; PE BoardScan përs arm). Only a
                 * përs carries the three grant fields.
                 */
                if (bn->pers_id >= 128) {
                    nov_type pty;
                    const nov_res_ref *pref;

                    if (nov_type_parse("pers", &pty) == NOV_OK &&
                        (pref = nov_store_find(&store, &pty, bn->pers_id)) !=
                            NULL) {
                        const nov_u8 *pbl;
                        nov_u32 pln = 0;
                        nov_pers pp;

                        pbl = nov_store_data(&store, pref, &pln);
                        if (pbl != NULL &&
                            nov_pers_parse(&pp, bn->pers_id, pref->name, pbl,
                                           (size_t)pln) == NOV_OK) {
                            nov_board_grant(&store, pp.grant_class,
                                            pp.grant_prob, pp.grant_count,
                                            in->roll ^ 0x9e3779b9u,
                                            &g_port.board_loot.outfit_id,
                                            &g_port.board_loot.outfit_count);
                        }
                    }
                }
                g_port.board_loot.capture_pct = nov_board_capture_pct(in);
                g_port.board_danger = nov_board_start_danger(in->roll);
                g_port.board_took = 0;
                g_port.board_npc = bi;
                /*
                 * The boarding party is aboard — that alone is what the
                 * PE counts (mission runtime +0x28, tested by
                 * FUN_00443c60), not what you take once you are in
                 * there. Board and rescue goals advance here, and a
                 * PickupMode BOARD mission loads its cargo.
                 */
                {
                    nov_misn_world mw;

                    nov_misn_world_init(&mw, &store, g_sim.world.syst.id, 0,
                                        &g_sim.cal);
                    mw.ranks = &ranks;
                    mw.legal = &g_sim.legal;
                    mw.legal_map = &legal_map;
                    mw.govts = &govts;
                    nov_misn_note_boarded(&g_sim.missions, &g_sim.pilot,
                                          bn->role, bn->misn_slot,
                                          (int)bn->misn_ordinal, &mw);
                }
            }
        } else if (mode == MODE_LANDED && g_sim.landed != NULL) {
            if (g_port.screen == LAND_TRADE &&
                (ev.key.keysym.sym == SDLK_b ||
                 ev.key.keysym.sym == SDLK_RETURN)) {
                /*
                 * PE 0048c730 item 0xd: a plain Buy moves ten units
                 * (fewer if cash or the hold limit it); with the
                 * modifier down (Mac optionKey; ours Shift/Alt) it
                 * opens the amount prompt instead.
                 */
                if ((ev.key.keysym.mod & (KMOD_SHIFT | KMOD_ALT)) != 0) {
                    trade_qty_start(0);
                } else {
                    int price = trade_row_price(g_port.trade_sel);

                    if (price <= 0) {
                        printf("Trade: not available: %s\n",
                               trade_row_name(g_port.trade_sel));
                    } else if (trade_free_hold() < 1) {
                        printf("Trade: hold full (%d/%d)\n",
                               nov_pilot_cargo_used(&g_sim.pilot),
                               g_sim.pilot.cargo_cap);
                    } else if (g_sim.pilot.credits < price) {
                        printf("Trade: need %d cr\n", price);
                    } else {
                        trade_apply(0, nov_trade_click_qty(
                                           g_sim.pilot.credits / price,
                                           trade_free_hold(), 0));
                    }
                }
            } else if (g_port.screen == LAND_HUB && g_port.hub_n > 0) {
                if (!g_port.hub_on[g_port.hub_sel]) {
                    nov_message_post("Not available here.");
                    break;
                }
                activate_hub_service(g_port.hub_ids[g_port.hub_sel], &g_sim,
                                     &g_port, &store, &mode,
                                     &pui.offer_return);
                /* The service may have rebuilt the hub list. */
                nov_port_ui_bind_hub(&pui, g_port.hub_ids, g_port.hub_n,
                                     &g_port.hub_sel);
            } else if (g_port.screen == LAND_OUTFIT &&
                       g_port.outfit_shop.count > 0) {
                const nov_outf *o =
                    &g_port.outfit_shop.items[g_port.outfit_shop.selected];
                nov_i16 smass = g_sim.player.cls.mass > 0
                                    ? g_sim.player.cls.mass
                                    : g_sim.player.cls.free_mass;
                nov_i32 price = nov_outf_price(o, smass);
                /* PE 00491950: the whole buy predicate, one call. */
                nov_port_buy_verdict verdict = nov_port_outfit_can_buy(
                    &store, &g_sim.landed->spob, &g_sim.player.cls,
                    &g_sim.pilot, &g_sim.pilot.bits, &govts, &ranks, o,
                    price, g_port.outfit_bought_map,
                    g_port.outfit_cleaned_record);
                if (verdict != NOV_BUY_OK) {
                    switch (verdict) {
                    case NOV_BUY_AT_MAX: {
                        int lim = 0;
                        (void)nov_port_outfit_at_max(&store,
                                                     &g_sim.player.cls,
                                                     &g_sim.pilot, o, &lim);
                        printf("Buy: already at max (%d) of %s.\n", lim,
                               o->name);
                        break;
                    }
                    case NOV_BUY_NO_CREDITS:
                        printf("Buy: need %d cr (have %d).\n", (int)price,
                               g_sim.pilot.credits);
                        break;
                    case NOV_BUY_NO_MASS:
                        printf("Buy: need %d tons free (have %d).\n",
                               nov_outf_mass_tons(o, smass),
                               g_sim.pilot.free_mass);
                        break;
                    case NOV_BUY_BAY_FULL:
                        printf("Buy: no bay space for another %s.\n",
                               o->name);
                        break;
                    case NOV_BUY_FIXED_HOLD:
                        printf("Buy: this hull's cargo hold cannot be "
                               "converted.\n");
                        break;
                    case NOV_BUY_NO_HOLD:
                        printf("Buy: not enough free cargo space to "
                               "convert.\n");
                        break;
                    case NOV_BUY_MAP_DONE:
                        printf("Buy: you already bought a map here.\n");
                        break;
                    case NOV_BUY_RECORD_DONE:
                        printf("Buy: your record was already cleaned "
                               "here.\n");
                        break;
                    case NOV_BUY_REQUIRE:
                        printf("Buy: you lack the required license for "
                               "%s.\n", o->name);
                        break;
                    default:
                        printf("Buy: %s is not available here.\n", o->name);
                        break;
                    }
                } else if ((ev.key.keysym.mod &
                            (KMOD_SHIFT | KMOD_ALT)) != 0) {
                    /*
                     * PE item 7 with the modifier: the amount prompt,
                     * prefilled with what cash, Max and the count
                     * ceiling allow.
                     */
                    int owned = nov_pilot_owned(&g_sim.pilot, o->id);
                    int max = price < 1 ? 32000
                                        : g_sim.pilot.credits / (int)price;
                    int lim = 0;

                    if (max > 32000) {
                        max = 32000;
                    }
                    if (o->max > 0 && owned < (int)o->max &&
                        (int)o->max - owned < max) {
                        max = (int)o->max - owned;
                    }
                    if (max > 1) {
                        (void)nov_port_outfit_at_max(&store,
                                                     &g_sim.player.cls,
                                                     &g_sim.pilot, o, &lim);
                        if (lim < max) {
                            max = lim;
                        }
                        if (lim - owned < max) {
                            max = lim - owned;
                        }
                    }
                    if (max > 1) {
                        char caption[96];

                        if (nov_strl_get_one(&store, 2002, 371, caption,
                                             sizeof(caption)) != NOV_OK) {
                            snprintf(caption, sizeof(caption),
                                     "How many do you want to buy?");
                        }
                        snprintf(trade_qty_text, sizeof(trade_qty_text),
                                 "%d", max);
                        build_trade_qty_dialog(&trade_qty_dlg, caption,
                                               trade_qty_text,
                                               sizeof(trade_qty_text));
                        trade_qty_mode = 3;
                        trade_qty_max = max;
                        trade_qty_open = 1;
                        SDL_StartTextInput();
                    } else {
                        outfit_apply_buy(1);
                    }
                } else {
                    outfit_apply_buy(1);
                }
            } else if (g_port.screen == LAND_SHIPYARD &&
                       g_port.ship_shop.count > 0) {
                const nov_ship_class *c =
                    &g_port.ship_shop.items[g_port.ship_shop.selected];
                int trade = nov_port_trade_in_full(&g_sim.player.cls,
                                                   &g_sim.pilot, &store);
                int net = (int)c->cost - trade;
                float px = g_sim.player.body.x;
                float py = g_sim.player.body.y;
                float ph = g_sim.player.body.heading_deg;
                if (net < 0) {
                    net = 0;
                }
                if (c->id == g_sim.player.id) {
                    printf("Shipyard: already flying a %s.\n",
                           c->name);
                } else if (g_sim.pilot.credits < net) {
                    printf("Shipyard: need %d cr (have %d, trade-in "
                           "%d).\n",
                           net, g_sim.pilot.credits, trade);
                } else if (game_ship_load(&g_sim.player, &store, c->id) ==
                           NOV_OK) {
                    g_sim.pilot.credits -= net;
                    /*
                     * Bible oütf Flags 0x0004: a persistent outfit
                     * follows you onto the new hull. We used to empty
                     * the whole rack, so every permit, escape pod and
                     * story item bought over a campaign was left with
                     * the ship you traded in.
                     */
                    (void)nov_pilot_keep_persistent(&g_sim.pilot, &store, 0);
                    g_sim.pilot.free_mass =
                        g_sim.player.cls.free_mass > 0
                            ? (int)g_sim.player.cls.free_mass
                            : 0;
                    g_sim.player.body.x = px;
                    g_sim.player.body.y = py;
                    g_sim.player.body.heading_deg = ph;
                    g_sim.player.body.vx = 0.0f;
                    g_sim.player.body.vy = 0.0f;
                    (void)nov_combat_load_ship(&g_sim.combat, &store,
                                               &g_sim.player.cls);
                    {
                        int deaths = g_sim.vitals.deaths;
                        nov_player_vitals_init(&g_sim.vitals,
                                               &g_sim.player.cls);
                        g_sim.vitals.deaths = deaths;
                        g_sim.vitals.fuel = g_sim.vitals.max_fuel;
                    }
                    if (tex != NULL) {
                        SDL_DestroyTexture(tex);
                        tex = NULL;
                    }
                    last_frame = -1;
                    nov_pilot_seed_stock(&g_sim.pilot, &store,
                                         &g_sim.player.cls);
                    /*
                     * The outfits that came along still weigh what they
                     * weighed and still modify the hull, so the new
                     * ship has to be built with them on it rather than
                     * taking the bare hull's numbers.
                     */
                    (void)nov_port_rebuild_ship(&g_sim.player.cls, &store,
                                                g_sim.player.id,
                                                &g_sim.pilot);
                    printf("Purchased %s for %d cr (trade-in %d). "
                           "Credits %d.\n",
                           g_sim.player.cls.name, net, trade,
                           g_sim.pilot.credits);
                } else {
                    printf("Shipyard: failed to load hull %d.\n",
                           (int)c->id);
                }
            } else if (g_port.screen == LAND_MISSIONS &&
                       g_port.offer_count > 0) {
                /* PE: open single-mission dialog before begin. */
                pui.offer_return = LAND_MISSIONS;
                g_port.screen = LAND_OFFER;
                printf("Mission offer: %s  (Enter accept Esc refuse)\n",
                       g_port.offers[g_port.offer_sel].def.name);
            } else if (g_port.screen == LAND_BAR &&
                       g_port.offer_count > 0) {
                /* PE: bar mission only via item 6; Enter mirrors it. */
                pui.offer_return = LAND_BAR;
                g_port.screen = LAND_OFFER;
                printf("Bar mission: %s\n",
                       g_port.offers[g_port.offer_sel].def.name);
            } else if (g_port.screen == LAND_OFFER &&
                       g_port.offer_count > 0) {
                /* PE FUN_00442510 → FUN_0043f100 beginning mission. */
                const nov_misn *m =
                    &g_port.offers[g_port.offer_sel].def;
                nov_misn_world mw;
                int slot;
                nov_misn_world_init(&mw, &store, g_sim.world.syst.id,
                                    g_sim.landed->spob.id, &g_sim.cal);
                mw.ranks = &ranks;
            mw.legal = &g_sim.legal;
            mw.legal_map = &legal_map;
            mw.govts = &govts;
                slot = nov_misn_accept_offer(
                    &g_sim.missions, &g_port.offers[g_port.offer_sel],
                    &g_sim.pilot, &mw);
                if (slot < 0) {
                    printf("Cannot accept (log full or no cargo "
                           "space).\n");
                } else {
                    nov_misn_active *a = &g_sim.missions.active[slot];
                    printf("Accepted: %s\n", m->name);
                    show_mission_brief(m);
                    printf("  travel spob %d  return spob %d  "
                           "pay %d  day %d\n",
                           (int)a->travel_spob, (int)a->return_spob,
                           (int)m->pay_val, g_sim.cal.day + 1);
                    if (a->cargo_qty > 0) {
                        printf("  cargo %d t type %d  picked=%d\n",
                               a->cargo_qty, a->cargo_type,
                               a->cargo_picked);
                    }
                    if (a->special_quota > 0) {
                        printf("  ship goal %d over %d of its ships\n",
                               (int)a->def.ship_goal, a->special_quota);
                    }
                    /*
                     * A mission changed state, which is the PE's second
                     * rebuild trigger. Rebuilding drops the accepted one
                     * (it is running now, so MisnAvail refuses it) and
                     * picks up anything its OnAccept unlocked.
                     */
                    misn_pool_refresh(&store, &g_sim, g_sim.landed);
                    /*
                     * The offer is over either way — one at a time
                     * means the screen goes back to empty until the
                     * next approach is due.
                     */
                    g_port.offer_count = 0;
                    g_port.offer_sel = 0;
                }
                g_port.screen = pui.offer_return != 0
                                  ? pui.offer_return
                                  : LAND_MISSIONS;
            } else if (g_port.screen == LAND_BAR) {
                g_port.screen = LAND_HUB;
            }
        } else if (mode == MODE_SPACE &&
                   ev.key.keysym.sym == SDLK_RETURN) {
            if (g_player_acc.land_dwell >= NOV_LAND_DWELL_S) {
                g_sim.land_tgt = nov_world_land_target(
                    &g_sim.world, g_sim.player.body.x, g_sim.player.body.y,
                    g_sim.player.body.vx, g_sim.player.body.vy, 0.0f);
                if (g_sim.land_tgt != NULL) {
                    mode = MODE_LANDED;
                    g_sim.landed = g_sim.land_tgt;
                    g_sim.player.body.vx = 0.0f;
                    g_sim.player.body.vy = 0.0f;
                    g_player_acc.land_dwell = 0.0f;
                    enter_landed(g_sim.land_tgt, &g_sim, &g_port, &store, ren,
                                 &ambient_timer);
                    nov_port_ui_bind_hub(&pui, g_port.hub_ids, g_port.hub_n,
                                         &g_port.hub_sel);
                }
            }
        }
        break;
    case SDLK_i:
        /* Shipyard "Info" (STR# 150 [48]) — DLOG 1019 over the shipyard. */
        if (mode == MODE_LANDED && g_port.screen == LAND_SHIPYARD &&
            g_port.ship_shop.count > 0) {
            g_port.screen = LAND_SHIPINFO;
        } else if (mode == MODE_LANDED && g_port.screen == LAND_SHIPINFO) {
            g_port.screen = LAND_SHIPYARD;
        }
        break;
    case SDLK_w:
        /*
         * Next secondary weapon — PE flight key slot 14 (DAT_005914e6),
         * read at 0044eab4 through the flight gate, so it is a
         * flight-mode key only.
         */
        if (mode == MODE_SPACE) {
            int sec = nov_combat_next_secondary(&g_sim.combat);

            if (sec >= 0 && g_sim.combat.weapons[sec].loaded) {
                printf("Secondary: %s\n",
                       g_sim.combat.weapons[sec].def.name);
            } else {
                printf("No secondary weapon.\n");
            }
        }
        break;
    case SDLK_a:
        /* Abort first abortable active mission (T3.c3). */
        if (mode == MODE_LANDED &&
            (g_port.screen == LAND_MISSIONS ||
             g_port.screen == LAND_HUB || g_port.screen == LAND_BAR)) {
            nov_misn_world mw;
            nov_misn_world_init(&mw, &store, g_sim.world.syst.id,
                                g_sim.landed ? g_sim.landed->spob.id : 0,
                                &g_sim.cal);
            mw.ranks = &ranks;
            mw.legal = &g_sim.legal;
            mw.legal_map = &legal_map;
            mw.govts = &govts;
            if (nov_misn_abort_first(&g_sim.missions, &g_sim.pilot, &mw) < 0) {
                printf("No abortable active mission.\n");
            }
        }
        break;
    case SDLK_F5: {
        /* S8 g_sim.pilot save — NOVP v2 (docs/re/g_sim.pilot-save.md). */
        nov_save_blob blob;
        char path[512];
        build_save_blob(&blob, &g_sim.pilot, &g_sim.player, &g_sim.vitals,
                        &g_sim.cal, g_sim.world.syst.id, &g_sim.escorts,
                        &g_sim.legal, &g_sim.missions);
        ensure_pilots_dir(root);
        snprintf(path, sizeof(path), "%s/Pilots/%s",
                 root != NULL && root[0] != '\0' ? root
                                                 : "EV Nova",
                 pilot_file);
        if (nov_save_write(path, &blob) == NOV_OK) {
            printf("Saved g_sim.pilot → %s  (g_sim.missions %d)\n", path,
                   blob.mission_count);
        } else {
            printf("Save failed: %s\n", path);
        }
        break;
    }
    case SDLK_F9: {
        nov_save_blob blob;
        char path[512];
        int slot;
        int saved_fuel;
        int deaths;
        snprintf(path, sizeof(path), "%s/Pilots/%s",
                 root != NULL && root[0] != '\0' ? root
                                                 : "EV Nova",
                 pilot_file);
        if (nov_save_read(path, &blob) != NOV_OK) {
            printf("Load failed: %s\n", path);
            break;
        }
        /*
         * A strict pilot who died stays dead — the manual's whole point
         * of the option. An ordinary one reopens here and resumes from
         * whatever the file holds, which is the last save.
         */
        if (blob.dead && blob.strict) {
            nov_message_post("That pilot is dead.");
            printf("Refusing to open a dead strict pilot: %s\n", path);
            break;
        }
        g_sim.pilot.credits = blob.credits;
        for (slot = 0; slot < 6; slot++) {
            g_sim.pilot.cargo[slot] = blob.cargo[slot];
        }
        g_sim.pilot.bits = blob.bits;
        g_sim.pilot.inv_count = blob.inv_count;
        memcpy(g_sim.pilot.inv, blob.inv, sizeof(g_sim.pilot.inv));
        g_sim.escorts = blob.escorts;
        g_sim.cal.day = blob.day;
        saved_fuel = blob.fuel;
        deaths = g_sim.vitals.deaths;
        nov_save_unpack_pilot_meta(&blob, &g_sim.pilot);
        nov_legal_init(&g_sim.legal, &legal_map, &govts);
        nov_save_unpack_legal(&blob, &g_sim.legal);
        nov_save_unpack_missions(&blob, &g_sim.missions, &store);
        /* The restored slots arrive already carrying. */
        nov_misn_sync_cargo(&g_sim.missions, &g_sim.pilot);
        if (blob.ship_id >= 128) {
            (void)game_ship_load(&g_sim.player, &store, blob.ship_id);
        }
        (void)nov_port_rebuild_ship(&g_sim.player.cls, &store, g_sim.player.id,
                                    &g_sim.pilot);
        nov_combat_free(&g_sim.combat);
        nov_combat_init(&g_sim.combat);
        (void)nov_combat_load_ship(&g_sim.combat, &store, &g_sim.player.cls);
        /* Match outfit-buy path: re-init g_sim.vitals from rebuilt hull. */
        nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
        g_sim.vitals.fuel = saved_fuel > g_sim.vitals.max_fuel
                                ? g_sim.vitals.max_fuel
                                : saved_fuel;
        g_sim.vitals.deaths = deaths;
        if (blob.syst_id >= 128) {
            if (blob.syst_id != g_sim.world.syst.id) {
                (void)nov_world_load_system(&g_sim.world, &store,
                                            blob.syst_id,
                                            &g_sim.pilot);
                place_at_first_stellar(&g_sim.player, &g_sim.world);
            }
            if (mode == MODE_SPACE) {
                nov_traffic_free(&g_sim.traffic);
                nov_traffic_init(&g_sim.traffic);
                g_sim.target = -1;
                g_sim.stellar_target = -1;
                g_port.board_npc = -1;
                g_port.comm_npc = -1;
                /*
                 * A fresh pool knows nothing about this g_sim.pilot, and its
                 * counters are read as lifetime totals by the rating, by
                 * bounty baselines and by how seriously hostiles take you.
                 */
                nov_traffic_set_player_record(&g_sim.traffic,
                                              g_sim.pilot.combat_rating,
                                              g_sim.pilot.rating_points);
                respawn_system_traffic(
                    &g_sim.traffic, &store, g_sim.world.syst.id,
                    g_sim.world.origin_x, g_sim.world.origin_y);
                respawn_escorts(&g_sim.escorts, &g_sim.traffic, &store,
                                g_sim.player.body.x, g_sim.player.body.y,
                                g_sim.pilot.strict);
                /* Clear spawn flags so mid-mission specials reappear. */
                respawn_mission_specials(&g_sim.missions, &g_sim.traffic,
                                         &store, g_sim.world.syst.id,
                                         g_sim.player.body.x,
                                         g_sim.player.body.y);
            }
        }
        printf("Loaded g_sim.pilot from %s  $%d day %d ship %d misn %d\n",
               path, g_sim.pilot.credits, g_sim.cal.day + 1,
               (int)g_sim.player.id, g_sim.missions.active_count);
        break;
    }
    case SDLK_r:
        if (mode == MODE_SPACE && debug_keys) {
            /* Debug teleport + top-up; not a shipping control. */
            place_at_first_stellar(&g_sim.player, &g_sim.world);
            nov_player_vitals_refill(&g_sim.vitals);
        } else if (mode == MODE_SPACE) {
            /*
             * PE 00462bd0: target nearest HOSTILE. Alt (00462850)
             * drops the hostility gate and the disabled test — how a
             * derelict gets selected for boarding — but skips ships
             * still emerging from hyperspace.
             */
            g_sim.target = nov_traffic_target_nearest(
                &g_sim.traffic, g_sim.player.body.x, g_sim.player.body.y,
                (SDL_GetModState() & KMOD_ALT) != 0, NULL);
            g_disp.target_flash =
                (g_sim.target >= 0 && !g_disp.ship[g_sim.target].visible)
                    ? 256.0f
                    : 0.0f;
            target_announce();
        }
        break;
    case SDLK_LEFTBRACKET:
        if (scale > 1) {
            scale--;
        }
        break;
    case SDLK_RIGHTBRACKET:
        if (scale < 12) {
            scale++;
        }
        break;
    case SDLK_COMMA:
        if (mode == MODE_SPACE && debug_keys) {
            /*
             * Debug ship-class cycling. It also resets the
             * g_sim.pilot, so on a shipping build it is off: a
             * stray keypress turning your Starbridge into a
             * Shuttle and wiping your outfits is not a
             * control the original has.
             */
            if (tex != NULL) {
                SDL_DestroyTexture(tex);
                tex = NULL;
            }
            last_frame = -1;
            (void)game_ship_next(&g_sim.player, &store, -1);
            (void)nov_combat_load_ship(&g_sim.combat, &store,
                                       &g_sim.player.cls);
            nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
            nov_pilot_init(&g_sim.pilot, &g_sim.player.cls,
                           g_sim.pilot.credits);
            nov_pilot_seed_stock(&g_sim.pilot, &store, &g_sim.player.cls);
        }
        break;
    case SDLK_PERIOD:
        if (mode == MODE_SPACE && debug_keys) {
            /*
             * Debug ship-class cycling. It also resets the
             * g_sim.pilot, so on a shipping build it is off: a
             * stray keypress turning your Starbridge into a
             * Shuttle and wiping your outfits is not a
             * control the original has.
             */
            if (tex != NULL) {
                SDL_DestroyTexture(tex);
                tex = NULL;
            }
            last_frame = -1;
            (void)game_ship_next(&g_sim.player, &store, +1);
            (void)nov_combat_load_ship(&g_sim.combat, &store,
                                       &g_sim.player.cls);
            nov_player_vitals_init(&g_sim.vitals, &g_sim.player.cls);
            nov_pilot_init(&g_sim.pilot, &g_sim.player.cls,
                           g_sim.pilot.credits);
            nov_pilot_seed_stock(&g_sim.pilot, &store, &g_sim.player.cls);
        }
        break;
    case SDLK_SPACE:
        if (mode == MODE_SPACE) {
            g_player_acc.fire_primary = 1;
        }
        break;
    default:
        break;
    }
}

/*
 * Keydown dispatch — the mode state machine's front door. Menu mode
 * owns its keys outright; the g_sim.landed hub and the map Find box get
 * first refusal in their modes; everything else is a game key.
 *
 * PE: none — SDL plumbing. The routing it does is PE's separation into
 * modal loops (main screen 00486880, spaceport 00491f30, map 004a3aa0),
 * which each own the keyboard while they are up.
 */
void app_on_keydown(SDL_Event ev)
{
    if (mode == MODE_MENU) {
        menu_keydown(ev);
        return;
    }
    if (mode == MODE_LANDED && g_port.screen == LAND_HUB && g_port.hub_n > 0 &&
        landed_hub_hotkey(ev)) {
        return;
    }
    /*
     * Escort standing orders (PE ship+0xbe / +0xbf, settled by
     * FUN_004229d0 on the next shipyard landing): in the escort dialog,
     * S marks the selected escort to be sold off and U to be upgraded.
     * Setting one clears the other — a ship cannot be both sold and
     * kept — and pressing the same key again withdraws the order.
     */
    if (mode == MODE_LANDED && g_port.screen == LAND_ESCORTS &&
        g_sim.escorts.count > 0) {
        int n = 0;
        int slot = -1;
        int i;

        for (i = 0; i < NOV_ESCORT_MAX; i++) {
            if (g_sim.escorts.slots[i].used && n++ == pui.escort_sel) {
                slot = i;
                break;
            }
        }
        if (slot >= 0 && ev.key.keysym.sym == SDLK_s) {
            nov_escort_slot *sl = &g_sim.escorts.slots[slot];

            sl->sell_off = !sl->sell_off;
            sl->upgrade = 0;
            printf("%s: %s\n", sl->name,
                   sl->sell_off ? "will be sold at the next shipyard"
                                : "sale order withdrawn");
            return;
        }
        if (slot >= 0 && ev.key.keysym.sym == SDLK_u) {
            nov_escort_slot *sl = &g_sim.escorts.slots[slot];
            nov_ship_class ec;
            nov_type ty;
            const nov_res_ref *rf;
            int can_upgrade = 0;

            /*
             * The PE's own dialog (004853a0 item 3) only offers the
             * upgrade when the hull HAS an UpgradeTo — and it checks
             * that class's Availability before enabling the button.
             */
            if (nov_type_parse("ship", &ty) == NOV_OK &&
                (rf = nov_store_find(&store, &ty, sl->ship_id)) != NULL) {
                nov_u32 ln = 0;
                const nov_u8 *bl = nov_store_data(&store, rf, &ln);

                if (bl != NULL &&
                    nov_ship_parse(&ec, sl->ship_id, rf->name, bl,
                                   (size_t)ln) == NOV_OK &&
                    ec.upgrade_to >= 128) {
                    nov_ship_class up;
                    const nov_res_ref *uf =
                        nov_store_find(&store, &ty, ec.upgrade_to);

                    can_upgrade = 1;
                    if (uf != NULL) {
                        nov_u32 ul = 0;
                        const nov_u8 *ub = nov_store_data(&store, uf, &ul);

                        if (ub != NULL &&
                            nov_ship_parse(&up, ec.upgrade_to, uf->name, ub,
                                           (size_t)ul) == NOV_OK &&
                            up.availability[0] != '\0' &&
                            !nov_bits_eval(&g_sim.pilot.bits,
                                           up.availability)) {
                            can_upgrade = 0;
                        }
                    }
                }
            }
            if (!can_upgrade) {
                printf("%s cannot be upgraded.\n", sl->name);
                return;
            }
            sl->upgrade = !sl->upgrade;
            sl->sell_off = 0;
            printf("%s: %s\n", sl->name,
                   sl->upgrade ? "will be upgraded at the next shipyard"
                               : "upgrade order withdrawn");
            return;
        }
    }
    if (mode == MODE_MAP && map_find_open) {
        map_find_keydown(ev);
        return;
    }
    if (g_port.capture_ask) {
        if (ev.key.keysym.sym == SDLK_RETURN ||
            ev.key.keysym.sym == SDLK_KP_ENTER ||
            ev.key.keysym.sym == SDLK_y) {
            capture_finish(1);
        } else if (ev.key.keysym.sym == SDLK_ESCAPE ||
                   ev.key.keysym.sym == SDLK_n) {
            capture_finish(0);
        }
        return;
    }
    if (mode == MODE_LANDED && trade_qty_open) {
        trade_qty_keydown(ev);
        return;
    }
    game_keydown(ev);
}
