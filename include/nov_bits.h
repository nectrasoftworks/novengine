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

void nov_bits_clear_all(nov_bits *b);
int nov_bits_test(const nov_bits *b, int bit);
void nov_bits_set(nov_bits *b, int bit);
void nov_bits_clear(nov_bits *b, int bit);
void nov_bits_toggle(nov_bits *b, int bit);

/*
 * Test expression (Nova Bible "Test expressions").
 * Empty → true. Supports bN / bare N, !, &, |, (), spaces.
 * G → 1 (male default), Pxxx → 1 (treat as registered).
 * O/E operators → 0 until outfit/explore context is wired.
 * Returns 1 if expression is satisfied.
 */
int nov_bits_eval(const nov_bits *b, const char *expr);

/*
 * Set expression (Nova Bible "Set expressions").
 * Tokens: bN / N set, !bN clear, ^bN toggle. Spaces separate ops.
 * R(...), S/G/K/A/F/etc. operators are skipped (logged count).
 * Returns number of bit mutations applied.
 */
int nov_bits_apply(nov_bits *b, const char *expr);

#ifdef __cplusplus
}
#endif

#endif /* NOV_BITS_H */
