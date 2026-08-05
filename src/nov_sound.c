#include "nov_sound.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#ifdef NOV_HAVE_MPG123
#include <mpg123.h>
#endif

enum {
    /* PE owns at least 5 fixed + 256 general + 64 weapon handle slots. */
    NOV_SOUND_TAGS = 512,
    NOV_SOUND_TAG_LEN = 16,
    NOV_SOUND_VOICES = 16,
    NOV_SOUND_MIX_RATE = 44100
};

typedef struct nov_sound_voice {
    short *samples;
    size_t frames;
    int channels;
    double pos;
    double step;
    int tag_slot;
    unsigned priority;
    unsigned level;
} nov_sound_voice;

static struct {
    int inited;
    int volume; /* prefs 0..8; 0 = muted (STR# 136) */
    int total;
    char tags[NOV_SOUND_TAGS][NOV_SOUND_TAG_LEN];
    int counts[NOV_SOUND_TAGS];
    float remain[NOV_SOUND_TAGS]; /* seconds left of the last play */
    const nov_store *store;
    nov_sound_voice voices[NOV_SOUND_VOICES];
    int voice_count;
    short *cached_samples[NOV_SOUND_TAGS];
    size_t cached_counts[NOV_SOUND_TAGS];
    double cached_rates[NOV_SOUND_TAGS];
    int cached_channels[NOV_SOUND_TAGS];
    short *music_samples;
    size_t music_frames;
    int music_channels;
    double music_rate;
    double music_pos;
    int music_enabled;
    int music_playing;
    int music_gain_step;
#ifdef NOV_HAVE_MPG123
    int mpg123_inited;
#endif
} g_snd;

/* PE: none — big-endian read helper. */
static unsigned long read_be32(const unsigned char *p)
{
    return ((unsigned long)p[0] << 24) | ((unsigned long)p[1] << 16) |
           ((unsigned long)p[2] << 8) | (unsigned long)p[3];
}

/* PE: none — big-endian read helper. */
static unsigned read_be16(const unsigned char *p)
{
    return ((unsigned)p[0] << 8) | (unsigned)p[1];
}

/*
 * Walk a Mac 'snd ' resource (format 1 or 2) to the sampled sound header
 * its bufferCmd points at. Every offset is length-checked first.
 *
 * PE: none — 'snd ' layout helper shared by duration and decode.
 */
static int sampled_header_offset(const unsigned char *snd, size_t size,
                                 unsigned long *out)
{
    unsigned fmt, command_count;
    size_t command_at, i;
    if (snd == NULL || out == NULL || size < 6u) return 0;
    fmt = read_be16(snd);
    if (fmt == 1u) {
        unsigned modifier_count = read_be16(snd + 2u);
        if ((size_t)modifier_count > (size - 6u) / 6u) return 0;
        command_at = 4u + (size_t)modifier_count * 6u;
        if (command_at > size || size - command_at < 2u) return 0;
        command_count = read_be16(snd + command_at);
        command_at += 2u;
    } else if (fmt == 2u) {
        command_count = read_be16(snd + 4u);
        command_at = 6u;
    } else {
        return 0;
    }
    if (command_count == 0u || (size_t)command_count >
        (size - command_at) / 8u) return 0;
    for (i = 0u; i < (size_t)command_count; i++, command_at += 8u) {
        unsigned command = read_be16(snd + command_at);
        /* bufferCmd is 81; dataOffsetFlag may be present in authored snds. */
        if ((command & 0x7fffu) == 81u) {
            *out = read_be32(snd + command_at + 4u);
            return *out < size;
        }
    }
    return 0;
}

/* PE: none — mixer bookkeeping. */
static void voice_clear(nov_sound_voice *v)
{
    if (v != NULL) {
        memset(v, 0, sizeof(*v));
        v->tag_slot = -1;
    }
}

