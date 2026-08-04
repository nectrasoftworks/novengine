#include "nov_ai.h"

#include <math.h>
#include <string.h>

/*
 * PE: FUN_00402e50 — subset, the courage-class thresholds (DAT_00575048
 * 0.30, DAT_00575050 0.15, class 4 never); PE also takes an attached
 * përs's own fraction in preference.
 */
float nov_ai_retreat_fraction(int courage_class)
{
    if (courage_class == NOV_AI_COURAGE_TIMID) {
        return NOV_AI_RETREAT_TIMID;
    }
    if (courage_class == NOV_AI_COURAGE_BRAVE) {
        return NOV_AI_RETREAT_BRAVE;
    }
    return 0.0f; /* PE class 4 (and unknown): threshold −32767 = never */
}

/*
 * PE: FUN_00402e50 — match, the shield retreat out of the warship and
 * interceptor handlers. The whole block nests inside a has-target test
 * (+0x70 != -1) — a ship with nobody to fight does not flee here — and
 * the threshold comes from the attached përs when +0xc8d0 names one:
 * Coward x 0.01 (the double at 0x00575020) x MaxShields, instead of the
 * courage class's 0.3 / 0.15 / never. Either way it is TRUNCATED to a
 * whole number before the compare, and a përs threshold may come out
 * negative (Coward -1), which with the PE's negative shield floor can
 * still fire. The caller excludes orders 2, 3, 7 and 11.
 */
int nov_ai_retreat_on_shields(float shields,
                              float max_shields,
                              int courage_class,
                              int has_parent,
                              int govt_retreats,
                              int has_target,
                              int pers_attached,
                              int pers_coward)
{
    int thr;

    if (!govt_retreats || has_parent || !has_target) {
        return 0; /* PE requires flag 0x0010, no parent, and a target */
    }
    if (max_shields <= 0.0f) {
        return 0;
    }
    if (pers_attached) {
        thr = (int)((double)pers_coward * 0.01 * (double)max_shields);
    } else {
        float frac = nov_ai_retreat_fraction(courage_class);

        if (frac <= 0.0f) {
            return 0; /* class 4: threshold -32767, never reached */
        }
        thr = (int)((double)max_shields * (double)frac);
    }
    return shields < (float)thr ? 1 : 0;
}

/*
 * PE: FUN_00402e50 — close, the odds retreat; PE can double the tolerated
 * odds (DAT_00575040) when a system defence fleet is on call.
 */
int nov_ai_retreat_on_odds(float shields,
                           float max_shields,
                           float odds,
                           float govt_max_odds,
                           int govt_retreats)
{
    if (!govt_retreats) {
        return 0;
    }
    if (max_shields <= 0.0f) {
        return 0;
    }
    /* PE gate: shields < max × 0.5 and odds >= 0. */
    if (shields >= max_shields * NOV_AI_ODDS_SHIELD_GATE) {
        return 0;
    }
    if (odds < 0.0f) {
        return 0;
    }
    /* PE govt MaxOdds ratio < current odds → retreat. */
    return govt_max_odds < odds ? 1 : 0;
}

/*
 * PE idle branch shared by every handler: stellar → GoStel, else hyper/Wait.
 *
 * PE: FUN_00402860 — close, PE picks the stellar itself (FUN_0040c790);
 * here the caller has already reported whether one is available.
 */
static void idle_pick_destination(const nov_ai_in *in, nov_ai_out *out)
{
    if (in->stellar_target) {
        out->order = NOV_AIO_GOSTEL;
        return;
    }
    if (in->can_hyper) {
        out->begin_hyper = 1;
        out->order = NOV_AIO_HYPOUT;
        return;
    }
    out->order = NOV_AIO_WAIT;
}

/*
 * PE: FUN_00401000 [AI_Routines] — subset, the AiType dispatch and the
 * order layer of its handlers (00402860 / 00402bd0 / 00402e50 / 00403de0);
 * the movement states, carrier fighters and defence fleets are elsewhere.
 */
