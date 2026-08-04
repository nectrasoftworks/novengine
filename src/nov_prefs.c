#include "nov_prefs.h"

#include "nov_strl.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/*
 * Factory settings. The values are the CE defaults recovered from the
 * prefs dialog in docs/re/main-menu.md; check_updates is forced off
 * because this engine never phones home.
 *
 * TODO(RE): the PE seeds its thirteen prefs globals (DAT_005914d0 …
 * DAT_005914e4) individually somewhere in startup, and that site is not
 * located. Xrefs to DAT_005914e2 that write rather than read would
 * settle it.
 *
 * PE: FUN_004b4400 — subset, for the key bindings only (FUN_004c7400 is
 * the loader that fills the same globals from the prefs file); the toggles and
 * the two levels have no located initialiser.
 */
void nov_prefs_init(nov_prefs *p)
{
    if (p == NULL) {
        return;
    }
    memset(p, 0, sizeof(*p));
    p->ship_anims = 1;
    p->engine_glows = 1;
    p->running_lights = 1;
    p->weapon_fx = 1;
    p->smoke_trails = 1;
    p->parallax = 1;
    p->check_updates = 0; /* engine never phones home */
    p->intro_music = 1;
    p->share_cpu = 1;
    p->windowed = 1; /* engine runs windowed by default */
    p->qt_movies = 1;
    p->ambient_snd = 1;
    p->hyper_fx = 1;
    /*
     * The factory values are in the binary after all — FUN_004b4320,
     * 224 bytes before the key-binding initialiser, sets every one of
     * these. Volume is `DAT_005914e2 = 5` and brightness
     * `DAT_005914e4 = 3`, not the 4 and the maximum guessed here. A
     * fresh install was quieter and brighter than the original's.
     */
    p->volume = 5;
    p->brightness = 3;
    nov_keys_defaults(&p->keys);
}

/*
 * PE: none — settings ride in a 0x8c-byte blob written by FUN_004c7820
 * and read back by **FUN_004c7400**, which opens a FILE (FUN_004f25f0)
 * and checks a version word of 0x69. It is not a resource, and
 * FUN_004cd3b0 — cited here and below until this pass — is the chär
 * intro-picture reader, a different thing entirely. This engine writes
 * text under Pilots/ so a setting can be edited by hand.
 */
void nov_prefs_path(char *out, size_t out_sz, const char *game_root)
{
    if (out == NULL || out_sz == 0) {
        return;
    }
    snprintf(out, out_sz, "%s/Pilots/prefs.txt",
             game_root != NULL ? game_root : ".");
}

static const nov_prefs_row k_rows[] = {
    {12, "Ship Animations", offsetof(nov_prefs, ship_anims)},
    {13, "Engine Glows", offsetof(nov_prefs, engine_glows)},
    {14, "Running Lights", offsetof(nov_prefs, running_lights)},
    {15, "Weapon Effects", offsetof(nov_prefs, weapon_fx)},
    {10, "Smoke Trails", offsetof(nov_prefs, smoke_trails)},
    {18, "Parallax Starfield", offsetof(nov_prefs, parallax)},
    {22, "Check For Updates", offsetof(nov_prefs, check_updates)},
    {8, "Intro Music", offsetof(nov_prefs, intro_music)},
    {2, "Share Processor Time", offsetof(nov_prefs, share_cpu)},
    {11, "Run in a window", offsetof(nov_prefs, windowed)},
    {9, "QuickTime Movies", offsetof(nov_prefs, qt_movies)},
    {20, "Ambient Sounds", offsetof(nov_prefs, ambient_snd)},
    {21, "Hyperspace Effects", offsetof(nov_prefs, hyper_fx)},
};

/*
 * The thirteen checkbox rows, in DITL order, each carrying its DITL item
 * number so the dialog can lay them out from the real resource.
 *
 * PE: FUN_00488650 — subset, the PE's prefs dialog over DLOG/DITL 4003.
 * The ids and the order are that DITL's; the PE reads its labels and
 * rects from the resource and drives 26 items, of which these are the
 * checkboxes.
 */
const nov_prefs_row *nov_prefs_rows(int *out_n)
{
    if (out_n != NULL) {
        *out_n = (int)(sizeof(k_rows) / sizeof(k_rows[0]));
    }
    return k_rows;
}

static const struct {
    const char *key;
    size_t      off;
} k_kv[] = {
    {"ship_anims", offsetof(nov_prefs, ship_anims)},
    {"engine_glows", offsetof(nov_prefs, engine_glows)},
    {"running_lights", offsetof(nov_prefs, running_lights)},
    {"weapon_fx", offsetof(nov_prefs, weapon_fx)},
    {"smoke_trails", offsetof(nov_prefs, smoke_trails)},
    {"parallax", offsetof(nov_prefs, parallax)},
    {"check_updates", offsetof(nov_prefs, check_updates)},
    {"intro_music", offsetof(nov_prefs, intro_music)},
    {"share_cpu", offsetof(nov_prefs, share_cpu)},
    {"windowed", offsetof(nov_prefs, windowed)},
    {"qt_movies", offsetof(nov_prefs, qt_movies)},
    {"ambient_snd", offsetof(nov_prefs, ambient_snd)},
    {"hyper_fx", offsetof(nov_prefs, hyper_fx)},
    {"volume", offsetof(nov_prefs, volume)},
    {"brightness", offsetof(nov_prefs, brightness)},
    {"hector", offsetof(nov_prefs, hector)},
};

