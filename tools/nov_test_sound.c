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

    /* Prefs Sound Volume (STR# 136): default Normal, 0 mutes cues. */
    expect(nov_sound_get_volume() == 4, "default volume Normal (4)");
    nov_sound_set_volume(0);
    expect(nov_sound_play("weap") == 0, "muted volume emits no cue");
    expect(nov_sound_total_plays() == 3, "muted play does not count");
    nov_sound_set_volume(8);
    expect(nov_sound_get_volume() == 8, "volume set to max");
    expect(nov_sound_play("weap") == 3, "unmuted resumes cues");
    nov_sound_set_volume(99);
    expect(nov_sound_get_volume() == 8, "volume clamps at 8");
    nov_sound_set_volume(-5);
    expect(nov_sound_get_volume() == 0, "volume clamps at 0");
    nov_sound_shutdown();
    if (fails == 0) {
        printf("nov_test_sound: ALL PASS\n");
        return 0;
    }
    return 1;
}