void nov_ai_decide(const nov_ai_in *in, nov_ai_out *out)
{
    int order;

    if (out == NULL) {
        return;
    }
    memset(out, 0, sizeof(*out));
    if (in == NULL) {
        return;
    }
    out->order = in->order;

    /* Every PE handler bails on a disabled ship and on busy orders. */
    if (in->disabled) {
        return;
    }
    order = in->order;
    if (order == NOV_AIO_REFUEL || order == NOV_AIO_REPAIR ||
        order == NOV_AIO_COUNTWAIT) {
        return;
    }

    /*
     * Police inspection of the player runs before the idle dispatch in PE
     * (00402e50 / 00403de0 check the govt scan flag first).
     */
    if (in->is_police && !in->player_scanned && !in->hypering &&
        order == NOV_AIO_HIJACK) {
        out->order = NOV_AIO_INSPECT;
        out->take_target = 1;
        return;
    }

    /* Idle: choose something to do. */
    if (order == NOV_AIO_HIJACK) {
        if (in->ai_type == NOV_AITYPE_WARSHIP ||
            in->ai_type == NOV_AITYPE_INTERCEPTOR ||
            in->ai_type == NOV_AITYPE_ESCORT) {
            /* Warships look for a fight first (PE FUN_0040e020). */
            if (!in->has_target && in->enemy_available && !in->hypering) {
                out->take_target = 1;
                out->order = NOV_AIO_FIGHTSH;
                return;
            }
            if (in->has_target && !in->hypering) {
                out->order = NOV_AIO_FIGHTSH;
                return;
            }
        }
        idle_pick_destination(in, out);
        /* Traders keep their idle order until they are hit. */
    }

    /* Reaction to being shot at. */
    if (in->took_damage && in->has_target && !in->hypering) {
        if (in->ai_type == NOV_AITYPE_WIMPY_TRADER) {
            /* PE 00402860: player escorts regroup, everyone else retreats. */
            out->order = in->parent_is_player ? NOV_AIO_FLYPR : NOV_AIO_DEFRET;
        } else if (in->ai_type == NOV_AITYPE_BRAVE_TRADER) {
            /*
             * PE 00402bd0: fight back only when the attacker is close
             * (abs dx and dy both under 1251), else retreat / regroup.
             */
            if (fabsf(in->target_dx) < NOV_AI_BRAVE_FIGHT_DIST &&
                fabsf(in->target_dy) < NOV_AI_BRAVE_FIGHT_DIST) {
                out->order = NOV_AIO_FIGHTSH;
            } else {
                out->order =
                    in->parent_is_player ? NOV_AIO_FLYPR : NOV_AIO_DEFRET;
            }
        } else if (out->order != NOV_AIO_DEFRET &&
                   out->order != NOV_AIO_INSPECT) {
            /* PE warship/interceptor: engage unless retreating or inspecting. */
            out->order = NOV_AIO_FIGHTSH;
        }
    }

    /* Lost the target → back to idle (PE clears +0x70 and the order). */
    if (in->has_target && !in->target_alive &&
        (out->order == NOV_AIO_FIGHTSH || out->order == NOV_AIO_INSPECT)) {
        out->order = NOV_AIO_HIJACK;
        out->clear_target = 1;
        return;
    }

    /* Retreat checks apply to the fighting types only. */
    if (in->ai_type != NOV_AITYPE_WIMPY_TRADER &&
        in->ai_type != NOV_AITYPE_BRAVE_TRADER &&
        out->order != NOV_AIO_HYPOUT && out->order != NOV_AIO_DEFRET &&
        out->order != NOV_AIO_HYPPR && out->order != NOV_AIO_INSPECT) {
        /*
         * The odds retreat is entered only from order EXACTLY 4,
         * FightShip (PE 00402e50's gate: a live target, a government,
         * and +0xc8c8 == 4) — an idle or patrolling warship with bad
         * odds does not flee. The shield retreat carries its own gate.
         */
        int flee = 0;

        if (out->order == NOV_AIO_FIGHTSH && in->has_target &&
            nov_ai_retreat_on_odds(in->shields, in->max_shields, in->odds,
                                   in->govt_max_odds, in->govt_retreats)) {
            flee = 1;
        }
        if (nov_ai_retreat_on_shields(in->shields, in->max_shields,
                                      in->courage_class, in->has_parent,
                                      in->govt_retreats, in->has_target,
                                      in->pers_attached, in->pers_coward)) {
            flee = 1;
        }
        if (flee) {
            out->order = NOV_AIO_DEFRET;
        }
    }

    /* A retreating ship leaves the system when it can (PE order 2 path). */
    if (out->order == NOV_AIO_DEFRET && in->can_hyper && !in->hypering) {
        out->order = NOV_AIO_HYPOUT;
        out->begin_hyper = 1;
        out->clear_target = 1;
    }
}

/*
 * PE: FUN_004159c0 — match.
 */
int nov_ai_order_is_emerging(int order)
{
    return (order == NOV_AIO_EMERGE) ? 1 : 0;
}

/*
 * PE: FUN_00410f00 — match.
 */
int nov_ai_order_is_fighting(int order)
{
    return (order == NOV_AIO_FIGHTSH) ? 1 : 0;
}

/*
 * PE: FUN_00415e80 — match.
 */
int nov_ai_order_is_plundering(int order)
{
    return (order == NOV_AIO_PLUNDER) ? 1 : 0;
}

/*
 * PE: FUN_0040faa0 / FUN_0040fc00 — subset, the shared order test.
 *
 * Written as the PE writes it: a list, not a range. The orders are not
 * contiguous — 4, 6, 8, 13, 14, 16 and 17 are all "available" and sit in
 * amongst the busy ones — so a range test would be wrong in both
 * directions.
 */
int nov_ai_order_is_available(int order, int include_deststel)
{
    switch (order) {
    case NOV_AIO_GOHOME:
    case NOV_AIO_INSPECT:
    case NOV_AIO_REFUEL:
    case NOV_AIO_FLYPR:
    case NOV_AIO_HYPPR:
    case NOV_AIO_PROTECT:
    case NOV_AIO_REPAIR:
        return 0;
    case NOV_AIO_DESTSTE:
        return include_deststel ? 0 : 1;
    default:
        return 1;
    }
}
