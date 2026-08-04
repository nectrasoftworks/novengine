/*
 * Unit tests for nov_npc_ai_think — hostile traffic + escort wingman fight.
 */
#include "nov_traffic.h"

#include <math.h>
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

static void setup_npc(nov_npc *n, int fof, float armor, float max_a, float courage)
{
    memset(n, 0, sizeof(*n));
    n->alive = 1;
    n->fof = fof;
    n->armor = armor;
    n->max_armor = max_a;
    n->courage = courage;
    n->aggro_range = 900.0f;
    n->fire_range = 650.0f;
    n->ai_state = NOV_AI_CRUISE;
    n->role = 0;
}

int main(void)
{
    nov_npc n;
    nov_traffic t;
    float d = 0.0f;
    int hi;

    fails = 0;

    /* Hostile vs player */
    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    nov_npc_ai_think(&n, 400.0f, 1, 0);
    expect(n.ai_state == NOV_AI_ENGAGE, "hostile near player engages");

    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    nov_npc_ai_think(&n, 100.0f, 1, 0);
    expect(n.ai_state == NOV_AI_CRUISE, "friendly traffic stays cruise vs player");

    /* Wingman (escort) engages hostiles — campaign-playable #4 */
    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    n.role = 1;
    nov_npc_ai_think(&n, 300.0f, 1, 1);
    expect(n.ai_state == NOV_AI_ENGAGE, "escort engages nearby hostile");

    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    n.role = 1;
    nov_npc_ai_think(&n, 300.0f, 0, 1);
    expect(n.ai_state == NOV_AI_CRUISE, "escort cruises with no hostile");

    setup_npc(&n, NOV_FOF_HOSTILE, 20.0f, 100.0f, 0.35f);
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 200.0f, 1, 0);
    expect(n.ai_state == NOV_AI_FLEE, "low armor flees");

    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 2000.0f, 1, 0);
    expect(n.ai_state == NOV_AI_CRUISE, "leaves aggro to cruise");

    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    n.body.x = 0;
    n.body.y = 0;
    n.body.heading_deg = 90.0f;
    {
        float e = nov_npc_heading_err(&n, 100.0f, 0.0f);
        expect(fabsf(e) < 1.0f, "heading err ~0 when facing +x target at 90deg");
    }

    /* nearest hostile + step fires player-team shot from escort */
    nov_traffic_init(&t);
    memset(&t.npcs[0], 0, sizeof(t.npcs[0]));
    memset(&t.npcs[1], 0, sizeof(t.npcs[1]));
    /* escort */
    t.npcs[0].alive = 1;
    t.npcs[0].role = 1;
    t.npcs[0].fof = NOV_FOF_FRIENDLY;
    t.npcs[0].body.x = 0;
    t.npcs[0].body.y = 0;
    t.npcs[0].body.heading_deg = 90.0f;
    t.npcs[0].aggro_range = 900.0f;
    t.npcs[0].fire_range = 650.0f;
    t.npcs[0].armor = 100.0f;
    t.npcs[0].max_armor = 100.0f;
    t.npcs[0].courage = 0.2f;
    t.npcs[0].combat.primary = 0;
    t.npcs[0].combat.weapons[0].loaded = 1;
    t.npcs[0].combat.weapons[0].def.id = 300;
    t.npcs[0].combat.weapons[0].def.speed = 400; /* 4 px/frame *100 */
    t.npcs[0].combat.weapons[0].def.reload = 5;
    t.npcs[0].combat.weapons[0].def.lifetime = 30;
    t.npcs[0].combat.weapons[0].def.guidance = -1; /* unguided projectile */
    /* Bible AmmoType -1: unlimited (hand-built pool, so state it). */
    t.npcs[0].combat.weapons[0].def.ammo_type = -1;
    t.npcs[0].combat.weapons[0].ammo = -1;
    t.npcs[0].combat.weapons[0].def.mass_damage = 15;
    t.npcs[0].combat.weapons[0].def.energy_damage = 0;
    t.npcs[0].combat.weapons[0].cooldown = 0;
    t.npcs[0].cls.weapons[0].weap_id = 300;
    t.npcs[0].cls.weapons[0].count = 1;
    t.npcs[0].cls.weapon_count = 1;
    /* hostile close enough that muzzle spawn at escort (0,0) is inside radius */
    t.npcs[1].alive = 1;
    t.npcs[1].role = 0;
    t.npcs[1].fof = NOV_FOF_HOSTILE;
    t.npcs[1].body.x = 12.0f;
    t.npcs[1].body.y = 0.0f;
    t.npcs[1].armor = 50.0f;
    t.npcs[1].max_armor = 50.0f;
    t.npcs[1].shields = 0.0f;
    t.npcs[1].radius = 20.0f;

    hi = nov_traffic_nearest_hostile(&t, 0, &d);
    expect(hi == 1, "nearest hostile is index 1");
    expect(d > 10.0f && d < 15.0f, "hostile dist ~12");

    /*
     * The player flies outside the NPC pool, so its queries come in by
     * position with no slot to exclude. Hails, turret aim and seeker
     * lock-on all ride this path.
     */
    {
        float pd = 0.0f;
        int pi = nov_traffic_nearest_hostile_at(&t, 0.0f, 0.0f, -1, &pd);
        expect(pi == 1, "player-position query finds the hostile");
        expect(pd > 10.0f && pd < 15.0f, "player-position dist ~12");

        /* Cloaked ships stay untargetable on the position path too. */
        t.npcs[1].has_cloak = 1;
        t.npcs[1].cloak = 32.0f;
        t.npcs[1].cloak_dir = 1;
        expect(nov_traffic_nearest_hostile_at(&t, 0.0f, 0.0f, -1, NULL) == -1,
               "cloaked hostile is not targetable from a position");
        t.npcs[1].has_cloak = 0;
        t.npcs[1].cloak = 0.0f;
        t.npcs[1].cloak_dir = 0;
    }

    nov_npc_ai_think(&t.npcs[0], d, 1, 1);
    expect(t.npcs[0].ai_state == NOV_AI_ENGAGE, "escort AI ENGAGE on hostile");

    /*
     * Real fight path: escort combat pool fires NOV_TEAM_PLAYER; apply_hits
     * must include escort pools so hostile armor drops (campaign-playable #4).
     * Fire via shipped nov_combat_fire at escort muzzle (near hostile at x=12).
     */
    {
        int si;
        int player_team_shots = 0;
        int hits;
        int nfire;
        float armor_before;
        nov_combat empty_player;

        nov_combat_init(&empty_player);
        armor_before = t.npcs[1].armor;
        /* Keep hostile parked for hit test (no cruise wrap). */
        t.npcs[1].body.x = 12.0f;
        t.npcs[1].body.y = 0.0f;
        t.npcs[1].body.vx = 0.0f;
        t.npcs[1].body.vy = 0.0f;
        t.npcs[1].ai_state = NOV_AI_HOLD;

        nfire = nov_combat_fire(&t.npcs[0].combat, &t.npcs[0].cls, NULL,
                                0, t.npcs[0].body.x, t.npcs[0].body.y,
                                t.npcs[0].body.heading_deg, 0.0f, 0.0f,
                                NOV_TEAM_PLAYER);
        expect(nfire > 0, "escort combat_fire spawned shot");
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (t.npcs[0].combat.shots[si].alive &&
                t.npcs[0].combat.shots[si].team == NOV_TEAM_PLAYER) {
                player_team_shots++;
                /* Place on hostile for AABB hit (muzzle may be offset). */
                t.npcs[0].combat.shots[si].x = t.npcs[1].body.x;
                t.npcs[0].combat.shots[si].y = t.npcs[1].body.y;
            }
        }
        expect(player_team_shots > 0, "escort fired player-team shot at hostile");

        hits = nov_traffic_apply_hits(&t, &empty_player, NULL, NULL, 0.0f,
                                      0.0f);
        expect(hits > 0, "apply_hits registers escort shot on hostile");
        expect(t.npcs[1].alive == 1 || t.npcs[1].armor < armor_before,
               "hostile took damage or died from escort");
        if (t.npcs[1].alive) {
            expect(t.npcs[1].armor < armor_before,
                   "hostile armor dropped after escort hit");
            expect(t.npcs[1].armor <= armor_before - 14.0f,
                   "hostile lost ~mass_damage 15");
        }
        nov_combat_free(&empty_player);
    }

    /* PE movement steering (00408150) — nov_ai_move. */
    {
        nov_ai_move mv;
        nov_body b;
        nov_ship_class cls;
        memset(&cls, 0, sizeof(cls));
        cls.speed = 300;
        cls.accel = 300;
        cls.turn = 30;
        cls.mass = 50;

        /* Arrival radius: (9 − min(turn_pf, 8)) × 8 + 32. */
        expect(nov_ai_arrival_radius(240.0f) == 40.0f,
               "fast turner arrival radius 40 (turn_pf 8)");
        expect(nov_ai_arrival_radius(30.0f) == 96.0f,
               "slow turner arrival radius 96 (turn_pf 1)");

        /* Bearings: PE convention 0 = up, clockwise. */
        expect(fabsf(nov_ai_angle_to(0, 0, 0, -100) - 0.0f) < 0.01f,
               "bearing up is 0");
        expect(fabsf(nov_ai_angle_to(0, 0, 100, 0) - 90.0f) < 0.01f,
               "bearing right is 90");
        expect(fabsf(nov_ai_angdiff(350.0f, 10.0f) - (-20.0f)) < 0.01f,
               "angdiff wraps shortest way");

        /* Attack: aligned target ahead → full thrust. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0, 0, 0.0f);
        nov_ai_move_attack(&mv, &b, &cls, 0.0f, -800.0f, 0, 0, 180.0f, 0,
                           0, 0, 2, 1.0f / 30.0f);
        expect(mv.state == NOV_MS_TNF, "attack state is T+F");
        expect(mv.thrust_mult == 1.0f, "aligned attack thrusts");

        /* Head-on inside 123 px per axis can veer off at ±135°. */
        {
            int veers = 0;
            int k;
            for (k = 0; k < 64 && !veers; k++) {
                nov_ai_move_init(&mv);
                nov_body_init(&b, 0, 0, 0.0f);
                nov_ai_move_attack(&mv, &b, &cls, 30.0f, -90.0f, 0, 0,
                                   200.0f, 0, 0, 0, 2, 1.0f / 30.0f);
                if (mv.state == NOV_MS_VEEROFF) {
                    veers = 1;
                    /* (index & 1) == 0 veers +135 in the PE. */
                    expect(fabsf(nov_ai_angdiff(mv.veer_heading,
                                                b.heading_deg +
                                                    NOV_AIM_VEER_ANGLE)) <
                               0.01f,
                           "even ship index veers +135");
                }
            }
            expect(veers == 1, "head-on pass triggers VeerOff (rand gate)");
        }

        /* Flee: heading points away from the attacker. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0, 0, 180.0f);
        nov_ai_move_flee(&mv, &b, &cls, 0.0f, 300.0f, 0, 1.0f / 30.0f);
        expect(mv.state == NOV_MS_RUNAWY, "flee is RunAwy");
        expect(b.turn != 0 || mv.thrust_mult > 0.0f,
               "flee turns away or burns");

        /* Goto: far → FlyStel; inside radius → braking KillSpd → dock. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0, 0, 0.0f);
        expect(nov_ai_move_goto(&mv, &b, &cls, 0.0f, -2000.0f,
                                1.0f / 30.0f) == 0 &&
                   mv.state == NOV_MS_FLYSTEL,
               "distant stellar → FlyStel");
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0, 0, 0.0f);
        b.vx = 1.0f;
        b.vy = 1.0f; /* nearly stopped on top of the stellar */
        expect(nov_ai_move_goto(&mv, &b, &cls, 5.0f, 5.0f, 1.0f / 30.0f) ==
                   1,
               "stopped inside arrival radius docks");
    }

    /* PE Board (state 15): match velocity, creep on top, sit, done. */
    {
        nov_ai_move mv;
        nov_body b;
        nov_body victim;
        nov_ship_class cls;
        int done = 0;
        int step;
        memset(&cls, 0, sizeof(cls));
        cls.speed = 300;
        cls.accel = 600;
        cls.turn = 60;
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 0.0f);
        b.vx = 60.0f; /* drifting */
        nov_body_init(&victim, 120.0f, 40.0f, 45.0f);
        victim.vx = 5.0f;
        victim.vy = -3.0f;
        for (step = 0; step < 3000 && !done; step++) {
            done = nov_ai_move_board(&mv, &b, &cls, &victim, 1.0f / 30.0f);
            if (mv.thrust_mult > 0.0f) {
                b.thrust = 1;
            }
            nov_body_step_boost2(&b, &cls, 1.0f / 30.0f, 1.0f,
                                 mv.thrust_mult > 1.0f ? mv.thrust_mult
                                                       : 1.0f);
            b.thrust = 0;
            victim.x += victim.vx / 30.0f;
            victim.y += victim.vy / 30.0f;
        }
        expect(done == 1, "boarding completes (velocity match + hold)");
        expect(fabsf(b.x - victim.x) < 8.0f && fabsf(b.y - victim.y) < 8.0f,
               "boarder ends on top of the victim");
        expect(fabsf(b.heading_deg - victim.heading_deg) < 0.01f,
               "boarder copies the victim heading while latched");
    }

    /* PE Chase (state 9) and ChaseSwarm (state 18). */
    {
        nov_ai_move mv;
        nov_body b;
        nov_ship_class cls;
        memset(&cls, 0, sizeof(cls));
        cls.speed = 300;
        cls.accel = 300;
        cls.turn = 60;

        /* Far out, Chase is a straight pursuit. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 0.0f);
        nov_ai_move_chase(&mv, &b, &cls, 0.0f, -900.0f, 1.0f / 30.0f);
        expect(mv.state == NOV_MS_CHASE, "chase sets the Chase state");
        expect(mv.thrust_mult == 1.0f, "aligned distant chase thrusts");
        expect(b.turn == 0, "no turn needed when already facing it");

        /* Close in with sideways drift, PE steers off the direct
         * bearing to cancel the drift (velocity-matched intercept). */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 0.0f);
        b.vx = 200.0f; /* drifting hard to the right */
        b.vy = 0.0f;
        nov_ai_move_chase(&mv, &b, &cls, 0.0f, -100.0f, 1.0f / 30.0f);
        expect(b.turn < 0,
               "close chase turns against sideways drift, not at the target");

        /* Inside the direct band but with matching velocity, it just
         * points at the target. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 0.0f);
        b.vx = 0.0f;
        b.vy = -100.0f; /* already closing straight in */
        nov_ai_move_chase(&mv, &b, &cls, 0.0f, -100.0f, 1.0f / 30.0f);
        expect(mv.thrust_mult == 1.0f, "aligned close chase still burns");

        /* ChaseSwarm holds station on a leader with the RunAwy slack. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 90.0f);
        nov_ai_move_chase_swarm(&mv, &b, &cls, 300.0f, 0.0f, 1.0f / 30.0f);
        expect(mv.state == NOV_MS_CHASESWARM, "swarm sets the ChaseSwarm state");
        expect(mv.thrust_mult == 1.0f, "swarm member facing the leader burns");
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 180.0f);
        nov_ai_move_chase_swarm(&mv, &b, &cls, 0.0f, -300.0f, 1.0f / 30.0f);
        expect(mv.thrust_mult == 0.0f && b.turn != 0,
               "a swarm member facing away turns before burning");
    }

    /* Scoop (21), AttkStel (22) and EnterHG (23). */
    {
        nov_ai_move mv;
        nov_body b;
        nov_ship_class cls;
        memset(&cls, 0, sizeof(cls));
        cls.speed = 300;
        cls.accel = 300;
        cls.turn = 60;

        /* Aligned scoop burns toward the pickup. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 0.0f);
        nov_ai_move_scoop(&mv, &b, &cls, 0.0f, -500.0f, 1.0f / 30.0f);
        expect(mv.state == NOV_MS_SCOOP, "scoop sets the Scoop state");
        expect(mv.thrust_mult == 1.0f, "aligned scoop burns in");

        /* Misaligned scoop brakes instead of burning (PE's component
         * wise bleed toward zero). */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 180.0f);
        b.vx = 400.0f;
        b.vy = 400.0f;
        nov_ai_move_scoop(&mv, &b, &cls, 0.0f, -500.0f, 1.0f / 30.0f);
        expect(mv.thrust_mult == 0.0f, "misaligned scoop does not burn");
        expect(b.vx < 400.0f && b.vy < 400.0f,
               "misaligned scoop bleeds both velocity axes");

        /* The brake clamps at zero rather than reversing. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 180.0f);
        b.vx = 0.5f;
        b.vy = -0.5f;
        nov_ai_move_scoop(&mv, &b, &cls, 0.0f, -500.0f, 1.0f / 30.0f);
        expect(b.vx == 0.0f && b.vy == 0.0f,
               "scoop braking clamps at zero, never reversing");

        /* AttkStel fires only when lined up on the stellar. */
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 0.0f);
        expect(nov_ai_move_attack_stellar(&mv, &b, &cls, 0.0f, -900.0f,
                                          1.0f / 30.0f) == 1,
               "aligned bombardment fires");
        expect(mv.state == NOV_MS_ATTKSTEL, "AttkStel state is set");
        nov_ai_move_init(&mv);
        nov_body_init(&b, 0.0f, 0.0f, 180.0f);
        expect(nov_ai_move_attack_stellar(&mv, &b, &cls, 0.0f, -900.0f,
                                          1.0f / 30.0f) == 0,
               "facing away it turns instead of firing");

        /* EnterHG predicate. */
        nov_ai_move_init(&mv);
        expect(nov_ai_move_at_hypergate(&mv) == 0,
               "a ship not at a gate reports false");
        mv.state = NOV_MS_ENTERHG;
        expect(nov_ai_move_at_hypergate(&mv) == 1,
               "EnterHG state reports arrival at the gate");
    }

    /* Order predicates (PE FUN_004159c0 / FUN_00410f00 / FUN_0040faa0). */
    {
        int o;

        int ok = 1;

        expect(nov_ai_order_is_emerging(NOV_AIO_EMERGE) == 1,
               "Emerge is the emerging order");
        expect(nov_ai_order_is_emerging(NOV_AIO_GOHGATE) == 0 &&
                   nov_ai_order_is_emerging(NOV_AIO_JUMPIN) == 0,
               "and it is the only one");
        expect(nov_ai_order_is_fighting(NOV_AIO_FIGHTSH) == 1,
               "FightSh is the fighting order");
        expect(nov_ai_order_is_fighting(NOV_AIO_DEFRET) == 0,
               "and DefRet next door is not");

        /* The busy list, exactly: 5, 7, 9, 10, 11, 12, 15. */
        for (o = 0; o <= NOV_AIO_COUNTWAIT; o++) {
            int busy = (o == NOV_AIO_GOHOME || o == NOV_AIO_INSPECT ||
                        o == NOV_AIO_REFUEL || o == NOV_AIO_FLYPR ||
                        o == NOV_AIO_HYPPR || o == NOV_AIO_PROTECT ||
                        o == NOV_AIO_REPAIR);

            if (nov_ai_order_is_available(o, 0) != !busy) {
                ok = 0;
            }
        }
        expect(ok, "busy list matches at every order");

        /*
         * The two call sites disagree about DestStel, and the flag is
         * there to preserve that rather than pick a winner.
         */
        expect(nov_ai_order_is_available(NOV_AIO_DESTSTE, 1) == 0,
               "DestStel is busy for FUN_0040faa0");
        expect(nov_ai_order_is_available(NOV_AIO_DESTSTE, 0) == 1,
               "and available for FUN_0040fc00");
        /* Orders sitting inside the busy run are still available. */
        expect(nov_ai_order_is_available(NOV_AIO_WAIT, 1) == 1,
               "Wait, between Inspect and GoHome, is available");
        expect(nov_ai_order_is_available(NOV_AIO_JUMPIN, 1) == 1,
               "JumpIn, between Inspect and Refuel, is available");
    }

    if (fails == 0) {
        printf("nov_test_ai: ALL PASS\n");
        return 0;
    }
    printf("nov_test_ai: %d FAILED\n", fails);
    return 1;
}
