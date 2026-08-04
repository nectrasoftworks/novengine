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

/*
 * PE: none — tag table lookup. The PE addresses a sound by its snd
 * resource handle, held in a global per cue (DAT_00591550 and friends).
 */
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

/*
 * Length in seconds of a Mac format-1 'snd ' resource: follow the
 * bufferCmd's param2 to the sampled sound header, then either numFrames
 * x 64 (ima4) or the byte length, over the 16.16 sample rate.
 *
 * PE: 004b0a07, inside FUN_004b0740 — close. The PE computes the same
 * quantity as numFrames x 60 / sampleRate, i.e. in 60 Hz ticks rather
 * than seconds, and only for the two warp-up sounds, caching the result
 * at DAT_007354c0 (docs/re/hyperspace.md 3.2). Its header walk has not
 * been read field by field; this one follows the Mac 'snd ' layout.
 */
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

/*
 * Play a cue and remember how long it should last, so nov_sound_playing
 * can answer without a mixer.
 *
 * PE: FUN_004bc2a0 — subset, the resource-to-mixer play path (FUN_0046aad0
 * that the old note cited is a one-line volume/pan setter). The PE asks
 * later through FUN_004d6770; duration never enters its picture.
 */
int nov_sound_play_for(const char *tag, float dur_s)
{
    int n = nov_sound_play(tag);
    int slot = snd_slot(tag);

    if (slot >= 0 && dur_s > 0.0f) {
        g_snd.remain[slot] = dur_s;
    }
    return n;
}

/*
 * PE: none — this is the clock that stands in for the mixer. The PE has
 * no equivalent because the mixer keeps its own.
 */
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

/*
 * PE: FUN_004d6770 — close, same question ("is this cue still
 * sounding?"), answered from the countdown nov_sound_play_for started
 * rather than from the mixer. The hyperspace jump gate is the caller
 * that needs it.
 */
int nov_sound_playing(const char *tag)
{
    int slot = snd_slot(tag);

    return (slot >= 0 && g_snd.remain[slot] > 0.0f) ? 1 : 0;
}

/*
 * PE: FUN_00416100 — subset, the PE's init chain loads every snd
 * resource here (its progress line is "loading sounds"); this only
 * clears the counters and sets the default level.
 */
int nov_sound_init(void)
{
    memset(&g_snd, 0, sizeof(g_snd));
    g_snd.inited = 1;
    g_snd.volume = 4; /* "Normal" */
    return 0;
}

/*
 * PE: DAT_005914e2 — close, the PE's prefs Sound Volume global, 0..8
 * over STR# 136 (docs/re/main-menu.md, DITL 4003 items 4/5). The PE
 * scales each cue by it; here only 0 does anything, muting outright.
 */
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

/* PE: DAT_005914e2 — match, read of the same prefs level. */
int nov_sound_get_volume(void)
{
    return g_snd.volume;
}

/*
 * PE: FUN_004acac0 — subset, the PE's cleanup pass disposes the loaded
 * snd resources ("disposing sounds"); there is nothing here but
 * counters to clear.
 */
void nov_sound_shutdown(void)
{
    memset(&g_snd, 0, sizeof(g_snd));
}

/*
 * Emit one cue, counted by tag. Volume 0 emits nothing at all, which is
 * what makes the mute preference observable in tests.
 *
 * PE: FUN_0046aad0 — subset, the PE plays the snd resource through the
 * mixer with a volume and a stereo position; this only records that the
 * cue fired, so the whole simulation stays testable headless.
 */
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

/* PE: none — test affordance; nothing in the PE counts cues. */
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

/* PE: none — test affordance, see nov_sound_play_count. */
int nov_sound_total_plays(void)
{
    return g_snd.total;
}

/*
 * PE: FUN_004311f0 — subset, the voice id arithmetic and variant choice.
 *
 * The odd-count fallback is the PE's, not a simplification: it tests the
 * low bit of the count before it tests anything else about `forced`, and
 * an odd count sends every request down the free-roll path however
 * specific the caller was trying to be.
 */
int nov_sound_voice_id(int voice_type,
                       int kind,
                       int count,
                       int forced,
                       int (*rnd)(int))
{
    int base;
    int variant;

    if (kind < 0 || kind >= NOV_SOUND_VOICE_KINDS) {
        return -1;
    }
    if (voice_type < 0) {
        voice_type = 0; /* PE substitutes 0 for an out-of-range govt */
    }
    if (count <= 0 || rnd == NULL) {
        return -1;
    }

    if (forced < 0 || forced > 1 || (count & 1) != 0) {
        variant = rnd(count);
    } else if (count == 2) {
        variant = forced;
    } else {
        variant = rnd(count / 2) * 2 + forced;
    }

    base = NOV_SOUND_VOICE_BASE + voice_type * 100 + kind * 10;
    return base + variant;
}
