#ifndef NOV_AI_H
#define NOV_AI_H

#include "nov_govt.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * NPC AI decision layer — clean-room port of PE AI_Routines 00401000 and its
 * per-AiType handlers. docs/re/ai-and-npcs.md.
 *
 * PE keeps TWO fields per ship:
 *   ship+0xc8c8  AI **order**  — what it wants (names via FUN_0040db70)
 *   ship+0xc8ca  movement state — how it is flying (names via AIStateName
 *                0040ddc0); rendered in the debug readout 0045f530.
 * This module models the order layer; the engine's steering supplies motion.
 */
typedef enum nov_ai_order {
    NOV_AIO_HIJACK = 0,  /* idle / decide (PE "HiJack") */
    NOV_AIO_GOSTEL = 1,  /* fly to a stellar */
    NOV_AIO_HYPOUT = 2,  /* leave the system */
    NOV_AIO_DEFRET = 3,  /* defensive retreat */
    NOV_AIO_FIGHTSH = 4, /* fight a ship */
    NOV_AIO_GOHOME = 5,
    NOV_AIO_WAIT = 6,
    NOV_AIO_INSPECT = 7, /* police scan of the player */
    NOV_AIO_JUMPIN = 8,
    NOV_AIO_REFUEL = 9,
    NOV_AIO_FLYPR = 10,  /* fly to parent */
    NOV_AIO_HYPPR = 11,  /* hyper with parent */
    NOV_AIO_PROTECT = 12,
    NOV_AIO_PLUNDER = 13,
    NOV_AIO_UNPLUNDER = 14,
    NOV_AIO_REPAIR = 15,
    NOV_AIO_ATKASTER = 16,
    NOV_AIO_SCOOP = 17,
    NOV_AIO_DESTSTE = 18,
    /*
     * The last four names come out of the PE's own order namer,
     * FUN_0040db70, which maps each order to a Pascal string it logs.
     * They were missing here because nothing in our AI reaches them yet.
     */
    NOV_AIO_CONFUSED = 19,   /* PE "Confused" */
    NOV_AIO_GOHGATE = 20,    /* PE "GoHGate": head for a hypergate */
    NOV_AIO_EMERGE = 21,     /* PE "Emerge": arriving, not yet flying */
    NOV_AIO_COUNTWAIT = 22   /* PE 0x16: busy, handler returns immediately */
} nov_ai_order;

/*
 * Is this ship still emerging from a gate or a jump? The police scanner
 * asks before deciding whether to want a look at it (FUN_00464a90 calls
 * this first and gives up when it answers yes), so a ship is never
 * inspected on the frame it arrives.
 *
 * PE: FUN_004159c0 — match.
 */
int nov_ai_order_is_emerging(int order);

/*
 * Is this ship fighting another ship? Order 4, on its own. The PE keeps
 * this as its own function rather than comparing inline, and calls it
 * from the frame loop.
 *
 * PE: FUN_00410f00 — match.
 */
int nov_ai_order_is_fighting(int order);

/*
 * Is this ship plundering — order 13, on its own. The docs had this
 * filed as a "capture-intent guard set at fire time"; the function is
 * one compare.
 *
 * PE: FUN_00415e80 — match.
 */
int nov_ai_order_is_plundering(int order);

/*
 * Does this order leave the ship free to pick a fight?
 *
 * The PE spells the complement out as a run of inequalities — 5, 7, 9,
 * 10, 11, 12, 15 and, at one of the two sites, 18 — rather than as a
 * range, and the two sites disagree about 18. `include_deststel` picks
 * which: FUN_0040faa0 counts DestStel as busy, FUN_0040fc00 does not.
 *
 * Reading the list back: GoHome, Inspect, Refuel, FlyPr, HypPr, Protect
 * and Repair. Every one is a ship already committed to going somewhere
 * or doing something to another ship.
 *
 * PE: FUN_0040faa0 / FUN_0040fc00 — subset, the order test they share.
 */
int nov_ai_order_is_available(int order, int include_deststel);

/* Bible AiType (dëde / shïp), the PE dispatch selector at ship+0x88. */
typedef enum nov_ai_type {
    NOV_AITYPE_WIMPY_TRADER = 1,
    NOV_AITYPE_BRAVE_TRADER = 2,
    NOV_AITYPE_WARSHIP = 3,
    NOV_AITYPE_INTERCEPTOR = 4,
    NOV_AITYPE_ESCORT = 5,
    /*
     * PE 0047e470: a wingman the player hired flies as AiType 6, which is
     * what the comm menu keys off to offer orders instead of small talk.
     * Dismissing one restores the hull's own type.
     */
    NOV_AITYPE_PLAYER_ESCORT = 6
} nov_ai_type;

