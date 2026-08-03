/*
 * Mission special ship spawn (Bible ShipSyst/Dude/Count/Goal/Behav).
 * Drives shipped nov_misn_spawn_specials + nov_traffic_spawn_special.
 */
#include "nov_misn.h"
#include "nov_port.h"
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
    nov_store store;
    nov_misn_log log;
    nov_misn def;
    nov_traffic traffic;
    nov_pilot pilot;
    nov_calendar cal;
    nov_ship_class cls;
    int slot;
    int i;
    int role2 = 0;
    int hostile = 0;
    int n;

    fails = 0;
    nov_store_init(&store);
    if (nov_store_load_game_dir(&store, "EV Nova") != NOV_OK) {
        printf("skip: no CE data\n");
        return 0;
    }

    memset(&cls, 0, sizeof(cls));
    cls.cargo = 30;
    nov_pilot_init(&pilot, &cls, 5000);
    nov_calendar_init(&cal);
    nov_misn_log_init(&log);
    nov_traffic_init(&traffic);

    /* CE bounty 140: ships=1 syst=-5 dude=154 goal=0 behav=0 */
    {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        (void)nov_type_parse("misn", &t);
        ref = nov_store_find(&store, &t, 140);
        expect(ref != NULL, "CE misn 140 present");
        if (ref == NULL) {
            nov_store_free(&store);
            return 1;
        }
        blob = nov_store_data(&store, ref, &len);
        expect(nov_misn_parse(&def, 140, ref->name, blob, (size_t)len) == NOV_OK,
               "parse CE 140");
        expect(def.ship_count == 1, "ship_count 1");
        expect(def.ship_dude >= 128, "ship_dude set");
        expect(def.ship_goal == NOV_MISN_GOAL_DESTROY, "goal destroy");
    }

    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=&store, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0, "accept bounty");
    expect(log.active[slot].special_quota == 1, "destroy quota 1");
    expect(log.active[slot].specials_spawned == 0, "not yet spawned");

    n = nov_misn_spawn_specials(&log, &traffic, &store, 130, NULL, 1000.0f, 1000.0f);
    expect(n >= 1, "spawned at least 1 special");
    expect(log.active[slot].specials_spawned == 1, "flag set");

    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (traffic.npcs[i].alive && traffic.npcs[i].role == 2) {
            role2++;
            if (traffic.npcs[i].fof == NOV_FOF_HOSTILE) {
                hostile++;
            }
        }
    }
    expect(role2 >= 1, "role=2 mission NPC present");
    expect(hostile >= 1, "destroy special is HOSTILE");

    /* Second spawn in same system is a no-op */
    n = nov_misn_spawn_specials(&log, &traffic, &store, 130, NULL, 1000.0f, 1000.0f);
    expect(n == 0, "no double-spawn same system");

    /* After clear flags (hyper), spawn again */
    nov_misn_clear_specials_flags(&log);
    nov_traffic_free(&traffic);
    nov_traffic_init(&traffic);
    n = nov_misn_spawn_specials(&log, &traffic, &store, 130, NULL, 2000.0f, 2000.0f);
    expect(n >= 1, "respawn after system clear");

    /* Hand-built escort specials: friendly */
    {
        nov_misn edef;
        int eslot;
        int friendly = 0;
        memset(&edef, 0, sizeof(edef));
        snprintf(edef.name, sizeof(edef.name), "Escort Merchant");
        edef.id = 900;
        edef.ship_count = 2;
        edef.ship_dude = def.ship_dude; /* reuse known dude */
        edef.ship_syst = -6;
        edef.ship_goal = NOV_MISN_GOAL_ESCORT;
        edef.ship_behav = 1;
        edef.return_stel = 128;
        edef.travel_stel = -1;
        edef.can_abort = 1;
        nov_traffic_free(&traffic);
        nov_traffic_init(&traffic);
        nov_misn_log_init(&log);
        eslot = nov_misn_accept(&log, &edef, &pilot, &(nov_misn_world){.store=&store, .syst_id=130, .spob_id=128, .cal=&cal});
        expect(eslot >= 0, "accept escort specials");
        n = nov_misn_spawn_specials(&log, &traffic, &store, 130, NULL, 0, 0);
        expect(n >= 1, "spawn escort specials");
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (traffic.npcs[i].alive && traffic.npcs[i].role == 2 &&
                traffic.npcs[i].fof == NOV_FOF_FRIENDLY) {
                friendly++;
            }
        }
        expect(friendly >= 1, "escort specials FRIENDLY");
        /*
         * Every one of them names its mission and its place in the
         * fleet, and the tag survives the slot being reused.
         */
        {
            int ord_seen = 0;
            int tagged = 0;

            for (i = 0; i < NOV_MAX_NPCS; i++) {
                const nov_npc *sp = &traffic.npcs[i];

                if (!sp->alive || sp->role != 2) {
                    continue;
                }
                tagged++;
                if (sp->misn_slot == eslot && sp->misn_id == 900 &&
                    sp->misn_ordinal >= 1 && sp->misn_ordinal <= 2) {
                    ord_seen |= 1 << (sp->misn_ordinal - 1);
                }
            }
            expect(tagged >= 1, "specials spawned");
            expect(ord_seen == 3,
                   "both specials name mission 900, ordinals one and two");
        }

        /*
         * When the mission ends its ships go back to being traffic. The
         * PE's terminal paths hand them over; leaving them tagged would
         * let whichever mission inherits the freed slot claim them.
         */
        {
            int still_special = 0;

            (void)nov_misn_abort(&log, eslot, &pilot,
                                 &(nov_misn_world){.store = &store,
                                                   .syst_id = 130,
                                                   .spob_id = 128,
                                                   .cal = &cal});
            nov_misn_update_special_goals(&log, &traffic, &pilot, NULL);
            for (i = 0; i < NOV_MAX_NPCS; i++) {
                if (traffic.npcs[i].alive && traffic.npcs[i].role == 2) {
                    still_special++;
                }
            }
            expect(still_special == 0,
                   "an aborted mission leaves no specials behind");
        }
    }

    /*
     * A rescue target has to still be disabled once the simulation has run
     * a tick. `disabled` is recomputed from armour every frame, so setting
     * the flag at spawn without touching armour lasted exactly one frame:
     * the ship flew off healthy, never matched find_boardable, and the only
     * way to finish the mission was to shoot the ship you came to rescue.
     */
    {
        nov_misn rdef;
        int rslot;
        int found = 0;

        memset(&rdef, 0, sizeof(rdef));
        snprintf(rdef.name, sizeof(rdef.name), "Rescue Freighter");
        rdef.id = 901;
        rdef.ship_count = 1;
        rdef.ship_dude = def.ship_dude;
        rdef.ship_syst = -6;
        rdef.ship_goal = NOV_MISN_GOAL_RESCUE;
        rdef.return_stel = 128;
        rdef.travel_stel = -1;
        rdef.can_abort = 1;

        nov_traffic_free(&traffic);
        nov_traffic_init(&traffic);
        nov_misn_log_init(&log);
        rslot = nov_misn_accept(
            &log, &rdef, &pilot,
            &(nov_misn_world){
                .store = &store, .syst_id = 130, .spob_id = 128, .cal = &cal});
        expect(rslot >= 0, "accept rescue specials");
        n = nov_misn_spawn_specials(&log, &traffic, &store, 130, NULL, 0, 0);
        expect(n >= 1, "spawn rescue specials");

        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (traffic.npcs[i].alive && traffic.npcs[i].role == 2) {
                found = 1;
                expect(nov_npc_is_disabled(&traffic.npcs[i]),
                       "the rescue target spawns disabled");
                break;
            }
        }
        expect(found, "a rescue special reached the pool");

        /* One AI tick is all it used to take to clear the flag. */
        nov_traffic_step(&traffic, 1.0f / 30.0f, 10000.0f, 10000.0f, 0.0f,
                         0.0f, 0.0f);
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (traffic.npcs[i].alive && traffic.npcs[i].role == 2) {
                expect(nov_npc_is_disabled(&traffic.npcs[i]),
                       "and is still disabled after a tick");
                break;
            }
        }
    }

    /*
     * ShipSyst -3 and -4: the ships wait where the mission sends you.
     * A hundred and four CE missions ask for one or the other, and with
     * no stellar-to-system map to resolve them they all spawned in
     * whatever system the player was in — so the ships you were sent to
     * destroy at the far end followed you around instead.
     */
    {
        static nov_i16 map[0x800];
        nov_misn_log slog;
        nov_traffic strf;
        int k;
        int n1;
        int n2;

        for (k = 0; k < 0x800; k++) {
            map[k] = -1;
        }
        map[600 - 128] = 42; /* stellar 600 sits in system 42 */

        nov_misn_log_init(&slog);
        nov_traffic_init(&strf);
        slog.active[0].used = 1;
        slog.active[0].accept_syst = 130;
        slog.active[0].travel_spob = 600;
        slog.active[0].return_spob = -1;
        slog.active[0].def.ship_count = 1;
        slog.active[0].def.ship_dude = 128;
        slog.active[0].def.ship_syst = -3;

        n1 = nov_misn_spawn_specials(&slog, &strf, &store, 43, map, 0.0f,
                                     0.0f);
        expect(n1 == 0, "a -3 special does not appear in the wrong system");

        slog.active[0].specials_spawned = 0;
        n2 = nov_misn_spawn_specials(&slog, &strf, &store, 42, map, 0.0f,
                                     0.0f);
        expect(n2 > 0, "and does appear in the travel stellar's own");

        /* Without a map it falls back to wherever the player is. */
        slog.active[0].specials_spawned = 0;
        expect(nov_misn_spawn_specials(&slog, &strf, &store, 43, NULL, 0.0f,
                                       0.0f) > 0,
               "with nothing to resolve it, the old behaviour stands");

        nov_traffic_free(&strf);
    }

    nov_traffic_free(&traffic);
    nov_store_free(&store);

    if (fails == 0) {
        printf("nov_test_specials: ALL PASS\n");
        return 0;
    }
    printf("nov_test_specials: %d FAILED\n", fails);
    return 1;
}
