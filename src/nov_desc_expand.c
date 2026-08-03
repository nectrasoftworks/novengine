#include "nov_desc_expand.h"

#include <stdio.h>
#include <string.h>

/*
 * Placeholder values for every token, so an expansion with no context
 * still produces readable prose.
 *
 * PE: FUN_004444f0 — subset. That function is where the PE assembles the
 * value of each token from live state — destination and return stellar
 * and system, cargo, pay, ship and pilot names, ranks — feeding them one
 * at a time to FUN_00445d70. It has no "defaults" mode: a token whose
 * source is missing gets the PE's own "[Error]" string.
 */
void nov_desc_ctx_defaults(nov_desc_ctx *ctx)
{
    if (ctx == NULL) {
        return;
    }
    memset(ctx, 0, sizeof(*ctx));
    ctx->player_name = "Pilot";
    ctx->player_nick = NULL;
    ctx->ship_name = "Ship";
    ctx->ship_type = "ship";
    ctx->dest_system = "unknown";
    ctx->dest_stellar = "unknown";
    ctx->return_system = "unknown";
    ctx->return_stellar = "unknown";
    ctx->cargo_type = "cargo";
    ctx->cargo_qty = 0;
    ctx->pay = 0;
    ctx->rank_long = "captain";
    ctx->rank_short = "captain";
    ctx->bits = NULL;
    ctx->gender = 1;
    ctx->paid = 1;
}

/*
 * PE: none — output plumbing. The PE substitutes in place inside a
 * 0x2000-byte scratch buffer (FUN_00445d70) rather than building a
 * result forward.
 */
static int append(char *out, size_t out_sz, size_t *oi, const char *s)
{
    size_t n;
    if (s == NULL) {
        s = "";
    }
    n = strlen(s);
    if (*oi + n + 1u > out_sz) {
        n = (out_sz > *oi + 1u) ? (out_sz - *oi - 1u) : 0u;
    }
    if (n > 0u) {
        memcpy(out + *oi, s, n);
        *oi += n;
    }
    out[*oi] = '\0';
    return n > 0 || s[0] == '\0';
}

/* PE: none — output plumbing, see append. */
static int append_int(char *out, size_t out_sz, size_t *oi, int v)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", v);
    return append(out, out_sz, oi, buf);
}

/*
 * Match token at p starting with '<'; returns length of token incl. brackets, or 0.
 *
 * PE: none — the PE works the other way round, searching the buffer for
 * each known token in turn (FUN_00445d70 per token), so it never has to
 * recognise one in the abstract.
 */
static size_t token_len(const char *p)
{
    size_t i;
    if (p == NULL || p[0] != '<') {
        return 0;
    }
    for (i = 1; p[i] != '\0' && i < 16u; i++) {
        if (p[i] == '>') {
            return i + 1u;
        }
        /* alnum only inside */
        if (!((p[i] >= 'A' && p[i] <= 'Z') || (p[i] >= 'a' && p[i] <= 'z') ||
              (p[i] >= '0' && p[i] <= '9'))) {
            return 0;
        }
    }
    return 0;
}

/*
 * Does this token start with `pre`? Used for the numbered rank tags,
 * where the government id follows the three letters.
 *
 * PE: none — string plumbing.
 */
static int token_eq_prefix(const char *tok, size_t tl, const char *pre)
{
    size_t n = strlen(pre);

    return tl > n && strncmp(tok, pre, n) == 0;
}

/* PE: none — scanner helper, see token_len. */
static int token_eq(const char *p, size_t len, const char *lit)
{
    size_t n = strlen(lit);
    return len == n && strncmp(p, lit, n) == 0;
}

/*
 * Parse a C-style quoted string starting at *pp (must be '"').
 * Writes into buf (NUL-terminated). Advances *pp past closing quote.
 * Returns 1 on success.
 *
 * PE: none — scanner helper for the brace grammar below; the PE has no
 * located counterpart (see try_brace_mutable).
 */
static int parse_quoted(const char **pp, char *buf, size_t buf_sz)
{
    const char *p;
    size_t oi = 0;
    if (pp == NULL || *pp == NULL || buf == NULL || buf_sz == 0) {
        return 0;
    }
    p = *pp;
    if (*p != '"') {
        return 0;
    }
    p++;
    while (*p != '\0') {
        if (*p == '\\' && p[1] != '\0') {
            char c = p[1];
            if (c == 'n') {
                c = '\n';
            } else if (c == 'r') {
                c = '\r';
            } else if (c == 't') {
                c = '\t';
            }
            if (oi + 1u < buf_sz) {
                buf[oi++] = c;
            }
            p += 2;
            continue;
        }
        if (*p == '"') {
            buf[oi] = '\0';
            *pp = p + 1;
            return 1;
        }
        if (oi + 1u < buf_sz) {
            buf[oi++] = *p;
        }
        p++;
    }
    return 0;
}

