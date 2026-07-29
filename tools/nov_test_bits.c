#include "nov_bits.h"

#include <stdio.h>

static int fails;
static void expect(int c, const char *m)
{
    if (!c) {
        printf("FAIL: %s\n", m);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

int main(void)
{
    nov_bits b;
    fails = 0;
    nov_bits_clear_all(&b);
    expect(nov_bits_eval(&b, "") == 1, "empty true");
    expect(nov_bits_eval(&b, "7") == 0, "bit7 unset");
    nov_bits_set(&b, 7);
    expect(nov_bits_test(&b, 7) == 1, "bit7 set");
    expect(nov_bits_eval(&b, "7") == 1, "expr 7 true");
    expect(nov_bits_eval(&b, "!7") == 0, "not 7 false when set");
    nov_bits_clear(&b, 7);
    expect(nov_bits_eval(&b, "!7") == 1, "not 7 true when clear");
    nov_bits_set(&b, 3);
    nov_bits_set(&b, 5);
    expect(nov_bits_eval(&b, "3&5") == 1, "and both");
    expect(nov_bits_eval(&b, "3&9") == 0, "and missing");
    expect(nov_bits_eval(&b, "9|3") == 1, "or one");

    if (fails == 0) {
        printf("nov_test_bits: ALL PASS\n");
        return 0;
    }
    printf("nov_test_bits: %d FAILED\n", fails);
    return 1;
}
