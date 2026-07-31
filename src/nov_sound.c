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
    float remain[NOV_SOUND_TAGS]; /* seconds left of the last play */
} g_snd;

static int snd_slot(const char *tag)
{
    int i;

    if (tag == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (strncmp(g_snd.tags[i], tag, NOV_SOUND_TAG_LEN - 1) == 0 &&
            g_snd.tags[i][0] != '\0') {
            return i;
        }
    }
    return -1;
}

float nov_sound_duration(const unsigned char *snd, unsigned long size)
{
    unsigned long off;
    unsigned long rate_fixed;
    double rate;
    unsigned char encode;

    if (snd == NULL || size < 24u) {
        return 0.0f;
    }
    /* Format 1: numSynths, then one synth entry, then numCmds and a cmd. */
    if (((unsigned)snd[0] << 8 | snd[1]) != 1u) {
        return 0.0f;
    }
    /* The bufferCmd's param2 is the offset of the sampled sound header. */
    off = ((unsigned long)snd[16] << 24) | ((unsigned long)snd[17] << 16) |
          ((unsigned long)snd[18] << 8) | (unsigned long)snd[19];
    /*
     * Phrased so it cannot wrap: off is read from the file, and on a
     * build where unsigned long is 32 bits, off + 22 overflows to a small
     * number and waves the read through.
     */
    if (off >= size || (unsigned long)(size - off) < 22u) {
        return 0.0f;
    }
    rate_fixed = ((unsigned long)snd[off + 8] << 24) |
                 ((unsigned long)snd[off + 9] << 16) |
                 ((unsigned long)snd[off + 10] << 8) |
                 (unsigned long)snd[off + 11];
    rate = (double)rate_fixed / 65536.0;
    if (rate <= 0.0) {
        return 0.0f;
    }
    encode = snd[off + 20];
    if (encode == 0xfe) {
        /* CmpSoundHeader: numFrames follows, 64 ima4 samples per frame. */
        unsigned long frames;

        if (off + 26u > size) {
            return 0.0f;
        }
        frames = ((unsigned long)snd[off + 22] << 24) |
                 ((unsigned long)snd[off + 23] << 16) |
                 ((unsigned long)snd[off + 24] << 8) |
                 (unsigned long)snd[off + 25];
        return (float)((double)frames * 64.0 / rate);
    }
    {
        unsigned long len = ((unsigned long)snd[off + 4] << 24) |
                            ((unsigned long)snd[off + 5] << 16) |
                            ((unsigned long)snd[off + 6] << 8) |
                            (unsigned long)snd[off + 7];

        return (float)((double)len / rate);
    }
}

int nov_sound_play_for(const char *tag, float dur_s)
{
    int n = nov_sound_play(tag);
    int slot = snd_slot(tag);

    if (slot >= 0 && dur_s > 0.0f) {
        g_snd.remain[slot] = dur_s;
    }
    return n;
}

void nov_sound_tick(float dt)
{
    int i;

    if (dt <= 0.0f) {
        return;
    }
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (g_snd.remain[i] > 0.0f) {
            g_snd.remain[i] -= dt;
            if (g_snd.remain[i] < 0.0f) {
                g_snd.remain[i] = 0.0f;
            }
        }
    }
}

int nov_sound_playing(const char *tag)
{
    int slot = snd_slot(tag);

    return (slot >= 0 && g_snd.remain[slot] > 0.0f) ? 1 : 0;
}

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
