/*
 * Hypergate animation (PE 0042cd10, gate branch): the frame strip splits
 * at CustPicID into an opening half and a working half. In use: open
 * once, then loop only the working half. Out of use: finish the working
 * strip, then play the opening backwards and rest closed at frame 0.
 *
 * Regression guard for the "gates loop opening endlessly" report — the
 * first fix (0b9809f) gated whether a gate animates but still cycled the
 * whole strip modulo, so a lit gate opened and shut over and over.
 */
#include "nov_world.h"
#include "nov_spob.h"

#include <stdio.h>
#include <string.h>

static int g_fail = 0;

static void expect(int c, const char *m)
{
    if (c) {
        printf("ok: %s\n", m);
    } else {
        printf("FAIL: %s\n", m);
        g_fail = 1;
    }
}

/* One anim step of exactly one frame period. */
static void tick(nov_stellar *st)
{
    nov_stellar_anim_step(st, st->anim_delay, NULL);
}

static void make_gate(nov_stellar *st, int frames, int cust_pic_id)
{
    memset(st, 0, sizeof(*st));
    st->valid = 1;
    st->spob.flags2 = NOV_SPOB2_HYPERGATE;
    st->spob.cust_pic_id = (nov_i16)cust_pic_id;
    st->spob.frame0_bias = 0;
    st->has_sprite = 1;
    st->sprite.frame_count = frames;
    st->anim_delay = 0.1f;
    st->frame = 0;
}

int main(void)
{
    nov_stellar st;
    int i;

    /* Closed idle gate: does not animate, frame stays shut. */
    make_gate(&st, 8, 4);
    expect(nov_stellar_animates(&st) == 0, "closed idle gate is still");
    tick(&st);
    expect(st.frame == 0, "closed idle gate stays on frame 0");

    /* Lit: opens 0->split one frame at a time. */
    st.gate_active = 10.0f;
    expect(nov_stellar_animates(&st) == 1, "lit gate animates");
    tick(&st);
    expect(st.frame == 1, "opening advances");
    tick(&st);
    tick(&st);
    tick(&st);
    expect(st.frame == 4, "opened to the split frame");

    /* Lit: loops only the working half [split, frames). */
    for (i = 0; i < 16; i++) {
        tick(&st);
        expect(st.frame >= 4 && st.frame <= 7,
               "lit gate stays in the working half");
        if (g_fail) {
            break;
        }
    }

    /* Latch expires: finish the strip, drop below split, close to 0. */
    st.gate_active = 0.0f;
    st.frame = 5;
    tick(&st); /* 6 */
    tick(&st); /* 7 */
    tick(&st); /* wraps to split-1 = 3 */
    expect(st.frame == 3, "unlit gate drops out of the working half");
    expect(nov_stellar_animates(&st) == 1, "closing gate still animates");
    tick(&st);
    tick(&st);
    tick(&st);
    expect(st.frame == 0, "gate closes back down to frame 0");
    expect(nov_stellar_animates(&st) == 0, "closed gate is still again");
    tick(&st);
    expect(st.frame == 0, "and stays closed");

    /* CustPicID out of range falls back to half the strip. */
    make_gate(&st, 8, 0);
    st.gate_active = 10.0f;
    for (i = 0; i < 4; i++) {
        tick(&st);
    }
    expect(st.frame == 4, "split defaults to (frames+1)/2");
    for (i = 0; i < 9; i++) {
        tick(&st);
        expect(st.frame >= 4, "default split working loop holds");
        if (g_fail) {
            break;
        }
    }

    /* The gate timer burns down even without frames to animate. */
    make_gate(&st, 8, 4);
    st.gate_active = 0.05f;
    nov_stellar_anim_step(&st, 0.2f, NULL);
    expect(st.gate_active == 0.0f, "gate light burns out");

    /*
     * nov_world_step is the other way stellars get animated — the hyper
     * backdrop uses it. It used to cycle the strip modulo on its own,
     * which reopened a gate that had settled shut, and ran alongside
     * nov_stellar_anim_step in the space tick so everything advanced at
     * double rate. It now defers to the same animator.
     */
    {
        nov_world w;
        int j;

        memset(&w, 0, sizeof(w));
        w.stellar_count = 1;
        make_gate(&w.stellars[0], 8, 4);
        for (j = 0; j < 50; j++) {
            nov_world_step(&w, 0.1f);
        }
        expect(w.stellars[0].frame == 0,
               "world_step leaves a closed gate shut");

        /* And an ordinary animated stellar advances once per delay. */
        memset(&w, 0, sizeof(w));
        w.stellar_count = 1;
        w.stellars[0].valid = 1;
        w.stellars[0].has_sprite = 1;
        w.stellars[0].sprite.frame_count = 16;
        w.stellars[0].anim_delay = 0.1f;
        w.stellars[0].frame = 0;
        for (j = 0; j < 5; j++) {
            nov_world_step(&w, 0.1f);
        }
        expect(w.stellars[0].frame == 5,
               "and advances one frame per AnimDelay, not two");
    }

    /*
     * AnimDelay 0 animates EVERY frame (the 35 shipped hypergates are
     * all in the zero bucket), where it used to freeze.
     */
    {
        nov_stellar z;

        make_gate(&z, 8, 4);
        z.anim_delay = 0.0f;
        z.gate_active = 10.0f;
        nov_stellar_anim_step(&z, 0.033f, NULL);
        expect(z.frame == 1, "AnimDelay 0 steps a lit gate every frame");
    }

    /*
     * A wormhole (flags2 0x2200) takes the PLAIN strip, not the gate
     * branch — it cycles rather than opening and closing.
     */
    {
        nov_stellar wh;

        memset(&wh, 0, sizeof(wh));
        wh.valid = 1;
        wh.spob.flags2 = NOV_SPOB2_WORMHOLE;
        wh.has_sprite = 1;
        wh.sprite.frame_count = 8;
        wh.anim_delay = 0.1f;
        wh.frame = 0;
        nov_stellar_anim_step(&wh, 0.1f, NULL);
        expect(wh.frame == 1, "a wormhole animates on the plain strip");
    }

    if (g_fail) {
        printf("nov_test_gate: FAIL\n");
        return 1;
    }
    printf("nov_test_gate: ALL PASS\n");
    return 0;
}