/* PE: none — mixer bookkeeping (the PE compacts its command array too). */
static void voice_remove(int at)
{
    if (at < 0 || at >= g_snd.voice_count) return;
    if (at + 1 < g_snd.voice_count)
        memmove(&g_snd.voices[at], &g_snd.voices[at + 1],
                (size_t)(g_snd.voice_count - at - 1) *
                sizeof(g_snd.voices[0]));
    g_snd.voice_count--;
    voice_clear(&g_snd.voices[g_snd.voice_count]);
}

/*
 * Apple IMA4: one 34-byte packet expands to 64 signed samples.
 *
 * PE: none — the PE's Sound Manager decodes ima4 inside the OS; this is
 * the published IMA ADPCM step table and update rule.
 */
static int ima4_packet(const unsigned char *src, short *dst)
{
    static const int index_delta[16] = {
        -1, -1, -1, -1, 2, 4, 6, 8,
        -1, -1, -1, -1, 2, 4, 6, 8
    };
    static const int steps[89] = {
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,
        50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,
        253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,
        1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,
        3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,
        10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,
        27086,29794,32767
    };
    int hdr = (int)((unsigned)src[0] << 8 | src[1]);
    int predictor = hdr & 0xff80;
    int index = hdr & 0x7f;
    int i;

    if ((predictor & 0x8000) != 0) predictor -= 0x10000;
    if (index > 88) index = 88;
    for (i = 0; i < 64; i++) {
        int code = (i & 1) == 0 ? (src[2 + i / 2] & 15)
                                : (src[2 + i / 2] >> 4);
        int step = steps[index];
        int diff = step >> 3;
        if ((code & 1) != 0) diff += step >> 2;
        if ((code & 2) != 0) diff += step >> 1;
        if ((code & 4) != 0) diff += step;
        predictor += (code & 8) != 0 ? -diff : diff;
        if (predictor > 32767) predictor = 32767;
        if (predictor < -32768) predictor = -32768;
        index += index_delta[code];
        if (index < 0) index = 0;
        if (index > 88) index = 88;
        dst[i] = (short)predictor;
    }
    return 1;
}

/*
 * Decode the sampled-sound forms Nova ships: standard 8-bit mono
 * (encode 0x00), extended 8/16-bit mono or stereo (0xFF), and ima4
 * compressed (0xFE).
 *
 * PE: none — the PE hands the resource to the Sound Manager whole.
 */