/*
 * PE courage class (ship+0xc8cc) → shield fraction at which a warship
 * retreats. 1 → 0.30 (DAT_00575048), 2 → 0.15 (DAT_00575050), 4 → never.
 */
enum { NOV_AI_COURAGE_TIMID = 1, NOV_AI_COURAGE_BRAVE = 2,
       NOV_AI_COURAGE_FEARLESS = 4 };

#define NOV_AI_RETREAT_TIMID 0.30f
#define NOV_AI_RETREAT_BRAVE 0.15f
/* Odds check gate: shields below half max (PE DAT_00575038). */
#define NOV_AI_ODDS_SHIELD_GATE 0.5f
/* Distance at which a brave trader fights back (PE 0x4e3 per axis). */
#define NOV_AI_BRAVE_FIGHT_DIST 1251.0f

/* Inputs for one AI decision — all engine-side facts, no globals. */
typedef struct nov_ai_in {
    int   ai_type;      /* nov_ai_type */
    int   order;        /* current nov_ai_order */
    int   disabled;     /* ship is disabled/derelict → PE returns early */
    int   has_target;   /* +0x70 != -1 */
    float target_dx;    /* target − self, per axis (PE compares abs each) */
    float target_dy;
    int   target_alive;
    int   took_damage;  /* +0x96 > 0 (grudge) */
    int   parent_is_player; /* +0x9a == 0 */
    int   has_parent;   /* +0x9a != -1 */
    int   hypering;     /* +0x50 > 0 → most transitions are suppressed */
    float shields;
    float max_shields;
    int   courage_class;   /* +0xc8cc */
    /*
     * The attached përs's Coward percentage; pers_attached 0 leaves the
     * courage class in charge. The PE (FUN_00402e50) takes the retreat
     * threshold from the përs whenever +0xc8d0 names one.
     */
    int   pers_attached;
    int   pers_coward;
    float odds;            /* +0xc914 from CalcAIOdds */
    float govt_max_odds;   /* govt MaxOdds ratio (govt+0x60) */
    int   govt_retreats;   /* govt flag 0x0010 */
    int   can_hyper;       /* fuel/jump available */
    int   stellar_target;  /* a stellar is available to fly to */
    int   enemy_available; /* an enemy is in system to acquire */
    int   is_police;       /* govt Flags2 police-scan bit for Inspect */
    int   player_scanned;  /* already inspected this player */
} nov_ai_in;

typedef struct nov_ai_out {
    int order;        /* new nov_ai_order */
    int clear_target; /* set target to -1 */
    int take_target;  /* acquire the available enemy as target */
    int begin_hyper;  /* PE FUN_00410670 */
} nov_ai_out;

/*
 * One PE AI tick for a ship. Mirrors the handler for in->ai_type:
 *   1 wimpy trader  00402860   2 brave trader 00402bd0
 *   3 warship       00402e50   4 interceptor  00403de0
 *   5 escort/other  004048a0 (treated as warship-like, PE shares most rules)
 *
 * Three more handler VARIANTS exist that this dispatch folds in rather
 * than reproduces: FUN_00402980 for a carrier fighter (bay flags
 * +0x9ec & 3 with no parent), FUN_004038b0 for a warship whose
 * government carries the patrol flag 0x1000, and FUN_00405120 for an
 * NPC's own escort (parent set). Their order-layer differences are
 * small — the steering under them is the part not ported.
 *
 * PE: FUN_00401000 [AI_Routines] — subset, the order layer of the
 * per-AiType handlers.
 */
void nov_ai_decide(const nov_ai_in *in, nov_ai_out *out);

/*
 * Retreat rules, split out for testing.
 * Shield rule (all warship-ish types): shields < max × class fraction, no
 * parent, and the govt retreats → DEFRET.
 *
 * PE: FUN_00402e50 — match.
 */
int nov_ai_retreat_on_shields(float shields,
                              float max_shields,
                              int courage_class,
                              int has_parent,
                              int govt_retreats,
                              int has_target,
                              int pers_attached,
                              int pers_coward);
/*
 * Odds rule: only while shields are below half, and only when the govt
 * retreats — flee when the enemy/friend strength ratio exceeds MaxOdds.
 *
 * PE: FUN_00402e50 — close, PE can double the tolerated odds when a
 * system defence fleet is on call.
 */
int nov_ai_retreat_on_odds(float shields,
                           float max_shields,
                           float odds,
                           float govt_max_odds,
                           int govt_retreats);

/*
 * Shield fraction at which courage_class retreats (0 = never).
 *
 * PE: FUN_00402e50 — subset, the class thresholds; PE prefers an
 * attached përs's own fraction.
 */
float nov_ai_retreat_fraction(int courage_class);

#ifdef __cplusplus
}
#endif

#endif /* NOV_AI_H */
