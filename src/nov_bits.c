#include "nov_bits.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/*
 * Clean-room control-bit VM from Nova Bible test/set grammar
 * (EV Nova Documentation/Nova Bible.txt "Nova control bits").
 *
 * The PE's own VM is now located (GHIDRA-BIBLE §17 #4 is closed): a test
 * expression goes through FUN_00447f20, which validates the first token
 * and normalises the string into the scratch buffer at DAT_007c8a10, then
 * FUN_00449020 evaluates it with FUN_00448be0 reading one token at a time.
 * A set expression goes through FUN_00448020 into the operator switch in
 * FUN_00449370. The bits themselves are 10000 bytes at DAT_005914cc.
 */

/*
 * PE: none — the PE clears its 10000-byte bit array at DAT_005914cc inline
 * when a pilot is created or loaded.
 */
void nov_bits_clear_all(nov_bits *b)
{
    if (b == NULL) {
        return;
    }
    memset(b, 0, sizeof(*b));
}

/*
 * PE: FUN_00448be0 — subset, the bN case of the PE's token reader; a bit
 * is one byte of DAT_005914cc there and one bit of a bitmap here.
 */
int nov_bits_test(const nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return 0;
    }
    return (b->bytes[bit / 8] >> (bit % 8)) & 1;
}

/*
 * PE: FUN_00449370 — subset, the bare-bN case of the set interpreter.
 */
void nov_bits_set(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] | (1u << (bit % 8)));
}

/*
 * PE: FUN_00449370 — subset, the !bN case of the set interpreter.
 */
void nov_bits_clear(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] & (unsigned char)~(1u << (bit % 8)));
}

/*
 * PE: FUN_00449370 — subset, the ^bN case of the set interpreter.
 */
void nov_bits_toggle(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] ^ (1u << (bit % 8)));
}

/*
 * PE: none — the PE reads gender, registration and the outfit list out of
 * globals; we take them through a context so the VM stays standalone.
 */
void nov_bits_ctx_init(nov_bits_ctx *ctx)
{
    if (ctx == NULL) {
        return;
    }
    memset(ctx, 0, sizeof(*ctx));
    ctx->gender = 1;
    ctx->paid = 1;
    ctx->paid_count = 0;
    /* Zero is a real hull and a real system, so "none" has to be said. */
    ctx->ship_change = -1;
    ctx->move_syst = -1;
    ctx->rename_str = -1;
    /*
     * No mission in scope. The PE's own default is the same: FUN_00448050
     * writes DAT_00776b00 back to -1 the moment its evaluator returns, so
     * anything reached by another route sees no slot.
     */
    ctx->misn_slot = -1;
}

/*
 * Should a Qnnn message reached through this context have its <...> tags
 * expanded? Only when a mission slot is in scope and inside 0..15.
 *
 * PE: FUN_00449370 — subset, the guard at 00449d97 on its 'Q' arm.
 */
int nov_bits_msg_expands(const nov_bits_ctx *ctx)
{
    if (ctx == NULL) {
        return 0;
    }
    return (ctx->misn_slot >= 0 && ctx->misn_slot < NOV_BITS_MISN_SLOTS) ? 1
                                                                        : 0;
}

/*
 * PE: none — the PE normalises the expression into a scratch buffer before
 * parsing it, so its evaluator only ever skips single spaces.
 */
static void skip_ws(const char **pp)
{
    const char *p = *pp;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    *pp = p;
}

/*
 * PE: FUN_00448be0 — subset, the decimal-run scan the PE repeats after
 * each of b / P / O / E.
 */
static int parse_index(const char **pp)
{
    const char *p = *pp;
    int v = 0;
    int any = 0;
    skip_ws(&p);
    while (*p >= '0' && *p <= '9') {
        v = v * 10 + (*p - '0');
        p++;
        any = 1;
        if (v > NOV_BITS_MAX + 10000) {
            break;
        }
    }
    *pp = p;
    return any ? v : -1;
}

/*
 * PE: none — collects a set operator for the caller to perform; the PE
 * performs each one as it reads it.
 */
static int push_fx(int *arr, int *n, int v)
{
    if (*n >= NOV_BITS_FX_MAX) {
        return 0;
    }
    arr[(*n)++] = v;
    return 1;
}

/* ---- test eval ---- */

