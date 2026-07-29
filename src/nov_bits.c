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

static void skip_ws(const char **pp)
{
    const char *p = *pp;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    *pp = p;
}

/* Parse decimal bit index; -1 if none. */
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
        if (v > NOV_BITS_MAX) {
            break;
        }
    }
    *pp = p;
    return any ? v : -1;
}

/* Forward decls for recursive descent. */
static int eval_or(const nov_bits *b, const char **pp);
static int eval_and(const nov_bits *b, const char **pp);
static int eval_not(const nov_bits *b, const char **pp);
static int eval_primary(const nov_bits *b, const char **pp);

static int eval_primary(const nov_bits *b, const char **pp)
{
    const char *p = *pp;
    int bit;
    int val;

    skip_ws(&p);
    if (*p == '(') {
        p++;
        val = eval_or(b, &p);
        skip_ws(&p);
        if (*p == ')') {
            p++;
        }
        *pp = p;
        return val;
    }

    /* G = gender (male=1 default until pilot gender wired). */
    if ((*p == 'G' || *p == 'g') &&
        !isalnum((unsigned char)p[1])) {
        p++;
        *pp = p;
        return 1;
    }

    /* Pxxx = registered / paid days — always true for CE BYO. */
    if (*p == 'P' || *p == 'p') {
        p++;
        (void)parse_index(&p);
        *pp = p;
        return 1;
    }

    /* Oxxx outfit / Exxx explored — 0 until context wired. */
    if (*p == 'O' || *p == 'o' || *p == 'E' || *p == 'e') {
        p++;
        (void)parse_index(&p);
        *pp = p;
        return 0;
    }

    /* bN or bare N */
    if (*p == 'B' || *p == 'b') {
        p++;
    }
    bit = parse_index(&p);
    *pp = p;
    if (bit < 0) {
        return 1; /* empty primary → true (Bible blank field) */
    }
    return nov_bits_test(b, bit);
}

static int eval_not(const nov_bits *b, const char **pp)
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
        int v = eval_primary(b, pp);
        return n ? !v : v;
    }
}

static int eval_and(const nov_bits *b, const char **pp)
{
    int left = eval_not(b, pp);
    for (;;) {
        const char *p = *pp;
        skip_ws(&p);
        if (*p != '&') {
            *pp = p;
            break;
        }
        p++;
        *pp = p;
        left = left && eval_not(b, pp);
    }
    return left;
}

static int eval_or(const nov_bits *b, const char **pp)
{
    int left = eval_and(b, pp);
    for (;;) {
        const char *p = *pp;
        skip_ws(&p);
        if (*p != '|') {
            *pp = p;
            break;
        }
        p++;
        *pp = p;
        left = left || eval_and(b, pp);
    }
    return left;
}

int nov_bits_eval(const nov_bits *b, const char *expr)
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
    v = eval_or(b, &p);
    return v ? 1 : 0;
}

int nov_bits_apply(nov_bits *b, const char *expr)
{
    const char *p;
    int applied = 0;

    if (b == NULL || expr == NULL || expr[0] == '\0') {
        return 0;
    }
    p = expr;
    while (*p) {
        int neg = 0;
        int tog = 0;
        int bit;

        skip_ws(&p);
        if (*p == '\0') {
            break;
        }

        /* Skip R( ... ) random groups (pick first arm MVP). */
        if ((*p == 'R' || *p == 'r') && p[1] == '(') {
            int depth = 1;
            p += 2;
            while (*p && depth > 0) {
                if (*p == '(') {
                    depth++;
                } else if (*p == ')') {
                    depth--;
                }
                p++;
            }
            continue;
        }

        /* Skip non-bit letter ops with numeric args: Sxxx Gxxx Kxxx Axxx … */
        if (isalpha((unsigned char)*p) && *p != 'b' && *p != 'B') {
            p++;
            (void)parse_index(&p);
            continue;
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
        /* Bare number or after b: bit index (Bible allows bN; CE also uses bare N). */
        bit = parse_index(&p);
        if (bit < 0) {
            if (*p) {
                p++;
            }
            continue;
        }
        if (tog) {
            nov_bits_toggle(b, bit);
        } else if (neg) {
            nov_bits_clear(b, bit);
        } else {
            nov_bits_set(b, bit);
        }
        applied++;
    }
    return applied;
}
