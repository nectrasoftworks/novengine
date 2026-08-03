/*
 * Unit tests for mission cargo + calendar (S1) — pure nov_misn API.
 */
#include "nov_legal.h"
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_galaxy.h"
#include "nov_rmap.h"
#include "nov_ship.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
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

/*
 * A stellar's owning government, for the AvailStel bands. Those compare
 * against a real gövt id, so a fixture that leaves it zero is asking
 * about a government that does not exist.
 */
static nov_i16 spob_govt_of(const nov_store *st, nov_i16 spob_id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_spob sp;

    if (nov_type_parse("spob", &t) != NOV_OK) {
        return -1;
    }
    ref = nov_store_find(st, &t, spob_id);
    if (ref == NULL) {
        return -1;
    }
    blob = nov_store_data(st, ref, &len);
    if (blob == NULL ||
        nov_spob_parse(&sp, spob_id, ref->name, blob, (size_t)len) != NOV_OK) {
        return -1;
    }
    return sp.government;
}

/* Load one mïsn straight out of the store, for the chain walks below. */
static int misn_load_by_id(const nov_store *st, nov_i16 id, nov_misn *out)
{
    nov_type mt;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (nov_type_parse("misn", &mt) != NOV_OK) {
        return NOV_ERR_ARG;
    }
    ref = nov_store_find(st, &mt, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(st, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_IO;
    }
    return nov_misn_parse(out, id, ref->name, blob, (size_t)len);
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
    expect(pilot.misn_cargo == 5, "cargo loaded on accept");
    expect(pilot.cargo[0] == 0,
           "and it is the mission's, not in the commodity hold");
    expect(log.active[slot].cargo_picked == 1, "picked flag");

    /* Travel land */
    log.active[slot].travel_spob = 200;
    log.active[slot].return_spob = 128;
    pay = nov_misn_on_land(&log, &pilot, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=200, .cal=&cal}, &done);
    expect(log.active[slot].visited_travel == 1, "visited travel");
    expect(pay == 0, "no pay at travel when drop is return");

    /* Return land completes */
    pay = nov_misn_on_land(&log, &pilot, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done);
    expect(done == 1, "completed on return");
    expect(pay == 1000, "paid 1000");
    expect(pilot.cargo[0] == 0, "cargo unloaded");
    expect(log.active_count == 0, "log empty");

    /* Calendar day pass */
    nov_calendar_add_days(&cal, 3);
    expect(cal.day == 3, "day advanced");

    /* Abort with cargo */
    slot = nov_misn_accept(&log, &def, &pilot, &(nov_misn_world){.store=NULL, .syst_id=130, .spob_id=128, .cal=&cal});
    expect(slot >= 0 && pilot.misn_cargo == 5, "re-accept with cargo");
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
    expect(slot >= 0, "ShipGoal escort accepted");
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
    expect(slot >= 0 && log.active[slot].special_quota == 4,
           "ShipGoal destroy quota");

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
        /* TimeLimit @0x40, CanAbort @0x42 (walkthrough-sweep proven). */
        blob[0x40] = 0;
        blob[0x41] = 5; /* time_limit = 5 */
        blob[0x42] = 0;
        blob[0x43] = 0; /* can_abort = 0 */
        expect(nov_misn_parse(&m, 500, "Synth", blob, sizeof(blob)) == 0, "parse ok");
        expect(m.ship_count == 2, "parse ship_count");
        expect(m.ship_goal == NOV_MISN_GOAL_ESCORT, "parse ship_goal");
        expect(m.can_abort == 0, "parse can_abort");
        expect(m.time_limit == 5, "parse time_limit");
    }

    /*
     * A mission whose reward is a legal-record pardon (negative PayVal
     * band) and a CompGovt reward loop, both on completion.
     */
    {
        static nov_legal_map lm;
        static nov_legal lg2;
        nov_govt_table gt2;
        nov_misn_log cl;
        nov_misn cd;
        nov_pilot cp;
        nov_ship_class ch;
        int done3 = 0;
        int slot3;

        nov_govt_table_init(&gt2);
        gt2.g[128].loaded = 1;
        gt2.g[128].id = 128;
        gt2.g[128].class_id[0] = gt2.g[128].class_id[1] =
            gt2.g[128].class_id[2] = gt2.g[128].class_id[3] = -1;
        gt2.g[128].enemy[0] = 77; /* the enemy govt's class */
        gt2.g[128].enemy[1] = gt2.g[128].enemy[2] = gt2.g[128].enemy[3] = -1;
        gt2.g[128].ally[0] = gt2.g[128].ally[1] = gt2.g[128].ally[2] =
            gt2.g[128].ally[3] = -1;
        gt2.g[130].loaded = 1;
        gt2.g[130].id = 130;
        gt2.g[130].class_id[0] = 77;
        gt2.g[130].class_id[1] =
            gt2.g[130].class_id[2] = gt2.g[130].class_id[3] = -1;
        gt2.g[130].enemy[0] = gt2.g[130].enemy[1] = gt2.g[130].enemy[2] =
            gt2.g[130].enemy[3] = -1;
        gt2.g[130].ally[0] = gt2.g[130].ally[1] = gt2.g[130].ally[2] =
            gt2.g[130].ally[3] = -1;

        memset(&lm, 0, sizeof(lm));
        lm.syst[5].govt = 128;   /* the hiring government */
        lm.syst[6].govt = 130;   /* its enemy */
        lm.count = 7;
        memset(&lg2, 0, sizeof(lg2));
        nov_legal_set(&lg2, 5, 0);
        nov_legal_set(&lg2, 6, 0);

        memset(&ch, 0, sizeof(ch));
        ch.cargo = 100;
        nov_pilot_init(&cp, &ch, 1000);
        cp.cargo_cap = 100;
        nov_misn_log_init(&cl);

        memset(&cd, 0, sizeof(cd));
        snprintf(cd.name, sizeof(cd.name), "Pardon Run");
        cd.id = 480;
        cd.pay_val = 0;
        cd.comp_govt = 128;
        cd.comp_reward = 40;
        cd.travel_stel = -1;
        cd.return_stel = 128;
        cd.can_abort = 1;
        slot3 = nov_misn_accept(&cl, &cd, &cp,
                                &(nov_misn_world){.store = NULL,
                                                  .syst_id = 130,
                                                  .spob_id = 128,
                                                  .cal = NULL});
        expect(slot3 >= 0, "the CompGovt mission accepts");
        cl.active[slot3].visited_travel = 1;
        (void)nov_misn_on_land(&cl, &cp,
                               &(nov_misn_world){.store = NULL,
                                                 .syst_id = 0,
                                                 .spob_id = 128,
                                                 .cal = NULL,
                                                 .legal = &lg2,
                                                 .legal_map = &lm,
                                                 .govts = &gt2},
                               &done3);
        expect(done3 == 1, "the pardon mission completes");
        expect(nov_legal_get(&lg2, 5) == 40,
               "the hiring government's standing rises by CompReward");
        expect(nov_legal_get(&lg2, 6) == -20,
               "its enemy's falls by half, truncated");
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
        (void)nov_misn_on_land(&lg, &pilot, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done2);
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
        (void)nov_misn_on_land(&lg, &pilot, &(nov_misn_world){.store=NULL, .syst_id=0, .spob_id=128, .cal=&cal}, &done2);
        expect(done2 == 1, "dump gear complete");
        expect(nov_pilot_owned(&pilot, 209) == 0, "OnSuccess D209 removed outfit");
    }

    /*
     * Lifecycle matrix: OnAccept / OnSuccess / OnAbort / OnFailure × b / G / D.
     * Proves every On* path runs process_set_fx with world (store may be NULL;
     * Sxxx covered below when CE data is present).
     */
    {
        enum { N_LIFE = 4, N_OP = 3 };
        static const char *life_name[N_LIFE] = {
            "OnAccept", "OnSuccess", "OnAbort", "OnFailure"
        };
        /* Which field to fill: 0 accept, 1 success, 2 abort, 3 failure */
        int li, oi;
        for (li = 0; li < N_LIFE; li++) {
            for (oi = 0; oi < N_OP; oi++) {
                nov_misn_log lg;
                nov_misn d;
                nov_calendar c;
                int slot2;
                int bit = 500 + li * 10 + oi;
                int outf = 300 + li * 10 + oi;
                char expr[64];
                char label[96];
                nov_misn_world mw;

                nov_misn_log_init(&lg);
                nov_calendar_init(&c);
                nov_bits_clear_all(&pilot.bits);
                /* Drop any leftover test outfits from earlier cells. */
                while (nov_pilot_owned(&pilot, (nov_i16)outf) > 0) {
                    (void)nov_pilot_remove_outf(&pilot, (nov_i16)outf, 1, NULL);
                }

                memset(&d, 0, sizeof(d));
                snprintf(d.name, sizeof(d.name), "Mx %s %d", life_name[li], oi);
                d.id = (nov_i16)(900 + li * 10 + oi);
                d.return_stel = 128;
                d.travel_stel = -1;
                d.pay_val = 1;
                d.can_abort = 1;
                if (li == 3) {
                    /* Failure path: run the clock out on it. */
                    d.time_limit = 5;
                }

                if (oi == 0) {
                    snprintf(expr, sizeof(expr), "b%d", bit);
                } else if (oi == 1) {
                    snprintf(expr, sizeof(expr), "G%d", outf);
                } else {
                    snprintf(expr, sizeof(expr), "D%d", outf);
                    (void)nov_pilot_add_outf(&pilot, (nov_i16)outf, 1, 0);
                    expect(nov_pilot_owned(&pilot, (nov_i16)outf) >= 1,
                           "matrix pre-grant for D");
                }

                if (li == 0) {
                    snprintf(d.on_accept, sizeof(d.on_accept), "%s", expr);
                } else if (li == 1) {
                    snprintf(d.on_success, sizeof(d.on_success), "%s", expr);
                } else if (li == 2) {
                    snprintf(d.on_abort, sizeof(d.on_abort), "%s", expr);
                } else {
                    snprintf(d.on_failure, sizeof(d.on_failure), "%s", expr);
                }

                nov_misn_world_init(&mw, NULL, 130, 128, &c);
                slot2 = nov_misn_accept(&lg, &d, &pilot, &mw);
                snprintf(label, sizeof(label), "matrix %s accept", life_name[li]);
                expect(slot2 >= 0, label);

                if (li == 0) {
                    /* OnAccept already ran. */
                } else if (li == 1) {
                    int done2 = 0;
                    lg.active[slot2].visited_travel = 1;
                    lg.active[slot2].return_spob = 128;
                    (void)nov_misn_on_land(&lg, &pilot, &mw, &done2);
                    expect(done2 == 1, "matrix OnSuccess completed");
                } else if (li == 2) {
                    expect(nov_misn_abort(&lg, slot2, &pilot, &mw) == 1,
                           "matrix OnAbort abort ok");
                } else {
                    int failed = 0;

                    expect(lg.active[slot2].deadline_day > 0,
                           "matrix OnFailure has a deadline");
                    (void)nov_misn_on_day_pass(&lg, 6, &pilot, &mw, &failed);
                    expect(lg.active[slot2].used == 0,
                           "matrix OnFailure cleared slot");
                }

                if (oi == 0) {
                    snprintf(label, sizeof(label), "matrix %s b%d", life_name[li],
                             bit);
                    expect(nov_bits_test(&pilot.bits, bit) == 1, label);
                } else if (oi == 1) {
                    snprintf(label, sizeof(label), "matrix %s G%d", life_name[li],
                             outf);
                    expect(nov_pilot_owned(&pilot, (nov_i16)outf) >= 1, label);
                } else {
                    snprintf(label, sizeof(label), "matrix %s D%d", life_name[li],
                             outf);
                    expect(nov_pilot_owned(&pilot, (nov_i16)outf) == 0, label);
                }
            }
        }
    }

    /* AvailBits gates offers */
    {
        nov_bits gate;
        nov_bits_clear_all(&gate);
        expect(nov_bits_eval(&gate, "!b424") == 1, "random job avail clear");
        nov_bits_set(&gate, 424);
        expect(nov_bits_eval(&gate, "!b424") == 0, "random job blocked b424");
    }

    /* OnRefuse: offered (not active) mission runs set expr via world */
    {
        nov_misn_log lg;
        nov_misn d;
        nov_calendar c;
        nov_misn_log_init(&lg);
        nov_calendar_init(&c);
        memset(&d, 0, sizeof(d));
        snprintf(d.name, sizeof(d.name), "Refuse Me");
        d.id = 450;
        snprintf(d.on_refuse, sizeof(d.on_refuse), "b777 G310");
        nov_bits_clear_all(&pilot.bits);
        while (nov_pilot_owned(&pilot, 310) > 0) {
            (void)nov_pilot_remove_outf(&pilot, 310, 1, NULL);
        }
        nov_misn_refuse(&lg, &d, &pilot,
                        &(nov_misn_world){.store = NULL,
                                          .syst_id = 130,
                                          .spob_id = 128,
                                          .cal = &c});
        expect(nov_bits_test(&pilot.bits, 777) == 1, "OnRefuse set b777");
        expect(nov_pilot_owned(&pilot, 310) >= 1, "OnRefuse G310 grant");
        expect(lg.active_count == 0, "refuse does not activate mission");
    }

    /*
     * Bible AvailRecord / AvailRating pure gates (shipped helpers).
     * Docs: EV Nova Documentation/Nova Bible.txt AvailRecord/AvailRating + App I/II.
     */
    {
        expect(nov_misn_avail_record_ok(0, 0, 0, 0) == 1, "rec 0 ignore");
        expect(nov_misn_avail_record_ok(2, 1, 0, 0) == 0, "rec 2 need legal>=2");
        expect(nov_misn_avail_record_ok(2, 2, 0, 0) == 1, "rec 2 legal 2 ok");
        expect(nov_misn_avail_record_ok(2, 5, 0, 0) == 1, "rec 2 legal 5 ok");
        expect(nov_misn_avail_record_ok(-16, 0, 0, 0) == 0,
               "rec -16 need criminal");
        expect(nov_misn_avail_record_ok(-16, -16, 0, 0) == 1,
               "rec -16 legal -16 ok");
        expect(nov_misn_avail_record_ok(-16, -20, 0, 0) == 1,
               "rec -16 legal -20 ok");
        expect(nov_misn_avail_record_ok((nov_i16)-32000, 0, 0, 0) == 0,
               "dom this fail");
        expect(nov_misn_avail_record_ok((nov_i16)-32000, 0, 1, 0) == 1,
               "dom this ok");
        expect(nov_misn_avail_record_ok((nov_i16)-32001, 0, 0, 0) == 0,
               "dom any fail");
        expect(nov_misn_avail_record_ok((nov_i16)-32001, 0, 0, 1) == 1,
               "dom any ok");

        expect(nov_misn_avail_rating_ok((nov_i16)-1, 0) == 1, "rat -1 ignore");
        expect(nov_misn_avail_rating_ok(0, 0) == 1, "rat 0 rating 0 ok");
        expect(nov_misn_avail_rating_ok(10, 5) == 0, "rat 10 need >=10");
        expect(nov_misn_avail_rating_ok(10, 10) == 1, "rat 10 rating 10 ok");
        expect(nov_misn_avail_rating_ok(10, 50) == 1, "rat 10 rating 50 ok");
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
                /*
                 * Slot order proven by the walkthrough sweep: OnAccept
                 * @0x15b sets the underway bit b511; OnRefuse @0x25a
                 * is the documented fork into Polaris (S781 b4444).
                 */
                expect(strstr(m.on_accept, "b511") != NULL,
                       "CE 129 OnAccept has b511 @0x15b");
                expect(strstr(m.on_refuse, "b4444") != NULL &&
                           strstr(m.on_refuse, "S781") != NULL,
                       "CE 129 OnRefuse forks to Polaris (S781 b4444)");
                expect(strstr(m.on_success, "b351") != NULL,
                       "CE 129 OnSuccess has b351");
                expect(strstr(m.on_success, "S797") != NULL,
                       "CE 129 OnSuccess has S797");

                /* Refuse path: OnRefuse b4444 via shipped nov_misn_refuse. */
                {
                    nov_misn_log lg;
                    nov_misn_log_init(&lg);
                    nov_bits_clear_all(&pilot.bits);
                    nov_misn_refuse(
                        &lg, &m, &pilot,
                        &(nov_misn_world){.store = &store,
                                          .syst_id = 130,
                                          .spob_id = 128,
                                          .cal = &cal});
                    expect(nov_bits_test(&pilot.bits, 4444) == 1,
                           "CE 129 refuse sets b4444 via on_refuse");
                    expect(nov_bits_test(&pilot.bits, 511) == 0,
                           "and does not set the accept-side b511");
                }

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
                        (void)nov_misn_on_land(&lg, &pilot, &(nov_misn_world){.store=&store, .syst_id=130, .spob_id=128, .cal=&cal}, &done2);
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

                /*
                 * Lifecycle S matrix (needs store): OnAccept / OnAbort /
                 * OnFailure each auto-start CE 797 via S797.
                 * OnSuccess S already covered above via real CE 129.
                 */
                {
                    int path;
                    for (path = 0; path < 3; path++) {
                        nov_misn_log lg;
                        nov_misn d;
                        int slot2;
                        int found797 = 0;
                        int si;
                        const char *pname =
                            path == 0 ? "OnAccept" :
                            path == 1 ? "OnAbort" : "OnFailure";
                        char label[96];

                        nov_misn_log_init(&lg);
                        nov_bits_clear_all(&pilot.bits);
                        memset(&d, 0, sizeof(d));
                        snprintf(d.name, sizeof(d.name), "S matrix %s", pname);
                        d.id = (nov_i16)(920 + path);
                        d.return_stel = 128;
                        d.travel_stel = -1;
                        d.pay_val = 1;
                        d.can_abort = 1;
                        if (path == 2) {
                            d.time_limit = 5;
                        }
                        if (path == 0) {
                            snprintf(d.on_accept, sizeof(d.on_accept), "S797");
                        } else if (path == 1) {
                            snprintf(d.on_abort, sizeof(d.on_abort), "S797");
                        } else {
                            snprintf(d.on_failure, sizeof(d.on_failure), "S797");
                        }

                        slot2 = nov_misn_accept(
                            &lg, &d, &pilot,
                            &(nov_misn_world){.store = &store,
                                              .syst_id = 130,
                                              .spob_id = 128,
                                              .cal = &cal});
                        snprintf(label, sizeof(label), "CE S matrix %s accept",
                                 pname);
                        expect(slot2 >= 0, label);
                        if (slot2 < 0) {
                            continue;
                        }
                        if (path == 1) {
                            expect(nov_misn_abort(
                                       &lg, slot2, &pilot,
                                       &(nov_misn_world){.store = &store,
                                                         .syst_id = 130,
                                                         .spob_id = 128,
                                                         .cal = &cal}) == 1,
                                   "CE S matrix OnAbort");
                        } else if (path == 2) {
                            nov_i16 orig_id = d.id;
                            int orig_alive = 0;
                            int failed = 0;
                            (void)nov_misn_on_day_pass(
                                &lg, 6, &pilot,
                                &(nov_misn_world){.store = &store,
                                                  .syst_id = 130,
                                                  .spob_id = 128,
                                                  .cal = &cal},
                                &failed);
                            /* S may reuse the freed slot; only orig id must go. */
                            for (si = 0; si < NOV_MISN_ACTIVE_MAX; si++) {
                                if (lg.active[si].used &&
                                    lg.active[si].def.id == orig_id) {
                                    orig_alive = 1;
                                    break;
                                }
                            }
                            expect(orig_alive == 0,
                                   "CE S matrix OnFailure cleared orig");
                        }
                        for (si = 0; si < NOV_MISN_ACTIVE_MAX; si++) {
                            if (lg.active[si].used &&
                                lg.active[si].def.id == 797) {
                                found797 = 1;
                                break;
                            }
                        }
                        snprintf(label, sizeof(label),
                                 "CE S matrix %s auto-started 797", pname);
                        expect(found797 == 1, label);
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

            /* build_offers applies AvailRecord via pilot.legal (shipped path). */
            {
                nov_misn_offer offers[64];
                nov_pilot p0;
                nov_pilot p5;
                int n0;
                int n5;
                int i;
                int bad = 0;
                int rec_pos_at_0 = 0;
                int rec_pos_at_5 = 0;
                nov_misn m132;
                const nov_res_ref *r132;
                const nov_u8 *b132;
                nov_u32 l132 = 0;

                memset(&p0, 0, sizeof(p0));
                memset(&p5, 0, sizeof(p5));
                p0.legal = 0;
                p0.combat_rating = 0;
                p5.legal = 5;
                p5.combat_rating = 100;

                /*
                 * CE 132 "Escort Merchant to <RST>" pins the avail block's
                 * offsets. Disk +0x02 is padding; reading it as AvailLoc
                 * (which we used to do) made every mission look like a
                 * computer mission and shifted the other four fields.
                 */
                r132 = nov_store_find(&store, &t, 132);
                expect(r132 != NULL, "CE misn 132 present");
                if (r132 != NULL) {
                    b132 = nov_store_data(&store, r132, &l132);
                    expect(nov_misn_parse(&m132, 132, r132->name, b132,
                                          (size_t)l132) == NOV_OK,
                           "parse CE 132");
                    expect(b132[2] == 0 && b132[3] == 0,
                           "CE 132 disk +0x02 is padding");
                    expect(m132.avail_loc == NOV_MISN_LOC_SHIP,
                           "CE 132 is offered from a ship (AvailLoc 2)");
                    expect(m132.avail_record == 0,
                           "CE 132 needs no legal record");
                    expect(m132.avail_rating == 10,
                           "CE 132 needs combat rating 10");
                    expect(m132.avail_random == 40,
                           "CE 132 appears 40% of the time");
                    expect(nov_misn_avail_record_ok(m132.avail_record, 0, 0, 0) ==
                               1,
                           "an escort job does not gate on legal record");
                }
                /*
                 * Across the whole scenario AvailLoc must span the Bible's
                 * seven locations and AvailRandom must be a percentage.
                 */
                {
                    size_t ri;
                    int seen_loc[7];
                    int locs = 0;
                    int bad_random = 0;

                    memset(seen_loc, 0, sizeof(seen_loc));
                    for (ri = 0; ri < store.ref_count; ri++) {
                        const nov_res_ref *rr = &store.refs[ri];
                        nov_u32 rl = 0;
                        const nov_u8 *rb;
                        nov_misn mm;

                        if (memcmp(rr->type.bytes, t.bytes, 4) != 0) {
                            continue;
                        }
                        rb = nov_store_data(&store, rr, &rl);
                        if (rb == NULL ||
                            nov_misn_parse(&mm, rr->id, rr->name, rb,
                                           (size_t)rl) != NOV_OK) {
                            continue;
                        }
                        if (mm.avail_loc >= 0 && mm.avail_loc < 7) {
                            seen_loc[mm.avail_loc] = 1;
                        }
                        if (mm.avail_random < 0 || mm.avail_random > 100) {
                            bad_random++;
                        }
                    }
                    for (i = 0; i < 7; i++) {
                        if (seen_loc[i]) {
                            locs++;
                        }
                    }
                    expect(locs == 7,
                           "CE uses all seven AvailLoc values");
                    expect(bad_random == 0,
                           "every CE AvailRandom is a 0..100 percentage");
                }

                n0 = nov_misn_build_offers(
                    offers, 64, &store, 128, NOV_MISN_LOC_COMPUTER,
                    &(nov_misn_avail){.bits = &p0.bits, .pilot = &p0});
                for (i = 0; i < n0; i++) {
                    if (!nov_misn_avail_record_ok(offers[i].def.avail_record,
                                                  p0.legal, 0, 0) ||
                        !nov_misn_avail_rating_ok(offers[i].def.avail_rating,
                                                  p0.combat_rating)) {
                        bad++;
                    }
                    if (offers[i].def.avail_record > 0) {
                        rec_pos_at_0++;
                    }
                }
                expect(bad == 0, "legal0 offers all pass record/rating helpers");
                expect(rec_pos_at_0 == 0,
                       "legal0 board has no positive AvailRecord");

                n5 = nov_misn_build_offers(
                    offers, 64, &store, 128, NOV_MISN_LOC_COMPUTER,
                    &(nov_misn_avail){.bits = &p5.bits, .pilot = &p5});
                for (i = 0; i < n5; i++) {
                    if (offers[i].def.avail_record > 0 &&
                        offers[i].def.avail_record <= 5) {
                        rec_pos_at_5++;
                    }
                }
                expect(n5 >= n0, "higher legal never fewer CE offers");
                /* With legal 5, positive-record jobs may appear (if random). */
                printf("  CE board offers legal0=%d legal5=%d pos_rec@5=%d\n", n0,
                       n5, rec_pos_at_5);
            }
            nov_store_free(&store);
        } else {
            printf("skip: CE data dir not found for misn blob test\n");
        }
    }

    /* Bible misn Flags (disk +0x50) — verified in loader 0043bbb0. */
    {
        nov_misn mf;
        nov_u8 mb[0x60];
        memset(mb, 0, sizeof(mb));
        mb[0x50] = 0x00; mb[0x51] = 0x04; /* Flags 0x0004 can't refuse */
        mb[0x52] = 0x00; mb[0x53] = 0x04; /* Flags2 0x0004 fail if disabled */
        expect(nov_misn_parse(&mf, 200, "T", mb, sizeof(mb)) == NOV_OK,
               "mission with flags parses");
        expect(mf.flags == NOV_MISN_FLAG_CANT_REFUSE,
               "Flags read from disk +0x50");
        expect(mf.flags2 == NOV_MISN_FLAG2_FAIL_IF_DISABLED,
               "Flags2 read from disk +0x52");
        expect(nov_misn_can_refuse(&mf) == 0,
               "Bible 0x0004: the mission cannot be refused");
        mb[0x51] = 0x08; /* takes fuel instead */
        (void)nov_misn_parse(&mf, 200, "T", mb, sizeof(mb));
        expect(nov_misn_can_refuse(&mf) == 1,
               "without 0x0004 the offer can be declined");
        expect((mf.flags & NOV_MISN_FLAG_TAKES_FUEL) != 0u,
               "Bible 0x0008: the job costs 100 fuel on auto-abort");
        /* Briefing text id (Bible dësc 4000-4999). */
        expect(nov_misn_desc_id(128) == 4000,
               "mission 128 briefing is dësc 4000");
        expect(nov_misn_desc_id(200) == 4072,
               "briefing id is 4000 + (id - 128)");
    }

    /*
     * CompGovt / CompReward and the failure penalty (PE MissionFail
     * 00440930): failing a mission costs (CompReward + 1) / 2 from the
     * player's record in every system that government owns.
     */
    {
        nov_u8 mb[0x40];
        nov_misn m;

        memset(mb, 0, sizeof(mb));
        mb[0x2e] = 0x00; mb[0x2f] = 0x85;   /* CompGovt 133, raw */
        mb[0x30] = 0x00; mb[0x31] = 0x19;   /* CompReward 25 */
        expect(nov_misn_parse(&m, 200, "t", mb, sizeof(mb)) == NOV_OK,
               "mission with a competing government parses");
        expect(m.comp_govt == 133,
               "CompGovt is a raw 128-based id at disk +0x2e");
        expect(m.comp_reward == 25, "CompReward at disk +0x30");
        expect(((int)m.comp_reward + 1) / 2 == 13,
               "the failure penalty is half the reward, rounded up");

        /* Below 128 means no competing government at all. */
        mb[0x2e] = 0xff; mb[0x2f] = 0xff;
        (void)nov_misn_parse(&m, 200, "t", mb, sizeof(mb));
        expect(m.comp_govt == -1, "no CompGovt means no legal consequence");
    }

    /*
     * ScanMask (disk +24 → def +0x1a) and the contraband query the
     * police scan (PE 00401800) runs against active missions.
     */
    {
        nov_u8 mb[0x40];
        nov_misn_log mlog;
        nov_misn_active *a;

        memset(mb, 0, sizeof(mb));
        mb[24] = 0x41; mb[25] = 0x00; /* ScanMask 0x4100 */
        nov_misn_log_init(&mlog);
        a = &mlog.active[2];
        a->used = 1;
        expect(nov_misn_parse(&a->def, 200, "t", mb, sizeof(mb)) == NOV_OK,
               "mission with a ScanMask parses");
        expect(a->def.scan_mask == 0x4100u, "ScanMask read from disk +24");
        a->cargo_type = 3;
        a->cargo_picked = 1;
        expect(nov_misn_contraband_slot(&mlog, 0x0100u) == 2,
               "one shared mask bit makes the cargo contraband");
        expect(nov_misn_contraband_slot(&mlog, 0x0200u) == -1,
               "no shared bits, no contraband");
        expect(nov_misn_contraband_slot(&mlog, 0x0000u) == -1,
               "a government that scans for nothing finds nothing");
        a->cargo_dropped = 1;
        expect(nov_misn_contraband_slot(&mlog, 0x0100u) == -1,
               "delivered cargo can no longer be caught");
    }

    /*
     * A mission can only be running once. The offer board retires an
     * accepted offer, but the log is the thing that has to hold the line:
     * mashing Enter on an offer used to stack duplicate copies, each with
     * its own cargo load, its own special ships and its own payout.
     */
    {
        nov_misn_log dlog;
        nov_misn ddef;
        nov_pilot dp;
        nov_calendar dcal;
        nov_ship_class dcls;
        int first;
        int second;

        memset(&dcls, 0, sizeof(dcls));
        dcls.cargo = 50;
        nov_pilot_init(&dp, &dcls, 10000);
        nov_calendar_init(&dcal);
        nov_misn_log_init(&dlog);

        memset(&ddef, 0, sizeof(ddef));
        ddef.id = 512;
        snprintf(ddef.name, sizeof(ddef.name), "Twice Accepted");
        ddef.travel_stel = 200;
        ddef.return_stel = 128;
        ddef.cargo_type = 1;
        ddef.cargo_qty = 4;
        ddef.pay_val = 1000;
        ddef.can_abort = 1;

        first = nov_misn_accept(
            &dlog, &ddef, &dp,
            &(nov_misn_world){
                .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &dcal});
        expect(first >= 0, "the mission is accepted once");
        second = nov_misn_accept(
            &dlog, &ddef, &dp,
            &(nov_misn_world){
                .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &dcal});
        expect(second < 0, "and refused the second time");
        expect(dlog.active_count == 1, "the log holds exactly one copy");
    }

    /* Combat-rating ladder (PE FUN_00469030 / STR# 138). */
    {
        expect(nov_pilot_rating_index(0) == 0, "zero points is No Ability");
        expect(nov_pilot_rating_index(-5) == 0, "and so is anything below");
        expect(nov_pilot_rating_index(1) == 1,
               "one kill is already Little Ability");
        expect(nov_pilot_rating_index(100) == 2, "100 points steps up");
        expect(nov_pilot_rating_index(199) == 2, "199 does not");
        expect(nov_pilot_rating_index(25599) == 9, "25599 is Deadly");
        expect(nov_pilot_rating_index(25600) == 10, "25600 is Frightening");
        expect(nov_pilot_rating_index(1000000) == 10,
               "and the top is open");
    }

    /*
     * Money formatting (PE FUN_00465af0). The million band is the one
     * that shows: a screenshot of the original reads "2.29M" in the HUD
     * and "6.08M cr" in the outfitter, and the hundredths come from an
     * integer divide, so they truncate rather than round.
     */
    {
        char m[24];

        expect(strcmp(nov_fmt_credits(0, m, sizeof(m)), "0") == 0,
               "nothing is nothing");
        expect(strcmp(nov_fmt_credits(999, m, sizeof(m)), "999") == 0,
               "under a thousand is a plain number");
        expect(strcmp(nov_fmt_credits(-250, m, sizeof(m)), "-250") == 0,
               "and so is a debt");
        expect(strcmp(nov_fmt_credits(1000, m, sizeof(m)), "1,000") == 0,
               "a thousand takes the separator");
        expect(strcmp(nov_fmt_credits(25000, m, sizeof(m)), "25,000") == 0,
               "a new pilot's purse reads 25,000");
        expect(strcmp(nov_fmt_credits(123456, m, sizeof(m)), "123,456") == 0,
               "and the remainder keeps its leading zeros");
        expect(strcmp(nov_fmt_credits(100007, m, sizeof(m)), "100,007") == 0,
               "even when there are two of them");
        expect(strcmp(nov_fmt_credits(1000000, m, sizeof(m)), "1.00M") == 0,
               "a million becomes 1.00M");
        expect(strcmp(nov_fmt_credits(2299999, m, sizeof(m)), "2.29M") == 0,
               "2,299,999 truncates to 2.29M rather than rounding up");
        expect(strcmp(nov_fmt_credits(6080000, m, sizeof(m)), "6.08M") == 0,
               "and the outfitter's 6.08M keeps its zero");
    }

    /* Auto-abort (PE FUN_00447d90). */
    {
        nov_misn_log alog;
        nov_pilot apilot;
        nov_calendar acal;
        int fuel;
        nov_misn_active *a;

        nov_misn_log_init(&alog);
        memset(&apilot, 0, sizeof(apilot));
        nov_calendar_init(&acal);

        /* A live auto-abort mission with fuel charge and consolation pay. */
        a = &alog.active[0];
        a->used = 1;
        alog.active_count = 1;
        snprintf(a->def.name, sizeof(a->def.name), "ferry run");
        a->def.flags = NOV_MISN_FLAG_AUTO_ABORT | NOV_MISN_FLAG_TAKES_FUEL;
        a->def.flags2 = NOV_MISN_FLAG2_PAY_ON_ABORT;
        a->def.pay_val = 5000;
        a->cargo_type = -1;
        a->date_post_inc = 3;

        fuel = 150;
        apilot.credits = 100;
        expect(nov_misn_auto_abort_all(&alog, &apilot, NULL, &fuel, &acal) ==
                   1,
               "the flagged mission auto-aborts on jump");
        expect(!alog.active[0].used, "and its slot is cleared");
        expect(fuel == 50, "Flags 0x0008 takes its 100 fuel here, not at accept");
        expect(apilot.credits == 5100,
               "Flags2 0x0002 pays the mission anyway");
        expect(acal.day == 3, "DatePostInc advances the calendar");

        /* The PE's charge is a bare subtraction; nothing floors it. */
        a->used = 1;
        a->date_post_inc = 0;
        fuel = 40;
        (void)nov_misn_auto_abort_all(&alog, &apilot, NULL, &fuel, &acal);
        expect(fuel == -60, "the fuel charge is not floored at zero");

        /* A mission without the flag stays. */
        a->used = 1;
        a->def.flags = 0;
        expect(nov_misn_auto_abort_all(&alog, &apilot, NULL, &fuel, &acal) ==
                   0,
               "an unflagged mission survives the jump");
        expect(alog.active[0].used, "and keeps its slot");
    }

    /*
     * Bible mïsn Require (disk +0x656): the Sigma bulk-delivery chains
     * gate on hull Contribute bits (PE MisnAvail 00441b40 → 0046cd80).
     */
    {
        nov_u8 blob[0x7b2];
        nov_misn m;

        memset(blob, 0, sizeof(blob));
        blob[0x65d] = 0x10; /* Require[1] = 0x10, the Sigma bit */
        blob[0x655] = 0x08; /* Contribute[1] = 8 */
        expect(nov_misn_parse(&m, 400, "fixture", blob, sizeof(blob)) == 0,
               "misn Require fixture parses");
        expect(m.require[0] == 0u && m.require[1] == 0x10u,
               "Require halves parsed");
        expect(m.contribute[0] == 0u && m.contribute[1] == 8u,
               "Contribute halves parsed");
    }

    /*
     * Bible ShipNameID / ShipSubtitle: STR# ids for the special ships'
     * name and subtitle, which the target display prefers over the
     * hull's (PE 0045f530's chain).
     */
    {
        nov_u8 blob[0x7b2];
        nov_misn m;

        memset(blob, 0, sizeof(blob));
        blob[42] = 0x61;
        blob[43] = 0xb7; /* ShipNameID 25015 */
        blob[50] = 0x61;
        blob[51] = 0xb8; /* ShipSubtitle 25016 */
        expect(nov_misn_parse(&m, 400, "fixture", blob, sizeof(blob)) == 0,
               "ship-name fixture parses");
        expect(m.ship_name_id == 25015 && m.ship_subtitle_id == 25016,
               "ShipNameID at +42 and ShipSubtitle at +50");
        /* Below 128 is the Bible's "ignored". */
        blob[42] = 0;
        blob[43] = 0;
        blob[50] = 0xff;
        blob[51] = 0xff;
        expect(nov_misn_parse(&m, 400, "fixture", blob, sizeof(blob)) == 0 &&
                   m.ship_name_id == -1 && m.ship_subtitle_id == -1,
               "0 and -1 both mean the ordinary hull name");
    }

    /*
     * MisnAvail's player-side gates (PE 00441b40). The engine used to
     * ask only about AvailBits, Require, record and rating.
     */
    {
        nov_store store;
        nov_pilot p;
        nov_ship_class hull;
        nov_misn_offer offers[8];
        nov_misn_log lg;
        nov_misn d;
        int before;
        int after;

        nov_store_init(&store);
        memset(&hull, 0, sizeof(hull));
        hull.cargo = 20;
        nov_pilot_init(&p, &hull, 100000);
        p.cargo_cap = 20;
        nov_misn_log_init(&lg);

        /*
         * Flags 0x0008: the mission takes 100 units of fuel when it
         * auto-aborts, and the Bible says it is not offered to a player
         * who has not got them.
         */
        memset(&d, 0, sizeof(d));
        d.id = 800;
        d.flags = NOV_MISN_FLAG_TAKES_FUEL;
        expect(nov_misn_offer_wants_fuel(&d, 99) == 0,
               "a dry tank hides the fuel-taking mission");
        expect(nov_misn_offer_wants_fuel(&d, 100) == 1,
               "a hundred units is enough");
        d.flags = 0;
        expect(nov_misn_offer_wants_fuel(&d, 0) == 1,
               "and an ordinary mission does not care");

        /* Flags2 0x0001: the hold has to be able to take the cargo. */
        memset(&d, 0, sizeof(d));
        d.id = 801;
        d.flags2 = NOV_MISN_FLAG2_NEED_HOLD;
        d.cargo_qty = 15;
        expect(nov_misn_offer_fits_hold(&d, &p) == 1, "an empty hold fits 15 t");
        p.cargo[0] = 10;
        expect(nov_misn_offer_fits_hold(&d, &p) == 0,
               "ten tons aboard leaves no room for fifteen");
        d.flags2 = 0;
        expect(nov_misn_offer_fits_hold(&d, &p) == 1,
               "without the flag the hold is not consulted");
        p.cargo[0] = 0;

        /*
         * PayVal at -50000 and below is a charge: -50500 costs 500
         * credits at accept, and MisnAvail will not offer it to a
         * player who has not got them.
         */
        memset(&d, 0, sizeof(d));
        d.id = 802;
        d.pay_val = -50500;
        d.travel_stel = -1;
        d.return_stel = 128;
        d.can_abort = 1;
        expect(nov_misn_offer_cost(&d) == 500, "-50500 costs five hundred");
        d.pay_val = 1200;
        expect(nov_misn_offer_cost(&d) == 0, "an ordinary payout costs nothing");
        d.pay_val = -50500;

        p.credits = 400;
        expect(nov_misn_offer_affordable(&d, &p) == 0,
               "four hundred credits is not enough");
        p.credits = 500;
        expect(nov_misn_offer_affordable(&d, &p) == 1, "five hundred is");

        before = p.credits;
        (void)nov_misn_accept(&lg, &d, &p,
                              &(nov_misn_world){.store = NULL,
                                                .syst_id = 130,
                                                .spob_id = 128,
                                                .cal = NULL});
        after = p.credits;
        expect(before - after == 500, "and accepting takes them");

        /*
         * A mission already running is not still on offer. Without a
         * store there is nothing to enumerate, so this checks the
         * predicate the offer loop uses.
         */
        expect(nov_misn_is_running(&lg, 802) == 1, "802 is running");
        expect(nov_misn_is_running(&lg, 803) == 0, "803 is not");

        /*
         * A mission is not offered when its destination is the system
         * you are standing in — unless AvailStel pins it to one stellar,
         * in which case it was placed there on purpose.
         */
        {
            nov_i16 map[0x800];
            int k;

            for (k = 0; k < 0x800; k++) {
                map[k] = -1;
            }
            /*
             * The map is indexed by `spöb id - 128`, not by the id, so
             * stellar 200 is slot 72. Reading it raw is exactly the bug
             * this test now guards: it would have answered with whatever
             * sits at stellar 328 instead.
             */
            map[200 - 128] = 42; /* stellar 200 sits in system 42 */
            map[201 - 128] = 43;

            memset(&d, 0, sizeof(d));
            d.id = 805;
            d.avail_stel = -1;
            d.travel_stel = 200;
            d.return_stel = -1;
            expect(nov_misn_offer_dest_elsewhere(&d, map, 43) == 1,
                   "a delivery to the next system over is offered");
            expect(nov_misn_offer_dest_elsewhere(&d, map, 42) == 0,
                   "one to the system you are in is not");
            d.travel_stel = -1;
            d.return_stel = 201;
            expect(nov_misn_offer_dest_elsewhere(&d, map, 43) == 0,
                   "the return leg counts the same way");
            d.avail_stel = 300; /* pinned to one stellar */
            expect(nov_misn_offer_dest_elsewhere(&d, map, 43) == 1,
                   "a mission pinned to a stellar is exempt");
            d.avail_stel = -1;
            expect(nov_misn_offer_dest_elsewhere(&d, NULL, 43) == 1,
                   "and without a map the rule stands down");
        }

        /*
         * Flags 0x2000 / 0x4000 gate on the hull's InherentAI (Bible:
         * 1 and 2 carry cargo, 3 and 4 fight). Ten CE missions refuse a
         * cargo hull; none refuses a warship, but the flag is there.
         */
        memset(&d, 0, sizeof(d));
        d.id = 804;
        d.flags = NOV_MISN_FLAG_NO_CARGO_SHIP;
        expect(nov_misn_offer_ship_ok(&d, 2) == 0, "a freighter is turned away");
        expect(nov_misn_offer_ship_ok(&d, 3) == 1, "a warship is not");
        d.flags = NOV_MISN_FLAG_NO_WARSHIP;
        expect(nov_misn_offer_ship_ok(&d, 4) == 0, "and the other way round");
        expect(nov_misn_offer_ship_ok(&d, 1) == 1, "freighter welcome");
        d.flags = 0;
        expect(nov_misn_offer_ship_ok(&d, 4) == 1 &&
                   nov_misn_offer_ship_ok(&d, 1) == 1,
               "without either flag any hull will do");

        (void)offers;
        nov_store_free(&store);
    }

    /*
     * AcceptButton, RefuseButton and DispWeight live past the six
     * description strings — the last ends at 0x75f — and the offer list
     * is presented highest weight first (PE MisnRebuildAvailable).
     */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type t;
            const nov_res_ref *ref;
            const nov_u8 *blob;
            nov_u32 len = 0;
            nov_misn m;

            (void)nov_type_parse("misn", &t);

            /* Rebel 3 asks in its own words. */
            ref = nov_store_find(&st, &t, 333);
            if (ref != NULL &&
                (blob = nov_store_data(&st, ref, &len)) != NULL &&
                nov_misn_parse(&m, 333, ref->name, blob, (size_t)len) ==
                    NOV_OK) {
                expect(strcmp(m.accept_button, "I'm in") == 0,
                       "CE 333 accepts with \"I'm in\"");
                expect(strcmp(m.refuse_button, "I need more time") == 0,
                       "and refuses with \"I need more time\"");
            }

            /* The tutorial sits at the top of the bar. */
            ref = nov_store_find(&st, &t, 251);
            if (ref != NULL &&
                (blob = nov_store_data(&st, ref, &len)) != NULL &&
                nov_misn_parse(&m, 251, ref->name, blob, (size_t)len) ==
                    NOV_OK) {
                expect(m.disp_weight == 100,
                       "the first tutorial mission weighs 100");
                expect(m.accept_button[0] == '\0',
                       "and takes the STR# 150 labels");
            }

            /* An ordinary job has neither. */
            ref = nov_store_find(&st, &t, 639);
            if (ref != NULL &&
                (blob = nov_store_data(&st, ref, &len)) != NULL &&
                nov_misn_parse(&m, 639, ref->name, blob, (size_t)len) ==
                    NOV_OK) {
                expect(m.disp_weight == 0 && m.refuse_button[0] == '\0',
                       "an ordinary job weighs nothing and asks plainly");
            }
            nov_store_free(&st);
        } else {
            printf("skip: mission button/weight fields (no EV Nova data)\n");
        }
    }

    /*
     * The whole AvailStel table (Bible), and AvailRandom's per-mission
     * roll table. Both were stubs: every band above 2175 was accepted
     * unconditionally, and the roll was a hash of where you landed, so
     * a planet's bar showed the same jobs forever.
     */
    {
        nov_misn d;
        nov_misn_place at;
        nov_i16 links[4];
        nov_misn_rolls rolls;
        int k;

        memset(&at, 0, sizeof(at));
        at.spob_id = 300;
        at.spob_govt = 140;
        links[0] = 42;
        links[1] = 43;
        links[2] = -1;
        links[3] = -1;
        at.links = links;
        at.link_count = 4;

        memset(&d, 0, sizeof(d));
        d.avail_stel = -1;
        expect(nov_misn_avail_stel_ok(&d, &at) == 1, "-1 is any stellar");

        d.avail_stel = 300;
        expect(nov_misn_avail_stel_ok(&d, &at) == 1, "this stellar, and it is");
        d.avail_stel = 301;
        expect(nov_misn_avail_stel_ok(&d, &at) == 0, "this stellar, and it is not");

        /* 5000-7047: adjacent to a named system. */
        d.avail_stel = 5000 + 43;
        expect(nov_misn_avail_stel_ok(&d, &at) == 1,
               "next door to system 43, which we link to");
        d.avail_stel = 5000 + 99;
        expect(nov_misn_avail_stel_ok(&d, &at) == 0,
               "and not next door to system 99");

        /*
         * 9999-10255: a named government's stellar — named by INDEX, not
         * by gövt id. Index 0 is the first government resource, id 128,
         * so this stellar's government of 140 is index 12 and the band
         * value that names it is 10012. Comparing the raw index against
         * the id is the bug this pins: it made all 340 of CE's
         * government-banded missions unofferable, 126 of them on 10000
         * alone, which is the Federation.
         */
        d.avail_stel = 10000 + (140 - 128);
        expect(nov_misn_avail_stel_ok(&d, &at) == 1, "govt 140's own stellar");
        d.avail_stel = 10000 + (141 - 128);
        expect(nov_misn_avail_stel_ok(&d, &at) == 0, "but not 141's");
        d.avail_stel = 10000 + 140;
        expect(nov_misn_avail_stel_ok(&d, &at) == 0,
               "and the raw id names a different government entirely");
        d.avail_stel = 9999;
        expect(nov_misn_avail_stel_ok(&d, &at) == 0,
               "one below the base is the independent slot");

        /* 20000-20255: anybody but that government. */
        d.avail_stel = 20000 + (140 - 128);
        expect(nov_misn_avail_stel_ok(&d, &at) == 0, "anybody but 140, here");
        d.avail_stel = 20000 + (141 - 128);
        expect(nov_misn_avail_stel_ok(&d, &at) == 1, "anybody but 141, here");

        /* Without a place the bands fall open, as the fixtures expect. */
        d.avail_stel = 10000 + (141 - 128);
        expect(nov_misn_avail_stel_ok(&d, NULL) == 1,
               "no place, no government test");

        /*
         * AvailRandom: a roll at or below the percentage is offered.
         * 100 never rolls at all.
         */
        memset(&d, 0, sizeof(d));
        d.id = 900;
        d.avail_random = 100;
        for (k = 0; k < NOV_MISN_ROLL_MAX; k++) {
            rolls.pct[k] = 100;
        }
        expect(nov_misn_roll_ok(&d, &rolls) == 1, "100% is always offered");
        d.avail_random = 25;
        expect(nov_misn_roll_ok(&d, &rolls) == 0, "a roll of 100 misses 25%");
        rolls.pct[900] = 25;
        expect(nov_misn_roll_ok(&d, &rolls) == 1, "a roll of exactly 25 hits");
        rolls.pct[900] = 26;
        expect(nov_misn_roll_ok(&d, &rolls) == 0, "and 26 misses");
        expect(nov_misn_roll_ok(&d, NULL) == 1,
               "without a table nothing is rolled away");

        /* Re-rolling puts every entry back in 1..100. */
        nov_misn_reroll_availability(&rolls);
        {
            int bad = 0;

            for (k = 0; k < NOV_MISN_ROLL_MAX; k++) {
                if (rolls.pct[k] < 1 || rolls.pct[k] > 100) {
                    bad++;
                }
            }
            expect(bad == 0, "a re-roll lands every mission in 1..100");
        }
    }

    /*
     * AvailShipType (disk 0x5a). 86 CE missions use it: the whole
     * Vell-os storyline wants a Dart, Arrow or Javelin, and four pirate
     * jobs want an Unrelenting. We offered all of them to anybody.
     */
    {
        nov_misn d;
        nov_ship_class hull;

        memset(&hull, 0, sizeof(hull));
        hull.id = 383; /* Vell-os Javelin */
        hull.inherent_govt = 12;
        hull.inherent_combat_govt = -1;

        memset(&d, 0, sizeof(d));
        d.avail_ship_type = 383;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 1, "the Javelin it asked for");
        d.avail_ship_type = 382;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 0, "an Arrow is not a Javelin");

        /* CE writes 127 rather than 0 or -1 for "any hull". */
        d.avail_ship_type = 127;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 1, "127 is CE's \"ignored\"");
        d.avail_ship_type = -1;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 1, "and so is -1");

        d.avail_ship_type = 1383; /* anything but a Javelin */
        expect(nov_misn_avail_ship_ok(&d, &hull) == 0, "excluded by hull id");
        d.avail_ship_type = 1382;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 1, "excluded, but not this one");

        d.avail_ship_type = 2128 + 12; /* a hull of govt 12 */
        expect(nov_misn_avail_ship_ok(&d, &hull) == 1, "the right inherent govt");
        d.avail_ship_type = 2128 + 13;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 0, "the wrong one");
        d.avail_ship_type = 3128 + 13; /* any govt but 13 */
        expect(nov_misn_avail_ship_ok(&d, &hull) == 1, "anybody but govt 13");
        d.avail_ship_type = 3128 + 12;
        expect(nov_misn_avail_ship_ok(&d, &hull) == 0, "anybody but govt 12");

        d.avail_ship_type = 383;
        expect(nov_misn_avail_ship_ok(&d, NULL) == 1,
               "and with no hull to look at, nothing is refused");
    }

    /* The CE data itself: the Vell-os chain wants Vell-os hulls. */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type t;
            int id;
            int gated = 0;
            int odd = 0;

            (void)nov_type_parse("misn", &t);
            for (id = 128; id < 1128; id++) {
                const nov_res_ref *r = nov_store_find(&st, &t, (nov_i16)id);
                const nov_u8 *b;
                nov_u32 bl = 0;
                nov_misn m;

                if (r == NULL) {
                    continue;
                }
                b = nov_store_data(&st, r, &bl);
                if (b == NULL || nov_misn_parse(&m, (nov_i16)id, r->name, b,
                                                (size_t)bl) != NOV_OK) {
                    continue;
                }
                if (m.avail_ship_type >= 128 && m.avail_ship_type <= 896) {
                    gated++;
                    if (m.avail_ship_type != 374 && m.avail_ship_type != 381 &&
                        m.avail_ship_type != 382 && m.avail_ship_type != 383) {
                        odd++;
                    }
                }
            }
            expect(gated == 86, "86 CE missions demand a particular hull");
            expect(odd == 0,
                   "and every one wants an Unrelenting or a Vell-os hull");
            nov_store_free(&st);
        } else {
            printf("skip: AvailShipType sweep (no EV Nova data)\n");
        }
    }

    /*
     * A mission the Bible marks non-refusable (Flags 0x0004) cannot be
     * refused by any route. nov_misn_refuse says so rather than quietly
     * running OnRefuse, so every UI path has something to branch on.
     */
    {
        nov_misn_log rl;
        nov_pilot rp;
        nov_ship_class rh;
        nov_misn rd;

        memset(&rh, 0, sizeof(rh));
        nov_pilot_init(&rp, &rh, 0);
        nov_misn_log_init(&rl);

        memset(&rd, 0, sizeof(rd));
        snprintf(rd.name, sizeof(rd.name), "You Will Do This");
        rd.id = 395;
        rd.ship_goal = -1;
        rd.travel_stel = -1;
        rd.return_stel = 128;
        snprintf(rd.on_refuse, sizeof(rd.on_refuse), "b790");

        rd.flags = NOV_MISN_FLAG_CANT_REFUSE;
        expect(nov_misn_can_refuse(&rd) == 0, "the flag says no");
        expect(nov_misn_refuse(&rl, &rd, &rp, NULL) == 0,
               "and refusing it does not take");
        expect(nov_bits_test(&rp.bits, 790) == 0,
               "OnRefuse did not run either");

        rd.flags = 0;
        expect(nov_misn_can_refuse(&rd) == 1, "without the flag it is optional");
        expect(nov_misn_refuse(&rl, &rd, &rp, NULL) == 1, "and refusing takes");
        expect(nov_bits_test(&rp.bits, 790) == 1, "with OnRefuse run");
    }

    /*
     * A mission whose destination cannot be placed is not offered at
     * all (PE FUN_00441b40's probe after the ten flags). Two synthetic
     * missions in a store with no spöb resources: -2 asks for a random
     * landable stellar and finds none, -1 promises nothing.
     */
    {
        /* misn blob: avail_stel@0, avail_loc@4, random@10, travel@12,
         * return@14 — 36 bytes is the parser's minimum. */
        static nov_u8 blobs[2][36];
        static nov_u32 offs[3] = {0, 0, 36};
        static nov_u32 lens[3] = {0, 36, 36};
        static nov_store st;
        static struct nov_store_file sf;
        static nov_res_ref refs[2];
        nov_misn_offer offers[8];
        nov_type t;
        int i2;
        int n;

        memset(blobs, 0, sizeof(blobs));
        for (i2 = 0; i2 < 2; i2++) {
            blobs[i2][0] = 0xff; blobs[i2][1] = 0xff;   /* AvailStel -1 */
            blobs[i2][4] = 0; blobs[i2][5] = 1;         /* AvailLoc bar */
            blobs[i2][10] = 0; blobs[i2][11] = 100;     /* AvailRandom */
            blobs[i2][14] = 0xff; blobs[i2][15] = 0xff; /* ReturnStel -1 */
        }
        blobs[0][12] = 0xff; blobs[0][13] = 0xfe;       /* TravelStel -2 */
        blobs[1][12] = 0xff; blobs[1][13] = 0xff;       /* TravelStel -1 */

        sf.data = (nov_u8 *)blobs;
        sf.size = sizeof(blobs);
        sf.offsets = offs;
        sf.lengths = lens;
        sf.max_index = 2;
        st.files = &sf;
        st.file_count = 1;
        (void)nov_type_parse("misn", &t);
        for (i2 = 0; i2 < 2; i2++) {
            refs[i2].type = t;
            refs[i2].id = (nov_i16)(900 + i2);
            refs[i2].source = 0;
            refs[i2].rez_index = (nov_u32)(i2 + 1);
            refs[i2].length = 36;
        }
        st.refs = refs;
        st.ref_count = 2;

        n = nov_misn_build_offers(offers, 8, &st, 128, NOV_MISN_LOC_BAR,
                                  NULL);
        expect(n == 1 && offers[0].def.id == 901,
               "an unplaceable -2 destination kills the offer");

        /* The re-check path drops a stale unplaced entry the same way. */
        {
            nov_misn_pool pool;

            memset(&pool, 0, sizeof(pool));
            pool.count = 2;
            pool.entry[0].def.id = 600;
            pool.entry[0].def.avail_loc = NOV_MISN_LOC_BAR;
            pool.entry[0].def.travel_stel = 50; /* 1..127: never resolves */
            pool.entry[0].travel_spob = -1;
            pool.entry[0].return_spob = -1;
            pool.entry[1].def.id = 601;
            pool.entry[1].def.avail_loc = NOV_MISN_LOC_BAR;
            pool.entry[1].def.travel_stel = -1;
            pool.entry[1].travel_spob = -1;
            pool.entry[1].return_spob = -1;
            expect(nov_misn_offer_next(&pool, NULL, NOV_MISN_LOC_BAR,
                                       NULL) == 1,
                   "the offer scan skips an unplaced destination");
        }
    }

    /*
     * The DispWeight sort is STABLE: the PE emits every entry at the
     * current weight tier in list order before lowering the threshold,
     * so ties keep resource order. Weights [2,3,2,4] must come out as
     * 4, 3, then the two 2s in resource order.
     */
    {
        static nov_u8 wblobs[4][0x7a2];
        static nov_u32 woffs[5];
        static nov_u32 wlens[5];
        static nov_store wst;
        static struct nov_store_file wsf;
        static nov_res_ref wrefs[4];
        static const nov_u8 weights[4] = {2, 3, 2, 4};
        nov_misn_offer offers[8];
        nov_type t;
        int i2;
        int n;

        memset(wblobs, 0, sizeof(wblobs));
        for (i2 = 0; i2 < 4; i2++) {
            wblobs[i2][0] = 0xff; wblobs[i2][1] = 0xff;   /* AvailStel -1 */
            wblobs[i2][4] = 0; wblobs[i2][5] = 1;         /* AvailLoc bar */
            wblobs[i2][10] = 0; wblobs[i2][11] = 100;     /* AvailRandom */
            wblobs[i2][12] = 0xff; wblobs[i2][13] = 0xff; /* TravelStel -1 */
            wblobs[i2][14] = 0xff; wblobs[i2][15] = 0xff; /* ReturnStel -1 */
            wblobs[i2][0x7a1] = weights[i2];              /* DispWeight */
        }
        wsf.data = (nov_u8 *)wblobs;
        wsf.size = sizeof(wblobs);
        wsf.offsets = woffs;
        wsf.lengths = wlens;
        wsf.max_index = 4;
        wst.files = &wsf;
        wst.file_count = 1;
        (void)nov_type_parse("misn", &t);
        for (i2 = 0; i2 < 4; i2++) {
            woffs[i2 + 1] = (nov_u32)(i2 * 0x7a2);
            wlens[i2 + 1] = 0x7a2;
            wrefs[i2].type = t;
            wrefs[i2].id = (nov_i16)(910 + i2);
            wrefs[i2].source = 0;
            wrefs[i2].rez_index = (nov_u32)(i2 + 1);
            wrefs[i2].length = 0x7a2;
        }
        wst.refs = wrefs;
        wst.ref_count = 4;

        n = nov_misn_build_offers(offers, 8, &wst, 128, NOV_MISN_LOC_BAR,
                                  NULL);
        expect(n == 4 && offers[0].def.id == 913 && offers[1].def.id == 911 &&
                   offers[2].def.id == 910 && offers[3].def.id == 912,
               "equal weights keep resource order under the sort");
    }

    /*
     * The PayVal resolver (PE FUN_00440750) and the auto-abort charges.
     */
    {
        nov_pilot ap;
        nov_ship_class ah;

        memset(&ah, 0, sizeof(ah));
        nov_pilot_init(&ap, &ah, 1000);

        nov_misn_award_pay(500, &ap, NULL);
        expect(ap.credits == 1500, "a positive PayVal pays credits");
        nov_misn_award_pay(-9000, &ap, NULL);
        expect(ap.credits == 1500, "an unhandled negative pays nothing");
        /* -40025: lose 25% of your credits, truncated. */
        ap.credits = 1002;
        nov_misn_award_pay(-40025, &ap, NULL);
        expect(ap.credits == 751,
               "-40025 takes a quarter of the player's credits");

        /* -1xxxx raises negative records of that government to zero. */
        {
            static nov_legal_map lm;
            static nov_legal lg2;
            nov_misn_world w2;

            memset(&lm, 0, sizeof(lm));
            lm.syst[5].govt = 130;
            lm.syst[6].govt = 131;
            lm.count = 7;
            memset(&lg2, 0, sizeof(lg2));
            nov_legal_set(&lg2, 5, -40);
            nov_legal_set(&lg2, 6, -40);
            nov_misn_world_init(&w2, NULL, 0, 128, NULL);
            w2.legal = &lg2;
            w2.legal_map = &lm;

            nov_misn_award_pay(-10130, &ap, &w2);
            expect(nov_legal_get(&lg2, 5) == 0,
                   "-(10000+G) cleans the record in G's systems");
            expect(nov_legal_get(&lg2, 6) == -40,
                   "and leaves other governments' systems alone");
        }

        /* Auto-abort: the fuel charge has no floor. */
        {
            nov_misn_log al;
            nov_misn ad;
            int slot2;
            int fuel = 40;

            nov_misn_log_init(&al);
            memset(&ad, 0, sizeof(ad));
            snprintf(ad.name, sizeof(ad.name), "Fuel Sink");
            ad.id = 700;
            ad.travel_stel = -1;
            ad.return_stel = 128;
            ad.flags = NOV_MISN_FLAG_TAKES_FUEL;
            ad.can_abort = 1;
            slot2 = nov_misn_accept(&al, &ad, &ap,
                                    &(nov_misn_world){.store = NULL,
                                                      .syst_id = 130,
                                                      .spob_id = 128,
                                                      .cal = NULL});
            expect(slot2 >= 0, "the fuel-charging mission accepts");
            (void)nov_misn_auto_abort(&al, slot2, &ap, NULL, &fuel, NULL);
            expect(fuel == -60,
                   "the 100-unit fuel charge is not floored at zero");
        }
    }

    /*
     * An offer's destination is decided when the list is built, not
     * when it is accepted (PE FUN_0043d240 fills the offer slot and the
     * accept path reads it back). Otherwise the briefing names one
     * planet and the mission sends you to another.
     */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_misn_offer offers[NOV_MISN_OFFER_MAX];
            nov_misn_log lg;
            nov_pilot p;
            nov_ship_class h;
            int n;
            int i2;
            int banded = 0;

            memset(&h, 0, sizeof(h));
            h.cargo = 200;
            nov_pilot_init(&p, &h, 1000000);
            p.cargo_cap = 200;
            nov_misn_log_init(&lg);

            n = nov_misn_build_offers(
                offers, NOV_MISN_OFFER_MAX, &st, 128, NOV_MISN_LOC_BAR,
                &(nov_misn_avail){.bits = &p.bits,
                                  .pilot = &p,
                                  .spob_govt = spob_govt_of(&st, 128)});
            expect(n > 0, "the bar has something on offer");

            for (i2 = 0; i2 < n; i2++) {
                /*
                 * Every resolved destination is a real stellar id or
                 * "none" — never a band code left to be interpreted
                 * later.
                 */
                expect(offers[i2].travel_spob == -1 ||
                           (offers[i2].travel_spob >= 128 &&
                            offers[i2].travel_spob <= 2175),
                       "a resolved travel destination is a real stellar");
                expect(offers[i2].return_spob == -1 ||
                           (offers[i2].return_spob >= 128 &&
                            offers[i2].return_spob <= 2175),
                       "and so is the return");
                if (offers[i2].def.travel_stel < 128 ||
                    offers[i2].def.travel_stel > 2175) {
                    banded++;
                }
            }
            printf("  %d offer(s), %d with a banded TravelStel\n", n, banded);

            /* Accepting takes the offer's answer, not a fresh roll. */
            {
                int oslot = nov_misn_accept_offer(
                    &lg, &offers[0], &p,
                    &(nov_misn_world){.store = &st,
                                      .syst_id = 130,
                                      .spob_id = 128,
                                      .cal = NULL});

                expect(oslot >= 0, "the first offer accepts");
                if (oslot >= 0) {
                    expect(lg.active[oslot].travel_spob ==
                                   offers[0].travel_spob &&
                               lg.active[oslot].return_spob ==
                                   offers[0].return_spob,
                           "and goes where the briefing said it would");
                    expect(lg.active[oslot].cargo_qty == offers[0].cargo_qty,
                           "with the cargo the briefing quoted");
                }
            }
            nov_store_free(&st);
        } else {
            printf("skip: offer resolution against CE data\n");
        }
    }

    /*
     * One list, read by every surface. The PE builds it once on landing
     * (TryLandOrDock) and again when a mission changes state, and each
     * port screen filters it by its own AvailLoc — it does not sweep the
     * resources again per screen.
     */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            static nov_misn_pool pool;
            nov_misn_offer bar[NOV_MISN_OFFER_MAX];
            nov_misn_offer comp[NOV_MISN_OFFER_MAX];
            nov_misn_offer direct[NOV_MISN_OFFER_MAX];
            nov_misn_log lg;
            nov_pilot p;
            nov_ship_class h;
            nov_misn_avail who;
            int nb;
            int nc;
            int nd;
            int i2;

            memset(&h, 0, sizeof(h));
            h.cargo = 200;
            nov_pilot_init(&p, &h, 1000000);
            p.cargo_cap = 200;
            nov_misn_log_init(&lg);
            memset(&who, 0, sizeof(who));
            who.bits = &p.bits;
            who.pilot = &p;
            who.log = &lg;

            nov_misn_pool_init(&pool);
            expect(pool.count == 0 && pool.spob_id == -1,
                   "a fresh list holds nothing");

            nov_misn_pool_rebuild(&pool, &st, 128, &who);
            expect(pool.count > 0, "landing fills it");
            expect(pool.spob_id == 128, "and it remembers where");

            /* Every surface's slice comes out of the one list. */
            nb = nov_misn_pool_select(&pool, NOV_MISN_LOC_BAR, bar,
                                      NOV_MISN_OFFER_MAX);
            nc = nov_misn_pool_select(&pool, NOV_MISN_LOC_COMPUTER, comp,
                                      NOV_MISN_OFFER_MAX);
            expect(nb + nc <= pool.count,
                   "the slices are parts of the whole, not new sweeps");
            for (i2 = 0; i2 < nb; i2++) {
                expect(bar[i2].def.avail_loc == NOV_MISN_LOC_BAR,
                       "the bar's slice is all bar missions");
            }

            /*
             * And a slice equals what a direct per-surface build would
             * have produced — same gates, same order, same resolution.
             */
            nd = nov_misn_build_offers(direct, NOV_MISN_OFFER_MAX, &st, 128,
                                       NOV_MISN_LOC_BAR, &who);
            expect(nd == nb, "a direct build agrees on the count");
            for (i2 = 0; i2 < nd && i2 < nb; i2++) {
                expect(direct[i2].def.id == bar[i2].def.id,
                       "and on the order");
                expect(direct[i2].travel_spob == bar[i2].travel_spob,
                       "and on where each one sends you");
            }

            /*
             * Accepting one and rebuilding drops it: MisnAvail refuses a
             * mission that is already running.
             */
            if (nb > 0) {
                nov_i16 taken = bar[0].def.id;
                int still = 0;

                (void)nov_misn_accept_offer(
                    &lg, &bar[0], &p,
                    &(nov_misn_world){.store = &st,
                                      .syst_id = 130,
                                      .spob_id = 128,
                                      .cal = NULL});
                nov_misn_pool_rebuild(&pool, &st, 128, &who);
                for (i2 = 0; i2 < pool.count; i2++) {
                    if (pool.entry[i2].def.id == taken) {
                        still = 1;
                    }
                }
                expect(still == 0,
                       "a rebuild drops the mission you just took");
            }
            nov_store_free(&st);
        } else {
            printf("skip: one-list rebuild against CE data\n");
        }
    }

    /*
     * Bar missions are offered one at a time, and a refusal sticks.
     * The PE walks its list for the first eligible entry at this
     * location that has not already been turned down here, offers that
     * one, and marks it on refusal (FUN_00448670).
     */
    {
        static nov_misn_pool pool;
        nov_misn_offer_state st;
        int a;
        int b;

        memset(&pool, 0, sizeof(pool));
        pool.count = 3;
        pool.entry[0].def.id = 300;
        pool.entry[0].def.avail_loc = NOV_MISN_LOC_BAR;
        pool.entry[1].def.id = 301;
        pool.entry[1].def.avail_loc = NOV_MISN_LOC_COMPUTER;
        pool.entry[2].def.id = 302;
        pool.entry[2].def.avail_loc = NOV_MISN_LOC_BAR;

        nov_misn_offer_state_init(&st);
        nov_misn_offer_enter(&st, NOV_MISN_LOC_BAR);

        a = nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_BAR, NULL);
        expect(a == 0, "the first bar job comes first");
        expect(nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_COMPUTER, NULL) == 1,
               "and the computer gets its own");

        /* Turn the first one down: the next approach brings the other. */
        nov_misn_offer_mark_refused(&st, 300);
        b = nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_BAR, NULL);
        expect(b == 2, "a refused job is not offered again here");
        nov_misn_offer_mark_refused(&st, 302);
        expect(nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_BAR, NULL) == -1,
               "and when both are refused nobody comes over");

        /* Walking somewhere else forgets it... */
        nov_misn_offer_enter(&st, NOV_MISN_LOC_OUTFIT);
        nov_misn_offer_enter(&st, NOV_MISN_LOC_BAR);
        expect(nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_BAR, NULL) == 0,
               "leaving and coming back offers it again");

        /*
         * ...but arriving at the spaceport does not clear it. The PE
         * skips the clear when the new location is AvailLoc 3, so a job
         * turned down in the bar is still turned down when the main
         * port screen comes to offer it.
         */
        pool.entry[0].def.avail_loc = NOV_MISN_LOC_SPACEPORT;
        nov_misn_offer_mark_refused(&st, 300);
        nov_misn_offer_enter(&st, NOV_MISN_LOC_SPACEPORT);
        expect(nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_SPACEPORT, NULL) == -1,
               "the spaceport remembers what the bar was told");
        pool.entry[0].def.avail_loc = NOV_MISN_LOC_BAR;

        /*
         * And the gate is re-asked at offer time, not only when the
         * list was built. A mission whose AvailBits went false while
         * you stood in the bar is not offered; one whose bit was set by
         * the job you just took is.
         */
        {
            nov_bits ob;
            nov_misn_avail who;

            nov_bits_clear_all(&ob);
            memset(&who, 0, sizeof(who));
            who.bits = &ob;
            nov_misn_offer_state_init(&st);
            nov_misn_offer_enter(&st, NOV_MISN_LOC_BAR);
            snprintf(pool.entry[0].def.avail_bits,
                     sizeof(pool.entry[0].def.avail_bits), "b900");

            expect(nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_BAR, &who) == 2,
                   "a job whose bit is clear is passed over");
            nov_bits_set(&ob, 900);
            expect(nov_misn_offer_next(&pool, &st, NOV_MISN_LOC_BAR, &who) == 0,
                   "and offered the moment the bit is set");
            pool.entry[0].def.avail_bits[0] = '\0';
        }

        /* Accepting takes it out of the list for good. */
        nov_misn_pool_remove(&pool, 300);
        expect(pool.count == 2 && pool.entry[0].def.id == 301,
               "an accepted job leaves the list");
        nov_misn_pool_remove(&pool, 999);
        expect(pool.count == 2, "and removing one that is not there is safe");
    }

    /*
     * A hailed ship's mission goes through MisnAvail before the përs
     * says a word, in the PE's ship-offer mode. Three of its tests
     * change out there.
     */
    {
        nov_misn d;
        nov_bits sb;
        nov_pilot sp;
        nov_ship_class sh;
        nov_misn_log sl;
        nov_misn_avail who;

        nov_bits_clear_all(&sb);
        memset(&sh, 0, sizeof(sh));
        sh.cargo = 10;
        nov_pilot_init(&sp, &sh, 100000);
        sp.cargo_cap = 10;
        nov_misn_log_init(&sl);
        memset(&who, 0, sizeof(who));
        who.bits = &sb;
        who.pilot = &sp;
        who.log = &sl;

        memset(&d, 0, sizeof(d));
        d.id = 400;
        d.avail_loc = NOV_MISN_LOC_SHIP;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 1,
               "a plain ship-offered mission passes");

        /* Only AvailLoc 2 is reachable from a hail. */
        d.avail_loc = NOV_MISN_LOC_BAR;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 0,
               "a bar mission is not offered by a ship");
        d.avail_loc = NOV_MISN_LOC_SHIP;

        /* AvailStel does not apply in space. */
        d.avail_stel = 999; /* nowhere near this stellar */
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 1,
               "AvailStel is ignored out here");
        d.avail_stel = 0;

        /*
         * The dominate sentinels get no ship-mode arm in the PE's
         * ladder: they fall through to the numeric test and demand a
         * legal record of -32000 or worse — effectively never. A përs
         * gated on domination must not offer itself to a player who
         * dominates nothing.
         */
        d.avail_record = (nov_i16)-32000;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 0,
               "the dominate sentinel fails out here");
        d.avail_record = (nov_i16)-32001;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 0,
               "both of them");
        sp.legal = -32001;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 1,
               "unless the record really is that low");
        sp.legal = 0;
        d.avail_record = 0;

        /* But the bits do. */
        snprintf(d.avail_bits, sizeof(d.avail_bits), "b901");
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 0,
               "AvailBits still gates it");
        nov_bits_set(&sb, 901);
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 1, "and opens it");
        d.avail_bits[0] = '\0';

        /*
         * And the hold is checked whether or not the mission asked —
         * out of ship mode that needs Flags2 0x0001.
         */
        d.cargo_qty = 20;
        d.flags2 = 0;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 0,
               "twenty tons will not fit in ten");
        d.cargo_qty = 5;
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 1, "five will");

        /* A mission already running is not offered again. */
        d.travel_stel = -1;
        d.return_stel = 128;
        d.can_abort = 1;
        (void)nov_misn_accept(&sl, &d, &sp,
                              &(nov_misn_world){.store = NULL,
                                                .syst_id = 130,
                                                .spob_id = 128,
                                                .cal = NULL});
        expect(nov_misn_offer_from_ship_ok(&d, &who) == 0,
               "and the përs does not hand you the job twice");
    }

    /*
     * AvailRandom below 1 means never, not always. MisnAvail returns on
     * its second line for it, and the roll arm agrees: the roll is
     * 1..100 and the test is `roll <= AvailRandom`.
     */
    {
        nov_misn d;
        nov_misn_rolls r;
        int k;

        for (k = 0; k < NOV_MISN_ROLL_MAX; k++) {
            r.pct[k] = 1; /* the friendliest roll there is */
        }
        memset(&d, 0, sizeof(d));
        d.id = 500;
        d.avail_random = 0;
        expect(nov_misn_roll_ok(&d, &r) == 0,
               "AvailRandom 0 is never offered, even on a roll of 1");
        d.avail_random = -1;
        expect(nov_misn_roll_ok(&d, &r) == 0, "and neither is a negative one");
        d.avail_random = 1;
        expect(nov_misn_roll_ok(&d, &r) == 1, "one percent can still come up");
        d.avail_random = 100;
        expect(nov_misn_roll_ok(&d, &r) == 1, "and a hundred always does");
    }

    /* The CE missions that rely on it. */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type t;
            int id;
            int silent = 0;
            int named_silent = 0;

            (void)nov_type_parse("misn", &t);
            for (id = 128; id < 1128; id++) {
                const nov_res_ref *ref = nov_store_find(&st, &t, (nov_i16)id);
                const nov_u8 *b;
                nov_u32 bl = 0;
                nov_misn m;

                if (ref == NULL) {
                    continue;
                }
                b = nov_store_data(&st, ref, &bl);
                if (b == NULL || nov_misn_parse(&m, (nov_i16)id, ref->name, b,
                                                (size_t)bl) != NOV_OK) {
                    continue;
                }
                if (m.avail_random < 1) {
                    silent++;
                    if (strstr(m.name, "Silent") != NULL) {
                        named_silent++;
                    }
                }
            }
            expect(silent == 96, "96 CE missions are never offered");
            expect(named_silent > 20,
                   "and enough of them say 'Silent' to prove what they are");

            /*
             * And the resource name is trimmed of its comment, which is
             * what the player actually reads.
             */
            {
                const nov_res_ref *ref = nov_store_find(&st, &t, 832);

                if (ref != NULL) {
                    expect(strcmp(ref->name, "Recover Stolen Art") == 0,
                           "a mission's name loses its designer comment");
                }
            }
            nov_store_free(&st);
        } else {
            printf("skip: AvailRandom sweep (no EV Nova data)\n");
        }
    }

    /* The trimmer itself, on the shapes the PE's walk distinguishes. */
    {
        char n1[64];

        snprintf(n1, sizeof(n1), "Recover Stolen Art;Special Klavs 03b");
        nov_store_trim_name(n1);
        expect(strcmp(n1, "Recover Stolen Art") == 0, "the usual shape");

        snprintf(n1, sizeof(n1), "Take Polaris Home;Rebel I22 LAST");
        nov_store_trim_name(n1);
        expect(strcmp(n1, "Take Polaris Home") == 0, "and another");

        snprintf(n1, sizeof(n1), "Refuel Trader");
        nov_store_trim_name(n1);
        expect(strcmp(n1, "Refuel Trader") == 0, "a name with no comment");

        snprintf(n1, sizeof(n1), "Something ; spaced out");
        nov_store_trim_name(n1);
        expect(strcmp(n1, "Something") == 0, "trailing space goes with it");

        snprintf(n1, sizeof(n1), "Trailing;");
        nov_store_trim_name(n1);
        expect(strcmp(n1, "Trailing") == 0, "a bare trailing semicolon");

        n1[0] = 0;
        nov_store_trim_name(n1);
        expect(n1[0] == '\0', "an empty name survives");
        nov_store_trim_name(NULL);
    }

    /*
     * A brand-new pilot must have somewhere to go. CE's tutorial is
     * mission 251 "Head to Sol" — the old space captain the manual
     * promises will approach you when you land — and it sits in the main
     * spaceport dialog (AvailLoc 3), not the bar and not the mission
     * computer. It is gated only on `!(b9200 | b9215)`, which a fresh
     * pilot satisfies, and its AvailRandom is 100, so no roll can take
     * it away. If a new game ever offers nothing anywhere, this is the
     * test that should have caught it.
     */
    {
        static nov_store st;

        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            static nov_misn_pool pool;
            static nov_misn_rolls rolls;
            static nov_misn_offer_state os;
            nov_galaxy *gal = (nov_galaxy *)calloc(1, sizeof *gal);
            nov_misn_log lg;
            nov_pilot p;
            nov_ship_class h;
            nov_misn_avail who;
            int found_tut = 0;
            int bar_jobs = 0;
            int guard;

            memset(&h, 0, sizeof h);
            if (gal != NULL && nov_galaxy_load(gal, &st) == NOV_OK) {
                nov_type ts;
                const nov_res_ref *ref;
                const nov_u8 *blob;
                nov_u32 blen = 0;

                /* The chär's starting hull: shïp 128, the Shuttle. */
                if (nov_type_parse("ship", &ts) == NOV_OK &&
                    (ref = nov_store_find(&st, &ts, 128)) != NULL &&
                    (blob = nov_store_data(&st, ref, &blen)) != NULL) {
                    (void)nov_ship_parse(&h, 128, ref->name, blob,
                                         (size_t)blen);
                }
                nov_pilot_init(&p, &h, 25000);
                p.cargo_cap = h.cargo;
                nov_misn_log_init(&lg);
                nov_misn_reroll_availability(&rolls);
                memset(&who, 0, sizeof who);
                who.bits = &p.bits;
                who.pilot = &p;
                who.log = &lg;
                who.fuel = h.fuel;
                who.hull = &h;
                who.hull_ai = h.inherent_ai;
                who.spob_syst = gal->spob_syst;
                who.syst_id = 128; /* Kania, the chär's System1 */
                who.rolls = &rolls;

                /* Kania's landable stellar: Port Kane. */
                who.spob_govt = spob_govt_of(&st, 137);
                nov_misn_pool_rebuild(&pool, &st, 137, &who);
                expect(pool.count > 0,
                       "a fresh pilot's first landing has a mission list");

                /*
                 * And the list is reachable: the spaceport hands them
                 * over one at a time, exactly as the bar does.
                 */
                nov_misn_offer_enter(&os, NOV_MISN_LOC_SPACEPORT);
                for (guard = 0; guard < 40; guard++) {
                    int idx = nov_misn_offer_next(
                        &pool, &os, NOV_MISN_LOC_SPACEPORT, &who);
                    if (idx < 0) {
                        break;
                    }
                    if (pool.entry[idx].def.id == 251) {
                        found_tut = 1;
                    }
                    nov_misn_offer_mark_refused(&os, pool.entry[idx].def.id);
                }
                expect(found_tut,
                       "the spaceport offers the tutorial, mission 251");

                /*
                 * The bar is not asserted on, and that is the point:
                 * Kania's bar holds four missions, at AvailRandom 30, 25,
                 * 25 and 5. A new pilot walking into it will often find
                 * nobody with anything to say, and that is CE's own data
                 * talking, not a fault. The spaceport is where the game
                 * guarantees you a start.
                 */
                nov_misn_offer_enter(&os, NOV_MISN_LOC_BAR);
                for (guard = 0; guard < 40; guard++) {
                    int idx = nov_misn_offer_next(&pool, &os,
                                                  NOV_MISN_LOC_BAR, &who);
                    if (idx < 0) {
                        break;
                    }
                    bar_jobs++;
                    nov_misn_offer_mark_refused(&os, pool.entry[idx].def.id);
                }
                expect(bar_jobs >= 0, "the bar answers without falling over");
            }
            free(gal);
            nov_store_free(&st);
        } else {
            printf("(skip new-game offer check: EV Nova absent)\n");
        }
    }

    /*
     * The tutorial chain, gate by gate. 251 "Head to Sol" is offered in
     * the main spaceport dialog and its success sets b9200, which opens
     * 630 in Earth's TRADING dialog; 630's success opens 631, and so on
     * to 633 in Earth's OUTFITTER. Every step is AvailRandom 100 and
     * every step tests `!b9215`, the bit that means a tutorial step is
     * already running — or that the player turned the tutorial down.
     *
     * Four different screens carry this chain. If any one of them stops
     * offering, a new player walks off the end of the tutorial with no
     * indication that anything is missing, which is exactly the sort of
     * failure nobody notices until someone plays it.
     */
    {
        static nov_store st;

        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            static nov_misn_pool pool;
            static nov_misn_rolls rolls;
            nov_galaxy *gal = (nov_galaxy *)calloc(1, sizeof *gal);
            nov_misn_log lg;
            nov_pilot p;
            nov_ship_class h;
            nov_misn_avail who;
            /* id, the stellar it is offered at, and the screen. */
            struct { nov_i16 id; nov_i16 spob; int loc; } step[5] = {
                {251, 137, NOV_MISN_LOC_SPACEPORT},
                {630, 128, NOV_MISN_LOC_TRADE},
                {631, 137, NOV_MISN_LOC_TRADE},
                {632, 138, NOV_MISN_LOC_TRADE},
                {633, 128, NOV_MISN_LOC_OUTFIT}
            };
            int k;

            memset(&h, 0, sizeof h);
            if (gal != NULL && nov_galaxy_load(gal, &st) == NOV_OK) {
                nov_type ts;
                const nov_res_ref *ref;
                const nov_u8 *blob;
                nov_u32 blen = 0;

                if (nov_type_parse("ship", &ts) == NOV_OK &&
                    (ref = nov_store_find(&st, &ts, 128)) != NULL &&
                    (blob = nov_store_data(&st, ref, &blen)) != NULL) {
                    (void)nov_ship_parse(&h, 128, ref->name, blob,
                                         (size_t)blen);
                }
                nov_pilot_init(&p, &h, 25000);
                p.cargo_cap = h.cargo;
                nov_misn_log_init(&lg);
                nov_misn_reroll_availability(&rolls);
                memset(&who, 0, sizeof who);
                who.bits = &p.bits;
                who.pilot = &p;
                who.log = &lg;
                who.fuel = h.fuel;
                who.hull = &h;
                who.hull_ai = h.inherent_ai;
                who.spob_syst = gal->spob_syst;
                who.rolls = &rolls;

                for (k = 0; k < 5; k++) {
                    nov_misn d;
                    int found = 0;
                    int i2;

                    who.syst_id = gal->spob_syst[step[k].spob - 128];
                    who.spob_govt = spob_govt_of(&st, step[k].spob);
                    nov_misn_pool_rebuild(&pool, &st, step[k].spob, &who);
                    for (i2 = 0; i2 < pool.count; i2++) {
                        if (pool.entry[i2].def.id == step[k].id &&
                            pool.entry[i2].def.avail_loc == step[k].loc) {
                            found = 1;
                        }
                    }
                    expect(found,
                           "the next step of the tutorial is on offer");
                    if (!found) {
                        printf("   (step %d: mission %d at spob %d, "
                               "AvailLoc %d)\n",
                               k, (int)step[k].id, (int)step[k].spob,
                               step[k].loc);
                    }
                    /* Finish it, and the next gate opens. */
                    if (misn_load_by_id(&st, step[k].id, &d) == NOV_OK) {
                        (void)nov_bits_apply(&p.bits, d.on_success);
                    }
                }

                /*
                 * And the refusal fork. Turning 251 down sets b9215,
                 * which every step tests, so the whole chain closes —
                 * which is what makes it a fork and not a delay.
                 */
                nov_bits_clear_all(&p.bits);
                {
                    nov_misn d;
                    int i2;
                    int still = 0;

                    if (misn_load_by_id(&st, 251, &d) == NOV_OK) {
                        (void)nov_bits_apply(&p.bits, d.on_refuse);
                    }
                    who.syst_id = gal->spob_syst[137 - 128];
                    who.spob_govt = spob_govt_of(&st, 137);
                    nov_misn_pool_rebuild(&pool, &st, 137, &who);
                    for (i2 = 0; i2 < pool.count; i2++) {
                        if (pool.entry[i2].def.id == 251) {
                            still = 1;
                        }
                    }
                    expect(!still,
                           "turning the tutorial down closes it for good");
                }
            }
            free(gal);
            nov_store_free(&st);
        } else {
            printf("(skip tutorial chain check: EV Nova absent)\n");
        }
    }

    /*
     * A government-banded destination lands on that government's world.
     * The bands name a government by index, so a delivery for the
     * Federation — TravelStel 10000 — must resolve to a Federation
     * stellar and not to whatever the raw number 0 happened to mean,
     * which was nothing at all.
     */
    {
        static nov_store st;

        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            static nov_govt_table gt;
            nov_misn d;
            nov_pilot p;
            nov_ship_class h;
            nov_misn_log lg;
            nov_misn_offer off[NOV_MISN_OFFER_MAX];
            int n;
            int i2;
            int checked = 0;

            (void)nov_govt_table_load(&gt, &st);
            memset(&h, 0, sizeof h);
            h.cargo = 200;
            nov_pilot_init(&p, &h, 1000000);
            p.cargo_cap = 200;
            nov_misn_log_init(&lg);
            (void)d;

            n = nov_misn_build_offers(
                off, NOV_MISN_OFFER_MAX, &st, 137, NOV_MISN_LOC_COMPUTER,
                &(nov_misn_avail){.bits = &p.bits,
                                  .pilot = &p,
                                  .log = &lg,
                                  .govts = &gt,
                                  .spob_govt = spob_govt_of(&st, 137)});
            expect(n > 0, "Port Kane's computer has work");
            for (i2 = 0; i2 < n; i2++) {
                nov_i16 code = off[i2].def.travel_stel;
                nov_i16 dest = off[i2].travel_spob;

                if (code < 9999 || code > 10255 || dest < 128) {
                    continue;
                }
                checked++;
                expect(spob_govt_of(&st, dest) ==
                           (nov_i16)(code - 10000 + 128),
                       "a Federation run resolves to a Federation world");
            }
            printf("  %d banded destination(s) checked\n", checked);
            nov_store_free(&st);
        } else {
            printf("(skip banded destination check: EV Nova absent)\n");
        }
    }

    if (fails == 0) {
        printf("nov_test_misn: ALL PASS\n");
        return 0;
    }
    printf("nov_test_misn: %d FAILED\n", fails);
    return 1;
}
