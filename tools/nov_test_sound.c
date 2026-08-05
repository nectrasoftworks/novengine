#include "nov_sound.h"
#include "nov_types.h"

#include <stdio.h>
#include <string.h>
#ifdef NOV_TEST_HAVE_MPG123
#include <sys/stat.h>
#include <unistd.h>
#endif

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

static int rnd_zero(int n)
{
    (void)n;
    return 0;
}

/* Walks 0,1,2,... so the parity assertions see more than one variant. */
static int rnd_seq(int n)
{
    static int k;

    return (n > 0) ? (k++ % n) : 0;
}

static void snd_format1(unsigned char *snd, size_t size, unsigned offset)
{
    if (snd == NULL || size < 20u) return;
    snd[1] = 1;                 /* format 1 */
    snd[3] = 1;                 /* one sampledSynth modifier */
    snd[4] = 0; snd[5] = 5;     /* sampledSynth */
    snd[11] = 1;                /* one command */
    snd[12] = 0x80; snd[13] = 0x51; /* dataOffsetFlag | bufferCmd */
    snd[16] = (unsigned char)(offset >> 24);
    snd[17] = (unsigned char)(offset >> 16);
    snd[18] = (unsigned char)(offset >> 8);
    snd[19] = (unsigned char)offset;
}

static void snd_format2(unsigned char *snd, size_t size, unsigned offset)
{
    if (snd == NULL || size < 14u) return;
    snd[1] = 2;                 /* format 2 */
    snd[5] = 1;                 /* one command */
    snd[6] = 0x80; snd[7] = 0x51;
    snd[10] = (unsigned char)(offset >> 24);
    snd[11] = (unsigned char)(offset >> 16);
    snd[12] = (unsigned char)(offset >> 8);
    snd[13] = (unsigned char)offset;
}

#ifdef NOV_TEST_HAVE_MPG123
/* Three independently generated silent MPEG-2.5 Layer III frames: 8 kHz,
 * mono, 8 kbit/s. Generated with LAME 3.100; no game data is present. */
