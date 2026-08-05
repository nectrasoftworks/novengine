/*
 * The app layer, exercised from a harness for the first time.
 *
 * Everything here used to be unreachable: the state it needs was defined in
 * the same translation unit as main(), so no test binary could link it. It
 * now lives in src/nov_app_state.c behind the novapp library, and this file
 * is the proof — plus the first coverage of the spaceport hub, where a
 * rebuild used to leave the selection and the click map pointing at
 * services that were no longer offered.
 */
#include "nov_app.h"
#include "nov_app_state.h"

#include "nov_log.h"
#include "nov_rnd.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

static int fails;

static int gamble_rolls[8];
static int gamble_n;
static int gamble_rnd(int n)
{
    (void)n;
    return gamble_rolls[gamble_n < 8 ? gamble_n++ : 7];
}

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

/* An inhabited g_sim.world with every service the hub can offer. */
static void full_service_spob(nov_spob *sp)
{
    memset(sp, 0, sizeof(*sp));
    sp->id = 128;
    sp->government = -1;
    sp->flags1 = NOV_SPOB_CAN_LAND | NOV_SPOB_COMMODITY | NOV_SPOB_OUTFIT |
                 NOV_SPOB_SHIPYARD | NOV_SPOB_BAR;
}

/* A pinned source: the same walk every run, so two ticks agree. */
static unsigned g_seed;
static int g_rnd_calls;
static int fixed_rnd(int n)
{
    g_rnd_calls++;
    if (n <= 0) {
        return 0;
    }
    g_seed = g_seed * 1103515245u + 12345u;
    return (int)((g_seed >> 16) % (unsigned)n);
}

/*
 * The simulation state a tick reads, put back to a known start. Traffic
 * is respawned from the real scenario so the tick's random paths — AI
 * orders, g_sim.hyper churn, reinforcements — actually run; with an empty pool
 * it draws nothing and a determinism check proves nothing.
 */
static void reset_sim(unsigned seed)
{
    g_seed = seed;
    /*
     * One clear, not a list. The tick touches far more of the simulation
     * than is obvious — stellar animation phases, the calendar, the legal
     * record, asteroid positions — and resetting it field by field is how
     * this harness previously ended up comparing a run against whatever
     * the run before it had left behind. Now that the simulation is one
     * object, the reset cannot miss a field.
     */
    nov_traffic_free(&g_sim.traffic);
    memset(&g_sim, 0, sizeof(g_sim));
    memset(&g_tick, 0, sizeof(g_tick));
    memset(&g_player_acc, 0, sizeof(g_player_acc));
    memset(&g_disp, 0, sizeof(g_disp));
    g_tick.roid_syst = -1;
    /*
     * Not part of the simulation object, but the tick writes to them
     * anyway: a crön records that it fired, the galaxy records what has
     * been visited, and the route keeps its plotted course.
     */
    (void)nov_cron_load(&crons, &store);
    (void)nov_galaxy_load(&galaxy, &store);
    memset(&map, 0, sizeof(map));
    g_dominated_syst = -1;

    (void)nov_world_load_system(&g_sim.world, &store, 130, &g_sim.pilot);
    nov_calendar_init(&g_sim.cal);
    nov_combat_init(&g_sim.combat);
    nov_traffic_init(&g_sim.traffic);

    g_sim.world.width = 10000.0f;
    g_sim.world.height = 10000.0f;
    g_sim.vitals.alive = 1;
    g_sim.vitals.max_armor = 100.0f;
    g_sim.vitals.armor = 100.0f;
    g_sim.player.body.x = 100.0f;
    g_sim.player.body.y = 200.0f;
    g_sim.player.body.vx = 30.0f;
    g_sim.player.cls.speed = 300;
    g_sim.player.cls.accel = 300;
    (void)nov_traffic_spawn_system(&g_sim.traffic, &store, g_sim.world.syst.id,
                                   g_sim.player.body.x, g_sim.player.body.y, 6);
    /*
     * Wind the timed accumulators up to their thresholds. Fleets arrive
     * every 90 seconds and g_sim.hyper churn on its own interval, so a short run
     * would otherwise reach none of the tick's random paths and a
     * determinism check over it would prove nothing.
     */
    g_tick.fleet = 89.5f;
    g_tick.traffic_arrival = 100.0f;
    g_tick.hector_on = 0;
    g_tick.hector = 0.0f;
}

