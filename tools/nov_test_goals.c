#include "nov_misn.h"
#include "nov_port.h"
#include "nov_rmap.h"
#include "nov_ship.h"
#include "nov_store.h"
#include "nov_traffic.h"

#include <stdio.h>
#include <string.h>

static int fails;
static void expect(int c, const char *m)
{
    if (!c) {
        printf("FAIL: %s\n", m);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

int main(void)
{
    nov_misn_log log;
    nov_misn def;
    nov_pilot pilot;
    nov_calendar cal;
    nov_ship_class cls;
    int slot;

    fails = 0;
    memset(&cls, 0, sizeof(cls));
    cls.cargo = 30;
    nov_pilot_init(&pilot, &cls, 5000);
    nov_calendar_init(&cal);
    nov_misn_log_init(&log);

    /*
     * ShipGoal 0 counts the mission's own ships, not the player's kill
     * total. The PE tests its destroyed count (+0x26) against ShipCount
     * — passing traffic you shoot on the way has nothing to do with it.
     */
    {
        nov_traffic traffic;

        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Bounty Hunt");
        def.id = 300;
        def.ship_goal = NOV_MISN_GOAL_DESTROY;
        def.ship_count = 3;
        def.cargo_qty = -1;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 5000;
        def.can_abort = 1;

        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].special_quota == 3,
               "accept bounty for three");

        nov_traffic_init(&traffic);
        traffic.kill_count = 40; /* a busy afternoon shooting pirates */
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 0,
               "other people's ships do not count");

        traffic.misn_kills[slot] = 2;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 0, "two of three");
        traffic.misn_kills[slot] = 1;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 1, "three of three");
        nov_traffic_free(&traffic);
    }
    {
        int done = 0;
        int pay = nov_misn_on_land(&log, &pilot, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done);
        expect(done == 1 && pay == 5000, "bounty completes on return");
    }

    /*
     * A mission with no ShipGoal asks nothing of its ships. 243 CE
     * missions spawn ships with goal -1 — ambushes, decoys, escorts
     * that turn on you — and every one of them can be handed in whether
     * you fought or ran.
     */
    {
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Delivery, With Company");
        def.id = 303;
        def.ship_goal = -1;
        def.ship_count = 4;
        def.cargo_qty = -1;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 700;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].special_quota == 0,
               "a goal-less mission asks for no kills");
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                                       &(nov_misn_world){.store = NULL,
                                                         .syst_id = 0,
                                                         .spob_id = 128,
                                                         .cal = &cal},
                                       &done);
            expect(done == 1 && pay == 700, "and hands in without a fight");
        }
    }
    nov_misn_log_init(&log);

    /*
     * ShipGoal 3 escorts the mission's OWN ships — Bible: "keep them
     * from getting killed" — not the player's hired wingmen, and the
     * mission's name has nothing to do with it. The PE fails the moment
     * one of them is disabled or destroyed (FUN_00443c60's +0x26/+0x2a
     * test) and holds the goal met while one is still flying.
     */
    {
        nov_traffic traffic;

        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Escort Merchant to X");
        def.id = 301;
        def.ship_goal = NOV_MISN_GOAL_ESCORT;
        def.ship_count = 1;
        def.return_stel = 128;
        def.travel_stel = -1;
        def.pay_val = 100;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0, "accept escort goal");

        nov_traffic_init(&traffic);
        memset(&traffic.npcs[0], 0, sizeof(traffic.npcs[0]));
        traffic.npcs[0].alive = 1;
        traffic.npcs[0].role = 2;
        traffic.npcs[0].misn_slot = slot;
        traffic.npcs[0].armor = 100.0f;
        traffic.npcs[0].max_armor = 100.0f;
        traffic.npcs[0].cls.crew = 5;
        log.active[slot].specials_spawned = 1;

        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].used == 1 &&
                   log.active[slot].combat_goal_done == 1,
               "a live charge keeps the goal met");

        /* The combat path leaves the kill here; the goal walk drains it. */
        traffic.npcs[0].alive = 0;
        traffic.misn_kills[slot] = 1;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].used == 0, "losing the charge fails it");
        nov_traffic_free(&traffic);
    }

    /*
     * Same goal, but the charge is only disabled. The PE fails on that
     * too — a crippled ship is not an escorted one.
     */
    {
        nov_traffic traffic;

        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Guard the Convoy");
        def.id = 302;
        def.ship_goal = NOV_MISN_GOAL_ESCORT;
        def.ship_count = 1;
        def.return_stel = 128;
        def.travel_stel = -1;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        nov_traffic_init(&traffic);
        memset(&traffic.npcs[0], 0, sizeof(traffic.npcs[0]));
        traffic.npcs[0].alive = 1;
        traffic.npcs[0].role = 2;
        traffic.npcs[0].misn_slot = slot;
        traffic.npcs[0].armor = 5.0f;
        traffic.npcs[0].max_armor = 100.0f;
        traffic.npcs[0].disabled = 1;
        traffic.npcs[0].cls.crew = 5;
        log.active[slot].specials_spawned = 1;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].used == 0, "a crippled charge fails it too");
        nov_traffic_free(&traffic);
    }

    /* ShipGoal DISABLE: combat_goal_done when role=2 specials disabled */
    {
        nov_traffic traffic;
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Disable Freighter");
        def.id = 310;
        def.ship_goal = NOV_MISN_GOAL_DISABLE;
        def.ship_count = 1;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 200;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0, "accept disable goal");
        expect(log.active[slot].special_quota == 1, "disable quota 1");
        expect(log.active[slot].combat_goal_done == 0, "disable not yet");

        nov_traffic_init(&traffic);
        memset(&traffic.npcs[0], 0, sizeof(traffic.npcs[0]));
        traffic.npcs[0].alive = 1;
        traffic.npcs[0].role = 2;
        traffic.npcs[0].disabled = 0;
        traffic.npcs[0].armor = 100.0f;
        traffic.npcs[0].max_armor = 100.0f;
        traffic.npcs[0].cls.crew = 5;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 0, "healthy special no");

        traffic.npcs[0].disabled = 1;
        traffic.npcs[0].armor = 5.0f;
        /* The ship has arrived, so the arrival gate is open. */
        log.active[slot].specials_spawned = 1;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 1, "disabled special yes");

        log.active[slot].visited_travel = 1;
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                &(nov_misn_world){.store = NULL,
                                  .syst_id = 0,
                                  .spob_id = 128,
                                  .cal = &cal},
                &done);
            expect(done == 1 && pay == 200, "disable completes on land");
        }
        nov_traffic_free(&traffic);
    }

    /* ShipGoal BOARD: note_boarded advances special_prog */
    {
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Board Pirate");
        def.id = 311;
        def.ship_goal = NOV_MISN_GOAL_BOARD;
        def.ship_count = 2;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 300;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].special_quota == 2,
               "accept board quota 2");
        nov_misn_note_boarded(&log, &pilot, 0, -1, 0, NULL); /* traffic role */
        expect(log.active[slot].special_prog == 0, "non-special board ignore");
        nov_misn_note_boarded(&log, &pilot, 2, -1, 0, NULL);
        expect(log.active[slot].special_prog == 1 &&
                   log.active[slot].combat_goal_done == 0,
               "board 1/2");
        nov_misn_note_boarded(&log, &pilot, 2, -1, 0, NULL);
        expect(log.active[slot].combat_goal_done == 1, "board 2/2 done");

        log.active[slot].visited_travel = 1;
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                &(nov_misn_world){.store = NULL,
                                  .syst_id = 0,
                                  .spob_id = 128,
                                  .cal = &cal},
                &done);
            expect(done == 1 && pay == 300, "board completes on land");
        }
    }

    /*
     * The day the time limit is reached is the last one. The PE keeps
     * days-remaining at +0x45 and fails when it drops below one, so a
     * five-day mission is dead on the fifth day, not the sixth.
     */
    {
        int done = 0;

        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Urgent Parcel");
        def.id = 340;
        def.ship_goal = -1;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.time_limit = 5;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].deadline_day == cal.day + 5,
               "deadline five days out");
        (void)nov_misn_on_day_pass(&log, 4, &pilot,
                                   &(nov_misn_world){.store = NULL,
                                                     .syst_id = 130,
                                                     .spob_id = 128,
                                                     .cal = &cal},
                                   &done);
        expect(log.active[slot].used == 1, "alive on the fourth day");
        (void)nov_misn_on_day_pass(&log, 1, &pilot,
                                   &(nov_misn_world){.store = NULL,
                                                     .syst_id = 130,
                                                     .spob_id = 128,
                                                     .cal = &cal},
                                   &done);
        expect(log.active[slot].used == 0 && done == 1,
               "dead on the fifth, not the sixth");
    }

    /*
     * DatePostInc burns days off the calendar when the mission is
     * handed in, not only when it auto-aborts (Bible: "after successful
     * completion or auto-aborting").
     */
    {
        int day_before;
        int done = 0;

        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Long Training");
        def.id = 330;
        def.ship_goal = -1;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.date_post_inc = 185;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].date_post_inc == 185,
               "DatePostInc reaches the active mission");
        day_before = cal.day;
        (void)nov_misn_on_land(&log, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal},
                               &done);
        expect(done == 1, "training mission hands in");
        expect(cal.day == day_before + 185, "and 185 days pass with it");
    }

    /*
     * Two board missions running at once do not feed each other. The PE
     * stamps each special with its owning slot (ship record +0xc8d2) and
     * every goal check in FUN_00443c60 skips ships belonging to someone
     * else.
     */
    {
        nov_misn def_b;
        int slot_a;
        int slot_b;

        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Board Pirate A");
        def.id = 320;
        def.ship_goal = NOV_MISN_GOAL_BOARD;
        def.ship_count = 2;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.can_abort = 1;
        def_b = def;
        def_b.id = 321;
        snprintf(def_b.name, sizeof(def_b.name), "Board Pirate B");

        slot_a = nov_misn_accept(&log, &def, &pilot,
                                 &(nov_misn_world){.store = NULL,
                                                   .syst_id = 130,
                                                   .spob_id = 128,
                                                   .cal = &cal});
        slot_b = nov_misn_accept(&log, &def_b, &pilot,
                                 &(nov_misn_world){.store = NULL,
                                                   .syst_id = 130,
                                                   .spob_id = 128,
                                                   .cal = &cal});
        expect(slot_a >= 0 && slot_b >= 0 && slot_a != slot_b,
               "two board missions accepted");
        nov_misn_note_boarded(&log, &pilot, 2, slot_a, 0, NULL);
        nov_misn_note_boarded(&log, &pilot, 2, slot_a, 0, NULL);
        expect(log.active[slot_a].combat_goal_done == 1,
               "A's own ships finish A");
        expect(log.active[slot_b].special_prog == 0,
               "and leave B untouched");
    }

    /* ShipGoal OBSERVE (4): presence with a living special completes. */
    {
        nov_traffic traffic;
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Observe Fleet");
        def.id = 312;
        def.ship_goal = NOV_MISN_GOAL_OBSERVE;
        def.ship_count = 3;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 400;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].special_quota == 1,
               "observe quota is 1 whatever ShipCount");

        nov_traffic_init(&traffic);
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 0,
               "observe: nothing to see yet");

        memset(&traffic.npcs[0], 0, sizeof(traffic.npcs[0]));
        traffic.npcs[0].alive = 1;
        traffic.npcs[0].role = 2;
        traffic.npcs[0].armor = 100.0f;
        traffic.npcs[0].max_armor = 100.0f;
        log.active[slot].specials_spawned = 1;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 1,
               "observe: presence with living special completes");
        log.active[slot].visited_travel = 1;
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                &(nov_misn_world){.store = NULL,
                                  .syst_id = 0,
                                  .spob_id = 128,
                                  .cal = &cal},
                &done);
            expect(done == 1 && pay == 400, "observe completes on land");
        }
    }

    /* ShipGoal RESCUE (5): specials spawn disabled; one board completes. */
    {
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Rescue Raczak");
        def.id = 313;
        def.ship_goal = NOV_MISN_GOAL_RESCUE;
        def.ship_count = 1; /* every CE rescue asks for exactly one */
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 500;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].special_quota == 1,
               "rescue quota follows ShipCount, as board does");
        nov_misn_note_boarded(&log, &pilot, 0, -1, 0, NULL);
        expect(log.active[slot].special_prog == 0,
               "rescue: boarding traffic does nothing");
        nov_misn_note_boarded(&log, &pilot, 2, -1, 0, NULL);
        expect(log.active[slot].combat_goal_done == 1,
               "rescue: boarding a special completes");
        log.active[slot].visited_travel = 1;
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                &(nov_misn_world){.store = NULL,
                                  .syst_id = 0,
                                  .spob_id = 128,
                                  .cal = &cal},
                &done);
            expect(done == 1 && pay == 500, "rescue completes on land");
        }
    }

    /* ShipGoal CHASE (6): specials seen alive, then all gone. */
    {
        nov_traffic traffic;
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Drive Them Out");
        def.id = 314;
        def.ship_goal = NOV_MISN_GOAL_CHASE;
        def.ship_count = 1;
        def.travel_stel = -1;
        def.return_stel = 128;
        def.pay_val = 600;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0 && log.active[slot].special_quota == 1,
               "accept chase goal");

        nov_traffic_init(&traffic);
        log.active[slot].specials_spawned = 1;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 0,
               "chase: empty system without a sighting is not a win");

        memset(&traffic.npcs[0], 0, sizeof(traffic.npcs[0]));
        traffic.npcs[0].alive = 1;
        traffic.npcs[0].role = 2;
        traffic.npcs[0].armor = 100.0f;
        traffic.npcs[0].max_armor = 100.0f;
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 0 &&
                   log.active[slot].specials_seen == 1,
               "chase: living special marks seen, no win yet");

        traffic.npcs[0].alive = 0; /* destroyed or hypered out */
        nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
        expect(log.active[slot].combat_goal_done == 1,
               "chase: seen then gone completes");
        log.active[slot].visited_travel = 1;
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                &(nov_misn_world){.store = NULL,
                                  .syst_id = 0,
                                  .spob_id = 128,
                                  .cal = &cal},
                &done);
            expect(done == 1 && pay == 600, "chase completes on land");
        }
    }

    /*
     * PickupMode BOARD + DROP_RETURN + ReturnStel=-1 (CE shape):
     * must complete on any land after board without hand-setting return_spob.
     */
    {
        nov_misn_log_init(&log);
        memset(pilot.cargo, 0, sizeof(pilot.cargo));
        pilot.cargo_cap = 50;
        memset(&def, 0, sizeof(def));
        snprintf(def.name, sizeof(def.name), "Board Pickup Return-1");
        def.id = 351;
        def.pickup_mode = NOV_MISN_PICK_BOARD;
        def.dropoff_mode = NOV_MISN_DROP_RETURN;
        def.cargo_type = 0;
        def.cargo_qty = 5;
        def.travel_stel = -1;
        def.return_stel = -1; /* CE 350/155/394 shape */
        def.pay_val = 1200;
        def.can_abort = 1;
        slot = nov_misn_accept(&log, &def, &pilot,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 130,
                                                 .spob_id = 128,
                                                 .cal = &cal});
        expect(slot >= 0, "accept PICK_BOARD DROP_RETURN return=-1");
        expect(log.active[slot].return_spob < 0, "return_spob stays unresolved");
        expect(log.active[slot].visited_travel == 1, "no travel auto-visited");
        nov_misn_note_boarded(&log, &pilot, 0, -1, 0, NULL);
        expect(log.active[slot].cargo_picked == 1, "PICK_BOARD sets cargo_picked");
        {
            int done = 0;
            int pay = nov_misn_on_land(&log, &pilot,
                &(nov_misn_world){.store = NULL,
                                  .syst_id = 0,
                                  .spob_id = 128,
                                  .cal = &cal},
                &done);
            expect(done == 1 && pay == 1200,
                   "DROP_RETURN return=-1 completes on land after board");
            expect(pilot.cargo[0] == 0, "cargo dropped on land/complete");
        }
    }

    /*
     * Real CE misn blobs: accept→board→on_land for stuck shapes (350, 155)
     * and drop=-1 (639). Drives shipped parse + accept + note_boarded + on_land.
     */
    {
        nov_store store;
        nov_type t;
        const char *data = "EV Nova";
        int ce_ids[] = {350, 155, 639};
        int ci;

        nov_store_init(&store);
        if (nov_store_load_game_dir(&store, data) == NOV_OK) {
            (void)nov_type_parse("misn", &t);
            for (ci = 0; ci < 3; ci++) {
                const nov_res_ref *ref =
                    nov_store_find(&store, &t, (nov_i16)ce_ids[ci]);
                const nov_u8 *blob;
                nov_u32 len = 0;
                nov_misn m;
                char msg[96];
                int done = 0;
                int pay;
                int cr_before;

                snprintf(msg, sizeof(msg), "CE misn %d present", ce_ids[ci]);
                expect(ref != NULL, msg);
                if (ref == NULL) {
                    continue;
                }
                blob = nov_store_data(&store, ref, &len);
                expect(blob != NULL &&
                           nov_misn_parse(&m, (nov_i16)ce_ids[ci], ref->name,
                                          blob, (size_t)len) == NOV_OK,
                       "CE misn parse");
                expect(m.pickup_mode == NOV_MISN_PICK_BOARD, "CE pickup BOARD");
                nov_misn_log_init(&log);
                memset(pilot.cargo, 0, sizeof(pilot.cargo));
                pilot.cargo_cap = 200;
                cr_before = pilot.credits;
                slot = nov_misn_accept(
                    &log, &m, &pilot,
                    &(nov_misn_world){.store = &store,
                                      .syst_id = 130,
                                      .spob_id = 128,
                                      .cal = &cal});
                snprintf(msg, sizeof(msg), "CE %d accept", ce_ids[ci]);
                expect(slot >= 0, msg);
                /*
                 * These are "board a ship, then bring the cargo somewhere":
                 * they all carry a real ReturnStel at disk +0x0e. We used to
                 * read that field two bytes early and see -1, so every one
                 * of them looked like it had no return leg at all.
                 */
                expect(log.active[slot].return_spob == m.return_stel,
                       "CE return_spob resolves to ReturnStel");
                /* Board special (ShipGoal BOARD) + cargo pickup */
                nov_misn_note_boarded(&log, &pilot, 2, -1, 0, NULL);
                expect(log.active[slot].cargo_picked == 1,
                       "CE board loads mission cargo");
                if (m.ship_goal == NOV_MISN_GOAL_BOARD) {
                    expect(log.active[slot].combat_goal_done == 1 ||
                               log.active[slot].special_quota <= 0,
                           "CE board goal progress");
                }
                /* Landing anywhere else must NOT complete it. */
                pay = nov_misn_on_land(&log, &pilot,
                    &(nov_misn_world){.store = &store,
                                      .syst_id = 130,
                                      .spob_id = 128,
                                      .cal = &cal},
                    &done);
                snprintf(msg, sizeof(msg),
                         "CE %d does not complete on the wrong stellar",
                         ce_ids[ci]);
                expect(done == 0, msg);
                /* Landing on the return stellar does. */
                pay = nov_misn_on_land(&log, &pilot,
                    &(nov_misn_world){.store = &store,
                                      .syst_id = 130,
                                      .spob_id = m.return_stel,
                                      .cal = &cal},
                    &done);
                snprintf(msg, sizeof(msg), "CE %d completes after board+land",
                         ce_ids[ci]);
                expect(done == 1, msg);
                if (m.pay_val > 0) {
                    expect(pay == (int)m.pay_val, "CE pay amount");
                    expect(pilot.credits == cr_before + (int)m.pay_val,
                           "CE pay credited");
                }
            }

            /*
             * The mission ship's name is rolled once, at accept, and
             * kept — the PE stores it (runtime +0x6d) with the chosen
             * STR# index, so the ship carries the same name every time
             * the player re-enters the system. Rolling per spawn would
             * rename it each visit.
             */
            {
                const nov_res_ref *ref = nov_store_find(&store, &t, 639);
                const nov_u8 *blob;
                nov_u32 len = 0;
                nov_misn m;

                if (ref != NULL &&
                    (blob = nov_store_data(&store, ref, &len)) != NULL &&
                    nov_misn_parse(&m, 639, ref->name, blob, (size_t)len) ==
                        NOV_OK) {
                    nov_misn_log_init(&log);
                    slot = nov_misn_accept(
                        &log, &m, &pilot,
                        &(nov_misn_world){.store = &store,
                                          .syst_id = 130,
                                          .spob_id = 128,
                                          .cal = &cal});
                    expect(slot >= 0 && log.active[slot].ship_name[0] != '\0',
                           "CE 639 names its ships at accept");
                    expect(slot >= 0 &&
                               log.active[slot].ship_subtitle[0] != '\0',
                           "and subtitles them too");
                }
            }

            /*
             * DatePostInc (disk 0x65e). Five CE missions set it; 659 is
             * the Auroran training that costs the player 185 days.
             */
            {
                const nov_res_ref *ref = nov_store_find(&store, &t, 659);
                const nov_u8 *blob;
                nov_u32 len = 0;
                nov_misn m;

                if (ref != NULL &&
                    (blob = nov_store_data(&store, ref, &len)) != NULL &&
                    nov_misn_parse(&m, 659, ref->name, blob, (size_t)len) ==
                        NOV_OK) {
                    expect(m.date_post_inc == 185,
                           "CE 659 costs 185 days of training");
                }
                ref = nov_store_find(&store, &t, 639);
                if (ref != NULL &&
                    (blob = nov_store_data(&store, ref, &len)) != NULL &&
                    nov_misn_parse(&m, 639, ref->name, blob, (size_t)len) ==
                        NOV_OK) {
                    expect(m.date_post_inc == 0,
                           "and an ordinary mission costs none");
                }
            }
            nov_store_free(&store);
        } else {
            printf("skip: CE misn board chain (no EV Nova data)\n");
        }
    }

    /*
     * Mission cargo is the mission's own (PE mïsn runtime +0x14). It
     * fills the hold through GetCargoUsed and nothing else can reach
     * it: the trade centre cannot sell it, and two missions carrying
     * the same commodity keep separate piles.
     */
    {
        nov_pilot p;
        nov_ship_class hull;
        nov_misn da;
        nov_misn db;
        int sa;
        int sb;

        memset(&hull, 0, sizeof(hull));
        hull.cargo = 50;
        nov_pilot_init(&p, &hull, 10000);
        p.cargo_cap = 50;
        nov_misn_log_init(&log);

        memset(&da, 0, sizeof(da));
        snprintf(da.name, sizeof(da.name), "Food Run A");
        da.id = 360;
        da.ship_goal = -1;
        da.cargo_type = 0;
        da.cargo_qty = 10;
        da.pickup_mode = NOV_MISN_PICK_START;
        da.dropoff_mode = NOV_MISN_DROP_RETURN;
        da.travel_stel = -1;
        da.return_stel = 128;
        da.can_abort = 1;
        db = da;
        db.id = 361;
        snprintf(db.name, sizeof(db.name), "Food Run B");
        db.cargo_qty = 15;
        db.return_stel = 129; /* B goes somewhere else */

        sa = nov_misn_accept(&log, &da, &p,
                             &(nov_misn_world){.store = NULL,
                                               .syst_id = 130,
                                               .spob_id = 128,
                                               .cal = &cal});
        sb = nov_misn_accept(&log, &db, &p,
                             &(nov_misn_world){.store = NULL,
                                               .syst_id = 130,
                                               .spob_id = 128,
                                               .cal = &cal});
        expect(sa >= 0 && sb >= 0, "two food deliveries accepted");
        expect(p.cargo[0] == 0,
               "neither one touched the commodity hold");
        expect(p.misn_cargo == 25, "but both fill it: 25 t aboard");
        expect(nov_pilot_cargo_used(&p) == 25, "GetCargoUsed sees all of it");
        expect(nov_pilot_cargo_free(&p) == 25, "and half the hold is left");

        /* Buying food uses only what is actually free. */
        p.cargo[0] = 25;
        expect(nov_pilot_cargo_free(&p) == 0, "filling the rest fills it");

        /* Delivering A takes A's ten tons and leaves B's fifteen. */
        p.cargo[0] = 0;
        log.active[sa].visited_travel = 1;
        {
            int done = 0;
            (void)nov_misn_on_land(&log, &p,
                                   &(nov_misn_world){.store = NULL,
                                                     .syst_id = 130,
                                                     .spob_id = 128,
                                                     .cal = &cal},
                                   &done);
        }
        expect(p.misn_cargo == 15, "A delivered, B still carrying fifteen");
        expect(log.active[sb].cargo_picked == 1 &&
                   log.active[sb].cargo_dropped == 0,
               "and B has not been touched");

        /* A reload rebuilds the total from the slots. */
        p.misn_cargo = 0;
        nov_misn_sync_cargo(&log, &p);
        expect(p.misn_cargo == 15, "a reload finds the same fifteen tons");
    }

    if (fails == 0) {
        printf("nov_test_goals: ALL PASS\n");
        return 0;
    }
    /*
     * T3.c5: mission cargo occupies the same hold as trade goods, so it must
     * reduce the free space a purchase can use.
     */
    {
        nov_pilot pc;
        nov_ship_class hull;
        nov_misn_log lg;
        nov_misn def2;
        nov_calendar cal2;
        int slot2;
        int free_before;

        memset(&hull, 0, sizeof(hull));
        hull.cargo = 20;
        nov_pilot_init(&pc, &hull, 100000);
        nov_calendar_init(&cal2);
        nov_misn_log_init(&lg);
        free_before = nov_pilot_cargo_free(&pc);
        expect(free_before == 20, "empty hold has all 20 tons free");

        memset(&def2, 0, sizeof(def2));
        def2.id = 401;
        snprintf(def2.name, sizeof(def2.name), "Hold Filler");
        def2.cargo_type = 1;
        def2.cargo_qty = 8;
        def2.pickup_mode = NOV_MISN_PICK_START;
        def2.dropoff_mode = NOV_MISN_DROP_RETURN;
        def2.travel_stel = 200;
        def2.return_stel = 128;
        slot2 = nov_misn_accept(&lg, &def2, &pc,
                                &(nov_misn_world){.store = NULL,
                                                  .syst_id = 130,
                                                  .spob_id = 128,
                                                  .cal = &cal2});
        expect(slot2 >= 0, "accepted the cargo mission");
        expect(nov_pilot_cargo_free(&pc) == 12,
               "mission cargo eats hold space");
        expect(nov_pilot_cargo_used(&pc) == 8, "mission cargo counts as used");

        /* A mission bigger than the hold cannot be loaded. */
        {
            nov_pilot small;
            nov_ship_class tiny;
            nov_misn_log lg2;
            memset(&tiny, 0, sizeof(tiny));
            tiny.cargo = 4;
            nov_pilot_init(&small, &tiny, 1000);
            nov_misn_log_init(&lg2);
            (void)nov_misn_accept(&lg2, &def2, &small,
                                  &(nov_misn_world){.store = NULL,
                                                    .syst_id = 130,
                                                    .spob_id = 128,
                                                    .cal = &cal2});
            expect(nov_pilot_cargo_used(&small) == 0,
                   "cargo too big for the hold is not loaded");
        }
    }

    printf("nov_test_goals: %d FAILED\n", fails);
    return 1;
}
