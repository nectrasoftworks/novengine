/*
 * The PE ship runtime record (DAT_005912a0 model): IsDisabled and
 * PropagateJumpToEscorts.
 */
#include "nov_ai.h"
#include "nov_shiprt.h"

#include <stdio.h>

static int fails;

/* Walks 0,1,2,... so the rejection loop visits every slot. */
static int rnd_seq(int n)
{
    static int k;

    return (n > 0) ? (k++ % n) : 0;
}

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
    nov_shiprt_table t;

    nov_shiprt_init(&t);
    expect(t.ship[5].self == 5, "each slot knows its own index");
    expect(t.ship[5].parent == -1 && t.ship[5].bay_slot == -1,
           "and starts with no parent and no bay");

    /* IsDisabled (PE FUN_004688e0): two reasons, either suffices. */
    {
        nov_shiprt *s = &t.ship[1];

        s->armor = 50.0f;
        s->disable_timer = 0.0f;
        expect(!nov_shiprt_disabled(s), "armed and timer idle is not disabled");
        s->disable_timer = 0.5f;
        expect(nov_shiprt_disabled(s), "a running disable timer disables");
        s->disable_timer = 0.0f;
        s->armor = 0.0f;
        expect(nov_shiprt_disabled(s), "zero armor disables — at zero, not below");
        s->armor = -5.0f;
        expect(nov_shiprt_disabled(s), "and below zero stays disabled");
        s->armor = 50.0f;
        expect(!nov_shiprt_disabled(NULL) , "NULL is safe");
    }

    /* The follow state (PE FUN_004106b0). */
    {
        nov_shiprt *s = &t.ship[2];

        s->order = NOV_AIO_FIGHTSH;
        s->target = 7;
        s->hold_96 = 3;
        s->hyper_count = 0.0f;
        nov_shiprt_begin_hyper_follow(s, 1234u);
        expect(s->order == NOV_AIO_HYPPR, "the order becomes HypPr");
        expect(s->target == NOV_SHIPRT_TARGET_NONE, "the target is dropped");
        expect(s->hold_96 == 0, "the +0x96 hold is cleared");
        expect(s->hyper_count == 1.0f && s->hyper_stamp == 1234u,
               "an idle countdown is seeded and stamped");

        /* A countdown already running keeps its own timing. */
        s->hyper_count = 0.4f;
        s->hyper_stamp = 99u;
        nov_shiprt_begin_hyper_follow(s, 5678u);
        expect(s->hyper_count == 0.4f && s->hyper_stamp == 99u,
               "a running countdown is left alone");
    }

    /* PropagateJumpToEscorts (PE FUN_00422340). */
    {
        int sent;

        nov_shiprt_init(&t);
        t.ship[0].alive = 1;
        t.ship[0].hyper_count = 0.8f;
        t.ship[0].hyper_stamp = 400u;

        /* An escort, a carried fighter, a stranger, a dead escort. */
        t.ship[1].alive = 1;
        t.ship[1].parent = 0;
        t.ship[2].alive = 1;
        t.ship[2].parent = 0;
        t.ship[2].bay_slot = 0; /* aboard a carrier */
        t.ship[3].alive = 1;
        t.ship[3].parent = 5;
        t.ship[4].alive = 0;
        t.ship[4].parent = 0;

        sent = nov_shiprt_propagate_jump(&t, 0, 777u);
        expect(sent == 1, "exactly the live, un-bayed escort is sent");
        expect(t.ship[1].order == NOV_AIO_HYPPR, "and enters HypPr");
        expect(t.ship[1].hyper_count == 0.8f &&
                   t.ship[1].hyper_stamp == 400u,
               "carrying the leader's countdown and stamp");
        /*
         * The countdown guard in the follow call sees the COPIED value,
         * already positive, so the escort keeps the leader's timing and
         * the now_ticks argument goes unused. That chain is the point of
         * the copy happening before the call.
         */
        expect(t.ship[1].hyper_stamp != 777u,
               "the leader's stamp wins over now");
        expect(t.ship[1].target == NOV_SHIPRT_TARGET_NONE,
               "the -2 target store is dead: the follow call overwrites it");
        expect(t.ship[2].order != NOV_AIO_HYPPR,
               "a carried fighter is not dragged through");
        expect(t.ship[3].order != NOV_AIO_HYPPR,
               "a stranger's escort is untouched");

        expect(nov_shiprt_propagate_jump(NULL, 0, 0u) == 0, "NULL is safe");
        expect(nov_shiprt_propagate_jump(&t, -1, 0u) == 0 &&
                   nov_shiprt_propagate_jump(&t, NOV_SHIPRT_MAX, 0u) == 0,
               "an out-of-range leader sends nobody");
    }

    /* Battle assistance (PE FUN_00410b00). */
    {
        nov_shiprt *h;

        nov_shiprt_init(&t);
        h = &t.ship[10];
        h->alive = 1;
        h->syst = 7;
        h->target = 5;

        /* Nobody attacking: the helper drops its own target. */
        expect(nov_shiprt_assist(&t, 10, rnd_seq) == 0,
               "with no attacker there is nobody to fight");
        expect(h->target == NOV_SHIPRT_TARGET_NONE,
               "and the helper clears its target");

        /* One attacker among many ships. */
        t.ship[3].alive = 1;
        t.ship[3].syst = 7;
        t.ship[3].target = NOV_SHIPRT_PLAYER;
        t.ship[3].order = NOV_AIO_FIGHTSH;
        t.ship[3].armor = 50.0f;
        /* Distractors: wrong system, wrong order, disabled, exempt. */
        t.ship[4] = t.ship[3];
        t.ship[4].self = 4;
        t.ship[4].syst = 9;
        t.ship[5] = t.ship[3];
        t.ship[5].self = 5;
        t.ship[5].order = NOV_AIO_WAIT;
        t.ship[6] = t.ship[3];
        t.ship[6].self = 6;
        t.ship[6].armor = 0.0f;
        t.ship[7] = t.ship[3];
        t.ship[7].self = 7;
        t.ship[7].exempt = 1;

        expect(nov_shiprt_assist(&t, 10, rnd_seq) == 1,
               "an attacker in-system is found");
        expect(h->target == 3, "and it is the real one, not a distractor");
        expect(h->order == NOV_AIO_FIGHTSH, "the helper turns to fight");

        /* DefRet counts as attacking too — a fleeing attacker is fair. */
        t.ship[3].order = NOV_AIO_DEFRET;
        h->target = NOV_SHIPRT_TARGET_NONE;
        expect(nov_shiprt_assist(&t, 10, rnd_seq) == 1,
               "a retreating attacker still counts");
    }

    printf(fails ? "nov_test_shiprt: FAILED (%d)\n"
                 : "nov_test_shiprt: ALL PASS\n",
           fails);
    return fails ? 1 : 0;
}