static const unsigned char synthetic_mp3[] = {
    0xff,0xe3,0x18,0xc4,0x00,0x00,0x00,0x03,0x48,0x00,0x00,0x00,
    0x00,0x4c,0x41,0x4d,0x45,0x33,0x2e,0x31,0x30,0x30,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0xff,0xe3,0x18,0xc4,0x3b,0x00,0x00,0x03,0x48,0x00,0x00,0x00,
    0x00,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0xff,0xe3,0x18,0xc4,0x76,0x00,0x00,0x03,0x48,0x00,0x00,0x00,
    0x00,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,
    0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55
};
#endif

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
        snd_format1(snd, sizeof(snd), 20u);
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
        snd[11] = 0;
        expect(nov_sound_duration(snd, sizeof(snd)) == 0.0f,
               "snd with zero commands is rejected");
        snd[11] = 1; snd[12] = 0; snd[13] = 0;
        expect(nov_sound_duration(snd, sizeof(snd)) == 0.0f,
               "snd without bufferCmd is rejected");
        snd_format1(snd, sizeof(snd), 20u);
        expect(nov_sound_duration(snd, 19) == 0.0f,
               "truncated command record is rejected");
        snd[10] = 0xff; snd[11] = 0xff;
        expect(nov_sound_duration(snd, sizeof(snd)) == 0.0f,
               "oversized command count is rejected");

        /* A bufferCmd may follow other Sound Manager commands. */
        memset(snd, 0, sizeof(snd));
        snd[1] = 1; snd[3] = 1; snd[5] = 5; snd[11] = 2;
        snd[20] = 0x80; snd[21] = 0x51; snd[27] = 28;
        snd[28 + 4] = 0; snd[28 + 5] = 0; snd[28 + 6] = 0;
        snd[28 + 7] = 1;
        snd[28 + 8] = 0xac; snd[28 + 9] = 0x44;
        expect(nov_sound_duration(snd, sizeof(snd)) > 0.0f,
               "parser finds bufferCmd after an earlier command");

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

    /* Production resource lookup -> deterministic mixer -> stereo PCM. */
    {
        unsigned char snd[46];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        short mixed[8];

        memset(snd, 0, sizeof(snd));
        memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file));
        memset(&ref, 0, sizeof(ref));
        snd_format1(snd, sizeof(snd), 20u);
        snd[24] = 0; snd[25] = 0; snd[26] = 0; snd[27] = 4;
        snd[28] = 0xac; snd[29] = 0x44; /* 44100 Hz, 16.16 */
        snd[40] = 0;                /* standard 8-bit header */
        snd[42] = 128; snd[43] = 255; snd[44] = 0; snd[45] = 128;
        file.data = snd; file.size = sizeof(snd);
        file.offsets = offsets; file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type);
        ref.id = 200; ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1;
        store.refs = &ref; store.ref_count = 1;
        nov_sound_bind_store(&store);
        nov_sound_set_volume(8);
        expect(nov_sound_play("snd-200") == 1,
               "resource cue enters the production play path");
        expect(nov_sound_active_voices() == 1, "decoded cue owns one voice");
        expect(nov_sound_stop("snd-200") == 1 &&
                   nov_sound_active_voices() == 0,
               "matching-tag stop releases a live resource voice");
        expect(nov_sound_play("snd-200") == 2,
               "stopped resource cue can be played again");
        expect(nov_sound_mix_s16(mixed, 4) == 4, "mixer renders four frames");
        expect(mixed[0] == 0 && mixed[1] == 0,
               "unsigned silence is centered and duplicated to stereo");
        expect(mixed[2] > 32000 && mixed[3] == mixed[2],
               "positive sample reaches both channels");
        expect(mixed[4] == -32768 && mixed[5] == mixed[4],
               "negative sample preserves signed boundary");
        expect(nov_sound_active_voices() == 0, "finished voice is released");

        lengths[1] = 41; /* before the sample payload */
        nov_sound_bind_store(&store); /* invalidate the decoded-resource cache */
        expect(nov_sound_play("snd-200") == 3, "malformed cue remains safe");
        expect(nov_sound_active_voices() == 0,
               "truncated resource never enters the mixer");
        nov_sound_bind_store(NULL);
    }

    nov_sound_play_for("timer-a", 2.0f);
    nov_sound_play_for("timer-b", 2.0f);
    expect(nov_sound_stop("timer-a") == 0 &&
               !nov_sound_playing("timer-a") && nov_sound_playing("timer-b"),
           "matching-tag stop clears only its fallback timer");
    (void)nov_sound_stop(NULL);
    expect(!nov_sound_playing("timer-b"), "NULL stop clears all sound state");

    /* The shipped corpus also contains format-2 command headers. */
    {
        unsigned char snd[37];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        short mixed[2];
        memset(snd, 0, sizeof(snd)); memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file)); memset(&ref, 0, sizeof(ref));
        snd_format2(snd, sizeof(snd), 14u);
        snd[21] = 1;              /* one standard sample */
        snd[22] = 0xac; snd[23] = 0x44; /* 44100 Hz */
        snd[36] = 255;
        file.data = snd; file.size = sizeof(snd); file.offsets = offsets;
        file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type); ref.id = 205;
        ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1; store.refs = &ref;
        store.ref_count = 1;
        nov_sound_bind_store(&store); nov_sound_set_volume(8);
        (void)nov_sound_play("snd-205");
        (void)nov_sound_mix_s16(mixed, 1);
        expect(mixed[0] > 32000 && mixed[1] == mixed[0],
               "format-2 sampled-sound command decodes");
        nov_sound_bind_store(NULL);
    }

    /* Minimal clean-room IMA4 packet; no shipped sample bytes involved. */
    {
        unsigned char snd[118];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        short mixed[2];

        memset(snd, 0, sizeof(snd)); memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file)); memset(&ref, 0, sizeof(ref));
        snd_format1(snd, sizeof(snd), 20u);
        snd[27] = 1;               /* one channel */
        snd[28] = 0xac; snd[29] = 0x44;
        snd[40] = 0xfe; snd[45] = 1; /* one 64-sample packet */
        memcpy(snd + 60, "ima4", 4);
        snd[82] = 0; snd[83] = 16;
        snd[84] = 0x40; snd[85] = 0; /* predictor 16384, index zero */
        snd[86] = 0x21; /* low nibble +1 is decoded before high nibble +2 */
        file.data = snd; file.size = sizeof(snd); file.offsets = offsets;
        file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type);
        ref.id = 201; ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1; store.refs = &ref;
        store.ref_count = 1;
        nov_sound_bind_store(&store); nov_sound_set_volume(8);
        expect(nov_sound_play("snd-201") == 1, "valid mono IMA4 cue decodes");
        (void)nov_sound_mix_s16(mixed, 1);
        expect(mixed[0] == 16385 && mixed[1] == 16385,
               "IMA4 decodes the low nibble first");
        nov_sound_bind_store(NULL);
    }

    /* Extended stereo PCM remains stereo and is linearly resampled. */
    {
        unsigned char snd[92];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        short mixed[6];

        memset(snd, 0, sizeof(snd)); memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file)); memset(&ref, 0, sizeof(ref));
        snd_format1(snd, sizeof(snd), 20u);
        snd[27] = 2;                 /* two channels */
        snd[28] = 0x56; snd[29] = 0x22; /* 22050 Hz */
        snd[40] = 0xff; snd[45] = 2; /* two frames */
        snd[68] = 0; snd[69] = 16;   /* signed 16-bit PCM */
        snd[84] = 0x00; snd[85] = 0x00; /* L0 */
        snd[86] = 0x40; snd[87] = 0x00; /* R0 */
        snd[88] = 0x40; snd[89] = 0x00; /* L1 */
        snd[90] = 0x00; snd[91] = 0x00; /* R1 */
        file.data = snd; file.size = sizeof(snd); file.offsets = offsets;
        file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type);
        ref.id = 202; ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1; store.refs = &ref;
        store.ref_count = 1;
        nov_sound_bind_store(&store); nov_sound_set_volume(8);
        expect(nov_sound_play_levels("snd-202", 1, 128, 128) == 1,
               "extended stereo PCM enters mixer");
        (void)nov_sound_mix_s16(mixed, 3);
        expect(mixed[0] == 0 && mixed[1] == 16384,
               "stereo channels are preserved");
        expect(mixed[2] > 8000 && mixed[2] < 8300 &&
               mixed[3] > 8000 && mixed[3] < 8300,
               "half-rate input is linearly interpolated");
        nov_sound_bind_store(NULL);
    }

    /* Stereo IMA4 packets are channel-interleaved per compressed frame. */
    {
        unsigned char snd[152];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        short mixed[2];
        memset(snd, 0, sizeof(snd)); memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file)); memset(&ref, 0, sizeof(ref));
        snd_format1(snd, sizeof(snd), 20u); snd[27] = 2;
        snd[28] = 0xac; snd[29] = 0x44; snd[40] = 0xfe; snd[45] = 1;
        memcpy(snd + 60, "ima4", 4); snd[82] = 0; snd[83] = 16;
        snd[84] = 0x20; snd[85] = 0;  /* left predictor +8192 */
        snd[118] = 0xe0; snd[119] = 0; /* right predictor -8192 */
        file.data = snd; file.size = sizeof(snd); file.offsets = offsets;
        file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type); ref.id = 204;
        ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1; store.refs = &ref;
        store.ref_count = 1;
        nov_sound_bind_store(&store); nov_sound_set_volume(8);
        (void)nov_sound_play("snd-204");
        (void)nov_sound_mix_s16(mixed, 1);
        expect(mixed[0] == 8192 && mixed[1] == -8192,
               "stereo IMA4 packets decode into their own channels");
        lengths[1] = sizeof(snd) - 1u;
        nov_sound_bind_store(&store);
        (void)nov_sound_play("snd-204");
        expect(nov_sound_active_voices() == 0,
               "truncated stereo IMA4 never enters mixer");
        nov_sound_bind_store(NULL);
    }

    /* PE two-level wrapper averages, rather than treating levels as pan. */
    {
        unsigned char snd[43];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        short mixed[2];
        memset(snd, 0, sizeof(snd)); memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file)); memset(&ref, 0, sizeof(ref));
        snd_format1(snd, sizeof(snd), 20u); snd[27] = 1;
        snd[28] = 0xac; snd[29] = 0x44; snd[42] = 255;
        file.data = snd; file.size = sizeof(snd); file.offsets = offsets;
        file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type); ref.id = 203;
        ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1; store.refs = &ref;
        store.ref_count = 1;
        nov_sound_bind_store(&store); nov_sound_set_volume(8);
        (void)nov_sound_play_levels("snd-203", 1, 0, 128);
        (void)nov_sound_mix_s16(mixed, 1);
        expect(mixed[0] == mixed[1] && mixed[0] > 16000 && mixed[0] < 16400,
               "two levels produce one centred rounded-average level");
        nov_sound_bind_store(NULL);
    }

    /* FUN_004d6550's ordered 16-command admission is deterministic. */
    {
        unsigned char snd[74];
        nov_store store;
        struct nov_store_file file;
        nov_res_ref ref;
        nov_u32 offsets[2] = {0, 0};
        nov_u32 lengths[2] = {0, sizeof(snd)};
        int i;
        memset(snd, 0, sizeof(snd)); memset(&store, 0, sizeof(store));
        memset(&file, 0, sizeof(file)); memset(&ref, 0, sizeof(ref));
        snd_format1(snd, sizeof(snd), 20u); snd[27] = 32;
        snd[28] = 0xac; snd[29] = 0x44;
        file.data = snd; file.size = sizeof(snd); file.offsets = offsets;
        file.lengths = lengths; file.max_index = 1;
        (void)nov_type_parse("snd ", &ref.type); ref.id = 206;
        ref.rez_index = 1; ref.length = sizeof(snd);
        store.files = &file; store.file_count = 1; store.refs = &ref;
        store.ref_count = 1;
        nov_sound_bind_store(&store); nov_sound_set_volume(8);
        for (i = 0; i < 16; i++)
            (void)nov_sound_play_levels("snd-206", 10, 128, 128);
        expect(nov_sound_active_voices() == 16,
               "mixer admits exactly sixteen commands");
        (void)nov_sound_play_levels("snd-206", 1, 1, 1);
        expect(nov_sound_active_voices() == 16,
               "lower priority/level command is rejected when full");
        (void)nov_sound_play_levels("snd-206", 20, 128, 128);
        expect(nov_sound_active_voices() == 16,
               "higher command displaces the ordered tail when full");
        nov_sound_bind_store(NULL);
    }

    /* Intro music state: menu play, game stop, main resume, loop, mute. */
    {
        const short pcm[4] = {1000, -1000, 2000, -2000};
        short mixed[6];
        expect(nov_music_set_pcm_for_test(pcm, 2, 2, 44100) == 0,
               "synthetic music PCM installs without external data");
        nov_sound_set_volume(8);
        nov_music_set_enabled(1);
        nov_music_main_screen();
        expect(nov_music_is_open() && nov_music_is_playing(),
               "intro preference starts menu music");
        (void)nov_sound_mix_s16(mixed, 3);
        expect(mixed[0] == 1000 && mixed[1] == -1000 &&
               mixed[4] == 1000 && mixed[5] == -1000,
               "intro track mixes stereo and loops deterministically");
        nov_music_enter_game();
        expect(!nov_music_is_playing(), "entering gameplay stops intro music");
        nov_music_main_screen();
        expect(nov_music_is_playing(), "returning to main screen resumes it");
        nov_music_set_enabled(0);
        expect(!nov_music_is_playing(), "Intro Music preference stops it");
    }

