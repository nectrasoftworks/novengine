#include "nov_misn.h"
#include "nov_port.h"
#include "nov_ship.h"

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

    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Bounty Hunt");
    def.id = 300;
    def.ship_count = 3;
    def.cargo_qty = -1;
    def.travel_stel = -1;
    def.return_stel = 128;
    def.pay_val = 5000;
    def.can_abort = 1;

    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0, "accept bounty");
    expect(log.active[slot].kills_needed == 3, "kills needed 3");
    nov_misn_set_kill_baseline(&log, slot, 10);
    nov_misn_update_combat_goals(&log, 12, 1, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(log.active[slot].combat_goal_done == 0, "not enough kills yet");
    nov_misn_update_combat_goals(&log, 13, 1, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(log.active[slot].combat_goal_done == 1, "kills goal met");
    {
        int done = 0;
        int pay = nov_misn_on_land(&log, &pilot, 0, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done);
        expect(done == 1 && pay == 5000, "bounty completes on return");
    }

    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Escort Merchant to X");
    def.id = 301;
    def.return_stel = 128;
    def.travel_stel = 200;
    def.can_abort = 1;
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0 && log.active[slot].escort_required == 1, "escort flag");
    nov_misn_update_combat_goals(&log, 0, 0, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(log.active[slot].used == 0, "escort lost fails mission");

    /* Escort mission cannot complete without hired wingman on roster */
    memset(&def, 0, sizeof(def));
    snprintf(def.name, sizeof(def.name), "Escort Merchant to Y");
    def.id = 302;
    def.return_stel = 128;
    def.travel_stel = -1;
    def.can_abort = 1;
    def.pay_val = 100;
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0 && log.active[slot].escort_required == 1, "escort misn 2");
    log.active[slot].visited_travel = 1;
    {
        int done = 0;
        int pay = nov_misn_on_land(&log, &pilot, 0, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done);
        expect(done == 0 && pay == 0, "no complete without escort fleet");
        expect(log.active[slot].used == 1, "still active without escort");
        pay = nov_misn_on_land(&log, &pilot, 1, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done);
        expect(done == 1 && pay == 100, "completes with escort fleet count");
        expect(log.active[slot].used == 0, "escort slot cleared on complete");
    }

    if (fails == 0) {
        printf("nov_test_goals: ALL PASS\n");
        return 0;
    }
    printf("nov_test_goals: %d FAILED\n", fails);
    return 1;
}
