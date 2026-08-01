#ifndef NOV_SOUND_H
#define NOV_SOUND_H

#ifdef __cplusplus
extern "C" {
#endif

int nov_sound_init(void);
void nov_sound_shutdown(void);

/* Play named cue; returns play count for that tag (for tests). */
int nov_sound_play(const char *tag);

/*
 * Prefs "Sound Volume" 0..8 (STR# 136 / PE DAT_005914e2). Level 0 mutes:
 * cues are counted but not emitted, so tests can assert silence.
 *
 * PE: DAT_005914e2 — close; the PE scales each cue, this only mutes.
 */
void nov_sound_set_volume(int level);
int nov_sound_get_volume(void);

int nov_sound_play_count(const char *tag);

/*
 * Duration of a Mac 'snd ' resource in seconds, or 0 when it cannot be
 * read. Format 1 with a bufferCmd: the sampled header at the command's
 * offset gives sampleRate as 16.16 Fixed, then either a plain sample count
 * (encode 0x00) or, for the compressed header EV Nova ships (encode 0xFE),
 * a frame count that is 64 ima4 samples each.
 *
 * PE: 004b0a07, inside FUN_004b0740 — close; the PE computes the same
 * quantity in 60 Hz ticks, and only for the two warp-up sounds.
 */
float nov_sound_duration(const unsigned char *snd, unsigned long size);

/*
 * Play `tag` and remember it as sounding for `dur_s`. nov_sound_tick must
 * be called each frame for nov_sound_playing to mean anything.
 *
 * PE: FUN_0046aad0 — subset; the PE asks the mixer (FUN_004d6770)
 * instead of tracking a duration.
 */
int nov_sound_play_for(const char *tag, float dur_s);
void nov_sound_tick(float dt);
int nov_sound_playing(const char *tag);
int nov_sound_total_plays(void);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SOUND_H */
