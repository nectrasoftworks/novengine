/*
 * Point defence (PE FUN_0043a310).
 */
#include "nov_combat.h"
#include "nov_pd.h"
#include "nov_ship.h"
#include "nov_store.h"
#include "nov_traffic.h"
#include "nov_weap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *what)
{
    if (cond) {
        printf("ok: %s\n", what);
    } else {
        printf("FAIL: %s\n", what);
        fails++;
    }
}

static void mk_pd_weapon(nov_weapon_runtime *wr, nov_i16 guidance)
{
    memset(wr, 0, sizeof(*wr));
    wr->loaded = 1;
    wr->ammo = -1;
    wr->def.id = 133;
    wr->def.guidance = guidance;
    wr->def.reload = 5;
    wr->def.lifetime = 12;
    wr->def.speed = 1500;
    wr->def.mass_damage = 1;
    wr->def.energy_damage = 4;
    wr->def.beam_length = 200;
    wr->def.travel_px = nov_weap_travel_px(NULL, &wr->def);
}

static void mk_missile(nov_shot *s, int team)
{
    memset(s, 0, sizeof(*s));
    s->alive = 1;
    s->team = team;
    s->seeking = 1;
    s->health = 0;
}

int main(void)
{
    /* Reach. */
    {
        nov_weapon_runtime wr;
        float travel;

        mk_pd_weapon(&wr, NOV_GUIDE_PD_TURRET);
        travel = nov_weap_speed_cs(&wr.def) * nov_weap_lifetime_s(&wr.def);
        expect(travel == 180.0f && nov_pd_range(&wr.def) == 270.0f,
               "a PD turret reaches half again as far as it shoots");

        /*
         * Truncated at both stages (PE 0043a310), not rounded: travel
         * 100.9 px is 100 whole pixels, and 100 x 1.5 truncates to 150.
         */
        wr.def.travel_px = 100.9f;
        expect(nov_pd_range(&wr.def) == 150.0f,
               "the reach truncates twice, never rounding up");

        /*
         * A shot that splits into itself keeps going: SubLimit more
         * legs of its own length (the loader's self-submunition arm).
         */
        mk_pd_weapon(&wr, NOV_GUIDE_PD_TURRET);
        wr.def.sub_count = 2;
        wr.def.sub_type = wr.def.id;
        wr.def.sub_limit = 3;
        wr.def.travel_px = nov_weap_travel_px(NULL, &wr.def);
        expect(wr.def.travel_px == 720.0f && nov_pd_range(&wr.def) == 1080.0f,
               "a self-splitting shot ranges over all its legs");

        mk_pd_weapon(&wr, NOV_GUIDE_PD_BEAM);
        expect(nov_pd_range(&wr.def) == 200.0f,
               "and a PD beam reaches its BeamLength");

        mk_pd_weapon(&wr, NOV_GUIDE_TURRET);
        expect(nov_pd_pick_weapon(NULL, 0) == -1, "NULL is safe");
    }

    /* What may be shot at. */
    {
        nov_shot s;

        mk_missile(&s, NOV_TEAM_ENEMY);
        expect(nov_pd_shot_targetable(&s, NOV_TEAM_PLAYER) == 1,
               "an incoming missile is fair game");
        expect(nov_pd_shot_targetable(&s, NOV_TEAM_ENEMY) == 0,
               "our own side's is not");

        /*
         * "Works only for homing weapons" is literal: the PE requires
         * Guidance 1 before it will look at a shot at all, so a cannon
         * round cannot be shot out of the air however close it passes.
         */
        s.seeking = 0;
        expect(nov_pd_shot_targetable(&s, NOV_TEAM_PLAYER) == 0,
               "an unguided round cannot be intercepted at all");
        s.seeking = 1;

        s.weap_flags = NOV_WEAP_FLAG_NO_PD;
        expect(nov_pd_shot_targetable(&s, NOV_TEAM_PLAYER) == 0,
               "and Flags 0x0080 keeps a missile off the menu");
        s.weap_flags = 0u;

        s.alive = 0;
        expect(nov_pd_shot_targetable(&s, NOV_TEAM_PLAYER) == 0,
               "a spent shot is not a target");
    }

    /* Choosing the weapon. */
    {
        nov_combat c;

        nov_combat_init(&c);
        mk_pd_weapon(&c.weapons[2], NOV_GUIDE_PD_TURRET);
        expect(nov_pd_pick_weapon(&c, 0) == 2,
               "the mounted PD turret is found wherever it sits");

        c.weapons[2].cooldown = 1.0f;
        expect(nov_pd_pick_weapon(&c, 0) == -1,
               "not while it is reloading");
        c.weapons[2].cooldown = 0.0f;

        c.weapons[2].ammo = 0;
        expect(nov_pd_pick_weapon(&c, 0) == -1, "nor when it is empty");
        c.weapons[2].ammo = -1;

        expect(nov_pd_pick_weapon(&c, 1) == -1,
               "and not at all while cloaked");
        c.weapons[2].def.flags2 = NOV_WEAP2_FIRE_CLOAKED;
        expect(nov_pd_pick_weapon(&c, 1) == 2,
               "unless the weapon says it may be fired cloaked");

        /* An ordinary turret is not point defence. */
        nov_combat_free(&c);
        nov_combat_init(&c);
        mk_pd_weapon(&c.weapons[0], NOV_GUIDE_TURRET);
        expect(nov_pd_pick_weapon(&c, 0) == -1,
               "an ordinary turret does not do this job");
        nov_combat_free(&c);
    }

    /* The pass itself. */
    {
        nov_combat def;
        nov_combat inc;
        nov_ship_class hull;
        nov_combat *pools[2];

        nov_combat_init(&def);
        nov_combat_init(&inc);
        memset(&hull, 0, sizeof hull);
        hull.weapons[0].count = 1;
        mk_pd_weapon(&def.weapons[0], NOV_GUIDE_PD_TURRET);
        pools[0] = &def;
        pools[1] = &inc;

        mk_missile(&inc.shots[0], NOV_TEAM_ENEMY);
        inc.shots[0].x = 100.0f;
        inc.shots[0].y = 0.0f;
        inc.shot_count = 1;

        {
            int slot = -1;
            float bear = 0.0f;

            expect(nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f,
                              90.0f, 0, pools, 2, NULL, 0, &slot,
                              &bear) == 1 && slot == 0,
                   "the pass engages a missile inside its reach");
            expect(fabsf(bear - 90.0f) < 0.01f,
                   "and reports the bearing to fire on");
            expect(inc.shots[0].alive,
                   "the missile is still there until the round reaches it");
        }

        /* Out of reach, nothing happens. */
        def.weapons[0].cooldown = 0.0f;
        mk_missile(&inc.shots[0], NOV_TEAM_ENEMY);
        inc.shots[0].x = 100000.0f;
        expect(nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f, 90.0f,
                          0, pools, 2, NULL, 0, NULL,
                          NULL) == 0,
               "and ignores one it cannot reach");
        expect(inc.shots[0].alive, "which is left alone");

        /*
         * A blind spot refuses the missile as surely as it refuses a
         * ship. Nose up, missile dead astern, turret blind to the rear.
         */
        def.weapons[0].cooldown = 0.0f;
        def.weapons[0].def.flags = NOV_WEAP_FLAG_BLIND_REAR;
        mk_missile(&inc.shots[0], NOV_TEAM_ENEMY);
        inc.shots[0].x = 0.0f;
        inc.shots[0].y = 100.0f;
        expect(nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f, 0.0f, 0,
                          pools, 2, NULL, 0, NULL,
                          NULL) == 0,
               "a rear-blind turret will not engage astern");
        expect(inc.shots[0].alive, "and that missile gets through");

        /*
         * Durability, settled the way the PE settles it: the round is
         * fired, flies, and the collision callback takes "100% of mass
         * damage plus 50% of energy damage" off the target. The PE lets
         * a shot whose Durability is still above zero fly on regardless
         * and destroys it on the NEXT hit, so a Durability of one is two
         * hits. This weapon does 1 + 4/2 = 3.
         */
        def.weapons[0].def.flags = 0u;
        nov_combat_clear_shots(&def);
        nov_combat_clear_shots(&inc);
        mk_missile(&inc.shots[0], NOV_TEAM_ENEMY);
        inc.shots[0].x = 50.0f;
        inc.shots[0].health = 10;
        inc.shot_count = 1;
        {
            int guard;

            for (guard = 0; guard < 8 && inc.shots[0].alive; guard++) {
                int slot = -1;
                float bear = 0.0f;

                def.weapons[0].cooldown = 0.0f;
                if (nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f,
                               90.0f, 0, pools, 2, NULL, 0, &slot,
                               &bear) == 1) {
                    /* Put the round on the missile and let them meet. */
                    nov_shot *r = NULL;
                    int k;

                    for (k = 0; k < NOV_MAX_SHOTS; k++) {
                        if (!def.shots[k].alive) {
                            r = &def.shots[k];
                            break;
                        }
                    }
                    if (r != NULL) {
                        memset(r, 0, sizeof(*r));
                        r->alive = 1;
                        r->team = NOV_TEAM_PLAYER;
                        r->pd_round = 1;
                        r->x = inc.shots[0].x;
                        r->y = inc.shots[0].y;
                        r->mass_damage = 1;
                        r->energy_damage = 4;
                    }
                }
                (void)nov_pd_resolve(pools, 2, NULL, NULL);
                if (guard == 0) {
                    expect(inc.shots[0].alive && inc.shots[0].health == 7,
                           "a durable shot takes mass plus half the "
                           "energy and flies on");
                }
            }
            expect(!inc.shots[0].alive,
                   "and goes down once its Durability is spent");
        }

        /* Durability rides on the shot from the weapon that fired it. */
        {
            nov_weap dw;
            nov_shot ds;
            nov_combat dc;
            nov_ship_class dh;

            memset(&dw, 0, sizeof dw);
            memset(&dh, 0, sizeof dh);
            dh.weapons[0].weap_id = 1;
            dh.weapons[0].count = 1;
            nov_combat_init(&dc);
            dc.weapons[0].loaded = 1;
            dc.weapons[0].ammo = -1;
            dc.weapons[0].def.id = 1;
            dc.weapons[0].def.durability = 6;
            dc.weapons[0].def.lifetime = 30;
            dc.weapons[0].def.speed = 100;
            dc.weapons[0].def.guidance = NOV_GUIDE_HOMING;
            dc.weapons[0].def.exit_type = -1;
            (void)nov_combat_fire_aimed(&dc, &dh, NULL, 0, 0.0f, 0.0f, 0.0f,
                                        0.0f, 0.0f, NOV_TEAM_ENEMY, 0.0f, 0);
            ds = dc.shots[0];
            expect(ds.alive && ds.health == 6,
                   "a shot carries its weapon's Durability");
            nov_combat_free(&dc);
            (void)dw;
        }

        nov_combat_free(&inc);
        nov_combat_free(&def);
    }

    /*
     * The second scan: ships. Bible shïp Flags2 0x0008, "ship can be
     * fired on by point defense systems", and 129 CE hulls set it — the
     * Shuttle among them — so a point defence turret spends most of a
     * fight shooting at hulls, not missiles. The PE only reaches this
     * scan when nothing is incoming.
     */
    {
        nov_combat def;
        nov_combat inc;
        nov_ship_class hull;
        nov_ship_class tgt;
        nov_pd_ship ships[1];
        nov_combat *pools[2];
        int slot = -1;
        float bear = 0.0f;

        nov_combat_init(&def);
        nov_combat_init(&inc);
        memset(&hull, 0, sizeof hull);
        memset(&tgt, 0, sizeof tgt);
        hull.weapons[0].count = 1;
        tgt.flags2 = NOV_SHIP_FLAG2_PD_TARGET;
        mk_pd_weapon(&def.weapons[0], NOV_GUIDE_PD_TURRET);
        pools[0] = &def;
        pools[1] = &inc;

        ships[0].cls = &tgt;
        ships[0].x = 0.0f;
        ships[0].y = -80.0f; /* dead ahead of a nose-up ship */
        ships[0].alive = 1;
        ships[0].disabled = 0;
        ships[0].hostile = 1;

        expect(nov_pd_ship_targetable(&ships[0]) == 1,
               "a hull that carries the bit is fair game");

        expect(nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f, 0.0f, 0,
                          pools, 2, ships, 1, &slot, &bear) == 2 &&
                   slot == 0,
               "with nothing incoming, the turret takes the ship");
        expect(fabsf(bear) < 0.01f, "and reports the bearing to it");
        expect(def.weapons[0].cooldown == 0.0f,
               "leaving the reload to whoever fires the round");

        /* A hull without the bit is invisible to point defence. */
        tgt.flags2 = 0u;
        expect(nov_pd_ship_targetable(&ships[0]) == 0,
               "a hull without it is not");
        expect(nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f, 0.0f, 0,
                          pools, 2, ships, 1, &slot, &bear) == 0,
               "and the turret finds nothing to do");
        tgt.flags2 = NOV_SHIP_FLAG2_PD_TARGET;

        /* A hulk is left alone, and so is a friend. */
        ships[0].disabled = 1;
        expect(nov_pd_ship_targetable(&ships[0]) == 0,
               "a disabled hulk is left alone");
        ships[0].disabled = 0;
        ships[0].hostile = 0;
        expect(nov_pd_ship_targetable(&ships[0]) == 0,
               "and so is anyone we are not fighting");
        ships[0].hostile = 1;

        /*
         * A missile always comes first. With both in reach the missile
         * is the one reported, and the ship is not.
         */
        nov_combat_clear_shots(&inc);
        mk_missile(&inc.shots[0], NOV_TEAM_ENEMY);
        inc.shots[0].x = 0.0f;
        inc.shots[0].y = -40.0f;
        inc.shot_count = 1;
        slot = -1;
        bear = 999.0f;
        def.weapons[0].cooldown = 0.0f;
        expect(nov_pd_run(&def, &hull, NOV_TEAM_PLAYER, 0.0f, 0.0f, 0.0f, 0,
                          pools, 2, ships, 1, &slot, &bear) == 1,
               "an incoming missile comes before any ship");
        expect(fabsf(bear) < 0.01f,
               "and the bearing is the missile's, not the ship's");

        /*
         * A confused missile — PE shot +0x30, a guided weapon that lost
         * its lock to sensor interference — is left alone. It is no
         * longer coming for anybody, so nobody spends a round on it.
         */
        inc.shots[0].confused = 1;
        expect(nov_pd_shot_targetable(&inc.shots[0], NOV_TEAM_PLAYER) == 0,
               "a missile confused by interference is not worth a round");

        nov_combat_free(&inc);
        nov_combat_free(&def);
    }

    /*
     * The round in flight. LAB_00438630 fires only against the
     * homing-shot category, so a point-defence round passes straight
     * through anything else — and is spent whether or not the missile
     * dies of it.
     */
    {
        nov_combat a;
        nov_combat b;
        nov_combat *pools[2];

        nov_combat_init(&a);
        nov_combat_init(&b);
        pools[0] = &a;
        pools[1] = &b;

        a.shots[0].alive = 1;
        a.shots[0].team = NOV_TEAM_PLAYER;
        a.shots[0].pd_round = 1;
        a.shots[0].x = 0.0f;
        a.shots[0].y = 0.0f;
        a.shots[0].mass_damage = 1;
        a.shots[0].energy_damage = 4;

        mk_missile(&b.shots[0], NOV_TEAM_ENEMY);
        b.shots[0].x = 3.0f;
        b.shots[0].y = 4.0f; /* five away, inside the radius */

        expect(nov_pd_resolve(pools, 2, NULL, NULL) == 1, "the round takes the missile");
        expect(!b.shots[0].alive, "which is destroyed");
        expect(!a.shots[0].alive, "and the round is spent");

        /* Out of reach it flies on. */
        a.shots[0].alive = 1;
        a.shots[0].x = 0.0f;
        a.shots[0].y = 0.0f;
        mk_missile(&b.shots[0], NOV_TEAM_ENEMY);
        b.shots[0].x = 40.0f;
        expect(nov_pd_resolve(pools, 2, NULL, NULL) == 0, "a near miss is a miss");
        expect(a.shots[0].alive && b.shots[0].alive, "and both fly on");

        /* An unguided shot is not something point defence can hit. */
        b.shots[0].x = 0.0f;
        b.shots[0].seeking = 0;
        expect(nov_pd_resolve(pools, 2, NULL, NULL) == 0,
               "a round passes straight through an unguided shot");
        expect(a.shots[0].alive, "without being spent on it");

        nov_combat_free(&b);
        nov_combat_free(&a);
    }

    /*
     * Cloaking, and the reason it belongs next to the weapons: PE
     * FUN_00468990 refuses every weapon that is not marked Flags2 0x4000
     * while the ship is hidden. Four CE weapons carry the bit.
     */
    {
        nov_combat c;
        nov_ship_class hull;
        int n;

        memset(&hull, 0, sizeof hull);
        hull.weapons[0].weap_id = 1;
        hull.weapons[0].count = 1;
        nov_combat_init(&c);
        c.weapons[0].loaded = 1;
        c.weapons[0].ammo = -1;
        c.weapons[0].def.id = 1;
        c.weapons[0].def.lifetime = 30;
        c.weapons[0].def.speed = 100;
        c.weapons[0].def.guidance = -1;
        c.weapons[0].def.exit_type = -1;

        n = nov_combat_fire_aimed(&c, &hull, NULL, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, NOV_TEAM_PLAYER, 0.0f, 0);
        expect(n == 1, "an uncloaked ship fires normally");

        nov_combat_set_cloaked(&c, 1);
        c.weapons[0].cooldown = 0.0f;
        expect(nov_combat_fire_aimed(&c, &hull, NULL, 0, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, NOV_TEAM_PLAYER, 0.0f,
                                     0) == 0,
               "a cloaked one cannot fire at all");

        c.weapons[0].def.flags2 = NOV_WEAP2_FIRE_CLOAKED;
        expect(nov_combat_fire_aimed(&c, &hull, NULL, 0, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, NOV_TEAM_PLAYER, 0.0f,
                                     0) == 1,
               "unless the weapon is one that may be fired cloaked");
        nov_combat_free(&c);
    }

    /*
     * The cloak level itself. It runs 0..32 and hides the ship late on
     * the way in and early on the way out — >24 while engaging, >8 while
     * fading, >=16 otherwise — so decloaking to shoot costs real time.
     */
    {
        nov_player_vitals v;

        expect(nov_cloak_level_hides(32.0f, 1) == 1, "fully up hides");
        expect(nov_cloak_level_hides(20.0f, 1) == 1,
               "and so does twenty on the way in, by the >16 rule");
        expect(nov_cloak_level_hides(16.0f, 1) == 0,
               "sixteen exactly does not — every threshold is strict");
        expect(nov_cloak_level_hides(12.0f, 1) == 0,
               "but twelve on the way in does not");
        expect(nov_cloak_level_hides(12.0f, -1) == 1,
               "while twelve on the way out still does");
        expect(nov_cloak_level_hides(4.0f, -1) == 0, "and four does not");

        /* The drains, and the refusal to engage without the shields. */
        memset(&v, 0, sizeof v);
        v.has_cloak = 1;
        v.cloak_want = 1;
        v.cloak = 32.0f;
        v.cloak_shield_drain = 2;
        v.shields = 10.0f;
        v.fuel = 300;
        nov_player_cloak_step(&v, 1.0f);
        expect(v.shields == 8.0f, "a shield cloak costs its nibble a second");

        v.shields = 1.0f;
        v.cloak_want = 1;
        nov_player_cloak_step(&v, 0.1f);
        expect(v.cloak_want == 0 && v.cloak_dir == -1,
               "and gives up when the shields will not cover it");

        memset(&v, 0, sizeof v);
        v.has_cloak = 1;
        v.cloak_want = 1;
        v.cloak = 32.0f;
        v.cloak_fuel_drain = 4;
        v.fuel = 10;
        nov_player_cloak_step(&v, 1.0f);
        expect(v.fuel == 6, "a fuel cloak costs its nibble a second too");

        /*
         * The behaviour bits, which in CE are the whole character of a
         * cloak: not one of the six stock devices drains fuel, and every
         * one of them sets at least one of these.
         *
         * 0x0004, "immediately drops shields on activation" — the Fed
         * and Rebel devices, which is why they are free to run.
         */
        memset(&v, 0, sizeof v);
        v.has_cloak = 1;
        v.cloak_mod_val = 0x000e; /* the Fed Cloaking Device */
        v.shields = 40.0f;
        v.cloak_want = 1;
        nov_player_cloak_step(&v, 0.1f);
        expect(v.shields == 0.0f,
               "a Fed cloak takes the shields with it on the way up");

        /* And only once — coming up further does not charge again. */
        v.shields = 5.0f;
        nov_player_cloak_step(&v, 0.1f);
        expect(v.shields == 5.0f, "and charges for it only once");

        /*
         * 0x0008, "cloak deactivates when ship takes damage". Four of
         * the six say so, both Cloaking Organs among them.
         */
        v.cloak = 32.0f;
        v.cloak_took_hit = 1;
        nov_player_cloak_step(&v, 0.1f);
        expect(v.cloak_want == 0 && v.cloak_dir == -1,
               "and a hit shakes it loose again");
        expect(v.cloak_took_hit == 0, "the mark being spent when read");

        /* A device without the bit rides the hit out. */
        memset(&v, 0, sizeof v);
        v.has_cloak = 1;
        v.cloak_mod_val = 0x0002; /* the Wraith device: radar only */
        v.cloak = 32.0f;
        v.cloak_want = 1;
        v.cloak_took_hit = 1;
        nov_player_cloak_step(&v, 0.1f);
        expect(v.cloak_want == 1, "one without the bit rides the hit out");
        expect(v.shields == 0.0f,
               "and takes no shields on the way up either");

        /* No device, no cloak, whatever the pilot asks for. */
        memset(&v, 0, sizeof v);
        v.cloak_want = 1;
        v.cloak = 32.0f;
        nov_player_cloak_step(&v, 1.0f);
        expect(nov_player_cloaked(&v) == 0 && v.cloak == 0.0f,
               "without a device there is nothing to engage");
    }

    /*
     * The area cloak, ModVal 0x1000: "ships in formation with a ship
     * carrying this cloaking device will also be cloaked". They go under
     * without a device of their own and without paying anybody's drain,
     * which is the whole point of it.
     */
    {
        nov_traffic t;

        nov_traffic_init(&t);
        t.npcs[0].alive = 1;
        t.npcs[0].role = 1; /* an escort */
        t.npcs[0].has_cloak = 0;
        t.npcs[0].cloak = 0.0f;
        t.npcs[0].cloak_forced = 1;
        t.npcs[0].parent = -1;
        t.npcs[0].shields = 0.0f; /* and with nothing to pay a drain with */

        nov_traffic_step_v(&t, 1.0f, 4000.0f, 4000.0f, 0.0f, 0.0f, 0.0f,
                           0.0f, 0.0f, NULL);
        expect(t.npcs[0].cloak > 0.0f,
               "an escort under an area cloak comes up without a device");
        expect(t.npcs[0].cloak_dir == 1, "and is on the way in");
        expect(nov_npc_cloaked(&t.npcs[0]) == 1,
               "and counts as hidden, hardware or no hardware");

        /* Take the area cloak away and it fades again. */
        t.npcs[0].cloak_forced = 0;
        nov_traffic_step_v(&t, 1.0f, 4000.0f, 4000.0f, 0.0f, 0.0f, 0.0f,
                           0.0f, 0.0f, NULL);
        expect(t.npcs[0].cloak == 0.0f && t.npcs[0].cloak_dir == -1,
               "and drops again the moment it is withdrawn");
        expect(nov_npc_cloaked(&t.npcs[0]) == 0, "back in plain sight");

        nov_traffic_free(&t);
    }

    printf("\nnov_test_pd: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
