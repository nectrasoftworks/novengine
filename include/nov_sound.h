#ifndef NOV_SOUND_H
#define NOV_SOUND_H

#include "nov_store.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int nov_sound_init(void);
void nov_sound_shutdown(void);

/*
 * Bind the merged resource store used by production. Named cues of the form
 * "snd-N" then resolve to that snd resource. The store must outlive sound.
 */
void nov_sound_bind_store(const nov_store *store);

/*
 * Render signed 16-bit stereo PCM at 44100 Hz. This is the deterministic
 * mixer/device boundary: tests call it directly and the SDL adapter queues
 * its output to hardware. Returns the number of frames written.
 */
size_t nov_sound_mix_s16(short *out, size_t frames);
int nov_sound_active_voices(void);

/* Play named cue; returns play count for that tag (for tests). */
int nov_sound_play(const char *tag);

/*
 * Play with the PE wrapper's two signed level inputs. FUN_0046aad0 rounds
 * their arithmetic mean and submits that single (centred) level to the
 * mixer; they are not left/right pan controls. Values are clamped by the
 * lower mixer to 0..128. `priority` controls admission when channels overlap.
 */
int nov_sound_play_levels(const char *tag, int priority,
                          int level_a, int level_b);

/*
 * Prefs "Sound Volume" 0..8 (STR# 136 / PE DAT_005914e2). Level 0 mutes:
 * cues are counted but not emitted, so tests can assert silence.
 *
 * PE: DAT_005914e2 — close; level/8 follows the verified steady intro-music
 * gain (`min(level*32, 256)`, FUN_004ab8d0).
 */
void nov_sound_set_volume(int level);
int nov_sound_get_volume(void);

int nov_sound_play_count(const char *tag);

/* Stop every live voice and fallback timer matching tag. NULL stops all.
 * Returns the number of live voices removed.
 * PE: FUN_004d67d0 — close; tags are engine-native stable handle owners. */
int nov_sound_stop(const char *tag);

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
 * read. Format 1 or 2 with a bufferCmd: the sampled header at the command's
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
 * be called each frame. Decoded cues answer nov_sound_playing from the
 * live mixer; the timer covers cues the decoder cannot voice.
 *
 * PE: FUN_004bc2a0 — subset; the PE asks the mixer (FUN_004d6770)
 * instead of tracking a duration.
 */
int nov_sound_play_for(const char *tag, float dur_s);
void nov_sound_tick(float dt);
int nov_sound_playing(const char *tag);
int nov_sound_total_plays(void);

/* External intro-music lifecycle (PE FUN_004ab5d0/004ab8d0/004ab820).
 * Nova has one menu track, searched below the game directory. Missing or
 * undecodable music is non-fatal. Music is mixed by nov_sound_mix_s16.
 */
int nov_music_open(const char *game_root, int enabled);
void nov_music_main_screen(void);
void nov_music_enter_game(void);
void nov_music_set_enabled(int enabled);
int nov_music_is_open(void);
int nov_music_is_playing(void);

/* Clean-room deterministic test seam; copies interleaved signed PCM. */
int nov_music_set_pcm_for_test(const short *pcm, size_t frames,
                               int channels, int sample_rate);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SOUND_H */