static int decode_snd(const unsigned char *snd, size_t size, short **out,
                      size_t *out_frames, int *out_channels,
                      double *out_rate)
{
    unsigned long off, rate_fixed;
    size_t i;

    if (out == NULL || out_frames == NULL || out_channels == NULL ||
        out_rate == NULL) return 0;
    *out = NULL; *out_frames = 0; *out_channels = 0; *out_rate = 0.0;
    if (!sampled_header_offset(snd, size, &off)) return 0;
    if (off >= size || size - (size_t)off < 22u) return 0;
    rate_fixed = read_be32(snd + off + 8);
    if (rate_fixed == 0u) return 0;
    *out_rate = (double)rate_fixed / 65536.0;
    if (snd[off + 20] == 0) {
        unsigned long n = read_be32(snd + off + 4);
        short *pcm;
        if (n == 0u || (size_t)n > size - (size_t)off - 22u ||
            (size_t)n > SIZE_MAX / sizeof(*pcm)) return 0;
        pcm = (short *)malloc((size_t)n * sizeof(*pcm));
        if (pcm == NULL) return 0;
        for (i = 0; i < (size_t)n; i++)
            pcm[i] = (short)(((int)snd[off + 22u + i] - 128) * 256);
        *out = pcm; *out_frames = (size_t)n; *out_channels = 1;
        return 1;
    }
    /* Extended PCM SoundHeader: mono/stereo, 8- or big-endian 16-bit. */
    if (snd[off + 20] == 0xff && size - (size_t)off >= 64u) {
        unsigned long channels = read_be32(snd + off + 4);
        unsigned long frames = read_be32(snd + off + 22);
        unsigned sample_bits = ((unsigned)snd[off + 48] << 8) |
                               (unsigned)snd[off + 49];
        size_t samples, bytes;
        short *pcm;
        if ((channels != 1u && channels != 2u) || frames == 0u ||
            (sample_bits != 8u && sample_bits != 16u) ||
            (size_t)frames > SIZE_MAX / (size_t)channels) return 0;
        samples = (size_t)frames * (size_t)channels;
        if (samples > SIZE_MAX / (sample_bits / 8u)) return 0;
        bytes = samples * (sample_bits / 8u);
        if (bytes > size - (size_t)off - 64u ||
            samples > SIZE_MAX / sizeof(*pcm)) return 0;
        pcm = (short *)malloc(samples * sizeof(*pcm));
        if (pcm == NULL) return 0;
        for (i = 0; i < samples; i++) {
            if (sample_bits == 8u)
                pcm[i] = (short)(((int)snd[off + 64u + i] - 128) * 256);
            else {
                int value = ((int)snd[off + 64u + i * 2u] << 8) |
                            snd[off + 65u + i * 2u];
                if (value >= 0x8000) value -= 0x10000;
                pcm[i] = (short)value;
            }
        }
        *out = pcm; *out_frames = (size_t)frames;
        *out_channels = (int)channels;
        return 1;
    }
    if (snd[off + 20] == 0xfe && size - (size_t)off >= 64u) {
        unsigned long channels = read_be32(snd + off + 4);
        unsigned long packets = read_be32(snd + off + 22);
        size_t packet_count, sample_count, bytes;
        short *pcm;
        if ((channels != 1u && channels != 2u) ||
            memcmp(snd + off + 40u, "ima4", 4u) != 0 ||
            (((unsigned)snd[off + 62u] << 8) | snd[off + 63u]) != 16u ||
            packets == 0u || packets > SIZE_MAX / 64u)
            return 0;
        packet_count = (size_t)packets;
        if (packet_count > SIZE_MAX / ((size_t)channels * 34u)) return 0;
        bytes = packet_count * (size_t)channels * 34u;
        if (bytes > size - (size_t)off - 64u) return 0;
        if (packet_count > SIZE_MAX / (64u * (size_t)channels)) return 0;
        sample_count = packet_count * 64u * (size_t)channels;
        if (sample_count > SIZE_MAX / sizeof(*pcm)) return 0;
        pcm = (short *)malloc(sample_count * sizeof(*pcm));
        if (pcm == NULL) return 0;
        for (i = 0; i < packet_count; i++) {
            size_t ch;
            short decoded[64];
            for (ch = 0; ch < (size_t)channels; ch++) {
                size_t j;
                const unsigned char *packet = snd + off + 64u +
                    (i * (size_t)channels + ch) * 34u;
                (void)ima4_packet(packet, decoded);
                for (j = 0; j < 64u; j++)
                    pcm[(i * 64u + j) * (size_t)channels + ch] = decoded[j];
            }
        }
        *out = pcm; *out_frames = packet_count * 64u;
        *out_channels = (int)channels;
        return 1;
    }
    return 0;
}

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
 * Length in seconds of a Mac 'snd ' resource: follow the bufferCmd's
 * param2 to the sampled sound header, then either numFrames x 64 (ima4)
 * or the byte length, over the 16.16 sample rate.
 *
 * PE: 004b0a07, inside FUN_004b0740 — close. The PE computes the same
 * quantity as numFrames x 60 / sampleRate, i.e. in 60 Hz ticks rather
 * than seconds, and only for the two warp-up sounds, caching the result
 * at DAT_007354c0. Its header walk has not been read field by field;
 * this one follows the Mac 'snd ' layout.
 */
