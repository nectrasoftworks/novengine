/*
 * Per-AiType AI order decisions (PE AI_Routines 00401000 handlers).
 * Drives shipped nov_ai; pure logic, no SDL.
 */
#include "nov_ai.h"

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

/* Healthy ship of `type`, idle, nothing happening. */
static void base_in(nov_ai_in *in, int type)
{
    memset(in, 0, sizeof(*in));
    in->ai_type = type;
    in->order = NOV_AIO_HIJACK;
    in->shields = 100.0f;
    in->max_shields = 100.0f;
    in->courage_class = NOV_AI_COURAGE_TIMID;
    in->govt_max_odds = 2.0f;
    in->govt_retreats = 1;
    in->target_alive = 1;
    in->stellar_target = 1;
}

int main(void)
{
    nov_ai_in in;
    nov_ai_out out;
    fails = 0;

    /* Disabled ships never act (PE IsDisabled early return). */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.disabled = 1;
    in.took_damage = 1;
    in.has_target = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_HIJACK, "disabled ship keeps its order");

    /* Busy orders short-circuit (Refuel / Repair / CountWait). */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.order = NOV_AIO_REFUEL;
    in.took_damage = 1;
    in.has_target = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_REFUEL, "refuelling ship is not interrupted");
    in.order = NOV_AIO_COUNTWAIT;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_COUNTWAIT, "CountWait is not interrupted");

    /* Idle traders head for a stellar; with none they hyper out. */
    base_in(&in, NOV_AITYPE_WIMPY_TRADER);
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_GOSTEL, "idle trader flies to a stellar");
    in.stellar_target = 0;
    in.can_hyper = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_HYPOUT && out.begin_hyper == 1,
           "no stellar → hyper out");
    in.can_hyper = 0;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_WAIT, "stuck trader waits");

    /* Wimpy trader retreats when shot; player escorts regroup instead. */
    base_in(&in, NOV_AITYPE_WIMPY_TRADER);
    in.took_damage = 1;
    in.has_target = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_DEFRET, "wimpy trader retreats under fire");
    in.parent_is_player = 1;
    in.has_parent = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_FLYPR, "player's trader escort regroups");

    /* Brave trader fights back only when the attacker is close. */
    base_in(&in, NOV_AITYPE_BRAVE_TRADER);
    in.took_damage = 1;
    in.has_target = 1;
    in.target_dx = 400.0f;
    in.target_dy = 200.0f;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_FIGHTSH, "brave trader fights a close attacker");
    in.target_dx = 4000.0f;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_DEFRET, "brave trader flees a distant sniper");
    /* Exactly at the PE bound (1251 per axis) counts as far. */
    in.target_dx = NOV_AI_BRAVE_FIGHT_DIST;
    in.target_dy = 0.0f;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_DEFRET, "PE distance bound is exclusive");

    /* Warship acquires a target when idle and engages when hit. */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.enemy_available = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_FIGHTSH && out.take_target == 1,
           "idle warship hunts an available enemy");
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.has_target = 1;
    in.took_damage = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_FIGHTSH, "warship engages its attacker");

    /*
     * The odds retreat fires only from order 4, FightShip (PE 00402e50):
     * a warship fighting with bad odds flees, but the same odds while it
     * is idle-patrolling (HiJack) do not.
     */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.order = NOV_AIO_FIGHTSH;
    in.has_target = 1;
    in.shields = 40.0f;
    in.odds = 3.0f; /* past MaxOdds 2.0 */
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_DEFRET,
           "a warship fighting bad odds retreats");
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.order = NOV_AIO_HIJACK;
    in.shields = 40.0f;
    in.odds = 3.0f;
    nov_ai_decide(&in, &out);
    expect(out.order != NOV_AIO_DEFRET,
           "but an idle-patrolling one with the same odds does not");

    /* Hypering suppresses new engagements (PE +0x50 gate). */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.enemy_available = 1;
    in.hypering = 1;
    nov_ai_decide(&in, &out);
    expect(out.order != NOV_AIO_FIGHTSH, "hypering warship does not engage");

    /* Dead target → back to idle with the target cleared. */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.order = NOV_AIO_FIGHTSH;
    in.has_target = 1;
    in.target_alive = 0;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_HIJACK && out.clear_target == 1,
           "warship drops a dead target");

    /* Shield retreat: PE class thresholds 30% / 15% / never. */
    expect(nov_ai_retreat_fraction(NOV_AI_COURAGE_TIMID) > 0.29f,
           "timid class retreats at 30%");
    expect(nov_ai_retreat_fraction(NOV_AI_COURAGE_BRAVE) < 0.16f,
           "brave class retreats at 15%");
    expect(nov_ai_retreat_fraction(NOV_AI_COURAGE_FEARLESS) == 0.0f,
           "fearless class never retreats");
    expect(nov_ai_retreat_on_shields(20.0f, 100.0f, NOV_AI_COURAGE_TIMID, 0,
                                     1, 1, 0, 0),
           "timid ship at 20% shields retreats");
    expect(!nov_ai_retreat_on_shields(20.0f, 100.0f, NOV_AI_COURAGE_BRAVE, 0,
                                      1, 1, 0, 0),
           "brave ship holds at 20% shields");
    expect(!nov_ai_retreat_on_shields(5.0f, 100.0f, NOV_AI_COURAGE_TIMID, 1,
                                      1, 1, 0, 0),
           "escorts do not retreat (PE requires no parent)");
    expect(!nov_ai_retreat_on_shields(5.0f, 100.0f, NOV_AI_COURAGE_TIMID, 0,
                                      0, 1, 0, 0),
           "govts without the retreat flag fight to the death");
    /* The whole block nests inside the PE's has-target test. */
    expect(!nov_ai_retreat_on_shields(5.0f, 100.0f, NOV_AI_COURAGE_TIMID, 0,
                                      1, 0, 0, 0),
           "a ship with nobody to fight does not flee");
    /* A përs pilot runs at their own Coward percentage. */
    expect(nov_ai_retreat_on_shields(59.0f, 100.0f, NOV_AI_COURAGE_BRAVE, 0,
                                     1, 1, 1, 60),
           "a 60%-coward përs runs where the class held");
    expect(!nov_ai_retreat_on_shields(5.0f, 100.0f, NOV_AI_COURAGE_TIMID, 0,
                                      1, 1, 1, 0),
           "a zero-coward përs never runs, whatever the class says");
    /* The threshold is truncated to a whole number first. */
    expect(!nov_ai_retreat_on_shields(29.0f, 99.0f, NOV_AI_COURAGE_TIMID, 0,
                                      1, 1, 0, 0),
           "the class threshold truncates (29.7 becomes 29)");

    /* Odds retreat: gated on shields < 50% and govt MaxOdds. */
    expect(!nov_ai_retreat_on_odds(80.0f, 100.0f, 9.0f, 2.0f, 1),
           "healthy shields ignore bad odds (PE 0.5 gate)");
    expect(nov_ai_retreat_on_odds(40.0f, 100.0f, 3.0f, 2.0f, 1),
           "hurt ship flees odds past MaxOdds");
    expect(!nov_ai_retreat_on_odds(40.0f, 100.0f, 1.5f, 2.0f, 1),
           "odds within MaxOdds are acceptable");
    expect(!nov_ai_retreat_on_odds(40.0f, 100.0f, 3.0f, 2.0f, 0),
           "no retreat flag → no odds retreat");

    /* Full decision: outnumbered damaged warship retreats, then hypers out. */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.order = NOV_AIO_FIGHTSH;
    in.has_target = 1;
    in.took_damage = 1;
    in.shields = 40.0f;
    in.odds = 5.0f;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_DEFRET, "losing warship breaks off");
    in.order = NOV_AIO_DEFRET;
    in.can_hyper = 1;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_HYPOUT && out.begin_hyper == 1 &&
               out.clear_target == 1,
           "retreating warship jumps out when it can");

    /* Traders are exempt from the warship retreat rules (own reaction only). */
    base_in(&in, NOV_AITYPE_BRAVE_TRADER);
    in.order = NOV_AIO_GOSTEL;
    in.shields = 5.0f;
    in.odds = 9.0f;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_GOSTEL,
           "unharassed trader keeps course despite low shields");

    /* Police inspect an unscanned player before shooting. */
    base_in(&in, NOV_AITYPE_WARSHIP);
    in.is_police = 1;
    in.enemy_available = 0;
    in.stellar_target = 0;
    in.can_hyper = 0;
    nov_ai_decide(&in, &out);
    expect(out.order == NOV_AIO_INSPECT && out.take_target == 1,
           "police open with an inspection");
    in.player_scanned = 1;
    nov_ai_decide(&in, &out);
    expect(out.order != NOV_AIO_INSPECT, "already-scanned player is left alone");

    printf("\nnov_test_aitype: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