static int eval_or(const nov_bits *b, const char **pp, nov_bits_ctx *ctx);
static int eval_and(const nov_bits *b, const char **pp, nov_bits_ctx *ctx);
static int eval_not(const nov_bits *b, const char **pp, nov_bits_ctx *ctx);
static int eval_primary(const nov_bits *b, const char **pp, nov_bits_ctx *ctx);

/*
 * PE: FUN_00448be0 — close, the same token set (b, G, P, O, E, bare digits
 * and the bracket group with < = > #); the PE hands its evaluator '0' or
 * '1' characters where we return an int.
 */
static int eval_primary(const nov_bits *b, const char **pp, nov_bits_ctx *ctx)
{
    const char *p = *pp;
    int bit;
    int val;
    int gender = 1;
    int paid = 1;
    int paid_count = NOV_BITS_PAID_ALL;

    if (ctx != NULL) {
        if (ctx->gender >= 0) {
            gender = ctx->gender ? 1 : 0;
        }
        if (ctx->paid >= 0) {
            paid = ctx->paid ? 1 : 0;
        }
        if (ctx->paid_count > 0) {
            paid_count = ctx->paid_count;
        }
    }

    skip_ws(&p);
    if (*p == '(') {
        p++;
        val = eval_or(b, &p, ctx);
        skip_ws(&p);
        if (*p == ')') {
            p++;
        }
        *pp = p;
        return val;
    }

    /*
     * Bracket count (PE evaluator 00449020, undocumented in the
     * Bible): "[t1 t2 t3]" yields how many enclosed terms are true,
     * and a following <, = or > plus '#' and a number compares that
     * count. PE tracks the tally in iVar12 and returns it when ']'
     * closes the group, then '#' tests it against the parsed value.
     */
    if (*p == '[') {
        int count = 0;
        p++;
        for (;;) {
            skip_ws(&p);
            if (*p == '\0') {
                break;
            }
            if (*p == ']') {
                p++;
                break;
            }
            if (*p == '&' || *p == '|') {
                p++;
                continue;
            }
            if (eval_not(b, &p, ctx)) {
                count++;
            }
        }
        skip_ws(&p);
        if (*p == '<' || *p == '=' || *p == '>') {
            char op = *p;
            int want;
            p++;
            skip_ws(&p);
            if (*p == '#') {
                p++;
            }
            want = parse_index(&p);
            *pp = p;
            if (want < 0) {
                return 0;
            }
            if (op == '<') {
                return count < want;
            }
            if (op == '>') {
                return count > want;
            }
            return count == want;
        }
        *pp = p;
        /* A bare group is true when anything inside matched. */
        return count > 0;
    }

    if ((*p == 'G' || *p == 'g') && !isalnum((unsigned char)p[1])) {
        p++;
        *pp = p;
        return gender;
    }

    if (*p == 'P' || *p == 'p') {
        int n;
        p++;
        n = parse_index(&p);
        *pp = p;
        /*
         * PE: false ONLY when unregistered AND n <= the shareware
         * progress counter (class+0xab8 == 0 && n <= DAT_0059799e);
         * true otherwise. A registered player passes regardless of n.
         */
        if (!paid && n >= 0 && n <= paid_count) {
            return 0;
        }
        return 1;
    }

    if (*p == 'O' || *p == 'o') {
        int id;
        p++;
        id = parse_index(&p);
        *pp = p;
        if (ctx != NULL && ctx->has_outfit != NULL && id >= 0) {
            return ctx->has_outfit(ctx->user, id) ? 1 : 0;
        }
        return 0;
    }

    if (*p == 'E' || *p == 'e') {
        int id;
        p++;
        id = parse_index(&p);
        *pp = p;
        if (ctx != NULL && ctx->explored != NULL && id >= 0) {
            return ctx->explored(ctx->user, id) ? 1 : 0;
        }
        return 0;
    }

    if (*p == 'B' || *p == 'b') {
        p++;
    }
    bit = parse_index(&p);
    *pp = p;
    if (bit < 0) {
        return 1;
    }
    return nov_bits_test(b, bit);
}

/*
 * PE: FUN_00449020 — subset, the '!' handling of the PE's evaluator.
 */