float nov_sound_duration(const unsigned char *snd, unsigned long size)
{
    unsigned long off;
    unsigned long rate_fixed;
    double rate;
    unsigned char encode;

    if (snd == NULL || size < 14u) {
        return 0.0f;
    }
    /* Format 1 or 2 bufferCmd param2 points at the sampled header. */
    if (!sampled_header_offset(snd, (size_t)size, &off)) return 0.0f;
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

        if ((unsigned long)(size - off) < 26u) {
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
 * Play a cue and retain a duration fallback for a missing/unsupported
 * ambience resource. Decoded cues are queried from the live mixer.
 *
 * PE: FUN_004bc2a0 — subset, the resource-to-mixer play path (FUN_0046aad0
 * that an older note cited is the two-level averaging wrapper). The PE
 * asks later through FUN_004d6770; the timer is an engine safety fallback
 * for a cue the decoder cannot voice.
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
 * PE: none — advances only the unsupported-resource fallback clock. The
 * PE has no equivalent because its mixer keeps its own.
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
 * PE: FUN_004d6770 — close, same live-command query ("is this cue still
 * sounding?"). The fallback timer applies only when a malformed or
 * unavailable ambience resource could otherwise wedge replay upkeep.
 */
int nov_sound_playing(const char *tag)
{
    int slot = snd_slot(tag);
    int i;

    if (slot < 0) return 0;
    for (i = 0; i < NOV_SOUND_VOICES; i++) {
        if (g_snd.voices[i].samples != NULL &&
            g_snd.voices[i].tag_slot == slot) return 1;
    }
    return g_snd.remain[slot] > 0.0f ? 1 : 0;
}

/* PE: FUN_004d67d0 — close, matching removal and command compaction. */
int nov_sound_stop(const char *tag)
{
    int slot = tag != NULL ? snd_slot(tag) : -1;
    int stopped = 0;
    int i = 0;

    if (tag != NULL && slot < 0) return 0;
    while (i < g_snd.voice_count) {
        if (tag == NULL || g_snd.voices[i].tag_slot == slot) {
            voice_remove(i);
            stopped++;
        } else {
            i++;
        }
    }
    if (tag == NULL) {
        for (i = 0; i < NOV_SOUND_TAGS; i++) g_snd.remain[i] = 0.0f;
    } else {
        g_snd.remain[slot] = 0.0f;
    }
    return stopped;
}

/*
 * PE: FUN_00416100 / FUN_004d6290 — close. The PE requests its channels
 * and eagerly obtains its fixed sound handles ("loading sounds"); this
 * engine binds the merged store at boot and decodes on first use.
 */
int nov_sound_init(void)
{
    int i;
    memset(&g_snd, 0, sizeof(g_snd));
    for (i = 0; i < NOV_SOUND_VOICES; i++) g_snd.voices[i].tag_slot = -1;
    g_snd.inited = 1;
    g_snd.volume = 4; /* "Normal" */
    return 0;
}

/*
 * PE: DAT_005914e2 — close, the PE's prefs Sound Volume global, 0..8
 * over STR# 136 (DITL 4003 items 4/5). The PE scales each cue by it;
 * the mixer uses the PE steady-music Q8 curve of 32 units per step
 * (FUN_004ab8d0: min(level*32, 256)); music startup separately uses 48
 * (FUN_004ab5d0).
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
 * PE: FUN_004acac0 / FUN_004ab820 / FUN_004d67d0 — close. Voices, decoded
 * resources, intro-music decoder state and the device-facing PCM source
 * are released ("disposing sounds").
 */
void nov_sound_shutdown(void)
{
    int i;
    (void)nov_sound_stop(NULL);
    for (i = 0; i < NOV_SOUND_TAGS; i++) free(g_snd.cached_samples[i]);
    free(g_snd.music_samples);
#ifdef NOV_HAVE_MPG123
    if (g_snd.mpg123_inited) mpg123_exit();
#endif
    memset(&g_snd, 0, sizeof(g_snd));
}

/*
 * PE: 0048b250 — close collectively: the PE eagerly loads the menu snd
 * cues; the bound store provides the same authored cues lazily. Binding
 * drops every decoded cache entry, so a rebind cannot serve stale data.
 */
void nov_sound_bind_store(const nov_store *store)
{
    int i;
    for (i = 0; i < NOV_SOUND_VOICES; i++) voice_clear(&g_snd.voices[i]);
    g_snd.voice_count = 0;
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        free(g_snd.cached_samples[i]);
        g_snd.cached_samples[i] = NULL;
        g_snd.cached_counts[i] = 0u;
        g_snd.cached_rates[i] = 0.0;
        g_snd.cached_channels[i] = 0;
    }
    g_snd.store = store;
}

/* PE: none — engine tag convention ("snd-N" names snd resource N). */
static int resource_id_from_tag(const char *tag, nov_i16 *out)
{
    char *end;
    long id;
    if (tag == NULL || out == NULL || strncmp(tag, "snd-", 4) != 0)
        return 0;
    id = strtol(tag + 4, &end, 10);
    if (end == tag + 4 || *end != '\0' || id < INT16_MIN || id > INT16_MAX)
        return 0;
    *out = (nov_i16)id;
    return 1;
}

/*
 * Resolve a snd-N tag against the bound store, decode (with cache) and
 * admit the voice into the bounded mixer.
 *
 * PE: FUN_004d64f0 / FUN_004d6550 — close collectively (both read in the
 * decompiler). The first builds the fixed-rate playback command with the
 * one level duplicated into both level fields; the second claims one of
 * the mixer's 16 command slots: priority 0 becomes 1, both levels clamp
 * to 128, the walk advances while the new priority is below an entry's
 * or the new summed level is below an entry's sum, insertion past slot
 * 15 is rejected, and insertion before the tail shifts (and at 16
 * evicts) the tail. This engine stores the rounded mean instead of the
 * pair, which orders identically. SDL-side linear interpolation replaces
 * the PE library's rate converter.
 */
static void start_resource_voice(const char *tag, int tag_slot,
                                 unsigned priority, unsigned level)
{
    nov_type type;
    nov_i16 id;
    const nov_res_ref *ref;
    const nov_u8 *data;
    nov_u32 len = 0;
    short *pcm = NULL;
    size_t frames = 0;
    int channels = 0;
    double rate = 0.0;
    int chosen;

    if (g_snd.store == NULL || tag_slot < 0 || tag_slot >= NOV_SOUND_TAGS ||
        !resource_id_from_tag(tag, &id) || nov_type_parse("snd ", &type) != 0)
        return;
    if (g_snd.cached_samples[tag_slot] != NULL) {
        pcm = g_snd.cached_samples[tag_slot];
        frames = g_snd.cached_counts[tag_slot];
        rate = g_snd.cached_rates[tag_slot];
        channels = g_snd.cached_channels[tag_slot];
    } else {
        ref = nov_store_find(g_snd.store, &type, id);
        data = nov_store_data(g_snd.store, ref, &len);
        if (data == NULL || !decode_snd(data, (size_t)len, &pcm, &frames,
                                        &channels, &rate))
            return;
        g_snd.cached_samples[tag_slot] = pcm;
        g_snd.cached_counts[tag_slot] = frames;
        g_snd.cached_rates[tag_slot] = rate;
        g_snd.cached_channels[tag_slot] = channels;
    }
    chosen = 0;
    while (chosen < g_snd.voice_count &&
           (priority < g_snd.voices[chosen].priority ||
            level < g_snd.voices[chosen].level)) chosen++;
    if (chosen >= NOV_SOUND_VOICES) return;
    if (g_snd.voice_count < NOV_SOUND_VOICES) g_snd.voice_count++;
    if (chosen + 1 < g_snd.voice_count)
        memmove(&g_snd.voices[chosen + 1], &g_snd.voices[chosen],
                (size_t)(g_snd.voice_count - chosen - 1) *
                sizeof(g_snd.voices[0]));
    voice_clear(&g_snd.voices[chosen]);
    g_snd.voices[chosen].samples = pcm;
    g_snd.voices[chosen].frames = frames;
    g_snd.voices[chosen].channels = channels;
    g_snd.voices[chosen].step = rate / (double)NOV_SOUND_MIX_RATE;
    g_snd.voices[chosen].tag_slot = tag_slot;
    g_snd.voices[chosen].priority = priority;
    g_snd.voices[chosen].level = level;
}

/*
 * Render signed 16-bit stereo at 44100 Hz from the live voices and the
 * intro-music track. This is the deterministic device boundary.
 *
 * PE: none — engine-native software mixer standing in for the PE's
 * Sound Manager channels; levels follow the verified Q8 gain curve
 * (32 Q8 units per prefs step, FUN_004ab8d0).
 */
size_t nov_sound_mix_s16(short *out, size_t frames)
{
    size_t f;
    int v;
    if (out == NULL || frames == 0u) return 0u;
    if (frames > SIZE_MAX / (2u * sizeof(*out))) return 0u;
    memset(out, 0, frames * 2u * sizeof(*out));
    for (f = 0; f < frames; f++) {
        long mixed_l = 0;
        long mixed_r = 0;
        for (v = 0; v < g_snd.voice_count; v++) {
            nov_sound_voice *voice = &g_snd.voices[v];
            size_t at, next;
            double frac;
            long left, right;
            if (voice->samples == NULL) continue;
            at = (size_t)voice->pos;
            if (at >= voice->frames) {
                voice_remove(v--);
                continue;
            }
            next = at + 1u < voice->frames ? at + 1u : at;
            frac = voice->pos - (double)at;
            if (voice->channels == 2) {
                left = (long)((double)voice->samples[at * 2u] * (1.0-frac) +
                              (double)voice->samples[next * 2u] * frac);
                right = (long)((double)voice->samples[at * 2u + 1u] *
                               (1.0-frac) +
                               (double)voice->samples[next * 2u + 1u] * frac);
            } else {
                left = (long)((double)voice->samples[at] * (1.0-frac) +
                              (double)voice->samples[next] * frac);
                right = left;
            }
            /* PE command levels are 0..128. Prefs provide a 0..8 master;
             * the steady music path proves 32 Q8 units per preference step. */
            left = left * (long)voice->level * (long)g_snd.volume / 1024L;
            right = right * (long)voice->level * (long)g_snd.volume / 1024L;
            mixed_l += left;
            mixed_r += right;
            voice->pos += voice->step;
            if (voice->pos >= (double)voice->frames) voice_remove(v--);
        }
        if (g_snd.music_playing && g_snd.music_samples != NULL) {
            size_t at = (size_t)g_snd.music_pos;
            size_t next;
            double frac;
            long left, right;
            if (at >= g_snd.music_frames) {
                /* FUN_004ab8d0 restarts a completed intro movie. */
                g_snd.music_pos = 0.0;
                g_snd.music_gain_step = 32;
                at = 0u;
            }
            next = at + 1u < g_snd.music_frames ? at + 1u : at;
            frac = g_snd.music_pos - (double)at;
            if (g_snd.music_channels == 2) {
                left = (long)((double)g_snd.music_samples[at * 2u] *
                              (1.0-frac) +
                              (double)g_snd.music_samples[next * 2u] * frac);
                right = (long)((double)g_snd.music_samples[at * 2u + 1u] *
                               (1.0-frac) +
                               (double)g_snd.music_samples[next * 2u + 1u] * frac);
            } else {
                left = (long)((double)g_snd.music_samples[at] * (1.0-frac) +
                              (double)g_snd.music_samples[next] * frac);
                right = left;
            }
            {
                long gain = (long)g_snd.volume * g_snd.music_gain_step;
                if (gain > 256L) gain = 256L;
                mixed_l += left * gain / 256L;
                mixed_r += right * gain / 256L;
            }
            g_snd.music_pos += g_snd.music_rate /
                               (double)NOV_SOUND_MIX_RATE;
        }
        if (mixed_l > 32767L) mixed_l = 32767L;
        if (mixed_l < -32768L) mixed_l = -32768L;
        if (mixed_r > 32767L) mixed_r = 32767L;
        if (mixed_r < -32768L) mixed_r = -32768L;
        out[f * 2u] = (short)mixed_l;
        out[f * 2u + 1u] = (short)mixed_r;
    }
    return frames;
}

/* PE: DAT_00870db0 — close, the live command count the PE keeps. */
int nov_sound_active_voices(void)
{
    return g_snd.voice_count;
}

/*
 * Emit one cue, counted by tag. A snd-N tag also resolves, validates and
 * starts that resource in the software mixer. Volume 0 emits nothing at
 * all, which is what makes the mute preference observable in tests.
 *
 * PE: FUN_004bc2a0 — subset, the load-'snd '-by-id-and-play path, at the
 * mixer's maximum level; the tag counting is a test affordance.
 */
int nov_sound_play(const char *tag)
{
    return nov_sound_play_levels(tag, 1, 128, 128);
}

/*
 * PE: FUN_0046aad0 — close (read in the decompiler): the PE wrapper
 * submits the rounded arithmetic mean of its two signed level inputs as
 * one centred level; they are not left/right pan controls.
 */
int nov_sound_play_levels(const char *tag, int priority,
                          int level_a, int level_b)
{
    int i;
    int sum;
    unsigned level;
    if (!g_snd.inited || tag == NULL || tag[0] == '\0') {
        return 0;
    }
    if (g_snd.volume <= 0) {
        return 0; /* muted: no cue emitted (prefs volume 0) */
    }
    if (level_a < 0) level_a = 0;
    if (level_b < 0) level_b = 0;
    if (level_a > 128) level_a = 128;
    if (level_b > 128) level_b = 128;
    sum = level_a + level_b;
    level = (unsigned)((sum + 1) / 2);
    if (priority < 1) priority = 1;
    if (priority > 65535) priority = 65535;
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (g_snd.tags[i][0] && strcmp(g_snd.tags[i], tag) == 0) {
            g_snd.counts[i]++;
            g_snd.total++;
            start_resource_voice(tag, i, (unsigned)priority, level);
            return g_snd.counts[i];
        }
    }
    for (i = 0; i < NOV_SOUND_TAGS; i++) {
        if (g_snd.tags[i][0] == '\0') {
            snprintf(g_snd.tags[i], NOV_SOUND_TAG_LEN, "%s", tag);
            g_snd.counts[i] = 1;
            g_snd.total++;
            start_resource_voice(tag, i, (unsigned)priority, level);
            return 1;
        }
    }
    g_snd.total++;
    return 0;
}

/* PE: none — clean-room deterministic test seam for the music mixer. */
int nov_music_set_pcm_for_test(const short *pcm, size_t frames,
                               int channels, int sample_rate)
{
    size_t samples;
    short *copy;
    if (pcm == NULL || frames == 0u || (channels != 1 && channels != 2) ||
        sample_rate <= 0 || frames > SIZE_MAX / (size_t)channels) return -1;
    samples = frames * (size_t)channels;
    if (samples > SIZE_MAX / sizeof(*copy)) return -1;
    copy = (short *)malloc(samples * sizeof(*copy));
    if (copy == NULL) return -1;
    memcpy(copy, pcm, samples * sizeof(*copy));
    free(g_snd.music_samples);
    g_snd.music_samples = copy;
    g_snd.music_frames = frames;
    g_snd.music_channels = channels;
    g_snd.music_rate = (double)sample_rate;
    g_snd.music_pos = 0.0;
    g_snd.music_gain_step = 32;
    return 0;
}

/*
 * PE: none — mpg123 stands in for the QuickTime import the PE leans on
 * for its external music file.
 */
static int decode_mp3_file(const char *path)
{
#ifdef NOV_HAVE_MPG123
    mpg123_handle *mh = NULL;
    unsigned char *bytes = NULL;
    size_t used = 0u, cap = 0u;
    long rate = 0;
    int channels = 0, encoding = 0;
    int err = MPG123_OK;
    int ok = -1;
    mh = mpg123_new(NULL, &err);
    if (mh == NULL || mpg123_open(mh, path) != MPG123_OK) goto done;
    if (mpg123_getformat(mh, &rate, &channels, &encoding) != MPG123_OK ||
        rate <= 0 || (channels != 1 && channels != 2) ||
        (encoding & MPG123_ENC_SIGNED_16) == 0) goto done;
    for (;;) {
        size_t got = 0u;
        int rc;
        size_t chunk = mpg123_outblock(mh);
        unsigned char *grown;
        if (chunk == 0u || used > SIZE_MAX - chunk) goto done;
        if (used + chunk > cap) {
            size_t next = cap == 0u ? chunk : cap;
            while (next < used + chunk) {
                if (next > SIZE_MAX / 2u) { next = used + chunk; break; }
                next *= 2u;
            }
            grown = (unsigned char *)realloc(bytes, next);
            if (grown == NULL) goto done;
            bytes = grown; cap = next;
        }
        rc = mpg123_read(mh, bytes + used, cap - used, &got);
        used += got;
        if (rc == MPG123_DONE) break;
        if (rc == MPG123_NEW_FORMAT) {
            long nr; int nc, ne;
            if (mpg123_getformat(mh, &nr, &nc, &ne) != MPG123_OK ||
                nr != rate || nc != channels || ne != encoding) goto done;
        } else if (rc != MPG123_OK) goto done;
    }
    if (used == 0u || used % ((size_t)channels * sizeof(short)) != 0u)
        goto done;
    free(g_snd.music_samples);
    g_snd.music_samples = (short *)bytes;
    bytes = NULL;
    g_snd.music_frames = used / ((size_t)channels * sizeof(short));
    g_snd.music_channels = channels;
    g_snd.music_rate = (double)rate;
    g_snd.music_pos = 0.0;
    ok = 0;
done:
    free(bytes);
    if (mh != NULL) { (void)mpg123_close(mh); mpg123_delete(mh); }
    return ok;
#else
    (void)path;
    return -1;
#endif
}

/*
 * PE: FUN_004ab5d0 — close, the one external intro track, searched under
 * the game directory; missing or undecodable music is non-fatal. Startup
 * gain is 48 Q8 units per prefs step (the PE's * 0x30), steadying to 32.
 */
int nov_music_open(const char *game_root, int enabled)
{
    static const char *const paths[] = {
        "Nova Plug-ins/Nova Music.mp3", "Nova Files/Nova Music.mp3",
        "Nova Music.mp3"
    };
    char path[1024];
    size_t i;
    g_snd.music_enabled = enabled != 0;
    if (game_root == NULL) return -1;
#ifdef NOV_HAVE_MPG123
    if (mpg123_init() != MPG123_OK) return -1;
    g_snd.mpg123_inited = 1;
#endif
    for (i = 0; i < sizeof(paths) / sizeof(paths[0]); i++) {
        int n = snprintf(path, sizeof(path), "%s/%s", game_root, paths[i]);
        FILE *probe;
        if (n <= 0 || (size_t)n >= sizeof(path)) continue;
        probe = fopen(path, "rb");
        if (probe == NULL) continue;
        (void)fclose(probe);
        if (decode_mp3_file(path) == 0) {
            g_snd.music_playing = g_snd.music_enabled;
            g_snd.music_gain_step = 48;
            return 0;
        }
    }
#ifdef NOV_HAVE_MPG123
    mpg123_exit();
    g_snd.mpg123_inited = 0;
#endif
    return -1;
}

/* PE: FUN_00497cf0 / FUN_004ab8d0 — close, resume/loop intro music. */
void nov_music_main_screen(void)
{
    if (g_snd.music_enabled && g_snd.music_samples != NULL) {
        g_snd.music_playing = 1;
        g_snd.music_gain_step = 32;
        if (g_snd.music_pos >= (double)g_snd.music_frames)
            g_snd.music_pos = 0.0;
    }
}

/* PE: FUN_00497d50 — close, gameplay entry stops the intro movie. */
void nov_music_enter_game(void) { g_snd.music_playing = 0; }

/* PE: FUN_004ab5d0 — subset, only the Intro Music enable gate that
 * function reads from prefs, applied live rather than at open time. */
void nov_music_set_enabled(int enabled)
{
    g_snd.music_enabled = enabled != 0;
    g_snd.music_playing = g_snd.music_enabled &&
                          g_snd.music_samples != NULL;
}

/* PE: none — test affordance over the decoded-track state. */
int nov_music_is_open(void) { return g_snd.music_samples != NULL; }

/* PE: none — test affordance over the playing flag. */
int nov_music_is_playing(void) { return g_snd.music_playing; }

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
