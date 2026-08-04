#include "nov_shiprt.h"

#include "nov_ai.h"

#include <string.h>

/*
 * PE: none — the PE's table is a zeroed global; ours is caller-owned.
 */
void nov_shiprt_init(nov_shiprt_table *t)
{
    int i;

    if (t == NULL) {
        return;
    }
    memset(t, 0, sizeof(*t));
    for (i = 0; i < NOV_SHIPRT_MAX; i++) {
        t->ship[i].self = (nov_i16)i;
        t->ship[i].target = NOV_SHIPRT_TARGET_NONE;
        t->ship[i].bay_slot = -1;
        t->ship[i].parent = -1;
        t->ship[i].syst = -1;
        t->ship[i].misn_slot = -1;
    }
}

/*
 * PE: FUN_004688e0 [IsDisabled] — match.
 */
int nov_shiprt_disabled(const nov_shiprt *s)
{
    if (s == NULL) {
        return 0;
    }
    if (s->disable_timer > 0.0f) {
        return 1;
    }
    return (s->armor <= 0.0f) ? 1 : 0;
}

/*
 * PE: FUN_004106b0 — match.
 */
void nov_shiprt_begin_hyper_follow(nov_shiprt *s, nov_u32 now_ticks)
{
    if (s == NULL) {
        return;
    }
    s->order = (nov_i16)NOV_AIO_HYPPR;
    s->hold_96 = 0;
    s->target = NOV_SHIPRT_TARGET_NONE;
    if (s->hyper_count <= 0.0f) {
        s->hyper_count = 1.0f;
        s->hyper_stamp = now_ticks;
    }
}

/*
 * PE: FUN_00422340 [PropagateJumpToEscorts] — match.
 *
 * The -2 target store is reproduced even though the very next call
 * overwrites it with -1, because reproducing it is cheaper than a
 * comment explaining why we "optimised out" a store someone can see in
 * the listing at 00422340.
 */
int nov_shiprt_propagate_jump(nov_shiprt_table *t,
                              int leader,
                              nov_u32 now_ticks)
{
    const nov_shiprt *lead;
    int i;
    int sent = 0;

    if (t == NULL || leader < 0 || leader >= NOV_SHIPRT_MAX) {
        return 0;
    }
    lead = &t->ship[leader];
    /* The PE walks slots 1..63; slot 0 (the player) is never an escort. */
    for (i = 1; i < NOV_SHIPRT_MAX; i++) {
        nov_shiprt *e = &t->ship[i];

        if (!e->alive || e->parent != lead->self || e->bay_slot != -1) {
            continue;
        }
        e->hyper_count = lead->hyper_count;
        e->hyper_stamp = lead->hyper_stamp;
        e->target = NOV_SHIPRT_TARGET_FOLLOW;
        nov_shiprt_begin_hyper_follow(e, now_ticks);
        sent++;
    }
    return sent;
}

/*
 * The attacker test all of FUN_00410b00 shares: alive, not exempt, not
 * disabled, targeting the player, order DefRet or FightSh, and in the
 * helper's system.
 *
 * PE: FUN_00410b00 — subset, its per-slot condition.
 */
static int attacking_player(const nov_shiprt_table *t,
                            const nov_shiprt *helper,
                            int slot)
{
    const nov_shiprt *s = &t->ship[slot];

    if (slot == helper->self || slot == NOV_SHIPRT_PLAYER) {
        return 0;
    }
    if (!s->alive || s->exempt || nov_shiprt_disabled(s)) {
        return 0;
    }
    if (s->target != NOV_SHIPRT_PLAYER) {
        return 0;
    }
    if (s->order != (nov_i16)NOV_AIO_DEFRET &&
        s->order != (nov_i16)NOV_AIO_FIGHTSH) {
        return 0;
    }
    return (s->syst == helper->syst) ? 1 : 0;
}

/*
 * PE: FUN_00410b00 — match, including the rejection-sampled pick.
 */
int nov_shiprt_assist(nov_shiprt_table *t, int helper, int (*rnd)(int))
{
    nov_shiprt *h;
    int i;
    int n = 0;

    if (t == NULL || helper < 0 || helper >= NOV_SHIPRT_MAX || rnd == NULL) {
        return 0;
    }
    h = &t->ship[helper];
    for (i = 1; i < NOV_SHIPRT_MAX; i++) {
        if (attacking_player(t, h, i)) {
            n++;
        }
    }
    if (n < 1) {
        h->target = NOV_SHIPRT_TARGET_NONE;
        return 0;
    }
    /*
     * Roll slots until one qualifies. The count above guarantees a
     * qualifying slot exists, so the PE's unbounded loop terminates;
     * ours keeps a generous cap purely so a broken rnd cannot hang the
     * process, and falls back to the first qualifier if it trips.
     */
    for (i = 0; i < 100000; i++) {
        int pick = rnd(0x3f) + 1;

        if (pick == helper || pick == NOV_SHIPRT_PLAYER ||
            pick >= NOV_SHIPRT_MAX) {
            continue;
        }
        if (attacking_player(t, h, pick)) {
            h->target = (nov_i16)pick;
            h->order = (nov_i16)NOV_AIO_FIGHTSH;
            return 1;
        }
    }
    for (i = 1; i < NOV_SHIPRT_MAX; i++) {
        if (attacking_player(t, h, i)) {
            h->target = (nov_i16)i;
            h->order = (nov_i16)NOV_AIO_FIGHTSH;
            return 1;
        }
    }
    return 0;
}

/*
 * PE: FUN_00413990 — subset, the spacing arithmetic.
 */
int nov_shiprt_fleet_spacing(int max_sprite_size)
{
    float f;
    int v;

    if (max_sprite_size <= 0) {
        max_sprite_size = NOV_SHIPRT_SPRITE_DEFAULT;
    }
    f = (float)max_sprite_size * 0.6f;
    v = (int)(f + 0.5f);
    if (v > 60) {
        v = 60;
    }
    if (v < 24) {
        v = 24; /* the PE's floor (0x18) beside its 0x3c ceiling */
    }
    return v;
}
