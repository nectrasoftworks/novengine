#ifndef NOV_PREFS_H
#define NOV_PREFS_H

#include "nov_ditl.h"
#include "nov_store.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * PE preferences dialog (MainScreenAction param 4 → FUN_00488650,
 * DLOG/DITL 4003 "new prefs dialog"). Checkbox DITL items map to pref
 * globals DAT_005914xx; Sound Volume cycles STR# 136 entries 1..9
 * (DAT_005914e2 0..8); Brightness cycles STR# 139 entries (DAT_005914e4
 * 0..6). docs/re/main-menu.md.
 *
 * Engine stores checkbox VALUES with enabled semantics (PE inverts some
 * globals internally; we don't).
 */
typedef struct nov_prefs {
    /* left column */
    int ship_anims;     /* DITL 12 — PE DAT_005914da */
    int engine_glows;   /* DITL 13 — DAT_005914db */
    int running_lights; /* DITL 14 — DAT_005914dd */
    int weapon_fx;      /* DITL 15 — DAT_005914dc */
    int smoke_trails;   /* DITL 10 — DAT_005914d5==0 */
    int parallax;       /* DITL 18 — DAT_005914d7 */
    int check_updates;  /* DITL 22 — DAT_005914e1==0 */
    /* right column */
    int intro_music;    /* DITL 8  — DAT_005914d0 */
    int share_cpu;      /* DITL 2  — DAT_005914d6 */
    int windowed;       /* DITL 11 — DAT_005914d9 (Run in a window) */
    int qt_movies;      /* DITL 9  — DAT_005914d3==0 */
    int ambient_snd;    /* DITL 20 — DAT_005914de */
    int hyper_fx;       /* DITL 21 — DAT_005914e0==0 */
    /* sliders */
    int volume;         /* 0..8 — STR# 136 idx+1 (DAT_005914e2) */
    int brightness;     /* 0..6 — STR# 139 idx+1 (DAT_005914e4) */
    /*
     * Engine extension: enable Captain Hector, PE's shareware enforcer
     * (FUN_0046ac50; përs slot 0x3ff). PE spawns him only for
     * unregistered copies; the engine has no such state, so he is off
     * unless this flag (or NOV_HECTOR in the env) turns him on.
     */
    int hector;
} nov_prefs;

enum { NOV_PREFS_VOLUME_MAX = 8, NOV_PREFS_BRIGHT_MAX = 6 };

/* PE-ish defaults: everything on, volume Normal (4), full brightness. */
void nov_prefs_init(nov_prefs *p);

/* Simple key=value file under <root>/Pilots/prefs.txt. */
void nov_prefs_path(char *out, size_t out_sz, const char *game_root);
int nov_prefs_load(nov_prefs *p, const char *game_root);
int nov_prefs_save(const nov_prefs *p, const char *game_root);

/*
 * Checkbox rows for the dialog, derived from DITL 4003 (item index, label
 * from resource, pointer offset into nov_prefs). Rows are returned in DITL
 * order so the layout can reuse the resource rects.
 */
typedef struct nov_prefs_row {
    int         ditl_item;   /* 1-based DITL index */
    const char *fallback;    /* label if DITL missing */
    size_t      field_off;   /* offsetof into nov_prefs */
} nov_prefs_row;

/* Returns the static row table; *out_n = row count. */
const nov_prefs_row *nov_prefs_rows(int *out_n);

/* Volume label (STR# 136 idx volume+1) into out; falls back to "Level N". */
void nov_prefs_volume_label(const nov_store *store,
                            int volume,
                            char *out,
                            size_t out_sz);
void nov_prefs_bright_label(const nov_store *store,
                            int brightness,
                            char *out,
                            size_t out_sz);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PREFS_H */