/* PE: none — scanner helper, see parse_quoted. */
static void skip_ws(const char **pp)
{
    while (**pp == ' ' || **pp == '\t' || **pp == '\r' || **pp == '\n') {
        (*pp)++;
    }
}

/*
 * Try Bible mutable brace form at p:
 *   {bN "a" "b"}  {!bN "a" "b"}  {G "a" "b"}  {P "a" "b"}
 * On success: write chosen arm into out, set *consumed, return 1.
 * Second arm optional (empty if missing).
 *
 * TODO(RE): find the PE routine that consumes this grammar. FUN_004444f0
 * handles only the <TOKEN> substitutions, so the brace handler runs
 * somewhere under FUN_0044a4d0 — the expansion FUN_004c6d50 invokes
 * after loading a dësc. Xrefs from there to a routine scanning for '{'
 * would settle it.
 *
 * PE: Bible dësc mutable dual-strings — match. The Bible gives the
 * grammar and the arm order: a set bit, male, or paid picks the first
 * string. The CE licence description is the fixture.
 */
static int try_brace_mutable(const char *p,
                             const nov_desc_ctx *c,
                             char *chosen,
                             size_t chosen_sz,
                             size_t *consumed)
{
    const char *q;
    int negate = 0;
    int test_true = 0;
    char arm0[1024];
    char arm1[1024];
    int has1 = 0;

    if (p == NULL || p[0] != '{' || chosen == NULL || chosen_sz == 0 ||
        consumed == NULL) {
        return 0;
    }
    q = p + 1;
    skip_ws(&q);

    if (*q == '!') {
        negate = 1;
        q++;
        skip_ws(&q);
    }

    if (*q == 'b' || *q == 'B') {
        int bit = 0;
        q++;
        if (*q < '0' || *q > '9') {
            return 0;
        }
        while (*q >= '0' && *q <= '9') {
            bit = bit * 10 + (*q - '0');
            if (bit > NOV_BITS_MAX) {
                return 0;
            }
            q++;
        }
        if (c != NULL && c->bits != NULL) {
            test_true = nov_bits_test(c->bits, bit);
        } else {
            test_true = 0;
        }
    } else if (*q == 'G' || *q == 'g') {
        q++;
        /* Male → first string (Bible). */
        test_true = (c == NULL || c->gender != 0) ? 1 : 0;
    } else if (*q == 'P' || *q == 'p') {
        q++;
        test_true = (c == NULL || c->paid != 0) ? 1 : 0;
    } else {
        return 0;
    }

    if (negate) {
        test_true = !test_true;
    }

    skip_ws(&q);
    arm0[0] = '\0';
    arm1[0] = '\0';
    if (!parse_quoted(&q, arm0, sizeof(arm0))) {
        return 0;
    }
    skip_ws(&q);
    if (*q == '"') {
        if (!parse_quoted(&q, arm1, sizeof(arm1))) {
            return 0;
        }
        has1 = 1;
    }
    skip_ws(&q);
    if (*q != '}') {
        return 0;
    }
    q++;

    {
        const char *pick = test_true ? arm0 : (has1 ? arm1 : "");
        snprintf(chosen, chosen_sz, "%s", pick);
    }
    *consumed = (size_t)(q - p);
    return 1;
}

/*
 * Walk src once, replacing every <TOKEN> and every brace mutable, and
 * copying anything unrecognised through untouched.
 *
 * PE: FUN_00445d70 — close. That is the PE's substitution primitive:
 * find one token in the scratch buffer, splice in its value, repeat
 * until no occurrences remain, once per token in the set. Same tokens
 * and the same "leave what you do not know alone" behaviour; the
 * single forward pass here means a value that itself looks like a token
 * is not re-expanded, which the PE's repeated passes would do.
 */
