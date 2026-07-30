#include "nov_bits.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/*
 * Clean-room control-bit VM from Nova Bible test/set grammar
 * (EV Nova Documentation/Nova Bible.txt "Nova control bits").
 * PE VM address still open (GHIDRA-BIBLE §17 #4); grammar is A-grade from Bible.
 */

void nov_bits_clear_all(nov_bits *b)
{
    if (b == NULL) {
        return;
    }
    memset(b, 0, sizeof(*b));
}

int nov_bits_test(const nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return 0;
    }
    return (b->bytes[bit / 8] >> (bit % 8)) & 1;
}

void nov_bits_set(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] | (1u << (bit % 8)));
}

void nov_bits_clear(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] & (unsigned char)~(1u << (bit % 8)));
}

void nov_bits_toggle(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] ^ (1u << (bit % 8)));
}

void nov_bits_ctx_init(nov_bits_ctx *ctx)
{
    if (ctx == NULL) {
        return;
    }
    memset(ctx, 0, sizeof(*ctx));
    ctx->gender = 1;
    ctx->paid = 1;
}

static void skip_ws(const char **pp)
{
    const char *p = *pp;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    *pp = p;
}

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

static int eval_primary(const nov_bits *b, const char **pp, nov_bits_ctx *ctx)
{
    const char *p = *pp;
    int bit;
    int val;
    int gender = 1;
    int paid = 1;

    if (ctx != NULL) {
        if (ctx->gender >= 0) {
            gender = ctx->gender ? 1 : 0;
        }
        if (ctx->paid >= 0) {
            paid = ctx->paid ? 1 : 0;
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
        int days;
        p++;
        days = parse_index(&p);
        (void)days;
        *pp = p;
        return paid;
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
        left = left && eval_not(b, pp, ctx);
    }
    return left;
}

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
        left = left || eval_and(b, pp, ctx);
    }
    return left;
}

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
    p = expr;
    skip_ws(&p);
    if (*p == '\0') {
        return 1;
    }
    v = eval_or(b, &p, ctx);
    return v ? 1 : 0;
}

int nov_bits_eval(const nov_bits *b, const char *expr)
{
    return nov_bits_eval_ctx(b, expr, NULL);
}

/* ---- set apply ---- */

static int apply_range(nov_bits *b, const char *start, const char *end,
                       nov_bits_ctx *ctx);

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

/* Apply one letter-op or bit token; advances *pp. Returns bit mutations. */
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
        default:
            /* C/E/H ship change, M/N move, Y/U stellar, Q leave, T title — sink */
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

int nov_bits_apply(nov_bits *b, const char *expr)
{
    return nov_bits_apply_ctx(b, expr, NULL);
}
