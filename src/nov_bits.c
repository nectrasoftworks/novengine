#include "nov_bits.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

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
    b->bytes[bit / 8] = (unsigned char)(b->bytes[bit / 8] | (1u << (bit % 8)));
}

void nov_bits_clear(nov_bits *b, int bit)
{
    if (b == NULL || bit < 0 || bit >= NOV_BITS_MAX) {
        return;
    }
    b->bytes[bit / 8] =
        (unsigned char)(b->bytes[bit / 8] & (unsigned char)~(1u << (bit % 8)));
}

static int parse_int(const char **pp)
{
    const char *p = *pp;
    int v = 0;
    int any = 0;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    while (*p >= '0' && *p <= '9') {
        v = v * 10 + (*p - '0');
        p++;
        any = 1;
    }
    *pp = p;
    return any ? v : -1;
}

int nov_bits_eval(const nov_bits *b, const char *expr)
{
    const char *p;
    int a;
    int neg = 0;

    if (b == NULL) {
        return 0;
    }
    if (expr == NULL || expr[0] == '\0') {
        return 1;
    }
    p = expr;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '!') {
        neg = 1;
        p++;
    }
    a = parse_int(&p);
    if (a < 0) {
        return 1; /* empty after trim */
    }
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '&') {
        int c;
        p++;
        c = parse_int(&p);
        if (c < 0) {
            return 0;
        }
        return nov_bits_test(b, a) && nov_bits_test(b, c);
    }
    if (*p == '|') {
        int c;
        p++;
        c = parse_int(&p);
        if (c < 0) {
            return 0;
        }
        return nov_bits_test(b, a) || nov_bits_test(b, c);
    }
    if (neg) {
        return !nov_bits_test(b, a);
    }
    return nov_bits_test(b, a);
}
