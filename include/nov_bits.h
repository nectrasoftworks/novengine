#ifndef NOV_BITS_H
#define NOV_BITS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Nova Bible: control bits b0..b9999 (10,000). */
enum { NOV_BITS_MAX = 10000 };

typedef struct nov_bits {
    unsigned char bytes[(NOV_BITS_MAX + 7) / 8];
} nov_bits;

/*
 * Optional context for test O/E and set side-effects (S/G/K/D/X/A/F…).
 * NULL ctx → defaults: G=1, P=1, O/E=0; set ops collect into ignored sinks
 * except bits; R() uses internal counter if rand_bit is NULL.
 */
enum { NOV_BITS_FX_MAX = 32 };

typedef struct nov_bits_ctx {
    int gender; /* 0 female, 1 male; default 1 if <0 */
    int paid;   /* 1 if registered; default 1 if <0 */

    /* Test Oxxx / Exxx — return 1 if true. */
    int (*has_outfit)(void *user, int outf_id);
    int (*explored)(void *user, int syst_id);
    void *user;

    /* R(): return 0 → first arm, 1 → second arm. NULL → alternate via counter. */
    int (*rand_bit)(void *user);
    int rand_counter; /* used when rand_bit is NULL */

    /* Set side-effect sinks (filled by nov_bits_apply_ctx). */
    int start_misn[NOV_BITS_FX_MAX];
    int n_start_misn;
    int grant_outf[NOV_BITS_FX_MAX];
    int n_grant_outf;
    int delete_outf[NOV_BITS_FX_MAX];
    int n_delete_outf;
    int rank_on[NOV_BITS_FX_MAX];
    int n_rank_on;
    int rank_off[NOV_BITS_FX_MAX];
    int n_rank_off;
    int explore_syst[NOV_BITS_FX_MAX];
    int n_explore;
    int abort_misn[NOV_BITS_FX_MAX];
    int n_abort_misn;
    int fail_misn[NOV_BITS_FX_MAX];
    int n_fail_misn;
    int play_sound[NOV_BITS_FX_MAX];
    int n_play_sound;
    /*
     * Qnnn: show message string nnn. The PE loads the string, converts
     * it Pascal-to-C, and — only when a mission slot is in scope — runs
     * it through ExpandDescTags (FUN_004444f0) against that slot before
     * displaying, so <PRK> and the mission tags resolve.
     */
    int show_msg[NOV_BITS_FX_MAX];
    int n_show_msg;

    /*
     * Which mission slot the expression is being applied on behalf of,
     * 0..15, or -1 for none. This is FUN_00448050's second argument:
     * that entry point stashes it in DAT_00776b00, runs the evaluator,
     * and clears it again, and the only operator that reads it is Q.
     * FUN_00448020 is the same call with no slot in scope.
     *
     * So a Qnnn inside a mission's OnAccept expands its tags, and the
     * identical string reached from a crön does not.
     */
    int misn_slot;
} nov_bits_ctx;

/* The PE only honours a mission slot in 0..15 (tested at 00449d97). */
#define NOV_BITS_MISN_SLOTS 16

void nov_bits_clear_all(nov_bits *b);
int nov_bits_test(const nov_bits *b, int bit);
void nov_bits_set(nov_bits *b, int bit);
void nov_bits_clear(nov_bits *b, int bit);
void nov_bits_toggle(nov_bits *b, int bit);

void nov_bits_ctx_init(nov_bits_ctx *ctx);

/* Test expression (Bible). Empty → true. */
int nov_bits_eval(const nov_bits *b, const char *expr);
int nov_bits_eval_ctx(const nov_bits *b, const char *expr, nov_bits_ctx *ctx);

/*
 * Set expression (Bible). Returns number of bit mutations.
 * Side-effects (S/G/K/D/X/A/F/P/…) recorded in ctx when non-NULL.
 * R(op1 op2) executes exactly one arm (rand_bit or alternating counter).
 *
 * PE: FUN_00449370 — close, the same operator set; ship, movement and UI
 * operators are recorded rather than performed.
 */
int nov_bits_apply(nov_bits *b, const char *expr);
int nov_bits_apply_ctx(nov_bits *b, const char *expr, nov_bits_ctx *ctx);

/*
 * Whether a Qnnn message collected through `ctx` should have its <...>
 * tags expanded before display — true only with a mission slot in scope.
 *
 * PE: FUN_00449370 — subset, the guard on its 'Q' arm.
 */
int nov_bits_msg_expands(const nov_bits_ctx *ctx);

#ifdef __cplusplus
}
#endif

#endif /* NOV_BITS_H */