/*
 * Read prefs.txt over the defaults, so a file missing a key keeps the
 * factory value and an unknown key is ignored.
 *
 * PE: FUN_004c7400 [PrefsFileRead] — close, same settings, read from a
 * key=value text file instead of the PE's prefs resource.
 */
int nov_prefs_load(nov_prefs *p, const char *game_root)
{
    char path[512];
    char line[128];
    FILE *f;
    size_t i;

    if (p == NULL) {
        return NOV_ERR_ARG;
    }
    nov_prefs_init(p);
    nov_prefs_path(path, sizeof(path), game_root);
    f = fopen(path, "rb");
    if (f == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    while (fgets(line, (int)sizeof(line), f) != NULL) {
        char key[64];
        int val;
        if (sscanf(line, "%63[a-z_]=%d", key, &val) != 2) {
            continue;
        }
        for (i = 0; i < sizeof(k_kv) / sizeof(k_kv[0]); i++) {
            if (strcmp(key, k_kv[i].key) == 0) {
                *(int *)((char *)p + k_kv[i].off) = val;
                break;
            }
        }
        /* Key bindings are written one row per action: key_<name>=<code>. */
        if (strncmp(key, "key_", 4) == 0) {
            int a;

            for (a = 0; a < NOV_KEY_COUNT; a++) {
                if (strcmp(key + 4, nov_keys_action_name((nov_key_action)a)) ==
                    0) {
                    p->keys.key[a] = val;
                    break;
                }
            }
        }
    }
    fclose(f);
    if (p->volume < 0) {
        p->volume = 0;
    }
    if (p->volume > NOV_PREFS_VOLUME_MAX) {
        p->volume = NOV_PREFS_VOLUME_MAX;
    }
    if (p->brightness < 0) {
        p->brightness = 0;
    }
    if (p->brightness > NOV_PREFS_BRIGHT_MAX) {
        p->brightness = NOV_PREFS_BRIGHT_MAX;
    }
    return NOV_OK;
}

/*
 * PE: FUN_004c7820 — close, same settings and the key bindings in one
 * write; the PE serialises them into a 0x8c-byte blob (bindings at
 * +0x08 … +0x4e — 36 shorts, not the 34 this note used to give; the
 * write loop at 004c7686 steps EDX by 6 while `CMP DX,0x23` holds, six
 * shorts per pass), this writes them as text. Two toggles, one level and
 * thirteen binding slots the original round-trips have no representation
 * here at all.
 */
int nov_prefs_save(const nov_prefs *p, const char *game_root)
{
    char path[512];
    FILE *f;
    size_t i;

    if (p == NULL) {
        return NOV_ERR_ARG;
    }
    nov_prefs_path(path, sizeof(path), game_root);
    f = fopen(path, "wb");
    if (f == NULL) {
        return NOV_ERR_IO;
    }
    for (i = 0; i < sizeof(k_kv) / sizeof(k_kv[0]); i++) {
        fprintf(f, "%s=%d\n", k_kv[i].key,
                *(const int *)((const char *)p + k_kv[i].off));
    }
    {
        int a;

        for (a = 0; a < NOV_KEY_COUNT; a++) {
            fprintf(f, "key_%s=%d\n",
                    nov_keys_action_name((nov_key_action)a), p->keys.key[a]);
        }
    }
    fclose(f);
    return NOV_OK;
}

/*
 * PE: FUN_00488650 — subset, the PE's prefs dialog draws the level name
 * from STR# 136 beside DITL 4003 item 5 (buttons 6/7); this only formats
 * it, and falls back to "Level N" when the resource is absent.
 */
void nov_prefs_volume_label(const nov_store *store,
                            int volume,
                            char *out,
                            size_t out_sz)
{
    if (out == NULL || out_sz == 0) {
        return;
    }
    if (store == NULL ||
        nov_strl_get_one(store, 136, volume + 1, out, out_sz) != NOV_OK ||
        out[0] == '\0') {
        snprintf(out, out_sz, "Level %d", volume);
    }
}

/*
 * PE: FUN_00488650 — subset, as nov_prefs_volume_label but STR# 139 and
 * DITL 4003 item 24 (buttons 25/26).
 */
void nov_prefs_bright_label(const nov_store *store,
                            int brightness,
                            char *out,
                            size_t out_sz)
{
    if (out == NULL || out_sz == 0) {
        return;
    }
    if (store == NULL ||
        nov_strl_get_one(store, 139, brightness + 1, out, out_sz) != NOV_OK ||
        out[0] == '\0') {
        snprintf(out, out_sz, "Level %d", brightness);
    }
}