static int eval_not(const nov_bits *b, const char **pp, nov_bits_ctx *ctx)
{
    const char *p = *pp;
    int n = 0;
    skip_ws(&p);
    while (*p == '!') {
        n ^= 1;
        p++;
        skip_ws(&p);
    }
    *pp = p;
    {
        int v = eval_primary(b, pp, ctx);
        return n ? !v : v;
    }
}

/*
 * PE: FUN_00449020 — subset, the '&' handling of the PE's evaluator.
 */
static int eval_and(const nov_bits *b, const char **pp, nov_bits_ctx *ctx)
{
    int left = eval_not(b, pp, ctx);
    for (;;) {
        const char *p = *pp;
        skip_ws(&p);
        if (*p != '&') {
            *pp = p;
            break;
        }
        p++;
        *pp = p;
        /*
         * The parser must ALWAYS advance — the PE (FUN_00449020) is a
         * flat left-to-right accumulator. C's && would skip eval_not
         * when left is already false, parking the cursor before the
         * unread operand and truncating the rest of the expression.
         */
        {
            int right = eval_not(b, pp, ctx);

            left = left && right;
        }
    }
    return left;
}

/*
 * PE: FUN_00449020 — subset, the '|' handling of the PE's evaluator.
 */
static int eval_or(const nov_bits *b, const char **pp, nov_bits_ctx *ctx)
{
    int left = eval_and(b, pp, ctx);
    for (;;) {
        const char *p = *pp;
        skip_ws(&p);
        if (*p != '|') {
            *pp = p;
            break;
        }
        p++;
        *pp = p;
        /* Always advance the parser (see eval_and): no C || short-cut. */
        {
            int right = eval_and(b, pp, ctx);

            left = left || right;
        }
    }
    return left;
}

/*
 * Evaluate a Bible test expression. Empty is true.
 *
 * PE: FUN_00447f20 — close, same grammar and same empty-is-true rule; the
 * PE first rejects an expression that does not open with a legal token and
 * rewrites "((" as "( (" into its scratch buffer before FUN_00449020.
 */
/*
 * The PE refuses an expression that does not START with a legal token.
 * FUN_00447f20 tests the very first character against a twelve-entry
 * whitelist and returns false for anything else, before it parses a
 * thing:
 *
 *   if (c != 'b' && c != 'B' && c != '(' && c != '!' && c != 'P' &&
 *       c != 'p' && c != 'G' && c != 'g' && c != 'O' && c != 'o' &&
 *       c != 'E' && c != 'e')
 *     return FALSE;
 *
 * Note what is NOT on it: '[' — so a top-level bracket-count expression
 * is unconditionally false in the original, where eval_primary happily
 * evaluates one. And an unparsable leading character used to fall
 * through parse_index to `if (bit < 0) return 1;`, answering TRUE where
 * the PE answers FALSE.
 *
 * Only the leading character is checked; '[' is still legal further in.
 *
 * PE: FUN_00447f20 — subset, its leading-token whitelist.
 */
static int leading_token_ok(char c)
{
    return c == 'b' || c == 'B' || c == '(' || c == '!' || c == 'P' ||
           c == 'p' || c == 'G' || c == 'g' || c == 'O' || c == 'o' ||
           c == 'E' || c == 'e';
}

/*
 * Evaluate a control-bit expression.
 *
 * PE: FUN_00447f20 — close, its whitelist, the empty-is-true rule and
 * the parse; the PE's flat left-to-right evaluator has no operator
 * precedence, where this is recursive descent (#102).
 */
int nov_bits_eval_ctx(const nov_bits *b, const char *expr, nov_bits_ctx *ctx)
{
    const char *p;
    int v;

    if (b == NULL) {
        return 0;
    }
    if (expr == NULL || expr[0] == '\0') {
        return 1;
    }
    /*
     * The PE tests expr[0] itself, with no whitespace skip — a leading
     * space is not a legal token and the expression is refused.
     */
    if (!leading_token_ok(expr[0])) {
        return 0;
    }
    p = expr;
    skip_ws(&p);
    if (*p == '\0') {
        return 1;
    }
    v = eval_or(b, &p, ctx);
    return v ? 1 : 0;
}

/*
 * PE: FUN_00447f20 — subset; nov_bits_eval_ctx is the anchor's port and
 * this is a context-free wrapper over it. The `((` rewrite the PE does
 * before parsing (inserting a space between two adjacent open parens,
 * so its flat evaluator sees them apart) has no counterpart here and
 * needs none — our parser is recursive descent and nests them anyway.
 */
