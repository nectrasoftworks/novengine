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
 */
void nov_sound_set_volume(int level);
int nov_sound_get_volume(void);

int nov_sound_play_count(const char *tag);
int nov_sound_total_plays(void);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SOUND_H */
