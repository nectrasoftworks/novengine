#include "nov_escort.h"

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
    nov_escort_fleet f;
    int credits = 100000;
    int slot;
    int i;

    fails = 0;
    nov_escort_init(&f);
    expect(nov_escort_can_hire(&f) == 1, "can hire empty");
    slot = nov_escort_hire(&f, NULL, 133, 5000, &credits);
    expect(slot >= 0, "hire ok");
    expect(credits == 95000, "paid 5000");
    expect(f.count == 1, "count 1");

    for (i = 0; i < 5; i++) {
        expect(nov_escort_hire(&f, NULL, 128 + i, 1000, &credits) >= 0,
               "hire more");
    }
    expect(f.count == 6, "max 6");
    expect(nov_escort_can_hire(&f) == 0, "cannot hire full");
    expect(nov_escort_hire(&f, NULL, 140, 1000, &credits) < 0, "hire denied");

    expect(nov_escort_dismiss(&f, 0) == 1, "dismiss");
    expect(f.count == 5, "count 5");
    expect(nov_escort_can_hire(&f) == 1, "can hire again");

    if (fails == 0) {
        printf("nov_test_escort: ALL PASS\n");
        return 0;
    }
    printf("nov_test_escort: %d FAILED\n", fails);
    return 1;
}
