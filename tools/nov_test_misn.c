/*
 * Unit tests for mission cargo + calendar (S1) — pure nov_misn API.
 */
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_ship.h"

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

    slot = nov_misn_accept(&log, &def, 128, NULL, 130, &pilot, &cal);
    expect(slot >= 0, "accept delivery");
    expect(pilot.cargo[0] == 5, "cargo loaded on accept");
    expect(log.active[slot].cargo_picked == 1, "picked flag");

    /* Travel land */
    log.active[slot].travel_spob = 200;
    log.active[slot].return_spob = 128;
    pay = nov_misn_on_land(&log, 200, &pilot, &cal, 0, &done);
    expect(log.active[slot].visited_travel == 1, "visited travel");
    expect(pay == 0, "no pay at travel when drop is return");

    /* Return land completes */
    pay = nov_misn_on_land(&log, 128, &pilot, &cal, 0, &done);
    expect(done == 1, "completed on return");
    expect(pay == 1000, "paid 1000");
    expect(pilot.cargo[0] == 0, "cargo unloaded");
    expect(log.active_count == 0, "log empty");

    /* Calendar day pass */
    nov_calendar_add_days(&cal, 3);
    expect(cal.day == 3, "day advanced");

    /* Abort with cargo */
    slot = nov_misn_accept(&log, &def, 128, NULL, 130, &pilot, &cal);
    expect(slot >= 0 && pilot.cargo[0] == 5, "re-accept with cargo");
    expect(nov_misn_abort(&log, slot, &pilot) == 1, "abort ok");
    expect(pilot.cargo[0] == 0, "abort dumps cargo");

    if (fails == 0) {
        printf("nov_test_misn: ALL PASS\n");
        return 0;
    }
    printf("nov_test_misn: %d FAILED\n", fails);
    return 1;
}
