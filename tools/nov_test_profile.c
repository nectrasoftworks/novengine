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

/* Long enough to cross the PE's whole-millisecond floor. */
static void spin(void)
{
    volatile double x = 0.0;
    int i;

    for (i = 0; i < 4000000; i++) {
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

    /*
     * The PE accumulates WHOLE MILLISECONDS per interval, so a
     * sub-millisecond call contributes nothing at all.
     */
    {
        double before = nov_profile_total_us(1);

        nov_profile_begin(1);
        nov_profile_end(1);
        expect(nov_profile_total_us(1) == before,
               "a sub-millisecond interval reads as zero");
    }

    nov_profile_reset();
    expect(nov_profile_count(0) == 0 && nov_profile_current() == -1,
           "reset clears everything");

    /* profile.txt (PE FUN_0046ff00 / FUN_0046fa30). */
    {
        const char *path = "nov-test-profile.txt";
        FILE *f;
        char buf[4096];
        size_t n;

        remove(path);

        nov_profile_reset();
        nov_profile_register(0, "outer");
        nov_profile_register(1, "inner");
        nov_profile_begin(0);
        nov_profile_begin(1);
        nov_profile_end(1);
        nov_profile_end(0);

        /*
         * The PE opens "r" first and gives up when that fails, so with no
         * file present nothing is written and nothing is said.
         */
        expect(nov_profile_write(path) == 0,
               "no existing file means no write");
        expect(fopen(path, "r") == NULL,
               "and none is created");

        f = fopen(path, "w");
        if (f != NULL) {
            fclose(f);
        }
        expect(nov_profile_write(path) == 1,
               "an existing file is overwritten");

        f = fopen(path, "r");
        n = 0;
        if (f != NULL) {
            n = fread(buf, 1, sizeof(buf) - 1, f);
            fclose(f);
        }
        buf[n] = '\0';

        expect(strncmp(buf, "Profile report:\n\n", 17) == 0,
               "the header is the PE's, verbatim");
        expect(strstr(buf, "outer:") != NULL, "the parent slot is named");
        expect(strstr(buf, "  inner:") != NULL,
               "and the child is indented under it");
        expect(strstr(buf, "iterations") != NULL &&
                   strstr(buf, "ms average") != NULL,
               "each line carries the three figures");
        /* Only a slot with a parent gets the share line. */
        expect(strstr(buf, "(") != NULL && strstr(buf, "%)") != NULL,
               "the child reports its share of the parent");
        {
            const char *outer = strstr(buf, "outer:");
            const char *inner = strstr(buf, "inner:");

            expect(outer != NULL && inner != NULL && outer < inner,
                   "the parent is printed before its child");
        }
        remove(path);
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
