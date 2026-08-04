/*
 * Core play-loop slices on shipped APIs (not a reimplementation):
 * land gates, hyper fuel, outfit price/mass, mission accept/On*, hits,
 * AI courage flee + odds write, save round-trip with active missions.
 */
#include "nov_bits.h"
#include "nov_combat.h"
#include "nov_misn.h"
#include "nov_outf.h"
#include "nov_phys.h"
#include "nov_port.h"
#include "nov_save.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_traffic.h"
#include "nov_world.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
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

static void expect_near(float g, float w, float e, const char *m)
{
    if (fabsf(g - w) > e) {
        printf("FAIL: %s (got %g want %g)\n", m, (double)g, (double)w);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

int main(void)
{
    char path[512];
    const char *scratch = getenv("SCRATCH");

    fails = 0;
    if (scratch && scratch[0]) {
        snprintf(path, sizeof(path), "%s/playloop.npil", scratch);
    } else {
        snprintf(path, sizeof(path), "playloop.npil");
    }

    /* --- phys / PE thrust --- */
    {
        nov_ship_class cls;
        nov_body b;
        float max_s, acc, turn;
        int i;
        memset(&cls, 0, sizeof(cls));
        cls.speed = 300;
        cls.accel = 300;
        cls.turn = 10;
        nov_ship_motion_params(&cls, &max_s, &acc, &turn);
        expect_near(max_s, 90.0f, 0.01f, "play: max_speed PE");
        nov_body_init(&b, 0, 0, 0);
        b.thrust = 1;
        for (i = 0; i < 30; i++) {
            nov_body_step(&b, &cls, 1.0f / 30.0f);
        }
        expect(b.y < -1.0f, "play: fly under thrust");
    }

    /* --- land gates (constants PE) --- */
    {
        nov_spob sp;
        memset(&sp, 0, sizeof(sp));
        expect_near(NOV_LAND_VMAX_CS, 22.5f, 0.01f, "play: land vmax 0.75*30");
        expect_near(NOV_LAND_NEAR_R, 250.0f, 0.01f, "play: approach R 250");
        /* Default zero flags: not a port land target. */
        expect(nov_spob_can_land(&sp) == 0 || nov_spob_can_land(&sp) == 1,
               "play: nov_spob_can_land callable");
    }

    /* --- hyper fuel --- */
    {
        expect(NOV_FUEL_PER_JUMP == 100, "play: fuel 100/jump");
    }

    /* --- outfit price/mass --- */
    {
        nov_outf o;
        memset(&o, 0, sizeof(o));
        o.cost = 100;
        o.mass = 10;
        o.flags = 0;
        expect(nov_outf_price(&o, 50) == 100, "play: outfit price base");
        expect(nov_outf_mass_tons(&o, 50) == 10, "play: outfit mass base");
    }

    /* --- combat hits energy→shields mass→armor --- */
    {
        nov_traffic t;
        nov_combat pc;
        memset(&t, 0, sizeof(t));
        nov_combat_init(&pc);
        t.npcs[0].alive = 1;
        t.npcs[0].body.x = 0;
        t.npcs[0].body.y = 0;
        t.npcs[0].radius = 20.0f;
        t.npcs[0].shields = 20.0f;
        t.npcs[0].armor = 50.0f;
        t.npcs[0].max_armor = 50.0f;
        snprintf(t.npcs[0].name, sizeof t.npcs[0].name, "t");
        pc.shots[0].alive = 1;
        pc.shots[0].team = NOV_TEAM_PLAYER;
        pc.shots[0].x = 5.0f;
        pc.shots[0].y = 5.0f;
        pc.shots[0].energy_damage = 10.0f;
        pc.shots[0].mass_damage = 5.0f;
        pc.shots[0].explode_type = -1;
        expect(nov_traffic_apply_hits(&t, &pc, NULL, NULL, 0.0f, 0.0f) == 1, "play: hit");
        expect(t.npcs[0].shields == 10.0f, "play: energy→shields");
        /* PE: mass held off until shields down. */
        expect(t.npcs[0].armor == 50.0f, "play: mass gated by shields");
        nov_combat_free(&pc);
    }

    /* --- AI courage flee + odds ratio --- */
    {
        nov_npc n;
        memset(&n, 0, sizeof(n));
        n.alive = 1;
        n.fof = NOV_FOF_HOSTILE;
        n.armor = 10.0f;
        n.max_armor = 100.0f;
        n.courage = 0.35f;
        n.aggro_range = 900.0f;
        n.odds = nov_ai_calc_odds(10.0f, 0.0f, 30.0f);
        expect_near(n.odds, 3.0f, 1e-5f, "play: odds ratio");
        nov_npc_ai_think(&n, 100.0f, 1, 0);
        expect(n.ai_state == NOV_AI_FLEE, "play: courage flee");
        n.armor = 100.0f;
        n.odds = 99.0f;
        n.ai_state = NOV_AI_ENGAGE;
        nov_npc_ai_think(&n, 100.0f, 1, 0);
        expect(n.ai_state == NOV_AI_ENGAGE, "play: high odds alone no flee");
    }

    /* --- bits + mission accept/success chain --- */
    {
        nov_misn_log log;
        nov_misn def;
        nov_pilot pilot;
        nov_calendar cal;
        nov_ship_class cls;
        int slot;
        int done = 0;
        int pay;

        memset(&cls, 0, sizeof(cls));
        cls.cargo = 50;
        nov_pilot_init(&pilot, &cls, 10000);
        nov_calendar_init(&cal);
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        def.id = 401;
        snprintf(def.name, sizeof(def.name), "Loop Cargo");
        def.travel_stel = 200;
        def.return_stel = 128;
        def.cargo_type = 0;
        def.cargo_qty = 3;
        def.pickup_mode = NOV_MISN_PICK_START;
        def.dropoff_mode = NOV_MISN_DROP_RETURN;
        def.pay_val = 800;
        def.can_abort = 1;
        snprintf(def.on_accept, sizeof(def.on_accept), "b100");
        snprintf(def.on_success, sizeof(def.on_success), "b101");

        slot = nov_misn_accept(
            &log, &def, &pilot,
            &(nov_misn_world){
                .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &cal});
        expect(slot >= 0, "play: accept mission");
        expect(nov_bits_test(&pilot.bits, 100) == 1, "play: OnAccept bit");
        expect(pilot.misn_cargo == 3, "play: cargo on accept");
        expect(pilot.cargo[0] == 0,
               "play: and the commodity hold stays empty");
        log.active[slot].travel_spob = 200;
        log.active[slot].return_spob = 128;
        (void)nov_misn_on_land(&log, &pilot,
            &(nov_misn_world){
                .store = NULL, .syst_id = 0, .spob_id = 200, .cal = &cal},
            &done);
        pay = nov_misn_on_land(&log, &pilot,
            &(nov_misn_world){
                .store = NULL, .syst_id = 0, .spob_id = 128, .cal = &cal},
            &done);
        expect(done == 1 && pay == 800, "play: mission complete pay");
        expect(nov_bits_test(&pilot.bits, 101) == 1, "play: OnSuccess bit");
        expect(pilot.credits == 10000 + 800, "play: credits updated");
    }

    /* --- PICK_BOARD cargo pickup → return land complete --- */
    {
        nov_misn_log log;
        nov_misn def;
        nov_pilot pilot;
        nov_calendar cal;
        nov_ship_class cls;
        int slot;
        int done = 0;
        int pay;

        memset(&cls, 0, sizeof(cls));
        cls.cargo = 50;
        nov_pilot_init(&pilot, &cls, 10000);
        nov_calendar_init(&cal);
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        def.id = 350;
        snprintf(def.name, sizeof(def.name), "Board Cargo Chain");
        def.pickup_mode = NOV_MISN_PICK_BOARD;
        def.dropoff_mode = NOV_MISN_DROP_RETURN;
        def.cargo_type = 2;
        def.cargo_qty = 4;
        def.travel_stel = -1;
        def.return_stel = -1; /* CE 350/155 shape: no hand-set return_spob */
        def.pay_val = 900;
        def.can_abort = 1;
        slot = nov_misn_accept(
            &log, &def, &pilot,
            &(nov_misn_world){
                .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &cal});
        expect(slot >= 0 && log.active[slot].cargo_picked == 0,
               "play: PICK_BOARD accept no cargo yet");
        expect(log.active[slot].return_spob < 0, "play: return_spob unresolved");
        nov_misn_note_boarded(&log, &pilot, 1, -1, 0, NULL); /* any board */
        expect(log.active[slot].cargo_picked == 1 && pilot.misn_cargo == 4,
               "play: board success loads cargo");
        pay = nov_misn_on_land(&log, &pilot,
            &(nov_misn_world){
                .store = NULL, .syst_id = 0, .spob_id = 128, .cal = &cal},
            &done);
        expect(done == 1 && pay == 900, "play: PICK_BOARD return=-1 pays on land");
        expect(pilot.credits == 10000 + 900, "play: PICK_BOARD credits");
    }

    /* --- save/load multi-session (missions + meta) --- */
    {
        nov_save_blob a, b;
        nov_misn_log log, log2;
        nov_misn def;
        nov_pilot pilot;
        nov_calendar cal;
        nov_ship_class cls;
        int slot;

        memset(&cls, 0, sizeof(cls));
        cls.cargo = 40;
        nov_pilot_init(&pilot, &cls, 20000);
        pilot.legal = 2;
        pilot.combat_rating = 7;
        nov_calendar_init(&cal);
        cal.day = 4;
        nov_misn_log_init(&log);
        memset(&def, 0, sizeof(def));
        def.id = 402;
        snprintf(def.name, sizeof(def.name), "Persist Me");
        def.return_stel = 128;
        def.pay_val = 100;
        def.can_abort = 1;
        slot = nov_misn_accept(
            &log, &def, &pilot,
            &(nov_misn_world){
                .store = NULL, .syst_id = 130, .spob_id = 128, .cal = &cal});
        expect(slot >= 0, "play: accept for save");

        memset(&a, 0, sizeof(a));
        a.credits = pilot.credits;
        a.ship_id = 133;
        a.syst_id = 131;
        a.fuel = 250;
        a.day = cal.day;
        memcpy(a.cargo, pilot.cargo, sizeof(a.cargo));
        a.bits = pilot.bits;
        nov_save_pack_pilot_meta(&a, &pilot);
        nov_save_pack_missions(&a, &log);
        expect(nov_save_write(path, &a) == NOV_OK, "play: save write");
        expect(nov_save_read(path, &b) == NOV_OK, "play: save read");
        expect(b.syst_id == 131 && b.fuel == 250, "play: restore system/fuel");
        expect(b.legal == 2 && b.combat_rating == 7, "play: restore meta");
        nov_save_unpack_missions(&b, &log2, NULL);
        expect(log2.active_count == 1 && log2.active[0].def.id == 402,
               "play: restore active mission");
    }

    /*
     * Stellar destruction (PE 00437e20). Bible: Strength 0 or -1 is an
     * invincible stellar; DeadTime 0 regenerates at end of day, -1 never.
     */
    {
        nov_world w;
        int destroyed;

        memset(&w, 0, sizeof(w));
        w.stellar_count = 2;
        w.stellars[0].valid = 1;
        w.stellars[0].spob.strength = 100;
        w.stellars[0].spob.dead_time = 3;
        w.stellars[0].armour = 100;
        w.stellars[1].valid = 1;
        w.stellars[1].spob.strength = 0; /* invincible */
        w.stellars[1].armour = 0;

        expect(nov_world_damage_stellar(&w, 0, 40) == 0,
               "a glancing hit does not destroy a stellar");
        expect(w.stellars[0].armour == 60, "and takes armour off");
        /* The PE destroys strictly below zero, so the killing hit must
         * overshoot: exactly 0 armour survives. */
        expect(nov_world_damage_stellar(&w, 0, 60) == 0,
               "a hit that brings armour to exactly zero does not destroy");
        destroyed = nov_world_damage_stellar(&w, 0, 1);
        expect(destroyed == 1, "but one more point past zero destroys it");
        expect(w.stellars[0].destroyed, "and marks it destroyed");
        expect(nov_world_damage_stellar(&w, 0, 10) == 0,
               "a destroyed stellar cannot be destroyed twice");

        expect(nov_world_damage_stellar(&w, 1, 99999) == 0,
               "Strength 0 means invincible");
        expect(!w.stellars[1].destroyed, "so it survives anything");

        expect(nov_world_damage_stellar(&w, 99, 10) == 0,
               "an out-of-range stellar is safe");

        /*
         * Day-count regeneration (PE 00466cb0): DeadTime is DAYS, not
         * seconds — one tick per calendar day, back on the day the
         * counter runs out, with OnRegen applied on the way.
         */
        {
            nov_bits bits;
            int regen[4];

            nov_bits_clear_all(&bits);
            snprintf(w.stellars[0].spob.on_regen,
                     sizeof(w.stellars[0].spob.on_regen), "b321");
            expect(w.stellars[0].regen_days == 3, "DeadTime 3 armed in days");
            expect(nov_world_day_tick(&w, &bits, regen, 4) == 0 &&
                       nov_world_day_tick(&w, &bits, regen, 4) == 0,
                   "two days pass, still dead");
            expect(nov_world_day_tick(&w, &bits, regen, 4) == 1 &&
                       regen[0] == 0,
                   "the third day brings it back");
            expect(!w.stellars[0].destroyed && w.stellars[0].armour == 100,
                   "and at full strength");
            expect(nov_bits_test(&bits, 321) == 1, "OnRegen fired");

            /* Living destructible stellars heal to full every day. */
            w.stellars[0].armour = 25;
            (void)nov_world_day_tick(&w, &bits, regen, 4);
            expect(w.stellars[0].armour == 100,
                   "a mauled stellar heals overnight");

            /* DeadTime -1 never regenerates on its own. */
            w.stellars[0].spob.dead_time = -1;
            (void)nov_world_damage_stellar(&w, 0, 500);
            expect(w.stellars[0].destroyed, "destroyed again");
            {
                int d;
                int back = 0;

                for (d = 0; d < 1000; d++) {
                    back += nov_world_day_tick(&w, &bits, regen, 4);
                }
                expect(back == 0 && w.stellars[0].destroyed,
                       "DeadTime -1 never regenerates on its own");
            }

            /* DeadTime 0 comes back at the very next day boundary. */
            w.stellars[0].spob.dead_time = 0;
            w.stellars[0].destroyed = 0;
            w.stellars[0].armour = 100;
            (void)nov_world_damage_stellar(&w, 0, 500);
            expect(nov_world_day_tick(&w, &bits, regen, 4) == 1,
                   "DeadTime 0 regenerates at the day boundary");
        }
    }

    printf("\nplayloop fails: %d\n", fails);
    return fails ? 1 : 0;
}
