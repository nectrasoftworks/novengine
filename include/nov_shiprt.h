#ifndef NOV_SHIPRT_H
#define NOV_SHIPRT_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The PE's per-ship runtime record — the thing MISSING-RUNTIME.md's
 * DEFERRED list keeps needing. The PE keeps 64 of these in the table at
 * DAT_005912a0, stride 0xc948, slot 0 the player, and nearly every
 * function in the deferred set indexes into it.
 *
 * This is a clean-room model of the fields we have actually seen read or
 * written, not a byte-for-byte reproduction of a 51528-byte record. The
 * offset each field mirrors is recorded so the next decompile can be
 * checked against it:
 *
 *   +0x18/+0x1c  f32  world x, y
 *   +0x3c        f32  disable timer, seconds; > 0 means disabled
 *   +0x50        f32  hyper countdown; > 0 means winding up to jump
 *   +0x58        f32  armor; <= 0 also reads as disabled
 *   +0x70        i16  target ship index, -1 none
 *   +0x74        i16  system
 *   +0x76        i16  ship class index
 *   +0x86        i16  own slot index (0 = player)
 *   +0x88        i16  AiType
 *   +0x8c        i16  carrier bay slot, -1 = not a carried fighter
 *   +0x96        i16  cleared when a jump order lands; role unidentified
 *   +0x98        i16  government
 *   +0x9a        i16  parent slot, -1 none (escorts and fighters)
 *   +0xa4        u32  hyper start timestamp (60 Hz ticks)
 *   +0xb8        u8   alive
 *   +0xc8c8      i16  AI order (nov_ai_order)
 *   +0xc8d0      i16  0x3ff = scanned marker
 *   +0xc8d2      i16  mission slot
 */

enum { NOV_SHIPRT_MAX = 64, NOV_SHIPRT_PLAYER = 0 };

/* +0x70 sentinel: no target. */
#define NOV_SHIPRT_TARGET_NONE (-1)
/*
 * +0x70 sentinel written by PropagateJumpToEscorts — and dead on arrival:
 * FUN_00422340 stores -2, then calls FUN_004106b0 on the same ship, which
 * stores -1 over it. Kept as a name because hyperspace.md used to claim
 * "sets their order 0xfffe", which was wrong twice — it is the target
 * field, not the order, and the value never survives the call below it.
 */
#define NOV_SHIPRT_TARGET_FOLLOW (-2)

typedef struct nov_shiprt {
    int     alive;         /* +0xb8 */
    float   x;             /* +0x18 */
    float   y;             /* +0x1c */
    float   disable_timer; /* +0x3c */
    float   hyper_count;   /* +0x50 */
    float   armor;         /* +0x58 */
    nov_i16 target;        /* +0x70 */
    nov_i16 syst;          /* +0x74 */
    nov_i16 class_idx;     /* +0x76 */
    nov_i16 self;          /* +0x86 */
    nov_i16 ai_type;       /* +0x88 */
    nov_i16 bay_slot;      /* +0x8c */
    nov_i16 hold_96;       /* +0x96 */
    nov_i16 govt;          /* +0x98 */
    nov_i16 parent;        /* +0x9a */
    nov_u32 hyper_stamp;   /* +0xa4 */
    nov_i16 order;         /* +0xc8c8 */
    nov_i16 scan_marker;   /* +0xc8d0 */
    nov_i16 misn_slot;     /* +0xc8d2 */
    /*
     * FUN_004687b0's verdict, precomputed. That predicate rules a ship
     * out of being engaged or assisted against: true when its government
     * carries flags 0x0800 (outside the relations graph) or its mission
     * slot is in state 5, disabled-for-capture. We store the answer
     * rather than the inputs, since the mission-state half reads the
     * mïsn runtime we do not model per ship yet.
     */
    int     exempt;
} nov_shiprt;

typedef struct nov_shiprt_table {
    nov_shiprt ship[NOV_SHIPRT_MAX];
} nov_shiprt_table;

/* Clear the table; every slot dead, every index self-consistent. */
void nov_shiprt_init(nov_shiprt_table *t);

/*
 * Is this ship disabled? Two independent reasons and the PE tests them
 * in this order: the disable timer at +0x3c still running, or armor at
 * +0x58 at (or below) zero. Both compare against 0.0 exactly
 * (_DAT_00575744).
 *
 * PE: FUN_004688e0 [IsDisabled] — match.
 */
int nov_shiprt_disabled(const nov_shiprt *s);

/*
 * Put one ship into the follow-parent-into-hyperspace state: order
 * HypPr (11), the +0x96 hold cleared, target cleared to -1, and — only
 * if its countdown is not already running — the countdown seeded to 1.0
 * and the start stamp set to `now_ticks`.
 *
 * That guard is why an escort that was already winding up its own jump
 * keeps its own timing when the leader jumps.
 *
 * PE: FUN_004106b0 — match.
 */
void nov_shiprt_begin_hyper_follow(nov_shiprt *s, nov_u32 now_ticks);

/*
 * The leader at `leader` jumps: every live escort of it — parent equal
 * to the leader's slot, and NOT a carried fighter (bay_slot -1) — copies
 * the leader's countdown and start stamp and enters the follow state.
 * Fighters stay aboard; they are recovered, not dragged through.
 *
 * Returns how many escorts were sent.
 *
 * PE: FUN_00422340 [PropagateJumpToEscorts] — match, including the dead
 * -2 target store (see NOV_SHIPRT_TARGET_FOLLOW).
 */
int nov_shiprt_propagate_jump(nov_shiprt_table *t,
                              int leader,
                              nov_u32 now_ticks);

/*
 * Battle assistance — what a hailed ship with rank flag 0x0400 in play
 * does when asked for help. It counts the ships currently attacking the
 * player (targeting slot 0, order DefRet or FightSh, alive, not exempt,
 * not disabled, in the helper's system). None: the helper clears its
 * target and the answer is 0. Otherwise it picks one of them and turns
 * on it — order FightSh — and the answer is 1.
 *
 * The pick is rejection sampling, reproduced as such: the PE rolls
 * rnd(63)+1 and rerolls until the slot qualifies, rather than choosing
 * among the ones it counted. With one attacker in 63 slots that is a
 * long loop, and it is the PE's loop. `rnd` takes an exclusive bound.
 *
 * PE: FUN_00410b00 — match.
 */
int nov_shiprt_assist(nov_shiprt_table *t, int helper, int (*rnd)(int));

/*
 * Formation spacing for a fleet, from the largest hull in it.
 * `max_sprite_size` is the biggest sprite dimension over the leader and
 * every follower; a ship whose sprite cannot be measured contributes the
 * PE's default 64. The spacing is that size scaled by 0.6
 * (_DAT_005751a8), rounded half away from zero, and capped at 60 px —
 * so any fleet whose biggest ship is 100 px or more flies at the cap.
 *
 * PE: FUN_00413990 — subset, the spacing arithmetic; the walk that finds
 * the followers and stores the result per ship stays with the caller.
 */
#define NOV_SHIPRT_SPRITE_DEFAULT 64
int nov_shiprt_fleet_spacing(int max_sprite_size);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SHIPRT_H */