int nov_bits_eval(const nov_bits *b, const char *expr)
{
    return nov_bits_eval_ctx(b, expr, NULL);
}

/* ---- set apply ---- */

static int apply_range(nov_bits *b, const char *start, const char *end,
                       nov_bits_ctx *ctx);

/*
 * PE: FUN_00449370 — subset, the R() arm selector (the PE rolls
 * random(2)).
 */
static int pick_rand(nov_bits_ctx *ctx)
{
    if (ctx != NULL && ctx->rand_bit != NULL) {
        return ctx->rand_bit(ctx->user) & 1;
    }
    if (ctx != NULL) {
        int v = ctx->rand_counter & 1;
        ctx->rand_counter++;
        return v;
    }
    return 0; /* deterministic default: first arm */
}

/*
 * Apply one letter-op or bit token; advances *pp. Returns bit mutations.
 *
 * Apply one letter-op or bit token; advances *pp. Returns bit mutations.
 *
 * PE: FUN_00449370 — subset, the operator switch; the C/E/H ship swap,
 * M/N movement, Y/U stellar and Q/T interface operators are recorded and
 * skipped rather than performed.
 */
static int apply_one(nov_bits *b, const char **pp, nov_bits_ctx *ctx)
{
    const char *p = *pp;
    int neg = 0;
    int tog = 0;
    int bit;
    int n = 0;
    char op;

    skip_ws(&p);
    if (*p == '\0' || *p == ')') {
        *pp = p;
        return 0;
    }

    /* R(arm1 arm2) — exactly one arm */
    if ((*p == 'R' || *p == 'r') && p[1] == '(') {
        const char *inner;
        const char *close;
        const char *split;
        int depth;
        int which;
        const char *a0;
        const char *a1;
        const char *b0;
        const char *b1;

        p += 2;
        inner = p;
        depth = 1;
        close = NULL;
        while (*p) {
            if (*p == '(') {
                depth++;
            } else if (*p == ')') {
                depth--;
                if (depth == 0) {
                    close = p;
                    break;
                }
            }
            p++;
        }
        if (close == NULL) {
            *pp = p;
            return 0;
        }
        /* Split inner [inner, close) on first space at depth 0. */
        split = NULL;
        depth = 0;
        {
            const char *q;
            for (q = inner; q < close; q++) {
                if (*q == '(') {
                    depth++;
                } else if (*q == ')') {
                    depth--;
                } else if (depth == 0 && isspace((unsigned char)*q)) {
                    split = q;
                    break;
                }
            }
        }
        which = pick_rand(ctx);
        if (split == NULL) {
            /* single arm only */
            a0 = inner;
            a1 = close;
            n = apply_range(b, a0, a1, ctx);
        } else if (which == 0) {
            a0 = inner;
            a1 = split;
            n = apply_range(b, a0, a1, ctx);
        } else {
            b0 = split;
            while (b0 < close && isspace((unsigned char)*b0)) {
                b0++;
            }
            b1 = close;
            n = apply_range(b, b0, b1, ctx);
        }
        p = close + 1;
        *pp = p;
        return n;
    }

    /* Letter operators with numeric arg (not b/B). */
    if (isalpha((unsigned char)*p) && *p != 'b' && *p != 'B') {
        op = (char)tolower((unsigned char)*p);
        p++;
        bit = parse_index(&p);
        *pp = p;
        if (bit < 0 || ctx == NULL) {
            return 0;
        }
        switch (op) {
        case 's': /* start mission */
            (void)push_fx(ctx->start_misn, &ctx->n_start_misn, bit);
            break;
        case 'g': /* grant outfit */
            (void)push_fx(ctx->grant_outf, &ctx->n_grant_outf, bit);
            break;
        case 'd': /* delete outfit */
            (void)push_fx(ctx->delete_outf, &ctx->n_delete_outf, bit);
            break;
        case 'k': /* activate rank */
            (void)push_fx(ctx->rank_on, &ctx->n_rank_on, bit);
            break;
        case 'l': /* deactivate rank */
            (void)push_fx(ctx->rank_off, &ctx->n_rank_off, bit);
            break;
        case 'x': /* explore system */
            (void)push_fx(ctx->explore_syst, &ctx->n_explore, bit);
            break;
        case 'a': /* abort mission */
            (void)push_fx(ctx->abort_misn, &ctx->n_abort_misn, bit);
            break;
        case 'f': /* fail mission */
            (void)push_fx(ctx->fail_misn, &ctx->n_fail_misn, bit);
            break;
        case 'p': /* play sound */
            (void)push_fx(ctx->play_sound, &ctx->n_play_sound, bit);
            break;
        case 'q': /* show message string */
            (void)push_fx(ctx->show_msg, &ctx->n_show_msg, bit);
            break;
        /*
         * The PE clamps each of these to its own range and simply drops
         * anything outside, so an out-of-range id is a no-op rather than
         * an error (FUN_00449370).
         */
        case 'c': /* keep every outfit, add none */
        case 'e': /* keep every outfit, add the hull's defaults */
        case 'h': /* keep the persistent ones, add the hull's defaults */
            if (bit >= 128 && bit <= 895) {
                ctx->ship_change = bit;
                ctx->ship_change_mode = (char)toupper((unsigned char)op);
            }
            break;
        case 'm': /* move, landing on the first stellar */
        case 'n': /* move, keeping the relative position */
            if (bit >= 128 && bit < 128 + 0x800) {
                ctx->move_syst = bit;
                ctx->move_syst_mode = (char)toupper((unsigned char)op);
            }
            break;
        case 't': /* rename the ship from a STR# */
            ctx->rename_str = bit;
            break;
        case 'y': /* destroy a stellar */
            (void)push_fx(ctx->destroy_spob, &ctx->n_destroy_spob, bit);
            break;
        case 'u': /* regenerate one */
            (void)push_fx(ctx->regen_spob, &ctx->n_regen_spob, bit);
            break;
        default:
            break;
        }
        return 0;
    }

    if (*p == '!') {
        neg = 1;
        p++;
        skip_ws(&p);
    } else if (*p == '^') {
        tog = 1;
        p++;
        skip_ws(&p);
    }

    if (*p == 'B' || *p == 'b') {
        p++;
    }
    bit = parse_index(&p);
    *pp = p;
    if (bit < 0) {
        if (**pp) {
            (*pp)++;
        }
        return 0;
    }
    if (tog) {
        nov_bits_toggle(b, bit);
    } else if (neg) {
        nov_bits_clear(b, bit);
    } else {
        nov_bits_set(b, bit);
    }
    return 1;
}

