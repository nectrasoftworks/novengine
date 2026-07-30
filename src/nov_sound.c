#include "nov_sound.h"

#include <stdio.h>
#include <string.h>

enum { NOV_SOUND_TAGS = 16, NOV_SOUND_TAG_LEN = 16 };

static struct {
    int inited;
    int volume; /* prefs 0..8; 0 = muted (STR# 136) */
    int total;
    char tags[NOV_SOUND_TAGS][NOV_SOUND_TAG_LEN];
    int counts[NOV_SOUND_TAGS];
} g_snd;

int nov_sound_init(void)
{
    memset(&g_snd, 0, sizeof(g_snd));
    g_snd.inited = 1;
    g_snd.volume = 4; /* "Normal" */
    return 0;
}

void nov_sound_set_volume(int level)
{
    if (level < 0) {
        level = 0;
    }
    if (level > 8) {
        level = 8;
    }
    g_snd.volume = level;
}

int nov_sound_get_volume(void)
{
    return g_snd.volume;
}

void nov_sound_shutdown(void)
{
    memset(&g_snd, 0, sizeof(g_snd));
}

int nov_sound_play(const char *tag)
{
    int i;
    if (!g_snd.inited || tag == NULL || tag[0] == '\0') {
        return 0;
    }
    if (g_snd.volume <= 0) {
        return 0; /* muted: no cue emitted (prefs volume 0) */
    }
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (g_snd.tags[i][0] && strcmp(g_snd.tags[i], tag) == 0) {
            g_snd.counts[i]++;
            g_snd.total++;
            return g_snd.counts[i];
        }
    }
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (g_snd.tags[i][0] == '\0') {
            snprintf(g_snd.tags[i], NOV_SOUND_TAG_LEN, "%s", tag);
            g_snd.counts[i] = 1;
            g_snd.total++;
            return 1;
        }
    }
    g_snd.total++;
    return 0;
}

int nov_sound_play_count(const char *tag)
{
    int i;
    if (tag == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (strcmp(g_snd.tags[i], tag) == 0) {
            return g_snd.counts[i];
        }
    }
    return 0;
}

int nov_sound_total_plays(void)
{
    return g_snd.total;
}