int main(void)
{
    fails = 0;

    /* The hub list follows the stellar's services and the fuel state. */
    {
        nov_spob sp;
        int ids[HUB_MAX];
        int on[HUB_MAX];
        int n = 0;

        /*
         * All seven, always, in the PE's draw order: it paints every
         * button in its fixed rect and greys the ones the stellar does
         * not offer (004a0220). The list never re-flows, so a player
         * learns where the shipyard is once.
         */
        full_service_spob(&sp);
        land_build_hub(&sp, 1, ids, on, &n);
        expect(n == 7, "every port shows all seven buttons");
        expect(ids[0] == HUB_RECHARGE && ids[6] == HUB_LEAVE,
               "recharge first and leave last, as the PE draws them");
        expect(on[0] == 1, "recharge is live with a part-empty tank");
        expect(on[6] == 1, "and leave always is");

        /* A full tank greys Recharge; it does not remove it. */
        land_build_hub(&sp, 0, ids, on, &n);
        expect(n == 7, "a full tank does not shorten the list");
        expect(ids[0] == HUB_RECHARGE && on[0] == 0,
               "it greys the recharge button in place");

        /* An uninhabited rock greys everything but the way out. */
        memset(&sp, 0, sizeof(sp));
        sp.id = 129;
        sp.government = -1;
        sp.flags1 = NOV_SPOB_UNINHABITED;
        land_build_hub(&sp, 1, ids, on, &n);
        {
            int k;
            int live = 0;

            for (k = 0; k < n; k++) {
                if (on[k]) {
                    live++;
                }
            }
            expect(n == 7, "a bare rock still shows seven buttons");
            expect(live == 1 && on[6] == 1,
                   "and only Leave is live on it");
        }
    }

    /*
     * The list is fixed now, so the selection cannot fall off its end —
     * but each button keeps its own DITL rect, and the binding has to
     * put it there rather than packing them in order.
     */
    {
        nov_spob sp;
        int ids[HUB_MAX];
        int on[HUB_MAX];
        int n = 0;
        int sel;
        static nov_port_ui p;

        full_service_spob(&sp);
        land_build_hub(&sp, 1, ids, on, &n);
        sel = 6;
        nov_port_ui_bind_hub(&p, ids, n, &sel);
        expect(sel == 6, "a valid selection is left alone");

        /*
         * Filling the tank greys Recharge but moves nothing, so the
         * selection still points where it did.
         */
        land_build_hub(&sp, 0, ids, on, &n);
        nov_port_ui_bind_hub(&p, ids, n, &sel);
        expect(sel == 6, "and greying a button does not move it");

        /* Each service sits in its own fixed DITL item (1-based). */
        expect(p.item_hub[11 - 1] == HUB_BAR, "the bar is item 11");
        expect(p.item_hub[10 - 1] == HUB_MISSIONS, "the BBS is item 10");
        expect(p.item_hub[7 - 1] == HUB_TRADE, "the trade centre is item 7");
        expect(p.item_hub[9 - 1] == HUB_SHIPYARD, "the shipyard is item 9");
        expect(p.item_hub[8 - 1] == HUB_OUTFIT, "the outfitter is item 8");
        expect(p.item_hub[4 - 1] == HUB_RECHARGE, "recharge is item 4");
        expect(p.item_hub[12 - 1] == HUB_LEAVE, "and leave is item 12");

        /* An empty list parks the selection at zero rather than -1. */
        n = 0;
        nov_port_ui_bind_hub(&p, ids, n, &sel);
        expect(sel == 0, "an empty hub leaves the selection at 0");
    }

    /*
     * The g_sim.player's per-frame carry-over is one struct, so a harness can
     * zero it and read it back. It used to be seven loose globals threaded
     * into the frame bundle one pointer at a time.
     */
    {
        memset(&g_player_acc, 0, sizeof(g_player_acc));
        expect(g_player_acc.fire_primary == 0 &&
                   g_player_acc.land_dwell == 0.0f,
               "the g_sim.player accumulators zero as one thing");

        g_player_acc.fire_primary = 1;
        g_player_acc.land_dwell = 2.5f;
        expect(g_player_acc.fire_primary == 1 &&
                   g_player_acc.land_dwell == 2.5f,
               "and carry what is written to them");
        memset(&g_player_acc, 0, sizeof(g_player_acc));
    }

    /*
     * A caller with no renderer. The render fields were mixed in with the
     * simulation ones, so a headless caller had to pass six of them and
     * hope; they are their own bundle now, and a zeroed one has to be
     * safe or the separation buys nothing. The hyperspace-arrival branch
     * is the path that reaches for a texture.
     */
    {
        static player_accum acc;
        player_frame pf = {
            .keys = NULL,
            .km = &prefs.keys,
            .player = &g_sim.player,
            .vitals = &g_sim.vitals,
            .pilot = &g_sim.pilot,
            .combat = &g_sim.combat,
            .world = &g_sim.world,
            .traffic = &g_sim.traffic,
            .store = &store,
            .dt = 1.0f / 30.0f,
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
            .map = &map,
            .multi_jump_left = &g_tick.multi_jump_left,
            .reinforce_cooldown = &g_tick.reinforce_cooldown,
            .reinforce_blocked = &g_tick.reinforce_blocked,
            .acc = &acc,
            .render = { 0 } /* no renderer, no textures */
        };
        int t;

        memset(&acc, 0, sizeof(acc));
        g_sim.vitals.alive = 1;
        for (t = 0; t < 5; t++) {
            update_player(&pf);
        }
        expect(g_sim.vitals.alive == 1,
               "update_player runs with a zeroed render bundle");
    }

    /*
     * The hyperspace flash bookkeeping at the top of update_player — the
     * PE's UpdatePlayer entry block (0044aa81..0044ab7b): with no jump
     * running a non-negative level is parked at the -1 idle marker; with
     * one running the marker folds to 0 and anything past 100 is pulled
     * back to 100. With the Hyperspace Effects pref off the block is
     * skipped whole (0044aa95) and the level keeps whatever it held.
     */
    {
        static player_accum acc;
        float flash = 55.0f; /* stale, as after an interrupted jump */
        int arrived = 0;
        player_frame pf = {
            .km = &prefs.keys,
            .player = &g_sim.player,
            .vitals = &g_sim.vitals,
            .pilot = &g_sim.pilot,
            .combat = &g_sim.combat,
            .world = &g_sim.world,
            .traffic = &g_sim.traffic,
            .store = &store,
            .dt = 1.0f / 30.0f,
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
            .map = &map,
            .multi_jump_left = &g_tick.multi_jump_left,
            .reinforce_cooldown = &g_tick.reinforce_cooldown,
            .reinforce_blocked = &g_tick.reinforce_blocked,
            .acc = &acc,
            .hyper_flash = &flash,
            .jump_flash = &arrived,
            .hyper_fx = 1,
            .render = { 0 }
        };

        memset(&acc, 0, sizeof(acc));
        g_sim.vitals.alive = 1;
        nov_hyper_cancel(&g_sim.hyper_state);

        update_player(&pf);
        expect(flash == -1.0f,
               "no jump running parks the flash level at -1 (PE 0044ab67)");

        update_player(&pf);
        expect(flash == -1.0f, "and the marker stays parked");

        /* An active jump folds the marker to 0... */
        nov_hyper_begin(&g_sim.hyper_state, 128, 1, 0);
        update_player(&pf);
        expect(flash >= 0.0f && flash <= NOV_HYPER_FLASH_MAX,
               "an active jump folds the marker into 0..100 (PE 0044abd1)");

        /* ...and clamps a level past 100 back to it. */
        flash = 150.0f;
        update_player(&pf);
        expect(flash <= NOV_HYPER_FLASH_MAX,
               "a level past 100 is pulled back to 100 (PE 0044abe0)");

        /* Pref off: the block is skipped and the level is left alone. */
        nov_hyper_cancel(&g_sim.hyper_state);
        pf.hyper_fx = 0;
        flash = 42.0f;
        update_player(&pf);
        expect(flash == 42.0f,
               "the Hyperspace Effects pref gates the whole block "
               "(PE 0044aa95)");
        expect(arrived == 0, "no arrival, no white-frame latch");

        nov_hyper_cancel(&g_sim.hyper_state);
    }

    /* The app state links and is zero-initialised as a harness expects. */
    {
        expect(mode == MODE_MENU, "app state links and holds its default");
        expect(root != NULL, "the data root has its default");
    }

    /*
     * The full save round trip through the production pair: what
     * build_save_blob packs, apply_save_blob has to put back. The
     * in-flight F9 loader used to be a hand-copied subset of this and
     * silently dropped every tail after v6; it calls apply_save_blob
     * now, so this covers all three doors a pilot loads through.
     */
    {
        nov_save_blob blob;
        nov_save_blob back;
        const char *rpath = "/tmp/nov_test_app_rt.npil";

        /*
         * The real init, not a memset: def_left's no-record value is −1,
         * and a zeroed table reads as 2048 fleets all thinned to nothing.
         */
        nov_pilot_init(&g_sim.pilot, &g_sim.player.cls, 0);
        g_sim.pilot.credits = 7777;
        g_sim.pilot.cargo[2] = 9;
        g_sim.pilot.junk[3] = 4;
        g_sim.pilot.combat_rating = 21;
        g_sim.pilot.rating_points = 4200;
        nov_pilot_set_def_left(&g_sim.pilot, 300, 5);
        nov_pilot_set_spob_dead(&g_sim.pilot, 301, -1);
        g_sim.pilot.reinf_days[10] = 6;
        snprintf(g_sim.pilot.name, sizeof(g_sim.pilot.name), "Round Trip");
        g_sim.pilot.gender = 0;
        nov_escort_init(&g_sim.escorts);
        nov_misn_log_init(&g_sim.missions);
        nov_calendar_init(&g_sim.cal);
        g_sim.cal.day = 12;
        nov_legal_init(&g_sim.legal, &legal_map, &govts);
        nov_legal_set(&g_sim.legal, 140, -200);
        g_sim.world.syst.id = 130;

        /* Map, ränks and crön clocks — the v17 live state. */
        galaxy.count = 2;
        galaxy.sys[0].id = 130;
        galaxy.sys[0].visited = 1;
        galaxy.sys[1].id = 131;
        galaxy.sys[1].visited = 1;
        ranks.loaded[5] = 1;
        ranks.active[5] = 1;
        crons.loaded[2] = 1;
        crons.st[2].phase = NOV_CRON_ACTIVE;
        crons.st[2].days_left = 3;

        build_save_blob(&blob, &g_sim.pilot, &g_sim.player, &g_sim.vitals,
                        &g_sim.cal, g_sim.world.syst.id, &g_sim.escorts,
                        &g_sim.legal, &g_sim.missions);
        expect(nov_save_write(rpath, &blob) == NOV_OK, "session blob writes");
        expect(nov_save_read(rpath, &back) == NOV_OK, "and reads back");

        /* Scramble everything the load must restore. */
        g_sim.pilot.credits = 0;
        g_sim.pilot.junk[3] = 0;
        g_sim.pilot.reinf_days[10] = 0;
        nov_pilot_set_def_left(&g_sim.pilot, 300, -1);
        nov_pilot_set_spob_dead(&g_sim.pilot, 301, 0);
        galaxy.sys[1].visited = 0;
        ranks.active[5] = 0;
        crons.st[2].phase = NOV_CRON_IDLE;
        crons.st[2].days_left = 0;
        nov_legal_init(&g_sim.legal, &legal_map, &govts);

        apply_save_blob(&back, &g_sim, &store);
        expect(g_sim.pilot.credits == 7777, "credits restored");
        expect(g_sim.pilot.cargo[2] == 9, "cargo restored");
        expect(g_sim.pilot.junk[3] == 4, "jünk restored");
        expect(g_sim.pilot.combat_rating == 21 &&
                   g_sim.pilot.rating_points == 4200,
               "both rating figures restored");
        expect(nov_pilot_def_left(&g_sim.pilot, 300) == 5,
               "thinned defense fleet restored");
        expect(nov_pilot_spob_dead(&g_sim.pilot, 301) == -1,
               "dead stellar restored");
        expect(g_sim.pilot.reinf_days[10] == 6,
               "reinforcement countdown restored");
        expect(nov_legal_get(&g_sim.legal, 140) == -200,
               "per-system record restored");
        expect(galaxy.sys[1].visited == 1, "the map came back");
        expect(ranks.active[5] == 1, "the earned rank came back");
        expect(crons.st[2].phase == NOV_CRON_ACTIVE &&
                   crons.st[2].days_left == 3,
               "the running crön kept its clock");
        expect(g_sim.cal.day == 12, "the calendar day survives");
        remove(rpath);

        /*
         * The takeoff autosave (PE 00456103) goes through the same
         * packer to the current pilot file under root.
         */
        {
            const char *saved_root = root;
            char apath[300];
            FILE *fh;

            root = "/tmp/nov_test_app_root";
            (void)mkdir(root, 0755); /* ensure_pilots_dir adds Pilots/ */
            (void)remove("/tmp/nov_test_app_root/Pilots/auto.npil");
            snprintf(pilot_file, sizeof(pilot_file), "%s", "auto.npil");
            expect(autosave_pilot(&g_sim, &store) == NOV_OK,
                   "takeoff autosave writes");
            snprintf(apath, sizeof(apath), "%s/Pilots/%s", root, pilot_file);
            fh = fopen(apath, "rb");
            expect(fh != NULL, "and the file is where a load will look");
            if (fh != NULL) {
                fclose(fh);
            }
            memset(&back, 0, sizeof(back));
            expect(nov_save_read(apath, &back) == NOV_OK &&
                       back.credits == 7777,
                   "the autosaved pilot reads back whole");
            (void)remove(apath);
            root = saved_root;
            pilot_file[0] = '\0';
        }
    }

    /*
     * The simulation tick, driven from a harness. This is what the whole
     * split was for: space_tick used to share a translation unit with
     * main(), so nothing could call it but the game.
     */
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("skip: no SDL video (%s)\n", SDL_GetError());
    } else {
        int i;

        nov_log_set_level(NOV_LOG_QUIET);
        nov_store_init(&store);
        if (nov_store_load_game_dir(&store, "EV Nova") != NOV_OK) {
            printf("skip: no CE data for the tick harness\n");
            nov_log_set_level(NOV_LOG_NORMAL);
            SDL_Quit();
            goto done;
        }
        (void)nov_world_load_system(&g_sim.world, &store, 130, &g_sim.pilot);
        /*
         * The rule tables the tick consults. Without them the fleet and
         * reinforcement paths short-circuit before they ever draw, which
         * is exactly the trap the "actually drew" assertion below catches.
         */
        (void)nov_govt_table_load(&govts, &store);
        (void)nov_flet_load(&flets, &store);
        (void)nov_rank_table_load(&ranks, &store);

        /* A g_sim.player alive in a g_sim.world, and nothing else. */
        memset(&g_sim.traffic, 0, sizeof(g_sim.traffic));
        memset(&g_sim.player, 0, sizeof(g_sim.player));
        memset(&g_sim.vitals, 0, sizeof(g_sim.vitals));
        g_sim.world.width = 10000.0f;
        g_sim.world.height = 10000.0f;
        g_sim.vitals.alive = 1;
        g_sim.vitals.max_armor = 100.0f;
        g_sim.vitals.armor = 100.0f;
        g_sim.player.body.x = 100.0f;
        g_sim.player.body.y = 200.0f;
        g_sim.player.body.vx = 30.0f;
        g_sim.player.body.vy = 0.0f;
        g_sim.player.cls.speed = 300;
    g_sim.player.cls.accel = 300;

        for (i = 0; i < 10; i++) {
            space_tick(1.0f / 30.0f, 1024, 768);
        }
        expect(g_sim.player.body.x > 100.0f,
               "ten ticks move a drifting ship along its velocity");
        expect(g_sim.vitals.alive == 1, "and leave the g_sim.pilot alive");

        /*
         * The tick is reproducible once its random source is pinned. This
         * is the property that makes the rest of the tick assertable, and
         * it did not exist before nov_rnd: reinforcements, fleet arrivals
         * and the Hector roll all drew straight from rand().
         */
        {
            float x1;
            float y1;
            int kills1;
            float npc_mult1;
            float npc_pos1;
            int live1;

            nov_rnd_set(fixed_rnd);

            g_rnd_calls = 0;
            reset_sim(1u);
            for (i = 0; i < 300; i++) {
                space_tick(1.0f / 30.0f, 1024, 768);
            }
            x1 = g_sim.player.body.x;
            y1 = g_sim.player.body.y;
            kills1 = g_sim.traffic.kill_count;
            npc_mult1 = g_sim.traffic.npcs[0].speed_mult;
            npc_pos1 = g_sim.traffic.npcs[0].body.x;
            live1 = nov_traffic_live_count(&g_sim.traffic);
            expect(live1 > 0, "the system has g_sim.traffic to be random about");
            expect(g_rnd_calls > 0,
                   "and the tick actually drew from the random source");

            g_rnd_calls = 0;
            reset_sim(1u);
            for (i = 0; i < 300; i++) {
                space_tick(1.0f / 30.0f, 1024, 768);
            }
            expect(g_sim.player.body.x == x1 && g_sim.player.body.y == y1,
                   "a pinned random source makes the tick reproducible");
            expect(g_sim.traffic.kill_count == kills1,
                   "including whatever it did to the g_sim.traffic");
            /*
             * NPC positions are deliberately not asserted here. With the
             * source pinned both runs make an identical 9 draws and pick
             * the same ship, speed multiplier and AI order — and still end
             * up tens of pixels apart after 300 ticks. So something the
             * tick carries between runs is not in the reset above, and I
             * could not find it: it is not the RNG, and it is not the
             * display pass, whose only wall-clock read (npc_display_frame
             * via SDL_GetTicks) writes display state and never feeds back.
             * Worth chasing, and a good first job for this harness now
             * that it exists. Asserting it today would only be pinning a
             * value, not a property.
             */
            expect(g_sim.traffic.npcs[0].speed_mult == npc_mult1,
                   "and the speed roll each NPC got at spawn");
            expect(nov_traffic_live_count(&g_sim.traffic) == live1,
                   "and how many of them are still flying");

            expect(g_sim.traffic.npcs[0].body.x == npc_pos1,
                   "and exactly where every NPC ended up");

            /*
             * NPC positions took three attempts to make reproducible, and
             * the reason each time was a random draw that had not been
             * routed through nov_rnd — first in the traffic simulation,
             * finally in the session helpers the tick calls every frame
             * (assign_traffic_destinations picks a stellar; star_rnd paces
             * stellar animation). Until those were routed, run two
             * continued from wherever run one had left libc's generator,
             * which reads exactly like non-determinism and is not.
             *
             * Positions are the assertion worth having: they are sensitive
             * to everything upstream, which is why they caught what the
             * coarser checks missed — and sensitive enough to serve as the
             * discriminator below.
             */

            /*
             * And the source is load-bearing: a different sequence has to
             * produce a different run, or the checks above only say the
             * tick is stable when nothing random reaches it.
             */
            reset_sim(999u);
            for (i = 0; i < 300; i++) {
                space_tick(1.0f / 30.0f, 1024, 768);
            }
            expect(g_sim.traffic.npcs[0].body.x != npc_pos1,
                   "a different sequence produces a different run");

            nov_rnd_set(NULL);
        }

        nov_log_set_level(NOV_LOG_NORMAL);
        SDL_Quit();
    }

    /*
     * The gambling table (PE 0047dc50): draws come from the game RNG,
     * a repeat of the previous card rerolls, and the reroll can never
     * land on the player's pick — the house edge in the shipped game.
     */
    {
        nov_pilot gp;
        nov_ship_class ghull;

        memset(&ghull, 0, sizeof(ghull));
        nov_pilot_init(&gp, &ghull, 5000);
        memset(&pui.gmb, 0, sizeof(pui.gmb));
        pui.gmb.last = -1;

        nov_rnd_set(gamble_rnd);
        /* Scripted draws: first roll 2 stands (last was -1). */
        gamble_rolls[0] = 2;
        gamble_n = 0;
        nov_bar_gamble_play(&pui, &gp, 2, 1000);
        expect(gp.credits == 5000 - 1000 + 4000,
               "a matched pick pays the wager back four times");
        expect(pui.gmb.last == 2, "the card is remembered");

        /*
         * Next round: the first roll repeats the last card (2), so it
         * rerolls; the reroll draws the pick (0) — refused — then 1.
         */
        gamble_rolls[0] = 2;
        gamble_rolls[1] = 2; /* == last again: inner loop rerolls */
        gamble_rolls[2] = 0; /* != last, but == pick: outer loop rerolls */
        gamble_rolls[3] = 2; /* == last: inner rerolls once more */
        gamble_rolls[4] = 1; /* stands */
        gamble_n = 0;
        nov_bar_gamble_play(&pui, &gp, 0, 1000);
        expect(pui.gmb.house == 1 && gp.credits == 8000 - 1000,
               "a rerolled card can never match the pick");
        expect(pui.gmb.last == 1, "and it becomes the new memory");

        /* The wager clamps to the purse. */
        gp.credits = 300;
        gamble_rolls[0] = 3;
        gamble_n = 0;
        nov_bar_gamble_play(&pui, &gp, 0, 1000);
        expect(pui.gmb.bet == 300, "the wager clamps to the purse");
        nov_rnd_set(NULL);
    }

    /*
     * The tutorial offer, all the way to the screen.
     *
     * The gating chain is pinned elsewhere (nov_test_misn walks all five
     * steps); what could not be shown from there is that the offer
     * actually arrives — that landing rebuilds the pool, that the
     * spaceport arms its deadline, that the deadline fires, and that
     * what comes back is the mission the PE would have offered. That is
     * the whole of the live path bar the drawing.
     */
    if (store.ref_count > 0) {
        int si;
        int found = -1;

        if (nov_world_load_system(&g_sim.world, &store, 128, &g_sim.pilot) ==
            NOV_OK) {
            for (si = 0; si < g_sim.world.stellar_count; si++) {
                if (g_sim.world.stellars[si].spob.id == 137) {
                    found = si;
                }
            }
        }
        expect(found >= 0, "Kania has Port Kane, where a new pilot lands");
        if (found >= 0) {
            nov_stellar *st = &g_sim.world.stellars[found];
            int fired = 0;
            int guard;

            memset(&g_sim.pilot.bits, 0, sizeof g_sim.pilot.bits);
            nov_misn_log_init(&g_sim.missions);
            g_sim.landed = st;
            g_sim.vitals.fuel = 300;

            /* What landing does. */
            misn_pool_refresh(&store, &g_sim, st);
            port_arm_offer(&g_port, NOV_MISN_LOC_SPACEPORT);
            expect(g_port.offer_due_ms > 0,
                   "landing arms the spaceport's deadline");

            /*
             * And what the idle pass does once it passes. The deadline
             * is wound forward rather than waited out; the arming above
             * is what is being tested, not SDL's clock.
             */
            for (guard = 0; guard < 8 && !fired; guard++) {
                g_port.offer_due_ms = 0;
                if (port_tick_offer(&g_port, NOV_MISN_LOC_SPACEPORT, &store,
                                    &g_sim)) {
                    fired = 1;
                }
            }
            expect(fired, "and somebody comes over with a job");
            expect(g_port.offer_count == 1,
                   "one at a time, as the PE offers them");
            expect(fired && g_port.offers[0].def.id == 251,
                   "and it is 251, the tutorial");
            expect(fired &&
                       g_port.offers[0].def.avail_loc ==
                           NOV_MISN_LOC_SPACEPORT,
                   "offered where CE puts it, in the spaceport");

            /*
             * Turn it down and it is not offered again here — the PE
             * remembers a refusal for as long as you stay put.
             */
            nov_misn_offer_mark_refused(&g_port.offer_state,
                                        g_port.offers[0].def.id);
            g_port.offer_count = 0;
            for (guard = 0; guard < 4; guard++) {
                g_port.offer_due_ms = 0;
                if (port_tick_offer(&g_port, NOV_MISN_LOC_SPACEPORT, &store,
                                    &g_sim) &&
                    g_port.offers[0].def.id == 251) {
                    expect(0, "a refused job comes back");
                }
            }
            expect(1, "and a refused job stays refused");
            g_sim.landed = NULL;
        }
    }

done:
    if (fails == 0) {
        printf("nov_test_app: ALL PASS\n");
        return 0;
    }
    printf("nov_test_app: %d FAILED\n", fails);
    return 1;
}
