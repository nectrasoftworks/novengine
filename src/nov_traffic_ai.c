/*
 * NPC decision and movement layer: CalcAIOdds, the FOF/order/state
 * machinery and the per-frame movement dispatch (nov_traffic_step_v),
 * split from nov_traffic.c. The spawn/lifecycle side stays there; the
 * shot resolution lives in nov_traffic_hits.c.
 */
#include "nov_traffic.h"
#include "nov_traffic_internal.h"
#include "nov_rank.h"

#include "nov_ion.h"
#include "nov_rnd.h"

#include "nov_dude.h"
#include "nov_outf.h"
#include "nov_board.h"
#include "nov_legal.h"
#include "nov_endian.h"
#include "nov_ship.h"
#include "nov_strl.h"
#include "nov_syst.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * PE: FUN_004133f0 [CalcAIOdds] — subset, the ratio itself; the caller
 * builds the ally and hostile pools.
 */
float nov_ai_calc_odds(float self_strength,
                       float ally_strength,
                       float hostile_strength)
{
    float denom;
    if (self_strength < 0.0f) {
        self_strength = 0.0f;
    }
    if (ally_strength < 0.0f) {
        ally_strength = 0.0f;
    }
    if (hostile_strength < 0.0f) {
        hostile_strength = 0.0f;
    }
    /* PE forces the divisor to 1 when it comes out zero. */
    denom = self_strength + ally_strength;
    if (denom < 1.0f) {
        denom = 1.0f;
    }
    return hostile_strength / denom;
}

/*
 * PE: FUN_00402e50 — close, PE's retreat is the courage-class *shield*
 * threshold (nov_ai_retreat_on_shields); this armor-fraction test is the
 * engine's older stand-in, kept for the CRUISE/ENGAGE/FLEE layer.
 */
int nov_ai_should_flee(float armor, float max_armor, float courage, float odds)
{
    float armor_frac;
    (void)odds; /* PE does not export odds→FLEE constants yet */
    armor_frac = max_armor > 0.0f ? (armor / max_armor) : 1.0f;
    /* PE courage flee only (docs/re/ai-and-npcs.md). */
    return armor_frac < courage ? 1 : 0;
}

/*
 * PE: Bible gövt Class1-4 — match.
 */
