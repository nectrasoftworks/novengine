/*
 * Frame profiler (PE FUN_0046fde0 register / FUN_0046fe20 begin /
 * FUN_0046fe80 end): 64 named slots, nested parent tracking, accumulated
 * microseconds and call counts.
 */
#include "nov_profile.h"

#include <stdio.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

static void spin(void)
{
    volatile double x = 0.0;
    int i;

    for (i = 0; i < 200000; i++) {
        x += (double)i;
    }
    (void)x;
}

int main(void)
{
    nov_profile_reset();
    expect(nov_profile_current() == -1, "nothing is open to begin with");

    nov_profile_register(0, "GameLoop");
    nov_profile_register(1, "FrameSim");
    expect(strcmp(nov_profile_name(0), "GameLoop") == 0, "slot names stick");

    /* PE truncates a name to 31 characters plus the NUL. */
    nov_profile_register(2,
                         "a-name-far-longer-than-the-thirty-one-characters");
    expect(strlen(nov_profile_name(2)) == NOV_PROFILE_NAME - 1,
           "a long name is truncated to 31 characters");

    /* Out-of-range slots are ignored, not clamped. */
    nov_profile_register(-1, "bad");
    nov_profile_register(NOV_PROFILE_SLOTS, "bad");
    nov_profile_begin(NOV_PROFILE_SLOTS);
    expect(nov_profile_current() == -1, "an out-of-range slot is ignored");

    nov_profile_begin(0);
    expect(nov_profile_current() == 0, "begin makes the slot current");
    nov_profile_begin(1);
    expect(nov_profile_current() == 1, "nesting tracks the inner slot");
    spin();
    nov_profile_end(1);
    expect(nov_profile_current() == 0, "ending the inner returns to outer");
    nov_profile_end(0);
    expect(nov_profile_current() == -1, "and the stack unwinds fully");

    expect(nov_profile_count(0) == 1 && nov_profile_count(1) == 1,
           "each slot counted one call");
    expect(nov_profile_total_us(1) > 0.0, "the inner slot took some time");
    expect(nov_profile_total_us(0) >= nov_profile_total_us(1),
           "the outer slot contains the inner");

    /* Times and counts accumulate across calls. */
    {
        double before = nov_profile_total_us(1);

        nov_profile_begin(1);
        spin();
        nov_profile_end(1);
        expect(nov_profile_count(1) == 2, "counts accumulate");
        expect(nov_profile_total_us(1) > before, "and so does elapsed time");
    }

    nov_profile_reset();
    expect(nov_profile_count(0) == 0 && nov_profile_current() == -1,
           "reset clears everything");

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
