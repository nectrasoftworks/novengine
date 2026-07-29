#ifndef NOV_BITS_H
#define NOV_BITS_H

#ifdef __cplusplus
extern "C" {
#endif

enum { NOV_BITS_MAX = 512 };

typedef struct nov_bits {
    unsigned char bytes[(NOV_BITS_MAX + 7) / 8];
} nov_bits;

void nov_bits_clear_all(nov_bits *b);
int nov_bits_test(const nov_bits *b, int bit);
void nov_bits_set(nov_bits *b, int bit);
void nov_bits_clear(nov_bits *b, int bit);

/*
 * MVP expression evaluator (docs/re/control-bits.md).
 * Returns 1 if expression is satisfied.
 */
int nov_bits_eval(const nov_bits *b, const char *expr);

#ifdef __cplusplus
}
#endif

#endif /* NOV_BITS_H */
