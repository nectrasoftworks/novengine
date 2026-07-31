#include "nov_sound.h"

#include <stdio.h>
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

    /* snd duration, playback state and looping. */
    {
        unsigned char snd[64];

        memset(snd, 0, sizeof(snd));
        /* Format 1, one bufferCmd whose header sits at offset 20. */
        snd[0] = 0; snd[1] = 1;
        snd[19] = 20;
        /* sampleRate 22050.0 as 16.16 at header+8. */
        snd[20 + 8] = 0x56; snd[20 + 9] = 0x22;
        snd[20 + 20] = 0xfe;           /* compressed header */
        snd[20 + 22] = 0; snd[20 + 23] = 0;
        snd[20 + 24] = 0x08; snd[20 + 25] = 0x2e; /* 2094 frames */
        {
            float d = nov_sound_duration(snd, sizeof(snd));

            /* 2094 * 64 / 22050 = 6.078 s, i.e. CE's "Warp up". */
            expect(d > 6.0f && d < 6.2f,
                   "compressed snd duration is frames * 64 / rate");
        }
        expect(nov_sound_duration(NULL, 0) == 0.0f, "NULL snd is 0 s");
        expect(nov_sound_duration(snd, 4) == 0.0f, "a truncated snd is 0 s");

        nov_sound_set_volume(4); /* clamp test above left us muted */
        nov_sound_play_for("amb", 2.0f);
        expect(nov_sound_playing("amb") == 1, "a played cue is sounding");
        nov_sound_tick(1.0f);
        expect(nov_sound_playing("amb") == 1, "and still is halfway through");
        nov_sound_tick(1.5f);
        expect(nov_sound_playing("amb") == 0, "but not once it has run out");
        expect(nov_sound_playing("never-played") == 0,
               "an unplayed cue is not sounding");
    }

    nov_sound_shutdown();
    if (fails == 0) {
        printf("nov_test_sound: ALL PASS\n");
        return 0;
    }
    return 1;
}