int nov_govt_has_class(const nov_govt_table *govts, nov_i16 npc_gov,
                       nov_i16 class_val)
{
    const nov_govt *g = nov_govt_get(govts, npc_gov);
    int k;

    if (g == NULL || class_val < 0) {
        return 0;
    }
    for (k = 0; k < 4; k++) {
        if (g->class_id[k] == class_val) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: Bible oütf ModType 44 ("reinforcement inhibitor") — match.
 */
int nov_reinforce_allowed(const nov_govt_table *govts, nov_i16 npc_gov,
                          int inhibit_class)
{
    if (inhibit_class == NOV_REINF_NO_INHIBITOR) {
        return 1; /* the player carries no inhibitor */
    }
    if (inhibit_class == -1) {
        return 0; /* -1 inhibits everyone, whatever their government */
    }
    return !nov_govt_has_class(govts, npc_gov, (nov_i16)inhibit_class);
}

/*
 * PE: FUN_00413610 — match, the gates in PE's order; the spawn the call
 * triggers is the caller's, and so is the cooldown write the PE does on
 * success (flët id into syst +0xc8) — the engine's caller records both
 * the ReinfTime arrival timer and the ReinfIntrval day gate when the
 * call goes out. The force flag skips the odds tolerance entirely, as
 * the hail path at 0047f5f4 passes 1 where the AI handlers pass 0.
 *
 * Still open from the audit: whether govt+0x82 is set from the
 * inhibitor ModVal against the government's Class1-4 (our
 * nov_govt_has_class reading) or against the id itself — the writer of
 * that byte has not been located.
 */
int nov_reinforce_can_call(const nov_govt_table *govts,
                           const nov_reinforce_req *r,
                           int *out_block)
{
    if (out_block != NULL) {
        *out_block = 0;
    }
    if (r == NULL || r->npc_gov < 0 || r->fleet_id < 0) {
        return 0;
    }
    if (r->cooldown_left > 0.0f) {
        return 0;
    }
    if (r->already_blocked) {
        return 0;
    }
    /*
     * Two separate odds gates. The first — odds at or below zero — is
     * unconditional: the PE tests player+0xc914 <= 0 BEFORE the ally
     * check and the force flag never reaches it. Only the second, the
     * fleet-MaxOdds tolerance further down, is what a forced call (the
     * hail path at 0047f5f4) skips. #51.
     */
    if (r->odds <= 0.0f) {
        return 0;
    }
    if (!r->force && r->odds <= r->odds_threshold) {
        return 0;
    }
    /*
     * The fleet only answers its own government or an ally, and the PE
     * asks IsAlly flat out — no short circuit for a fleet with no
     * government of its own. IsAlly settles the identity case itself,
     * and denies any other pairing involving a negative id, so a
     * government-less flët is never summoned by anyone but itself.
     */
    if (!nov_govt_allied(govts, r->npc_gov, r->fleet_gov)) {
        return 0;
    }
    /*
     * The inhibitor is checked against both the caller's government and
     * the fleet's, so blocking either end silences the call.
     */
    if (!nov_reinforce_allowed(govts, r->npc_gov, r->inhibit_class) ||
        (r->fleet_gov >= 0 &&
         !nov_reinforce_allowed(govts, r->fleet_gov, r->inhibit_class))) {
        if (out_block != NULL) {
            *out_block = 1;
        }
        return 0;
    }
    return 1;
}

/*
 * The player-facing friend-or-foe standing, derived from government
 * relations, the legal record and rank respect.
 *
 * PE: none for THIS rule. FUN_0040faa0 — the anchor this once claimed —
 * is not a government test at all: its body asks "is that ship
 * currently targeting me or one of my escorts, with an AI order outside
 * {5,7,9,10,11,12,15,18}", and touches the government only through one
 * byte at govt+0x84. The PE has no single standing-FOF function; it
 * answers hostility per query from live target links. This is the
 * engine's own colour rule, kept because the renderer and the AI both
 * want one three-way answer.
 */
int nov_traffic_fof_from_govt(const nov_govt_table *govts,
                              const nov_rank_table *ranks,
                              nov_i16 npc_gov,
                              nov_i16 player_gov,
                              int player_legal_record)
{
    const nov_govt *g = nov_govt_get(govts, npc_gov);

    if (g == NULL) {
        return NOV_FOF_NEUTRAL; /* independent / unknown govt */
    }
    if ((g->flags & NOV_GOVT_NEVER_ATTACK) != 0u) {
        return NOV_FOF_FRIENDLY;
    }
    /*
     * Rank flag 0x0100: this govt (or an ally of the rank's govt) will
     * not auto-attack the player. PE keeps govt+0x84 for it and reads
     * it from the AI target pick and is-hostile tests (0046e860(g,0));
     * it suppresses initiation, not alliance.
     */
    if (ranks != NULL &&
        nov_rank_grants(ranks, govts, npc_gov, NOV_RANK_F_NO_AUTO_ATTACK)) {
        if (player_gov >= 0 && nov_govt_allied(govts, npc_gov, player_gov)) {
            return NOV_FOF_FRIENDLY;
        }
        return NOV_FOF_NEUTRAL;
    }
    if (nov_govt_hostile_to_player(g, player_legal_record)) {
        return NOV_FOF_HOSTILE;
    }
    /* Enemies of the flag the player flies shoot on sight. */
    if (player_gov >= 0 && nov_govt_enemy(govts, npc_gov, player_gov)) {
        return NOV_FOF_HOSTILE;
    }
    if (player_gov >= 0 && nov_govt_allied(govts, npc_gov, player_gov)) {
        return NOV_FOF_FRIENDLY;
    }
    return NOV_FOF_NEUTRAL;
}

/*
 * PE: none — the engine caches FOF per ship once a frame; PE evaluates
 * FUN_0040faa0 at each site that needs it.
 */
void nov_traffic_refresh_fof(nov_traffic *t,
                            const nov_govt_table *govts,
                            const nov_rank_table *ranks,
                            nov_i16 player_gov,
                            int player_legal_record)
{
    int i;
    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_npc *n = &t->npcs[i];
        if (!n->alive || n->role == 1) {
            continue; /* wingmen stay friendly */
        }
        /*
         * PE grudge (+0x96): a ship the player's side has shot — or a
         * scanner that caught contraband — stays hostile regardless of
         * what govt + legal record would say, until the grudge is
         * forgiven (bribe, or the AI clearing its target). Without this
         * the refresh un-hostiled a busted scanner one frame later.
         */
        if (n->took_damage) {
            n->fof = NOV_FOF_HOSTILE;
            continue;
        }
        n->fof = nov_traffic_fof_from_govt(govts, ranks, n->gov, player_gov,
                                          player_legal_record);
    }
}

/*
 * PE: FUN_00401000 [AI_Routines] — subset, the per-frame entry that
 * gathers a ship's state and runs its handler; PE dispatches by AiType
 * where this builds one nov_ai_in and calls nov_ai_decide.
 */
void nov_npc_ai_order_step(nov_npc *n,
                           const nov_govt_table *govts,
                           float target_dx,
                           float target_dy,
                           int has_target,
                           int target_alive,
                           int enemy_available,
                           int can_hyper,
                           int player_scanned)
{
    nov_ai_in in;
    nov_ai_out out;
    const nov_govt *g;

    if (n == NULL || !n->alive) {
        return;
    }
    memset(&in, 0, sizeof(in));
    in.ai_type = n->ai_type > 0 ? n->ai_type : NOV_AITYPE_WARSHIP;
    in.order = n->ai_order;
    in.disabled = n->disabled;
    in.has_target = has_target;
    in.target_dx = target_dx;
    in.target_dy = target_dy;
    in.target_alive = target_alive;
    in.took_damage = n->took_damage;
    in.has_parent = n->role == 1;
    in.parent_is_player = n->role == 1;
    in.shields = n->shields;
    in.max_shields = n->max_shields;
    /*
     * Pass the rolled class through: 0 and 3 are "never retreat" (the
     * PE's -32767 threshold), and forcing an unset 0 to TIMID used to
     * make ordinary ships the one jumpy class the roll never produces.
     */
    in.courage_class = n->courage_class;
    in.pers_attached = n->pers_id >= 128;
    in.pers_coward = n->pers_coward;
    in.odds = n->odds;
    in.enemy_available = enemy_available;
    in.can_hyper = can_hyper;
    /* A handed-out destination is PE's "a stellar is available" case. */
    in.stellar_target = n->has_dest;

    g = nov_govt_get(govts, n->gov);
    in.govt_max_odds = g != NULL ? nov_govt_max_odds_ratio(g) : 1.0f;
    in.govt_retreats = g != NULL ? ((g->flags & NOV_GOVT_RETREATS) != 0u) : 1;
    /*
     * PE 00401800's scan gate: warships and interceptors of a
     * government with a SmugPenalty run inspections of the player.
     */
    in.is_police = (in.ai_type == NOV_AITYPE_WARSHIP ||
                    in.ai_type == NOV_AITYPE_INTERCEPTOR) &&
                   g != NULL && g->smug_penalty != 0;
    in.player_scanned = player_scanned;

    nov_ai_decide(&in, &out);
    n->ai_order = out.order;
    if (out.clear_target) {
        n->took_damage = 0;
    }
    switch (out.order) {
    case NOV_AIO_FIGHTSH:
    case NOV_AIO_INSPECT:
        n->ai_state = NOV_AI_ENGAGE;
        break;
    case NOV_AIO_DEFRET:
    case NOV_AIO_HYPOUT:
        n->ai_state = NOV_AI_FLEE;
        break;
    case NOV_AIO_WAIT:
        n->ai_state = NOV_AI_HOLD;
        break;
    default:
        n->ai_state = NOV_AI_CRUISE;
        break;
    }
}

/*
 * PE: none — the engine's CRUISE/ENGAGE/FLEE layer, which has no PE
 * counterpart: PE's order enum and movement states cover the same ground
 * (audit A2). It survives because the escort and aggro-range behaviour
 * still hangs off it.
 */
void nov_npc_ai_think(nov_npc *n,
                      float dist_to_focus,
                      int focus_alive,
                      int wingman)
{
    float armor_frac;
    if (n == NULL || !n->alive) {
        return;
    }
    armor_frac =
        n->max_armor > 0.0f ? (n->armor / n->max_armor) : 1.0f;

    /* PE courage flee (AI_Routines); odds field written separately (CalcAIOdds). */
    if (nov_ai_should_flee(n->armor, n->max_armor, n->courage, n->odds)) {
        n->ai_state = NOV_AI_FLEE;
        return;
    }
    /* Leave FLEE once armor recovers past courage (+ hysteresis 0.15 bible MVP). */
    if (n->ai_state == NOV_AI_FLEE && armor_frac >= n->courage + 0.15f) {
        n->ai_state = NOV_AI_CRUISE;
    }

    if (wingman) {
        /* Escort wingman: fight hostiles; form-up (cruise) when none. */
        if (!focus_alive) {
            n->ai_state = NOV_AI_CRUISE;
            return;
        }
        if (dist_to_focus < n->aggro_range) {
            n->ai_state = NOV_AI_ENGAGE;
        } else if (n->ai_state == NOV_AI_ENGAGE &&
                   dist_to_focus > n->aggro_range * 1.25f) {
            n->ai_state = NOV_AI_CRUISE;
        } else if (n->ai_state != NOV_AI_ENGAGE) {
            n->ai_state = NOV_AI_CRUISE;
        }
        return;
    }

    /* Traffic vs player: FOF_FRIENDLY never engages player. */
    if (n->fof == NOV_FOF_FRIENDLY || n->fof == NOV_FOF_NEUTRAL) {
        n->ai_state = NOV_AI_CRUISE;
        return;
    }
    if (!focus_alive) {
        n->ai_state = NOV_AI_CRUISE;
        return;
    }
    if (dist_to_focus < n->aggro_range) {
        n->ai_state = NOV_AI_ENGAGE;
    } else if (n->ai_state == NOV_AI_ENGAGE &&
               dist_to_focus > n->aggro_range * 1.25f) {
        n->ai_state = NOV_AI_CRUISE;
    }
}


/*
 * PE: FUN_00405590 — subset, FormFly's per-axis station-keeping bands
 * (10 − turn per frame) × 30 and × 60.
 */
void nov_escort_bands(float turn_rate_deg_s, float *out_inner,
                      float *out_outer)
{
    /* PE works in degrees per 30 Hz frame; ours are continuous. */
    float per_frame = turn_rate_deg_s / NOV_TICK_HZ;
    float base = 10.0f - per_frame;

    if (out_inner != NULL) {
        *out_inner = (float)(int)(base * 30.0f); /* truncated, per 00405590 */
    }
    if (out_outer != NULL) {
        *out_outer = (float)(int)(base * 60.0f);
    }
}

/*
 * PE: none — wrapper for callers with no player velocity to hand over.
 */
void nov_traffic_step(nov_traffic *t,
                      float dt,
                      float world_w,
                      float world_h,
                      float player_x,
                      float player_y,
                      float player_heading_deg)
{
    nov_traffic_step_v(t, dt, world_w, world_h, player_x, player_y,
                       player_heading_deg, 0.0f, 0.0f, NULL);
}

/*
 * PE: FUN_004156a0 — close, FrameSimUpdate's per-ship update slot
 * (frame-order.md slot 8). PE reaches the AI through AI_Routines
 * 00401000 and the mapper 00405590; the odds pooling, recharge, cloak,
 * disable and movement dispatch are gathered into this one loop.
 */
void nov_traffic_step_v(nov_traffic *t,
                        float dt,
                        float world_w,
                        float world_h,
                        float player_x,
                        float player_y,
                        float player_heading_deg,
                        float player_vx,
                        float player_vy,
                        const nov_store *store)
{
    int i;

    if (t == NULL || dt <= 0.0f) {
        return;
    }

    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_npc *n = &t->npcs[i];
        float dx;
        float dy;
        float dist;
        float err;
        float tx;
        float ty;
        int wingman;
        int fire_team;
        int hi = -1;

        if (!n->alive) {
            continue;
        }

        wingman = (n->role == 1) ? 1 : 0;
        tx = player_x;
        ty = player_y;
        fire_team = NOV_TEAM_ENEMY;
        dist = 0.0f;

        /*
         * PE CalcAIOdds 004133f0: walk all live ships (same-system pool here),
         * accumulate class Strength for friendlies vs hostiles, write ratio.
         * No invented player weight or aggro filter — PE uses class/visibility
         * helpers (FUN_0040faa0) for the player; those constants stay RE-first.
         */
        {
            float self_s = (float)(n->cls.strength > 0 ? n->cls.strength : 1);
            float ally_s = 0.0f;
            float host_s = 0.0f;
            int j;
            for (j = 0; j < NOV_MAX_NPCS; j++) {
                const nov_npc *o = &t->npcs[j];
                float os;
                int related = 0;
                if (j == i || !o->alive || o->disabled) {
                    continue;
                }
                os = (float)(o->cls.strength > 0 ? o->cls.strength : 1);
                /*
                 * PE CalcAIOdds pools (004133f0): allied government →
                 * ally; enemy government OR attacking me → hostile.
                 */
                if (t->govts != NULL && n->gov >= 128 && o->gov >= 128) {
                    if (nov_govt_allied(t->govts, o->gov, n->gov)) {
                        ally_s += os;
                        related = 1;
                    } else if (nov_govt_enemy(t->govts, o->gov, n->gov)) {
                        host_s += os;
                        related = 1;
                    }
                }
                if (!related) {
                    /* FOF fallback for independents (gov −1). */
                    if (o->role == 1 || o->fof == NOV_FOF_FRIENDLY) {
                        if (n->fof == NOV_FOF_HOSTILE) {
                            host_s += os;
                        } else {
                            ally_s += os;
                        }
                    } else if (o->fof == NOV_FOF_HOSTILE) {
                        if (n->fof == NOV_FOF_HOSTILE) {
                            ally_s += os;
                        } else {
                            host_s += os;
                        }
                    }
                }
            }
            /*
             * Player term: hostile ships count the player at class
             * Strength × clamp(rating/(base×6400), 1, 2)
             * (_DAT_005750d8 = 1.0, _DAT_005751a0 / _DAT_00575040 = 2.0).
             */
            if (n->fof == NOV_FOF_HOSTILE && t->player_strength > 0) {
                float f = (float)t->rating_points /
                          ((float)t->base_strength * 6400.0f);
                if (f < 1.0f) {
                    f = 1.0f;
                }
                if (f > 2.0f) {
                    f = 2.0f;
                }
                host_s += (float)t->player_strength * f;
            }
            n->odds = nov_ai_calc_odds(self_s, ally_s, host_s);
        }

        if (wingman) {
            /* Escort: fight nearest HOSTILE; form-up on player when idle. */
            hi = nov_traffic_nearest_hostile(t, i, &dist);
            if (hi >= 0) {
                tx = t->npcs[hi].body.x;
                ty = t->npcs[hi].body.y;
                nov_npc_ai_think(n, dist, 1, 1);
                fire_team = NOV_TEAM_PLAYER; /* wingman shots hurt hostiles */
            } else {
                dx = player_x - n->body.x;
                dy = player_y - n->body.y;
                dist = sqrtf(dx * dx + dy * dy);
                nov_npc_ai_think(n, dist, 0, 1); /* no hostile → cruise */
                tx = player_x;
                ty = player_y;
            }
        } else {
            dx = player_x - n->body.x;
            dy = player_y - n->body.y;
            dist = sqrtf(dx * dx + dy * dy);
            /*
             * The order layer (nov_npc_ai_order_step, PE AI_Routines)
             * already mapped busy orders to their states this frame;
             * re-thinking here reset a healthy leaver's FLEE — and an
             * inspecting cop's ENGAGE — straight back to CRUISE, undoing
             * the order every frame. Think only for ships whose order
             * leaves the state free.
             */
            if (n->ai_state != NOV_AI_BOARD &&
                n->ai_order != NOV_AIO_HYPOUT &&
                n->ai_order != NOV_AIO_DEFRET &&
                n->ai_order != NOV_AIO_INSPECT &&
                n->ai_order != NOV_AIO_REFUEL &&
                n->ai_order != NOV_AIO_REPAIR) {
                nov_npc_ai_think(n, dist, 1, 0);
            }
            fire_team = NOV_TEAM_ENEMY;
            /*
             * PE order Plunder (13) → state 15: a pirate (dëde Booty)
             * that is not fighting heads for the nearest disabled,
             * unplundered hulk and boards it.
             */
            if (n->ai_state != NOV_AI_ENGAGE &&
                n->ai_state != NOV_AI_FLEE && n->booty != 0u) {
                if (n->ai_state != NOV_AI_BOARD) {
                    int j;
                    int best = -1;
                    float best_d = 1.0e9f;
                    for (j = 0; j < NOV_MAX_NPCS; j++) {
                        const nov_npc *o = &t->npcs[j];
                        float odx;
                        float ody;
                        float d2;
                        if (j == i || !o->alive || !o->disabled ||
                            o->plundered || o->being_boarded) {
                            continue;
                        }
                        odx = o->body.x - n->body.x;
                        ody = o->body.y - n->body.y;
                        d2 = odx * odx + ody * ody;
                        if (d2 < best_d) {
                            best_d = d2;
                            best = j;
                        }
                    }
                    if (best >= 0 && best_d < 1600.0f * 1600.0f) {
                        n->ai_state = NOV_AI_BOARD;
                        n->board_victim = best;
                        n->mov.board_timer = -1.0f;
                        t->npcs[best].being_boarded = 1;
                    }
                } else {
                    nov_npc *v = (n->board_victim >= 0 &&
                                  n->board_victim < NOV_MAX_NPCS)
                                     ? &t->npcs[n->board_victim]
                                     : NULL;
                    if (v == NULL || !v->alive || !v->disabled ||
                        v->plundered) {
                        if (v != NULL) {
                            v->being_boarded = 0;
                        }
                        n->ai_state = NOV_AI_CRUISE;
                        n->board_victim = -1;
                    }
                }
            }
        }

        n->body.thrust = 0;
        n->body.turn = 0;

        /* PE dock dwell: sit still until the timer runs out. */
        if (n->dock_dwell > 0.0f) {
            n->dock_dwell -= dt;
            if (n->dock_dwell <= 0.0f) {
                n->dock_dwell = 0.0f;
                /*
                 * PE 00405590 re-idles the ship to HiJack and lets the
                 * idle handler pick the next stellar or hyper out. Our
                 * destination pass always finds a stellar when one
                 * exists, which would keep every ship in traffic
                 * forever, so the hyper-out arm of that choice is
                 * rolled here: half the departures leave the system.
                 */
                n->ai_order = (nov_rnd(2) == 0) ? NOV_AIO_HYPOUT
                                                : NOV_AIO_HIJACK;
                n->docked_at = -1;
            }
            nov_body_wrap(&n->body, world_w, world_h);
            nov_combat_step(&n->combat, dt);
            continue;
        }

        /*
         * PE HandleShip recharges every ship each frame when not
         * disabled: shield rate = class ShieldRech×0.001/frame
         * (00463680; escorts — AiType 5 — recharge shields ×1.333
         * `_DAT_00575760`), armor = ArmorRech×0.001/frame (004638e0,
         * zero while disabled).
         */
        if (!n->disabled) {
            if (n->cls.shield_rech > 0 && n->max_shields > 0.0f &&
                n->shields < n->max_shields) {
                float sr = ((float)n->cls.shield_rech / 1000.0f) *
                           (float)NOV_TICK_HZ;
                if (n->role == 1) {
                    sr *= 1.333f;
                }
                n->shields += sr * dt;
                if (n->shields > n->max_shields) {
                    n->shields = n->max_shields;
                }
            }
            if (n->cls.armor_rech > 0 && n->max_armor > 0.0f &&
                n->armor < n->max_armor) {
                float ar = ((float)n->cls.armor_rech / 1000.0f) *
                           (float)NOV_TICK_HZ;
                n->armor += ar * dt;
                if (n->armor > n->max_armor) {
                    n->armor = n->max_armor;
                }
            }
        }

        /*
         * PE NPC auto-cloak (FUN_00411d00): class flags2 picks when to
         * cloak — 0x800 traveling, 0x2000 idle, 0x200 retreating,
         * 0x1000 attacking beyond 165 px per axis; fighters mirror the
         * carrier. Level fades over 0..32 (IsCloaked hysteresis
         * 24/16/8); shield-drain cloaks bleed nibble/sec and drop when
         * shields run dry (CanStayCloaked 00467e80).
         */
        /*
         * A ship with a level still above zero keeps running this even
         * with no device of its own: an escort dropped by an area cloak
         * has to fade back in, and nothing else would do it.
         */
        if ((n->has_cloak || n->cloak_forced || n->cloak > 0.0f) &&
            !n->disabled) {
            int want = n->cloak_forced;
            nov_u16 f2 = n->cls.flags2;
            if ((f2 & 0x0800u) != 0u && n->ai_state == NOV_AI_CRUISE &&
                n->has_dest) {
                want = 1;
            }
            if ((f2 & 0x2000u) != 0u && n->ai_state == NOV_AI_CRUISE &&
                !n->has_dest) {
                want = 1;
            }
            if ((f2 & 0x0200u) != 0u && n->ai_state == NOV_AI_FLEE) {
                want = 1;
            }
            if ((f2 & 0x1000u) != 0u && n->ai_state == NOV_AI_ENGAGE &&
                (fabsf(player_x - n->body.x) > 165.0f ||
                 fabsf(player_y - n->body.y) > 165.0f)) {
                want = 1;
            }
            /* A fighter mirrors its carrier — but never itself. */
            if (n->parent != i && n->parent >= 0 &&
                n->parent < NOV_MAX_NPCS && t->npcs[n->parent].alive &&
                nov_npc_cloaked(&t->npcs[n->parent])) {
                want = 1;
            }
            if (want && !n->cloak_forced && n->cloak_shield_drain > 0 &&
                n->shields <= 0.0f) {
                want = 0; /* CanStayCloaked: shield cloak needs shields */
            }
            n->cloak_dir = want ? 1 : -1;
            n->cloak += (want ? 1.0f : -1.0f) * dt * 30.0f;
            if (n->cloak > 32.0f) {
                n->cloak = 32.0f;
            }
            if (n->cloak < 0.0f) {
                n->cloak = 0.0f;
            }
            if (nov_npc_cloaked(n) && n->cloak_shield_drain > 0) {
                n->shields -= (float)n->cloak_shield_drain * dt;
                if (n->shields < 0.0f) {
                    n->shields = 0.0f;
                }
            }
        }

        /* PE disable: armor below Bible 33%/10% threshold → no thrust/fire. */
        {
            float thr = nov_ship_disable_armor_frac(&n->cls);
            float af =
                n->max_armor > 0.0f ? (n->armor / n->max_armor) : 1.0f;
            int was_disabled = n->disabled;
            n->disabled = (af < thr) ? 1 : 0;
            if (n->disabled && !was_disabled) {
                /* PE ApplyShotDamage records the disable as a crime. */
                nov_traffic_push_crime(t, n->gov, NOV_CRIME_DISABLE);
            }
            if (n->disabled) {
                /* PE HandleShip: damp vx/vy by 0.995/frame when disabled. */
                nov_body_damp_disabled(&n->body, dt);
            }
        }
        if (n->disabled) {
            n->ai_state = NOV_AI_HOLD;
            n->body.thrust = 0;
            n->body.turn = 0;
            nov_body_step_boost(&n->body, &n->cls, dt,
                                n->speed_mult > 0.0f ? n->speed_mult
                                                     : 1.0f);
            nov_body_wrap(&n->body, world_w, world_h);
            nov_combat_step(&n->combat, dt);
            continue;
        }

        if (n->ai_state == NOV_AI_BOARD && n->board_victim >= 0 &&
            n->board_victim < NOV_MAX_NPCS) {
            /* PE state 15: match velocity, creep on top, sit, plunder. */
            nov_npc *v = &t->npcs[n->board_victim];
            if (nov_ai_move_board(&n->mov, &n->body, &n->cls, &v->body,
                                  dt)) {
                v->plundered = 1;
                v->being_boarded = 0;
                printf("%s plundered the disabled %s.\n", n->name, v->name);
                n->ai_state = NOV_AI_CRUISE;
                n->board_victim = -1;
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->ai_order == NOV_AIO_HYPOUT && !n->has_dest &&
                   n->ai_state != NOV_AI_ENGAGE) {
            /*
             * PE FlyHypD (00405590 state 3): a departing ship burns
             * outward until it is clear of the system; HypJmp then
             * despawns it — here, the churn reaper once it is far
             * enough from the system centre. Before this branch the
             * HYPOUT order had no movement code at all, so every ship
             * that ever decided to leave just froze where it was.
             */
            float fx = world_w * 0.5f;
            float fy = world_h * 0.5f;

            if (fabsf(n->body.x - fx) < 1.0f &&
                fabsf(n->body.y - fy) < 1.0f) {
                /* Undocking from a dead-centre berth: leave along the
                 * current heading instead of atan2(0,0)'s due north. */
                float rad = n->body.heading_deg * (float)(3.14159265 / 180.0);

                fx = n->body.x - sinf(rad);
                fy = n->body.y + cosf(rad);
            }
            nov_ai_move_flee(&n->mov, &n->body, &n->cls, fx, fy,
                             n->has_afterburner, dt);
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->ai_state == NOV_AI_ENGAGE && dist > 1.0f) {
            /*
             * PE T+F / VeerOff / AfterBurn (00408150 states 6/16/17):
             * lead-aim toward the target, veer off head-on passes at
             * ±135°, afterburn the approach when able.
             */
            float tvx = 0.0f;
            float tvy = 0.0f;
            float t_head = 0.0f;
            float shot_speed = 0.0f;
            if (wingman && hi >= 0) {
                tvx = t->npcs[hi].body.vx;
                tvy = t->npcs[hi].body.vy;
                t_head = t->npcs[hi].body.heading_deg;
            } else if (!wingman) {
                tvx = player_vx;
                tvy = player_vy;
                t_head = player_heading_deg;
            }
            {
                int guided = 0;
                if (n->combat.primary >= 0 &&
                    n->combat.weapons[n->combat.primary].loaded) {
                    /* wëap speed = px/frame × 100 → px/s. */
                    shot_speed =
                        (float)n->combat.weapons[n->combat.primary]
                            .def.speed /
                        100.0f * (float)NOV_TICK_HZ;
                    guided =
                        n->combat.weapons[n->combat.primary].def.guidance ==
                        1;
                }
                nov_ai_move_attack(&n->mov, &n->body, &n->cls, tx, ty, tvx,
                                   tvy, t_head, shot_speed, guided,
                                   n->has_afterburner, i, dt);
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
            /*
             * Turrets fire while merely in range (they aim themselves);
             * fixed guns still need the nose on target.
             */
            err = nov_npc_heading_err(n, tx, ty);
            if (n->combat.primary >= 0 && dist < n->fire_range) {
                const nov_weap *wd = &n->combat.weapons[n->combat.primary].def;
                int turret = nov_weap_is_turret(wd);
                if (turret || fabsf(err) < 18.0f) {
                    float bearing = traffic_heading_to(n->body.x, n->body.y, tx, ty);
                    (void)nov_combat_fire_aimed(
                        &n->combat, &n->cls, &n->shan, n->combat.primary,
                        n->body.x, n->body.y, n->body.heading_deg, n->body.vx,
                        n->body.vy, fire_team, bearing, 1);
                }
            }
            /*
             * PE fighter bays (0040d9a0 → 0041e640): a fighting carrier
             * launches from any type-99 bay off cooldown. Fighter class
             * = the bay's AmmoType shïp id; it inherits position,
             * velocity, heading, government, AiType 5, parent = carrier.
             */
            if (store != NULL) {
                int bi;
                for (bi = 0; bi < NOV_SHIP_MAX_WEAPONS; bi++) {
                    nov_weapon_runtime *wr = &n->combat.weapons[bi];
                    int fidx;
                    if (!wr->loaded || wr->def.guidance != 99 ||
                        wr->ammo == 0 || wr->cooldown > 0.0f ||
                        wr->def.ammo_type < 128) {
                        continue;
                    }
                    fidx = nov_traffic_spawn_special(
                        t, store, wr->def.ammo_type, n->body.x, n->body.y,
                        n->body.heading_deg, n->fof, 0);
                    if (fidx >= 0) {
                        nov_npc *f = &t->npcs[fidx];
                        f->body.vx = n->body.vx;
                        f->body.vy = n->body.vy;
                        f->gov = n->gov;
                        f->ai_type = NOV_AITYPE_ESCORT;
                        f->parent = i;
                        f->ai_state = NOV_AI_ENGAGE;
                        printf("%s launches a %s.\n", n->name, f->name);
                    }
                    wr->cooldown =
                        (float)(wr->def.reload > 0 ? wr->def.reload : 30) /
                        (float)NOV_TICK_HZ;
                    if (wr->ammo > 0) {
                        wr->ammo--;
                    }
                    break; /* one launch per frame */
                }
            }
        } else if (n->ai_state == NOV_AI_FLEE && dist > 1.0f) {
            /* PE RunAwy (state 5): away-bearing, slack 20°. */
            nov_ai_move_flee(&n->mov, &n->body, &n->cls, tx, ty,
                             n->has_afterburner, dt);
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (wingman) {
            /*
             * Form-up on fleet slot behind player (not pure chase → orbit).
             * Thrust only when roughly facing the slot; brake when overshooting.
             */
            /*
             * PE FormFly: station-keep on the PLAYER inside a per-axis
             * band derived from this escort's own turn rate. We used to
             * invent a trailing fleet slot, which is the wrong shape
             * entirely — escorts converge on the player, not on a lattice.
             */
            float fx = player_x;
            float fy = player_y;
            float inner;
            float outer;
            float spd;
            float approach;
            float tr = 0.0f;

            nov_ship_motion_params(&n->cls, NULL, NULL, &tr);
            nov_escort_bands(tr, &inner, &outer);
            dx = fx - n->body.x;
            dy = fy - n->body.y;
            dist = sqrtf(dx * dx + dy * dy);
            spd = sqrtf(n->body.vx * n->body.vx + n->body.vy * n->body.vy);
            /* Closing rate toward slot (positive = approaching). */
            approach = 0.0f;
            if (dist > 1.0f) {
                approach = -(n->body.vx * dx + n->body.vy * dy) / dist;
            }
            err = nov_npc_heading_err(n, fx, fy);
            if (err > 8.0f) {
                n->body.turn = 1;
            } else if (err < -8.0f) {
                n->body.turn = -1;
            }
            if (fabsf(dx) > outer || fabsf(dy) > outer) {
                /* Beyond the outer band: close hard when nosed-in. */
                if (fabsf(err) < 25.0f) {
                    n->body.thrust = 1;
                }
            } else if (fabsf(dx) > inner || fabsf(dy) > inner) {
                /* Near: creep in; reverse if closing too fast. */
                if (approach > 50.0f || spd > 60.0f) {
                    n->body.thrust = -1;
                } else if (fabsf(err) < 20.0f && spd < 45.0f) {
                    n->body.thrust = 1;
                }
            } else {
                /* In slot: align with player; kill residual speed. */
                float herr = player_heading_deg - n->body.heading_deg;
                while (herr > 180.0f) {
                    herr -= 360.0f;
                }
                while (herr <= -180.0f) {
                    herr += 360.0f;
                }
                n->body.turn = 0;
                if (herr > 8.0f) {
                    n->body.turn = 1;
                } else if (herr < -8.0f) {
                    n->body.turn = -1;
                }
                if (spd > 15.0f) {
                    n->body.thrust = -1;
                } else {
                    n->body.thrust = 0;
                    /* Soft hold: bleed velocity so we do not orbit out. */
                    n->body.vx *= 0.90f;
                    n->body.vy *= 0.90f;
                }
            }
        } else if (n->has_dest) {
            /*
             * PE GoStel → FlyStel → KillSpd (00405590/00408150): fly in
             * with a 5° slack, slow to ×0.25 speed inside 500 px, brake
             * at 0.98/frame inside the turn-rate arrival radius, dock
             * once |v| < 0.35 px/frame.
             */
            if (nov_ai_move_goto(&n->mov, &n->body, &n->cls, n->dest_x,
                                 n->dest_y, dt)) {
                /*
                 * PE does not delete a docking ship: it clears the
                 * order, remembers the stellar and waits out a dwell
                 * timer — random(200)+300 frames, or random(75)+100
                 * for fighters (class flags2 & 2) — before flying on.
                 */
                int frames;

                /*
                 * A hypergate or wormhole is not a berth: the ship goes
                 * through and is gone from the system. Governments with
                 * Flags2 0x0040 / 0x0080 route their traffic this way in
                 * preference to a plain hyperspace jump, so this is a
                 * normal departure, not an edge case. Parking on the gate
                 * instead is what left ships loitering on top of them.
                 */
                if (n->dest_is_gate) {
                    t->gate_used = n->dest_spob;
                    n->alive = 0;
                    n->has_dest = 0;
                    n->dest_spob = -1;
                    n->dest_is_gate = 0;
                    continue;
                }
                frames = (n->cls.flags2 & 0x0002u) != 0u
                             ? (nov_rnd(75) + 100)
                             : (nov_rnd(200) + 300);
                n->has_dest = 0;
                n->ai_order = NOV_AIO_HIJACK;
                n->body.vx = 0.0f;
                n->body.vy = 0.0f;
                n->dock_dwell = (float)frames / 30.0f;
                n->docked_at = n->dest_spob;
                n->dest_spob = -1;
                printf("%s docked.\n", n->name);
                continue;
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->ai_state == NOV_AI_CRUISE && n->booty != 0u &&
                   !n->has_dest &&
                   nov_traffic_nearest_pickup(t, n->body.x, n->body.y,
                                              NULL) >= 0) {
            /*
             * PE Scoop (state 21): fly to the nearest floating pickup
             * and collect it on contact.
             */
            int pi = nov_traffic_nearest_pickup(t, n->body.x, n->body.y,
                                                NULL);
            float pdx = t->pickups[pi].x - n->body.x;
            float pdy = t->pickups[pi].y - n->body.y;
            if (pdx * pdx + pdy * pdy < 40.0f * 40.0f) {
                int got = nov_traffic_take_pickup(t, pi);
                if (got > 0) {
                    printf("%s scooped %d tons of cargo.\n", n->name, got);
                }
            } else {
                nov_ai_move_scoop(&n->mov, &n->body, &n->cls,
                                  t->pickups[pi].x, t->pickups[pi].y, dt);
                n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
            }
        } else if (n->assist_target) {
            /*
             * PE Refuel (9) / Repair (0xF) run their approach as
             * Chase (state 9): straight pursuit until 200 px, then a
             * velocity-matched intercept so the helper arrives with
             * the player rather than overshooting.
             */
            nov_ai_move_chase(&n->mov, &n->body, &n->cls, player_x, player_y,
                              dt);
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->parent >= 0 && n->parent < NOV_MAX_NPCS &&
                   t->npcs[n->parent].alive) {
            /*
             * PE FormFly (state 12) / ChaseSwarm (18): an idle fighter
             * keeps station on its carrier. Far out it flies in with
             * the goto steering; once within swarm range it holds
             * formation with the ChaseSwarm slack (turn + 20°).
             * Losing the carrier reverts it to a plain ship, as PE's
             * give-up rule does.
             */
            float pdx = t->npcs[n->parent].body.x - n->body.x;
            float pdy = t->npcs[n->parent].body.y - n->body.y;
            if (pdx * pdx + pdy * pdy <=
                NOV_AIM_CHASE_DIRECT * NOV_AIM_CHASE_DIRECT) {
                nov_ai_move_chase_swarm(&n->mov, &n->body, &n->cls,
                                        t->npcs[n->parent].body.x,
                                        t->npcs[n->parent].body.y, dt);
            } else {
                (void)nov_ai_move_goto(&n->mov, &n->body, &n->cls,
                                       t->npcs[n->parent].body.x,
                                       t->npcs[n->parent].body.y, dt);
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else {
            if (n->parent >= 0) {
                n->parent = -1; /* carrier gone → fight on alone */
            }
            /* No destination yet: hold station instead of milling about. */
            float spd = sqrtf(n->body.vx * n->body.vx +
                              n->body.vy * n->body.vy);
            if (spd > 20.0f) {
                n->body.thrust = -1;
            }
        }

        /*
         * PE steering scales thrust and the speed target per movement
         * state (VeerOff ×1.5, AfterBurn ×2.75 / cap ×1.8, FlyStel
         * approach ×0.25) on top of the A1 per-ship factor.
         */
        /*
         * Ionization: the charge bleeds off at the hull's Deionize rate,
         * and while it lasts the ship is "nearly immobilized" — the
         * factor scales both its speed target and its thrust.
         */
        n->ion = nov_ion_decay(n->ion, (int)n->cls.deionize, dt);
        {
            float mob = nov_ion_mobility(n->ion, (int)n->cls.ionize_max);

            nov_body_step_boost2(
                &n->body, &n->cls, dt,
                (n->speed_mult > 0.0f ? n->speed_mult : 1.0f) *
                    (n->mov.speed_mult > 0.0f ? n->mov.speed_mult : 1.0f) *
                    mob,
                (n->mov.thrust_mult > 1.0f ? n->mov.thrust_mult : 1.0f) *
                    mob);
        }
        n->mov.thrust_mult = 0.0f;
        n->mov.speed_mult = 1.0f;
        nov_body_wrap(&n->body, world_w, world_h);
        /*
         * Guided shots track whatever this ship is shooting at, and the
         * player's own jamming (oütf ModTypes 33-36) gets its roll
         * against each new seeker heading their way.
         */
        if (n->fof == NOV_FOF_HOSTILE && t->player_jam_set) {
            (void)nov_combat_apply_jamming(&n->combat, t->player_jam,
                                           t->jam_roll);
        }
        nov_combat_seek(&n->combat, dt, player_x, player_y,
                        n->fof == NOV_FOF_HOSTILE);
        nov_combat_step(&n->combat, dt);
    }

    /* PE ages the pickup table's lifetime field each frame, and the pod
     * coasts on the velocity it was dropped with (0041f800). */
    for (i = 0; i < NOV_MAX_PICKUPS; i++) {
        if (!t->pickups[i].alive) {
            continue;
        }
        t->pickups[i].x += t->pickups[i].vx * dt * 30.0f;
        t->pickups[i].y += t->pickups[i].vy * dt * 30.0f;
        t->pickups[i].life -= dt;
        if (t->pickups[i].life <= 0.0f) {
            t->pickups[i].alive = 0;
        }
    }

    for (i = 0; i < NOV_MAX_FX; i++) {
        nov_fx *f = &t->fx[i];
        if (!f->alive) {
            continue;
        }
        f->age += dt;
        if (f->age >= f->duration) {
            f->alive = 0;
            /* Borrowed from the pool's bööm cache — not ours to free. */
            memset(&f->sprite, 0, sizeof(f->sprite));
            f->has_sprite = 0;
        }
    }
}
