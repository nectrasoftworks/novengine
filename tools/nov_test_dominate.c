/*
 * Planetary domination — PE FUN_00480030 option 3 and the defender launch
 * FUN_00421fd0.
 */
#include "nov_dominate.h"
#include "nov_port.h"
#include "nov_save.h"
#include "nov_store.h"
#include "nov_syst.h"
#include "nov_world.h"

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

/* A stellar with a plain (non-wave) defence fleet. */
static void plain(nov_spob *sp, int count)
{
    memset(sp, 0, sizeof(*sp));
    sp->id = 200;
    sp->defense_dude = 200;
    sp->def_count = (nov_i16)count;
    sp->min_status = -32767;
    sp->tribute = 5000;
}

int main(void)
{
    const int RICH = NOV_DOM_MIN_RATING;

    /* The wave decode, straight from the Bible's two worked examples. */
    {
        nov_spob sp;

        plain(&sp, 1082);
        expect(nov_spob_def_fleet(&sp) == 8,
               "DefCount 1082 is eight ships in total");
        expect(nov_spob_def_wave(&sp) == 2,
               "DefCount 1082 launches two at a time");

        plain(&sp, 2005);
        expect(nov_spob_def_fleet(&sp) == 100,
               "DefCount 2005 is a hundred ships in total");
        expect(nov_spob_def_wave(&sp) == 5,
               "DefCount 2005 launches five at a time");

        plain(&sp, 6);
        expect(nov_spob_def_fleet(&sp) == 6 && nov_spob_def_wave(&sp) == 6,
               "below 1001 the whole fleet scrambles at once");

        plain(&sp, -1);
        expect(nov_spob_def_fleet(&sp) <= 0,
               "DefCount -1 is no defence fleet at all");
    }

    /* Too weak to be taken seriously. */
    {
        nov_spob sp;
        nov_dom_state st;
        int launch = -1;

        plain(&sp, 4);
        nov_dom_init(&st, &sp);
        expect(nov_dom_demand(&st, &sp, RICH - 1, 0, &launch) ==
                   NOV_DOM_TOO_WEAK,
               "a combat rating below 12800 is laughed at");
        expect(launch == 0 && st.fleet_left == 4,
               "and costs the stellar nothing");
        expect(nov_dom_demand(&st, &sp, RICH, 0, &launch) == NOV_DOM_DEFIANT,
               "exactly 12800 is enough to be taken seriously");
    }

    /* The full one-wave exchange. */
    {
        nov_spob sp;
        nov_dom_state st;
        int launch = 0;

        plain(&sp, 4);
        nov_dom_init(&st, &sp);
        expect(!st.dominated, "a stellar starts undominated");

        expect(nov_dom_demand(&st, &sp, RICH, 0, &launch) == NOV_DOM_DEFIANT,
               "the first demand is refused");
        expect(launch == 4, "and scrambles the whole fleet");
        expect(st.fleet_left == 0, "which empties the hangar");

        /* While its ships are alive the stellar just refuses again. */
        expect(nov_dom_demand(&st, &sp, RICH, 1, &launch) == NOV_DOM_WAVE_OUT,
               "demanding again while the wave is up is refused");
        expect(launch == 0, "without launching anything more");

        /* Kill them, and it has nothing left. */
        expect(nov_dom_demand(&st, &sp, RICH, 0, &launch) == NOV_DOM_SURRENDER,
               "with the fleet dead the stellar surrenders");
        expect(st.dominated, "and is dominated");

        expect(nov_dom_demand(&st, &sp, RICH, 0, &launch) == NOV_DOM_RELEASED,
               "a further demand releases it");
        expect(!st.dominated, "so it is no longer held");
        expect(st.fleet_left == 4, "and its defence fleet is restored");
    }

    /* Waves drain one at a time, and only when the sky is clear. */
    {
        nov_spob sp;
        nov_dom_state st;
        int launch = 0;
        int rounds = 0;

        plain(&sp, 1082); /* four waves of two */
        nov_dom_init(&st, &sp);
        expect(st.fleet_left == 8, "the fleet starts at eight");

        while (nov_dom_demand(&st, &sp, RICH, 0, &launch) == NOV_DOM_DEFIANT) {
            expect(launch == 2, "each wave is two ships");
            rounds++;
            if (rounds > 10) {
                break;
            }
        }
        expect(rounds == 4, "eight ships take exactly four waves");
        expect(st.dominated, "and then it surrenders");
    }

    /* A stellar with no defence at all folds on the first demand. */
    {
        nov_spob sp;
        nov_dom_state st;
        int launch = -1;

        plain(&sp, 0);
        nov_dom_init(&st, &sp);
        expect(nov_dom_demand(&st, &sp, RICH, 0, &launch) ==
                   NOV_DOM_SURRENDER,
               "an undefended stellar surrenders at once");
        expect(launch == 0, "with nothing launched");
    }

    /* Flags2 0x0020 — always dominated. */
    {
        nov_spob sp;
        nov_dom_state st;
        int launch = -1;

        plain(&sp, 4);
        sp.flags2 |= NOV_SPOB2_ALWAYS_DOM;
        nov_dom_init(&st, &sp);
        expect(st.dominated, "an always-dominated stellar starts held");
        expect(nov_dom_demand(&st, &sp, RICH, 0, &launch) == NOV_DOM_NONE,
               "and the demand branch does nothing");
        expect(st.dominated, "so it cannot be released either");
    }

    /* The legal-record penalty. */
    {
        nov_spob sp;
        int out = 0;

        plain(&sp, 4);
        sp.min_status = 200;
        expect(nov_dom_status_penalty(&sp, 500, &out) == 1 && out == 199,
               "a demand drops you just under MinStatus");
        expect(nov_dom_status_penalty(&sp, 100, &out) == 0,
               "but never raises a record that is already lower");

        sp.min_status = -32767;
        expect(nov_dom_status_penalty(&sp, 500, &out) == 0,
               "MinStatus -32767 (ignored) carries no penalty");
        sp.min_status = 32767;
        expect(nov_dom_status_penalty(&sp, 500, &out) == 0,
               "MinStatus 32767 (never land) carries no penalty");
    }

    /* Tribute. */
    {
        nov_spob sp;

        plain(&sp, 4);
        sp.tribute = 2500;
        expect(nov_dom_tribute(&sp) == 2500, "tribute is the authored value");
        sp.tribute = -5;
        expect(nov_dom_tribute(&sp) == 0, "a negative payout is nothing");
    }


    /* Stellar weapon gating — PE 0042d890 plus the predicate 004629e0. */
    {
        nov_stellar st;

        memset(&st, 0, sizeof(st));
        st.valid = 1;
        st.has_weapon = 1;
        plain(&st.spob, 4);
        nov_dom_init(&st.dom, &st.spob);

        expect(nov_stellar_can_fire(&st),
               "an armed, undominated stellar will fire");

        st.dom.dominated = 1;
        expect(!nov_stellar_can_fire(&st),
               "a stellar you hold never fires on you");
        st.dom.dominated = 0;

        st.destroyed = 1;
        expect(!nov_stellar_can_fire(&st), "nor does a destroyed one");
        st.destroyed = 0;

        st.has_weapon = 0;
        expect(!nov_stellar_can_fire(&st), "nor one with no weapon");
        st.has_weapon = 1;

        /* Flags2 0x0200 holds fire until a demand provokes it. */
        st.spob.flags2 |= NOV_SPOB2_WEAP_PROVOKED;
        expect(!nov_stellar_can_fire(&st),
               "a provoked-only weapon holds fire until challenged");
        {
            int launch = 0;
            (void)nov_dom_demand(&st.dom, &st.spob, NOV_DOM_MIN_RATING, 0,
                                 &launch);
        }
        expect(st.dom.provoked, "demanding tribute provokes the stellar");
        expect(nov_stellar_can_fire(&st), "and then it opens fire");
    }

    /* Flags2 0x0080 inverts which state animates. */
    {
        nov_stellar st;

        memset(&st, 0, sizeof(st));
        st.valid = 1;
        expect(nov_stellar_animates(&st),
               "a live stellar animates by default");
        st.destroyed = 1;
        expect(!nov_stellar_animates(&st), "and a destroyed one is static");

        st.spob.flags2 |= NOV_SPOB2_ANIM_DEAD;
        expect(nov_stellar_animates(&st),
               "Flags2 0x0080 animates it while destroyed");
        st.destroyed = 0;
        expect(!nov_stellar_animates(&st), "and freezes it while alive");
    }

    /* Flags1 0x80 — landable only once destroyed. */
    {
        nov_spob sp;

        memset(&sp, 0, sizeof(sp));
        sp.flags1 = NOV_SPOB_CAN_LAND;
        expect(nov_spob_can_land_state(&sp, 0),
               "an ordinary stellar is landable intact");

        /*
         * The other half of the equality (PE FUN_0046e3f0): destroy an
         * ordinary stellar and you cannot land on it either. You blew up
         * the spaceport.
         */
        expect(!nov_spob_can_land_state(&sp, 1),
               "and not once you have destroyed it");

        sp.flags1 |= NOV_SPOB_LAND_IF_DEAD;
        expect(!nov_spob_can_land_state(&sp, 0),
               "Flags1 0x80 refuses landing while it stands");
        expect(nov_spob_can_land_state(&sp, 1),
               "and allows it once destroyed");

        /* A gate is never a port, whichever state it is in. */
        sp.flags1 = NOV_SPOB_CAN_LAND;
        expect(nov_spob_is_port_state(&sp, 0),
               "an intact ordinary stellar counts as a port");
        sp.flags2 = NOV_SPOB2_HYPERGATE;
        expect(!nov_spob_is_port_state(&sp, 0),
               "a hypergate does not, though it is landable");
        sp.flags2 = NOV_SPOB2_WORMHOLE;
        expect(!nov_spob_is_port_state(&sp, 0),
               "nor does a wormhole");
    }


    /*
     * Stellar gravity — PE StellarGravityStep 0043adb0 and the pull
     * helper 0046e2f0. No CE stellar sets Gravity, so this is the only
     * coverage it gets.
     */
    {
        nov_world w;
        float vx;
        float vy;

        memset(&w, 0, sizeof(w));
        w.stellar_count = 1;
        w.stellars[0].valid = 1;
        w.stellars[0].wx = 0.0f;
        w.stellars[0].wy = 0.0f;

        /* Gravity 0 is the CE case: nothing happens at all. */
        vx = vy = 0.0f;
        w.stellars[0].spob.gravity = 0;
        expect(nov_world_gravity_step(&w, 500.0f, 0.0f, &vx, &vy, 1.0f, 0) ==
                   0,
               "a stellar with no Gravity never pulls");
        expect(vx == 0.0f && vy == 0.0f, "and leaves velocity alone");

        /* Positive Gravity pulls toward the stellar. */
        vx = vy = 0.0f;
        w.stellars[0].spob.gravity = 100;
        expect(nov_world_gravity_step(&w, 500.0f, 0.0f, &vx, &vy, 1.0f, 0) ==
                   1,
               "positive Gravity pulls");
        expect(vx < 0.0f, "a ship to the right is pulled left, toward it");
        expect(vy == 0.0f, "and not sideways");

        /* Negative Gravity pushes. */
        vx = vy = 0.0f;
        w.stellars[0].spob.gravity = -100;
        (void)nov_world_gravity_step(&w, 500.0f, 0.0f, &vx, &vy, 1.0f, 0);
        expect(vx > 0.0f, "negative Gravity pushes away");

        /* Inverse-square: half the distance is four times the pull. */
        {
            float near_v = 0.0f;
            float far_v = 0.0f;
            float ignore = 0.0f;

            /*
             * Outside the floor. The PE clamps the SCALED square at 30,
             * which is 548 px, so a test at 250 and 500 px would compare
             * two clamped values and pass whatever the exponent was.
             */
            w.stellars[0].spob.gravity = 100;
            (void)nov_world_gravity_step(&w, 2000.0f, 0.0f, &near_v, &ignore,
                                         1.0f, 0);
            ignore = 0.0f;
            (void)nov_world_gravity_step(&w, 4000.0f, 0.0f, &far_v, &ignore,
                                         1.0f, 0);
            /* Both negative; compare magnitudes. */
            expect(-near_v > -far_v * 3.5f && -near_v < -far_v * 4.5f,
                   "the pull is inverse-square in distance");

            /* Inside the floor it stops growing, which is what the floor
             * is for: a ship that drifts onto a stellar is held, not
             * slingshotted. */
            near_v = far_v = ignore = 0.0f;
            (void)nov_world_gravity_step(&w, 100.0f, 0.0f, &near_v, &ignore,
                                         1.0f, 0);
            ignore = 0.0f;
            (void)nov_world_gravity_step(&w, 400.0f, 0.0f, &far_v, &ignore,
                                         1.0f, 0);
            expect(near_v == far_v,
                   "and flat inside the 548 px floor the PE clamps at");
        }

        /* The minimum-distance clamp keeps it finite at the centre. */
        vx = vy = 0.0f;
        (void)nov_world_gravity_step(&w, 0.0f, 0.0f, &vx, &vy, 1.0f, 0);
        expect(vx == 0.0f && vy == 0.0f,
               "a ship exactly on the stellar is not flung anywhere");

        /* Exemption. */
        vx = vy = 0.0f;
        expect(nov_world_gravity_step(&w, 500.0f, 0.0f, &vx, &vy, 1.0f, 1) ==
                   0,
               "an exempt ship is skipped entirely");
        expect(vx == 0.0f, "and keeps its velocity");

        expect(nov_world_grav_exempt(0, 1, 0),
               "an inertialess ship is exempt");
        expect(nov_world_grav_exempt(0, 0, 1),
               "and so is one with ModType 41 gravity resistance");
        expect(!nov_world_grav_exempt(0, 0, 0), "an ordinary ship is not");
        /*
         * Arm 1 of FUN_0046e120: a hull carrying shïp +0x726 bit 0x20 is
         * exempt outright, before the inertialess test and before the
         * outfit scan. No shipped hull sets it, so this is plug-in-only
         * — but it is the arm the PE tries first.
         */
        expect(nov_world_grav_exempt(1, 0, 0),
               "the hull flag alone exempts a class");
        expect(nov_world_grav_exempt(1, 0, 0) &&
                   nov_world_grav_exempt(0, 1, 0) &&
                   nov_world_grav_exempt(0, 0, 1),
               "and each of the three exempting arms stands alone");
    }

    /* Real CE data: the tribute default must have been expanded at parse. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type t;
        size_t i;
        int defended = 0;
        int waved = 0;
        int expanded = 0;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK &&
            nov_type_parse("spob", &t) == NOV_OK) {
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_spob sp;

                if (!nov_type_eq(&r->type, &t)) {
                    continue;
                }
                d = nov_store_data(&st, r, &len);
                if (d == NULL ||
                    nov_spob_parse(&sp, r->id, r->name, d, (size_t)len) !=
                        NOV_OK) {
                    continue;
                }
                if (sp.defense_dude >= 128 && nov_spob_def_fleet(&sp) > 0) {
                    defended++;
                }
                if (sp.def_count > 1000) {
                    waved++;
                }
                if (sp.tech_level > 0 &&
                    sp.tribute == (nov_i16)(sp.tech_level * 1000)) {
                    expanded++;
                }
            }
            printf("CE: %d defended stellars, %d launch in waves, "
                   "%d take the default tribute\n",
                   defended, waved, expanded);
            expect(defended > 0, "CE ships stellars with defence fleets");
            expect(waved > 0, "and some of them launch in waves");
            expect(expanded > 0,
                   "and some take the 1000 x TechLevel default tribute");
        }
    }

    /*
     * The thinned fleet is persistent (PE spöb +0x466): survivors ride
     * the pilot, override a rebuilt world, regrow at 1/450 per day
     * while dominated, and round-trip the v9 save tail.
     */
    {
        nov_ship_class hull;
        nov_pilot p;
        nov_save_blob blob;

        memset(&hull, 0, sizeof(hull));
        nov_pilot_init(&p, &hull, 0);
        expect(nov_pilot_def_left(&p, 200) == -1,
               "a fresh pilot has every fleet at authored strength");
        nov_pilot_set_def_left(&p, 200, 3);
        nov_pilot_set_def_left(&p, 900, 0);
        expect(nov_pilot_def_left(&p, 200) == 3 &&
                   nov_pilot_def_left(&p, 900) == 0,
               "thinned counts stick by spöb id");
        expect(nov_pilot_def_left(&p, 5000) == -1,
               "an out-of-range id reads authored");

        memset(&blob, 0, sizeof(blob));
        nov_save_pack_defense(&blob, &p);
        expect(blob.def_count == 2, "pack keeps only thinned fleets");
        nov_pilot_set_def_left(&p, 200, -1);
        nov_pilot_set_def_left(&p, 900, -1);
        nov_save_unpack_defense(&blob, &p);
        expect(nov_pilot_def_left(&p, 200) == 3 &&
                   nov_pilot_def_left(&p, 900) == 0,
               "v9 tail round-trips the survivors");
    }

    /*
     * Reinforcement timing: disk +0x198 is ReinfTime (frames to
     * arrival), +0x19a ReinfIntrval (days to regenerate) — the CE data
     * uses 300..900 and 1..9 respectively, which settles the order.
     * The day countdown persists on the pilot and rides the v10 tail.
     */
    {
        nov_u8 blob[0x19c];
        nov_syst sy;
        nov_ship_class hull;
        nov_pilot p;
        nov_save_blob sv;

        memset(blob, 0, sizeof(blob));
        blob[0x196] = 0x00;
        blob[0x197] = 0xc8; /* ReinfFleet 200 */
        blob[0x198] = 0x01;
        blob[0x199] = 0xc2; /* ReinfTime 450 frames */
        blob[0x19b] = 0x03; /* ReinfIntrval 3 days */
        expect(nov_syst_parse(&sy, 128, "fixture", blob, sizeof(blob)) == 0,
               "syst reinforcement fixture parses");
        expect(sy.reinforce_fleet == 200 && sy.reinforce_time == 450 &&
                   sy.reinforce_interval == 3,
               "ReinfTime and ReinfIntrval split correctly");

        memset(&hull, 0, sizeof(hull));
        nov_pilot_init(&p, &hull, 0);
        p.reinf_days[128 - 128] = 3;
        p.reinf_days[700] = 1;
        memset(&sv, 0, sizeof(sv));
        nov_save_pack_reinf(&sv, &p);
        expect(sv.reinf_count == 2, "pack keeps only counting systems");
        memset(p.reinf_days, 0, sizeof(p.reinf_days));
        nov_save_unpack_reinf(&sv, &p);
        expect(p.reinf_days[0] == 3 && p.reinf_days[700] == 1,
               "v10 tail round-trips the countdowns");
    }


    /*
     * FUN_0046e3f0 is two tests and no more — CanLand, and destroyed
     * equalling the LAND_IF_DEAD bit. It has no uninhabited term and no
     * transit term, and TryLandOrDock adds neither, so an uninhabited
     * stellar that sets CanLand is landable. 61 of the 411 shipped
     * stellars are in exactly that state (Reflex-ion, Neo New York,
     * Spica, Pan and 57 more, all Flags1 0x21) and were all refused.
     */
    {
        nov_spob u;

        memset(&u, 0, sizeof(u));
        u.flags1 = NOV_SPOB_CAN_LAND | NOV_SPOB_UNINHABITED;
        expect(nov_spob_can_land_state(&u, 0),
               "an uninhabited stellar that sets CanLand is landable");
        expect(nov_spob_is_port_state(&u, 0),
               "and counts as a port, the PE having no uninhabited term");

        /* The destroyed equality is still both ways round. */
        u.flags1 = NOV_SPOB_CAN_LAND;
        expect(nov_spob_can_land_state(&u, 0), "intact ordinary stellar lands");
        expect(!nov_spob_can_land_state(&u, 1), "and a destroyed one does not");
        u.flags1 = NOV_SPOB_CAN_LAND | NOV_SPOB_LAND_IF_DEAD;
        expect(!nov_spob_can_land_state(&u, 0), "land-if-dead intact does not");
        expect(nov_spob_can_land_state(&u, 1), "and destroyed does");

        /* is_port still drops transit bodies; can_land_state does not. */
        u.flags1 = NOV_SPOB_CAN_LAND;
        u.flags2 = NOV_SPOB2_HYPERGATE;
        expect(nov_spob_can_land_state(&u, 0),
               "a hypergate passes the CanLand test itself");
        expect(!nov_spob_is_port_state(&u, 0), "but is not a port");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
