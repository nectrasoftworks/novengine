/*
 * Traffic spawn + escort form-up geometry (shipped APIs).
 * PLAY-GAPS R17/R18.
 */
#include "nov_escort.h"
#include "nov_store.h"
#include "nov_syst.h"
#include "nov_traffic.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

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
    /* static: nov_traffic is ~230KB; stack + store load otherwise SEGV. */
    static nov_store store;
    static nov_traffic t;
    int i;
    int traffic_n = 0;
    int escort_n = 0;

    fails = 0;

    /* Radar FOF colors (shipped nov_radar_blip_rgb — status bar uses this).
     * static: nov_npc is large; stack locals + store overflow. */
    {
        static nov_npc e, f, h, neu;
        int r, g, b;
        memset(&e, 0, sizeof(e));
        memset(&f, 0, sizeof(f));
        memset(&h, 0, sizeof(h));
        memset(&neu, 0, sizeof(neu));
        /*
         * The PE's four NPC blip categories: a disabled ship is grey, a
         * ship attacking the player is pure red, the player's escort is
         * green, everything else is pure BLUE (no neutral yellow).
         */
        e.alive = 1;
        e.role = 1; /* the player's escort */
        f.alive = 1;
        f.role = 0;
        f.fof = NOV_FOF_FRIENDLY;
        h.alive = 1;
        h.role = 0;
        h.fof = NOV_FOF_HOSTILE;
        h.ai_state = NOV_AI_ENGAGE; /* attacking the player */
        neu.alive = 1;
        neu.role = 0;
        neu.fof = NOV_FOF_NEUTRAL;
        nov_radar_blip_rgb(&e, &r, &g, &b);
        expect(r == 0 && g == 220 && b == 0, "escort radar green");
        nov_radar_blip_rgb(&f, &r, &g, &b);
        expect(r == 0 && g == 0 && b == 255,
               "ordinary friendly traffic is blue, not green");
        nov_radar_blip_rgb(&h, &r, &g, &b);
        expect(r == 255 && g == 0 && b == 0, "an attacker is pure red");
        nov_radar_blip_rgb(&neu, &r, &g, &b);
        expect(r == 0 && g == 0 && b == 255,
               "neutral traffic is blue, not amber");
        /* A disabled hostile is grey, not red. */
        h.disabled = 1;
        nov_radar_blip_rgb(&h, &r, &g, &b);
        expect(r == 128 && g == 128 && b == 128, "a disabled ship is grey");
        h.disabled = 0;
        /* A hostile that is NOT engaging the player reads as blue. */
        h.ai_state = NOV_AI_CRUISE;
        nov_radar_blip_rgb(&h, &r, &g, &b);
        expect(r == 0 && g == 0 && b == 255,
               "government hostility alone is not the red category");
    }

    /*
     * Escort station-keeping bands (PE FormFly in AIMoveExec 00405590).
     * There is no formation matrix and no per-escort slot: an escort keeps
     * station on the player, and its own turn rate sets how far it may
     * drift. inner = (10 - turnPerFrame) * 30, outer = the same * 60.
     */
    {
        float inner;
        float outer;

        /* 90 deg/s = 3 deg/frame: (10-3)*30 = 210, *60 = 420. */
        nov_escort_bands(90.0f, &inner, &outer);
        expect(inner == 210.0f, "a 3 deg/frame escort holds inside 210 px");
        expect(outer == 420.0f, "and closes hard beyond 420 px");
        expect(outer == inner * 2.0f, "the outer band is twice the inner");

        /* A nimbler ship keeps tighter station. */
        {
            float qi;
            float qo;

            nov_escort_bands(180.0f, &qi, &qo);
            expect(qi < inner && qo < outer,
                   "a more manoeuvrable escort stations closer in");
        }
        /* A sluggish one drifts wider. */
        {
            float si;
            float so;

            nov_escort_bands(30.0f, &si, &so);
            expect(si > inner && so > outer,
                   "a sluggish escort is allowed to drift further");
        }
    }

    if (nov_store_load_game_dir(&store, "EV Nova") != NOV_OK) {
        printf("skip: no EV Nova data (geometry tests still ran)\n");
        if (fails) {
            return 1;
        }
        printf("nov_test_traffic: ALL PASS (partial)\n");
        return 0;
    }

    nov_traffic_init(&t);
    expect(nov_traffic_spawn_system(&t, &store, 128, 0.0f, 0.0f, 6) == NOV_OK,
           "spawn_system Sol-ish");
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (t.npcs[i].alive && t.npcs[i].role == 0) {
            traffic_n++;
        }
    }
    expect(traffic_n >= 1, "≥1 non-escort traffic NPC");
    printf("  traffic_n=%d\n", traffic_n);

    /* Form-up motion: only escort alive (no hostiles to ENGAGE). */
    {
        nov_escort_fleet fleet;
        int slot;
        int credits = 100000;
        float d0, d1;
        float sx, sy;
        nov_traffic_free(&t);
        nov_traffic_init(&t);
        nov_escort_init(&fleet);
        slot = nov_escort_hire(&fleet, NULL, 133, 0, &credits);
        expect(slot >= 0, "hire escort");
        (void)nov_escort_spawn_in_space(&fleet, &t, &store, 0.0f, 0.0f);
        escort_n = 0;
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (t.npcs[i].alive && t.npcs[i].role == 1) {
                t.npcs[i].body.x = 500.0f;
                t.npcs[i].body.y = 0.0f;
                t.npcs[i].body.vx = 0;
                t.npcs[i].body.vy = 0;
                t.npcs[i].body.heading_deg = 270.0f; /* face toward origin */
                t.npcs[i].ai_state = NOV_AI_CRUISE;
                escort_n++;
            } else if (t.npcs[i].alive) {
                t.npcs[i].alive = 0; /* ensure no hostiles */
            }
        }
        expect(escort_n >= 1, "escort in traffic");
        /* Escorts converge on the player itself, which is at the origin. */
        sx = 0.0f;
        sy = 0.0f;
        d0 = 0.0f;
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (t.npcs[i].alive && t.npcs[i].role == 1) {
                d0 = sqrtf((t.npcs[i].body.x - sx) * (t.npcs[i].body.x - sx) +
                           (t.npcs[i].body.y - sy) * (t.npcs[i].body.y - sy));
                break;
            }
        }
        {
            float best = d0;
            for (i = 0; i < 300; i++) {
                float di = 0.0f;
                nov_traffic_step(&t, 1.0f / 30.0f, 8000.0f, 8000.0f, 0.0f, 0.0f,
                                 0.0f);
                for (int k = 0; k < NOV_MAX_NPCS; k++) {
                    if (t.npcs[k].alive && t.npcs[k].role == 1) {
                        di = sqrtf((t.npcs[k].body.x - sx) *
                                       (t.npcs[k].body.x - sx) +
                                   (t.npcs[k].body.y - sy) *
                                       (t.npcs[k].body.y - sy));
                        if (di < best) {
                            best = di;
                        }
                        break;
                    }
                }
            }
            d1 = best;
        }
        printf("  form-up dist before~%.0f best~%.0f (slot %.0f,%.0f)\n",
               (double)d0, (double)d1, (double)sx, (double)sy);
        expect(d1 < d0 - 50.0f, "escort closed toward form-up slot");
        expect(d1 < 250.0f, "escort near slot (not pure orbit far away)");
    }

    /*
     * Leave-style re-enter: refresh_system must not grow NPC count.
     * Escort re-spawn must not stack role=1 wingmen (ghost fleet).
     */
    {
        int c1 = 0, c2 = 0, e1 = 0, e2 = 0;
        nov_escort_fleet fleet;
        int credits = 100000;
        nov_traffic_free(&t);
        nov_traffic_init(&t);
        expect(nov_traffic_refresh_system(&t, &store, 128, 0.0f, 0.0f, 6) ==
                   NOV_OK,
               "refresh_system first leave");
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (t.npcs[i].alive) {
                c1++;
            }
        }
        expect(c1 >= 1, "refresh produces traffic");
        /* Second leave without stacking. */
        expect(nov_traffic_refresh_system(&t, &store, 128, 0.0f, 0.0f, 6) ==
                   NOV_OK,
               "refresh_system second leave");
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (t.npcs[i].alive) {
                c2++;
            }
        }
        printf("  leave refresh counts first=%d second=%d\n", c1, c2);
        expect(c2 == c1, "second leave does not grow NPC count");
        expect(c2 <= 8, "NPC count bounded (not filling MAX)");

        nov_escort_init(&fleet);
        expect(nov_escort_hire(&fleet, NULL, 133, 0, &credits) >= 0,
               "hire for leave escort");
        expect(nov_escort_spawn_in_space(&fleet, &t, &store, 0.0f, 0.0f) == 1,
               "first escort spawn");
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (t.npcs[i].alive && t.npcs[i].role == 1) {
                e1++;
            }
        }
        expect(e1 == 1, "one wingman after first form-up");
        expect(nov_escort_spawn_in_space(&fleet, &t, &store, 10.0f, 10.0f) == 1,
               "second escort spawn (re-form)");
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (t.npcs[i].alive && t.npcs[i].role == 1) {
                e2++;
            }
        }
        printf("  escort role=1 first=%d second=%d\n", e1, e2);
        expect(e2 == 1, "re-form does not duplicate wingmen");
    }

    nov_traffic_free(&t);
    nov_store_free(&store);
    if (fails) {
        fprintf(stderr, "nov_test_traffic: %d fail(s)\n", fails);
        return 1;
    }
    /* T5.b8: HypOut ships leave once clear; arrivals are paced and capped. */
    {
        nov_traffic ht;
        float acc = 0.0f;
        nov_traffic_init(&ht);

        /* A ship ordered HypOut but still nearby stays put. */
        ht.npcs[0].alive = 1;
        ht.npcs[0].ai_order = NOV_AIO_HYPOUT;
        ht.npcs[0].body.x = 100.0f;
        ht.npcs[0].body.y = 0.0f;
        snprintf(ht.npcs[0].name, sizeof(ht.npcs[0].name), "Leaver");
        (void)nov_traffic_hyper_churn(&ht, NULL, 130, 0.0f, 0.0f, 1.0f, 0.0f,
                                      8, NULL);
        expect(ht.npcs[0].alive == 1, "a departing ship close by is still here");

        /* Once well clear it jumps out. */
        ht.npcs[0].body.x = 5000.0f;
        (void)nov_traffic_hyper_churn(&ht, NULL, 130, 0.0f, 0.0f, 1.0f, 0.0f,
                                      8, NULL);
        expect(ht.npcs[0].alive == 0, "a far departing ship jumps out");

        /* Ships not ordered out are never removed, however far away. */
        ht.npcs[1].alive = 1;
        ht.npcs[1].ai_order = NOV_AIO_GOSTEL;
        ht.npcs[1].body.x = 9000.0f;
        (void)nov_traffic_hyper_churn(&ht, NULL, 130, 0.0f, 0.0f, 1.0f, 0.0f,
                                      8, NULL);
        expect(ht.npcs[1].alive == 1, "distant traffic without HypOut stays");

        /* Escorts are exempt even when ordered out. */
        ht.npcs[2].alive = 1;
        ht.npcs[2].role = 1;
        ht.npcs[2].ai_order = NOV_AIO_HYPOUT;
        ht.npcs[2].body.x = 9000.0f;
        (void)nov_traffic_hyper_churn(&ht, NULL, 130, 0.0f, 0.0f, 1.0f, 0.0f,
                                      8, NULL);
        expect(ht.npcs[2].alive == 1, "wingmen are never churned out");

        expect(nov_traffic_live_count(&ht) == 1,
               "live count skips escorts and dead slots");

        /* Arrivals need a store; without one the accumulator is untouched. */
        acc = 0.0f;
        expect(nov_traffic_hyper_churn(&ht, NULL, 130, 0.0f, 0.0f, 5.0f, 2.0f,
                                       8, &acc) == 0,
               "no arrivals without a store");
        nov_traffic_free(&ht);
    }

    /* Bible AvgShips / DudeTypes weights drive system population. */
    {
        nov_syst sy;
        memset(&sy, 0, sizeof(sy));

        /* AvgShips 0 → a genuinely empty system. */
        expect(nov_syst_ship_count(&sy, 0) == 0, "AvgShips 0 means no traffic");

        /* AvgShips n → n ±50%, never below 1. */
        sy.num_ships = 6;
        {
            unsigned r;
            int lo = 99;
            int hi = -1;
            for (r = 0; r < 64u; r++) {
                int n = nov_syst_ship_count(&sy, r);
                if (n < lo) {
                    lo = n;
                }
                if (n > hi) {
                    hi = n;
                }
            }
            expect(lo >= 3, "population stays within -50%");
            expect(hi <= 9, "population stays within +50%");
            expect(hi > lo, "population actually varies");
        }
        sy.num_ships = 1;
        expect(nov_syst_ship_count(&sy, 3) >= 1,
               "a one-ship system still gets one");
        expect(nov_syst_ship_count(NULL, 0) == 0, "NULL system is empty");

        /* Weighted dude choice. */
        sy.dude_types[0] = 200;
        sy.dude_probs[0] = 25;
        sy.dude_types[1] = 201;
        sy.dude_probs[1] = 75;
        {
            unsigned r;
            int first = 0;
            int second = 0;
            for (r = 0; r < 100u; r++) {
                nov_i16 d = nov_syst_pick_dude(&sy, r);
                if (d == 200) {
                    first++;
                } else if (d == 201) {
                    second++;
                }
            }
            expect(first + second == 100, "every roll picks a listed dude");
            expect(first == 25 && second == 75,
                   "dude probabilities are honoured");
        }
        /*
         * An all-zero-weight table spawns NOTHING (PE returns -1; there
         * is no first-dude fallback), matching nov_dude_pick_ship.
         */
        memset(&sy, 0, sizeof(sy));
        sy.dude_types[0] = -1;
        sy.dude_types[1] = 205; /* listed, but weight 0 */
        expect(nov_syst_pick_dude(&sy, 9) == -1,
               "an all-zero-weight system spawns nothing");
        memset(&sy, 0, sizeof(sy));
        expect(nov_syst_pick_dude(&sy, 1) == -1,
               "a system with no dudes picks nothing");
    }

    /* PE GoStel: idle traffic takes a destination and docks on arrival. */
    {
        nov_traffic dt2;
        nov_traffic_init(&dt2);
        dt2.npcs[0].alive = 1;
        snprintf(dt2.npcs[0].name, sizeof(dt2.npcs[0].name), "Trader");
        dt2.npcs[0].max_armor = 100.0f;
        dt2.npcs[0].armor = 100.0f;

        expect(nov_traffic_wants_dest(&dt2, 0) == 1,
               "an idle ship wants somewhere to go");
        expect(nov_traffic_set_dest(&dt2, 0, 500.0f, 0.0f) == 1,
               "destination accepted");
        expect(dt2.npcs[0].has_dest == 1, "destination recorded");
        expect(dt2.npcs[0].ai_order == NOV_AIO_GOSTEL,
               "taking a destination sets the GoStel order");
        expect(nov_traffic_wants_dest(&dt2, 0) == 0,
               "a ship with a destination is not asked again");

        /* Ships with real business are never redirected. */
        dt2.npcs[1].alive = 1;
        dt2.npcs[1].ai_order = NOV_AIO_FIGHTSH;
        expect(nov_traffic_wants_dest(&dt2, 1) == 0,
               "a fighting ship keeps fighting");
        dt2.npcs[2].alive = 1;
        dt2.npcs[2].ai_order = NOV_AIO_HYPOUT;
        expect(nov_traffic_wants_dest(&dt2, 2) == 0,
               "a departing ship is not redirected");
        dt2.npcs[3].alive = 1;
        dt2.npcs[3].role = 1;
        expect(nov_traffic_wants_dest(&dt2, 3) == 0,
               "wingmen follow the player, not stellars");
        dt2.npcs[4].alive = 1;
        dt2.npcs[4].disabled = 1;
        expect(nov_traffic_wants_dest(&dt2, 4) == 0,
               "disabled hulks go nowhere");
        expect(nov_traffic_set_dest(&dt2, 9, 0.0f, 0.0f) == 0,
               "dead slots reject destinations");

        /* Flying in: the ship closes on its destination and docks. */
        dt2.npcs[0].body.x = 0.0f;
        dt2.npcs[0].body.y = 0.0f;
        dt2.npcs[0].body.heading_deg = 90.0f; /* facing +X */
        dt2.npcs[0].cls.speed = 300;
        dt2.npcs[0].cls.accel = 300;
        dt2.npcs[0].cls.turn = 30;
        dt2.npcs[0].max_armor = 100.0f;
        dt2.npcs[0].armor = 100.0f;
        {
            /*
             * PE FlyStel approaches at ×0.25 speed inside the 500 px
             * zone (00408150), so a 500 px hop takes ~20 s of sim time.
             */
            int step;
            int docked = 0;
            float dwell0 = 0.0f;
            for (step = 0; step < 2400; step++) {
                nov_traffic_step(&dt2, 1.0f / 30.0f, 100000.0f, 100000.0f,
                                 40000.0f, 40000.0f, 0.0f);
                if (dt2.npcs[0].dock_dwell > 0.0f) {
                    docked = 1;
                    dwell0 = dt2.npcs[0].dock_dwell;
                    break;
                }
            }
            expect(docked == 1, "a ship with a destination reaches it");
            /*
             * PE does not delete a docking ship: it waits out
             * random(200)+300 frames (10-16.6 s) before leaving.
             */
            expect(dt2.npcs[0].alive == 1,
                   "a docked ship stays in the world (PE keeps it)");
            expect(dwell0 > 9.9f && dwell0 < 16.7f,
                   "dock dwell is random(200)+300 frames");
            expect(dt2.npcs[0].has_dest == 0,
                   "docking clears the destination");
            {
                /* It sits still while the timer runs. */
                float sx0 = dt2.npcs[0].body.x;
                int k;
                for (k = 0; k < 30; k++) {
                    nov_traffic_step(&dt2, 1.0f / 30.0f, 100000.0f,
                                     100000.0f, 40000.0f, 40000.0f, 0.0f);
                }
                expect(dt2.npcs[0].dock_dwell < dwell0,
                       "the dwell timer counts down");
                expect(dt2.npcs[0].body.x == sx0,
                       "a docked ship holds position");
            }
        }
        nov_traffic_free(&dt2);
    }

    /*
     * The fill scatters in the PE's box: FUN_0041ba80 rolls rnd(1500)-750
     * per axis around the SYSTEM ORIGIN. There is no player-exclusion
     * radius in the PE — arrivals land 1350 px out, which is what keeps
     * ships from materialising on top of you.
     */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st2;
        memset(&st2, 0, sizeof(st2));
        if (nov_store_load_game_dir(&st2, "EV Nova") == NOV_OK) {
            static nov_traffic st;
            nov_traffic_init(&st);
            if (nov_traffic_spawn_system(&st, &st2, 130, 12000.0f, 12000.0f,
                                         4) == NOV_OK) {
                int k;
                int close_calls = 0;
                for (k = 0; k < NOV_MAX_NPCS; k++) {
                    float dx2;
                    float dy2;
                    if (!st.npcs[k].alive) {
                        continue;
                    }
                    dx2 = st.npcs[k].body.x - 12000.0f;
                    dy2 = st.npcs[k].body.y - 12000.0f;
                    if (dx2 < -750.0f || dx2 > 750.0f || dy2 < -750.0f ||
                        dy2 > 750.0f) {
                        close_calls++;
                    }
                }
                expect(close_calls == 0,
                       "every ship spawns inside the PE's 750-px box");
            }
            nov_traffic_free(&st);
            nov_store_free(&st2);
        }
    }

    /* Captain Hector (flag-gated; PE FUN_0046ac50 semantics). */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st3;
        memset(&st3, 0, sizeof(st3));
        if (nov_store_load_game_dir(&st3, "EV Nova") == NOV_OK) {
            static nov_traffic ht;
            int hidx;
            nov_traffic_init(&ht);
            hidx = nov_traffic_spawn_hector(&ht, &st3, 128, 500.0f, 500.0f,
                                            3);
            expect(hidx >= 0, "Hector spawns");
            if (hidx >= 0) {
                nov_npc *h2 = &ht.npcs[hidx];
                /* A1: per-ship speed factor rolled from shïp Skill. */
                expect(h2->speed_mult >= 0.5f && h2->speed_mult <= 1.5f,
                       "spawn rolls speed factor in [1-V/100, 1+V/100]");
                expect(h2->cls.skill_var >= 1 && h2->cls.skill_var <= 50,
                       "shïp Skill parsed and clamped to 1..50");
                expect(h2->is_hector == 1, "Hector flagged");
                expect(h2->hector_mult == 3, "Hector damage tier stored");
                expect(h2->gov == -1, "Hector has no government (PE +0x98)");
                expect(h2->ai_type == NOV_AITYPE_INTERCEPTOR,
                       "Hector is AiType 4 (PE +0x88)");
                expect(h2->fof == NOV_FOF_HOSTILE, "Hector is hostile");
                expect(strcmp(h2->name, "Captain Hector") == 0,
                       "Hector named");
                /* Kill him: no kill credit, no crime (PE 0x3ff gate). */
                h2->armor = 0.5f;
                h2->shields = 0.0f;
                {
                    static nov_combat pc2;
                    nov_combat_init(&pc2);
                    pc2.shots[0].alive = 1;
                    pc2.shots[0].team = NOV_TEAM_PLAYER;
                    pc2.shots[0].x = h2->body.x;
                    pc2.shots[0].y = h2->body.y;
                    pc2.shots[0].mass_damage = 50;
                    pc2.shots[0].energy_damage = 50;
                    pc2.shots[0].explode_type = -1;
                    (void)nov_traffic_apply_hits(&ht, &pc2, NULL, NULL, 0.0f, 0.0f);
                    expect(ht.kill_count == 0,
                           "killing Hector earns no kill credit");
                    expect(ht.crime_count == 0,
                           "killing Hector is no crime");
                    nov_combat_free(&pc2);
                }
            }
            nov_traffic_free(&ht);
            nov_store_free(&st3);
        }
    }

    /* PE mission ship-swap (0041cf40): inherit motion, drop the old hull. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store sw;
        memset(&sw, 0, sizeof(sw));
        if (nov_store_load_game_dir(&sw, "EV Nova") == NOV_OK) {
            static nov_traffic st4;
            int victim;
            nov_traffic_init(&st4);
            victim = nov_traffic_spawn_special(&st4, &sw, 128, 700.0f,
                                               -400.0f, 45.0f,
                                               NOV_FOF_NEUTRAL, 0);
            if (victim >= 0) {
                nov_i16 dude_id = -1;
                nov_type dt;
                size_t di;
                st4.npcs[victim].body.vx = 33.0f;
                st4.npcs[victim].body.vy = -12.0f;
                nov_type_parse("dude", &dt);
                for (di = 0; di < sw.ref_count && dude_id < 128; di++) {
                    if (memcmp(sw.refs[di].type.bytes, dt.bytes, 4) == 0) {
                        dude_id = sw.refs[di].id;
                    }
                }
                if (dude_id >= 128) {
                    int ns = nov_traffic_swap_mission_ship(
                        &st4, &sw, victim, dude_id, NOV_FOF_HOSTILE);
                    expect(ns >= 0, "mission ship-swap spawns a hull");
                    if (ns >= 0) {
                        /*
                         * The spawner despawns nobody (PE FUN_0041cf40):
                         * the original stays flying, and retiring it is
                         * the caller's decision.
                         */
                        expect(st4.npcs[victim].alive && ns != victim,
                               "the original hull keeps flying");
                        expect(st4.npcs[ns].body.vx > 32.9f &&
                                   st4.npcs[ns].body.vx < 33.1f,
                               "the new ship inherits velocity");
                        expect(st4.npcs[ns].body.heading_deg > 44.9f &&
                                   st4.npcs[ns].body.heading_deg < 45.1f,
                               "the new ship inherits heading");
                        expect(st4.npcs[ns].fof == NOV_FOF_HOSTILE,
                               "the new ship takes the requested FOF");
                    }
                }
            }
            nov_traffic_free(&st4);
            nov_store_free(&sw);
        }
    }

    /*
     * Disabled has three arms before the armour fraction (PE
     * FUN_004687b0): a DERELICT government (Flags 0x0800) is ALWAYS
     * disabled, a stellar defender NEVER is, and only then a third of
     * MaxArmor decides.
     */
    {
        nov_npc dn;

        memset(&dn, 0, sizeof(dn));
        dn.alive = 1;
        dn.max_armor = 300.0f;
        dn.armor = 50.0f; /* well under a third */
        dn.def_stellar = -1;
        expect(nov_npc_is_disabled(&dn) == 1,
               "a battered ordinary ship is disabled at a third armour");
        dn.armor = 300.0f; /* full armour */
        dn.no_disable = 1;  /* gövt Flags 0x0800: a derelict */
        expect(nov_npc_is_disabled(&dn) == 1,
               "a derelict-government ship is a hulk even at full armour");
        dn.no_disable = 0;
        dn.armor = 50.0f;
        dn.def_stellar = 200;
        expect(nov_npc_is_disabled(&dn) == 0,
               "but a stellar's own defender is never hulked");
        dn.def_stellar = -1;
        dn.armor = 120.0f; /* above a third of 300 */
        expect(nov_npc_is_disabled(&dn) == 0,
               "and an ordinary ship above a third flies on");
    }

    if (fails == 0) {
        /*
     * Captain Hector (PE përs slot 0x3ff, FUN_0046ac50). A flag-gated
     * engine feature: the shareware enforcer is hostile, has no
     * government, flies at double top speed and hits for a multiplier set
     * by the nag tier. Pinned here because it is easy to leave switched
     * off and never notice it stopped working.
     */
    if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
        static nov_traffic ht;
        int slot;

        nov_traffic_init(&ht);
        slot = nov_traffic_spawn_hector(&ht, &store, 128, 0.0f, 0.0f, 3);
        expect(slot >= 0, "Hector spawns");
        if (slot >= 0) {
            const nov_npc *h = &ht.npcs[slot];

            expect(h->alive, "and is alive");
            expect(h->is_hector, "flagged as Hector");
            expect(h->hector_mult == 3, "carries his damage multiplier");
            expect(h->fof == NOV_FOF_HOSTILE, "hostile");
            expect(h->gov < 0, "and belongs to no government");
        }
        /* The multiplier floors at 1 rather than zeroing his damage. */
        nov_traffic_init(&ht);
        slot = nov_traffic_spawn_hector(&ht, &store, 128, 0.0f, 0.0f, 0);
        if (slot >= 0) {
            expect(ht.npcs[slot].hector_mult == 1,
                   "a zero multiplier floors at 1");
        }
        nov_traffic_free(&ht);
    }

    /*
     * The player's record has to outlive the traffic pool. kill_count and
     * rating_points are read as lifetime totals — the combat rating, the
     * baselines bounty missions are measured against, and the factor
     * hostiles scale the player's threat by — but refresh_system rebuilds
     * the pool on every liftoff, jump and load. It used to zero them, so
     * the rating froze after the first system change and bounty goals
     * became unreachable.
     */
    {
        nov_traffic rt;

        nov_traffic_init(&rt);
        nov_traffic_set_player_record(&rt, 7, 350);
        expect(rt.kill_count == 7 && rt.rating_points == 350,
               "the pool takes the pilot's record");
        expect(nov_traffic_refresh_system(&rt, &store, 128, 0.0f, 0.0f, 4) ==
                   NOV_OK,
               "refresh the system under it");
        expect(rt.kill_count == 7,
               "a refresh does not forget the player's kills");
        expect(rt.rating_points == 350,
               "nor the strength they were worth");
        nov_traffic_free(&rt);
    }

    /*
     * A dead ship must not leave the pool pointing at its slot. Slots are
     * reused, so a fighter still holding a dead carrier's index ends up
     * escorting — and cloak-mirroring — whatever arrives there next, and a
     * victim left flagged being_boarded is never boardable again.
     */
    {
        nov_traffic ft;

        nov_traffic_init(&ft);
        ft.npcs[0].alive = 1;  /* carrier, and the boarder */
        ft.npcs[1].alive = 1;  /* its fighter */
        ft.npcs[2].alive = 1;  /* the ship being boarded */
        ft.npcs[1].parent = 0;
        ft.npcs[0].board_victim = 2;
        ft.npcs[2].being_boarded = 1;
        ft.npcs[1].ai_state = NOV_AI_CRUISE;

        nov_traffic_despawn(&ft, 0);
        expect(ft.npcs[1].parent == -1,
               "a dead carrier releases its fighters");
        expect(ft.npcs[2].being_boarded == 0,
               "and a dead boarder releases its victim");
        nov_traffic_free(&ft);
    }

    /*
     * Player target selection (PE FUN_00461bd0 / 00462bd0; docs/re/keys.md).
     */
    {
        static nov_traffic tt;
        float d = 0.0f;

        nov_traffic_init(&tt);
        /* Slot 1 near, slot 3 far, slot 5 near but cloaked — hostiles. */
        tt.npcs[1].alive = 1;
        tt.npcs[1].body.x = 100.0f;
        tt.npcs[1].fof = NOV_FOF_HOSTILE;
        tt.npcs[3].alive = 1;
        tt.npcs[3].body.x = 900.0f;
        tt.npcs[3].fof = NOV_FOF_HOSTILE;
        tt.npcs[5].alive = 1;
        tt.npcs[5].body.x = 10.0f;
        tt.npcs[5].has_cloak = 1;
        tt.npcs[5].cloak = 30.0f;
        tt.npcs[5].cloak_dir = 1;

        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 0, &d) == 1,
               "nearest target skips the cloaked ship that is closer");
        expect(nov_traffic_target_cycle(&tt, -1, 0, 0) == 1,
               "cycling from nothing selects the first live ship");
        expect(nov_traffic_target_cycle(&tt, 1, 0, 0) == 3,
               "cycling forward reaches the next one");
        expect(nov_traffic_target_cycle(&tt, 3, 0, 0) == 1,
               "and wraps past the cloaked ship back to the first");
        expect(nov_traffic_target_cycle(&tt, 1, 0, 1) == 3,
               "shift cycles the other way");

        /* An escort is skipped unless ctrl asks for it. */
        tt.npcs[3].role = 1;
        expect(nov_traffic_target_cycle(&tt, 1, 0, 0) == 1,
               "cycling skips the player's own escort");
        expect(nov_traffic_target_cycle(&tt, 1, 1, 0) == 3,
               "and ctrl includes it");

        /* Disabled: cycle reaches it, plain nearest does not, alt does. */
        tt.npcs[3].role = 0;
        tt.npcs[1].disabled = 1;
        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 0, &d) == 3,
               "nearest skips a disabled ship");
        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 1, &d) == 1,
               "alt-nearest selects the derelict so it can be boarded");
        tt.npcs[1].disabled = 0;

        /*
         * Plain R takes the nearest HOSTILE (PE 00462bd0): a passing
         * trader is never offered, however close.
         */
        tt.npcs[1].fof = NOV_FOF_NEUTRAL;
        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 0, &d) == 3,
               "R never offers a neutral trader, however close");
        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 1, &d) == 1,
               "alt takes the nearest anything");
        /* And alt skips a ship still emerging from hyperspace. */
        tt.npcs[1].ai_order = NOV_AIO_EMERGE;
        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 1, &d) == 3,
               "alt skips a ship still emerging from hyperspace");
        tt.npcs[1].ai_order = 0;
        tt.npcs[1].fof = NOV_FOF_HOSTILE;
        tt.npcs[1].disabled = 1;

        /* Validity: a live slot holds, death releases, cloak does not. */
        expect(nov_traffic_target_valid(&tt, 5) == 1,
               "an already-selected target survives cloaking");
        tt.npcs[5].alive = 0;
        expect(nov_traffic_target_valid(&tt, 5) == 0,
               "but not death");
        expect(nov_traffic_target_valid(&tt, -1) == 0,
               "and -1 is never valid");

        /* Nothing targetable at all is -1, not slot 0. */
        for (i = 0; i < NOV_MAX_NPCS; i++) {
            tt.npcs[i].alive = 0;
        }
        expect(nov_traffic_target_cycle(&tt, -1, 1, 0) == -1,
               "an empty system yields no target");
        expect(nov_traffic_target_nearest(&tt, 0.0f, 0.0f, 1, &d) == -1,
               "and neither does the nearest search");
        nov_traffic_free(&tt);
    }

    printf("nov_test_traffic: ALL PASS\n");
    }
    return fails ? 1 : 0;
}
