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
 * Comm voice lines. The PE picks one each frame in step 11 of its game
 * loop and the resource id is arithmetic, not a table:
 *
 *   snd id = 1000 + VoiceType*100 + kind*10 + variant
 *
 * VoiceType is the government's (gövt +0x00, our voice_type), or 0 when
 * the government id is out of range. `kind` is 0..2 — three kinds of
 * line per voice. `count` is how many variants that (voice, kind) pair
 * actually ships.
 *
 * `forced` is the interesting argument. Pass -1 for "any variant" and
 * the PE rolls freely. Pass 0 or 1 and it treats the variants as
 * yes/no PAIRS, keeping the parity: variant 0 and 2 and 4 are one
 * answer, 1 and 3 and 5 the other. That only works when the count is
 * even, so an odd count falls back to a free roll — which means a voice
 * shipping an odd number of lines silently loses the ability to answer
 * a question either way.
 *
 * `rnd` takes an exclusive upper bound.
 *
 * PE: FUN_004311f0 — subset, the id arithmetic and variant choice; the
 * PE also owns the playing handle and frees it when the sound ends.
 */
#define NOV_SOUND_VOICE_BASE 1000
#define NOV_SOUND_VOICE_KINDS 3

int nov_sound_voice_id(int voice_type,
                       int kind,
                       int count,
                       int forced,
                       int (*rnd)(int));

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
