/*
 * Scenario validation (PE resource loader FUN_004bd3c0's warning pass).
 * The wording of each diagnostic comes from that function's own strings.
 */
#include "nov_validate.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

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

static int g_lines;
static char g_first[512];
static void sink(void *ctx, const char *line)
{
    (void)ctx;
    if (g_lines == 0) {
        snprintf(g_first, sizeof(g_first), "%s", line);
    }
    g_lines++;
}

int main(void)
{
    expect(nov_validate_run(NULL, sink, NULL) == 0, "a NULL store is safe");

    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            int n;

            g_lines = 0;
            g_first[0] = '\0';
            n = nov_validate_run(&st, sink, NULL);
            expect(n == g_lines, "every warning reaches the sink");
            printf("  CE scenario produced %d warning(s)\n", n);
            if (n > 0) {
                expect(strncmp(g_first, "warning: ", 9) == 0,
                       "warnings use PE's \"warning: \" prefix");
            }
            /*
             * A shipping scenario should be broadly clean. This is a
             * regression guard: if a parser offset drifts, the validator
             * lights up and this fails long before anything visible does.
             */
            expect(n < 400, "CE scenario is broadly clean");
        }
    } else {
        printf("skip: no EV Nova data\n");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