#ifdef NOV_TEST_HAVE_MPG123
    /* Exercise all three production discovery/decode steps without relying on
     * an installed Nova tree or an external encoder at test time. */
    {
        char root[128], music_dir[160], music_path[192];
        FILE *mp3;
        int made_root, made_dir;
        (void)snprintf(root, sizeof(root), "/tmp/nov-test-music-%ld",
                       (long)getpid());
        (void)snprintf(music_dir, sizeof(music_dir), "%s/Nova Files", root);
        (void)snprintf(music_path, sizeof(music_path),
                       "%s/Nova Music.mp3", music_dir);
        made_root = mkdir(root, 0700) == 0;
        made_dir = made_root && mkdir(music_dir, 0700) == 0;
        mp3 = made_dir ? fopen(music_path, "wb") : NULL;
        expect(mp3 != NULL, "synthetic MP3 discovery fixture created");
        if (mp3 != NULL) {
            expect(fwrite(synthetic_mp3, 1, sizeof(synthetic_mp3), mp3) ==
                       sizeof(synthetic_mp3) && fclose(mp3) == 0,
                   "synthetic MP3 fixture written completely");
            expect(nov_music_open(root, 1) == 0 && nov_music_is_open() &&
                       nov_music_is_playing(),
                   "production path discovers and decodes Nova Music.mp3");
            (void)remove(music_path);
        }
        if (made_dir) (void)rmdir(music_dir);
        if (made_root) (void)rmdir(root);
    }
