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

/* P<n> gates all n when no real counter is supplied. */
#define NOV_BITS_PAID_ALL 0x7fffffff

typedef struct nov_bits_ctx {
    int gender; /* 0 female, 1 male; default 1 if <0 */
    int paid;   /* 1 if registered; default 1 if <0 */
    /*
     * The shareware progress counter P<n> compares against
     * (DAT_0059799e): an unregistered player fails P<n> while n is at
     * or below it. 0 (the default) means "every P<n> is gated" — the
     * pre-argument behaviour — since no caller supplies the real
     * counter yet; a positive value engages the comparison.
     */
    int paid_count;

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
     * Cxxx / Exxx / Hxxx: change the player's ship to hull xxx. The
     * three differ only in what happens to the outfit rack, which is
     * why the mode rides alongside the id:
     *
     *   'C'  keep every outfit, add none of the hull's own
     *   'E'  keep every outfit, and add the hull's defaults
     *   'H'  keep only the persistent ones, and add the hull's defaults
     *
     * H's test is the PE's `flags & 0x24` — Bible 0x0004 (persistent
     * across a ship change) or 0x0020 (persistent across a scripted
     * one), which is nov_pilot_keep_persistent's by_mission case.
     *
     * PE: FUN_00449370 cases 'C', 'E', 'H'.
     */
    int ship_change;      /* hull id, or -1 for none this pass */
    char ship_change_mode; /* 'C', 'E' or 'H' */

    /*
     * Mxxx / Nxxx: move the player to system xxx. M puts them on the
     * first stellar with velocity zeroed; N keeps their coordinates
     * relative to the system centre.
     *
     * PE: FUN_00449370 cases 'M', 'N'.
     */
    int move_syst;      /* system id, or -1 */
    char move_syst_mode; /* 'M' or 'N' */

    /*
     * Txxx: rename the player's ship from a random line of STR# xxx,
     * with the old name substituted for every '*'.
     *
     * PE: FUN_00449370 case 'T'.
     */
    int rename_str; /* STR# id, or -1 */

    /* Yxxx destroy stellar / Uxxx regenerate it. */
    int destroy_spob[NOV_BITS_FX_MAX];
    int n_destroy_spob;
    int regen_spob[NOV_BITS_FX_MAX];
    int n_regen_spob;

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