/*
 * PE: none — the PE walks one buffer with a cursor; we recurse on a
 * substring so an R() arm can be applied on its own.
 */
static int apply_range(nov_bits *b, const char *start, const char *end,
                       nov_bits_ctx *ctx)
{
    char buf[512];
    size_t len;
    const char *p;
    int n = 0;

    if (start == NULL || end == NULL || end < start) {
        return 0;
    }
    len = (size_t)(end - start);
    if (len >= sizeof(buf)) {
        len = sizeof(buf) - 1;
    }
    memcpy(buf, start, len);
    buf[len] = '\0';
    p = buf;
    while (*p) {
        skip_ws(&p);
        if (*p == '\0') {
            break;
        }
        n += apply_one(b, &p, ctx);
    }
    return n;
}

/*
 * PE: FUN_00449370 — close, the same operator set over the same bits; the
 * PE re-evaluates the state that depends on them afterwards
 * (FUN_0046d4b0).
 */
int nov_bits_apply_ctx(nov_bits *b, const char *expr, nov_bits_ctx *ctx)
{
    const char *p;
    int n = 0;

    if (b == NULL || expr == NULL || expr[0] == '\0') {
        return 0;
    }
    p = expr;
    while (*p) {
        skip_ws(&p);
        if (*p == '\0') {
            break;
        }
        n += apply_one(b, &p, ctx);
    }
    return n;
}

/*
 * PE: FUN_00448020 — subset. nov_bits_apply_ctx is the port of the
 * operator interpreter; the only content this anchor adds beyond it is
 * the `FUN_0046d4b0` recompute it runs afterwards (00448044), which
 * rebuilds the cached per-outfit and per-government state a set
 * expression may have invalidated. We do not do that recompute.
 */
int nov_bits_apply(nov_bits *b, const char *expr)
{
    return nov_bits_apply_ctx(b, expr, NULL);
}
