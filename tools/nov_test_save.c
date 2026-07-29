#include "nov_save.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    nov_save_blob a, b;
    /* Prefer SCRATCH if set; else write next to cwd (build/). */
    char path_buf[512];
    const char *scratch = getenv("SCRATCH");
    const char *path;

    fails = 0;
    if (scratch != NULL && scratch[0] != '\0') {
        snprintf(path_buf, sizeof(path_buf), "%s/test-novp.npil", scratch);
        path = path_buf;
    } else {
        path = "test-novp.npil";
    }
    memset(&a, 0, sizeof(a));
    a.credits = 12345;
    a.ship_id = 133;
    a.syst_id = 130;
    a.fuel = 400;
    a.day = 7;
    a.cargo[0] = 3;
    nov_bits_set(&a.bits, 7);
    a.inv_count = 1;
    a.inv[0].id = 200;
    a.inv[0].count = 2;
    a.inv[0].unit_price = 99;
    nov_escort_init(&a.escorts);
    (void)nov_escort_hire(&a.escorts, NULL, 128, 1000, &a.credits);

    expect(nov_save_write(path, &a) == NOV_OK, "write");
    expect(nov_save_read(path, &b) == NOV_OK, "read");
    expect(b.credits == a.credits, "credits");
    expect(b.ship_id == 133 && b.syst_id == 130, "ids");
    expect(b.day == 7 && b.fuel == 400, "day fuel");
    expect(b.cargo[0] == 3, "cargo");
    expect(nov_bits_test(&b.bits, 7) == 1, "bit7");
    expect(b.inv_count == 1 && b.inv[0].id == 200, "inv");
    expect(b.escorts.count == 1, "escorts");

    if (fails == 0) {
        printf("nov_test_save: ALL PASS\n");
        return 0;
    }
    return 1;
}
