#include "nov_sound.h"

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
    fails = 0;
    (void)nov_sound_init();
    expect(nov_sound_play("weap") == 1, "first weap");
    expect(nov_sound_play("weap") == 2, "second weap");
    expect(nov_sound_play("boom") == 1, "boom");
    expect(nov_sound_play_count("weap") == 2, "count weap");
    expect(nov_sound_total_plays() == 3, "total 3");
    nov_sound_shutdown();
    if (fails == 0) {
        printf("nov_test_sound: ALL PASS\n");
        return 0;
    }
    return 1;
}