#endif

    nov_sound_shutdown();
    /* Comm voice ids (PE FUN_004311f0). */
    {
        int i;

        /* The base is pure arithmetic: 1000 + voice*100 + kind*10. */
        expect(nov_sound_voice_id(0, 0, 1, -1, rnd_zero) == 1000,
               "voice 0 kind 0 starts at snd 1000");
        expect(nov_sound_voice_id(3, 0, 1, -1, rnd_zero) == 1300,
               "each voice is 100 apart");
        expect(nov_sound_voice_id(3, 2, 1, -1, rnd_zero) == 1320,
               "each kind is 10 apart");
        expect(nov_sound_voice_id(-5, 0, 1, -1, rnd_zero) == 1000,
               "an out-of-range govt falls back to voice 0");
        expect(nov_sound_voice_id(0, 3, 1, -1, rnd_zero) == -1,
               "there is no fourth kind");
        expect(nov_sound_voice_id(0, 0, 0, -1, rnd_zero) == -1,
               "a voice with no lines plays nothing");

        /*
         * forced 0/1 keeps the parity, so a yes and a no always come
         * from the matching half of the pair.
         */
        expect(nov_sound_voice_id(0, 0, 2, 0, rnd_zero) == 1000,
               "forced 0 takes the even variant of a pair");
        expect(nov_sound_voice_id(0, 0, 2, 1, rnd_zero) == 1001,
               "forced 1 takes the odd one");
        {
            int odd_always = 1;

            for (i = 0; i < 4; i++) {
                int id = nov_sound_voice_id(0, 0, 6, 1, rnd_seq);

                if ((id - 1000) % 2 != 1) {
                    odd_always = 0;
                }
            }
            expect(odd_always, "forced 1 always lands on an odd variant");
        }

        /*
         * And the fallback: an odd count cannot be split into pairs, so
         * the PE ignores `forced` entirely and rolls free. A voice that
         * ships an odd number of lines quietly loses the ability to
         * answer either way.
         */
        expect(nov_sound_voice_id(0, 0, 3, 1, rnd_zero) == 1000,
               "an odd count ignores forced and rolls from zero");
    }

    if (fails == 0) {
        printf("nov_test_sound: ALL PASS\n");
        return 0;
    }
    return 1;
}