int nov_desc_expand(char *out,
                    size_t out_sz,
                    const char *src,
                    const nov_desc_ctx *ctx)
{
    size_t oi = 0;
    const char *p;
    nov_desc_ctx def;
    const nov_desc_ctx *c;

    if (out == NULL || out_sz == 0u) {
        return NOV_ERR_ARG;
    }
    out[0] = '\0';
    if (src == NULL) {
        return NOV_OK;
    }
    if (ctx == NULL) {
        nov_desc_ctx_defaults(&def);
        c = &def;
    } else {
        c = ctx;
    }

    p = src;
    while (*p && oi + 1u < out_sz) {
        size_t tl;
        size_t brace_n = 0;
        char brace_pick[1024];

        if (*p == '{') {
            if (try_brace_mutable(p, c, brace_pick, sizeof(brace_pick),
                                  &brace_n)) {
                append(out, out_sz, &oi, brace_pick);
                p += brace_n;
                continue;
            }
            /* Unrecognized brace: copy '{' literally and continue. */
            out[oi++] = *p++;
            out[oi] = '\0';
            continue;
        }

        tl = token_len(p);
        if (tl == 0u) {
            out[oi++] = *p++;
            out[oi] = '\0';
            continue;
        }
        /* Expand known Bible tokens (case-sensitive as in data). */
        if (token_eq(p, tl, "<PN>")) {
            append(out, out_sz, &oi, c->player_name ? c->player_name : "Pilot");
        } else if (token_eq(p, tl, "<PNN>")) {
            append(out, out_sz, &oi,
                   (c->player_nick && c->player_nick[0]) ? c->player_nick
                   : (c->player_name ? c->player_name : "Pilot"));
        } else if (token_eq(p, tl, "<PSN>")) {
            append(out, out_sz, &oi, c->ship_name ? c->ship_name : "Ship");
        } else if (token_eq(p, tl, "<PST>")) {
            append(out, out_sz, &oi, c->ship_type ? c->ship_type : "ship");
        } else if (token_eq(p, tl, "<DST>")) {
            append(out, out_sz, &oi,
                   c->dest_stellar ? c->dest_stellar : "unknown");
        } else if (token_eq(p, tl, "<DSY>")) {
            append(out, out_sz, &oi,
                   c->dest_system ? c->dest_system : "unknown system");
        } else if (token_eq(p, tl, "<RST>")) {
            append(out, out_sz, &oi,
                   c->return_stellar ? c->return_stellar : "unknown");
        } else if (token_eq(p, tl, "<RSY>")) {
            append(out, out_sz, &oi,
                   c->return_system ? c->return_system : "unknown system");
        } else if (token_eq(p, tl, "<CT>")) {
            append(out, out_sz, &oi, c->cargo_type ? c->cargo_type : "cargo");
        } else if (token_eq(p, tl, "<CQ>")) {
            append_int(out, out_sz, &oi, c->cargo_qty);
        } else if (token_eq(p, tl, "<PAY>")) {
            int pay = c->pay;
            if (pay < 0) {
                pay = -pay;
            }
            append_int(out, out_sz, &oi, pay);
        } else if (token_eq(p, tl, "<PRK>") || token_eq(p, tl, "<RRK>")) {
            append(out, out_sz, &oi,
                   c->rank_long ? c->rank_long : "captain");
        } else if (token_eq(p, tl, "<SRK>")) {
            append(out, out_sz, &oi,
                   c->rank_short ? c->rank_short : "captain");
        } else if (token_eq(p, tl, "<DL>")) {
            /*
             * The deadline, or nothing at all: a mission with no time
             * limit that still writes <DL> should not say "unknown".
             */
            append(out, out_sz, &oi, c->deadline ? c->deadline : "");
        } else if (token_eq(p, tl, "<SN>")) {
            append(out, out_sz, &oi,
                   (c->special_ship && c->special_ship[0]) ? c->special_ship
                                                           : "the ship");
        } else if (token_eq(p, tl, "<REG>")) {
            append(out, out_sz, &oi, "UNREGISTERED");
        } else if ((token_eq_prefix(p, tl, "<PRK") ||
                    token_eq_prefix(p, tl, "<SRK")) &&
                   tl > 5) {
            /*
             * <PRKnnn> / <SRKnnn>: the same rank name, but only ranks
             * of government nnn count.
             */
            int shortname = p[1] == 'S';
            int govt = 0;
            size_t k;
            const char *v = NULL;

            for (k = 4; k + 1 < tl; k++) {
                if (p[k] < '0' || p[k] > '9') {
                    govt = -1;
                    break;
                }
                govt = govt * 10 + (p[k] - '0');
            }
            if (govt >= 0 && c->rank_for_govt != NULL) {
                v = c->rank_for_govt(c->rank_user, govt, shortname);
            }
            if (v == NULL) {
                v = shortname ? (c->rank_short ? c->rank_short : "captain")
                              : (c->rank_long ? c->rank_long : "captain");
            }
            append(out, out_sz, &oi, v);
        } else {
            /* Genuinely unknown: copy through, as the PE leaves it. */
            size_t k;
            for (k = 0; k < tl && oi + 1u < out_sz; k++) {
                out[oi++] = p[k];
            }
            out[oi] = '\0';
        }
        p += tl;
    }
    return NOV_OK;
}
