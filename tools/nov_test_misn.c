/*
 * Unit tests for mission cargo + calendar (S1) — pure nov_misn API.
 */
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_rmap.h"
#include "nov_ship.h"
#include "nov_store.h"

/* Lifecycle world helper for tests. */
static nov_misn_world W(const nov_store *st, nov_i16 syst, nov_i16 spob, nov_calendar *cal)
{
    nov_misn_world w;
    nov_misn_world_init(&w, st, syst, spob, cal);
    return w;
}


#include <stdio.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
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
    int done = 0;
    int pay;

    fails = 0;
    memset(&cls, 0, sizeof(cls));
    cls.cargo = 50;
    nov_pilot_init(&pilot, &cls, 10000);
    nov_calendar_init(&cal);
    nov_misn_log_init(&log);

    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Test Delivery");
    def.id = 200;
    def.travel_stel = 200;
    def.return_stel = 128;
    def.cargo_type = 0; /* food */
    def.cargo_qty = 5;
    def.pickup_mode = NOV_MISN_PICK_START;
    def.dropoff_mode = NOV_MISN_DROP_RETURN;
    def.pay_val = 1000;
    def.can_abort = 1;

    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0, "accept delivery");
    expect(pilot.cargo[0] == 5, "cargo loaded on accept");
    expect(log.active[slot].cargo_picked == 1, "picked flag");

    /* Travel land */
    log.active[slot].travel_spob = 200;
    log.active[slot].return_spob = 128;
    pay = nov_misn_on_land(&log, &pilot, 0, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=200, .cal=&cal}, &done);
    expect(log.active[slot].visited_travel == 1, "visited travel");
    expect(pay == 0, "no pay at travel when drop is return");

    /* Return land completes */
    pay = nov_misn_on_land(&log, &pilot, 0, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done);
    expect(done == 1, "completed on return");
    expect(pay == 1000, "paid 1000");
    expect(pilot.cargo[0] == 0, "cargo unloaded");
    expect(log.active_count == 0, "log empty");

    /* Calendar day pass */
    nov_calendar_add_days(&cal, 3);
    expect(cal.day == 3, "day advanced");

    /* Abort with cargo */
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0 && pilot.cargo[0] == 5, "re-accept with cargo");
    expect(nov_misn_abort(&log, slot, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal}) == 1, "abort ok");
    expect(pilot.cargo[0] == 0, "abort dumps cargo");

    /* CanAbort=0 refuses abort */
    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Story Mission");
    def.id = 201;
    def.return_stel = 128;
    def.travel_stel = -1;
    def.pay_val = 10;
    def.can_abort = 0;
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0, "accept non-abortable");
    expect(nov_misn_abort(&log, slot, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal}) == 0, "can_abort 0 blocks abort");
    expect(log.active[slot].used == 1, "still active after blocked abort");
    (void)nov_misn_abort_first(&log, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal}); /* should skip */
    expect(log.active[slot].used == 1, "abort_first skips non-abortable");
    /* Force clear for next tests */
    log.active[slot].def.can_abort = 1;
    expect(nov_misn_abort(&log, slot, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal}) == 1, "force abort after flag");

    /* TimeLimit: fail after deadline via day pass */
    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Rush Delivery");
    def.id = 202;
    def.return_stel = 128;
    def.travel_stel = -1;
    def.pay_val = 50;
    def.can_abort = 1;
    def.time_limit = 2;
    nov_calendar_init(&cal);
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0, "accept timed");
    expect(log.active[slot].deadline_day == 2, "deadline day+2");
    {
        int failed = 0;
        (void)nov_misn_on_day_pass(&log, 1, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal}, &failed);
        expect(cal.day == 1 && log.active[slot].used == 1, "day1 still active");
        failed = 0;
        (void)nov_misn_on_day_pass(&log, 2, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal}, &failed);
        expect(cal.day == 3, "day advanced past deadline");
        expect(log.active[slot].used == 0, "timed out failed mission");
        expect(failed >= 1, "out_failed set");
    }

    /* ShipGoal ESCORT / DESTROY (no name fallback needed) */
    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Wing Cover");
    def.id = 203;
    def.return_stel = 128;
    def.travel_stel = -1;
    def.ship_count = 1;
    def.ship_goal = NOV_MISN_GOAL_ESCORT;
    def.can_abort = 1;
    def.pay_val = 1;
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0 && log.active[slot].escort_required == 1, "ShipGoal escort");
    expect(log.active[slot].kills_needed == 0, "escort not kill quota");
    log.active[slot].def.can_abort = 1;
    (void)nov_misn_abort(&log, slot, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});

    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Destroy Target");
    def.id = 204;
    def.return_stel = 128;
    def.travel_stel = -1;
    def.ship_count = 4;
    def.ship_goal = NOV_MISN_GOAL_DESTROY;
    def.cargo_qty = -1;
    def.can_abort = 1;
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0 && log.active[slot].kills_needed == 4, "ShipGoal destroy quota");
    expect(log.active[slot].escort_required == 0, "destroy not escort");

    /* Parse CanAbort/TimeLimit/ShipGoal from synthetic blob */
    {
        nov_u8 blob[80];
        nov_misn m;
        memset(blob, 0, sizeof(blob));
        /* minimal valid: fill BE16/32 fields of interest */
        blob[32] = 0;
        blob[33] = 2; /* ship_count = 2 */
        blob[38] = 0;
        blob[39] = 3; /* ship_goal = ESCORT */
        blob[66] = 0;
        blob[67] = 0; /* can_abort = 0 */
        blob[68] = 0;
        blob[69] = 5; /* time_limit = 5 */
        expect(nov_misn_parse(&m, 500, "Synth", blob, sizeof(blob)) == 0, "parse ok");
        expect(m.ship_count == 2, "parse ship_count");
        expect(m.ship_goal == NOV_MISN_GOAL_ESCORT, "parse ship_goal");
        expect(m.can_abort == 0, "parse can_abort");
        expect(m.time_limit == 5, "parse time_limit");
    }

    /* OnSuccess set expression applied on complete */
    {
        nov_misn_log lg;
        nov_misn d;
        int done2 = 0;
        int slot2;
        nov_misn_log_init(&lg);
        memset(&d, 0, sizeof(d));
        snprintf(d.name, sizeof(d.name), "Story Beat");
        d.id = 400;
        d.return_stel = 128;
        d.travel_stel = -1;
        d.pay_val = 10;
        d.can_abort = 1;
        snprintf(d.on_success, sizeof(d.on_success), "b350 b6666");
        slot2 = nov_misn_accept(&lg, &d, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
        expect(slot2 >= 0, "accept story");
        lg.active[slot2].visited_travel = 1;
        nov_bits_clear(&pilot.bits, 350);
        nov_bits_clear(&pilot.bits, 6666);
        (void)nov_misn_on_land(&lg, &pilot, 0, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done2);
        expect(done2 == 1, "story complete");
        expect(nov_bits_test(&pilot.bits, 350) == 1, "OnSuccess set b350");
        expect(nov_bits_test(&pilot.bits, 6666) == 1, "OnSuccess set b6666");
    }

    /* OnSuccess Dxxx removes outfit from pilot (shipped on_land path) */
    {
        nov_misn_log lg;
        nov_misn d;
        int done2 = 0;
        int slot2;
        nov_misn_log_init(&lg);
        memset(&d, 0, sizeof(d));
        snprintf(d.name, sizeof(d.name), "Dump Gear");
        d.id = 401;
        d.return_stel = 128;
        d.travel_stel = -1;
        d.pay_val = 1;
        d.can_abort = 1;
        snprintf(d.on_success, sizeof(d.on_success), "D209");
        (void)nov_pilot_add_outf(&pilot, 209, 1, 0);
        expect(nov_pilot_owned(&pilot, 209) >= 1, "own outf 209 before complete");
        slot2 = nov_misn_accept(&lg, &d, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
        expect(slot2 >= 0, "accept dump gear");
        lg.active[slot2].visited_travel = 1;
        (void)nov_misn_on_land(&lg, &pilot, 0, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done2);
        expect(done2 == 1, "dump gear complete");
        expect(nov_pilot_owned(&pilot, 209) == 0, "OnSuccess D209 removed outfit");
    }

    /* AvailBits gates offers */
    {
        nov_bits gate;
        nov_bits_clear_all(&gate);
        expect(nov_bits_eval(&gate, "!b424") == 1, "random job avail clear");
        nov_bits_set(&gate, 424);
        expect(nov_bits_eval(&gate, "!b424") == 0, "random job blocked b424");
    }

    /*
     * Real CE misn blobs: parse AvailBits / On* from EV Nova data.
     * Drives shipped nov_misn_parse + nov_bits_apply_ctx (not hand-set strings).
     */
    {
        nov_store store;
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_misn m;
        const char *data = "EV Nova";

        nov_store_init(&store);
        if (nov_store_load_game_dir(&store, data) == NOV_OK) {
            (void)nov_type_parse("misn", &t);
            ref = nov_store_find(&store, &t, 129);
            expect(ref != NULL, "CE misn 129 present");
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(blob != NULL && len > 0x557u, "CE misn 129 blob size");
                expect(nov_misn_parse(&m, 129, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE misn 129");
                expect(strstr(m.avail_bits, "b350") != NULL,
                       "CE 129 AvailBits mentions b350");
                expect(strstr(m.on_accept, "b4444") != NULL ||
                           strstr(m.on_accept, "S781") != NULL,
                       "CE 129 OnAccept has S/b");
                expect(strstr(m.on_success, "b351") != NULL,
                       "CE 129 OnSuccess has b351");
                expect(strstr(m.on_success, "S797") != NULL,
                       "CE 129 OnSuccess has S797");

                /*
                 * Full accept → complete path through shipped on_land with store:
                 * OnSuccess S797 must leave mission 797 active (not printf-only).
                 */
                {
                    nov_misn_log lg;
                    int slot2;
                    int done2 = 0;
                    int found797 = 0;
                    int si;
                    nov_misn_log_init(&lg);
                    nov_bits_clear_all(&pilot.bits);
                    /* Satisfy AvailBits of 129 for any later offer checks. */
                    nov_bits_set(&pilot.bits, 350);
                    m.return_stel = 128;
                    m.travel_stel = -1;
                    m.can_abort = 1;
                    slot2 = nov_misn_accept(&lg, &m, &pilot, &(nov_misn_world){.store=&store, .syst_id=130, .spob_id=128, .cal=&cal});
                    expect(slot2 >= 0, "accept CE 129");
                    if (slot2 >= 0) {
                        lg.active[slot2].visited_travel = 1;
                        lg.active[slot2].return_spob = 128;
                        (void)nov_misn_on_land(&lg, &pilot, 0, &(nov_misn_world){.store=&store, .syst_id=130, .spob_id=128, .cal=&cal}, &done2);
                        expect(done2 >= 1, "CE 129 completed on land");
                        expect(nov_bits_test(&pilot.bits, 351) == 1,
                               "CE 129 OnSuccess set b351 via on_land");
                        for (si = 0; si < NOV_MISN_ACTIVE_MAX; si++) {
                            if (lg.active[si].used &&
                                lg.active[si].def.id == 797) {
                                found797 = 1;
                                break;
                            }
                        }
                        expect(found797 == 1,
                               "CE 129 OnSuccess S797 auto-started active misn");
                    }
                }
            }
            ref = nov_store_find(&store, &t, 128);
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_misn_parse(&m, 128, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE misn 128");
                expect(strstr(m.on_success, "350") != NULL ||
                           strstr(m.on_success, "b350") != NULL,
                       "CE 128 OnSuccess sets 350");
            }
            nov_store_free(&store);
        } else {
            printf("skip: CE data dir not found for misn blob test\n");
        }
    }

    if (fails == 0) {
        printf("nov_test_misn: ALL PASS\n");
        return 0;
    }
    printf("nov_test_misn: %d FAILED\n", fails);
    return 1;
}
