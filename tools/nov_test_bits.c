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

    /* Legacy bare-number MVP still works */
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

    /* Bible PE-style test expressions (real CE AvailBits shapes) */
    nov_bits_clear_all(&b);
    expect(nov_bits_eval(&b, "!(b511 | b515) & !b350") == 1,
           "vellos1-style avail when clear");
    nov_bits_set(&b, 350);
    expect(nov_bits_eval(&b, "!(b511 | b515) & !b350") == 0,
           "avail false when b350 set");
    nov_bits_clear_all(&b);
    nov_bits_set(&b, 350);
    expect(nov_bits_eval(&b, "b350 & !b6666") == 1, "b350 & !b6666");
    expect(nov_bits_eval(&b, "!(b511 | b515) & ((b350 & !b6666) & !(b351 | b4444))") == 1,
           "vellos2 avail with b350");
    nov_bits_set(&b, 351);
    expect(nov_bits_eval(&b, "!(b511 | b515) & ((b350 & !b6666) & !(b351 | b4444))") == 0,
           "vellos2 blocked by b351");

    /* Nested parens + or */
    nov_bits_clear_all(&b);
    nov_bits_set(&b, 13);
    expect(nov_bits_eval(&b, "b13 & (b15 | !b72)") == 1, "bible example b13&(b15|!b72)");
    nov_bits_set(&b, 72);
    expect(nov_bits_eval(&b, "b13 & (b15 | !b72)") == 0, "false when b72 set no b15");

    /* Set expressions */
    nov_bits_clear_all(&b);
    expect(nov_bits_apply(&b, "b1 b2 !b3 ^b4") == 4, "set apply count");
    expect(nov_bits_test(&b, 1) && nov_bits_test(&b, 2), "b1 b2 set");
    expect(!nov_bits_test(&b, 3), "b3 cleared");
    expect(nov_bits_test(&b, 4) == 1, "b4 toggled on from 0");
    expect(nov_bits_apply(&b, "^b4") == 1, "toggle again");
    expect(nov_bits_test(&b, 4) == 0, "b4 toggled off");
    /* CE OnSuccess style: bare number + bN */
    nov_bits_clear_all(&b);
    expect(nov_bits_apply(&b, "350 b6666") >= 2, "bare+b set");
    expect(nov_bits_test(&b, 350) && nov_bits_test(&b, 6666), "bits 350 and 6666");
    /* High bit index in range */
    expect(nov_bits_apply(&b, "b9999") == 1, "b9999 set");
    expect(nov_bits_test(&b, 9999) == 1, "b9999 test");

    if (fails == 0) {
        printf("nov_test_bits: ALL PASS\n");
        return 0;
    }
    printf("nov_test_bits: %d FAILED\n", fails);
    return 1;
}
