#include "nov_char.h"
#include "nov_cron.h"
#include "nov_flet.h"
#include "nov_asteroid.h"
#include "nov_combat.h"
#include "nov_desc.h"
#include "nov_display.h"
#include "nov_desc_expand.h"
#include "nov_ditl.h"
#include "nov_escort.h"
#include "nov_font.h"
#include "nov_govt.h"
#include "nov_hail.h"
#include "nov_interf.h"
#include "nov_ion.h"
#include "nov_jam.h"
#include "nov_keys.h"
#include "nov_hyper.h"
#include "nov_legal.h"
#include "nov_map.h"
#include "nov_menu.h"
#include "nov_dialog.h"
#include "nov_plt.h"
#include "nov_prefs.h"
#include "nov_rank.h"
#include "nov_save.h"
#include "nov_sound.h"
#include "nov_galaxy.h"
#include "nov_intf.h"
#include "nov_misn.h"
#include "nov_nebu.h"
#include "nov_path.h"
#include "nov_phys.h"
#include "nov_pers.h"
#include "nov_pict.h"
#include "nov_pilotlog.h"
#include "nov_profile.h"
#include "nov_validate.h"
#include "nov_port.h"
#include "nov_rle.h"
#include "nov_rmap.h"
#include "nov_shan.h"
#include "nov_ship.h"
#include "nov_starfield.h"
#include "nov_spob.h"
#include "nov_store.h"
#include "nov_strl.h"
#include "nov_trade.h"
#include "nov_traffic.h"
#include "nov_world.h"

#include <SDL.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <dirent.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

enum {
    MODE_SPACE = 0,
    MODE_LANDED = 1,
    /*
     * Legacy value. The PE has no separate hyperspace screen — the map is
     * the destination picker — so nothing enters this mode any more. The
     * branches still guarded on it are unreachable; kept for now so the
     * enum values do not shift under the save format.
     */
    MODE_HYPER = 2,
    MODE_MAP = 3,
    MODE_MENU = 4 /* PE main screen: New / Open / Quit (FUN_00486ed0) */
};

/* PE default save slot path — shipped helper. */
/*
 * PE dialog builders (stand-ins for Mac DLOG/DITL; docs/re/main-menu.md).
 * Layout is in dialog-local coordinates; the draw path centers them.
 */

/*
 * Is the key bound to `a` held down? The binding table stores keycodes;
 * SDL's held-key state is indexed by scancode, so this converts.
 */
static int held(const Uint8 *state, const nov_keymap *km, nov_key_action a)
{
    int code;
    SDL_Scancode sc;

    if (state == NULL || km == NULL) {
        return 0;
    }
    code = km->key[a];
    if (code == 0) {
        return 0; /* deliberately unbound */
    }
    sc = SDL_GetScancodeFromKey((SDL_Keycode)code);
    return (sc != SDL_SCANCODE_UNKNOWN && state[sc]) ? 1 : 0;
}

/*
 * Key Settings (PE DITL 4002 "new key prefs"): three columns of key
 * slots plus OK, Cancel and Set Default. Clicking a row arms it and the
 * next key pressed takes the binding; `armed` is the row waiting, or -1.
 *
 * The PE's own slot order is not reproducible from the material to hand
 * — CE's STR# 129 supplies 39 default keys but the labels naming what
 * each slot does are in neither the Bible, CE's resources nor the
 * executable — so the rows below are this engine's actions in
 * nov_keys.h order. The dialog geometry still comes from DITL 4002.
 */
static void build_keys_dialog(nov_dialog *d,
                              const nov_keymap *keys,
                              const nov_ditl *ditl,
                              int ditl_ok,
                              int armed)
{
    int i;
    int col_x[3] = {102, 301, 500};
    int col_y = 19;
    int row_h = 24;
    int slot_w = 81;
    int slot_h = 22;

    /* DITL 4002's background item is 594x350; match it. */
    nov_dialog_init(d, "Key Settings", 594, 350);
    for (i = 0; i < NOV_KEY_COUNT; i++) {
        int col = i / 12;
        int row = i % 12;
        int x;
        int y;
        char label[96];
        char keyname[32];

        if (col > 2) {
            col = 2;
        }
        x = col_x[col];
        y = col_y + row * row_h;
        /* DITL 4002 items 5..32 are the slots, in the same column order. */
        if (ditl_ok && ditl->count >= 5 + i) {
            const nov_ditl_item *it = &ditl->items[4 + i];

            x = it->left;
            y = it->top;
            slot_w = it->right - it->left;
            slot_h = it->bottom - it->top;
        }
        nov_keys_key_name(keys->key[i], keyname, sizeof(keyname));
        snprintf(label, sizeof(label), "%s: %s",
                 nov_keys_action_name((nov_key_action)i),
                 (armed == i) ? "press a key…" : keyname);
        (void)nov_dialog_add_button(d, x, y, slot_w, slot_h, label,
                                    NOV_DLG_ACT_NONE);
    }
    /* Items 1-3: OK, Cancel, Set Default. */
    (void)nov_dialog_add_button(d, 507, 323, 70, 20, "OK", NOV_DLG_ACT_OK);
    (void)nov_dialog_add_button(d, 425, 323, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
    (void)nov_dialog_add_button(d, 77, 323, 122, 20, "Set Default",
                                NOV_DLG_ACT_KEYS);
}

/* Prefs from DITL 4003 rects when the resource is present, else a grid. */
static void build_prefs_dialog(nov_dialog *d,
                               nov_prefs *p,
                               const nov_ditl *ditl,
                               int ditl_ok,
                               const nov_store *store)
{
    int n = 0;
    const nov_prefs_row *rows = nov_prefs_rows(&n);
    char vol[96];
    char bright[96];
    int i;
    int col = 0;
    int row = 0;

    nov_dialog_init(d, "Preferences", 352, 300);
    for (i = 0; i < n; i++) {
        int *field = (int *)((char *)p + rows[i].field_off);
        const char *label = rows[i].fallback;
        int x;
        int y;
        int w = 160;
        int h = 16;
        int idx = rows[i].ditl_item - 1;
        if (ditl_ok && idx >= 0 && idx < ditl->count) {
            const nov_ditl_item *it = &ditl->items[idx];
            if (it->title[0] != '\0') {
                label = it->title;
            }
            x = it->left;
            y = it->top;
            w = it->right - it->left;
            h = it->bottom - it->top;
            if (w < 40) {
                w = 160;
            }
            if (h < 10) {
                h = 16;
            }
        } else {
            x = 12 + col * 172;
            y = 30 + row * 22;
            if (++row >= 7) {
                row = 0;
                col++;
            }
        }
        (void)nov_dialog_add_check(d, x, y, w, h, label, field);
    }
    /*
     * Sliders keep the PE geometry: "Sound Volume:" label item 4, value
     * item 5, arrows 6/7; "Brightness:" label 23, value 24, arrows 25/26.
     * The stepper widget replaces the arrow pair (same x, wider).
     */
    nov_prefs_volume_label(store, p->volume, vol, sizeof(vol));
    nov_prefs_bright_label(store, p->brightness, bright, sizeof(bright));
    {
        struct {
            int lbl_item;
            int val_item;
            int arrow_item;
            const char *lbl_fallback;
            const char *value;
            int *field;
            int max;
            int fx;
            int fy;
        } sl[2];
        int s;

        sl[0].lbl_item = 4;
        sl[0].val_item = 5;
        sl[0].arrow_item = 7;
        sl[0].lbl_fallback = "Sound Volume:";
        sl[0].value = vol;
        sl[0].field = &p->volume;
        sl[0].max = NOV_PREFS_VOLUME_MAX;
        sl[0].fx = 185;
        sl[0].fy = 186;
        sl[1].lbl_item = 23;
        sl[1].val_item = 24;
        sl[1].arrow_item = 26;
        sl[1].lbl_fallback = "Brightness:";
        sl[1].value = bright;
        sl[1].field = &p->brightness;
        sl[1].max = NOV_PREFS_BRIGHT_MAX;
        sl[1].fx = 12;
        sl[1].fy = 186;

        for (s = 0; s < 2; s++) {
            char line[128];
            int lx = sl[s].fx;
            int ly = sl[s].fy;
            int ax = sl[s].fx;
            int ay = sl[s].fy + 18;
            const char *lbl = sl[s].lbl_fallback;
            int li = sl[s].lbl_item - 1;
            int ai = sl[s].arrow_item - 1;
            if (ditl_ok && li >= 0 && li < ditl->count) {
                if (ditl->items[li].title[0] != '\0') {
                    lbl = ditl->items[li].title;
                }
                lx = ditl->items[li].left;
                ly = ditl->items[li].top;
            }
            if (ditl_ok && ai >= 0 && ai < ditl->count) {
                ax = ditl->items[ai].left;
                ay = ditl->items[ai].top;
            }
            snprintf(line, sizeof(line), "%s %s", lbl, sl[s].value);
            (void)nov_dialog_add_label(d, lx, ly, line);
            (void)nov_dialog_add_stepper(d, ax, ay, 44, 18, lbl, sl[s].field,
                                         0, sl[s].max);
        }
    }
    /* DITL 4003 item 16 "Key Settings" opens the key dialog (DITL 4002). */
    {
        int x = 49;
        int y = 263;
        int w = 135;
        int h = 20;
        if (ditl_ok && ditl->count >= 16) {
            const nov_ditl_item *it = &ditl->items[15];
            x = it->left;
            y = it->top;
            w = it->right - it->left;
            h = it->bottom - it->top;
        }
        (void)nov_dialog_add_button(d, x, y, w, h, "Key Settings",
                                    NOV_DLG_ACT_KEYS);
    }
    /* OK is DITL item 1; PE has no Cancel here, but we keep one. */
    {
        int x = 225;
        int y = 263;
        int w = 70;
        int h = 20;
        if (ditl_ok && ditl->count >= 1) {
            const nov_ditl_item *it = &ditl->items[0];
            x = it->left;
            y = it->top;
            w = it->right - it->left;
            h = it->bottom - it->top;
        }
        (void)nov_dialog_add_button(d, x, y, w, h, "OK", NOV_DLG_ACT_OK);
        (void)nov_dialog_add_button(d, x - w - 10, y, w, h, "Cancel",
                                    NOV_DLG_ACT_CANCEL);
    }
    if (ditl_ok) {
        /* Fit the panel to the PE item extent (plus title bar + margin). */
        d->w = 352;
        d->h = 300;
    }
}

/*
 * System Finder, PE DLOG/DITL 3005: a prompt, an edit field and Find /
 * Cancel. Item 4's text is the resource's own wording.
 */
/*
 * Prefix match over known system names, case-insensitive, as the Finder
 * does. On a hit the system is selected and the map centres on it.
 */
static void map_find_apply(nov_map_state *m,
                           const nov_galaxy *gal,
                           const char *text,
                           const nov_i16 *links)
{
    size_t n;
    int i;

    if (m == NULL || gal == NULL || text == NULL) {
        return;
    }
    n = strlen(text);
    if (n == 0) {
        return;
    }
    for (i = 0; i < gal->count; i++) {
        if (!gal->sys[i].visited) {
            continue; /* you cannot find what you have not heard of */
        }
        if (nov_map_name_matches(gal->sys[i].name, text)) {
            nov_map_select(m, gal->sys[i].id, links);
            m->pan_x = gal->sys[i].gx;
            m->pan_y = gal->sys[i].gy;
            printf("Found %s.\n", gal->sys[i].name);
            return;
        }
    }
    printf("No known system starts with \"%s\".\n", text);
}

static void build_map_find_dialog(nov_dialog *d, char *text, size_t text_sz)
{
    nov_dialog_init(d, "Find System", 320, 120);
    (void)nov_dialog_add_label(d, 16, 16,
                               "Enter the name of a system to find:");
    (void)nov_dialog_add_edit(d, 24, 44, 264, 18, "System", text, text_sz);
    (void)nov_dialog_add_button(d, 60, 80, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
    (void)nov_dialog_add_button(d, 150, 80, 70, 20, "Find", NOV_DLG_ACT_OK);
}

static void build_new_pilot_dialog(nov_dialog *d,
                                   char *name,
                                   size_t name_sz,
                                   char *ship,
                                   size_t ship_sz,
                                   char *file,
                                   size_t file_sz,
                                   int *gender,
                                   int *strict)
{
    nov_dialog_init(d, "New Pilot", 340, 246);
    (void)nov_dialog_add_label(d, 16, 34, "Pilot name:");
    (void)nov_dialog_add_edit(d, 120, 30, 200, 18, "Pilot name:", name,
                              name_sz);
    (void)nov_dialog_add_label(d, 16, 64, "Ship name:");
    (void)nov_dialog_add_edit(d, 120, 60, 200, 18, "Ship name:", ship,
                              ship_sz);
    (void)nov_dialog_add_label(d, 16, 94, "Gender:");
    (void)nov_dialog_add_radio(d, 120, 90, 80, 16, "Male", gender, 0, 1);
    (void)nov_dialog_add_radio(d, 210, 90, 90, 16, "Female", gender, 0, 0);
    /* PE DAT_00596d2f: strict play disables the player speed/accel bonus. */
    (void)nov_dialog_add_check(d, 120, 118, 200, 16, "Strict play", strict);
    /* PE FUN_00497900 pilot-file name entry (default STR# 128 idx 7–9). */
    (void)nov_dialog_add_label(d, 16, 148, "Pilot file:");
    (void)nov_dialog_add_edit(d, 120, 144, 200, 18, "Pilot file:", file,
                              file_sz);
    (void)nov_dialog_add_button(d, 250, 210, 70, 20, "OK", NOV_DLG_ACT_OK);
    (void)nov_dialog_add_button(d, 170, 210, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
}

/* PE GetOpenFileNameA (004c9e90) → list of .npil files under Pilots/. */
static int scan_pilot_files(const char *root,
                            char names[][64],
                            int max_names)
{
    char dirpath[512];
    DIR *dir;
    struct dirent *ent;
    int n = 0;

    snprintf(dirpath, sizeof(dirpath), "%s/Pilots",
             root != NULL ? root : ".");
    dir = opendir(dirpath);
    if (dir == NULL) {
        return 0;
    }
    while ((ent = readdir(dir)) != NULL && n < max_names) {
        const char *dot = strrchr(ent->d_name, '.');
        /* Engine saves plus CE .plt pilots (docs/re/pilot-file-ce.md). */
        if (dot == NULL ||
            (strcmp(dot, ".npil") != 0 && strcmp(dot, ".plt") != 0)) {
            continue;
        }
        snprintf(names[n], 64, "%.63s", ent->d_name);
        n++;
    }
    closedir(dir);
    return n;
}

static void build_open_pilot_dialog(nov_dialog *d, int *sel, int row_count)
{
    nov_dialog_init(d, "Open Pilot", 340, 240);
    (void)nov_dialog_add_label(d, 16, 28, "Select a pilot file:");
    (void)nov_dialog_add_list(d, 16, 46, 308, 122, sel, row_count);
    (void)nov_dialog_add_button(d, 250, 202, 70, 20, "Open", NOV_DLG_ACT_OK);
    (void)nov_dialog_add_button(d, 170, 202, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
}

static void build_about_dialog(nov_dialog *d)
{
    /* Font is ASCII-only: no em-dashes here. */
    nov_dialog_init(d, "About novengine", 360, 200);
    (void)nov_dialog_add_label(d, 16, 34, "novengine - clean-room EV Nova");
    (void)nov_dialog_add_label(d, 16, 54, "Reimplemented in C99 + SDL2 from");
    (void)nov_dialog_add_label(d, 16, 70, "PE reverse engineering (docs/re).");
    (void)nov_dialog_add_label(d, 16, 96, "Game data (c) Ambrosia Software.");
    (void)nov_dialog_add_label(d, 16, 112, "Bring your own EV Nova install.");
    (void)nov_dialog_add_button(d, 270, 164, 70, 20, "OK", NOV_DLG_ACT_OK);
}

/* ALRT stand-in: message + Yes/No (PE STR# 140 idx 8 new-pilot, 10 quit). */
static void build_confirm_dialog(nov_dialog *d, const char *msg)
{
    nov_dialog_init(d, "Confirm", 380, 160);
    (void)nov_dialog_add_label(d, 16, 38, msg);
    (void)nov_dialog_add_button(d, 290, 122, 70, 20, "Yes", NOV_DLG_ACT_OK);
    (void)nov_dialog_add_button(d, 210, 122, 70, 20, "No", NOV_DLG_ACT_CANCEL);
}

/* Dialog origin: centered in the view (PE centers DLOGs on the screen). */
static void dialog_origin(const nov_dialog *d, int win_w, int win_h, int *ox,
                          int *oy)
{
    if (ox != NULL) {
        *ox = (win_w - d->w) / 2;
    }
    if (oy != NULL) {
        *oy = (win_h - d->h) / 2;
    }
}

enum { DLG_LIST_ROW_H = 15 };

static void draw_dialog(SDL_Renderer *ren,
                        const nov_dialog *d,
                        int win_w,
                        int win_h,
                        int hover,
                        const char rows[][64],
                        int row_count)
{
    SDL_Rect box;
    int ox;
    int oy;
    int i;

    dialog_origin(d, win_w, win_h, &ox, &oy);
    /* Dim the main screen behind the modal. */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 150);
    box.x = 0;
    box.y = 0;
    box.w = win_w;
    box.h = win_h;
    SDL_RenderFillRect(ren, &box);

    box.x = ox;
    box.y = oy;
    box.w = d->w;
    box.h = d->h;
    SDL_SetRenderDrawColor(ren, 22, 26, 44, 245);
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, 150, 170, 210, 255);
    SDL_RenderDrawRect(ren, &box);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    /* Title bar */
    SDL_SetRenderDrawColor(ren, 40, 48, 76, 255);
    box.x = ox + 1;
    box.y = oy + 1;
    box.w = d->w - 2;
    box.h = 18;
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
    nov_font_draw(ren, ox + 8, oy + 5, d->title, 1);

    for (i = 0; i < d->count; i++) {
        const nov_dlg_item *it = &d->items[i];
        int x = ox + it->x;
        int y = oy + it->y;
        int on = (it->value != NULL) ? *it->value : 0;
        SDL_Rect r;
        r.x = x;
        r.y = y;
        r.w = it->w;
        r.h = it->h;

        switch (it->kind) {
        case NOV_DLG_ITEM_LABEL:
            SDL_SetRenderDrawColor(ren, 200, 210, 235, 255);
            nov_font_draw(ren, x, y, it->label, 1);
            break;
        case NOV_DLG_ITEM_BUTTON:
            SDL_SetRenderDrawColor(ren, i == hover ? 70 : 46,
                                   i == hover ? 84 : 54,
                                   i == hover ? 128 : 86, 255);
            SDL_RenderFillRect(ren, &r);
            SDL_SetRenderDrawColor(ren, 190, 205, 240, 255);
            SDL_RenderDrawRect(ren, &r);
            nov_font_draw(ren, x + 10, y + (it->h - 8) / 2, it->label, 1);
            break;
        case NOV_DLG_ITEM_CHECK: {
            SDL_Rect bx;
            bx.x = x;
            bx.y = y + (it->h - 11) / 2;
            bx.w = 11;
            bx.h = 11;
            SDL_SetRenderDrawColor(ren, 12, 14, 26, 255);
            SDL_RenderFillRect(ren, &bx);
            SDL_SetRenderDrawColor(ren, i == hover ? 220 : 170,
                                   i == hover ? 235 : 190, 255, 255);
            SDL_RenderDrawRect(ren, &bx);
            if (on) {
                SDL_RenderDrawLine(ren, bx.x + 2, bx.y + 2, bx.x + 8,
                                   bx.y + 8);
                SDL_RenderDrawLine(ren, bx.x + 8, bx.y + 2, bx.x + 2,
                                   bx.y + 8);
            }
            SDL_SetRenderDrawColor(ren, 205, 215, 240, 255);
            nov_font_draw(ren, x + 17, y + (it->h - 8) / 2, it->label, 1);
            break;
        }
        case NOV_DLG_ITEM_RADIO: {
            SDL_Rect bx;
            bx.x = x;
            bx.y = y + (it->h - 11) / 2;
            bx.w = 11;
            bx.h = 11;
            SDL_SetRenderDrawColor(ren, 12, 14, 26, 255);
            SDL_RenderFillRect(ren, &bx);
            SDL_SetRenderDrawColor(ren, i == hover ? 220 : 170,
                                   i == hover ? 235 : 190, 255, 255);
            SDL_RenderDrawRect(ren, &bx);
            if (on == it->max) {
                SDL_Rect dot;
                dot.x = bx.x + 3;
                dot.y = bx.y + 3;
                dot.w = 5;
                dot.h = 5;
                SDL_RenderFillRect(ren, &dot);
            }
            SDL_SetRenderDrawColor(ren, 205, 215, 240, 255);
            nov_font_draw(ren, x + 17, y + (it->h - 8) / 2, it->label, 1);
            break;
        }
        case NOV_DLG_ITEM_EDIT: {
            int focused = (d->focus == i);
            SDL_SetRenderDrawColor(ren, 8, 10, 20, 255);
            SDL_RenderFillRect(ren, &r);
            SDL_SetRenderDrawColor(ren, focused ? 230 : 140,
                                   focused ? 240 : 160, 255, 255);
            SDL_RenderDrawRect(ren, &r);
            SDL_SetRenderDrawColor(ren, 235, 240, 255, 255);
            if (it->text != NULL) {
                nov_font_draw(ren, x + 5, y + (it->h - 8) / 2, it->text, 1);
                if (focused) {
                    int cw = 6 * (int)strlen(it->text);
                    SDL_RenderDrawLine(ren, x + 6 + cw, y + 3, x + 6 + cw,
                                       y + it->h - 4);
                }
            }
            break;
        }
        case NOV_DLG_ITEM_STEPPER: {
            char buf[32];
            SDL_Rect lb;
            SDL_Rect rb;
            lb.x = x;
            lb.y = y;
            lb.w = it->w / 2;
            lb.h = it->h;
            rb.x = x + it->w / 2;
            rb.y = y;
            rb.w = it->w - it->w / 2;
            rb.h = it->h;
            SDL_SetRenderDrawColor(ren, 46, 54, 86, 255);
            SDL_RenderFillRect(ren, &lb);
            SDL_RenderFillRect(ren, &rb);
            SDL_SetRenderDrawColor(ren, 190, 205, 240, 255);
            SDL_RenderDrawRect(ren, &lb);
            SDL_RenderDrawRect(ren, &rb);
            nov_font_draw(ren, lb.x + lb.w / 2 - 3, y + (it->h - 8) / 2, "-",
                          1);
            nov_font_draw(ren, rb.x + rb.w / 2 - 3, y + (it->h - 8) / 2, "+",
                          1);
            snprintf(buf, sizeof(buf), "%d", on);
            nov_font_draw(ren, x + it->w + 8, y + (it->h - 8) / 2, buf, 1);
            break;
        }
        case NOV_DLG_ITEM_LIST: {
            int visible = it->h / DLG_LIST_ROW_H;
            int ri;
            SDL_SetRenderDrawColor(ren, 8, 10, 20, 255);
            SDL_RenderFillRect(ren, &r);
            SDL_SetRenderDrawColor(ren, 150, 170, 210, 255);
            SDL_RenderDrawRect(ren, &r);
            for (ri = 0; ri < visible; ri++) {
                int rowi = d->list_top + ri;
                if (rowi >= row_count) {
                    break;
                }
                if (rowi == on) {
                    SDL_Rect sel;
                    sel.x = x + 1;
                    sel.y = y + 1 + ri * DLG_LIST_ROW_H;
                    sel.w = it->w - 2;
                    sel.h = DLG_LIST_ROW_H;
                    SDL_SetRenderDrawColor(ren, 60, 76, 120, 255);
                    SDL_RenderFillRect(ren, &sel);
                }
                SDL_SetRenderDrawColor(ren, 225, 232, 250, 255);
                nov_font_draw(ren, x + 6, y + 5 + ri * DLG_LIST_ROW_H,
                              rows != NULL ? rows[rowi] : "", 1);
            }
            if (row_count == 0) {
                SDL_SetRenderDrawColor(ren, 180, 190, 210, 255);
                nov_font_draw(ren, x + 6, y + 6, "(no pilot files)", 1);
            }
            break;
        }
        default:
            break;
        }
    }
}

/*
 * Live pref mirrors: the draw/sim paths read these instead of threading
 * nov_prefs everywhere (PE keeps its prefs in DAT_005914xx globals).
 */
static int g_prefs_glows = 1;
static float g_prefs_bright = 1.0f;

/*
 * Preference toggles that gate optional effects. The dialog stores all of
 * them; these are the ones the engine acts on, mirrored here so the draw
 * paths can read them without threading prefs through every call.
 */
static int g_prefs_running_lights = 1;
static int g_prefs_weapon_fx = 1;
static int g_prefs_ambient_snd = 1;

/* Debug: NOV_SHOT="ms:file.bmp" dumps the framebuffer at ms, then quits. */
static void debug_shot(SDL_Renderer *ren, int win_w, int win_h, int *running)
{
    const char *shot = getenv("NOV_SHOT");
    const char *path;
    SDL_Surface *sf;
    if (shot == NULL) {
        return;
    }
    path = strchr(shot, ':');
    if (path == NULL || SDL_GetTicks() < (Uint32)atoi(shot)) {
        return;
    }
    sf = SDL_CreateRGBSurfaceWithFormat(0, win_w, win_h, 32,
                                        SDL_PIXELFORMAT_ARGB8888);
    if (sf != NULL) {
        if (SDL_RenderReadPixels(ren, NULL, sf->format->format, sf->pixels,
                                 sf->pitch) == 0) {
            SDL_SaveBMP(sf, path + 1);
            printf("  NOV_SHOT saved %s\n", path + 1);
        }
        SDL_FreeSurface(sf);
    }
    *running = 0;
}

/*
 * Finish a frame: prefs "Brightness" dim (PE gamma ramp), optional debug
 * capture, then present. Every draw path ends here so the setting is global.
 */
static void present_frame(SDL_Renderer *ren, int win_w, int win_h,
                          int *running)
{
    if (g_prefs_bright < 0.999f) {
        SDL_Rect all;
        all.x = 0;
        all.y = 0;
        all.w = win_w;
        all.h = win_h;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0,
                               (Uint8)((1.0f - g_prefs_bright) * 255.0f));
        SDL_RenderFillRect(ren, &all);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
    }
    debug_shot(ren, win_w, win_h, running);
    SDL_RenderPresent(ren);
    /* PE ends the GameLoop slot once the frame is on screen. */
    nov_profile_end(0);
}

/*
 * Captain Hector's hull: PE reads përs slot 0x3ff ShipType (+0xa). The
 * registered CE data ships without that përs (max id 643), so fall back
 * to NOV_HECTOR_SHIP, then to an evil twin of the player's own class.
 */
static nov_i16 hector_ship_id(const nov_store *store, nov_i16 player_ship)
{
    nov_type t;
    const nov_res_ref *ref;
    const char *env = getenv("NOV_HECTOR_SHIP");
    if (nov_type_parse("pers", &t) == NOV_OK &&
        (ref = nov_store_find(store, &t, (nov_i16)1151)) != NULL) {
        nov_u32 len = 0;
        const nov_u8 *d = nov_store_data(store, ref, &len);
        if (d != NULL && len >= 12) {
            nov_i16 ship = (nov_i16)((d[10] << 8) | d[11]);
            if (ship >= 128) {
                return ship;
            }
        }
    }
    if (env != NULL && atoi(env) >= 128) {
        return (nov_i16)atoi(env);
    }
    return player_ship;
}

/* PE saves pilots under the game dir; create Pilots/ on demand. */
static void ensure_pilots_dir(const char *root)
{
    char path[520];
    snprintf(path, sizeof(path), "%s/Pilots",
             (root != NULL && root[0] != '\0') ? root : "EV Nova");
    (void)mkdir(path, 0755);
}

/*
 * Sanitize a pilot-file display name into "<name>.npil". PE lets the
 * name-entry dialog (FUN_00497900) pass anything the OS allows; the
 * engine strips path separators only.
 */
static void pilot_file_path(char *out,
                            size_t out_sz,
                            const char *root,
                            const char *fname)
{
    char clean[64];
    size_t i;
    size_t n = 0;
    for (i = 0; fname != NULL && fname[i] != '\0' && n + 1 < sizeof(clean);
         i++) {
        char c = fname[i];
        if (c == '/' || c == '\\') {
            c = '-';
        }
        clean[n++] = c;
    }
    clean[n] = '\0';
    if (clean[0] == '\0') {
        snprintf(clean, sizeof(clean), "pilot");
    }
    snprintf(out, out_sz, "%s/Pilots/%s.npil",
             (root != NULL && root[0] != '\0') ? root : "EV Nova", clean);
}

/*
 * As pilot_file_path, but never lands on an existing file: the New Pilot
 * dialog's default file name is rolled from only three STR# 128 entries,
 * so confirming the default has a 1-in-3 chance of colliding with an
 * earlier pilot — and the PE's save dialog would prompt before
 * replacing, which our dialog cannot. "<name> 2.npil" onward instead.
 */
static void pilot_file_path_new(char *out,
                                size_t out_sz,
                                const char *root,
                                const char *fname)
{
    int k;

    pilot_file_path(out, out_sz, root, fname);
    for (k = 2; k < 100; k++) {
        FILE *fp = fopen(out, "rb");
        char numbered[80];

        if (fp == NULL) {
            return; /* free slot */
        }
        fclose(fp);
        snprintf(numbered, sizeof(numbered), "%.64s %d", fname, k);
        pilot_file_path(out, out_sz, root, numbered);
    }
}

static int pilot_save_exists(const char *root)
{
    char names[1][64];
    /* Any *.npil under Pilots counts (PE: file dialog opens unconditionally). */
    return scan_pilot_files(root, names, 1) > 0;
}

/*
 * Rank table. The PE keeps this as a global (DAT_005914c4) consulted from
 * the spaceport, the crime handler, the daily tick and the hail path, so a
 * file-scope table matches how it is used.
 */
static nov_rank_table ranks;

/*
 * crön — the timed events that move the universe's story on. Evaluated
 * once per game day, alongside rank salary and tribute.
 */
static nov_cron_table crons;

/*
 * flët — whole fleets that drop into a system together. A flagship plus
 * its escorts, gated by LinkSyst and AppearOn.
 */
static nov_flet_table flets;

/*
 * The galaxy map. File-scope because hyperspace arrival happens inside a
 * helper that must advance a plotted route, the same reason ranks, govts
 * and the legal tables live here.
 */
static nov_map_state map;

/*
 * Jumps still owed by oütf ModType 32 after the current one lands. The
 * main loop chains into the next hop of the plotted course while this is
 * positive.
 */
static int g_multi_jump_left;

/*
 * Reinforcement state for the system the player is in (PE keeps these on
 * the sÿst runtime record at +0xc4 and +0xc8): the cooldown before
 * another call is possible, and the flag the engine sets once a call has
 * been inhibited so it stops trying.
 */
static float g_reinforce_cooldown;
static int   g_reinforce_blocked;
static float          flet_accum;

/*
 * PE 0047f9c0: every refused repair/refuel fee raises the next demand
 * by 1000 credits. Cleared when a fee is actually paid.
 */
static int g_assist_refusals;

/*
 * Which system holds the stellar the player has dominated, for the map's
 * green ring. The pilot only records the spöb id, so the map answers this
 * through a lookup the main loop keeps current.
 */
static nov_i16 g_dominated_syst = -1;

/* Which system holds this stellar, or -1. */
/* Duration in seconds of snd `id`, or 0 when the resource is missing. */
static float snd_duration(const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (store == NULL || id < 128) {
        return 0.0f;
    }
    memcpy(t.bytes, "snd ", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return 0.0f;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return 0.0f;
    }
    return nov_sound_duration(blob, (unsigned long)len);
}

static nov_i16 map_spob_syst(const nov_galaxy *g, nov_i16 spob_id)
{
    int idx = (int)spob_id - 128;

    if (g == NULL || idx < 0 || idx >= 0x800) {
        return -1;
    }
    return g->spob_syst[idx];
}

static int map_dominated_syst(nov_i16 syst_id)
{
    return g_dominated_syst >= 0 && syst_id == g_dominated_syst;
}


/*
 * What happens when the player's ship is destroyed. Bible ModType 11
 * "escape pod": the player survives. dësc 13999 is documented as "the
 * message shown after the player uses an escape pod".
 *
 * Returns 1 when the pod was used.
 */
static int player_escape_pod(const nov_pilot *pil, const nov_store *store)
{
    nov_desc d;

    if (pil == NULL || !pil->has_escape_pod) {
        return 0;
    }
    if (nov_desc_load(&d, store, 13999) == NOV_OK && d.text[0] != '\0') {
        printf("%s\n", d.text);
    } else {
        printf("You eject in your escape pod.\n");
    }
    return 1;
}

/*
 * PE TryLandOrDock (00457580) landing permission: the player may land
 * when the current system's legal record reaches the spöb's MinStatus,
 * with -32767 meaning "always" and +32767 "never". A spöb that is the
 * travel or return stop of an active mission always clears you, as
 * does rank flag 0x0200 for the spöb's government (or an ally). The
 * PE also consults the Require/Contribute gate here; the engine does
 * not model Contribute bits yet.
 */
static int land_status_ok(const nov_spob *sp,
                          const nov_misn_log *missions,
                          const nov_rank_table *rt,
                          const nov_govt_table *gt,
                          int legal_record)
{
    int i;

    if (sp->min_status == 32767) {
        /* fall through to the overrides */
    } else if (sp->min_status == -32767 ||
               (int)sp->min_status <= legal_record) {
        return 1;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        const nov_misn_active *a = &missions->active[i];

        if (a->used && (a->travel_spob == sp->id ||
                        a->return_spob == sp->id)) {
            return 1;
        }
    }
    if (sp->government >= 0 &&
        nov_rank_grants(rt, gt, sp->government,
                        NOV_RANK_F_IGNORE_MINSTATUS)) {
        return 1;
    }
    return 0;
}

/*
 * PE TryLandOrDock denial: STR# 2002 line 81 for a hypergate, 82 for a
 * station dock, 83 for a landing.
 */
static void land_status_deny(const nov_store *store, const nov_spob *sp)
{
    char dl[128];
    int didx = nov_spob_is_hypergate(sp)               ? 81
               : (sp->flags1 & NOV_SPOB_STATION) != 0u ? 82
                                                       : 83;

    if (nov_strl_get_one(store, 2002, didx, dl, sizeof(dl)) == NOV_OK) {
        printf("%s: %s\n", sp->name, dl);
    } else {
        printf("%s refuses your landing request.\n", sp->name);
    }
}

/*
 * Bombs — PE FUN_0046d4b0 (arming) and FUN_0044b120 (the fuse).
 *
 * A ModType 47 outfit with ModVal above zero arms a lethal bomb; a
 * ModType 50 arms the nonlethal kind, and a lethal one already aboard
 * takes precedence. The fuse is NOV_BOMB_FUSE_S of accumulated frame
 * time and restarts from zero at every stats rebuild — which is exactly
 * why a plot bomb can be carried between refits without ending the run.
 *
 * At the end of it the PE plays a warning sound and then branches on the
 * kind: the lethal bomb sets the player's vitals to -1 and shows the
 * dësc named by its ModVal (STR# 2002 idx 38, "A bomb has exploded
 * onboard your ship!"), while the nonlethal one composes "Your <outfit>
 * has exploded!" from STR# 2002 idx 39 + the name + idx 40 (singular) or
 * 41 (plural), removes itself, and damages the player without killing.
 *
 * Returns 1 when the lethal bomb went off.
 */
#define NOV_BOMB_FUSE_S 300.0f

static int check_bombs(nov_pilot *pil,
                       const nov_store *store,
                       nov_traffic *tr,
                       nov_player_vitals *vit,
                       float px,
                       float py,
                       float *fuse,
                       float dt)
{
    char line[220];

    if (pil == NULL || vit == NULL || pil->bomb_kind == 0) {
        if (fuse != NULL) {
            *fuse = 0.0f;
        }
        return 0;
    }
    *fuse += dt;
    if (*fuse < NOV_BOMB_FUSE_S) {
        return 0;
    }
    *fuse = 0.0f;

    if (pil->bomb_kind == 1) {
        nov_desc d;

        if (nov_strl_get_one(store, 2002, 38, line, sizeof(line)) == NOV_OK) {
            printf("%s\n", line);
        }
        if (pil->bomb_desc >= 128 &&
            nov_desc_load(&d, store, pil->bomb_desc) == NOV_OK &&
            d.text[0] != '\0') {
            printf("%s\n", d.text);
        }
        (void)nov_traffic_spawn_explosion(tr, store, px, py, -1);
        vit->shields = 0.0f;
        vit->armor = 0.0f;
        vit->fuel = 0;
        vit->alive = 0;
        vit->deaths++;
        return 1;
    }

    /* Nonlethal: "Your <outfit> has exploded!" */
    {
        char head[80];
        char tail[80];
        const char *name = "cargo";
        nov_outf o;

        if (pil->bomb_outf >= 128) {
            nov_type ot;
            const nov_res_ref *oref;

            if (nov_type_parse("outf", &ot) == NOV_OK &&
                (oref = nov_store_find(store, &ot, pil->bomb_outf)) != NULL) {
                nov_u32 olen = 0;
                const nov_u8 *ob = nov_store_data(store, oref, &olen);

                if (ob != NULL &&
                    nov_outf_parse(&o, pil->bomb_outf, oref->name, ob,
                                   (size_t)olen) == NOV_OK) {
                    name = o.name;
                }
            }
        }
        head[0] = '\0';
        tail[0] = '\0';
        (void)nov_strl_get_one(store, 2002, 39, head, sizeof(head));
        (void)nov_strl_get_one(store, 2002, 40, tail, sizeof(tail));
        printf("%s %s %s\n", head[0] ? head : "Your", name,
               tail[0] ? tail : "has exploded!");
    }
    (void)nov_traffic_spawn_explosion(tr, store, px, py,
                                      pil->nonlethal_boom);
    vit->armor *= 0.5f;
    if (vit->armor < 1.0f) {
        vit->armor = 1.0f;
    }
    /* It "randomly destroys itself", so the outfit goes with it. */
    if (pil->bomb_outf >= 128) {
        nov_i32 unit = 0;

        (void)nov_pilot_remove_outf(pil, pil->bomb_outf, 1, &unit);
    }
    pil->bomb_kind = 0;
    return 0;
}

/*
 * Bring a flët in from hyperspace. Bible: a fleet is "a collection of
 * ships that can be made to appear randomly throughout the galaxy" — the
 * flagship and its rolled escorts arrive together, all under the fleet's
 * government, and the fleet's Quote (with '#' replaced by a random digit)
 * is announced as they come through.
 */
static int flet_rnd(int n)
{
    return n > 0 ? rand() % n : 0;
}

static void spawn_fleet(nov_traffic *tr,
                        const nov_store *store,
                        const nov_world *w,
                        const nov_govt_table *gt,
                        const nov_bits *bits,
                        int player_legal,
                        float px,
                        float py)
{
    const nov_flet *f;
    nov_i16 ships[32];
    int n;
    int i;
    int placed = 0;

    f = nov_flet_pick(&flets, w->syst.id, w->syst.government, gt, bits,
                      flet_rnd);
    if (f == NULL) {
        return;
    }
    n = nov_flet_roster(f, ships, (int)(sizeof(ships) / sizeof(ships[0])),
                        flet_rnd);
    for (i = 0; i < n; i++) {
        /* Fleets arrive in loose company, not stacked on one point. */
        float ax = px + (float)(rand() % 600 - 300);
        float ay = py + (float)(rand() % 600 - 300);
        int slot = nov_traffic_spawn_special(tr, store, ships[i], ax, ay,
                                             (float)(rand() % 360),
                                             NOV_FOF_NEUTRAL, 0);

        if (slot < 0) {
            break;
        }
        tr->npcs[slot].gov = f->govt;
        placed++;
    }
    if (placed < 1) {
        return;
    }
    nov_traffic_refresh_fof(tr, gt, &ranks, (nov_i16)-1, player_legal);
    if (f->quote >= 128) {
        char line[220];

        if (nov_strl_get_one(store, f->quote, rand() % 8, line,
                             sizeof(line)) == NOV_OK &&
            line[0] != '\0') {
            nov_flet_quote_digits(line, flet_rnd);
            printf("%s\n", line);
        }
    }
    printf("%s jumps in (%d ships).\n", f->name, placed);
}

/*
 * One game day of crön evaluation. The Contribute flags an active cron
 * publishes feed the next day's Require tests, which is how a chain of
 * events gates itself.
 */
static int jam_roll(void)
{
    return rand() % 100;
}

static int cron_rnd100(void)
{
    return rand() % 100;
}

static void run_cron_day(const nov_calendar *cal, nov_pilot *pilot)
{
    nov_u32 lo = 0;
    nov_u32 hi = 0;

    if (cal == NULL || pilot == NULL || crons.count == 0) {
        return;
    }
    nov_cron_contribute(&crons, &lo, &hi);
    (void)nov_cron_day_tick(&crons, cal->day, cal->month, cal->year,
                            &pilot->bits, lo, hi, cron_rnd100);
}

/*
 * Tribute for one day. Every stellar the player holds pays its Tribute
 * (Bible: "the stellar's tribute payout when dominated"; the 1000 x
 * TechLevel default is already expanded by the spöb parser). Returns the
 * credits added.
 */
static nov_i32 pay_daily_tribute(const nov_store *store, nov_pilot *pilot)
{
    nov_type t;
    nov_i32 total = 0;
    int id;

    if (store == NULL || pilot == NULL || !nov_pilot_dominates_any(pilot)) {
        return 0;
    }
    if (nov_type_parse("spob", &t) != NOV_OK) {
        return 0;
    }
    for (id = 128; id < 128 + 0x800; id++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;

        if (!nov_pilot_spob_dominated(pilot, (nov_i16)id)) {
            continue;
        }
        ref = nov_store_find(store, &t, (nov_i16)id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_spob_parse(&sp, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        total += nov_dom_tribute(&sp);
    }
    if (total > 0) {
        pilot->credits += total;
        printf("  Tribute: %d cr (credits %d)\n", (int)total,
               pilot->credits);
    }
    return total;
}

/*
 * Demand tribute from a stellar — PE stellar comm dialog 00480030,
 * option 3. Every demand lowers your standing whatever the outcome; the
 * stellar then either laughs, scrambles a wave of its defence fleet, or
 * surrenders once that fleet is spent and none are left flying.
 *
 * STR# 3002 lines, with the station wording one index above the planet
 * wording throughout: 0x1a/0x1b surrender, 0x24/0x25 release, and index 2
 * for the refusal.
 */
static void demand_tribute(nov_stellar *ws,
                           nov_traffic *tr,
                           const nov_store *store,
                           nov_pilot *pil,
                           nov_legal *lg,
                           const nov_legal_map *lmap,
                           const nov_govt_table *gt,
                           nov_i16 syst_id)
{
    const nov_spob *sp = &ws->spob;
    int station = (sp->flags1 & NOV_SPOB_STATION) != 0u;
    int wave_out = nov_traffic_defenders_alive(tr, sp->id);
    int launch = 0;
    nov_dom_result r;
    char line[220];
    int new_legal = 0;
    int ci;

    /* The demand itself is a crime, and it costs you landing rights. */
    if (nov_dom_status_penalty(sp, (int)nov_legal_get(lg, syst_id),
                               &new_legal)) {
        nov_legal_set(lg, syst_id, new_legal);
    }
    (void)nov_legal_apply(lg, lmap, gt, syst_id, sp->government,
                          NOV_CRIME_KILL);

    r = nov_dom_demand(&ws->dom, sp, pil->combat_rating, wave_out, &launch);

    switch (r) {
    case NOV_DOM_NONE:
        printf("%s is already yours.\n", sp->name);
        break;
    case NOV_DOM_TOO_WEAK:
        /* PE shows message class 1 — they do not take you seriously. */
        if (nov_hail_message(store, 1, rand() % 5, line, sizeof(line)) ==
                NOV_OK &&
            line[0] != '\0') {
            printf("%s: %s\n", sp->name, line);
        } else {
            printf("%s does not take your demand seriously.\n", sp->name);
        }
        break;
    case NOV_DOM_WAVE_OUT:
    case NOV_DOM_DEFIANT:
        if (nov_hail_message(store, 2, rand() % 5, line, sizeof(line)) ==
                NOV_OK &&
            line[0] != '\0') {
            printf("%s: %s\n", sp->name, line);
        }
        if (r == NOV_DOM_DEFIANT) {
            int k;
            int up = 0;

            /* PE charges the crime five more times when a wave goes up. */
            for (ci = 0; ci < 5; ci++) {
                (void)nov_legal_apply(lg, lmap, gt, syst_id, sp->government,
                                      NOV_CRIME_KILL);
            }
            for (k = 0; k < launch; k++) {
                if (nov_traffic_launch_defender(tr, store, sp->defense_dude,
                                                sp->id, sp->government,
                                                ws->wx, ws->wy,
                                                rand() % 360) >= 0) {
                    up++;
                }
            }
            printf("%s launches %d defender%s.\n", sp->name, up,
                   up == 1 ? "" : "s");
        }
        break;
    case NOV_DOM_SURRENDER:
        for (ci = 0; ci < 5; ci++) {
            (void)nov_legal_apply(lg, lmap, gt, syst_id, sp->government,
                                  NOV_CRIME_KILL);
        }
        if (nov_strl_get_one(store, 3002, station ? 0x1b : 0x1a, line,
                             sizeof(line)) == NOV_OK &&
            line[0] != '\0') {
            printf("%s: %s\n", sp->name, line);
        }
        printf("%s submits to your rule.\n", sp->name);
        nov_pilot_spob_set_dominated(pil, sp->id, 1);
        pil->dominated_any = 1;
        pil->dominated_spob = sp->id;
        g_dominated_syst = syst_id;
        if (sp->on_dominate[0] != '\0') {
            (void)nov_bits_apply(&pil->bits, sp->on_dominate);
        }
        break;
    case NOV_DOM_RELEASED:
        if (nov_strl_get_one(store, 3002, station ? 0x25 : 0x24, line,
                             sizeof(line)) == NOV_OK &&
            line[0] != '\0') {
            printf("%s: %s\n", sp->name, line);
        }
        printf("%s is released.\n", sp->name);
        nov_pilot_spob_set_dominated(pil, sp->id, 0);
        pil->dominated_any = nov_pilot_dominates_any(pil);
        if (!pil->dominated_any) {
            pil->dominated_spob = 0;
            g_dominated_syst = -1;
        }
        if (sp->on_release[0] != '\0') {
            (void)nov_bits_apply(&pil->bits, sp->on_release);
        }
        break;
    }
    pil->legal = nov_legal_get(lg, syst_id);
}

/* System name for map/HUD readouts; "Unexplored System" when unknown. */
static const char *map_syst_name(const nov_galaxy *g, nov_i16 id)
{
    int i = nov_galaxy_find(g, id);

    if (i < 0) {
        return "Unexplored System";
    }
    return g->sys[i].visited ? g->sys[i].name : "Unexplored System";
}

/* Government table; a PE global too, and needed by the rank price lookup. */
static nov_govt_table govts;

/*
 * Legal records and the system topology they propagate over — PE keeps
 * these as globals (DAT_00733bc8), and mission failure needs them from
 * inside the landing helpers.
 */
static nov_legal legal;
static nov_legal_map legal_map;

#include "nov_port_ui.h"
#include "nov_status.h"


/* Original: |vx|,|vy| each ≤ 0.75/frame @ 30 Hz → 22.5 px/s continuous. */

/* Unique hyperlink destinations from the current sÿst (name-deduped). */
typedef struct hyper_dests {
    int    count;
    int    selected;
    nov_i16 id[NOV_SYST_MAX_HYPER];
    nov_i16 gx[NOV_SYST_MAX_HYPER];
    nov_i16 gy[NOV_SYST_MAX_HYPER];
    char   name[NOV_SYST_MAX_HYPER][48];
} hyper_dests;

typedef struct game_ship {
    nov_i16        id;
    nov_ship_class cls;
    nov_shan       shan;
    nov_sprite     sprite;
    nov_sprite     glow; /* engine glow; optional */
    int            has_glow;
    int            glow_w;
    int            glow_h;
    nov_body       body;
} game_ship;

static void game_ship_clear(game_ship *gs)
{
    if (gs == NULL) {
        return;
    }
    nov_sprite_free(&gs->sprite);
    nov_sprite_free(&gs->glow);
    memset(gs, 0, sizeof(*gs));
}

/* One blob for both F5 quick-save and the New Pilot initial save. */
static void build_save_blob(nov_save_blob *blob,
                            const nov_pilot *pilot,
                            const game_ship *player,
                            const nov_player_vitals *vitals,
                            const nov_calendar *cal,
                            nov_i16 syst_id,
                            const nov_escort_fleet *escorts,
                            const nov_legal *lg,
                            const nov_misn_log *missions)
{
    int i;
    memset(blob, 0, sizeof(*blob));
    blob->credits = pilot->credits;
    blob->ship_id = player->id;
    blob->syst_id = syst_id;
    blob->fuel = vitals->fuel;
    blob->day = cal->day;
    for (i = 0; i < 6; i++) {
        blob->cargo[i] = pilot->cargo[i];
    }
    blob->bits = pilot->bits;
    blob->inv_count = pilot->inv_count;
    memcpy(blob->inv, pilot->inv, sizeof(blob->inv));
    blob->escorts = *escorts;
    nov_save_pack_pilot_meta(blob, pilot);
    nov_save_pack_legal(blob, lg);
    nov_save_pack_missions(blob, missions);
}

static int load_glow_sprite(const nov_store *store,
                            nov_i16 image_id,
                            nov_sprite *out,
                            int *out_w,
                            int *out_h)
{
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || image_id < 128) {
        return NOV_ERR_ARG;
    }
    nov_sprite_free(out);
    memset(out, 0, sizeof(*out));
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);
    ref = nov_store_find(store, &t_rled, image_id);
    if (ref == NULL) {
        ref = nov_store_find(store, &t_rle8, image_id);
    }
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_rle_decode(out, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    if (out_w) {
        *out_w = out->width;
    }
    if (out_h) {
        *out_h = out->height;
    }
    return NOV_OK;
}

/*
 * PE SpritePtInMask (FUN_00475e20): main-screen buttons hit-test against the
 * sprite's pixel mask, not the bounding rect — the art is rounded so corner
 * clicks must fall through. Maps the window point back into frame-0 pixels
 * (buttons are drawn scaled by the cover transform) and tests alpha.
 * Sprites missing → rect test (text-fallback menu).
 */
static int menu_hit_mask6(int mx,
                          int my,
                          const nov_menu_btn_rect rects[6],
                          const nov_sprite sprites[6])
{
    int i;
    if (rects == NULL) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        const nov_sprite *sp;
        const nov_u8 *fr;
        int sx;
        int sy;
        if (rects[i].w <= 0 || rects[i].h <= 0 || mx < rects[i].x ||
            my < rects[i].y || mx >= rects[i].x + rects[i].w ||
            my >= rects[i].y + rects[i].h) {
            continue;
        }
        sp = sprites != NULL ? &sprites[i] : NULL;
        if (sp == NULL || sp->pixels == NULL || sp->width <= 0 ||
            sp->height <= 0 ||
            (fr = nov_sprite_frame(sp, 0)) == NULL) {
            return i; /* no mask available — rect hit */
        }
        sx = (mx - rects[i].x) * sp->width / rects[i].w;
        sy = (my - rects[i].y) * sp->height / rects[i].h;
        if (sx >= 0 && sx < sp->width && sy >= 0 && sy < sp->height &&
            fr[((size_t)sy * (size_t)sp->width + (size_t)sx) * 4u + 3u] != 0) {
            return i;
        }
    }
    return -1;
}

static int game_ship_load(game_ship *gs, const nov_store *store, nov_i16 ship_id)
{
    nov_type t_shan;
    nov_type t_ship;
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *shan_ref;
    const nov_res_ref *ship_ref;
    const nov_res_ref *img_ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_shan shan;
    nov_ship_class cls;
    nov_sprite sp;

    if (gs == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }

    (void)nov_type_parse("shan", &t_shan);
    (void)nov_type_parse("ship", &t_ship);
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);

    shan_ref = nov_store_find(store, &t_shan, ship_id);
    ship_ref = nov_store_find(store, &t_ship, ship_id);
    if (shan_ref == NULL || ship_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }

    blob = nov_store_data(store, ship_ref, &len);
    if (blob == NULL ||
        nov_ship_parse(&cls, ship_id, ship_ref->name, blob, (size_t)len) !=
            NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    blob = nov_store_data(store, shan_ref, &len);
    if (blob == NULL || nov_shan_parse(&shan, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    img_ref = nov_store_find(store, &t_rled, shan.base_image_id);
    if (img_ref == NULL) {
        img_ref = nov_store_find(store, &t_rle8, shan.base_image_id);
    }
    if (img_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, img_ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }

    memset(&sp, 0, sizeof(sp));
    if (nov_rle_decode(&sp, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    game_ship_clear(gs);
    gs->id = ship_id;
    gs->cls = cls;
    gs->shan = shan;
    gs->sprite = sp;
    gs->has_glow = 0;
    if (shan.glow_image_id >= 128) {
        if (load_glow_sprite(store, shan.glow_image_id, &gs->glow, &gs->glow_w,
                             &gs->glow_h) == NOV_OK) {
            gs->has_glow = 1;
            if (shan.glow_x_size > 0) {
                gs->glow_w = shan.glow_x_size;
            }
            if (shan.glow_y_size > 0) {
                gs->glow_h = shan.glow_y_size;
            }
        }
    }
    /* Position set by caller after world load. */
    nov_body_init(&gs->body, 0.0f, 0.0f, 0.0f);

    printf("Ship %d \"%s\": spd=%d turn=%d  sprite %dx%d×%d  weap=%d  glow=%s\n",
           (int)ship_id, cls.name, (int)cls.speed, (int)cls.turn, sp.width,
           sp.height, sp.frame_count, cls.weapon_count,
           gs->has_glow ? "yes" : "no");
    return NOV_OK;
}

static int game_ship_next(game_ship *gs, const nov_store *store, int dir)
{
    nov_i16 id = gs->id;
    float x = gs->body.x;
    float y = gs->body.y;
    float h = gs->body.heading_deg;
    int tries;

    for (tries = 0; tries < 800; tries++) {
        id = (nov_i16)(id + dir);
        if (id < 128) {
            id = 400;
        }
        if (id > 900) {
            id = 128;
        }
        if (game_ship_load(gs, store, id) == NOV_OK) {
            gs->body.x = x;
            gs->body.y = y;
            gs->body.heading_deg = h;
            gs->body.vx = 0.0f;
            gs->body.vy = 0.0f;
            return NOV_OK;
        }
    }
    return NOV_ERR_NOTFOUND;
}

static void place_at_first_stellar(game_ship *gs, const nov_world *world)
{
    if (world->stellar_count > 0) {
        /* Just outside the body so the player must drift in a little to land. */
        gs->body.x = world->stellars[0].wx + world->stellars[0].radius * 0.85f;
        gs->body.y = world->stellars[0].wy;
    } else {
        gs->body.x = world->origin_x;
        gs->body.y = world->origin_y;
    }
    gs->body.vx = 0.0f;
    gs->body.vy = 0.0f;
    gs->body.heading_deg = 270.0f; /* face toward planet center (left) */
}

static void hyper_dests_build(hyper_dests *hd,
                              const nov_store *store,
                              const nov_syst *syst);

static int char_rnd4(void)
{
    return rand() % 4;
}

/* GameRandom(n) -> [0, n) for the starfield. */
static int star_rnd(int n)
{
    if (n <= 0) {
        return 0;
    }
    return rand() % n;
}

/*
 * Apply a chär starting-character template, mirroring PE FUN_004cd4b0's
 * "phase 1" pass: money, ship, starting system, combat rating, the legal
 * record seeded from the Govt/Status pairs, and the calendar start date.
 * The OnStart control-bit string is PE's phase 0 and runs last, after the
 * world is in place, so it is applied by the caller.
 *
 * `world`, `player` and `hyper` are reloaded to the chosen system/ship.
 * Returns the chär that was used.
 */
static void apply_char_start(const nov_char *c,
                             const nov_store *store,
                             nov_pilot *pilot,
                             game_ship *player,
                             nov_world *world,
                             hyper_dests *hyper,
                             nov_calendar *cal,
                             nov_legal *lg,
                             const nov_legal_map *lmap,
                             const nov_govt_table *gt)
{
    nov_i16 syst_idx;

    if (c == NULL) {
        return;
    }
    pilot->credits = c->cash;
    pilot->combat_rating = c->kills;

    /* Resource ids are 128-based; chär stores already-rebased indices. */
    if (game_ship_load(player, store, (nov_i16)(128 + c->ship_index)) !=
        NOV_OK) {
        printf("chär %d: starting ship %d unavailable\n", (int)c->id,
               128 + (int)c->ship_index);
    }

    syst_idx = nov_char_pick_system(c, char_rnd4);
    if (nov_world_load_system(world, store, (nov_i16)(128 + syst_idx)) ==
        NOV_OK) {
        hyper_dests_build(hyper, store, &world->syst);
    }
    place_at_first_stellar(player, world);

    /*
     * PE walks every system for each populated Govt slot: allies of that
     * government get +Status, enemies get -Status, and anything unrelated
     * keeps the InitialRec that nov_legal_init already applied.
     */
    nov_legal_init(lg, lmap, gt);
    (void)nov_char_apply_legal(c, lg, lmap, gt);

    nov_calendar_set_start(cal, c->start_day, c->start_month, c->start_year,
                           c->date_prefix, c->date_suffix);
}

/* Arrive from the direction of the previous system on the galaxy map. */
static void place_after_hyper(game_ship *gs,
                              const nov_world *world,
                              nov_i16 from_gx,
                              nov_i16 from_gy)
{
    float max_speed = 0.0f;

    nov_ship_motion_params(&gs->cls, &max_speed, NULL, NULL);
    /*
     * PE arrival (0044f486): 1350 px from the system centre along
     * (map heading departure->destination) + 180, heading untouched, and
     * velocity set to exactly max speed along that heading.
     */
    nov_hyper_arrive(&gs->body, (float)from_gx, (float)from_gy,
                     (float)world->syst.galaxy_x, (float)world->syst.galaxy_y,
                     max_speed, world->origin_x, world->origin_y);
}

static void hyper_dests_clear(hyper_dests *hd)
{
    if (hd == NULL) {
        return;
    }
    memset(hd, 0, sizeof(*hd));
}

static void hyper_dests_build(hyper_dests *hd,
                              const nov_store *store,
                              const nov_syst *syst)
{
    nov_type t_syst;
    int i;

    hyper_dests_clear(hd);
    if (store == NULL || syst == NULL) {
        return;
    }
    (void)nov_type_parse("syst", &t_syst);

    for (i = 0; i < NOV_SYST_MAX_HYPER && hd->count < NOV_SYST_MAX_HYPER; i++) {
        nov_i16 id = syst->hyperlinks[i];
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_syst dest;
        int j;
        int dupe = 0;

        if (id <= 0) {
            continue;
        }
        /* Skip exact ID duplicates. */
        for (j = 0; j < hd->count; j++) {
            if (hd->id[j] == id) {
                dupe = 1;
                break;
            }
        }
        if (dupe) {
            continue;
        }
        ref = nov_store_find(store, &t_syst, id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_syst_parse(&dest, id, ref->name, blob, (size_t)len) != NOV_OK) {
            continue;
        }
        /* Prefer one entry per system name (130 Sol vs 531 Sol). */
        for (j = 0; j < hd->count; j++) {
            if (strcmp(hd->name[j], dest.name) == 0) {
                dupe = 1;
                break;
            }
        }
        if (dupe) {
            continue;
        }
        hd->id[hd->count] = id;
        hd->gx[hd->count] = dest.galaxy_x;
        hd->gy[hd->count] = dest.galaxy_y;
        snprintf(hd->name[hd->count], sizeof(hd->name[0]), "%.47s", dest.name);
        hd->count++;
    }
    hd->selected = 0;
}


/* Mini galaxy map: current system + hyperlinks; selected ringed. */
static void draw_hyper_map(SDL_Renderer *ren,
                           int win_w,
                           int win_h,
                           const nov_syst *here,
                           const hyper_dests *hd)
{
    SDL_Rect panel;
    int min_x;
    int max_x;
    int min_y;
    int max_y;
    int i;
    float span_x;
    float span_y;
    float span;
    int map_x;
    int map_y;
    int map_w;
    int map_h;
    int pad = 28;

    (void)win_h;
    if (here == NULL || hd == NULL) {
        return;
    }

    panel.w = win_w / 3;
    if (panel.w < 220) {
        panel.w = 220;
    }
    if (panel.w > 360) {
        panel.w = 360;
    }
    panel.h = panel.w;
    panel.x = win_w - panel.w - 16;
    panel.y = 16;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 6, 10, 24, 210);
    SDL_RenderFillRect(ren, &panel);
    SDL_SetRenderDrawColor(ren, 80, 140, 220, 255);
    SDL_RenderDrawRect(ren, &panel);

    min_x = here->galaxy_x;
    max_x = here->galaxy_x;
    min_y = here->galaxy_y;
    max_y = here->galaxy_y;
    for (i = 0; i < hd->count; i++) {
        if (hd->gx[i] < min_x) {
            min_x = hd->gx[i];
        }
        if (hd->gx[i] > max_x) {
            max_x = hd->gx[i];
        }
        if (hd->gy[i] < min_y) {
            min_y = hd->gy[i];
        }
        if (hd->gy[i] > max_y) {
            max_y = hd->gy[i];
        }
    }
    span_x = (float)(max_x - min_x);
    span_y = (float)(max_y - min_y);
    if (span_x < 20.0f) {
        span_x = 20.0f;
        min_x -= 10;
    }
    if (span_y < 20.0f) {
        span_y = 20.0f;
        min_y -= 10;
    }
    span = span_x > span_y ? span_x : span_y;
    /* Square view with margin. */
    {
        float cx = ((float)min_x + (float)max_x) * 0.5f;
        float cy = ((float)min_y + (float)max_y) * 0.5f;
        min_x = (int)(cx - span * 0.5f - 8.0f);
        max_x = (int)(cx + span * 0.5f + 8.0f);
        min_y = (int)(cy - span * 0.5f - 8.0f);
        max_y = (int)(cy + span * 0.5f + 8.0f);
        span_x = (float)(max_x - min_x);
        span_y = (float)(max_y - min_y);
    }

    map_x = panel.x + pad;
    map_y = panel.y + pad;
    map_w = panel.w - pad * 2;
    map_h = panel.h - pad * 2;

    /* Links: lines from here to each dest. */
    {
        int hx = map_x +
                 (int)(((float)here->galaxy_x - (float)min_x) / span_x *
                       (float)map_w);
        int hy = map_y +
                 (int)(((float)here->galaxy_y - (float)min_y) / span_y *
                       (float)map_h);
        for (i = 0; i < hd->count; i++) {
            int dx = map_x +
                     (int)(((float)hd->gx[i] - (float)min_x) / span_x *
                           (float)map_w);
            int dy = map_y +
                     (int)(((float)hd->gy[i] - (float)min_y) / span_y *
                           (float)map_h);
            if (i == hd->selected) {
                SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 40, 70, 110, 200);
            }
            SDL_RenderDrawLine(ren, hx, hy, dx, dy);
        }
        /* Dest dots */
        for (i = 0; i < hd->count; i++) {
            int dx = map_x +
                     (int)(((float)hd->gx[i] - (float)min_x) / span_x *
                           (float)map_w);
            int dy = map_y +
                     (int)(((float)hd->gy[i] - (float)min_y) / span_y *
                           (float)map_h);
            SDL_Rect d;
            d.w = (i == hd->selected) ? 10 : 6;
            d.h = d.w;
            d.x = dx - d.w / 2;
            d.y = dy - d.h / 2;
            if (i == hd->selected) {
                SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 80, 180, 255, 255);
            }
            SDL_RenderFillRect(ren, &d);
        }
        /* Current system */
        {
            SDL_Rect c;
            c.w = 12;
            c.h = 12;
            c.x = hx - 6;
            c.y = hy - 6;
            SDL_SetRenderDrawColor(ren, 255, 210, 60, 255);
            SDL_RenderFillRect(ren, &c);
            SDL_SetRenderDrawColor(ren, 255, 255, 200, 255);
            SDL_RenderDrawRect(ren, &c);
        }
    }

    /* Selection index pips along the bottom of the panel. */
    for (i = 0; i < hd->count && i < 16; i++) {
        SDL_Rect pip;
        pip.w = 10;
        pip.h = 10;
        pip.x = panel.x + 12 + i * 14;
        pip.y = panel.y + panel.h - 18;
        if (i == hd->selected) {
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 70, 100, 150, 255);
        }
        SDL_RenderFillRect(ren, &pip);
    }

    /* Dest list labels */
    {
        int list_y = panel.y + 12;
        char line[56];
        SDL_SetRenderDrawColor(ren, 180, 200, 230, 255);
        nov_font_draw(ren, panel.x + 12, list_y, "Hyperspace", 2);
        list_y += 20;
        for (i = 0; i < hd->count && i < 12; i++) {
            snprintf(line, sizeof(line), "%c %s",
                     i == hd->selected ? '>' : ' ', hd->name[i]);
            if (i == hd->selected) {
                SDL_SetRenderDrawColor(ren, 255, 230, 120, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 140, 160, 190, 255);
            }
            nov_font_draw(ren, panel.x + 12, list_y, line, 1);
            list_y += 10;
        }
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

static SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img);
static SDL_Texture *frame_texture(SDL_Renderer *ren,
                                  const nov_sprite *sp,
                                  int frame)
{
    const nov_u8 *px = nov_sprite_frame(sp, frame);
    SDL_Surface *surf;
    SDL_Texture *tex;

    if (px == NULL) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)px, sp->width, sp->height, 32, sp->width * 4,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF
#else
        0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000
#endif
    );
    if (surf == NULL) {
        return NULL;
    }
    tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_FreeSurface(surf);
    if (tex != NULL) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

static SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img)
{
    SDL_Surface *surf;
    SDL_Texture *tex;

    if (img == NULL || img->pixels == NULL || img->width <= 0 ||
        img->height <= 0) {
        return NULL;
    }
    surf = SDL_CreateRGBSurfaceFrom(
        (void *)(uintptr_t)img->pixels, img->width, img->height, 32,
        img->width * 4,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF
#else
        0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000
#endif
    );
    if (surf == NULL) {
        return NULL;
    }
    tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_FreeSurface(surf);
    if (tex != NULL) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

/* Full-screen nebula PICT with slow parallax; transparent holes show stars. */
static void draw_nebula(SDL_Renderer *ren,
                        SDL_Texture *nebu_tex,
                        int img_w,
                        int img_h,
                        int win_w,
                        int win_h,
                        float cam_x,
                        float cam_y)
{
    SDL_Rect dst;
    float depth = 0.22f;
    int ox;
    int oy;
    int tile_w;
    int tile_h;
    int x0;
    int y0;
    int x;
    int y;

    if (nebu_tex == NULL || win_w <= 0 || win_h <= 0) {
        return;
    }
    /* Cover viewport: scale so the PICT is at least as large as the window. */
    tile_w = img_w;
    tile_h = img_h;
    if (tile_w < win_w || tile_h < win_h) {
        float sx = (float)win_w / (float)(tile_w > 0 ? tile_w : 1);
        float sy = (float)win_h / (float)(tile_h > 0 ? tile_h : 1);
        float sc = sx > sy ? sx : sy;
        tile_w = (int)((float)tile_w * sc + 0.5f);
        tile_h = (int)((float)tile_h * sc + 0.5f);
    }
    /* Slight extra enlarge so parallax never exposes seams on one side only. */
    if (tile_w < win_w + 64) {
        tile_w = win_w + 64;
    }
    if (tile_h < win_h + 64) {
        tile_h = win_h + 64;
    }

    ox = (int)(-cam_x * depth);
    oy = (int)(-cam_y * depth);
    if (tile_w > 0) {
        ox %= tile_w;
        if (ox > 0) {
            ox -= tile_w;
        }
    }
    if (tile_h > 0) {
        oy %= tile_h;
        if (oy > 0) {
            oy -= tile_h;
        }
    }

    x0 = ox;
    y0 = oy;
    for (y = y0; y < win_h; y += tile_h) {
        for (x = x0; x < win_w; x += tile_w) {
            dst.x = x;
            dst.y = y;
            dst.w = tile_w;
            dst.h = tile_h;
            SDL_RenderCopy(ren, nebu_tex, NULL, &dst);
        }
    }
}

/* Engine glow under the hull when thrusting (forward or reverse). */
static void draw_engine_glow(SDL_Renderer *ren,
                             const nov_sprite *glow,
                             int glow_w,
                             int glow_h,
                             int frame,
                             float screen_x,
                             float screen_y,
                             int scale)
{
    SDL_Texture *tex;
    SDL_Rect dst;
    int fr;

    if (glow == NULL || glow->pixels == NULL || glow->frame_count <= 0) {
        return;
    }
    fr = frame;
    if (fr < 0) {
        fr = 0;
    }
    fr %= glow->frame_count;
    tex = frame_texture(ren, glow, fr);
    if (tex == NULL) {
        return;
    }
    dst.w = (glow_w > 0 ? glow_w : glow->width) * scale;
    dst.h = (glow_h > 0 ? glow_h : glow->height) * scale;
    dst.x = (int)screen_x - dst.w / 2;
    dst.y = (int)screen_y - dst.h / 2;
    /* Additive-ish: brighten over dark space / nebula. */
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureAlphaMod(tex, 230);
    SDL_RenderCopy(ren, tex, NULL, &dst);
    SDL_DestroyTexture(tex);
}

/*
 * Animation frame for one NPC (PE ship display updater 0042d890): heading
 * to frame, plus the shän banking / sequence / state row. Factored out so
 * the display pass can compute it inside the frame and the blit can just
 * read the result.
 */
static int npc_display_frame(const nov_npc *n)
{
    int frame;
    int frames_per;

        frames_per = n->shan.frames_per > 0 ? n->shan.frames_per : 36;
    /* shän 0x0100 remaps heading→frame for off-axis art. */
    frame = (n->shan.flags & NOV_SHAN_SKEW_FIX) != 0u
                ? nov_shan_skew_frame(&n->shan, n->body.heading_deg)
                : nov_body_frame(&n->body, frames_per);
    /*
     * Bible shän Flags: 0x0001 banking sets (level/left/right),
     * 0x0008 sequenced animation paced by AnimDelay. Disabled
     * ships stop animating when 0x0010 is set.
     */
    {
        int set = nov_shan_bank_row(&n->shan, n->body.bank);
        if (set == 0 &&
            !(n->disabled &&
              (n->shan.flags & NOV_SHAN_STOP_DISAB) != 0u)) {
            set = nov_shan_seq_set(&n->shan,
                                   (float)SDL_GetTicks() / 1000.0f);
        }
        if (set == 0) {
            /*
             * Bible 0x0004 (no KeyCarried ship aboard) / 0x0080
             * (unfold while firing). Carrying = any bay with
             * fighters left; firing = a weapon just fired.
             */
            int carrying = 0;
            int firing = 0;
            int wi;
            for (wi = 0; wi < NOV_SHIP_MAX_WEAPONS; wi++) {
                const nov_weapon_runtime *wr = &n->combat.weapons[wi];
                if (!wr->loaded) {
                    continue;
                }
                if (wr->def.guidance == 99 && wr->ammo != 0) {
                    carrying = 1;
                }
                if (wr->cooldown > 0.0f) {
                    firing = 1;
                }
            }
            set = nov_shan_state_set(&n->shan, carrying, firing);
        }
        if (set > 0 &&
            n->sprite.frame_count >= (set + 1) * frames_per) {
            frame += set * frames_per;
        }
    }

    return frame;
}

/*
 * Blit only: visibility, position and frame were computed by the display
 * pass (PE 0042d890) inside the frame. The remaining per-ship art —
 * engine glow, running lights, weapon mounts — hangs off that position,
 * which is the same grouping PE's updater uses.
 */
static void draw_npcs(SDL_Renderer *ren,
                      const nov_traffic *traffic,
                      float cam_x,
                      float cam_y,
                      int scale,
                      const nov_disp *disp)
{
    int i;
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *n = &traffic->npcs[i];
        int frame;
        SDL_Texture *tex;
        SDL_Rect dst;
        float sx;
        float sy;

        if (!n->alive || (disp != NULL && !disp[i].visible)) {
            continue;
        }
        frame = (disp != NULL) ? disp[i].frame : npc_display_frame(n);
        if (n->sprite.frame_count > 0) {
            frame %= n->sprite.frame_count;
        }
        sx = n->body.x - cam_x;
        sy = n->body.y - cam_y;

        /* Glow under hull while thrusters active (prefs "Engine Glows"). */
        if (n->has_glow && g_prefs_glows &&
            (n->body.thrust != 0 ||
             (n->body.turn != 0 && nov_shan_glow_on_turn(&n->shan)))) {
            draw_engine_glow(ren, &n->glow, n->glow_w, n->glow_h, frame, sx, sy,
                             scale);
        }

        /*
         * Bible running lights: blink per BlinkMode; flag 0x0040 hides
         * them while the ship is disabled.
         */
        if (g_prefs_running_lights && n->has_lights && !(n->disabled &&
                               (n->shan.flags & NOV_SHAN_HIDE_LIGHTS_DIS) !=
                                   0u)) {
            float lv = nov_shan_light_level(
                &n->shan, (float)SDL_GetTicks() / 1000.0f,
                (unsigned)(n - traffic->npcs + 1));
            if (lv > 0.01f) {
                SDL_Texture *ltex = frame_texture(ren, &n->lights, frame);
                if (ltex != NULL) {
                    SDL_Rect ldst;
                    ldst.w = n->lights.width * scale;
                    ldst.h = n->lights.height * scale;
                    ldst.x = (int)sx - ldst.w / 2;
                    ldst.y = (int)sy - ldst.h / 2;
                    SDL_SetTextureBlendMode(ltex, SDL_BLENDMODE_ADD);
                    SDL_SetTextureAlphaMod(ltex, (Uint8)(lv * 255.0f));
                    SDL_RenderCopy(ren, ltex, NULL, &ldst);
                    SDL_DestroyTexture(ltex);
                }
            }
        }

        tex = frame_texture(ren, &n->sprite, frame);
        if (tex == NULL) {
            continue;
        }
        /*
         * Bible BaseTransp: "the inherent transparency of the basic
         * sprite images, from 0 (no transparency) to 32 (fully
         * transparent)" — a property of the hull, distinct from the
         * cloak fade applied through the display pass.
         */
        if (n->shan.base_transp > 0) {
            int a = 255 - (int)n->shan.base_transp * 255 / 32;

            if (a < 0) {
                a = 0;
            }
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureAlphaMod(tex, (Uint8)a);
        }
        dst.w = n->sprite.width * scale;
        dst.h = n->sprite.height * scale;
        dst.x = (int)sx - dst.w / 2;
        dst.y = (int)sy - dst.h / 2;
        /*
         * Bible alt sprites: drawn on top of the hull, cycling sets at
         * AnimDelay; flag 0x0020 hides them while disabled.
         */
        if (n->has_alt &&
            !(n->disabled &&
              (n->shan.flags & NOV_SHAN_HIDE_ALT_DIS) != 0u)) {
            int aset = nov_shan_alt_set(&n->shan,
                                        (float)SDL_GetTicks() / 1000.0f);
            int frames_per = n->shan.frames_per > 0 ? n->shan.frames_per : 36;

            if (aset >= 0) {
                int aframe = frame % frames_per + aset * frames_per;
                if (aframe < n->alt.frame_count) {
                    SDL_Texture *atex = frame_texture(ren, &n->alt, aframe);
                    if (atex != NULL) {
                        SDL_Rect adst;
                        adst.w = n->alt.width * scale;
                        adst.h = n->alt.height * scale;
                        adst.x = (int)sx - adst.w / 2;
                        adst.y = (int)sy - adst.h / 2;
                        SDL_SetTextureBlendMode(atex, SDL_BLENDMODE_BLEND);
                        SDL_RenderCopy(ren, atex, NULL, &adst);
                        SDL_DestroyTexture(atex);
                    }
                }
            }
        }
        /* PE cloak: hull fades with the level (0..32 → invisible). */
        if (n->has_cloak && n->cloak > 0.0f) {
            float a = 1.0f - n->cloak / 32.0f;
            if (a < 0.0f) {
                a = 0.0f;
            }
            SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureAlphaMod(tex, (Uint8)(a * 255.0f));
        }
        SDL_RenderCopy(ren, tex, NULL, &dst);
        SDL_DestroyTexture(tex);

        /* Tiny shield/armor pip */
        {
            SDL_Rect pip;
            pip.x = dst.x;
            pip.y = dst.y - 4;
            pip.h = 2;
            pip.w = dst.w;
            SDL_SetRenderDrawColor(ren, 40, 40, 60, 255);
            SDL_RenderFillRect(ren, &pip);
            if (n->cls.shields > 0) {
                pip.w = (int)((float)dst.w * (n->shields / (float)n->cls.shields));
                SDL_SetRenderDrawColor(ren, 80, 160, 255, 255);
                SDL_RenderFillRect(ren, &pip);
            }
        }
    }
}

static void draw_fx(SDL_Renderer *ren,
                    const nov_traffic *traffic,
                    float cam_x,
                    float cam_y)
{
    int i;
    for (i = 0; i < NOV_MAX_FX; i++) {
        const nov_fx *f = &traffic->fx[i];
        int fr;
        SDL_Texture *tex;
        SDL_Rect dst;

        if (!f->alive) {
            continue;
        }
        if (f->has_sprite && f->sprite.frame_count > 0) {
            /* FrameAdvance 100 → one sprite frame per 1/30 s. */
            float adv = f->frame_adv > 0.0f ? f->frame_adv : 100.0f;
            fr = (int)(f->age * 30.0f * (adv / 100.0f));
            if (fr >= f->sprite.frame_count) {
                fr = f->sprite.frame_count - 1;
            }
            if (fr < 0) {
                fr = 0;
            }
            tex = frame_texture(ren, &f->sprite, fr);
            if (tex != NULL) {
                dst.w = f->sprite.width;
                dst.h = f->sprite.height;
                dst.x = (int)(f->x - cam_x) - dst.w / 2;
                dst.y = (int)(f->y - cam_y) - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
                SDL_DestroyTexture(tex);
            }
        } else {
            SDL_Rect r;
            int s = 6 + (int)(f->age * 40.0f);
            r.w = s * 2;
            r.h = s * 2;
            r.x = (int)(f->x - cam_x) - s;
            r.y = (int)(f->y - cam_y) - s;
            SDL_SetRenderDrawColor(ren, 255, 180, 60, 255);
            SDL_RenderDrawRect(ren, &r);
        }
    }
}

/*
 * Draw a beam weapon's shot — Bible: a beam runs from the firing ship
 * along its heading for BeamLength pixels. A straight beam gets a core of
 * CoreWidth in BeamColor with a corona around it in CoronaColor, faded by
 * Falloff; a lightning beam (LiDensity > 0) zig-zags LiDensity times per
 * 100 pixels with an amplitude of LiAmplitude, and "can't have a beam
 * corona, and so will only use the CoreColor and CoreWidth fields".
 */
/*
 * Play a weapon's own firing sound. Bible wëap Sound: "which sound to
 * play when the weapon fires" — a snd resource id. Every weapon used to
 * share one generic cue, so a blaster and a torpedo sounded alike.
 * Falls back to that cue when the weapon names no sound.
 */
static void play_weapon_sound(const nov_combat *c, int slot)
{
    char tag[32];
    nov_i16 id;

    if (c == NULL || slot < 0 || slot >= 4 || !c->weapons[slot].loaded) {
        (void)nov_sound_play("weap");
        return;
    }
    id = nov_weap_sound_id(&c->weapons[slot].def);
    if (id < 0) {
        return; /* Bible: "-1 silent but deadly" */
    }
    snprintf(tag, sizeof(tag), "snd-%d", (int)id);
    (void)nov_sound_play(tag);
}

static void draw_beam(SDL_Renderer *ren, const nov_shot *s, float cam_x,
                      float cam_y)
{
    float rad = s->heading_deg * (float)(3.14159265358979 / 180.0);
    float dx = sinf(rad);
    float dy = -cosf(rad);
    float x0 = s->x - cam_x;
    float y0 = s->y - cam_y;
    int segs;
    int i;
    Uint8 cr = (Uint8)((s->beam_rgb >> 16) & 0xffu);
    Uint8 cg = (Uint8)((s->beam_rgb >> 8) & 0xffu);
    Uint8 cb = (Uint8)(s->beam_rgb & 0xffu);

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    /* Corona first, so the core sits on top of it. Lightning has none. */
    if (s->li_density <= 0 && s->falloff > 0) {
        Uint8 rr = (Uint8)((s->corona_rgb >> 16) & 0xffu);
        Uint8 rg = (Uint8)((s->corona_rgb >> 8) & 0xffu);
        Uint8 rb = (Uint8)(s->corona_rgb & 0xffu);
        int halo;

        /* Falloff is how fast it fades: higher means a tighter corona. */
        for (halo = s->beam_w + 3; halo > s->beam_w; halo--) {
            int a = 200 / (s->falloff > 0 ? s->falloff : 1) *
                    (halo - s->beam_w);

            if (a > 160) {
                a = 160;
            }
            SDL_SetRenderDrawColor(ren, rr, rg, rb, (Uint8)a);
            for (i = -halo; i <= halo; i++) {
                SDL_RenderDrawLine(
                    ren, (int)(x0 - dy * (float)i), (int)(y0 + dx * (float)i),
                    (int)(x0 + dx * (float)s->beam_len - dy * (float)i),
                    (int)(y0 + dy * (float)s->beam_len + dx * (float)i));
            }
        }
    }

    SDL_SetRenderDrawColor(ren, cr, cg, cb, 255);
    if (s->li_density > 0) {
        /* Zig-zag: LiDensity kinks per 100 px, LiAmplitude pixels each. */
        float px = x0;
        float py = y0;

        segs = (s->beam_len * s->li_density) / 100;
        if (segs < 2) {
            segs = 2;
        }
        for (i = 1; i <= segs; i++) {
            float t = (float)i / (float)segs;
            float ox = x0 + dx * (float)s->beam_len * t;
            float oy = y0 + dy * (float)s->beam_len * t;
            float off = (i == segs) ? 0.0f
                                    : (float)((i & 1) ? s->li_amplitude
                                                      : -s->li_amplitude);

            ox -= dy * off;
            oy += dx * off;
            SDL_RenderDrawLine(ren, (int)px, (int)py, (int)ox, (int)oy);
            px = ox;
            py = oy;
        }
    } else {
        for (i = -s->beam_w; i <= s->beam_w; i++) {
            SDL_RenderDrawLine(
                ren, (int)(x0 - dy * (float)i), (int)(y0 + dx * (float)i),
                (int)(x0 + dx * (float)s->beam_len - dy * (float)i),
                (int)(y0 + dy * (float)s->beam_len + dx * (float)i));
        }
    }
}

static void draw_shots(SDL_Renderer *ren,
                       const nov_combat *combat,
                       float cam_x,
                       float cam_y)
{
    int i;
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        const nov_shot *s = &combat->shots[i];
        const nov_weapon_runtime *wr = NULL;
        int sx;
        int sy;
        int w;

        if (!s->alive) {
            continue;
        }
        if (s->beam_len > 0) {
            draw_beam(ren, s, cam_x, cam_y);
            continue;
        }
        sx = (int)(s->x - cam_x);
        sy = (int)(s->y - cam_y);

        /* Find weapon runtime for sprite (match by id). */
        for (w = 0; w < 4; w++) {
            if (combat->weapons[w].loaded &&
                combat->weapons[w].def.id == s->weap_id) {
                wr = &combat->weapons[w];
                break;
            }
        }

        if (wr != NULL && wr->has_sprite && wr->sprite.pixels != NULL) {
            int fr = 0;
            SDL_Texture *tex;
            if (wr->sprite.frame_count > 0) {
                /* Rotate sprite with shot heading if multi-frame sheet. */
                fr = (int)(s->heading_deg / 360.0f *
                           (float)wr->sprite.frame_count +
                           0.5f) %
                     wr->sprite.frame_count;
                if (fr < 0) {
                    fr = 0;
                }
            }
            tex = frame_texture(ren, &wr->sprite, fr);
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = wr->sprite.width;
                dst.h = wr->sprite.height;
                if (dst.w < 4) {
                    dst.w = 8;
                    dst.h = 8;
                }
                dst.x = sx - dst.w / 2;
                dst.y = sy - dst.h / 2;
                SDL_RenderCopy(ren, tex, NULL, &dst);
                SDL_DestroyTexture(tex);
            }
        } else {
            SDL_Rect r;
            r.w = 4;
            r.h = 4;
            r.x = sx - 2;
            r.y = sy - 2;
            SDL_SetRenderDrawColor(ren, 255, 220, 80, 255);
            SDL_RenderFillRect(ren, &r);
        }
    }
}

/*
 * PE starfield (docs/re/starfield.md): 20 slots of the 5x5 spïn 700 sprite,
 * tinted by the system's Murk. Positions come from nov_starfield, which
 * ports the seed/scroll/wrap arithmetic verbatim.
 */
/*
 * The player's frame (PE UpdatePlayer 0044aa70). PE keeps this as one
 * function bracketed by profiler slot 2; ours was spread through the main
 * loop. Same operations in the same order: input, afterburner, physics,
 * the hyperspace departure, vitals recharge and fuel regeneration.
 */
typedef struct player_frame {
    const Uint8        *keys;
    const nov_keymap   *km; /* held controls honour the player's bindings */
    game_ship          *player;
    nov_player_vitals  *vitals;
    nov_pilot          *pilot;
    nov_combat         *combat;
    nov_world          *world;
    nov_traffic        *traffic;
    const nov_store    *store;
    float               dt;
    nov_calendar       *cal;
    nov_misn_log       *missions;
    nov_escort_fleet   *escorts;
    nov_legal          *legal;
    nov_hyper          *hyper_state;
    hyper_dests        *hyper;
    nov_galaxy         *galaxy;
    const nov_nebu_set *nebulae;
    const nov_nebu    **active_nebu;
    SDL_Renderer       *ren;
    SDL_Texture       **nebu_tex;
    int                *nebu_w;
    int                *nebu_h;
    int                *fire_primary;
    int                *fire_secondary;
    int                *afterburning;
    float              *ab_drain;
    float              *fuel_regen_accum;
    int                *fuel_tenths;
    float              *land_dwell;
    SDL_Texture       **tex;
    int                *last_frame;
} player_frame;

static void update_player(player_frame *pf);

static void draw_stars(SDL_Renderer *ren,
                       const nov_starfield *sf,
                       const nov_disp *disp)
{
    int i;

    if (sf == NULL || !sf->has_sprite || disp == NULL) {
        return;
    }
    /*
     * Blit only. Visibility, position, frame and the murk shade were all
     * computed by the display pass inside the frame, exactly as PE's
     * 0042e590 fills the sprite before the blit walks it.
     */
    for (i = 0; i < NOV_STARFIELD_MAX; i++) {
        SDL_Texture *tex;
        SDL_Rect dst;
        int fr;

        if (!disp[i].visible) {
            continue;
        }
        fr = disp[i].frame;
        if (fr < 0 || fr >= sf->sprite.frame_count) {
            fr = 0;
        }
        tex = frame_texture(ren, (nov_sprite *)&sf->sprite, fr);
        if (tex == NULL) {
            continue;
        }
        SDL_SetTextureColorMod(tex,
                               (Uint8)(disp[i].r * 255 / NOV_DISP_FULL),
                               (Uint8)(disp[i].g * 255 / NOV_DISP_FULL),
                               (Uint8)(disp[i].b * 255 / NOV_DISP_FULL));
        dst.w = sf->sprite.width;
        dst.h = sf->sprite.height;
        dst.x = disp[i].x;
        dst.y = disp[i].y;
        SDL_RenderCopy(ren, tex, NULL, &dst);
        SDL_DestroyTexture(tex);
    }
}

static void stellar_color(const nov_spob *s, Uint8 *r, Uint8 *g, Uint8 *b)
{
    unsigned h = (unsigned)s->graphics * 37u + (unsigned)s->id * 17u;
    if (s->flags1 & NOV_SPOB_STATION) {
        *r = 160;
        *g = 170;
        *b = 190;
        return;
    }
    if (s->flags1 & NOV_SPOB_UNINHABITED) {
        *r = (Uint8)(80 + (h % 40));
        *g = (Uint8)(100 + (h % 50));
        *b = (Uint8)(140 + (h % 60));
        return;
    }
    /* Earth-like default palette variation */
    *r = (Uint8)(40 + (h % 80));
    *g = (Uint8)(90 + (h % 100));
    *b = (Uint8)(50 + (h % 70));
    if (strcmp(s->name, "Earth") == 0) {
        *r = 50;
        *g = 110;
        *b = 180;
    } else if (strcmp(s->name, "Mars") == 0) {
        *r = 180;
        *g = 90;
        *b = 50;
    } else if (strcmp(s->name, "Jupiter") == 0) {
        *r = 200;
        *g = 150;
        *b = 90;
    }
}

static void draw_circle(SDL_Renderer *ren, int cx, int cy, int radius)
{
    int x;
    int y;
    int r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            int d2 = x * x + y * y;
            if (d2 <= r2 && d2 >= (radius - 1) * (radius - 1)) {
                SDL_RenderDrawPoint(ren, cx + x, cy + y);
            }
        }
    }
}

static void fill_circle(SDL_Renderer *ren, int cx, int cy, int radius)
{
    int x;
    int y;
    int r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            if (x * x + y * y <= r2) {
                SDL_RenderDrawPoint(ren, cx + x, cy + y);
            }
        }
    }
}

static void draw_stellars(SDL_Renderer *ren,
                          const nov_world *world,
                          float cam_x,
                          float cam_y,
                          int win_w,
                          int win_h,
                          const nov_stellar *highlight,
                          const nov_stellar *landable,
                          const nov_disp *disp)
{
    int i;
    for (i = 0; i < world->stellar_count; i++) {
        const nov_stellar *st = &world->stellars[i];
        int sx;
        int sy;
        int rad;
        int half_w;
        int half_h;
        Uint8 r, g, b;

        if (!st->valid) {
            continue;
        }
        /* Position and frame came from the display pass (PE 0042cd10). */
        if (disp != NULL && !disp[i].visible) {
            continue;
        }
        sx = (disp != NULL) ? disp[i].x + (st->disp_w > 0 ? st->disp_w : 32) / 2
                            : (int)(st->wx - cam_x);
        sy = (disp != NULL) ? disp[i].y + (st->disp_h > 0 ? st->disp_h : 32) / 2
                            : (int)(st->wy - cam_y);
        rad = (int)(st->radius);
        if (rad < 6) {
            rad = 6;
        }
        half_w = st->disp_w > 0 ? st->disp_w / 2 : rad;
        half_h = st->disp_h > 0 ? st->disp_h / 2 : rad;
        /* Cull if far off-screen */
        if (sx + half_w < -80 || sy + half_h < -80 || sx - half_w > win_w + 80 ||
            sy - half_h > win_h + 80) {
            continue;
        }

        /*
         * PE 0042cd10 picks Type or DeadType by the destroyed state; a
         * stellar whose DeadType differs really does change shape while
         * it is rubble.
         */
        {
        int cur_w = 0;
        int cur_h = 0;
        const nov_sprite *cur =
            nov_stellar_current_sprite(st, &cur_w, &cur_h);

        if (cur != NULL && cur->pixels != NULL) {
            int fr = (disp != NULL) ? disp[i].frame : st->frame;
            SDL_Texture *tex;
            if (fr < 0 || fr >= cur->frame_count) {
                fr = 0;
            }
            tex = frame_texture(ren, (nov_sprite *)cur, fr);
            if (tex != NULL) {
                SDL_Rect dst;
                dst.w = cur_w > 0 ? cur_w : cur->width;
                dst.h = cur_h > 0 ? cur_h : cur->height;
                dst.x = sx - dst.w / 2;
                dst.y = sy - dst.h / 2;
                SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
                SDL_RenderCopy(ren, tex, NULL, &dst);
                SDL_DestroyTexture(tex);
            }
        } else {
            /* Fallback if art missing */
            stellar_color(&st->spob, &r, &g, &b);
            SDL_SetRenderDrawColor(ren, r, g, b, 255);
            {
                int body_r = rad / 2;
                if (body_r < 12) {
                    body_r = 12;
                }
                if (body_r > 48) {
                    body_r = 48;
                }
                fill_circle(ren, sx, sy, body_r);
                draw_circle(ren, sx, sy, body_r);
            }
        }
        }

        /* Land AABB outline (original uses box, not circle). */
        if (st == landable || (st == highlight && nov_spob_can_land(&st->spob))) {
            SDL_Rect box;
            box.x = sx - rad;
            box.y = sy - rad;
            box.w = rad * 2;
            box.h = rad * 2;
            if (st == landable) {
                SDL_SetRenderDrawColor(ren, 80, 255, 120, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 255, 200, 60, 255);
            }
            SDL_RenderDrawRect(ren, &box);
            if (st == landable) {
                box.x -= 2;
                box.y -= 2;
                box.w += 4;
                box.h += 4;
                SDL_RenderDrawRect(ren, &box);
            }
        } else if (st == highlight) {
            SDL_SetRenderDrawColor(ren, 180, 180, 200, 255);
            draw_circle(ren, sx, sy, half_w + 4);
        }
    }
}


static const char *hub_name(int id)
{
    switch (id) {
    case HUB_LEAVE:
        return "Leave";
    case HUB_OUTFIT:
        return "Outfit";
    case HUB_SHIPYARD:
        return "Shipyard";
    case HUB_BAR:
        return "Bar";
    case HUB_MISSIONS:
        return "Missions";
    case HUB_TRADE:
        return "Trade";
    case HUB_RECHARGE:
        return "Recharge";
    default:
        return "?";
    }
}

static void land_build_hub(const nov_spob *spob,
                           int can_recharge,
                           int *hub_ids,
                           int *hub_n)
{
    int n = 0;
    if (spob == NULL || hub_ids == NULL || hub_n == NULL) {
        return;
    }
    /*
     * PE order (draw table in 004a0220, DITL 1000): Leave, Recharge, Trade
     * Center, Outfitter, Shipyard, Mission BBS, Bar. The Mission BBS and
     * Recharge are gated only on the stellar being inhabited — spöb flag
     * 0x0020 marks it uninhabited — while the three shops each have their
     * own flag. Recharge is additionally gated at draw time on having
     * credits and a part-empty tank, which the caller supplies.
     */
    if (!(spob->flags1 & NOV_SPOB_UNINHABITED) && can_recharge) {
        hub_ids[n++] = HUB_RECHARGE;
    }
    if (nov_spob_has_trade(spob)) {
        hub_ids[n++] = HUB_TRADE;
    }
    if (nov_spob_has_outfit(spob)) {
        hub_ids[n++] = HUB_OUTFIT;
    }
    if (nov_spob_has_shipyard(spob)) {
        hub_ids[n++] = HUB_SHIPYARD;
    }
    if (!(spob->flags1 & NOV_SPOB_UNINHABITED)) {
        hub_ids[n++] = HUB_MISSIONS;
    }
    if (nov_spob_has_bar(spob)) {
        hub_ids[n++] = HUB_BAR;
    }
    hub_ids[n++] = HUB_LEAVE;
    *hub_n = n;
}

static void print_desc_preview(const char *label, const char *text)
{
    char buf[280];
    size_t n;
    if (text == NULL || text[0] == '\0') {
        printf("%s: (no description)\n", label);
        return;
    }
    n = strlen(text);
    if (n > 240u) {
        n = 240u;
    }
    memcpy(buf, text, n);
    buf[n] = '\0';
    if (strlen(text) > 240u) {
        snprintf(buf + 237, 4, "...");
    }
    printf("%s: %s\n", label, buf);
}

static int load_landscape_tex(SDL_Renderer *ren,
                              const nov_store *store,
                              nov_i16 pict_id,
                              SDL_Texture **out_tex)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;

    if (out_tex == NULL) {
        return NOV_ERR_ARG;
    }
    if (*out_tex != NULL) {
        SDL_DestroyTexture(*out_tex);
        *out_tex = NULL;
    }
    if (pict_id < 128 || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("pict", &t);
    ref = nov_store_find(store, &t, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    *out_tex = image_texture(ren, &img);
    nov_image_free(&img);
    return *out_tex != NULL ? NOV_OK : NOV_ERR_FORMAT;
}

/*
 * PE main-menu logo/slides: spïn points at a PICT vertical strip
 * (x_tiles=1, y_tiles=N, y_size=frame height). Build one texture per frame.
 */
static int load_pict_strip_frames(SDL_Renderer *ren,
                                  const nov_store *store,
                                  nov_i16 pict_id,
                                  int frame_h,
                                  int max_frames,
                                  SDL_Texture **out_tex,
                                  int *out_n,
                                  int *out_fw,
                                  int *out_fh)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_image img;
    int n;
    int i;

    if (out_tex == NULL || out_n == NULL || ren == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    *out_n = 0;
    if (out_fw) {
        *out_fw = 0;
    }
    if (out_fh) {
        *out_fh = 0;
    }
    if (pict_id < 128 || frame_h <= 0 || max_frames <= 0) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("pict", &t);
    ref = nov_store_find(store, &t, pict_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_pict_decode(&img, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    n = img.height / frame_h;
    if (n < 1) {
        n = 1;
        frame_h = img.height;
    }
    if (n > max_frames) {
        n = max_frames;
    }
    for (i = 0; i < n; i++) {
        nov_image fr;
        int y0 = i * frame_h;
        int row;
        memset(&fr, 0, sizeof(fr));
        fr.width = img.width;
        fr.height = frame_h;
        fr.pixels_size = (size_t)img.width * (size_t)frame_h * 4u;
        fr.pixels = (nov_u8 *)malloc(fr.pixels_size);
        if (fr.pixels == NULL) {
            nov_image_free(&img);
            return NOV_ERR_NOMEM;
        }
        for (row = 0; row < frame_h; row++) {
            memcpy(fr.pixels + (size_t)row * (size_t)img.width * 4u,
                   img.pixels + (size_t)(y0 + row) * (size_t)img.width * 4u,
                   (size_t)img.width * 4u);
        }
        out_tex[i] = image_texture(ren, &fr);
        nov_image_free(&fr);
        if (out_tex[i] == NULL) {
            nov_image_free(&img);
            return NOV_ERR_FORMAT;
        }
    }
    *out_n = n;
    if (out_fw) {
        *out_fw = img.width;
    }
    if (out_fh) {
        *out_fh = frame_h;
    }
    nov_image_free(&img);
    return NOV_OK;
}

static void enter_landed(const nov_stellar *st,
                         const nov_store *store,
                         SDL_Renderer *ren,
                         SDL_Texture **land_tex,
                         int *land_screen,
                         int *hub_ids,
                         int *hub_n,
                         int *hub_sel,
                         nov_player_vitals *vitals,
                         nov_misn_log *missions,
                         nov_pilot *pilot,
                         nov_calendar *cal,
                         int escort_fleet_count,
                         nov_i16 syst_id,
                         nov_misn_offer *misn_offers,
                         int *misn_offer_count,
                         int *misn_offer_sel,
                         int *misn_offer_loc,
                         float *ambient)
{
    nov_desc d;

    if (st == NULL) {
        return;
    }
    *land_screen = LAND_HUB;
    *hub_sel = 0;
    /*
     * PE 00491f30 greys Recharge unless the player has credits and a
     * part-empty tank; a dominated stellar fuels for free, so credits stop
     * mattering there.
     */
    {
        int dominated = nov_pilot_spob_dominated(pilot, st->spob.id);
        int can_recharge = vitals->fuel < vitals->max_fuel &&
                           (dominated || (pilot != NULL && pilot->credits > 0));
        land_build_hub(&st->spob, can_recharge, hub_ids, hub_n);
    }
    /* Caller binds nov_port_ui slots after enter_landed when pui available. */
    /*
     * No free top-up on landing: PE only refuels automatically for a player
     * carrying an auto-refueller (outfit ModType 19), and charges 1 cr per
     * unit even then (FUN_004250f0). Everyone else uses Recharge. Repair is
     * likewise not done here — the PE restores shields and armour on
     * takeoff (00455e10), not on arrival.
     */
    if (pilot != NULL && pilot->has_autorefuel &&
        vitals->fuel < vitals->max_fuel) {
        int want = vitals->max_fuel - vitals->fuel;
        int bought = want < pilot->credits ? want : pilot->credits;
        if (bought > 0) {
            pilot->credits -= bought;
            vitals->fuel += bought;
            printf("  Auto-refueller: %d units for %d cr\n", bought, bought);
        }
    }
    /*
     * Ambient sound (PE 0048e970): CustSndID >= 128 only, and only with the
     * sound preference on. Flags2 0x0010 loops it; otherwise the PE waits
     * 480 + random(480) ticks at 60 Hz, i.e. 8-16 s, between replays.
     */
    if (g_prefs_ambient_snd && st->spob.cust_snd_id >= 128 &&
        ambient != NULL) {
        char tag[32];

        snprintf(tag, sizeof(tag), "snd-%d", (int)st->spob.cust_snd_id);
        (void)nov_sound_play_for(tag,
                                 snd_duration(store, st->spob.cust_snd_id));
        *ambient = (st->spob.flags2 & NOV_SPOB2_LOOP_SOUND) != 0u
                       ? 0.0f
                       : (float)(480 + rand() % 480) / 60.0f;
    } else if (ambient != NULL) {
        *ambient = -1.0f; /* nothing to play here */
    }

    /* PE 00466cb0: landing advances the game date by one day. */
    nov_calendar_add_days(cal, 1);
    /*
     * PE 00466d64 pays every active rank's salary on each day tick,
     * honouring its SalaryCap. Salary can be negative (a standing fee).
     */
    if (pilot != NULL) {
        nov_i32 pay = nov_rank_daily_salary(&ranks, pilot->credits);

        if (pay != 0) {
            pilot->credits += pay;
            if (pilot->credits < 0) {
                pilot->credits = 0;
            }
            printf("  Rank %s: %d cr (credits %d)\n",
                   pay > 0 ? "salary" : "dues", pay, pilot->credits);
        }
        (void)pay_daily_tribute(store, pilot);
        run_cron_day(cal, pilot);
    }
    /*
     * PE 00448670(3): the spaceport dialog itself offers AvailLoc 3
     * missions, separately from the bar and the mission computer.
     */
    if (misn_offers != NULL && misn_offer_count != NULL && pilot != NULL) {
        *misn_offer_loc = NOV_MISN_LOC_SPACEPORT;
        *misn_offer_count = nov_misn_build_offers(
            misn_offers, NOV_MISN_OFFER_MAX, store, st->spob.id,
            NOV_MISN_LOC_SPACEPORT,
            (unsigned)syst_id * 31u + (unsigned)st->spob.id + 7u,
            &pilot->bits, pilot);
        *misn_offer_sel = 0;
        if (*misn_offer_count > 0) {
            printf("  Spaceport offers %d mission(s).\n", *misn_offer_count);
        }
    }

    if (missions != NULL && pilot != NULL) {
        int ncomp = 0;
        nov_misn_world mw;
        nov_misn_world_init(&mw, store, syst_id, st->spob.id, cal);
        mw.ranks = &ranks;
        mw.legal = &legal;
        mw.legal_map = &legal_map;
        int pay = nov_misn_on_land(missions, pilot, escort_fleet_count, &mw,
                                   &ncomp);
        /* pay already applied to pilot->credits inside nov_misn_on_land */
        if (pay > 0) {
            printf("  Mission pay +%d cr (credits %d)\n", pay, pilot->credits);
        }
    }

    printf("Landed on %s (tech %d)%s%s%s\n", st->spob.name,
           (int)st->spob.tech_level, nov_spob_has_bar(&st->spob) ? " [bar]" : "",
           nov_spob_has_outfit(&st->spob) ? " [outfit]" : "",
           nov_spob_has_shipyard(&st->spob) ? " [shipyard]" : "");
    if (nov_desc_load(&d, store, st->spob.id) == NOV_OK) {
        print_desc_preview("  ", d.text);
    }
    if (st->spob.cust_pic_id >= 128) {
        if (load_landscape_tex(ren, store, st->spob.cust_pic_id, land_tex) ==
            NOV_OK) {
            printf("  landscape PICT %d\n", (int)st->spob.cust_pic_id);
        }
    }
    {
        int i;
        printf("  Services:");
        for (i = 0; i < *hub_n; i++) {
            printf(" %s", hub_name(hub_ids[i]));
        }
        printf("\n  ↑↓ select  Enter open  Esc/L leave. Fuel refilled.\n");
    }
}

static void leave_landed(int *mode,
                         const nov_stellar **landed,
                         int *land_screen,
                         SDL_Texture **land_tex,
                         nov_player_vitals *vitals)
{
    /*
     * PE 00455e10 restores shields AND armour to maximum on takeoff,
     * unconditionally and free of charge — there is no repair to buy and
     * no per-point cost anywhere in the binary.
     */
    if (vitals != NULL) {
        vitals->shields = vitals->max_shields;
        vitals->armor = vitals->max_armor;
    }
    *mode = MODE_SPACE;
    *landed = NULL;
    *land_screen = LAND_HUB;
    if (land_tex != NULL && *land_tex != NULL) {
        SDL_DestroyTexture(*land_tex);
        *land_tex = NULL;
    }
    printf("Lifted off.\n");
}

/* Forward: defined with traffic helpers; used by hub Leave. */
static void leave_and_form_escorts(int *mode,
                                   const nov_stellar **landed,
                                   int *land_screen,
                                   SDL_Texture **land_tex,
                                   nov_escort_fleet *fleet,
                                   nov_traffic *traffic,
                                   const nov_store *store,
                                   nov_misn_log *missions,
                                   nov_i16 syst_id,
                                   float px,
                                   float py,
                                   int strict_play,
                                   nov_player_vitals *vitals);

/*
 * PE 00448670(loc): each port dialog runs the offer chain for its own
 * AvailLoc when it opens — trading center 4, shipyard 5, outfitter 6 —
 * and a qualifying mission pops its offer dialog over the shop. Without
 * these three surfaces, 21 campaign missions could never be offered.
 */
static void shop_offers_on_enter(int loc,
                                 int ret_screen,
                                 unsigned seed,
                                 const nov_store *store,
                                 const nov_stellar *st,
                                 nov_pilot *pilot,
                                 nov_misn_offer *offers,
                                 int *count,
                                 int *sel,
                                 int *offer_loc,
                                 int *offer_return,
                                 int *land_screen)
{
    if (offers == NULL || count == NULL || pilot == NULL) {
        return;
    }
    *offer_loc = loc;
    *count = nov_misn_build_offers(offers, NOV_MISN_OFFER_MAX, store,
                                   st->spob.id, loc, seed, &pilot->bits,
                                   pilot);
    *sel = 0;
    if (*count > 0) {
        *offer_return = ret_screen;
        *land_screen = LAND_OFFER;
        printf("Mission offer: %s  (Enter accept  Esc refuse)\n",
               offers[0].def.name);
    }
}

/* Activate a hub service (keyboard Enter or mouse DITL hit). */
static void activate_hub_service(int svc,
                                 int *mode,
                                 const nov_stellar **landed,
                                 int *land_screen,
                                 SDL_Texture **land_tex,
                                 const nov_store *store,
                                 nov_port_outfit_list *outfit_shop,
                                 nov_port_ship_list *ship_shop,
                                 game_ship *player,
                                 nov_pilot *pilot,
                                 nov_misn_offer *misn_offers,
                                 int *misn_offer_count,
                                 int *misn_offer_sel,
                                 int *misn_offer_loc,
                                 int *misn_offer_return,
                                 nov_misn_log *missions,
                                 const nov_world *world,
                                 nov_escort_fleet *fleet,
                                 nov_traffic *traffic,
                                 float player_x,
                                 float player_y,
                                 nov_player_vitals *vitals,
                                 nov_calendar *cal,
                                 int *hub_ids,
                                 int *hub_n)
{
    if (landed == NULL || *landed == NULL) {
        return;
    }
    if (svc == HUB_LEAVE) {
        /* Port Leave must re-form fleet + system traffic (same as Esc/L). */
        leave_and_form_escorts(mode, landed, land_screen, land_tex, fleet,
                               traffic, store, missions,
                               world != NULL ? world->syst.id : 0, player_x,
                               player_y, pilot != NULL ? pilot->strict : 0,
                               vitals);
        return;
    }
    if (svc == HUB_RECHARGE) {
        /*
         * PE 00491f30: deficit = maxFuel - fuel, bought = min(deficit,
         * credits) at 1 credit per unit, and free at a stellar the player
         * has dominated. Partial fills are allowed.
         */
        int dominated =
            nov_pilot_spob_dominated(pilot, (*landed)->spob.id);
        int bought;

        if (vitals == NULL || pilot == NULL ||
            vitals->fuel >= vitals->max_fuel) {
            printf("Fuel tanks already full.\n");
            return;
        }
        bought = nov_port_refuel_units(vitals->fuel, vitals->max_fuel,
                                       pilot->credits, dominated);
        if (!dominated) {
            pilot->credits -= bought;
        }
        vitals->fuel += bought;
        printf("Recharged %d fuel unit(s)%s — %d/%d, credits %d\n", bought,
               dominated ? " (free, you rule this world)" : " at 1 cr each",
               vitals->fuel, vitals->max_fuel, pilot->credits);
        if (hub_ids != NULL && hub_n != NULL) {
            int can = vitals->fuel < vitals->max_fuel &&
                      (dominated || pilot->credits > 0);
            land_build_hub(&(*landed)->spob, can, hub_ids, hub_n);
        }
        return;
    }
    if (svc == HUB_OUTFIT) {
        /* PE: visiting the outfitter costs a further day. */
        nov_calendar_add_days(cal, 1);
        pilot->credits += nov_rank_daily_salary(&ranks, pilot->credits);
        if (pilot->credits < 0) {
            pilot->credits = 0;
        }
        (void)pay_daily_tribute(store, pilot);
        run_cron_day(cal, pilot);
        nov_port_set_day(cal->day);
        if (nov_port_build_outfits_for(outfit_shop, store, &(*landed)->spob, 0,
                                   &pilot->bits,
                                   nov_rank_price_mult(
                                       &ranks, &govts,
                                       (*landed)->spob.government),
                                   pilot) ==
            NOV_OK) {
            *land_screen = LAND_OUTFIT;
            printf("Outfitter: %d items  free mass %d  credits %d\n",
                   outfit_shop->count, pilot->free_mass, pilot->credits);
            printf("  ↑↓ browse  Enter/B buy  Esc back  (clickable later)\n");
        } else {
            printf("Outfitter: nothing in stock.\n");
        }
        shop_offers_on_enter(NOV_MISN_LOC_OUTFIT, *land_screen,
                             (unsigned)world->syst.id * 41u +
                                 (unsigned)(*landed)->spob.id + 13u,
                             store, *landed, pilot, misn_offers,
                             misn_offer_count, misn_offer_sel,
                             misn_offer_loc, misn_offer_return, land_screen);
        return;
    }
    if (svc == HUB_SHIPYARD) {
        /* PE: the shipyard costs four days. */
        {
            int d;

            for (d = 0; d < 4; d++) {
                nov_calendar_add_days(cal, 1);
                pilot->credits +=
                    nov_rank_daily_salary(&ranks, pilot->credits);
                if (pilot->credits < 0) {
                    pilot->credits = 0;
                }
                (void)pay_daily_tribute(store, pilot);
                run_cron_day(cal, pilot);
            }
        }
        nov_port_set_day(cal->day);
        if (nov_port_build_ships(ship_shop, store, &(*landed)->spob,
                                 &pilot->bits,
                                 nov_rank_price_mult(
                                     &ranks, &govts,
                                     (*landed)->spob.government)) == NOV_OK) {
            *land_screen = LAND_SHIPYARD;
            printf("Shipyard: %d hulls  credits %d  trade-in %d\n",
                   ship_shop->count, pilot->credits,
                   nov_port_trade_in_full(&player->cls, pilot, store));
            printf("  ↑↓ browse  Enter/B buy  Esc back\n");
        } else {
            printf("Shipyard: empty lot.\n");
        }
        shop_offers_on_enter(NOV_MISN_LOC_SHIPYARD, *land_screen,
                             (unsigned)world->syst.id * 37u +
                                 (unsigned)(*landed)->spob.id + 5u,
                             store, *landed, pilot, misn_offers,
                             misn_offer_count, misn_offer_sel,
                             misn_offer_loc, misn_offer_return, land_screen);
        return;
    }
    if (svc == HUB_BAR) {
        nov_desc d;
        *land_screen = LAND_BAR;
        printf("Bar on %s.\n", (*landed)->spob.name);
        if (nov_desc_load(&d, store, nov_spob_bar_desc_id((*landed)->spob.id)) ==
            NOV_OK) {
            print_desc_preview("  ", d.text);
        }
        *misn_offer_loc = NOV_MISN_LOC_BAR;
        *misn_offer_count = nov_misn_build_offers(
            misn_offers, NOV_MISN_OFFER_MAX, store, (*landed)->spob.id,
            NOV_MISN_LOC_BAR,
            (unsigned)world->syst.id * 1000u + (unsigned)(*landed)->spob.id,
            &pilot->bits, pilot);
        *misn_offer_sel = 0;
        printf("  Bar jobs: %d  Enter accept  Esc back\n", *misn_offer_count);
        return;
    }
    if (svc == HUB_MISSIONS) {
        *land_screen = LAND_MISSIONS;
        *misn_offer_loc = NOV_MISN_LOC_COMPUTER;
        *misn_offer_count = nov_misn_build_offers(
            misn_offers, NOV_MISN_OFFER_MAX, store, (*landed)->spob.id,
            NOV_MISN_LOC_COMPUTER,
            (unsigned)world->syst.id * 17u + (unsigned)(*landed)->spob.id + 3u,
            &pilot->bits, pilot);
        {
            int nb = nov_misn_build_offers(
                misn_offers + *misn_offer_count,
                NOV_MISN_OFFER_MAX - *misn_offer_count, store, (*landed)->spob.id,
                NOV_MISN_LOC_BAR,
                (unsigned)world->syst.id * 1000u +
                    (unsigned)(*landed)->spob.id,
                &pilot->bits, pilot);
            *misn_offer_count += nb;
        }
        *misn_offer_sel = 0;
        printf("Mission board: %d offers  active %d\n", *misn_offer_count,
               missions->active_count);
        printf("  ↑↓ select  Enter accept  Esc back\n");
        return;
    }
    if (svc == HUB_TRADE) {
        *land_screen = LAND_TRADE;
        printf("Trade Center on %s  cargo free %d/%d\n", (*landed)->spob.name,
               nov_pilot_cargo_free(pilot), pilot->cargo_cap);
        printf("  ↑↓ good  B buy  V sell  Esc done\n");
        shop_offers_on_enter(NOV_MISN_LOC_TRADE, LAND_TRADE,
                             (unsigned)world->syst.id * 13u +
                                 (unsigned)(*landed)->spob.id + 11u,
                             store, *landed, pilot, misn_offers,
                             misn_offer_count, misn_offer_sel,
                             misn_offer_loc, misn_offer_return, land_screen);
    }
}

static void refresh_nebula_tex(SDL_Renderer *ren,
                               const nov_nebu_set *nebulae,
                               const nov_syst *syst,
                               const nov_nebu **active_nebu,
                               SDL_Texture **nebu_tex,
                               int *nebu_w,
                               int *nebu_h)
{
    if (nebu_tex != NULL && *nebu_tex != NULL) {
        SDL_DestroyTexture(*nebu_tex);
        *nebu_tex = NULL;
    }
    if (nebu_w) {
        *nebu_w = 0;
    }
    if (nebu_h) {
        *nebu_h = 0;
    }
    if (active_nebu == NULL || nebulae == NULL || syst == NULL) {
        return;
    }
    *active_nebu = nov_nebu_at(nebulae, syst->galaxy_x, syst->galaxy_y);
    if (*active_nebu != NULL && (*active_nebu)->has_image && ren != NULL) {
        *nebu_tex = image_texture(ren, &(*active_nebu)->image);
        if (*nebu_tex != NULL) {
            if (nebu_w) {
                *nebu_w = (*active_nebu)->image.width;
            }
            if (nebu_h) {
                *nebu_h = (*active_nebu)->image.height;
            }
            printf("System in nebula %d \"%s\" (%dx%d art)\n",
                   (int)(*active_nebu)->id, (*active_nebu)->name,
                   (*active_nebu)->image.width, (*active_nebu)->image.height);
        }
    } else {
        printf("System outside nebulae (stars-only backdrop).\n");
    }
}

/*
 * Hyperspace jump: spend fuel, load destination system, respawn traffic,
 * place ship on the arrival edge facing the system center.
 */
static int do_hyper_jump(game_ship *player,
                         nov_world *world,
                         nov_combat *combat,
                         nov_traffic *traffic,
                         nov_player_vitals *vitals,
                         const nov_store *store,
                         const nov_nebu_set *nebulae,
                         const nov_nebu **active_nebu,
                         SDL_Renderer *ren,
                         SDL_Texture **nebu_tex,
                         int *nebu_w,
                         int *nebu_h,
                         nov_i16 dest_id)
{
    nov_i16 from_gx;
    nov_i16 from_gy;
    nov_i16 from_id;

    if (player == NULL || world == NULL || combat == NULL || traffic == NULL ||
        vitals == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        printf("Hyper: not enough fuel (%d/%d need %d).\n", vitals->fuel,
               vitals->max_fuel, NOV_FUEL_PER_JUMP);
        return NOV_ERR_ARG;
    }

    from_gx = world->syst.galaxy_x;
    from_gy = world->syst.galaxy_y;
    from_id = world->syst.id;

    if (nov_world_load_system(world, store, dest_id) != NOV_OK) {
        printf("Hyper: failed to load system %d.\n", (int)dest_id);
        return NOV_ERR_NOTFOUND;
    }

    vitals->fuel -= NOV_FUEL_PER_JUMP;
    nov_combat_clear_shots(combat);
    nov_traffic_free(traffic);
    nov_traffic_init(traffic);
    place_after_hyper(player, world, from_gx, from_gy);
    refresh_nebula_tex(ren, nebulae, &world->syst, active_nebu, nebu_tex, nebu_w,
                       nebu_h);

    /* Legal standing is per system: adopt the destination's record. */
    printf("Jumped %d → %d \"%s\"  fuel now %d/%d\n", (int)from_id,
           (int)world->syst.id, world->syst.name, vitals->fuel,
           vitals->max_fuel);
    return NOV_OK;
}

/* One day of transit after a successful jump (T2.1). */
static void after_hyper_calendar(nov_misn_log *missions,
                                 nov_calendar *cal,
                                 nov_pilot *pilot,
                                 const nov_store *store,
                                 nov_i16 syst_id)
{
    int nf = 0;
    nov_misn_world mw;
    if (cal == NULL) {
        return;
    }
    nov_misn_world_init(&mw, store, syst_id, 0, cal);
    mw.ranks = &ranks;
    mw.legal = &legal;
    mw.legal_map = &legal_map;
    nov_misn_on_day_pass(missions, 1, pilot, &mw, &nf);
    printf("  calendar day %d\n", cal->day + 1);
}

/* Mission special ships (Bible ShipSyst/Dude) after jump / lift. */
static void respawn_mission_specials(nov_misn_log *missions,
                                    nov_traffic *traffic,
                                    const nov_store *store,
                                    nov_i16 syst_id,
                                    float px,
                                    float py)
{
    if (missions == NULL || traffic == NULL || store == NULL) {
        return;
    }
    nov_misn_clear_specials_flags(missions);
    (void)nov_misn_spawn_specials(missions, traffic, store, syst_id, px, py);
}

/* PE bar hire / escort wingmen re-join after jump (docs/re/escorts.md). */
static void respawn_escorts(nov_escort_fleet *fleet,
                            nov_traffic *traffic,
                            const nov_store *store,
                            float px,
                            float py,
                            int strict_play)
{
    int n;
    if (fleet == NULL || traffic == NULL || store == NULL || fleet->count <= 0) {
        return;
    }
    n = nov_escort_spawn_in_space(fleet, traffic, store, px, py);
    if (n > 0) {
        int k;
        /*
         * PE GetMaxSpeed: player-parented ships get the ×1.5 bonus too
         * (parent == slot 0), gated on strict play (DAT_00596d2f).
         */
        if (!strict_play) {
            for (k = 0; k < NOV_MAX_NPCS; k++) {
                if (traffic->npcs[k].alive && traffic->npcs[k].role == 1) {
                    traffic->npcs[k].speed_mult *= NOV_PLAYER_SPEED_BONUS;
                }
            }
        }
        printf("  escorts: %d wingmen formed up\n", n);
    }
}

/*
 * System NPC traffic (syst dudes). Always free+init first so leave/hyper/menu
 * never stack NPCs on an existing table.
 */
/*
 * PE GoStel: hand every idle NPC a stellar to visit so traffic actually goes
 * somewhere. Called after spawns and as ships finish their business.
 */
static void assign_traffic_destinations(nov_traffic *traffic,
                                       const nov_world *world)
{
    int i;
    int n_stel;
    if (traffic == NULL || world == NULL) {
        return;
    }
    n_stel = world->stellar_count;
    if (n_stel <= 0) {
        return;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_stellar *st;
        if (!nov_traffic_wants_dest(traffic, i)) {
            continue;
        }
        /*
         * PE stellar picker FUN_0040c790 reads the ship government's
         * Flags2 before choosing: 0x0080 prefers a wormhole, 0x0040
         * prefers a hypergate, 0x0020 rules hypergates out entirely, and
         * otherwise an ordinary port is chosen. Ships really do route
         * through gates — they just have to go *through* them on arrival
         * rather than parking on top.
         */
        {
            const nov_govt *g = nov_govt_get(&govts, traffic->npcs[i].gov);
            nov_u16 gf2 = (g != NULL) ? g->flags2 : 0u;
            int want_worm = (gf2 & NOV_GOVT2_PREF_WORMHOLE) != 0u;
            int want_gate = (gf2 & NOV_GOVT2_PREF_GATE) != 0u;
            int no_gate = (gf2 & NOV_GOVT2_NO_HYPERGATE) != 0u;
            int pass;

            /*
             * Random base, not slot arithmetic: the old (i*7+3) start
             * meant each traffic slot always chose the same stellar, so
             * a ship docked at its pick was re-assigned that same berth
             * forever (PE's picker rolls GameRandom).
             */
            int base = rand() % n_stel;

            st = NULL;
            /* Preference first, then anything else the ship may use. */
            for (pass = 0; pass < 2 && st == NULL; pass++) {
                int k;

                for (k = 0; k < n_stel; k++) {
                    const nov_stellar *c =
                        &world->stellars[(base + k) % n_stel];
                    int is_worm;
                    int is_gate;

                    if (!c->valid) {
                        continue;
                    }
                    is_worm = nov_spob_is_wormhole(&c->spob);
                    is_gate = nov_spob_is_hypergate(&c->spob);
                    if (is_gate && no_gate) {
                        continue;
                    }
                    if (pass == 0) {
                        if (!((want_worm && is_worm) ||
                              (want_gate && is_gate))) {
                            continue;
                        }
                    } else if (is_worm && !want_worm) {
                        /* An unpreferred wormhole is never a destination. */
                        continue;
                    }
                    st = c;
                    break;
                }
            }
            if (st == NULL) {
                continue;
            }
        }
        if (nov_traffic_set_dest_spob(traffic, i, st->wx, st->wy,
                                      st->spob.id,
                                      nov_spob_is_transit(&st->spob)) &&
            getenv("NOV_AIDEBUG") != NULL) {
            printf("  [ai] %s → %s (%.0f,%.0f)\n", traffic->npcs[i].name,
                   st->spob.name, (double)st->wx, (double)st->wy);
        }
    }
}

static void respawn_system_traffic(nov_traffic *traffic,
                                   const nov_store *store,
                                   nov_i16 syst_id,
                                   float cx,
                                   float cy)
{
    if (traffic == NULL || store == NULL) {
        return;
    }
    /*
     * Bible AvgShips decides the population (0 = genuinely empty system);
     * pass 0 so nov_traffic reads it from the sÿst instead of a fixed count.
     */
    (void)nov_traffic_refresh_system(traffic, store, syst_id, cx, cy, 0);
}

static void apply_prefs(const nov_prefs *p, SDL_Window *w)
{
    if (p == NULL) {
        return;
    }
    g_prefs_glows = p->engine_glows;
    g_prefs_running_lights = p->running_lights;
    g_prefs_weapon_fx = p->weapon_fx;
    g_prefs_ambient_snd = p->ambient_snd;
    g_prefs_bright = 0.4f + 0.6f * ((float)p->brightness /
                                    (float)NOV_PREFS_BRIGHT_MAX);
    nov_sound_set_volume(p->volume);
    if (w != NULL) {
        (void)SDL_SetWindowFullscreen(
            w, p->windowed ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
    }
}

/*
 * Restore a NOVP blob into live game state (PE open-pilot path
 * MainScreenAction param 1 → 004c9e90 + prepare-universe steps).
 */
static void apply_save_blob(const nov_save_blob *blob,
                            nov_pilot *pilot,
                            game_ship *player,
                            nov_player_vitals *vitals,
                            nov_combat *combat,
                            nov_misn_log *missions,
                            nov_escort_fleet *escorts,
                            nov_calendar *cal,
                            nov_world *world,
                            const nov_store *store,
                            hyper_dests *hyper)
{
    int saved_fuel;
    int deaths;
    int i;

    pilot->credits = blob->credits;
    for (i = 0; i < 6; i++) {
        pilot->cargo[i] = blob->cargo[i];
    }
    pilot->bits = blob->bits;
    pilot->inv_count = blob->inv_count;
    memcpy(pilot->inv, blob->inv, sizeof(pilot->inv));
    *escorts = blob->escorts;
    cal->day = blob->day;
    saved_fuel = blob->fuel;
    deaths = vitals->deaths;
    nov_save_unpack_pilot_meta(blob, pilot);
    nov_save_unpack_missions(blob, missions, store);
    if (blob->ship_id >= 128) {
        (void)game_ship_load(player, store, blob->ship_id);
    }
    (void)nov_port_rebuild_ship(&player->cls, store, player->id, pilot);
    nov_combat_free(combat);
    nov_combat_init(combat);
    (void)nov_combat_load_ship(combat, store, &player->cls);
    nov_player_vitals_init(vitals, &player->cls);
    vitals->fuel = saved_fuel > vitals->max_fuel ? vitals->max_fuel
                                                 : saved_fuel;
    vitals->deaths = deaths;
    if (blob->syst_id >= 128 && blob->syst_id != world->syst.id) {
        (void)nov_world_load_system(world, store, blob->syst_id);
        place_at_first_stellar(player, world);
        hyper_dests_build(hyper, store, &world->syst);
    }
}


/*
 * Start a hyperspace departure. The jump itself is not instantaneous: PE
 * FUN_0044aa70 brakes and aligns the ship, then runs a stretch of up to
 * 50 px per frame for as long as the warp-up sound lasts (about 4.7 s for
 * a default ship). We only validate and arm here; nov_hyper_step drives it
 * and the caller completes the jump when it reports NOV_HYPER_ARRIVED.
 */
/*
 * Can the player jump right now? PE FUN_0045e400 brightens the nav box on
 * exactly this test: clear of the no-jump radius and at least a jump's
 * worth of fuel.
 */
static int hyper_jump_ready(const game_ship *player,
                            const nov_player_vitals *vitals,
                            const nov_world *world,
                            const nov_pilot *pilot,
                            const nov_store *store)
{
    int has_normal = 0;
    int i;

    if (player == NULL || vitals == NULL || world == NULL) {
        return 0;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        return 0;
    }
    for (i = 0; i < world->stellar_count; i++) {
        if (world->stellars[i].valid &&
            (world->stellars[i].spob.flags2 & 0x3000u) == 0u) {
            has_normal = 1;
            break;
        }
    }
    return nov_hyper_clear_of_center(
        player->body.x - world->origin_x, player->body.y - world->origin_y,
        (float)nov_pilot_jump_radius_bonus(pilot, store), has_normal);
}

static int begin_hyper_jump(nov_hyper *h,
                            const game_ship *player,
                            const nov_player_vitals *vitals,
                            const nov_world *world,
                            const nov_pilot *pilot,
                            const nov_store *store,
                            nov_i16 dest_id)
{
    int has_normal = 0;
    int i;
    int moving;
    int has_fast;

    if (h == NULL || player == NULL || vitals == NULL || world == NULL) {
        return NOV_ERR_ARG;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        printf("Insufficient energy for hyperspace jump (%d/%d, need %d).\n",
               vitals->fuel, vitals->max_fuel, NOV_FUEL_PER_JUMP);
        return NOV_ERR_ARG;
    }
    /*
     * The no-jump zone only applies when the system holds a stellar that is
     * not a hypergate or wormhole (PE spob flags2 & 0x3000).
     */
    for (i = 0; i < world->stellar_count; i++) {
        if (world->stellars[i].valid &&
            (world->stellars[i].spob.flags2 & 0x3000u) == 0u) {
            has_normal = 1;
            break;
        }
    }
    if (!nov_hyper_clear_of_center(
            player->body.x - world->origin_x,
            player->body.y - world->origin_y,
            (float)nov_pilot_jump_radius_bonus(pilot, store), has_normal)) {
        printf("Can't initiate hyperspace jump - not yet far enough away "
               "from system center.\n");
        return NOV_ERR_ARG;
    }
    /* PE threshold: rounded per-axis velocity of 2 px per 30 Hz frame. */
    moving = fabsf(player->body.vx) / NOV_TICK_HZ >= 2.0f ||
             fabsf(player->body.vy) / NOV_TICK_HZ >= 2.0f;
    has_fast = nov_hyper_has_fast_jump(player->cls.flags2,
                                       pilot != NULL &&
                                           pilot->has_fastjump);
    nov_hyper_begin(h, dest_id, has_fast, moving);
    printf("Hyperspace jump to system %d engaged.\n", (int)dest_id);
    return NOV_OK;
}

/* Call after leave_landed to re-form escort wing + system traffic. */
static void leave_and_form_escorts(int *mode,
                                   const nov_stellar **landed,
                                   int *land_screen,
                                   SDL_Texture **land_tex,
                                   nov_escort_fleet *fleet,
                                   nov_traffic *traffic,
                                   const nov_store *store,
                                   nov_misn_log *missions,
                                   nov_i16 syst_id,
                                   float px,
                                   float py,
                                   int strict_play,
                                   nov_player_vitals *vitals)
{
    leave_landed(mode, landed, land_screen, land_tex, vitals);
    /* free+init like hyper/menu — do not stack traffic or ghost escorts. */
    respawn_system_traffic(traffic, store, syst_id, px, py);
    respawn_escorts(fleet, traffic, store, px, py, strict_play);
    respawn_mission_specials(missions, traffic, store, syst_id, px, py);
}

/* Full-screen galaxy chart: all systems + nebulae + links from here. */
/* Hollow ring, the PE's system marker (FrameOval over a filled disc). */
static void draw_ring(SDL_Renderer *ren, int cx, int cy, int r)
{
    int i;

    for (i = 0; i < 720; i++) {
        float a = (float)i * (float)(M_PI / 360.0);
        SDL_RenderDrawPoint(ren, cx + (int)(cosf(a) * (float)r),
                            cy + (int)(sinf(a) * (float)r));
    }
}

/*
 * Star map. PE dialog 2000 (docs/re/map.md): a fixed 1:SCALE window onto
 * galaxy space panned by (pan_x, pan_y) — not a fit-to-bounds projection —
 * with hollow rings for systems, links drawn from every known system, a
 * cyan blob on the current one and green corner brackets on the selection.
 */
static void draw_galaxy_full(SDL_Renderer *ren,
                             int win_w,
                             int win_h,
                             const nov_galaxy *gal,
                             const nov_nebu_set *nebs,
                             nov_i16 here_id,
                             const nov_map_state *ms,
                             const nov_syst *here,
                             nov_port_ui *pui,
                             const nov_legal *lg,
                             int (*dominated_here)(nov_i16 syst_id),
                             const nov_govt_table *gt,
                             const nov_misn_log *missions)
{
    SDL_Rect canvas;
    SDL_Rect infobar;
    SDL_Rect panel;
    int framed;
    int cx;
    int cy;
    int i;
    int j;
    int dot_r;
    nov_i16 dest;

    if (gal == NULL || gal->count <= 0 || ms == NULL) {
        return;
    }
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    /*
     * PE dialog 2000: chrome PICT 8509, canvas at DITL item 3, six buttons
     * and two info areas. Without the resource we fall back to the whole
     * window so the map is still usable.
     */
    framed = nov_port_ui_map_frame(
        ren, pui, win_w, win_h, ms->show_borders,
        ms->scale > NOV_MAP_SCALE_MIN, ms->scale < NOV_MAP_SCALE_MAX,
        ms->route_len > 0, &canvas, &infobar, &panel);
    if (!framed) {
        canvas.x = 0;
        canvas.y = 0;
        canvas.w = win_w;
        canvas.h = win_h;
        infobar.w = 0;
        panel.w = 0;
    }
    /* PE centre: left + ((right - left) + 1) >> 1. */
    cx = canvas.x + ((canvas.w + 1) >> 1);
    cy = canvas.y + ((canvas.h + 1) >> 1);
    SDL_RenderSetClipRect(ren, &canvas);
    /* PE picks the bigger dot below the 0.5 "big dots" threshold. */
    dot_r = (ms->scale <= NOV_MAP_SCALE_MIN) ? 5 : 4;
    dest = (here != NULL) ? nov_map_dest_syst(ms, here->hyperlinks) : -1;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    /* Nebulae sit behind everything, in the same transform. */
    if (nebs != NULL) {
        for (i = 0; i < nebs->count; i++) {
            const nov_nebu *n = &nebs->items[i];
            SDL_Rect r;
            int x0;
            int y0;
            int x1;
            int y1;

            nov_map_project(ms, cx, cy, n->x, n->y, &x0, &y0);
            nov_map_project(ms, cx, cy, n->x + n->w, n->y + n->h, &x1, &y1);
            r.x = x0 < x1 ? x0 : x1;
            r.y = y0 < y1 ? y0 : y1;
            r.w = x1 > x0 ? x1 - x0 : x0 - x1;
            r.h = y1 > y0 ? y1 - y0 : y0 - y1;
            if (r.w < 2 || r.h < 2) {
                continue;
            }
            /*
             * Bible: nëbu XPos/YPos/XSize/YSize are map coordinates, and
             * the PE stretches the picture into that rect under the same
             * transform. The set already carries the best size variant.
             */
            if (n->has_image) {
                SDL_Texture *nt = image_texture(ren, &n->image);

                if (nt != NULL) {
                    SDL_SetTextureBlendMode(nt, SDL_BLENDMODE_BLEND);
                    SDL_SetTextureAlphaMod(nt, 150);
                    SDL_RenderCopy(ren, nt, NULL, &r);
                    SDL_DestroyTexture(nt);
                    continue;
                }
            }
            SDL_SetRenderDrawColor(ren, 40, 20, 70, 90);
            SDL_RenderFillRect(ren, &r);
        }
    }

    /*
     * Political boundaries (PE FUN_004aa070 via the Show Borders toggle).
     * Every known, explored, landable system whose government contributes
     * splats a disc of nov_map_border_radius; each raster cell takes the
     * colour of whichever government has the most influence over it.
     */
    if (ms->show_borders && gt != NULL) {
        int cells_w = (canvas.w + NOV_MAP_BORDER_CELL - 1) /
                      NOV_MAP_BORDER_CELL;
        int cells_h = (canvas.h + NOV_MAP_BORDER_CELL - 1) /
                      NOV_MAP_BORDER_CELL;
        /* Two parallel byte planes, exactly as PE keeps them. */
        static unsigned char slot_govt[512 * 512 * NOV_MAP_BORDER_SLOTS];
        static unsigned char slot_w[512 * 512 * NOV_MAP_BORDER_SLOTS];

        if (cells_w > 512) {
            cells_w = 512;
        }
        if (cells_h > 512) {
            cells_h = 512;
        }
        memset(slot_w, 0,
               (size_t)cells_w * (size_t)cells_h * NOV_MAP_BORDER_SLOTS);
        memset(slot_govt, 0,
               (size_t)cells_w * (size_t)cells_h * NOV_MAP_BORDER_SLOTS);

        for (i = 0; i < gal->count; i++) {
            const nov_govt *g;
            float r;
            int r2;
            int sx;
            int sy;
            int c0;
            int c1;
            int rr0;
            int rr1;
            int ccx;
            int ccy;

            if (!gal->sys[i].visited || !gal->sys[i].landable ||
                gal->sys[i].govt < 0) {
                continue;
            }
            g = nov_govt_get(gt, gal->sys[i].govt);
            if (g == NULL || (g->flags2 & NOV_GOVT2_NO_BORDER) != 0u) {
                continue;
            }
            r = nov_map_border_radius(ms->scale, g->flags2);
            r2 = (int)r * (int)r;
            nov_map_project(ms, cx, cy, gal->sys[i].gx, gal->sys[i].gy, &sx,
                            &sy);
            c0 = (sx - (int)r - canvas.x) / NOV_MAP_BORDER_CELL;
            c1 = (sx + (int)r - canvas.x) / NOV_MAP_BORDER_CELL;
            rr0 = (sy - (int)r - canvas.y) / NOV_MAP_BORDER_CELL;
            rr1 = (sy + (int)r - canvas.y) / NOV_MAP_BORDER_CELL;
            if (c0 < 0) {
                c0 = 0;
            }
            if (rr0 < 0) {
                rr0 = 0;
            }
            if (c1 >= cells_w) {
                c1 = cells_w - 1;
            }
            if (rr1 >= cells_h) {
                rr1 = cells_h - 1;
            }
            for (ccy = rr0; ccy <= rr1; ccy++) {
                for (ccx = c0; ccx <= c1; ccx++) {
                    int dx = canvas.x + ccx * NOV_MAP_BORDER_CELL - sx;
                    int dy = canvas.y + ccy * NOV_MAP_BORDER_CELL - sy;
                    int w = nov_map_border_weight(dx * dx + dy * dy, r2,
                                                  ms->scale, g->flags2);
                    int base;
                    int sl;
                    int placed = 0;

                    if (w <= 0) {
                        continue;
                    }
                    base = (ccy * cells_w + ccx) * NOV_MAP_BORDER_SLOTS;
                    /*
                     * PE merges into the first slot holding an ALLIED
                     * government, keeping whichever weight is larger; only
                     * if none is allied does it take a free slot. That is
                     * what keeps an alliance drawn as one territory
                     * instead of a patchwork.
                     */
                    for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                        if (slot_w[base + sl] == 0) {
                            continue;
                        }
                        if (!nov_govt_allied(gt, (nov_i16)gal->sys[i].govt,
                                             (nov_i16)slot_govt[base + sl])) {
                            continue;
                        }
                        if (w > (int)slot_w[base + sl]) {
                            slot_w[base + sl] = (unsigned char)w;
                            slot_govt[base + sl] =
                                (unsigned char)gal->sys[i].govt;
                        }
                        placed = 1;
                        break;
                    }
                    if (placed) {
                        continue;
                    }
                    for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                        if (slot_w[base + sl] == 0) {
                            slot_w[base + sl] = (unsigned char)w;
                            slot_govt[base + sl] =
                                (unsigned char)gal->sys[i].govt;
                            break;
                        }
                    }
                }
            }
        }
        /* Paint each cell from its strongest slot, scaled by that weight. */
        for (j = 0; j < cells_w * cells_h; j++) {
            const nov_govt *g;
            SDL_Rect cell;
            int base = j * NOV_MAP_BORDER_SLOTS;
            int best = -1;
            int sl;
            float f;

            for (sl = 0; sl < NOV_MAP_BORDER_SLOTS; sl++) {
                if (slot_w[base + sl] != 0 &&
                    (best < 0 || slot_w[base + sl] > slot_w[base + best])) {
                    best = sl;
                }
            }
            if (best < 0) {
                continue;
            }
            g = nov_govt_get(gt, (nov_i16)slot_govt[base + best]);
            if (g == NULL) {
                continue;
            }
            f = nov_map_border_shade((int)slot_w[base + best]);
            cell.x = canvas.x + (j % cells_w) * NOV_MAP_BORDER_CELL;
            cell.y = canvas.y + (j / cells_w) * NOV_MAP_BORDER_CELL;
            cell.w = NOV_MAP_BORDER_CELL;
            cell.h = NOV_MAP_BORDER_CELL;
            SDL_SetRenderDrawColor(
                ren, (Uint8)((float)((g->color >> 16) & 0xffu) * f),
                (Uint8)((float)((g->color >> 8) & 0xffu) * f),
                (Uint8)((float)(g->color & 0xffu) * f), 255);
            SDL_RenderFillRect(ren, &cell);
        }
    }

    /*
     * Links from every known system, de-duplicated by only drawing a pair
     * once (from the lower index). PE draws these in 30% grey, with the
     * selected destination's link picked out in green.
     */
    for (i = 0; i < gal->count; i++) {
        int ax;
        int ay;

        if (!gal->sys[i].visited) {
            continue;
        }
        nov_map_project(ms, cx, cy, gal->sys[i].gx, gal->sys[i].gy, &ax, &ay);
        for (j = 0; j < gal->sys[i].link_count; j++) {
            int di = nov_galaxy_find(gal, gal->sys[i].links[j]);
            int bx;
            int by;
            int is_dest;

            if (di < 0 || (di < i && gal->sys[di].visited)) {
                continue; /* already drawn from the other end */
            }
            nov_map_project(ms, cx, cy, gal->sys[di].gx, gal->sys[di].gy,
                            &bx, &by);
            is_dest = (dest >= 0 && gal->sys[i].id == here_id &&
                       gal->sys[di].id == dest);
            if (ms->gate_mode) {
                /* PE draws every link near-black in gate mode. */
                SDL_SetRenderDrawColor(ren, 24, 24, 24, 255);
            } else if (is_dest) {
                SDL_SetRenderDrawColor(ren, 60, 200, 90, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 77, 77, 77, 255);
            }
            SDL_RenderDrawLine(ren, ax, ay, bx, by);
        }
    }

    /* Gate targets: a line from here to each, the selection picked out. */
    if (ms->gate_mode && here != NULL) {
        int hx;
        int hy;
        int gi2;

        nov_map_project(ms, cx, cy, here->galaxy_x, here->galaxy_y, &hx,
                        &hy);
        for (gi2 = 0; gi2 < ms->gate_count; gi2++) {
            int di = nov_galaxy_find(gal, ms->gate_dests[gi2]);
            int tx;
            int ty;

            if (di < 0) {
                continue;
            }
            nov_map_project(ms, cx, cy, gal->sys[di].gx, gal->sys[di].gy,
                            &tx, &ty);
            if (ms->nav_index == ms->gate_dests[gi2]) {
                SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 0, 220, 255, 255);
            }
            SDL_RenderDrawLine(ren, hx, hy, tx, ty);
        }
    }

    for (i = 0; i < gal->count; i++) {
        const nov_galaxy_sys *s = &gal->sys[i];
        int sx;
        int sy;

        nov_map_project(ms, cx, cy, s->gx, s->gy, &sx, &sy);
        if (sx < canvas.x - 20 || sy < canvas.y - 20 ||
            sx > canvas.x + canvas.w + 20 ||
            sy > canvas.y + canvas.h + 20) {
            continue;
        }
        /*
         * PE FUN_00466260, in its order: unexplored dark grey, nothing
         * landable light grey, a stellar you have dominated bright green,
         * a negative legal record red, otherwise orange. The blue
         * "cannot land here" shade additionally needs per-govt MinStatus,
         * which is not surfaced on the map yet.
         */
        if (!s->visited) {
            SDL_SetRenderDrawColor(ren, 64, 64, 64, 255);
        } else if (!s->landable) {
            SDL_SetRenderDrawColor(ren, 192, 192, 192, 255);
        } else if (dominated_here != NULL && dominated_here(s->id)) {
            SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
        } else if (lg != NULL && s->min_status != -32767 &&
                   nov_legal_get(lg, s->id) < s->min_status) {
            /* Every landable stellar here would refuse you clearance. */
            SDL_SetRenderDrawColor(ren, 0, 0, 255, 255);
        } else if (lg != NULL && nov_legal_get(lg, s->id) < 0) {
            SDL_SetRenderDrawColor(ren, 255, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(ren, 255, 102, 0, 255);
        }
        draw_ring(ren, sx, sy, dot_r);

        /* The current system carries a small cyan blob inside the ring. */
        if (s->id == here_id) {
            SDL_Rect b;

            b.w = 4;
            b.h = 4;
            b.x = sx - 2;
            b.y = sy - 2;
            SDL_SetRenderDrawColor(ren, 0, 255, 255, 255);
            SDL_RenderFillRect(ren, &b);
        }
        /* The selection gets four green corner brackets. */
        if (s->id == ms->selected) {
            int k = dot_r + 4;
            int t = 3;

            SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
            SDL_RenderDrawLine(ren, sx - k, sy - k, sx - k + t, sy - k);
            SDL_RenderDrawLine(ren, sx - k, sy - k, sx - k, sy - k + t);
            SDL_RenderDrawLine(ren, sx + k, sy - k, sx + k - t, sy - k);
            SDL_RenderDrawLine(ren, sx + k, sy - k, sx + k, sy - k + t);
            SDL_RenderDrawLine(ren, sx - k, sy + k, sx - k + t, sy + k);
            SDL_RenderDrawLine(ren, sx - k, sy + k, sx - k, sy + k - t);
            SDL_RenderDrawLine(ren, sx + k, sy + k, sx + k - t, sy + k);
            SDL_RenderDrawLine(ren, sx + k, sy + k, sx + k, sy + k - t);
        }
        /*
         * Mission destinations. PE draws cicn 15000 at the dot's upper
         * left and 15001 at its upper right; we have no cicn decoder, so
         * the markers are drawn as glyphs in those two corners. Which
         * systems get marked is the part that matters and is exact.
         */
        if (missions != NULL && s->visited) {
            int mi;
            int travel = 0;
            int ret = 0;

            for (mi = 0; mi < NOV_MISN_ACTIVE_MAX; mi++) {
                const nov_misn_active *a = &missions->active[mi];

                if (!a->used) {
                    continue;
                }
                if (a->travel_spob >= 0 &&
                    map_spob_syst(gal, a->travel_spob) == s->id) {
                    travel = 1;
                }
                if (a->return_spob >= 0 &&
                    map_spob_syst(gal, a->return_spob) == s->id) {
                    ret = 1;
                }
            }
            if (travel) {
                SDL_Rect mk;

                mk.x = sx - dot_r - 4;
                mk.y = sy - dot_r - 4;
                mk.w = 3;
                mk.h = 3;
                SDL_SetRenderDrawColor(ren, 255, 230, 60, 255);
                SDL_RenderFillRect(ren, &mk);
            }
            if (ret) {
                SDL_Rect mk;

                mk.x = sx + dot_r + 1;
                mk.y = sy - dot_r - 4;
                mk.w = 3;
                mk.h = 3;
                SDL_SetRenderDrawColor(ren, 120, 200, 255, 255);
                SDL_RenderFillRect(ren, &mk);
            }
        }

        /* Names only when zoomed in, or on the selection. */
        if (s->visited &&
            (nov_map_names_visible(ms) || s->id == ms->selected)) {
            SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
            nov_font_draw(ren, sx + 7, sy + 4, s->name, 1);
        }
    }

    SDL_RenderSetClipRect(ren, NULL);

    /* Right panel: the selected system's details (DITL item 6). */
    if (panel.w > 8) {
        int ty = panel.y + 6;
        char line[128];

        SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
        nov_font_draw(ren, panel.x + 6, ty,
                      ms->selected >= 0 ? map_syst_name(gal, ms->selected)
                                         : "No selection",
                      2);
        ty += 22;
        SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
        if (here != NULL && ms->selected == here->id) {
            nov_font_draw(ren, panel.x + 6, ty, "You are here", 1);
            ty += 14;
        }
        snprintf(line, sizeof(line), "Zoom  %.0f%%",
                 nov_map_zoom_percent(ms));
        nov_font_draw(ren, panel.x + 6, ty, line, 1);
        ty += 14;
        snprintf(line, sizeof(line), "Destination");
        nov_font_draw(ren, panel.x + 6, ty, line, 1);
        ty += 12;
        SDL_SetRenderDrawColor(ren, 210, 220, 240, 255);
        nov_font_draw(ren, panel.x + 6, ty,
                      dest >= 0 ? map_syst_name(gal, dest) : "None", 1);
        ty += 18;
        if (ms->route_len > 0) {
            SDL_SetRenderDrawColor(ren, 60, 200, 90, 255);
            snprintf(line, sizeof(line), "Route  %d hop%s", ms->route_len,
                     ms->route_len == 1 ? "" : "s");
            nov_font_draw(ren, panel.x + 6, ty, line, 1);
        }
    }

    /* Bottom bar: the keys, since we have no mouse-over readout yet. */
    if (infobar.w > 8 && ms->gate_mode) {
        SDL_SetRenderDrawColor(ren, 220, 230, 255, 255);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 8,
                      " - Please select a hypergate destination - ", 2);
    } else if (infobar.w > 8) {
        SDL_SetRenderDrawColor(ren, 150, 165, 195, 255);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 8,
                      "Tab destination   +/- zoom   arrows pan   "
                      "click select   shift-click route", 1);
        nov_font_draw(ren, infobar.x + 8, infobar.y + 24,
                      "b borders   c clear route   f find   Esc close", 1);
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

static void update_player(player_frame *pf)
{
    const Uint8 *keys = pf->keys;
    const nov_keymap *km = pf->km;
    game_ship *player = pf->player;
    nov_player_vitals *vitals = pf->vitals;
    nov_pilot *pilot = pf->pilot;
    nov_combat *combat = pf->combat;
    nov_world *world = pf->world;
    nov_traffic *traffic = pf->traffic;
    const nov_store *store = pf->store;
    float dt = pf->dt;
    nov_calendar *cal = pf->cal;
    nov_misn_log *missions = pf->missions;
    nov_escort_fleet *escorts = pf->escorts;
    nov_legal *lg = pf->legal;
    nov_hyper *hyper_state = pf->hyper_state;
    hyper_dests *hyper = pf->hyper;
    nov_galaxy *galaxy = pf->galaxy;
    const nov_nebu_set *nebulae = pf->nebulae;
    const nov_nebu **active_nebu = pf->active_nebu;
    SDL_Renderer *ren = pf->ren;
    SDL_Texture **nebu_tex = pf->nebu_tex;
    int *nebu_w = pf->nebu_w;
    int *nebu_h = pf->nebu_h;
    int *fire_primary = pf->fire_primary;
    int *fire_secondary = pf->fire_secondary;
    int *afterburning = pf->afterburning;
    float *ab_drain = pf->ab_drain;
    float *fuel_regen_accum = pf->fuel_regen_accum;
    int *fuel_tenths = pf->fuel_tenths;
    float *land_dwell = pf->land_dwell;
    SDL_Texture **tex = pf->tex;
    int *last_frame = pf->last_frame;

            keys = SDL_GetKeyboardState(NULL);
            player->body.turn = 0;
            player->body.thrust = 0;
            /*
             * Held controls go through the binding table (nov_keys), so a
             * remap in the Key Settings dialog actually takes effect —
             * these are read as scancodes rather than through the event
             * switch, so they need looking up rather than canonicalising.
             * The arrow keys stay as fixed alternates alongside them.
             */
            if (keys[SDL_SCANCODE_LEFT] || held(keys, km, NOV_KEY_LEFT)) {
                player->body.turn -= 1;
            }
            if (keys[SDL_SCANCODE_RIGHT] || held(keys, km, NOV_KEY_RIGHT)) {
                player->body.turn += 1;
            }
            if (keys[SDL_SCANCODE_UP] || held(keys, km, NOV_KEY_THRUST)) {
                player->body.thrust += 1;
            }
            if (keys[SDL_SCANCODE_DOWN] || held(keys, km, NOV_KEY_REVERSE)) {
                player->body.thrust -= 1;
            }
            /* Hold-to-fire for primary/secondary. */
            if (held(keys, km, NOV_KEY_FIRE)) {
                (*fire_primary) = 1;
            }
            if (held(keys, km, NOV_KEY_SECONDARY) ||
                keys[SDL_SCANCODE_RSHIFT] || keys[SDL_SCANCODE_X]) {
                (*fire_secondary) = 1;
            }
            /*
             * PE 0044c92e: with a jump running, the turn keys are not read
             * at all — the steer override owns the heading for the whole
             * departure. Thrust likewise: phase 1 does its own retro-burn.
             */
            if (hyper_state->active) {
                player->body.turn = 0;
                player->body.thrust = 0;
            }

            /*
             * Afterburner (docs/re/afterburner.md): Tab held + burner outfit
             * + fuel ≥ one tick of drain → thrust target ×1.8, drain
             * ModVal units/sec. PE gates on hyper spin-up / control loss;
             * engine equivalent is MODE_SPACE-only input.
             */
            (*afterburning) = 0;
            if (held(keys, km, NOV_KEY_AFTERBURNER) &&
                player->body.thrust > 0) {
                int ab_rate = nov_pilot_afterburn_rate(pilot, store);
                if (ab_rate > 0 && (float)vitals->fuel >= (float)ab_rate * dt) {
                    (*afterburning) = 1;
                    (*ab_drain) += (float)ab_rate * dt;
                    while ((*ab_drain) >= 1.0f && vitals->fuel > 0) {
                        vitals->fuel -= 1;
                        (*ab_drain) -= 1.0f;
                    }
                }
            }
            /*
             * Ionization bleeds off at the hull's Deionize rate (plus any
             * ModType 39 dissipator) and, while it lasts, leaves the ship
             * "nearly immobilized" — the same factor NPCs get.
             */
            /*
             * Bible ModType 39 adds deionization on the same 100-per-point
             * scale, and 40 adds ionization capacity. Folded in each frame
             * so a refit takes effect immediately.
             */
            vitals->ionize_max =
                (int)player->cls.ionize_max + pilot->ion_capacity;
            vitals->deionize =
                (player->cls.deionize > 0 ? (int)player->cls.deionize : 100) +
                pilot->ion_dissipate;
            vitals->ion = nov_ion_decay(vitals->ion, vitals->deionize, dt);
            /* PE GetMaxSpeed: player ×1.5 (strict play off), AB ×1.8 on top. */
            nov_body_step_boost(&player->body, &player->cls, dt,
                                NOV_PLAYER_SPEED_BONUS *
                                    ((*afterburning) ? NOV_AFTERBURN_SPEED_MULT
                                                  : 1.0f) *
                                    nov_ion_mobility(vitals->ion,
                                                     vitals->ionize_max));
            nov_body_wrap(&player->body, world->width, world->height);
            /*
             * Hyperspace departure. PE FUN_0044aa70 runs this alongside the
             * normal physics: braking and alignment first, then a stretch
             * that advances the POSITION by up to 50 px/frame until the
             * warp-up sound ends. Being disabled kills a running jump.
             */
            if (hyper_state->active) {
                if (!vitals->alive) {
                    nov_hyper_cancel(hyper_state);
                    printf("Hyperspace jump aborted.\n");
                } else {
                    float ms = 0.0f;
                    float ac = 0.0f;
                    float tr = 0.0f;
                    float dest_head;
                    nov_hyper_status hs;
                    nov_i16 dst = hyper_state->dest_id;
                    float gx = 0.0f;
                    float gy = 0.0f;

                    nov_ship_motion_params(&player->cls, &ms, &ac, &tr);
                    ms *= NOV_PLAYER_SPEED_BONUS;
                    {
                        int gi = nov_galaxy_find(galaxy, dst);
                        if (gi >= 0) {
                            gx = (float)galaxy->sys[gi].gx;
                            gy = (float)galaxy->sys[gi].gy;
                        }
                    }
                    dest_head = nov_hyper_map_heading(
                        (float)world->syst.galaxy_x,
                        (float)world->syst.galaxy_y, gx, gy);
                    hs = nov_hyper_step(hyper_state, &player->body, dt,
                                        dest_head,
                                        nov_hyper_jump_speed(player->cls.flags),
                                        ms, ac, tr,
                                        nov_hyper_has_fast_jump(
                                            player->cls.flags2,
                                            pilot->has_fastjump));
                    if (hs == NOV_HYPER_ARRIVED) {
                        nov_hyper_cancel(hyper_state);
                        if (do_hyper_jump(player, world, combat, traffic,
                                          vitals, store, nebulae,
                                          active_nebu, ren, nebu_tex,
                                          nebu_w, nebu_h, dst) == NOV_OK) {
                            after_hyper_calendar(missions, cal, pilot,
                                                 store, world->syst.id);
                            pilot->legal =
                                nov_legal_get(lg, world->syst.id);
                            respawn_system_traffic(traffic, store,
                                                   world->syst.id,
                                                   player->body.x,
                                                   player->body.y);
                            respawn_escorts(escorts, traffic, store,
                                            player->body.x, player->body.y,
                                            pilot->strict);
                            respawn_mission_specials(missions, traffic,
                                                     store, world->syst.id,
                                                     player->body.x,
                                                     player->body.y);
                            nov_galaxy_visit(galaxy, world->syst.id);
                            /*
                             * Bible ModType 32 "multi-jump": "number of
                             * extra jumps to perform when the user
                             * initiates a hyperspace jump". Consume one
                             * of the allowance; the main loop chains
                             * straight into the next hop while any
                             * remain and a course is still plotted.
                             */
                            if (g_multi_jump_left > 0) {
                                g_multi_jump_left--;
                            }
                            /* Reinforcement state is per system. */
                            g_reinforce_cooldown = 0.0f;
                            g_reinforce_blocked = 0;
                            /* ModType 16 keeps the chart current. */
                            if (pilot->map_jumps > 0) {
                                (void)nov_galaxy_reveal(galaxy,
                                                        world->syst.id,
                                                        pilot->map_jumps);
                            }
                            /*
                             * Bible shïp Mass: a jump takes 1, 2 or 3 days
                             * by hull mass, adjusted by oütf ModType 22
                             * and never under one. Each day runs the full
                             * daily tick.
                             */
                            {
                                int jd = nov_ship_jump_days(
                                    (int)player->cls.mass,
                                    pilot->hyper_speed_mod);
                                int k;

                                for (k = 0; k < jd; k++) {
                                    nov_calendar_add_days(cal, 1);
                                    pilot->credits += nov_rank_daily_salary(
                                        &ranks, pilot->credits);
                                    if (pilot->credits < 0) {
                                        pilot->credits = 0;
                                    }
                                    (void)pay_daily_tribute(store, pilot);
                                    run_cron_day(cal, pilot);
                                }
                                printf("  jump took %d day%s\n", jd,
                                       jd == 1 ? "" : "s");
                            }
                            /*
                             * Consume this hop so the next J continues the
                             * plotted course instead of stopping here.
                             */
                            (void)nov_map_route_arrive(&map, world->syst.id,
                                                       world->syst.hyperlinks);
                            hyper_dests_build(hyper, store, &world->syst);
                            (*land_dwell) = 0.0f;
                            if (*tex != NULL) {
                                SDL_DestroyTexture(*tex);
                                *tex = NULL;
                            }
                            (*last_frame) = -1;
                        }
                    }
                }
            }
            nov_player_vitals_recharge(vitals, &player->cls, dt);
            /* PE GetFuelRegen 00463b30: scoop hull / ramscoop outfits. */
            {
                float fr =
                    nov_pilot_fuel_regen_rate(pilot, store, &player->cls);
                if (fr > 0.0f && vitals->fuel < vitals->max_fuel) {
                    (*fuel_regen_accum) += fr * dt;
                    while ((*fuel_regen_accum) >= 1.0f &&
                           vitals->fuel < vitals->max_fuel) {
                        vitals->fuel += 1;
                        (*fuel_regen_accum) -= 1.0f;
                    }
                }
            }
            (void)nov_world_land_update(world, player->body.x, player->body.y,
                                        player->body.vx, player->body.vy, dt,
                                        land_dwell);

            /*
             * Player turrets aim at the nearest hostile (Bible Guidance
             * 3/4/7/8/9/10); fixed guns keep firing along the nose.
             */
            {
                float aim_bearing = 0.0f;
                int aim_have = 0;
                int ti = nov_traffic_nearest_hostile(traffic, -1, NULL);
                if (ti >= 0) {
                    float adx = traffic->npcs[ti].body.x - player->body.x;
                    float ady = traffic->npcs[ti].body.y - player->body.y;
                    aim_bearing = atan2f(adx, -ady) * (float)(180.0 / M_PI);
                    aim_have = 1;
                }
                /* Bible AmmoType: stores come from the pilot's inventory. */
                {
                    int wi;
                    for (wi = 0; wi < NOV_SHIP_MAX_WEAPONS; wi++) {
                        if (!combat->weapons[wi].loaded) {
                            continue;
                        }
                        nov_combat_set_ammo(
                            combat, wi,
                            nov_pilot_ammo_for_weapon(
                                pilot, store, &combat->weapons[wi].def));
                    }
                }
                if ((*fire_primary) && combat->primary >= 0) {
                    int pre = nov_combat_get_ammo(combat, combat->primary);
                    if (nov_combat_fire_aimed(
                            combat, &player->cls, &player->shan, combat->primary,
                            player->body.x, player->body.y,
                            player->body.heading_deg, player->body.vx,
                            player->body.vy, NOV_TEAM_PLAYER, aim_bearing,
                            aim_have) > 0) {
                        int post =
                            nov_combat_get_ammo(combat, combat->primary);
                        play_weapon_sound(combat, combat->primary);
                        (*fuel_tenths) += nov_combat_fuel_cost_tenths(
                            combat, combat->primary);
                        /* PE spends rounds from the owned ammo outfit. */
                        if (pre > 0 && post >= 0 && post < pre) {
                            (void)nov_pilot_consume_ammo(
                                pilot, store,
                                &combat->weapons[combat->primary].def,
                                pre - post);
                        }
                    }
                }
                if ((*fire_secondary) && combat->secondary >= 0) {
                    int pre = nov_combat_get_ammo(combat, combat->secondary);
                    if (nov_combat_fire_aimed(
                            combat, &player->cls, &player->shan,
                            combat->secondary, player->body.x, player->body.y,
                            player->body.heading_deg, player->body.vx,
                            player->body.vy, NOV_TEAM_PLAYER, aim_bearing,
                            aim_have) > 0) {
                        int post =
                            nov_combat_get_ammo(combat, combat->secondary);
                        play_weapon_sound(combat, combat->secondary);
                        (*fuel_tenths) += nov_combat_fuel_cost_tenths(
                            combat, combat->secondary);
                        if (pre > 0 && post >= 0 && post < pre) {
                            (void)nov_pilot_consume_ammo(
                                pilot, store,
                                &combat->weapons[combat->secondary].def,
                                pre - post);
                        }
                    }
                }
                /*
                 * AmmoType <= -1000 burns fuel per shot
                 * (abs(AmmoType+1000)/10 units).
                 */
                while ((*fuel_tenths) >= 10 && vitals->fuel > 0) {
                    vitals->fuel--;
                    (*fuel_tenths) -= 10;
                }
            }
            (*fire_primary) = 0;
            (*fire_secondary) = 0;

}

int main(int argc, char **argv)
{
    const char *root = "EV Nova";
    /*
     * The hull shown before a pilot is chosen. Taken from the scenario's
     * default chär below, so it matches what a new pilot actually flies;
     * this used to be a hardcoded 133 (Starbridge), which is why the
     * pre-pilot view showed a ship the player would never get. -1 until
     * the chär is read, and only overridden by the --ship argument.
     */
    nov_i16 start_id = -1;
    nov_i16 ship_override = -1; /* --ship, also applied to a new pilot */
    nov_i16 syst_id = 130; /* Sol */
    nov_store store;
    nov_world world;
    nov_combat combat;
    nov_traffic traffic;
    nov_player_vitals vitals;
    nov_nebu_set nebulae;
    hyper_dests hyper;
    nov_galaxy galaxy;
    nov_hyper hyper_state;
    static nov_asteroid_field roids;
    /*
     * PE's display state, filled by the updater pass inside the frame and
     * consumed by the blit. One array per object kind, matching the
     * per-kind updaters at slots 3 and 16-22.
     */
    static nov_disp disp_stellar[NOV_WORLD_MAX_STELLARS];
    static nov_disp disp_roid[NOV_ROID_MAX];
    static nov_disp disp_star[NOV_STARFIELD_MAX];
    static nov_disp disp_ship[NOV_MAX_NPCS];
    nov_i16 roid_syst = -1;
    /*
     * FPS readout (PE GameLoop 00417600, toggled by DAT_0073548d): count
     * frames and every 0x78 ticks report frames * 60 / elapsed. Strings are
     * STR# 2002 idx 282 "Calculating FPS..." and 283 "fps".
     */
    int fps_show = 0;
    int fps_frames = 0;
    Uint32 fps_since = 0;
    nov_dialog map_find_dlg;
    int map_find_open = 0;
    char map_find_text[64];
    static nov_starfield starfield;
    float star_prev_x = 0.0f;
    float star_prev_y = 0.0f;
    nov_i16 star_syst = -1;
    nov_misn_log missions;
    nov_misn_offer misn_offers[NOV_MISN_OFFER_MAX];
    int misn_offer_count = 0;
    int misn_offer_sel = 0;
    int misn_offer_loc = NOV_MISN_LOC_COMPUTER;
    (void)misn_offer_loc;
    nov_calendar cal;
    nov_escort_fleet escorts;
    nov_pilot pilot;
    nov_port_outfit_list outfit_shop;
    nov_port_ship_list ship_shop;
    const nov_nebu *active_nebu = NULL;
    game_ship player;
    SDL_Window *win = NULL;
    SDL_Renderer *ren = NULL;
    SDL_Texture *tex = NULL;
    SDL_Texture *nebu_tex = NULL;
    SDL_Texture *land_tex = NULL;
    nov_status_bar sbar;
    nov_port_ui pui;
    int nebu_w = 0;
    int nebu_h = 0;
    int last_frame = -1;
    int scale = 1; /* Original draws 1:1 world pixels (BaseXSize). */
    int mode = MODE_MENU; /* PE main screen before space (FUN_00486880) */
    int menu_sel = 0;     /* NOV_MENU_* 0..5 — PE params */
    int menu_pilot_loaded = 0; /* PE DAT_00596d28 */
    int menu_confirm_new = 0;  /* PE New confirm after pilot loaded */
    int menu_phase = 0; /* 0=splash PICT 131, 1=main screen (PE boot order) */
    /*
     * PE main-screen modals (00486ed0): 1=prefs (DLOG 4003 / 00488650),
     * 2=about (00486120), 3=new pilot (0048a7e0), 4=open pilot
     * (004c9e90 file dialog), 5=confirm (ALRT STR# 140).
     */
    int menu_overlay = 0;
    nov_dialog menu_dlg;
    nov_prefs prefs;
    nov_ditl prefs_ditl;
    int prefs_ditl_ok = 0;
    /* Key Settings overlay (5): DITL 4002, plus the row awaiting a key. */
    nov_ditl keys_ditl;
    int keys_ditl_ok = 0;
    int keys_armed = -1;
    /*
     * Development-only keys (ship cycling, teleport). The original has no
     * such controls, so they stay off unless NOV_DEBUG is set.
     */
    const int debug_keys = getenv("NOV_DEBUG") != NULL;
    nov_keymap keys_backup;
    char newp_name[32];
    char newp_ship[32];
    char newp_file[48]; /* PE FUN_00497900 file-name entry */
    int newp_gender = 1;
    int newp_strict = 0;
    /* Active pilot file (Pilots/<name>); F5/F9 stick to it (PE behavior). */
    char pilot_file[80];
    /* Captain Hector (flag-gated): prefs "hector" or NOV_HECTOR env. */
    int hector_on = 0;
    float hector_accum = 0.0f;
    float bomb_accum = 0.0f;
    int base_ship_strength = 1; /* shïp 128 Strength (CalcAIOdds scale) */
    /* Pending hail mission offer (PE 00442510 accept/decline). */
    nov_misn pending_misn;
    nov_i16 pending_misn_id = -1;
    int escort_hail_npc = -1; /* escort awaiting a dismissal order */
    int open_sel = 0;
    char open_names[16][64];
    int open_count = 0;
    int confirm_kind = 0; /* 1=new pilot over existing, 2=quit */
    char confirm_msg[256];
    int menu_dlg_action = NOV_DLG_ACT_NONE;
    int keys_injected = 0;
    Uint32 menu_splash_until = 0;
    SDL_Texture *menu_title_tex = NULL;
    SDL_Texture *menu_splash_tex = NULL;
    int menu_title_w = 0;
    int menu_title_h = 0;
    int menu_splash_w = 0;
    int menu_splash_h = 0;
    nov_menu_btn_rect menu_btns[6];
    /* PE spïn 600–605 → rleD main-menu button sprites (2 frames each). */
    nov_sprite menu_btn_sp[6];
    SDL_Texture *menu_btn_tex[6][2]; /* [btn][frame] idle/selected */
    int menu_btn_sizes[6][2];
    int menu_btn_loaded = 0;
    /* PE spïn 606 logo + 608–610 slides (PICT strips) + cölr layout. */
    nov_menu_colr_layout menu_colr;
    nov_menu_anim menu_anim;
    SDL_Texture *menu_logo_tex[16];
    int menu_logo_n = 0;
    int menu_logo_cw = 0;
    int menu_logo_ch = 0;
    SDL_Texture *menu_slide_tex[3][16];
    int menu_slide_n[3];
    int menu_slide_cw[3];
    int menu_slide_ch[3];
    /*
     * PE spïn 607 rollover panel: a fixed-position icon display (cölr
     * +0xe4), frame i = full icon art for button i (DNA-person, up-arrow
     * figure, …), last frame = neutral glyphs shown when nothing is
     * hovered. Cross-faded by level/32 — not a per-button glow overlay.
     */
    nov_sprite menu_roll_sp;
    SDL_Texture *menu_roll_tex[16];
    int menu_roll_n = 0;
    int menu_roll_cw = 0;
    int menu_roll_ch = 0;
    nov_menu_hover menu_hover;
    nov_menu_xform menu_xf;
    int menu_pressed = -1; /* button held by mouse (PE MainScreenClickTrack) */
    int menu_press_off = 0; /* held but dragged off all buttons (snd 601) */
    int menu_kb_nav = 0;    /* arrows drive rollover; mouse motion clears */
    char menu_pnl_lbl[7][48]; /* STR# 2002 labels 251/255/256/278/279/254/252 */
    char menu_pnl_nopilot[128]; /* STR# 2002 idx 0x114 no-pilot notice */
    /*
     * PE pilot-panel ship thumbnail: target picture PICT 3000+idx
     * (FUN_004aeda0 table DAT_00596d44), drawn additively (QuickDraw
     * addOver) centered on art cx, top at cy+280 (004873b0).
     */
    int land_screen = LAND_HUB;
    float land_dwell = 0.0f;
    /* Ambient spaceport sound: replay timer in seconds, <= 0 means play. */
    float ambient_timer = 0.0f;
    int map_links_only = 1;
    int hub_ids[HUB_MAX];
    int hub_n = 0;
    int hub_sel = 0;
    int trade_sel = 0;
    int running = 1;
    int rc = 0;
    int i;
    int fire_primary = 0;
    int fire_secondary = 0;
    int afterburning = 0;
    float ab_drain = 0.0f;
    float fuel_regen_accum = 0.0f; /* PE GetFuelRegen (scoop/ramscoop) */
    int fuel_tenths = 0;
    float traffic_arrival_accum = 0.0f;
    Uint32 prev_ticks;
    char title[320];
    const nov_stellar *landed = NULL;

    for (i = 1; i < argc; i++) {
        if ((strcmp(argv[i], "--ship") == 0 || strcmp(argv[i], "-s") == 0) &&
            i + 1 < argc) {
            start_id = (nov_i16)atoi(argv[++i]);
            ship_override = start_id;
        } else if (strcmp(argv[i], "--system") == 0 && i + 1 < argc) {
            syst_id = (nov_i16)atoi(argv[++i]);
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            fprintf(stderr,
                    "Usage: %s [game-dir] [--ship ID] [--system ID]\n"
                    "  Arrows/WASD  turn & thrust (down = flip & brake)\n"
                    "  Tab          afterburner (needs burner outfit + fuel)\n"
                    "  Space        fire primary\n"
                    "  X / LShift   fire secondary\n"
                    "  L            land (green box) / lift off\n"
                    "  H            hyperspace map (↑↓ select, J jump)\n"
                    "  Landed:      ↑↓ menu  Enter open/buy  V sell  Esc back\n"
                    "  R            reset near first stellar (+ full fuel)\n"
                    "  , / .        prev / next ship (or cycle hyper dest)\n"
                    "  [/]          zoom\n"
                    "  A            abort active mission (landed)\n"
                    "  Q / Esc      quit / close hyper / lift off\n"
                    "Default system 130 = Sol. Land refuels. Start 75k cr.\n"
                    "Nebula samples: 155 Obatta, 271 Holpa, 288 Kipa.\n",
                    argv[0]);
            return 0;
        } else if (argv[i][0] != '-') {
            root = argv[i];
        }
    }

    memset(&player, 0, sizeof(player));
    nov_store_init(&store);
    nov_world_init(&world);
    nov_combat_init(&combat);
    nov_traffic_init(&traffic);
    nov_nebu_set_init(&nebulae);
    hyper_dests_clear(&hyper);
    nov_galaxy_init(&galaxy);
    nov_misn_log_init(&missions);
    nov_calendar_init(&cal);
    nov_escort_init(&escorts);
    memset(&outfit_shop, 0, sizeof(outfit_shop));
    memset(&ship_shop, 0, sizeof(ship_shop));
    memset(&pilot, 0, sizeof(pilot));
    memset(&vitals, 0, sizeof(vitals));
    memset(&sbar, 0, sizeof(sbar));
    memset(&pui, 0, sizeof(pui));
    {
        int zi;
        for (zi = 0; zi < NOV_DITL_MAX_ITEMS; zi++) {
            pui.item_hub[zi] = -1;
        }
    }

    if (nov_store_load_game_dir(&store, root) != NOV_OK) {
        fprintf(stderr, "Failed to load Nova data from \"%s\"\n", root);
        nov_store_free(&store);
        return 1;
    }
    printf("Loaded %zu resources from %zu archives\n", store.ref_count,
           store.file_count);

    (void)nov_nebu_set_load(&nebulae, &store);
    (void)nov_galaxy_load(&galaxy, &store);

    /*
     * PE's loader emits these while building its tables; they are how
     * plug-in authors find broken references. Quiet on a clean scenario.
     */
    {
        int nw = nov_validate_run(&store, NULL, NULL);

        if (nw > 0) {
            printf("  scenario: %d data warning(s)\n", nw);
        }
    }
    /*
     * PE registers named profiler slots and brackets each phase of the
     * frame with Begin/End (0046fde0 / 0046fe20 / 0046fe80). Same slots,
     * same nesting.
     */
    nov_profile_reset();
    nov_profile_register(0, "GameLoop");
    nov_profile_register(1, "FrameSimUpdate");
    nov_profile_register(2, "UpdatePlayer");
    nov_profile_register(3, "Traffic");
    nov_profile_register(4, "Display");
    nov_rank_table_init(&ranks);
    {
        int nr = nov_rank_table_load(&ranks, &store);
        printf("  ränks: %d loaded\n", nr);
    }
    {
        int nc = nov_cron_load(&crons, &store);
        printf("  cröns: %d timed events\n", nc);
    }
    {
        int nf = nov_flet_load(&flets, &store);
        printf("  flëts: %d fleets\n", nf);
    }
    nov_map_init(&map);
    nov_asteroid_field_init(&roids);
    map_find_text[0] = '\0';
    memset(&map_find_dlg, 0, sizeof(map_find_dlg));
    nov_hyper_init(&hyper_state);
    nov_starfield_init(&starfield);
    if (nov_starfield_load(&starfield, &store) != NOV_OK) {
        printf("  starfield: spïn %d unavailable\n", NOV_STARFIELD_SPIN);
    } else {
        printf("  starfield: spïn %d → %dx%d × %d frames\n",
               NOV_STARFIELD_SPIN, starfield.sprite.width,
               starfield.sprite.height, starfield.sprite.frame_count);
    }
    if (nov_world_load_system(&world, &store, syst_id) != NOV_OK) {
        fprintf(stderr, "Could not load system %d\n", (int)syst_id);
        nov_galaxy_free(&galaxy);
    nov_starfield_free(&starfield);
    nov_asteroid_field_free(&roids);
    nov_nebu_set_free(&nebulae);
        nov_store_free(&store);
        return 1;
    }

    /* Nebula texture created after SDL renderer is ready. */
    active_nebu =
        nov_nebu_at(&nebulae, world.syst.galaxy_x, world.syst.galaxy_y);
    if (active_nebu != NULL && active_nebu->has_image) {
        printf("System in nebula %d \"%s\" (%dx%d art)\n", (int)active_nebu->id,
               active_nebu->name, active_nebu->image.width,
               active_nebu->image.height);
    } else {
        printf("System outside nebulae (stars-only backdrop).\n");
    }
    hyper_dests_build(&hyper, &store, &world.syst);
    nov_galaxy_visit(&galaxy, world.syst.id);
    printf("Hyperlinks from %s: %d destination(s)\n", world.syst.name,
           hyper.count);

    if (start_id < 128) {
        /* The scenario's own starting hull, not a hardcoded one. */
        nov_char sc;

        if (nov_char_default(&sc, &store) == NOV_OK) {
            start_id = (nov_i16)(128 + sc.ship_index);
        } else {
            start_id = 128;
        }
    }
    if (game_ship_load(&player, &store, start_id) != NOV_OK) {
        fprintf(stderr, "Could not load ship %d\n", (int)start_id);
        nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
        nov_store_free(&store);
        return 1;
    }
    place_at_first_stellar(&player, &world);
    (void)nov_combat_load_ship(&combat, &store, &player.cls);
    nov_player_vitals_init(&vitals, &player.cls);
    nov_pilot_init(&pilot, &player.cls, 0);
    nov_pilot_seed_stock(&pilot, &store, &player.cls);
    {
        float hx = (float)(player.shan.base_x_size > 0 ? player.shan.base_x_size
                                                       : 32);
        float hy = (float)(player.shan.base_y_size > 0 ? player.shan.base_y_size
                                                       : 32);
        vitals.radius = (hx < hy ? hx : hy) * 0.40f;
        if (vitals.radius < 10.0f) {
            vitals.radius = 10.0f;
        }
    }
    printf("Pilot starts with %d credits.\n", pilot.credits);

    (void)nov_sound_init(); /* PE "loading sounds" MVP — docs/re/audio.md */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        game_ship_clear(&player);
        nov_store_free(&store);
        return 1;
    }

    win = SDL_CreateWindow("novengine", SDL_WINDOWPOS_CENTERED,
                           SDL_WINDOWPOS_CENTERED, 1024, 768,
                           SDL_WINDOW_RESIZABLE);
    if (win == NULL) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        rc = 1;
        goto done;
    }
    ren = SDL_CreateRenderer(win, -1,
                             SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (ren == NULL) {
        ren = SDL_CreateRenderer(win, -1, 0);
    }
    if (ren == NULL) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        rc = 1;
        goto done;
    }

    if (active_nebu != NULL && active_nebu->has_image) {
        nebu_tex = image_texture(ren, &active_nebu->image);
        if (nebu_tex != NULL) {
            nebu_w = active_nebu->image.width;
            nebu_h = active_nebu->image.height;
        }
    }

    if (nov_status_bar_load(&sbar, ren, &store, 128) != NOV_OK) {
        fprintf(stderr, "Warning: status bar (ïntf/PICT) failed to load\n");
    }
    if (nov_port_ui_load_all(&pui, ren, &store) != NOV_OK) {
        fprintf(stderr, "Warning: port DITL/PICT dialogs failed to load\n");
    }

    printf("Main screen (PE FUN_00486ed0): N=New O/C=Open Q=Quit E=Resume "
           "P=Prefs A=About.\n");
    printf("In space: Space fire, L land, H hyper, S brake, W engines.\n");
    printf("Port UI: PE DLOG+DITL+PICT chrome; mouse + keyboard.\n");
    /* PE FUN_004aaf60 splash PICT 131 then FUN_00488380 title 8000. */
    memset(&menu_colr, 0, sizeof(menu_colr));
    memset(&menu_anim, 0, sizeof(menu_anim));
    memset(menu_logo_tex, 0, sizeof(menu_logo_tex));
    memset(menu_slide_tex, 0, sizeof(menu_slide_tex));
    memset(menu_slide_n, 0, sizeof(menu_slide_n));
    if (load_landscape_tex(ren, &store, (nov_i16)NOV_MENU_PICT_SPLASH,
                           &menu_splash_tex) == NOV_OK &&
        menu_splash_tex != NULL) {
        SDL_QueryTexture(menu_splash_tex, NULL, NULL, &menu_splash_w,
                         &menu_splash_h);
        printf("  splash PICT %d (%dx%d)\n", NOV_MENU_PICT_SPLASH, menu_splash_w,
               menu_splash_h);
        menu_phase = 0;
        menu_splash_until = SDL_GetTicks() + 1500u; /* brief PE splash */
    } else {
        printf("  splash PICT %d not loaded — skip to main screen\n",
               NOV_MENU_PICT_SPLASH);
        menu_phase = 1;
        menu_splash_until = 0;
    }
    if (load_landscape_tex(ren, &store, (nov_i16)NOV_MENU_PICT_TITLE,
                           &menu_title_tex) == NOV_OK &&
        menu_title_tex != NULL) {
        SDL_QueryTexture(menu_title_tex, NULL, NULL, &menu_title_w,
                         &menu_title_h);
        printf("  main screen title PICT %d (%dx%d)\n", NOV_MENU_PICT_TITLE,
               menu_title_w, menu_title_h);
    } else {
        printf("  title PICT %d not loaded (text menu fallback)\n",
               NOV_MENU_PICT_TITLE);
    }
    /* PE cölr 128 button/logo/slide positions (FUN_004bd3c0). */
    if (nov_menu_colr_load(&menu_colr, &store) == NOV_OK) {
        printf("  cölr %d layout: btn0=(%d,%d) logo=(%d,%d) slide0=(%d,%d)\n",
               NOV_MENU_COLR_ID, menu_colr.btn_x[0], menu_colr.btn_y[0],
               menu_colr.logo_x, menu_colr.logo_y, menu_colr.slide_x[0],
               menu_colr.slide_y[0]);
    } else {
        printf("  cölr %d not loaded — fallback button layout\n",
               NOV_MENU_COLR_ID);
    }
    /* PE spïn 600–605 main menu buttons (Bible + FUN_004ad960), not port 7500. */
    {
        int bi;
        memset(menu_btn_sp, 0, sizeof(menu_btn_sp));
        memset(menu_btn_tex, 0, sizeof(menu_btn_tex));
        menu_btn_loaded = 0;
        for (bi = 0; bi < NOV_MENU_SPIN_BTN_COUNT; bi++) {
            nov_menu_spin spn;
            menu_btn_sizes[bi][0] = 0;
            menu_btn_sizes[bi][1] = 0;
            if (nov_menu_spin_load(&spn, &store,
                                  (nov_i16)(NOV_MENU_SPIN_BTN0 + bi)) !=
                NOV_OK) {
                continue;
            }
            menu_btn_sizes[bi][0] = spn.x_size > 0 ? spn.x_size : 100;
            menu_btn_sizes[bi][1] = spn.y_size > 0 ? spn.y_size : 60;
            if (load_glow_sprite(&store, spn.sprites_id, &menu_btn_sp[bi], NULL,
                                 NULL) == NOV_OK) {
                int fr;
                int nfr = menu_btn_sp[bi].frame_count;
                if (nfr > 2) {
                    nfr = 2;
                }
                for (fr = 0; fr < nfr; fr++) {
                    menu_btn_tex[bi][fr] =
                        frame_texture(ren, &menu_btn_sp[bi], fr);
                }
                if (menu_btn_tex[bi][0] != NULL) {
                    menu_btn_loaded++;
                    printf("  main menu button spin %d → rle %d (%dx%d, %d fr)\n",
                           NOV_MENU_SPIN_BTN0 + bi, (int)spn.sprites_id,
                           menu_btn_sizes[bi][0], menu_btn_sizes[bi][1],
                           menu_btn_sp[bi].frame_count);
                }
            }
        }
        if (menu_btn_loaded < NOV_MENU_SPIN_BTN_COUNT) {
            printf("  main menu buttons: %d/%d PE spins loaded\n",
                   menu_btn_loaded, NOV_MENU_SPIN_BTN_COUNT);
        }
    }
    /* PE spïn 606 logo + 608–610 slides (FUN_0048bc90 PICT strips). */
    {
        nov_menu_spin lsp;
        int slide_max[3] = {1, 1, 1};
        int logo_max = 1;
        int si;
        if (nov_menu_spin_load(&lsp, &store, (nov_i16)NOV_MENU_SPIN_LOGO) ==
                NOV_OK &&
            lsp.sprites_id > 0 && lsp.y_size > 0) {
            logo_max = lsp.y_tiles > 0 ? lsp.y_tiles : 1;
            if (load_pict_strip_frames(ren, &store, lsp.sprites_id, lsp.y_size,
                                       16, menu_logo_tex, &menu_logo_n,
                                       &menu_logo_cw, &menu_logo_ch) ==
                NOV_OK) {
                logo_max = menu_logo_n > 0 ? menu_logo_n : logo_max;
                printf("  logo spin %d → PICT %d (%dx%d × %d fr)\n",
                       NOV_MENU_SPIN_LOGO, (int)lsp.sprites_id, menu_logo_cw,
                       menu_logo_ch, menu_logo_n);
            }
        }
        for (si = 0; si < NOV_MENU_SPIN_SLIDE_COUNT; si++) {
            nov_menu_spin ssp;
            if (nov_menu_spin_load(
                    &ssp, &store,
                    (nov_i16)(NOV_MENU_SPIN_SLIDE0 + si)) != NOV_OK) {
                continue;
            }
            slide_max[si] = ssp.y_tiles > 0 ? ssp.y_tiles : 1;
            if (ssp.sprites_id > 0 && ssp.y_size > 0 &&
                load_pict_strip_frames(ren, &store, ssp.sprites_id, ssp.y_size,
                                       16, menu_slide_tex[si], &menu_slide_n[si],
                                       &menu_slide_cw[si],
                                       &menu_slide_ch[si]) == NOV_OK) {
                slide_max[si] =
                    menu_slide_n[si] > 0 ? menu_slide_n[si] : slide_max[si];
                printf("  slide spin %d → PICT %d (%dx%d × %d fr)\n",
                       NOV_MENU_SPIN_SLIDE0 + si, (int)ssp.sprites_id,
                       menu_slide_cw[si], menu_slide_ch[si], menu_slide_n[si]);
            }
        }
        nov_menu_anim_init(&menu_anim, slide_max, logo_max);
    }
    /* PE spïn 607 rollover glow (rlëD 8020/8021, 7 fr; MainScreenRolloverDraw). */
    {
        nov_menu_spin rsp;
        memset(&menu_roll_sp, 0, sizeof(menu_roll_sp));
        memset(menu_roll_tex, 0, sizeof(menu_roll_tex));
        if (nov_menu_spin_load(&rsp, &store,
                               (nov_i16)NOV_MENU_SPIN_ROLLOVER) == NOV_OK &&
            load_glow_sprite(&store, rsp.sprites_id, &menu_roll_sp, NULL,
                             NULL) == NOV_OK) {
            int fr;
            menu_roll_n = menu_roll_sp.frame_count;
            if (menu_roll_n > 16) {
                menu_roll_n = 16;
            }
            for (fr = 0; fr < menu_roll_n; fr++) {
                menu_roll_tex[fr] = frame_texture(ren, &menu_roll_sp, fr);
            }
            menu_roll_cw = rsp.x_size > 0 ? rsp.x_size : 136;
            menu_roll_ch = rsp.y_size > 0 ? rsp.y_size : 98;
            printf("  rollover spin %d → rle %d (%dx%d × %d fr)\n",
                   NOV_MENU_SPIN_ROLLOVER, (int)rsp.sprites_id, menu_roll_cw,
                   menu_roll_ch, menu_roll_n);
        }
    }
    nov_menu_hover_init(&menu_hover, menu_roll_n > 0 ? menu_roll_n - 1 : 0, 0);
    /* PE prefs dialog: DLOG/DITL 4003 layout + saved settings. */
    memset(&menu_dlg, 0, sizeof(menu_dlg));
    (void)nov_prefs_load(&prefs, root);
    prefs_ditl_ok = (nov_ditl_load(&prefs_ditl, &store, 4003) == NOV_OK &&
                     prefs_ditl.count > 0);
    keys_ditl_ok = (nov_ditl_load(&keys_ditl, &store, 4002) == NOV_OK &&
                    keys_ditl.count > 0);
    apply_prefs(&prefs, win);
    /* Governments drive FOF, MaxOdds retreats and legal records. */
    nov_govt_table_init(&govts);
    /* Per-system legal records seeded from each govt's InitialRec. */
    (void)nov_legal_map_load(&legal_map, &store);
    if (nov_govt_table_load(&govts, &store) == NOV_OK) {
        const nov_govt *g0 = nov_govt_get(&govts, 128);
        nov_legal_init(&legal, &legal_map, &govts);
        printf("  govts: %d loaded%s%s; legal map %d systems\n", govts.count,
               g0 != NULL ? ", 128=" : "", g0 != NULL ? g0->name : "",
               legal_map.count);
    }
    /*
     * PE CalcAIOdds player term scales rating by shïp 128 Strength × 6400
     * (DAT_005912a4 + 0xc with no index = class slot 0).
     */
    {
        nov_type t_ship;
        const nov_res_ref *sref;
        base_ship_strength = 1;
        (void)nov_type_parse("ship", &t_ship);
        sref = nov_store_find(&store, &t_ship, 128);
        if (sref != NULL) {
            nov_u32 blen = 0;
            const nov_u8 *bd = nov_store_data(&store, sref, &blen);
            nov_ship_class scls;
            if (bd != NULL &&
                nov_ship_parse(&scls, 128, sref->name, bd, blen) == NOV_OK &&
                scls.strength > 0) {
                base_ship_strength = scls.strength;
            }
        }
    }
    printf("  prefs: DITL 4003 %s, volume %d, brightness %d\n",
           prefs_ditl_ok ? "loaded" : "absent (grid layout)", prefs.volume,
           prefs.brightness);
    hector_on = prefs.hector != 0 || getenv("NOV_HECTOR") != NULL;
    if (hector_on) {
        printf("  Captain Hector is on patrol. Pay your shareware fee!\n");
    }
    /* PE MainScreenCompose pilot-panel labels (STR# 2002, 1-based). */
    {
        static const int ids[7] = {251, 255, 256, 278, 279, 254, 252};
        int li;
        for (li = 0; li < 7; li++) {
            (void)nov_strl_get_one(&store, 2002, ids[li], menu_pnl_lbl[li],
                                   sizeof(menu_pnl_lbl[li]));
        }
        /* 0x114 "no pilot" notice, shown centered when none is loaded. */
        if (nov_strl_get_one(&store, 2002, 0x114, menu_pnl_nopilot,
                             sizeof(menu_pnl_nopilot)) != NOV_OK) {
            menu_pnl_nopilot[0] = '\0';
        }
    }
    snprintf(pilot_file, sizeof(pilot_file), "%s", NOV_MENU_SAVE_SLOT);
    {
        char boot_names[16][64];
        int boot_saves = scan_pilot_files(root, boot_names, 16);
        if (boot_saves > 0) {
            menu_sel = NOV_MENU_OPEN; /* highlight Open when saves exist */
            printf("  %d pilot file(s) in Pilots/ — Open available.\n",
                   boot_saves);
        } else {
            menu_sel = NOV_MENU_NEW;
            printf("  No save yet — choose New Pilot.\n");
        }
    }
    menu_pilot_loaded = 0;
    menu_confirm_new = 0;
    menu_overlay = 0;
    /* Traffic spawns when leaving menu into space (not at boot). */
    prev_ticks = SDL_GetTicks();

    while (running) {
        SDL_Event ev;
        Uint32 now;
        float dt;
        int frames_per;

        nov_profile_begin(0); /* GameLoop */
        int frame;
        int win_w = 1024;
        int win_h = 768;
        float cam_x;
        float cam_y;
        float near_dist = 0.0f;
        const nov_stellar *nearest;
        const nov_stellar *land_tgt;
        const nov_stellar *land_near;

        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                running = 0;
            } else if (ev.type == SDL_MOUSEBUTTONDOWN &&
                       ev.button.button == SDL_BUTTON_LEFT) {
                /*
                 * Star map: buttons first, then a click on the canvas
                 * selects the nearest system within the PE's 20x20 hit box.
                 * Shift-click appends to the route instead.
                 */
                if (mode == MODE_MAP && map_find_open) {
                    int ox;
                    int oy;
                    int hit;

                    dialog_origin(&map_find_dlg, win_w, win_h, &ox, &oy);
                    hit = nov_dialog_hit(&map_find_dlg, ev.button.x - ox,
                                         ev.button.y - oy);
                    if (hit >= 0) {
                        int act = nov_dialog_click(&map_find_dlg, hit,
                                                   ev.button.x - ox,
                                                   ev.button.y - oy,
                                                   DLG_LIST_ROW_H);
                        if (act == NOV_DLG_ACT_OK) {
                            map_find_apply(&map, &galaxy, map_find_text,
                                           world.syst.hyperlinks);
                            map_find_open = 0;
                            SDL_StopTextInput();
                        } else if (act == NOV_DLG_ACT_CANCEL) {
                            map_find_open = 0;
                            SDL_StopTextInput();
                        }
                    }
                    continue;
                }
                if (mode == MODE_MAP) {
                    int mx = ev.button.x;
                    int my = ev.button.y;
                    int item = nov_port_dlg_hit(&pui.map, mx, my);
                    int handled = 1;

                    switch (item) {
                    case NOV_MAP_ITEM_DONE:
                        if (map.gate_mode) {
                            /*
                             * PE: nav mode 4 with a destination teleports
                             * through the gate; anything else just closes.
                             */
                            nov_i16 gdst =
                                (map.nav_mode == NOV_NAV_HYPERGATE)
                                    ? (nov_i16)map.nav_index
                                    : (nov_i16)-1;

                            nov_map_gate_end(&map);
                            mode = MODE_SPACE;
                            if (gdst >= 0 &&
                                do_hyper_jump(&player, &world, &combat,
                                              &traffic, &vitals, &store,
                                              &nebulae, &active_nebu, ren,
                                              &nebu_tex, &nebu_w, &nebu_h,
                                              gdst) == NOV_OK) {
                                after_hyper_calendar(&missions, &cal, &pilot,
                                                     &store, world.syst.id);
                                pilot.legal =
                                    nov_legal_get(&legal, world.syst.id);
                                respawn_system_traffic(&traffic, &store,
                                                       world.syst.id,
                                                       player.body.x,
                                                       player.body.y);
                                respawn_escorts(&escorts, &traffic, &store,
                                                player.body.x, player.body.y,
                                                pilot.strict);
                                nov_galaxy_visit(&galaxy, world.syst.id);
                                hyper_dests_build(&hyper, &store,
                                                  &world.syst);
                                land_dwell = 0.0f;
                            }
                            break;
                        }
                        nov_map_route_commit(&map, world.syst.hyperlinks);
                        mode = MODE_SPACE;
                        break;
                    case NOV_MAP_ITEM_ZOOM_IN:
                        (void)nov_map_zoom_in(&map);
                        break;
                    case NOV_MAP_ITEM_ZOOM_OUT:
                        (void)nov_map_zoom_out(&map);
                        break;
                    case NOV_MAP_ITEM_BORDERS:
                        map.show_borders = !map.show_borders;
                        break;
                    case NOV_MAP_ITEM_CLEAR_ROUTE:
                        if (map.route_len > 0) {
                            nov_map_route_clear(&map);
                            printf("Route cleared.\n");
                        }
                        break;
                    case NOV_MAP_ITEM_FIND:
                        build_map_find_dialog(&map_find_dlg, map_find_text,
                                              sizeof(map_find_text));
                        map_find_open = 1;
                        SDL_StartTextInput();
                        break;
                    default:
                        handled = 0;
                        break;
                    }
                    if (!handled) {
                        SDL_Rect canvas;
                        int cx;
                        int cy;
                        int best = -1;
                        int best_d = 0;
                        int gi;

                        nov_port_dlg_item_rect(&pui.map, NOV_MAP_ITEM_CANVAS,
                                               &canvas);
                        if (canvas.w <= 1) {
                            canvas.x = 0;
                            canvas.y = 0;
                            canvas.w = win_w;
                            canvas.h = win_h;
                        }
                        cx = canvas.x + ((canvas.w + 1) >> 1);
                        cy = canvas.y + ((canvas.h + 1) >> 1);
                        for (gi = 0; gi < galaxy.count; gi++) {
                            int sx;
                            int sy;
                            int dx;
                            int dy;
                            int d2;

                            nov_map_project(&map, cx, cy, galaxy.sys[gi].gx,
                                            galaxy.sys[gi].gy, &sx, &sy);
                            dx = sx - mx;
                            dy = sy - my;
                            /* PE uses a 20x20 box around the dot. */
                            if (dx < -10 || dx > 10 || dy < -10 || dy > 10) {
                                continue;
                            }
                            d2 = dx * dx + dy * dy;
                            if (best < 0 || d2 < best_d) {
                                best = gi;
                                best_d = d2;
                            }
                        }
                        if (best >= 0) {
                            nov_i16 sid = galaxy.sys[best].id;

                            if ((SDL_GetModState() & KMOD_SHIFT) != 0) {
                                if (nov_map_route_add(&map, sid)) {
                                    printf("Route + %s (%d hops)\n",
                                           map_syst_name(&galaxy, sid),
                                           map.route_len);
                                }
                            } else if (map.gate_mode) {
                                if (nov_map_gate_select(&map, sid)) {
                                    printf("Hypergate destination: %s\n",
                                           map_syst_name(&galaxy, sid));
                                } else {
                                    printf("%s is not reachable from this "
                                           "hypergate.\n",
                                           map_syst_name(&galaxy, sid));
                                }
                            } else {
                                nov_map_select(&map, sid,
                                               world.syst.hyperlinks);
                                printf("Selected %s%s\n",
                                       map_syst_name(&galaxy, sid),
                                       nov_map_dest_syst(
                                           &map, world.syst.hyperlinks) == sid
                                           ? " (destination)"
                                           : "");
                            }
                        }
                    }
                    continue;
                }
                /* PE main screen: splash dismiss or button hit (004861b0 path). */
                if (mode == MODE_MENU) {
                    int mx = ev.button.x;
                    int my = ev.button.y;
                    if (menu_phase == 0) {
                        menu_phase = 1;
                        menu_splash_until = 0;
                        printf("  main screen (splash dismissed)\n");
                    } else if (menu_overlay != 0) {
                        int ox;
                        int oy;
                        int hit;
                        dialog_origin(&menu_dlg, win_w, win_h, &ox, &oy);
                        hit = nov_dialog_hit(&menu_dlg, mx - ox, my - oy);
                        if (hit >= 0) {
                            int act = nov_dialog_click(&menu_dlg, hit, mx - ox,
                                                       my - oy,
                                                       DLG_LIST_ROW_H);
                            (void)nov_sound_play("snd-600");
                            if (menu_overlay == 5 &&
                                act == NOV_DLG_ACT_NONE &&
                                hit < NOV_KEY_COUNT) {
                                /* Arm this row; the next key binds it. */
                                keys_armed = hit;
                                build_keys_dialog(&menu_dlg, &prefs.keys,
                                                  &keys_ditl, keys_ditl_ok,
                                                  keys_armed);
                            } else if (act != NOV_DLG_ACT_NONE) {
                                menu_dlg_action = act;
                            } else if (menu_overlay == 1) {
                                /* Prefs labels track stepper values live. */
                                build_prefs_dialog(&menu_dlg, &prefs,
                                                   &prefs_ditl, prefs_ditl_ok,
                                                   &store);
                            }
                        }
                    } else {
                        /*
                         * PE MainScreenClickTrack: a click while sliding
                         * snaps the slides done, then still hit-tests.
                         * Press is tracked; the action fires on release.
                         */
                        int hit;
                        if (!menu_anim.slide_done) {
                            nov_menu_anim_tick(&menu_anim, SDL_GetTicks(), 1);
                        }
                        hit = menu_hit_mask6(mx, my, menu_btns, menu_btn_sp);
                        if (hit >= 0 &&
                            nov_menu_anim_btn_visible(&menu_anim, hit)) {
                            menu_pressed = hit;
                            menu_press_off = 0;
                            menu_sel = hit;
                            menu_kb_nav = 0;
                            (void)nov_sound_play("snd-600"); /* press, vol 10 */
                        }
                    }
                } else if (mode == MODE_LANDED && landed != NULL) {
                /* PE: DITL userItem hit-test (GetCursorPos path). */
                    int mx = ev.button.x;
                    int my = ev.button.y;
                    if (land_screen == LAND_HUB && pui.spaceport.loaded) {
                        int act = nov_port_ui_click_hub(&pui, mx, my);
                        if (act >= 0) {
                            int hi;
                            for (hi = 0; hi < hub_n; hi++) {
                                if (hub_ids[hi] == act) {
                                    hub_sel = hi;
                                    break;
                                }
                            }
                            activate_hub_service(
                                act, &mode, &landed, &land_screen, &land_tex,
                                &store, &outfit_shop, &ship_shop, &player,
                                &pilot, misn_offers, &misn_offer_count,
                                &misn_offer_sel, &misn_offer_loc,
                                &pui.offer_return, &missions,
                                &world, &escorts, &traffic, player.body.x,
                                player.body.y, &vitals, &cal, hub_ids,
                                &hub_n);
                        }
                    } else if (land_screen == LAND_OUTFIT &&
                               pui.outfit.loaded && outfit_shop.count > 0) {
                        int hit = nov_port_dlg_hit(&pui.outfit, mx, my);
                        if (hit == NOV_OUT_DONE) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_OUT_UP) {
                            outfit_shop.selected =
                                (outfit_shop.selected + outfit_shop.count - 1) %
                                outfit_shop.count;
                        } else if (hit == NOV_OUT_DN) {
                            outfit_shop.selected =
                                (outfit_shop.selected + 1) % outfit_shop.count;
                        } else if (hit == NOV_OUT_BUY) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        } else if (hit == NOV_OUT_LIST) {
                            SDL_Rect lr;
                            int row_h;
                            int view_w = 0;
                            int view_h = 0;
                            SDL_GetWindowSize(win, &view_w, &view_h);
                            view_w = nov_status_view_w(&sbar, view_w);
                            nov_port_dlg_layout(&pui.outfit, view_w, view_h);
                            nov_port_dlg_item_rect(&pui.outfit, NOV_OUT_LIST, &lr);
                            row_h = NOV_FONT_CELL_H + 6;
                            if (row_h > 0 && my >= lr.y && my < lr.y + lr.h) {
                                int row = (my - lr.y - 2) / row_h;
                                int show = lr.h / row_h;
                                int start = outfit_shop.selected - show / 2;
                                if (start < 0) {
                                    start = 0;
                                }
                                if (start + show > outfit_shop.count) {
                                    start = outfit_shop.count - show;
                                }
                                if (start < 0) {
                                    start = 0;
                                }
                                if (row >= 0 && start + row < outfit_shop.count) {
                                    outfit_shop.selected = start + row;
                                }
                            }
                        }
                    } else if (land_screen == LAND_SHIPYARD &&
                               pui.shipyard.loaded && ship_shop.count > 0) {
                        int hit = nov_port_dlg_hit(&pui.shipyard, mx, my);
                        if (hit == NOV_SHY_DONE) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_SHY_UP) {
                            ship_shop.selected =
                                (ship_shop.selected + ship_shop.count - 1) %
                                ship_shop.count;
                        } else if (hit == NOV_SHY_DN) {
                            ship_shop.selected =
                                (ship_shop.selected + 1) % ship_shop.count;
                        } else if (hit == NOV_SHY_BUY) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        } else if (hit == NOV_SHY_LIST) {
                            SDL_Rect lr;
                            int row_h;
                            int vw = 0;
                            int vh = 0;
                            SDL_GetWindowSize(win, &vw, &vh);
                            vw = nov_status_view_w(&sbar, vw);
                            nov_port_dlg_layout(&pui.shipyard, vw, vh);
                            nov_port_dlg_item_rect(&pui.shipyard, NOV_SHY_LIST, &lr);
                            row_h = NOV_FONT_CELL_H + 6;
                            if (row_h > 0 && my >= lr.y && my < lr.y + lr.h) {
                                int row = (my - lr.y - 2) / row_h;
                                int show = lr.h / row_h;
                                int start = ship_shop.selected - show / 2;
                                if (start < 0) {
                                    start = 0;
                                }
                                if (start + show > ship_shop.count) {
                                    start = ship_shop.count - show;
                                }
                                if (start < 0) {
                                    start = 0;
                                }
                                if (row >= 0 && start + row < ship_shop.count) {
                                    ship_shop.selected = start + row;
                                }
                            }
                        }
                    } else if (land_screen == LAND_MISSIONS &&
                               pui.mission.loaded) {
                        int hit = nov_port_dlg_hit(&pui.mission, mx, my);
                        if (hit == NOV_MIS_CANCEL) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_MIS_ACCEPT &&
                                   misn_offer_count > 0) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        }
                    } else if (land_screen == LAND_GAMBLE && pui.gamble.loaded) {
                        int hit = nov_port_dlg_hit(&pui.gamble, mx, my);
                        if (hit == NOV_GMB_DONE) {
                            land_screen = LAND_BAR;
                            memset(&pui.gmb, 0, sizeof(pui.gmb));
                            pui.gmb.pick = -1;
                            pui.gmb.house = -1;
                        } else if (hit == NOV_GMB_HELP) {
                            snprintf(pui.gmb.msg, sizeof(pui.gmb.msg),
                                     "Pick a face. Stake is min(credits,1000). "
                                     "Match the house for 4× payout.");
                            pui.gmb.phase = 1;
                        } else if (hit >= NOV_GMB_PICK0 &&
                                   hit <= NOV_GMB_PICK0 + 3) {
                            nov_bar_gamble_play(&pui, &pilot, hit - NOV_GMB_PICK0);
                            printf("Gamble: %s\n", pui.gmb.msg);
                        }
                    } else if (land_screen == LAND_NEWS) {
                        /* Empty DITL — any click dismisses (PE item 1). */
                        land_screen = LAND_BAR;
                    } else if (land_screen == LAND_PLAYER ||
                               land_screen == LAND_MAPINFO) {
                        land_screen = LAND_BAR;
                    } else if (land_screen == LAND_ESCORTS) {
                        /* PE FUN_00446150: item1 Done, item5 Dismiss, item2 list. */
                        int hit = pui.escorts.loaded
                                      ? nov_port_dlg_hit(&pui.escorts, mx, my)
                                      : NOV_ESC_DONE;
                        if (hit == NOV_ESC_DONE) {
                            land_screen = LAND_BAR;
                        } else if (hit == NOV_ESC_DISMISS) {
                            if (nov_escort_dismiss_nth(&escorts, pui.escort_sel)) {
                                printf("Dismissed escort; %d left.\n",
                                       escorts.count);
                                if (escorts.count <= 0) {
                                    pui.escort_sel = 0;
                                } else if (pui.escort_sel >= escorts.count) {
                                    pui.escort_sel = escorts.count - 1;
                                }
                            }
                        } else if (hit == NOV_ESC_LIST && escorts.count > 0) {
                            pui.escort_sel =
                                (pui.escort_sel + 1) % escorts.count;
                        } else if (hit == 0) {
                            land_screen = LAND_BAR;
                        }
                    } else if (land_screen == LAND_BAR && pui.bar.loaded) {
                        /*
                         * PE FUN_0047c8e0: only in-frame items 1/2/3/5 are the
                         * bar chrome. Item 6 (mission) is outside the DLOG and
                         * drawn disabled — we map desc-well click → mission.
                         * Items 8–10 (info/map/escorts) are out-of-frame handlers.
                         */
                        int hit;
                        SDL_Rect desc_r;
                        {
                            int vw = 0, vh = 0;
                            SDL_GetWindowSize(win, &vw, &vh);
                            vw = nov_status_view_w(&sbar, vw);
                            nov_port_dlg_layout(&pui.bar, vw, vh);
                            nov_port_dlg_item_rect(&pui.bar, NOV_BAR_DESC, &desc_r);
                        }
                        hit = nov_port_dlg_hit(&pui.bar, mx, my);
                        /* Desc well = bar person / mission (PE item 6 path). */
                        if (misn_offer_count > 0 && desc_r.w > 0 &&
                            mx >= desc_r.x && mx < desc_r.x + desc_r.w &&
                            my >= desc_r.y && my < desc_r.y + desc_r.h) {
                            pui.offer_return = LAND_BAR;
                            land_screen = LAND_OFFER;
                            printf("Bar mission: %s\n",
                                   misn_offers[misn_offer_sel].def.name);
                        } else if (hit == NOV_BAR_DONE &&
                                   nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_BAR_GAMBLE &&
                                   nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                            if (pilot.credits < 1) {
                                printf("Bar: no cash to gamble.\n");
                            } else if (pui.gamble.loaded) {
                                memset(&pui.gmb, 0, sizeof(pui.gmb));
                                pui.gmb.pick = -1;
                                pui.gmb.house = -1;
                                land_screen = LAND_GAMBLE;
                                printf("Bar: gambling table.\n");
                            } else {
                                printf("Bar: gamble dialog missing.\n");
                            }
                        } else if (hit == NOV_BAR_NEWS &&
                                   nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                            if (pui.news.loaded) {
                                land_screen = LAND_NEWS;
                                printf("Bar: holovid news.\n");
                            } else {
                                printf("Bar: no holovid available.\n");
                            }
                        } else if (hit == NOV_BAR_HIRE &&
                                   nov_port_dlg_item_in_frame(&pui.bar, hit)) {
                            /* PE 0047c8e0 item5 + 00468920 can-hire. */
                            if (!nov_escort_can_hire(&escorts)) {
                                printf("Bar: escort roster full (%d).\n",
                                       escorts.count);
                            } else {
                                /*
                                 * Bible HireRandom: who is recruiting
                                 * varies by day and by the stellar's tech.
                                 */
                                nov_i16 hull = -1;
                                int slot;

                                if (landed != NULL) {
                                    nov_port_set_day(cal.day);
                                    hull = nov_port_pick_hireable(
                                        &store, &landed->spob);
                                }
                                if (hull < 128) {
                                    hull = 128;
                                }
                                slot = nov_escort_hire(&escorts, &store, hull,
                                                       0, &pilot.credits);
                                if (slot < 0) {
                                    printf("Bar: cannot hire (cash?).\n");
                                } else {
                                    printf("Bar: hired %s for %d cr (%d/%d).\n",
                                           escorts.slots[slot].name,
                                           escorts.slots[slot].hire_cost,
                                           escorts.count, NOV_ESCORT_MAX);
                                }
                            }
                        } else if (hit == NOV_BAR_PLAYER) {
                            land_screen = LAND_PLAYER;
                        } else if (hit == NOV_BAR_MAP) {
                            land_screen = LAND_MAPINFO;
                        } else if (hit == NOV_BAR_ESCORTS) {
                            /* PE FUN_00446150: open DLOG 1012 escort fleet. */
                            land_screen = LAND_ESCORTS;
                            pui.escort_sel = 0;
                            printf("Escorts dialog: %d wingmen (Done/Dismiss).\n",
                                   escorts.count);
                        }
                    } else if (land_screen == LAND_TRADE && pui.trade.loaded) {
                        int hit = nov_port_dlg_hit(&pui.trade, mx, my);
                        if (hit == NOV_TRD_DONE) {
                            land_screen = LAND_HUB;
                        } else if (hit == NOV_TRD_BUY) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_b;
                            SDL_PushEvent(&ke);
                        } else if (hit == NOV_TRD_SELL) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_v;
                            SDL_PushEvent(&ke);
                        } else if (hit >= NOV_TRD_ROW0 &&
                                   hit < NOV_TRD_ROW0 + NOV_CARGO_TYPES) {
                            trade_sel = hit - NOV_TRD_ROW0;
                        }
                    } else if (land_screen == LAND_OFFER && pui.offer.loaded) {
                        int hit = nov_port_dlg_hit(&pui.offer, mx, my);
                        if (hit == NOV_OFF_REFUSE) {
                            if (misn_offer_count > 0 &&
                                misn_offer_sel >= 0 &&
                                misn_offer_sel < misn_offer_count) {
                                nov_misn_world mw;
                                nov_misn_world_init(&mw, &store, world.syst.id,
                                                    landed ? landed->spob.id : 0,
                                                    &cal);
                                mw.ranks = &ranks;
                                mw.legal = &legal;
                                mw.legal_map = &legal_map;
                                nov_misn_refuse(&missions,
                                                &misn_offers[misn_offer_sel].def,
                                                &pilot, &mw);
                            }
                            land_screen = pui.offer_return != 0
                                              ? pui.offer_return
                                              : LAND_MISSIONS;
                        } else if (hit == NOV_OFF_ACCEPT) {
                            SDL_Event ke;
                            memset(&ke, 0, sizeof(ke));
                            ke.type = SDL_KEYDOWN;
                            ke.key.keysym.sym = SDLK_RETURN;
                            SDL_PushEvent(&ke);
                        }
                    }
                }
            } else if (ev.type == SDL_TEXTINPUT) {
                if (mode == MODE_MENU && menu_overlay != 0) {
                    nov_dialog_text_input(&menu_dlg, ev.text.text);
                } else if (mode == MODE_MAP && map_find_open) {
                    nov_dialog_text_input(&map_find_dlg, ev.text.text);
                }
            } else if (ev.type == SDL_MOUSEBUTTONUP &&
                       ev.button.button == SDL_BUTTON_LEFT) {
                /* PE MainScreenClickTrack release: act only if still on it. */
                if (mode == MODE_MENU && menu_pressed >= 0) {
                    int hit = menu_hit_mask6(ev.button.x, ev.button.y,
                                             menu_btns, menu_btn_sp);
                    if (hit == menu_pressed) {
                        SDL_Event ke;
                        (void)nov_sound_play("snd-601"); /* release, vol 10 */
                        menu_sel = hit;
                        memset(&ke, 0, sizeof(ke));
                        ke.type = SDL_KEYDOWN;
                        ke.key.keysym.sym = SDLK_RETURN;
                        SDL_PushEvent(&ke);
                    }
                    menu_pressed = -1;
                    menu_press_off = 0;
                }
            } else if (ev.type == SDL_MOUSEMOTION) {
                if (mode == MODE_MENU) {
                    menu_kb_nav = 0; /* mouse reclaims the rollover panel */
                }
            } else if (ev.type == SDL_KEYDOWN) {
                /* PE main screen FUN_00486ed0 / 004872a0 via nov_menu_*. */
                if (mode == MODE_MENU) {
                    int action = -1;
                    int confirm = menu_confirm_new;
                    nov_menu_decision dec;
                    int sym = (int)ev.key.keysym.sym;

                    /* Any key ends splash (PE click-through). */
                    if (menu_phase == 0) {
                        menu_phase = 1;
                        menu_splash_until = 0;
                        printf("  main screen (splash dismissed)\n");
                        continue;
                    }
                    /*
                     * Modal keys (PE ModalDialog): Enter = default button
                     * (item 1 / OK), Esc = Cancel, Tab cycles fields,
                     * arrows drive lists and steppers, typing edits fields.
                     */
                    /*
                     * With a key row armed, the very next keypress is the
                     * new binding rather than a dialog command — except
                     * Escape, which cancels the capture.
                     */
                    if (menu_overlay == 5 && keys_armed >= 0) {
                        if (sym != SDLK_ESCAPE) {
                            nov_keys_bind(&prefs.keys,
                                          (nov_key_action)keys_armed, sym);
                        }
                        keys_armed = -1;
                        build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                                          keys_ditl_ok, keys_armed);
                        continue;
                    }
                    if (menu_overlay != 0) {
                        switch (sym) {
                        case SDLK_RETURN:
                        case SDLK_KP_ENTER:
                            menu_dlg_action = NOV_DLG_ACT_OK;
                            break;
                        case SDLK_ESCAPE:
                            menu_dlg_action = NOV_DLG_ACT_CANCEL;
                            break;
                        case SDLK_BACKSPACE:
                            nov_dialog_backspace(&menu_dlg);
                            break;
                        case SDLK_TAB: {
                            int step;
                            int n = menu_dlg.count;
                            for (step = 1; step <= n; step++) {
                                int idx = (menu_dlg.focus + step) % n;
                                if (menu_dlg.items[idx].kind ==
                                        NOV_DLG_ITEM_EDIT ||
                                    menu_dlg.items[idx].kind ==
                                        NOV_DLG_ITEM_LIST) {
                                    menu_dlg.focus = idx;
                                    break;
                                }
                            }
                            break;
                        }
                        case SDLK_UP:
                        case SDLK_DOWN: {
                            int delta = (sym == SDLK_DOWN) ? 1 : -1;
                            if (menu_overlay == 4) {
                                nov_dialog_list_move(&menu_dlg, delta,
                                                     open_count, 8);
                            }
                            break;
                        }
                        case SDLK_LEFT:
                        case SDLK_RIGHT:
                            if (menu_overlay == 1) {
                                /* Adjust volume with ←/→ (PE arrow items). */
                                int step = (sym == SDLK_RIGHT) ? 1 : -1;
                                prefs.volume += step;
                                if (prefs.volume < 0) {
                                    prefs.volume = 0;
                                }
                                if (prefs.volume > NOV_PREFS_VOLUME_MAX) {
                                    prefs.volume = NOV_PREFS_VOLUME_MAX;
                                }
                                build_prefs_dialog(&menu_dlg, &prefs,
                                                   &prefs_ditl, prefs_ditl_ok,
                                                   &store);
                            }
                            break;
                        case SDLK_SPACE:
                            /* Space toggles the focused checkbox row. */
                            break;
                        default:
                            break;
                        }
                        continue;
                    }
                    /* Skip remaining slide-in on first key (PE click-through). */
                    if (!menu_anim.slide_done) {
                        nov_menu_anim_tick(&menu_anim, SDL_GetTicks(), 1);
                    }

                    switch (ev.key.keysym.sym) {
                    case SDLK_UP:
                        menu_sel = nov_menu_nav(menu_sel, -1, 6);
                        menu_kb_nav = 1;
                        menu_confirm_new = 0;
                        break;
                    case SDLK_DOWN:
                        menu_sel = nov_menu_nav(menu_sel, 1, 6);
                        menu_kb_nav = 1;
                        menu_confirm_new = 0;
                        break;
                    case SDLK_n:
                    case SDLK_o:
                    case SDLK_c:
                    case SDLK_q:
                    case SDLK_e:
                    case SDLK_p:
                    case SDLK_a:
                        action = nov_menu_hotkey_to_action(
                            sym == SDLK_n   ? 'n'
                            : sym == SDLK_o ? 'o'
                            : sym == SDLK_c ? 'c'
                            : sym == SDLK_q ? 'q'
                            : sym == SDLK_e ? 'e'
                            : sym == SDLK_p ? 'p'
                                            : 'a');
                        if (action >= 0) {
                            menu_sel = action;
                        }
                        break;
                    case SDLK_RETURN:
                    case SDLK_SPACE:
                    case SDLK_y: /* confirm New when PE would show dialog */
                        if (menu_confirm_new &&
                            (ev.key.keysym.sym == SDLK_y ||
                             ev.key.keysym.sym == SDLK_RETURN ||
                             ev.key.keysym.sym == SDLK_SPACE)) {
                            confirm = 1;
                            action = NOV_MENU_NEW;
                        } else {
                            action = menu_sel;
                        }
                        break;
                    case SDLK_ESCAPE:
                        if (menu_confirm_new) {
                            menu_confirm_new = 0;
                            printf("New cancelled.\n");
                        } else {
                            action = NOV_MENU_QUIT;
                        }
                        break;
                    default:
                        break;
                    }

                    if (action < 0) {
                        continue;
                    }

                    nov_menu_decide(action, menu_pilot_loaded,
                                    pilot_save_exists(root), confirm, &dec);

                    if (dec.wait_confirm_new) {
                        /* PE ALRT STR# 140 idx 8 before FUN_00489d70. */
                        menu_confirm_new = 1;
                        confirm_kind = 1;
                        if (nov_strl_get_one(&store, 140, 8, confirm_msg,
                                             sizeof(confirm_msg)) != NOV_OK ||
                            confirm_msg[0] == '\0') {
                            snprintf(confirm_msg, sizeof(confirm_msg),
                                     "There's already a pilot file loaded. "
                                     "Create a new one?");
                        }
                        build_confirm_dialog(&menu_dlg, confirm_msg);
                        menu_overlay = 5;
                        menu_dlg_action = NOV_DLG_ACT_NONE;
                        continue;
                    }
                    menu_confirm_new = 0;

                    if (dec.quit) {
                        running = 0;
                        continue;
                    }

                    if (dec.open_failed_no_save && !dec.open_save) {
                        printf("Open pilot: no save at Pilots/%s\n",
                               NOV_MENU_SAVE_SLOT);
                        continue;
                    }

                    if (dec.resume_blocked) {
                        printf("Resume (E): no pilot loaded — New or Open "
                               "first.\n");
                        continue;
                    }

                    if (dec.open_prefs) {
                        /* PE param 4 → 00488650 (DLOG/DITL 4003). */
                        build_prefs_dialog(&menu_dlg, &prefs, &prefs_ditl,
                                           prefs_ditl_ok, &store);
                        menu_overlay = 1;
                        menu_dlg_action = NOV_DLG_ACT_NONE;
                        SDL_StartTextInput();
                        continue;
                    }

                    if (dec.open_about) {
                        build_about_dialog(&menu_dlg);
                        menu_overlay = 2;
                        menu_dlg_action = NOV_DLG_ACT_NONE;
                        continue;
                    }

                    if (dec.start_new) {
                        /*
                         * PE FUN_00489d70 opens the new-pilot dialog
                         * (0048a7e0) for names / gender / strict play.
                         * Defaults re-roll on every entry: pilot name =
                         * STR# 128 idx random(3)+1, ship name = idx
                         * random(3)+4 (GameRandom picks from three
                         * candidates each; never the loaded pilot's name).
                         */
                        if (nov_strl_get_one(&store, 128, rand() % 3 + 1,
                                             newp_name,
                                             sizeof(newp_name)) != NOV_OK) {
                            snprintf(newp_name, sizeof(newp_name), "%s",
                                     "Captain");
                        }
                        if (nov_strl_get_one(&store, 128, rand() % 3 + 4,
                                             newp_ship,
                                             sizeof(newp_ship)) != NOV_OK) {
                            snprintf(newp_ship, sizeof(newp_ship), "%.31s",
                                     player.cls.name[0] != '\0'
                                         ? player.cls.name
                                         : "Starbird");
                        }
                        /* Pilot-file default: STR# 128 idx random(3)+7. */
                        if (nov_strl_get_one(&store, 128, rand() % 3 + 7,
                                             newp_file,
                                             sizeof(newp_file)) != NOV_OK) {
                            snprintf(newp_file, sizeof(newp_file), "%s",
                                     "New Pilot");
                        }
                        newp_gender = 1;
                        newp_strict = 0;
                        build_new_pilot_dialog(&menu_dlg, newp_name,
                                               sizeof(newp_name), newp_ship,
                                               sizeof(newp_ship), newp_file,
                                               sizeof(newp_file),
                                               &newp_gender, &newp_strict);
                        menu_overlay = 3;
                        menu_dlg_action = NOV_DLG_ACT_NONE;
                        SDL_StartTextInput();
                        continue;
                    }

                    if (dec.resume) {
                        /* PE e / FUN_00489210: enter with in-memory pilot. */
                        printf("Resume pilot — entering space.\n");
                    }

                    if (dec.open_save) {
                        /*
                         * PE opens the system file dialog (004c9e90); the
                         * engine lists *.npil under Pilots in a custom picker.
                         */
                        open_count = scan_pilot_files(root, open_names, 16);
                        open_sel = 0;
                        build_open_pilot_dialog(&menu_dlg, &open_sel,
                                                open_count);
                        menu_overlay = 4;
                        menu_dlg_action = NOV_DLG_ACT_NONE;
                        printf("Open pilot: %d file(s) in Pilots/\n",
                               open_count);
                        continue;
                    }

                    if (dec.enter_space && running) {
                        mode = MODE_SPACE;
                        nov_traffic_free(&traffic);
                        nov_traffic_init(&traffic);
                        respawn_system_traffic(&traffic, &store, world.syst.id,
                                               player.body.x, player.body.y);
                        respawn_escorts(&escorts, &traffic, &store,
                                        player.body.x, player.body.y, pilot.strict);
                        respawn_mission_specials(&missions, &traffic, &store,
                                                 world.syst.id, player.body.x,
                                                 player.body.y);
                        printf("Entering space in %s.\n", world.syst.name);
                    }
                    continue; /* menu keys only */
                }
                /*
                 * Spaceport hot-keys. PE 0049fe10 accepts r/f Recharge,
                 * c/t Trade Center, o Outfitter, s Shipyard, n Mission BBS,
                 * b Bar; Leave is Return/Esc, handled below. Only keys for
                 * buttons this stellar actually offers do anything.
                 */
                if (mode == MODE_LANDED && land_screen == LAND_HUB &&
                    hub_n > 0) {
                    int want = -1;

                    switch (ev.key.keysym.sym) {
                    case SDLK_r:
                    case SDLK_f:
                        want = HUB_RECHARGE;
                        break;
                    case SDLK_c:
                    case SDLK_t:
                        want = HUB_TRADE;
                        break;
                    case SDLK_o:
                        want = HUB_OUTFIT;
                        break;
                    case SDLK_s:
                        want = HUB_SHIPYARD;
                        break;
                    case SDLK_n:
                        want = HUB_MISSIONS;
                        break;
                    case SDLK_b:
                        want = HUB_BAR;
                        break;
                    default:
                        break;
                    }
                    if (want >= 0) {
                        int hi;

                        for (hi = 0; hi < hub_n; hi++) {
                            if (hub_ids[hi] == want) {
                                hub_sel = hi;
                                activate_hub_service(
                                    want, &mode, &landed, &land_screen,
                                    &land_tex, &store, &outfit_shop,
                                    &ship_shop, &player, &pilot, misn_offers,
                                    &misn_offer_count, &misn_offer_sel,
                                    &misn_offer_loc, &pui.offer_return,
                                    &missions, &world,
                                    &escorts, &traffic, player.body.x,
                                    player.body.y, &vitals, &cal, hub_ids,
                                    &hub_n);
                                break;
                            }
                        }
                        if (hi < hub_n) {
                            continue;
                        }
                    }
                }
                if (mode == MODE_MAP && map_find_open) {
                    if (ev.key.keysym.sym == SDLK_RETURN ||
                        ev.key.keysym.sym == SDLK_KP_ENTER) {
                        map_find_apply(&map, &galaxy, map_find_text,
                                       world.syst.hyperlinks);
                        map_find_open = 0;
                        SDL_StopTextInput();
                    } else if (ev.key.keysym.sym == SDLK_ESCAPE) {
                        map_find_open = 0;
                        SDL_StopTextInput();
                    } else if (ev.key.keysym.sym == SDLK_BACKSPACE) {
                        nov_dialog_backspace(&map_find_dlg);
                    }
                    continue;
                }
                /*
                 * Rebindable controls: a remapped key is translated to
                 * the action's built-in key, so every case below keeps
                 * reading naturally while honouring the player's
                 * bindings. Keys bound to nothing pass through unchanged.
                 */
                switch (nov_keys_canonical(&prefs.keys,
                                           (int)ev.key.keysym.sym)) {
                case SDLK_ESCAPE:
                    if (mode == MODE_HYPER || mode == MODE_MAP) {
                        /* PE FUN_004a8080: hop 1 becomes the destination. */
                        nov_map_route_commit(&map, world.syst.hyperlinks);
                        mode = MODE_SPACE;
                        printf("Map closed.\n");
                    } else if (mode == MODE_LANDED) {
                        if (land_screen == LAND_OFFER) {
                            if (misn_offer_count > 0 &&
                                misn_offer_sel >= 0 &&
                                misn_offer_sel < misn_offer_count) {
                                nov_misn_world mw;
                                nov_misn_world_init(&mw, &store, world.syst.id,
                                                    landed ? landed->spob.id : 0,
                                                    &cal);
                                mw.ranks = &ranks;
                                mw.legal = &legal;
                                mw.legal_map = &legal_map;
                                nov_misn_refuse(&missions,
                                                &misn_offers[misn_offer_sel].def,
                                                &pilot, &mw);
                            }
                            land_screen = pui.offer_return != 0
                                              ? pui.offer_return
                                              : LAND_MISSIONS;
                        } else if (land_screen == LAND_GAMBLE ||
                                   land_screen == LAND_NEWS ||
                                   land_screen == LAND_PLAYER ||
                                   land_screen == LAND_MAPINFO ||
                                   land_screen == LAND_ESCORTS) {
                            land_screen = LAND_BAR;
                        } else if (land_screen != LAND_HUB) {
                            land_screen = LAND_HUB;
                            printf("Port hub.\n");
                        } else {
                            leave_and_form_escorts(&mode, &landed, &land_screen, &land_tex,
                                               &escorts, &traffic, &store, &missions, world.syst.id,
                                               player.body.x, player.body.y,
                                               pilot.strict, &vitals);
                        }
                    } else {
                        running = 0;
                    }
                    break;
                case SDLK_q:
                    if (mode == MODE_HYPER || mode == MODE_MAP) {
                        mode = MODE_SPACE;
                    } else if (mode == MODE_LANDED) {
                        leave_and_form_escorts(&mode, &landed, &land_screen, &land_tex,
                                               &escorts, &traffic, &store, &missions, world.syst.id,
                                               player.body.x, player.body.y,
                                               pilot.strict, &vitals);
                    } else {
                        running = 0;
                    }
                    break;
                case SDLK_m:
                    if (mode == MODE_SPACE) {
                        mode = MODE_MAP;
                        nov_galaxy_visit(&galaxy, world.syst.id);
                        map.pan_x = world.syst.galaxy_x;
                        map.pan_y = world.syst.galaxy_y;
                        map.selected = world.syst.id;
                        printf("Star map: %d systems at %.0f%%. Tab cycles "
                               "the jump destination, +/- zoom, arrows pan, "
                               "Esc closes.\n",
                               galaxy.count, nov_map_zoom_percent(&map));
                    } else if (mode == MODE_MAP) {
                        mode = MODE_SPACE;
                    }
                    break;
                case SDLK_TAB:
                    /*
                     * PE binds Tab (and '\\') to cycling the hyperspace
                     * destination over syst.links[], the same key on the
                     * map and in flight. Arrow keys pan the map instead.
                     */
                    if (mode == MODE_MAP || mode == MODE_SPACE) {
                        nov_i16 d;

                        nov_map_cycle_dest(&map, world.syst.hyperlinks, +1);
                        d = nov_map_dest_syst(&map, world.syst.hyperlinks);
                        if (d >= 0) {
                            map.selected = d;
                            printf("Destination: %s\n", map_syst_name(&galaxy, d));
                        } else {
                            printf("No hyperlinks from %s.\n",
                                   world.syst.name);
                        }
                    }
                    break;
                case SDLK_F10:
                    fps_show = !fps_show;
                    fps_frames = 0;
                    fps_since = SDL_GetTicks();
                    if (fps_show) {
                        char fbuf[64];

                        if (nov_strl_get_one(&store, 2002, 282, fbuf,
                                             sizeof(fbuf)) != NOV_OK) {
                            snprintf(fbuf, sizeof(fbuf), "%s",
                                     "Calculating FPS...");
                        }
                        printf("%s\n", fbuf);
                    }
                    break;
                case SDLK_F11:
                    nov_profile_dump(NULL);
                    break;
                case SDLK_F12:
                    /*
                     * PE FUN_004ca2c0 dumps the current pilot to
                     * pilotlog.txt beside the game data.
                     */
                    {
                        char lp[600];

                        snprintf(lp, sizeof(lp), "%s/pilotlog.txt", root);
                        if (nov_pilotlog_write(lp, &pilot, &vitals,
                                               &player.cls, &world.syst, &cal,
                                               &missions, &store) == NOV_OK) {
                            printf("Pilot log written: %s\n", lp);
                        } else {
                            printf("Pilot log FAILED: %s\n", lp);
                        }
                    }
                    break;
                case SDLK_c:
                    if (mode == MODE_MAP) {
                        nov_map_route_clear(&map);
                        printf("Route cleared.\n");
                    }
                    break;
                case SDLK_f:
                    if (mode == MODE_MAP && !map_find_open) {
                        build_map_find_dialog(&map_find_dlg, map_find_text,
                                              sizeof(map_find_text));
                        map_find_open = 1;
                        SDL_StartTextInput();
                    }
                    break;
                case SDLK_EQUALS:
                case SDLK_PLUS:
                    if (mode == MODE_MAP && nov_map_zoom_in(&map)) {
                        printf("Map zoom %.0f%%\n", nov_map_zoom_percent(&map));
                    }
                    break;
                case SDLK_MINUS:
                    if (mode == MODE_MAP && nov_map_zoom_out(&map)) {
                        printf("Map zoom %.0f%%\n", nov_map_zoom_percent(&map));
                    }
                    break;
                case SDLK_h:
                    /*
                     * PE has ONE map screen and it is the destination
                     * picker: there is no separate hyperspace window
                     * anywhere in the binary. H and M open the same thing;
                     * the jump itself is a flight action.
                     */
                    if (mode == MODE_SPACE) {
                        mode = MODE_MAP;
                        nov_galaxy_visit(&galaxy, world.syst.id);
                        map.pan_x = world.syst.galaxy_x;
                        map.pan_y = world.syst.galaxy_y;
                        map.selected = world.syst.id;
                        printf("Map: Tab cycles the jump destination, "
                               "+/- zoom (%.0f%%), Esc closes.\n",
                               nov_map_zoom_percent(&map));
                    } else if (mode == MODE_MAP) {
                        mode = MODE_SPACE;
                    }
                    break;
                case SDLK_UP:
                case SDLK_w:
                    if (mode == MODE_MAP) {
                        /* PE: arrows pan the map; they do not move a
                         * selection cursor. Step by a tenth of a screen. */
                        map.pan_y = (nov_i16)(map.pan_y -
                                              (int)(40.0f * map.scale));
                        break;
                    }
                    if (0) {
                        nov_galaxy_select_delta(&galaxy, world.syst.id, -1,
                                                map_links_only);
                        if (galaxy.selected >= 0) {
                            const nov_galaxy_sys *s = &galaxy.sys[galaxy.selected];
                            int linked = nov_galaxy_linked(
                                &galaxy, world.syst.id, s->id);
                            printf("Map: %s (#%d)%s%s\n", s->name, (int)s->id,
                                   linked ? " [link]" : "",
                                   s->visited ? " [visited]" : "");
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected =
                            (hyper.selected + hyper.count - 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_LANDED) {
                        if (land_screen == LAND_HUB && hub_n > 0) {
                            hub_sel = (hub_sel + hub_n - 1) % hub_n;
                            printf("Port: %s\n", hub_name(hub_ids[hub_sel]));
                        } else if (land_screen == LAND_OUTFIT &&
                                   outfit_shop.count > 0) {
                            outfit_shop.selected =
                                (outfit_shop.selected + outfit_shop.count - 1) %
                                outfit_shop.count;
                            {
                                const nov_outf *o =
                                    &outfit_shop.items[outfit_shop.selected];
                                printf("Outfit: %s  %d cr  mass %d  tech %d  "
                                       "owned %d\n",
                                       o->name, (int)o->cost, (int)o->mass,
                                       (int)o->tech_level,
                                       nov_pilot_owned(&pilot, o->id));
                            }
                        } else if (land_screen == LAND_SHIPYARD &&
                                   ship_shop.count > 0) {
                            ship_shop.selected =
                                (ship_shop.selected + ship_shop.count - 1) %
                                ship_shop.count;
                            {
                                const nov_ship_class *c =
                                    &ship_shop.items[ship_shop.selected];
                                int net = (int)c->cost -
                                          nov_port_trade_in_full(&player.cls, &pilot, &store);
                                if (net < 0) {
                                    net = 0;
                                }
                                printf("Ship: %s  list %d  net %d cr  tech %d\n",
                                       c->name, (int)c->cost, net,
                                       (int)c->tech_level);
                            }
                        } else if ((land_screen == LAND_MISSIONS ||
                                    land_screen == LAND_BAR) &&
                                   misn_offer_count > 0) {
                            misn_offer_sel =
                                (misn_offer_sel + misn_offer_count - 1) %
                                misn_offer_count;
                            {
                                const nov_misn *m =
                                    &misn_offers[misn_offer_sel].def;
                                printf("Mission: %s  pay %d\n", m->name,
                                       (int)m->pay_val);
                            }
                        } else if (land_screen == LAND_TRADE) {
                            trade_sel = (trade_sel + NOV_CARGO_TYPES - 1) %
                                        NOV_CARGO_TYPES;
                        }
                    }
                    break;
                case SDLK_DOWN:
                case SDLK_s:
                    if (mode == MODE_MAP) {
                        nov_galaxy_select_delta(&galaxy, world.syst.id, +1,
                                                map_links_only);
                        if (galaxy.selected >= 0) {
                            const nov_galaxy_sys *s = &galaxy.sys[galaxy.selected];
                            int linked = nov_galaxy_linked(
                                &galaxy, world.syst.id, s->id);
                            printf("Map: %s (#%d)%s%s\n", s->name, (int)s->id,
                                   linked ? " [link]" : "",
                                   s->visited ? " [visited]" : "");
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected = (hyper.selected + 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_LANDED) {
                        if (land_screen == LAND_HUB && hub_n > 0) {
                            hub_sel = (hub_sel + 1) % hub_n;
                            printf("Port: %s\n", hub_name(hub_ids[hub_sel]));
                        } else if (land_screen == LAND_OUTFIT &&
                                   outfit_shop.count > 0) {
                            outfit_shop.selected =
                                (outfit_shop.selected + 1) % outfit_shop.count;
                            {
                                const nov_outf *o =
                                    &outfit_shop.items[outfit_shop.selected];
                                printf("Outfit: %s  %d cr  mass %d  tech %d  "
                                       "owned %d\n",
                                       o->name, (int)o->cost, (int)o->mass,
                                       (int)o->tech_level,
                                       nov_pilot_owned(&pilot, o->id));
                            }
                        } else if (land_screen == LAND_SHIPYARD &&
                                   ship_shop.count > 0) {
                            ship_shop.selected =
                                (ship_shop.selected + 1) % ship_shop.count;
                            {
                                const nov_ship_class *c =
                                    &ship_shop.items[ship_shop.selected];
                                int net = (int)c->cost -
                                          nov_port_trade_in_full(&player.cls, &pilot, &store);
                                if (net < 0) {
                                    net = 0;
                                }
                                printf("Ship: %s  list %d  net %d cr  tech %d\n",
                                       c->name, (int)c->cost, net,
                                       (int)c->tech_level);
                            }
                        } else if ((land_screen == LAND_MISSIONS ||
                                    land_screen == LAND_BAR) &&
                                   misn_offer_count > 0) {
                            misn_offer_sel =
                                (misn_offer_sel + 1) % misn_offer_count;
                            {
                                const nov_misn *m =
                                    &misn_offers[misn_offer_sel].def;
                                printf("Mission: %s  pay %d\n", m->name,
                                       (int)m->pay_val);
                            }
                        } else if (land_screen == LAND_TRADE) {
                            trade_sel = (trade_sel + 1) % NOV_CARGO_TYPES;
                        }
                    }
                    break;
                case SDLK_j:
                    if (mode == MODE_MAP && galaxy.selected >= 0) {
                        nov_i16 dest = galaxy.sys[galaxy.selected].id;
                        if (dest == world.syst.id) {
                            printf("Map: already in %s.\n", world.syst.name);
                        } else if (!nov_galaxy_linked(&galaxy, world.syst.id,
                                                     dest)) {
                            printf("Map: %s not linked from here (Tab for all "
                                   "view only).\n",
                                   galaxy.sys[galaxy.selected].name);
                        } else if (begin_hyper_jump(&hyper_state, &player, &vitals,
                                                     &world, &pilot, &store, dest) == NOV_OK) {
                            /* The departure plays out over the next few seconds. */
                            mode = MODE_SPACE;
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0) {
                        nov_i16 dest = hyper.id[hyper.selected];
                        if (begin_hyper_jump(&hyper_state, &player, &vitals,
                                                     &world, &pilot, &store, dest) == NOV_OK) {
                            /* The departure plays out over the next few seconds. */
                            mode = MODE_SPACE;
                        }
                    } else if (mode == MODE_SPACE) {
                        /*
                         * In flight, J jumps to the destination the map
                         * committed — nov_map.h: "on closing the map, hop
                         * 1 becomes the jump destination". Without this
                         * branch the key only worked from inside the map
                         * or the H overlay.
                         */
                        nov_i16 dest =
                            nov_map_dest_syst(&map, world.syst.hyperlinks);

                        if (dest < 0) {
                            printf("No hyperspace destination set — open the "
                                   "map (M) and pick one.\n");
                        } else if (begin_hyper_jump(&hyper_state, &player,
                                                    &vitals, &world, &pilot,
                                                    &store, dest) == NOV_OK) {
                            g_multi_jump_left = pilot.multi_jump;
                        }
                    }
                    break;
                case SDLK_l:
                    if (mode == MODE_HYPER) {
                        break;
                    }
                    if (mode == MODE_LANDED) {
                        leave_and_form_escorts(&mode, &landed, &land_screen, &land_tex,
                                               &escorts, &traffic, &store, &missions, world.syst.id,
                                               player.body.x, player.body.y,
                                               pilot.strict, &vitals);
                    } else if (mode == MODE_SPACE) {
                        float nd = 0.0f;
                        const nov_stellar *near;
                        const nov_stellar *transit;
                        near = nov_world_nearest(&world, player.body.x,
                                                 player.body.y, &nd);
                        transit = nov_world_transit_target(
                            &world, player.body.x, player.body.y,
                            player.body.vx, player.body.vy, 0.0f);
                        land_tgt = nov_world_land_update(
                            &world, player.body.x, player.body.y,
                            player.body.vx, player.body.vy, 0.0f, &land_dwell);
                        /* Require dwell already satisfied (updated each frame). */
                        if (land_tgt == NULL) {
                            land_tgt = nov_world_land_target(
                                &world, player.body.x, player.body.y,
                                player.body.vx, player.body.vy, 0.0f);
                            if (land_tgt != NULL &&
                                land_dwell < NOV_LAND_DWELL_S) {
                                printf("Land: hold approach over %s "
                                       "(%.2fs / %.2fs).\n",
                                       land_tgt->spob.name, (double)land_dwell,
                                       (double)NOV_LAND_DWELL_S);
                                land_tgt = NULL;
                            }
                        }
                        if (transit != NULL &&
                            (nov_spob_is_hypergate(&transit->spob) ||
                             nov_spob_is_wormhole(&transit->spob)) &&
                            !land_status_ok(&transit->spob, &missions,
                                            &ranks, &govts, pilot.legal)) {
                            /*
                             * PE TryLandOrDock: the MinStatus gate runs
                             * before the dispatch on stellar type, so a
                             * hypergate (STR# 2002 81) or wormhole can
                             * refuse you exactly like a landing.
                             */
                            land_status_deny(&store, &transit->spob);
                        } else if (transit != NULL &&
                            nov_spob_is_hypergate(&transit->spob)) {
                            /* Using a gate lights it; only then does it
                             * run its opening/closing animation. */
                            {
                                int gi;

                                for (gi = 0; gi < world.stellar_count; gi++) {
                                    if (&world.stellars[gi] == transit) {
                                        world.stellars[gi].gate_active =
                                            NOV_GATE_LIT_S;
                                        break;
                                    }
                                }
                            }
                            /* Hypergate: open hyper map (not a port). */
                            /*
                             * PE HypergateUse 00456480 clears the nav
                             * selection and opens the SAME map dialog in
                             * gate mode; the gate's own HyperLink targets
                             * are the only valid destinations.
                             */
                            nov_i16 gd[8];
                            int gn = 0;
                            int gk;

                            for (gk = 0; gk < 8; gk++) {
                                nov_i16 sid = map_spob_syst(
                                    &galaxy, transit->spob.hyper_links[gk]);

                                if (transit->spob.hyper_links[gk] >= 128 &&
                                    sid >= 0) {
                                    gd[gn++] = sid;
                                }
                            }
                            if (gn > 0) {
                                mode = MODE_MAP;
                                map.pan_x = world.syst.galaxy_x;
                                map.pan_y = world.syst.galaxy_y;
                                nov_map_gate_begin(&map, gd, gn);
                                printf(" - Please select a hypergate "
                                       "destination - \n");
                            } else {
                                printf("Hypergate %s: no links.\n",
                                       transit->spob.name);
                            }
                        } else if (transit != NULL &&
                                   nov_spob_is_wormhole(&transit->spob)) {
                            /* Wormhole: jump to a random hyperlink. */
                            hyper_dests_build(&hyper, &store, &world.syst);
                            if (hyper.count > 0) {
                                int pick = (int)(SDL_GetTicks() %
                                                 (Uint32)hyper.count);
                                nov_i16 dest = hyper.id[pick];
                                printf("Wormhole → %s\n", hyper.name[pick]);
                                if (do_hyper_jump(
                                        &player, &world, &combat, &traffic,
                                        &vitals, &store, &nebulae, &active_nebu,
                                        ren, &nebu_tex, &nebu_w, &nebu_h,
                                        dest) == NOV_OK) {
                                    after_hyper_calendar(&missions, &cal, &pilot, &store, world.syst.id);
                            /* Legal standing is per system (PE DAT_00733bc8). */
                            pilot.legal = nov_legal_get(&legal, world.syst.id);
                                    respawn_system_traffic(&traffic, &store, world.syst.id,
                                                           player.body.x, player.body.y);
                                    respawn_escorts(&escorts, &traffic, &store,
                                                    player.body.x,
                                                    player.body.y, pilot.strict);
                                    respawn_mission_specials(&missions, &traffic,
                                                             &store,
                                                             world.syst.id,
                                                             player.body.x,
                                                             player.body.y);
                                    nov_galaxy_visit(&galaxy, world.syst.id);
                                    hyper_dests_build(&hyper, &store,
                                                      &world.syst);
                                    land_dwell = 0.0f;
                                    if (tex != NULL) {
                                        SDL_DestroyTexture(tex);
                                        tex = NULL;
                                    }
                                    last_frame = -1;
                                }
                            } else {
                                printf("Wormhole: no exit links from %s.\n",
                                       world.syst.name);
                            }
                        } else if (land_tgt != NULL &&
                                   !land_status_ok(&land_tgt->spob, &missions,
                                                   &ranks, &govts,
                                                   pilot.legal)) {
                            /*
                             * PE TryLandOrDock: status below MinStatus →
                             * denial line and no approach.
                             */
                            land_status_deny(&store, &land_tgt->spob);
                        } else if (land_tgt != NULL &&
                                   land_tgt->spob.land_fee > 0 &&
                                   !nov_pilot_spob_visited(&pilot,
                                                           land_tgt->spob.id) &&
                                   pilot.credits < land_tgt->spob.land_fee) {
                            /*
                             * PE TryLandOrDock: not enough credits for the
                             * fee → refused (STR# 2002 0x3d + 0x3f/0x40).
                             */
                            printf("You don't have enough credits to pay the "
                                   "%s fee at %s ($%d).\n",
                                   (land_tgt->spob.flags1 &
                                    NOV_SPOB_STATION) != 0u
                                       ? "docking"
                                       : "landing",
                                   land_tgt->spob.name,
                                   land_tgt->spob.land_fee);
                        } else if (land_tgt != NULL) {
                            mode = MODE_LANDED;
                            landed = land_tgt;
                            player.body.vx = 0.0f;
                            player.body.vy = 0.0f;
                            land_dwell = 0.0f;
                            /* PE charges the fee once, on first landing. */
                            if (land_tgt->spob.land_fee > 0 &&
                                !nov_pilot_spob_visited(&pilot,
                                                        land_tgt->spob.id)) {
                                pilot.credits -= land_tgt->spob.land_fee;
                                if (pilot.credits < 0) {
                                    pilot.credits = 0;
                                }
                                printf("Paid a $%d %s fee at %s.\n",
                                       land_tgt->spob.land_fee,
                                       (land_tgt->spob.flags1 &
                                        NOV_SPOB_STATION) != 0u
                                           ? "docking"
                                           : "landing",
                                       land_tgt->spob.name);
                            }
                            nov_pilot_spob_mark_visited(&pilot,
                                                        land_tgt->spob.id);
                            enter_landed(land_tgt, &store, ren, &land_tex,
                                         &land_screen, hub_ids, &hub_n,
                                         &hub_sel, &vitals, &missions, &pilot,
                                         &cal, escorts.count, world.syst.id,
                                         misn_offers, &misn_offer_count,
                                         &misn_offer_sel, &misn_offer_loc,
                                         &ambient_timer);
                            nov_port_ui_bind_hub(&pui, hub_ids, hub_n);
                        } else if (near == NULL) {
                            printf("Land: no stellar nearby.\n");
                        } else if (nov_spob_is_transit(&near->spob)) {
                            printf("Land: %s is a transit (need slow + box).\n",
                                   near->spob.name);
                        } else if ((near->spob.flags1 & NOV_SPOB_UNINHABITED) !=
                                   0u) {
                            printf("Land: %s is uninhabited.\n",
                                   near->spob.name);
                        } else if (!nov_spob_can_land(&near->spob)) {
                            printf("Land: %s is not landable.\n",
                                   near->spob.name);
                        } else {
                            float adx = player.body.x - near->wx;
                            float ady = player.body.y - near->wy;
                            float avx = player.body.vx;
                            float avy = player.body.vy;
                            if (adx < 0.0f) {
                                adx = -adx;
                            }
                            if (ady < 0.0f) {
                                ady = -ady;
                            }
                            if (avx < 0.0f) {
                                avx = -avx;
                            }
                            if (avy < 0.0f) {
                                avy = -avy;
                            }
                            if (adx >= near->radius || ady >= near->radius) {
                                printf("Land: outside %s box "
                                       "(|dx|=%.0f |dy|=%.0f need both < %.0f).\n",
                                       near->spob.name, (double)adx, (double)ady,
                                       (double)near->radius);
                            } else if (avx > NOV_LAND_VMAX_CS ||
                                       avy > NOV_LAND_VMAX_CS) {
                                printf("Land: too fast over %s "
                                       "(|vx|=%.1f |vy|=%.1f need both <= %.1f). "
                                       "Brake with S.\n",
                                       near->spob.name, (double)avx, (double)avy,
                                       (double)NOV_LAND_VMAX_CS);
                            } else {
                                printf("Land: hold approach (dwell).\n");
                            }
                        }
                    }
                    break;
                case SDLK_v:
                    /* Sell one of selected outfit (50% refund, PE DAT_00575940). */
                    if (mode == MODE_LANDED && land_screen == LAND_OUTFIT &&
                        outfit_shop.count > 0) {
                        const nov_outf *o =
                            &outfit_shop.items[outfit_shop.selected];
                        nov_i32 unit = 0;
                        int removed;

                        /* Bible oütf Flags 0x0008: "this item can't be sold". */
                        if ((o->flags & NOV_OUTF_FLAG_CANT_SELL) != 0) {
                            printf("Sell: %s cannot be sold.\n", o->name);
                            break;
                        }
                        removed = nov_pilot_remove_outf(&pilot, o->id, 1, &unit);
                        if (removed <= 0) {
                            printf("Sell: not owned: %s\n", o->name);
                        } else {
                            int refund;
                            if (unit <= 0) {
                                unit = o->cost;
                            }
                            refund = nov_port_sell_refund(unit);
                            pilot.credits += refund;
                            {
                                nov_i16 sm = player.cls.mass > 0 ? player.cls.mass
                                                                 : player.cls.free_mass;
                                pilot.free_mass += nov_outf_mass_tons(o, sm);
                            }
                            if (o->on_sell[0] != '\0') {
                                (void)nov_bits_apply(&pilot.bits, o->on_sell);
                            }
                            printf("Sold %s for %d cr (50%%). Credits %d.\n",
                                   o->name, refund, pilot.credits);
                        }
                    } else if (mode == MODE_LANDED && land_screen == LAND_TRADE &&
                               landed != NULL) {
                        /* PE trade sell: 1 ton of selected commodity. */
                        int price =
                            nov_trade_unit_price_mult(&landed->spob, trade_sel,
                                                      pilot.legal, 0);
                        if (price <= 0) {
                            printf("Trade: not sold here: %s\n",
                                   nov_trade_name(trade_sel));
                        } else if (pilot.cargo[trade_sel] <= 0) {
                            printf("Trade: none of %s in hold\n",
                                   nov_trade_name(trade_sel));
                        } else {
                            pilot.cargo[trade_sel]--;
                            pilot.credits += price;
                            printf("Sold 1t %s for %d cr  hold %d  $%d\n",
                                   nov_trade_name(trade_sel), price,
                                   pilot.cargo[trade_sel], pilot.credits);
                        }
                    }
                    break;
                case SDLK_d:
                    /*
                     * PE 0047e470 epilogue: dismissing an escort clears
                     * its parent, restores the hull's default AiType and
                     * sends it out of the system (00410670).
                     */
                    if (mode == MODE_SPACE && escort_hail_npc >= 0 &&
                        escort_hail_npc < NOV_MAX_NPCS &&
                        traffic.npcs[escort_hail_npc].alive) {
                        nov_npc *en = &traffic.npcs[escort_hail_npc];
                        printf("%s has been dismissed.\n", en->name);
                        en->parent = -1;
                        en->role = 0;
                        en->ai_type = NOV_AITYPE_WIMPY_TRADER;
                        en->ai_order = NOV_AIO_HYPOUT;
                        en->ai_state = NOV_AI_CRUISE;
                        en->fof = NOV_FOF_NEUTRAL;
                        escort_hail_npc = -1;
                    }
                    break;
                case SDLK_n:
                    /* Decline a pending hail offer (PE runs OnRefuse). */
                    if (mode == MODE_SPACE && pending_misn_id >= 128) {
                        nov_misn_world mw;
                        nov_misn_world_init(&mw, &store, world.syst.id, 0,
                                            &cal);
                        mw.ranks = &ranks;
            mw.legal = &legal;
            mw.legal_map = &legal_map;
                        nov_misn_refuse(&missions, &pending_misn, &pilot,
                                        &mw);
                        printf("Job declined.\n");
                        pending_misn_id = -1;
                    }
                    break;
                case SDLK_y:
                    /* Accept a pending offer, else hail (00454910). */
                    if (mode == MODE_SPACE && pending_misn_id >= 128) {
                        nov_misn_world mw;
                        nov_misn_world_init(&mw, &store, world.syst.id, 0,
                                            &cal);
                        mw.ranks = &ranks;
            mw.legal = &legal;
            mw.legal_map = &legal_map;
                        if (nov_misn_accept(&missions, &pending_misn, &pilot,
                                            &mw) >= 0) {
                            printf("Mission %d accepted.\n",
                                   (int)pending_misn_id);
                            /* Bible Flags 0x0008: costs 100 fuel. */
                            if ((pending_misn.flags &
                                 NOV_MISN_FLAG_TAKES_FUEL) != 0u) {
                                vitals.fuel -= 100;
                                if (vitals.fuel < 0) {
                                    vitals.fuel = 0;
                                }
                                printf("The job consumed 100 units of "
                                       "fuel.\n");
                            }
                        } else {
                            printf("Cannot accept: no room for the "
                                   "cargo.\n");
                        }
                        pending_misn_id = -1;
                        break;
                    }
                    if (mode == MODE_SPACE) {
                        nov_hail_in hin;
                        nov_hail_out hout;
                        int ti = nov_traffic_nearest_hostile(&traffic, -1,
                                                             NULL);
                        memset(&hin, 0, sizeof(hin));
                        hin.self_cloaked = 0;
                        hin.self_disabled = !vitals.alive;
                        hin.self_jumping = hyper_state.active;
                        if (ti >= 0) {
                            const nov_npc *tn = &traffic.npcs[ti];
                            const nov_govt *tg =
                                tn->gov >= 128
                                    ? nov_govt_get(&govts, tn->gov)
                                    : NULL;
                            hin.has_target = 1;
                            hin.target_disabled = tn->disabled;
                            hin.target_is_hector = tn->is_hector;
                            hin.target_is_player_escort = (tn->role == 1);
                            hin.target_govt_flags =
                                tg != NULL ? tg->flags : 0u;
                            hin.target_govt_flags2 =
                                tg != NULL ? tg->flags2 : 0u;
                            hin.target_hostile =
                                tn->ai_state == NOV_AI_ENGAGE;
                            hin.target_fof = tn->fof;
                            hin.player_respected =
                                pilot.combat_rating > 100 && pilot.legal >= 0;
                        }
                        nov_hail_try(&hin, &hout);
                        if (hout.result == NOV_HAIL_OK) {
                            char line[220];
                            const nov_npc *tn = &traffic.npcs[ti];
                            int shifted =
                                (SDL_GetModState() & KMOD_SHIFT) != 0;
                            if (nov_hail_message(&store, hout.msg,
                                                 rand() % 5, line,
                                                 sizeof(line)) == NOV_OK &&
                                line[0] != '\0') {
                                printf("%s: %s\n", tn->name, line);
                            }
                            /*
                             * Alt+Y = comm button 3, "ask for info".
                             * Your own escort gets PE's command menu
                             * instead, where D dismisses it.
                             */
                            if ((SDL_GetModState() & KMOD_ALT) != 0) {
                                if (nov_hail_is_own_escort(tn->role == 1,
                                                           tn->ai_type)) {
                                    printf("%s awaits orders. Press D to "
                                           "dismiss it.\n", tn->name);
                                    escort_hail_npc = ti;
                                } else {
                                    int imsg = nov_hail_info(
                                        tn->disabled,
                                        (hin.target_govt_flags2 &
                                         0x0001u) != 0u,
                                        hin.target_hostile,
                                        tn->fof != NOV_FOF_HOSTILE);
                                    if (imsg == NOV_HAIL_MSG_GREETING) {
                                        printf("%s: %s\n", tn->name,
                                               "(transmits its "
                                               "identification)");
                                    } else if (nov_hail_message(
                                                   &store, imsg,
                                                   rand() % 5, line,
                                                   sizeof(line)) ==
                                               NOV_OK) {
                                        printf("%s: %s\n", tn->name, line);
                                    }
                                }
                                (void)nov_sound_play("comm");
                                break;
                            }
                            /*
                             * Ctrl+Y = the comm dialog's bribe path
                             * (0047e470): an attacker that takes
                             * bribes names a price scaled by its mood.
                             */
                            if ((SDL_GetModState() & KMOD_CTRL) != 0 &&
                                hin.target_hostile) {
                                float mood = nov_hail_mood(rand(), rand(),
                                                           rand());
                                int bribable = nov_hail_bribable(
                                    hin.target_govt_flags, tn->ai_type,
                                    tn->is_hector);
                                int demand = nov_hail_bribe_demand(
                                    500 + tn->cls.cost / 100, mood);
                                /* Offer what PE's amount dialog would
                                 * default to: the demanded sum if the
                                 * player can cover it. */
                                int offer = pilot.credits >= demand
                                                ? demand
                                                : 0;
                                nov_hail_bribe_result br = nov_hail_bribe(
                                    bribable, offer, demand,
                                    pilot.credits);
                                if (bribable) {
                                    printf("%s demands %d credits.\n",
                                           tn->name, demand);
                                }
                                if (nov_hail_message(
                                        &store, nov_hail_bribe_msg(br),
                                        rand() % 5, line,
                                        sizeof(line)) == NOV_OK &&
                                    line[0] != '\0') {
                                    printf("%s: %s\n", tn->name, line);
                                }
                                if (br == NOV_HAIL_BRIBE_PAID) {
                                    /* PE: pay, it turns AiType 1 and
                                     * hyper-outs. */
                                    pilot.credits -= demand;
                                    traffic.npcs[ti].ai_type =
                                        NOV_AITYPE_WIMPY_TRADER;
                                    traffic.npcs[ti].ai_order =
                                        NOV_AIO_HYPOUT;
                                    traffic.npcs[ti].ai_state =
                                        NOV_AI_CRUISE;
                                    traffic.npcs[ti].took_damage = 0;
                                } else if (br ==
                                           NOV_HAIL_BRIBE_INSULTED) {
                                    /* PE FUN_00410700: it attacks. */
                                    traffic.npcs[ti].ai_state =
                                        NOV_AI_ENGAGE;
                                    traffic.npcs[ti].fof =
                                        NOV_FOF_HOSTILE;
                                }
                                (void)nov_sound_play("comm");
                                break;
                            }
                            /*
                             * Shift+Y = the comm dialog's "request
                             * assistance" button (0047e470 item 2):
                             * PE rolls a mood multiplier when the
                             * channel opens and answers from it.
                             */
                            if (shifted) {
                                nov_hail_assist_in ain;
                                int amsg;
                                int assist_always;
                                int assist_free;
                                memset(&ain, 0, sizeof(ain));
                                ain.target_disabled = tn->disabled;
                                ain.target_not_talkative =
                                    (hin.target_govt_flags2 & 0x0009u) != 0u;
                                ain.target_hostile = hin.target_hostile;
                                /* PE: low fuel (with a real tank) or
                                 * a disabled player — not hull damage. */
                                ain.player_in_trouble =
                                    (vitals.fuel < (int)NOV_HAIL_FUEL_LOW &&
                                     vitals.max_fuel > 0) ||
                                    !vitals.alive;
                                /* PE IsBusy: order outside {0,1,2,7,0x14}. */
                                ain.target_busy =
                                    tn->ai_order != NOV_AIO_HIJACK &&
                                    tn->ai_order != NOV_AIO_GOSTEL &&
                                    tn->ai_order != NOV_AIO_HYPOUT &&
                                    tn->ai_order != NOV_AIO_INSPECT;
                                ain.player_credits = pilot.credits;
                                ain.accepts = (rand() % 5) != 0;
                                ain.mood = nov_hail_mood(rand(), rand(),
                                                         rand());
                                /*
                                 * Rank 0x0400 (PE HailShip 0047ecb1):
                                 * assistance can always be requested —
                                 * skip the willingness and pay/refuse
                                 * path entirely and also summon the
                                 * ship's reinforcements. Rank 0x0800 /
                                 * gövt Flags2 0x0010 (0047ecc1/ecbf):
                                 * the help itself is free.
                                 */
                                assist_always = nov_rank_grants(
                                    &ranks, &govts, tn->gov,
                                    NOV_RANK_F_ALWAYS_ASSIST);
                                assist_free =
                                    assist_always ||
                                    nov_rank_grants(
                                        &ranks, &govts, tn->gov,
                                        NOV_RANK_F_FREE_REPAIR) ||
                                    (hin.target_govt_flags2 &
                                     NOV_GOVT2_ROADSIDE_ASSIST) != 0u;
                                if (assist_always) {
                                    ain.accepts = 1;
                                    ain.target_not_talkative = 0;
                                    ain.target_busy = 0;
                                }
                                amsg = nov_hail_assist(&ain);
                                if (amsg == NOV_HAIL_MSG_ON_MY_WAY &&
                                    !assist_free) {
                                    int fee = nov_hail_assist_price(
                                        pilot.credits, ain.mood,
                                        (hin.target_govt_flags &
                                         NOV_GOVT_GREEDY_BRIBE) != 0u,
                                        rand(), g_assist_refusals);
                                    if (pilot.credits < fee) {
                                        amsg = NOV_HAIL_MSG_PAY_FIRST;
                                        g_assist_refusals++;
                                    } else {
                                        printf("%s charges %d credits "
                                               "for the service.\n",
                                               tn->name, fee);
                                        pilot.credits -= fee;
                                        g_assist_refusals = 0;
                                    }
                                }
                                if (nov_hail_message(&store, amsg,
                                                     rand() % 5, line,
                                                     sizeof(line)) ==
                                        NOV_OK &&
                                    line[0] != '\0') {
                                    printf("%s: %s\n", tn->name, line);
                                }
                                if (amsg == NOV_HAIL_MSG_ON_MY_WAY) {
                                    /*
                                     * PE 00410c30 / 00410c70: clear the
                                     * grudge, target the player, and
                                     * take Refuel (9) — or Repair (0xF)
                                     * when the player is disabled.
                                     */
                                    nov_npc *an = &traffic.npcs[ti];
                                    nov_hail_dispatch dsp =
                                        nov_hail_dispatch_for(!vitals.alive);
                                    an->took_damage = 0;
                                    an->ai_state = NOV_AI_CRUISE;
                                    an->fof = NOV_FOF_FRIENDLY;
                                    an->has_dest = 0;
                                    an->ai_order =
                                        dsp == NOV_HAIL_DISPATCH_REPAIR
                                            ? NOV_AIO_REPAIR
                                            : NOV_AIO_REFUEL;
                                    an->assist_target = 1;
                                    /*
                                     * Rank 0x0400 also summons the
                                     * ship's reinforcements to help
                                     * (PE 00413610(ship, 1)). They
                                     * spawn on the ship's own side;
                                     * FOF sorts out whom they fight.
                                     */
                                    if (assist_always &&
                                        world.syst.reinforce_fleet >= 128) {
                                        int rfi =
                                            world.syst.reinforce_fleet - 128;
                                        const nov_flet *rf =
                                            (rfi >= 0 &&
                                             rfi < NOV_FLET_MAX &&
                                             flets.loaded[rfi])
                                                ? &flets.f[rfi]
                                                : NULL;
                                        nov_i16 ships[32];
                                        int rn2 = rf != NULL
                                            ? nov_flet_roster(
                                                  rf, ships,
                                                  (int)(sizeof(ships) /
                                                        sizeof(ships[0])),
                                                  flet_rnd)
                                            : 0;
                                        int k;
                                        int up = 0;
                                        for (k = 0; k < rn2; k++) {
                                            int slot =
                                                nov_traffic_spawn_special(
                                                    &traffic, &store,
                                                    ships[k],
                                                    player.body.x +
                                                        (float)(rand() %
                                                                800 - 400),
                                                    player.body.y +
                                                        (float)(rand() %
                                                                800 - 400),
                                                    (float)(rand() % 360),
                                                    NOV_FOF_FRIENDLY, 0);
                                            if (slot < 0) {
                                                break;
                                            }
                                            traffic.npcs[slot].gov =
                                                rf->govt;
                                            up++;
                                        }
                                        if (up > 0) {
                                            printf("%s summons a %s "
                                                   "escort to assist "
                                                   "you.\n",
                                                   tn->name, rf->name);
                                        }
                                    }
                                }
                            }
                            /*
                             * PE 00454910: a përs ship with a
                             * LinkMission and without flag 0x0200
                             * offers that mission when hailed.
                             * Accepting applies flag 0x0100 (retire
                             * the përs) and 0x0800 (it hyper-outs).
                             */
                            if (tn->pers_id >= 128) {
                                nov_pers pr;
                                if (nov_pers_load(&pr, &store,
                                                  tn->pers_id) == NOV_OK &&
                                    nov_pers_offers_mission(&pr)) {
                                    nov_misn_world mw;
                                    nov_misn def;
                                    nov_misn_world_init(&mw, &store,
                                                        world.syst.id, 0,
                                                        &cal);
                                    mw.ranks = &ranks;
                                    mw.legal = &legal;
                                    mw.legal_map = &legal_map;
                                    nov_type mt;
                                    const nov_res_ref *mref;
                                    nov_u32 mlen = 0;
                                    const nov_u8 *mblob = NULL;
                                    (void)nov_type_parse("misn", &mt);
                                    mref = nov_store_find(&store, &mt,
                                                          pr.link_mission);
                                    if (mref != NULL) {
                                        mblob = nov_store_data(&store, mref,
                                                               &mlen);
                                    }
                                    if (mblob != NULL &&
                                        nov_misn_parse(&def,
                                                       pr.link_mission,
                                                       mref->name, mblob,
                                                       (size_t)mlen) ==
                                            NOV_OK &&
                                        1) {
                                        /*
                                         * PE 00442510: the briefing is
                                         * dësc 4000+index, and Bible
                                         * Flags 0x0004 "Can't refuse
                                         * the mission" hides Cancel —
                                         * such offers are accepted at
                                         * once, the rest wait for Y/N.
                                         */
                                        nov_desc brief;
                                        if (nov_desc_load(
                                                &brief, &store,
                                                nov_misn_desc_id(
                                                    pr.link_mission)) ==
                                            NOV_OK) {
                                            printf("%s: %s\n", tn->name,
                                                   brief.text);
                                        }
                                        if (!nov_misn_can_refuse(&def)) {
                                            (void)nov_misn_accept(
                                                &missions, &def, &pilot,
                                                &mw);
                                            printf("Mission %d accepted "
                                                   "(cannot be "
                                                   "refused).\n",
                                                   (int)pr.link_mission);
                                        } else {
                                            pending_misn = def;
                                            pending_misn_id =
                                                pr.link_mission;
                                            printf("Accept this job? "
                                                   "(Y / N)\n");
                                        }
                                        if ((pr.flags &
                                             NOV_PERS_FLAG_HYPER_AFTER) !=
                                            0u) {
                                            traffic.npcs[ti].ai_order =
                                                NOV_AIO_HYPOUT;
                                        }
                                        if ((pr.flags &
                                             NOV_PERS_FLAG_DISABLE_AFTER) !=
                                            0u) {
                                            traffic.npcs[ti].pers_id = -1;
                                        }
                                        /*
                                         * PE 0041cf40: with përs flag
                                         * 0x0040 and a one-ship
                                         * mission, the person's hull
                                         * is replaced by the mission's
                                         * dëde ship, inheriting motion.
                                         */
                                        if ((pr.flags &
                                             NOV_PERS_FLAG_SHIP_SWAP) !=
                                                0u &&
                                            def.ship_count == 1 &&
                                            def.ship_dude >= 128) {
                                            int ns =
                                                nov_traffic_swap_mission_ship(
                                                    &traffic, &store, ti,
                                                    def.ship_dude,
                                                    def.ship_behav == 0
                                                        ? NOV_FOF_HOSTILE
                                                        : NOV_FOF_FRIENDLY);
                                            if (ns >= 0) {
                                                printf("%s's ship is "
                                                       "replaced by the "
                                                       "mission ship.\n",
                                                       pr.name);
                                            }
                                        }
                                    }
                                }
                            }
                            (void)nov_sound_play("comm");
                        } else if (hout.result == NOV_HAIL_TARGET_JUMPING ||
                                   hout.result == NOV_HAIL_NO_RESPONSE) {
                            char line[220];
                            int idx = hout.result == NOV_HAIL_TARGET_JUMPING
                                          ? 0x36
                                          : 0x35;
                            if (nov_strl_get_one(&store, 2002, idx, line,
                                                 sizeof(line)) == NOV_OK) {
                                printf("%s\n", line);
                            }
                        } else if (hout.result == NOV_HAIL_ERR_NO_TARGET) {
                            /*
                             * PE 00454910 stellar branch: with no ship
                             * selected the hail goes to the nearest
                             * stellar, which opens the stellar comm
                             * dialog 00480030. Its option 3 is the
                             * demand for tribute.
                             */
                            const nov_stellar *cws = nov_world_nearest(
                                &world, player.body.x, player.body.y, NULL);
                            nov_stellar *ws =
                                cws != NULL
                                    ? &world.stellars[cws - world.stellars]
                                    : NULL;

                            if (ws == NULL || !ws->valid) {
                                printf("Hail: nothing in range.\n");
                            } else if ((ws->spob.flags1 &
                                        NOV_SPOB_UNINHABITED) != 0u ||
                                       nov_spob_is_transit(&ws->spob)) {
                                /* PE refuses: nobody is listening. */
                                char line[220];
                                if (nov_strl_get_one(&store, 2002, 0x35,
                                                     line,
                                                     sizeof(line)) == NOV_OK) {
                                    printf("%s\n", line);
                                }
                            } else {
                                demand_tribute(ws, &traffic, &store, &pilot,
                                               &legal, &legal_map, &govts,
                                               world.syst.id);
                            }
                        } else {
                            printf("Hail: unable to transmit.\n");
                        }
                    }
                    break;
                case SDLK_b:
                case SDLK_RETURN:
                    if (mode == MODE_MAP && ev.key.keysym.sym == SDLK_b) {
                        map.show_borders = !map.show_borders;
                        printf("Borders %s.\n",
                               map.show_borders ? "shown" : "hidden");
                        break;
                    }
                    if (mode == MODE_SPACE && ev.key.keysym.sym == SDLK_b) {
                        /* PE FUN_00482940 boarding; disable thr Bible 33%/10%. */
                        int bi = nov_traffic_find_boardable(
                            &traffic, player.body.x, player.body.y, 200.0f);
                        if (bi < 0) {
                            printf("Board: no disabled ship in range "
                                   "(armor below 33%%/10%%, crew>0).\n");
                        } else {
                            nov_npc *bn = &traffic.npcs[bi];
                            int loot = 0;
                            int outcome;
                            int pcrew = player.cls.crew > 0 ? (int)player.cls.crew
                                                            : 5;
                            int pstr = player.cls.strength > 0
                                           ? (int)player.cls.strength
                                           : 100;
                            printf("Boarding %s (crew %d vs %d)…\n", bn->name,
                                   pcrew, (int)bn->cls.crew);
                            outcome = nov_traffic_board_attempt(
                                &traffic, bi, pcrew, pstr,
                                (unsigned)SDL_GetTicks() + (unsigned)bi * 17u,
                                &loot);
                            /* ShipGoal BOARD + PickupMode BOARD cargo pickup. */
                            if (outcome == 1 || outcome == 2) {
                                nov_misn_world mw;

                                nov_misn_world_init(&mw, &store, world.syst.id,
                                                    0, &cal);
                                mw.ranks = &ranks;
                                mw.legal = &legal;
                                mw.legal_map = &legal_map;
                                nov_misn_note_boarded(&missions, &pilot,
                                                      bn->role, &mw);
                            }
                            if (outcome == 1 && nov_escort_can_hire(&escorts)) {
                                int cr = pilot.credits;
                                int slot = nov_escort_hire(
                                    &escorts, &store, bn->ship_id, 0, &cr);
                                if (slot >= 0) {
                                    pilot.credits =
                                        cr + escorts.slots[slot].hire_cost;
                                    escorts.slots[slot].hire_cost = 0;
                                    printf("  Captured as escort %s.\n",
                                           escorts.slots[slot].name);
                                } else {
                                    printf("  Capture won but escort hire failed.\n");
                                }
                            } else if (outcome == 1) {
                                printf("  Captured but escort roster full "
                                       "(plunder salvage).\n");
                                pilot.credits += 1000;
                            } else if (outcome == 2) {
                                pilot.credits += loot;
                                printf("  Plundered %d cr.\n", loot);
                            } else {
                                printf("  Boarding failed (repelled).\n");
                            }
                            nov_traffic_despawn(&traffic, bi);
                        }
                    } else if (mode == MODE_HYPER && hyper.count > 0 &&
                        ev.key.keysym.sym == SDLK_RETURN) {
                        nov_i16 dest = hyper.id[hyper.selected];
                        if (begin_hyper_jump(&hyper_state, &player, &vitals,
                                                     &world, &pilot, &store, dest) == NOV_OK) {
                            /* The departure plays out over the next few seconds. */
                            mode = MODE_SPACE;
                        }
                    } else if (mode == MODE_LANDED && landed != NULL) {
                        if (land_screen == LAND_TRADE &&
                            (ev.key.keysym.sym == SDLK_b ||
                             ev.key.keysym.sym == SDLK_RETURN)) {
                            int price =
                                nov_trade_unit_price_mult(&landed->spob, trade_sel,
                                                      pilot.legal, 0);
                            if (price <= 0) {
                                printf("Trade: not available: %s\n",
                                       nov_trade_name(trade_sel));
                            } else if (nov_pilot_cargo_free(&pilot) < 1) {
                                printf("Trade: hold full (%d/%d)\n",
                                       nov_pilot_cargo_used(&pilot),
                                       pilot.cargo_cap);
                            } else if (pilot.credits < price) {
                                printf("Trade: need %d cr\n", price);
                            } else {
                                pilot.credits -= price;
                                pilot.cargo[trade_sel]++;
                                printf("Bought 1t %s for %d cr  hold %d  $%d\n",
                                       nov_trade_name(trade_sel), price,
                                       pilot.cargo[trade_sel], pilot.credits);
                            }
                        } else if (land_screen == LAND_HUB && hub_n > 0) {
                            activate_hub_service(
                                hub_ids[hub_sel], &mode, &landed, &land_screen,
                                &land_tex, &store, &outfit_shop, &ship_shop,
                                &player, &pilot, misn_offers, &misn_offer_count,
                                &misn_offer_sel, &misn_offer_loc,
                                &pui.offer_return, &missions,
                                &world, &escorts, &traffic, player.body.x,
                                player.body.y, &vitals, &cal, hub_ids,
                                &hub_n);
                        } else if (land_screen == LAND_OUTFIT &&
                                   outfit_shop.count > 0) {
                            const nov_outf *o =
                                &outfit_shop.items[outfit_shop.selected];
                            int owned = nov_pilot_owned(&pilot, o->id);
                            nov_i16 smass = player.cls.mass > 0 ? player.cls.mass
                                                                : player.cls.free_mass;
                            int mass = nov_outf_mass_tons(o, smass);
                            nov_i32 price = nov_outf_price(o, smass);
                            {
                            int emax = nov_pilot_effective_max(
                                &pilot, &store, o->id, (int)o->max);
                            if (o->max > 0 && owned >= emax) {
                                printf("Buy: already at max (%d) of %s.\n",
                                       emax, o->name);
                            } else if (pilot.credits < (int)price) {
                                printf("Buy: need %d cr (have %d).\n",
                                       (int)price, pilot.credits);
                            } else if (mass > pilot.free_mass) {
                                printf("Buy: need %d tons free (have %d).\n",
                                       mass, pilot.free_mass);
                            } else if (!nov_port_weapon_mount_fits(
                                           &player.cls, &pilot, &store, o)) {
                                /* Bible MaxGun / MaxTur. */
                                int gn = 0;
                                int tn = 0;
                                (void)nov_pilot_count_weapon_mounts(
                                    &pilot, &store, &gn, &tn);
                                printf("Buy: no free mount (%d/%d guns, "
                                       "%d/%d turrets).\n",
                                       gn,
                                       (int)player.cls.max_gun +
                                           pilot.max_gun_mod,
                                       tn,
                                       (int)player.cls.max_tur +
                                           pilot.max_tur_mod);
                            } else {
                                nov_desc d;
                                float sh = vitals.shields;
                                float ar = vitals.armor;
                                int fuel = vitals.fuel;
                                int deaths = vitals.deaths;
                                pilot.credits -= (int)price;
                                (void)nov_pilot_add_outf(&pilot, o->id, 1, price);
                                /*
                                 * Bible ModType 21 "clean legal record":
                                 * ModVal is the government to clear with,
                                 * or -1 for all. It fires once, on
                                 * purchase, rather than standing.
                                 */
                                if (o->mod_type == NOV_MOD_CLEAN_RECORD) {
                                    int sy;
                                    int cleared = 0;

                                    for (sy = 0; sy < NOV_LEGAL_MAX_SYST;
                                         sy++) {
                                        nov_i16 sg = legal_map.syst[sy].govt;

                                        if (sg < -1) {
                                            continue;
                                        }
                                        if (o->mod_val >= 0 &&
                                            sg != (nov_i16)o->mod_val) {
                                            continue;
                                        }
                                        if (nov_legal_get(&legal,
                                                          (nov_i16)sy) < 0) {
                                            nov_legal_set(&legal,
                                                          (nov_i16)sy, 0);
                                            cleared++;
                                        }
                                    }
                                    pilot.legal =
                                        nov_legal_get(&legal, world.syst.id);
                                    printf("Record cleared in %d system%s.\n",
                                           cleared, cleared == 1 ? "" : "s");
                                }
                                /* PE FUN_0048ea70: run OnPurchase set expression. */
                                if (o->on_purchase[0] != '\0') {
                                    nov_bits_ctx bctx;
                                    int gi;
                                    nov_bits_ctx_init(&bctx);
                                    (void)nov_bits_apply_ctx(&pilot.bits,
                                                             o->on_purchase,
                                                             &bctx);
                                    for (gi = 0; gi < bctx.n_grant_outf; gi++) {
                                        (void)nov_pilot_add_outf(
                                            &pilot, (nov_i16)bctx.grant_outf[gi],
                                            1, 0);
                                    }
                                    for (gi = 0; gi < bctx.n_delete_outf; gi++) {
                                        (void)nov_pilot_remove_outf(
                                            &pilot, (nov_i16)bctx.delete_outf[gi],
                                            1, NULL);
                                    }
                                }
                                /* PE FUN_0048ea70 path: rebuild hull+weapons from inv. */
                                if (nov_port_rebuild_ship(&player.cls, &store,
                                                          player.id, &pilot) ==
                                    NOV_OK) {
                                    nov_combat_free(&combat);
                                    nov_combat_init(&combat);
                                    (void)nov_combat_load_ship(&combat, &store,
                                                               &player.cls);
                                    nov_player_vitals_init(&vitals, &player.cls);
                                    vitals.shields =
                                        sh > vitals.max_shields ? vitals.max_shields
                                                               : sh;
                                    vitals.armor =
                                        ar > vitals.max_armor ? vitals.max_armor
                                                              : ar;
                                    vitals.fuel = fuel > vitals.max_fuel
                                                      ? vitals.max_fuel
                                                      : fuel;
                                    vitals.deaths = deaths;
                                    printf("Installed %s  (−%d cr, free %d t)  "
                                           "S/A/F %.0f/%.0f/%d spd %d weap %d\n",
                                           o->name, (int)price, pilot.free_mass,
                                           (double)vitals.max_shields,
                                           (double)vitals.max_armor,
                                           vitals.max_fuel, (int)player.cls.speed,
                                           player.cls.weapon_count);
                                } else if (o->mod_type == NOV_MOD_WEAPON ||
                                           o->mod_type == NOV_MOD_AMMO) {
                                    printf("Bought %s (inventory; weapon mount "
                                           "wiring later) −%d cr\n",
                                           o->name, (int)o->cost);
                                } else {
                                    printf("Bought %s (mod %d not applied yet) "
                                           "−%d cr\n",
                                           o->name, (int)o->mod_type,
                                           (int)o->cost);
                                }
                                if (nov_desc_load(&d, &store,
                                                  nov_outf_desc_id(o->id)) ==
                                    NOV_OK) {
                                    print_desc_preview("  ", d.text);
                                }
                            }
                            }
                        } else if (land_screen == LAND_SHIPYARD &&
                                   ship_shop.count > 0) {
                            const nov_ship_class *c =
                                &ship_shop.items[ship_shop.selected];
                            int trade = nov_port_trade_in_full(&player.cls, &pilot, &store);
                            int net = (int)c->cost - trade;
                            float px = player.body.x;
                            float py = player.body.y;
                            float ph = player.body.heading_deg;
                            if (net < 0) {
                                net = 0;
                            }
                            if (c->id == player.id) {
                                printf("Shipyard: already flying a %s.\n",
                                       c->name);
                            } else if (pilot.credits < net) {
                                printf("Shipyard: need %d cr (have %d, trade-in "
                                       "%d).\n",
                                       net, pilot.credits, trade);
                            } else if (game_ship_load(&player, &store, c->id) ==
                                       NOV_OK) {
                                pilot.credits -= net;
                                memset(pilot.inv, 0, sizeof(pilot.inv));
                                pilot.inv_count = 0;
                                pilot.free_mass =
                                    player.cls.free_mass > 0
                                        ? (int)player.cls.free_mass
                                        : 0;
                                player.body.x = px;
                                player.body.y = py;
                                player.body.heading_deg = ph;
                                player.body.vx = 0.0f;
                                player.body.vy = 0.0f;
                                (void)nov_combat_load_ship(&combat, &store,
                                                           &player.cls);
                                {
                                    int deaths = vitals.deaths;
                                    nov_player_vitals_init(&vitals, &player.cls);
                                    vitals.deaths = deaths;
                                    vitals.fuel = vitals.max_fuel;
                                }
                                if (tex != NULL) {
                                    SDL_DestroyTexture(tex);
                                    tex = NULL;
                                }
                                last_frame = -1;
                                nov_pilot_seed_stock(&pilot, &store, &player.cls);
                                {
                                    int cap = (int)player.cls.cargo;
                                    if (cap < 0) {
                                        cap = -cap;
                                    }
                                    pilot.cargo_cap = cap;
                                }
                                printf("Purchased %s for %d cr (trade-in %d). "
                                       "Credits %d.\n",
                                       player.cls.name, net, trade,
                                       pilot.credits);
                            } else {
                                printf("Shipyard: failed to load hull %d.\n",
                                       (int)c->id);
                            }
                        } else if (land_screen == LAND_MISSIONS &&
                                   misn_offer_count > 0) {
                            /* PE: open single-mission dialog before begin. */
                            pui.offer_return = LAND_MISSIONS;
                            land_screen = LAND_OFFER;
                            printf("Mission offer: %s  (Enter accept Esc refuse)\n",
                                   misn_offers[misn_offer_sel].def.name);
                        } else if (land_screen == LAND_BAR &&
                                   misn_offer_count > 0) {
                            /* PE: bar mission only via item 6; Enter mirrors it. */
                            pui.offer_return = LAND_BAR;
                            land_screen = LAND_OFFER;
                            printf("Bar mission: %s\n",
                                   misn_offers[misn_offer_sel].def.name);
                        } else if (land_screen == LAND_OFFER &&
                                   misn_offer_count > 0) {
                            /* PE FUN_00442510 → FUN_0043f100 beginning mission. */
                            const nov_misn *m =
                                &misn_offers[misn_offer_sel].def;
                            nov_misn_world mw;
                            int slot;
                            nov_misn_world_init(&mw, &store, world.syst.id,
                                                landed->spob.id, &cal);
                            mw.ranks = &ranks;
            mw.legal = &legal;
            mw.legal_map = &legal_map;
                            slot = nov_misn_accept(&missions, m, &pilot, &mw);
                            if (slot < 0) {
                                printf("Cannot accept (log full or no cargo "
                                       "space).\n");
                            } else {
                                nov_misn_active *a = &missions.active[slot];
                                nov_misn_set_kill_baseline(&missions, slot,
                                                           traffic.kill_count);
                                printf("Accepted: %s\n", m->name);
                                printf("  travel spob %d  return spob %d  "
                                       "pay %d  day %d\n",
                                       (int)a->travel_spob, (int)a->return_spob,
                                       (int)m->pay_val, cal.day + 1);
                                if (a->cargo_qty > 0) {
                                    printf("  cargo %d t type %d  picked=%d\n",
                                           a->cargo_qty, a->cargo_type,
                                           a->cargo_picked);
                                }
                                if (a->kills_needed > 0) {
                                    printf("  bounty: destroy %d ships\n",
                                           a->kills_needed);
                                }
                                if (a->escort_required) {
                                    printf("  escort goal: keep wingman alive\n");
                                }
                            }
                            land_screen = pui.offer_return != 0
                                              ? pui.offer_return
                                              : LAND_MISSIONS;
                        } else if (land_screen == LAND_BAR) {
                            land_screen = LAND_HUB;
                        }
                    } else if (mode == MODE_SPACE &&
                               ev.key.keysym.sym == SDLK_RETURN) {
                        if (land_dwell >= NOV_LAND_DWELL_S) {
                            land_tgt = nov_world_land_target(
                                &world, player.body.x, player.body.y,
                                player.body.vx, player.body.vy, 0.0f);
                            if (land_tgt != NULL) {
                                mode = MODE_LANDED;
                                landed = land_tgt;
                                player.body.vx = 0.0f;
                                player.body.vy = 0.0f;
                                land_dwell = 0.0f;
                                enter_landed(land_tgt, &store, ren, &land_tex,
                                             &land_screen, hub_ids, &hub_n,
                                             &hub_sel, &vitals, &missions,
                                             &pilot, &cal, escorts.count,
                                             world.syst.id, misn_offers,
                                             &misn_offer_count,
                                             &misn_offer_sel, &misn_offer_loc,
                                             &ambient_timer);
                                nov_port_ui_bind_hub(&pui, hub_ids, hub_n);
                            }
                        }
                    }
                    break;
                case SDLK_a:
                    /* Abort first abortable active mission (T3.c3). */
                    if (mode == MODE_LANDED &&
                        (land_screen == LAND_MISSIONS ||
                         land_screen == LAND_HUB || land_screen == LAND_BAR)) {
                        nov_misn_world mw;
                        nov_misn_world_init(&mw, &store, world.syst.id,
                                            landed ? landed->spob.id : 0, &cal);
                        mw.ranks = &ranks;
            mw.legal = &legal;
            mw.legal_map = &legal_map;
                        if (nov_misn_abort_first(&missions, &pilot, &mw) < 0) {
                            printf("No abortable active mission.\n");
                        }
                    }
                    break;
                case SDLK_F5: {
                    /* S8 pilot save — NOVP v2 (docs/re/pilot-save.md). */
                    nov_save_blob blob;
                    char path[512];
                    build_save_blob(&blob, &pilot, &player, &vitals, &cal,
                                    world.syst.id, &escorts, &legal,
                                    &missions);
                    ensure_pilots_dir(root);
                    snprintf(path, sizeof(path), "%s/Pilots/%s",
                             root != NULL && root[0] != '\0' ? root
                                                             : "EV Nova",
                             pilot_file);
                    if (nov_save_write(path, &blob) == NOV_OK) {
                        printf("Saved pilot → %s  (missions %d)\n", path,
                               blob.mission_count);
                    } else {
                        printf("Save failed: %s\n", path);
                    }
                    break;
                }
                case SDLK_F9: {
                    nov_save_blob blob;
                    char path[512];
                    int slot;
                    int saved_fuel;
                    int deaths;
                    snprintf(path, sizeof(path), "%s/Pilots/%s",
                             root != NULL && root[0] != '\0' ? root
                                                             : "EV Nova",
                             pilot_file);
                    if (nov_save_read(path, &blob) != NOV_OK) {
                        printf("Load failed: %s\n", path);
                        break;
                    }
                    pilot.credits = blob.credits;
                    for (slot = 0; slot < 6; slot++) {
                        pilot.cargo[slot] = blob.cargo[slot];
                    }
                    pilot.bits = blob.bits;
                    pilot.inv_count = blob.inv_count;
                    memcpy(pilot.inv, blob.inv, sizeof(pilot.inv));
                    escorts = blob.escorts;
                    cal.day = blob.day;
                    saved_fuel = blob.fuel;
                    deaths = vitals.deaths;
                    nov_save_unpack_pilot_meta(&blob, &pilot);
                    nov_legal_init(&legal, &legal_map, &govts);
                    nov_save_unpack_legal(&blob, &legal);
                    nov_save_unpack_missions(&blob, &missions, &store);
                    if (blob.ship_id >= 128) {
                        (void)game_ship_load(&player, &store, blob.ship_id);
                    }
                    (void)nov_port_rebuild_ship(&player.cls, &store, player.id,
                                                &pilot);
                    nov_combat_free(&combat);
                    nov_combat_init(&combat);
                    (void)nov_combat_load_ship(&combat, &store, &player.cls);
                    /* Match outfit-buy path: re-init vitals from rebuilt hull. */
                    nov_player_vitals_init(&vitals, &player.cls);
                    vitals.fuel = saved_fuel > vitals.max_fuel ? vitals.max_fuel
                                                              : saved_fuel;
                    vitals.deaths = deaths;
                    if (blob.syst_id >= 128) {
                        if (blob.syst_id != world.syst.id) {
                            (void)nov_world_load_system(&world, &store,
                                                        blob.syst_id);
                            place_at_first_stellar(&player, &world);
                        }
                        if (mode == MODE_SPACE) {
                            nov_traffic_free(&traffic);
                            nov_traffic_init(&traffic);
                            respawn_system_traffic(&traffic, &store, world.syst.id,
                                                   player.body.x, player.body.y);
                            respawn_escorts(&escorts, &traffic, &store,
                                            player.body.x, player.body.y, pilot.strict);
                            /* Clear spawn flags so mid-mission specials reappear. */
                            respawn_mission_specials(&missions, &traffic, &store,
                                                     world.syst.id, player.body.x,
                                                     player.body.y);
                        }
                    }
                    printf("Loaded pilot from %s  $%d day %d ship %d misn %d\n",
                           path, pilot.credits, cal.day + 1, (int)player.id,
                           missions.active_count);
                    break;
                }
                case SDLK_r:
                    /* Debug teleport + top-up; not a shipping control. */
                    if (mode == MODE_SPACE && debug_keys) {
                        place_at_first_stellar(&player, &world);
                        nov_player_vitals_refill(&vitals);
                    }
                    break;
                case SDLK_LEFTBRACKET:
                    if (mode != MODE_HYPER && scale > 1) {
                        scale--;
                    }
                    break;
                case SDLK_RIGHTBRACKET:
                    if (mode != MODE_HYPER && scale < 12) {
                        scale++;
                    }
                    break;
                case SDLK_COMMA:
                    if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected =
                            (hyper.selected + hyper.count - 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_SPACE && debug_keys) {
                        /*
                         * Debug ship-class cycling. It also resets the
                         * pilot, so on a shipping build it is off: a
                         * stray keypress turning your Starbridge into a
                         * Shuttle and wiping your outfits is not a
                         * control the original has.
                         */
                        if (tex != NULL) {
                            SDL_DestroyTexture(tex);
                            tex = NULL;
                        }
                        last_frame = -1;
                        (void)game_ship_next(&player, &store, -1);
                        (void)nov_combat_load_ship(&combat, &store, &player.cls);
                        nov_player_vitals_init(&vitals, &player.cls);
                        nov_pilot_init(&pilot, &player.cls, pilot.credits);
                        nov_pilot_seed_stock(&pilot, &store, &player.cls);
                    }
                    break;
                case SDLK_PERIOD:
                    if (mode == MODE_HYPER && hyper.count > 0) {
                        hyper.selected = (hyper.selected + 1) % hyper.count;
                        printf("Hyper: %s (#%d)\n", hyper.name[hyper.selected],
                               (int)hyper.id[hyper.selected]);
                    } else if (mode == MODE_SPACE && debug_keys) {
                        /*
                         * Debug ship-class cycling. It also resets the
                         * pilot, so on a shipping build it is off: a
                         * stray keypress turning your Starbridge into a
                         * Shuttle and wiping your outfits is not a
                         * control the original has.
                         */
                        if (tex != NULL) {
                            SDL_DestroyTexture(tex);
                            tex = NULL;
                        }
                        last_frame = -1;
                        (void)game_ship_next(&player, &store, +1);
                        (void)nov_combat_load_ship(&combat, &store, &player.cls);
                        nov_player_vitals_init(&vitals, &player.cls);
                        nov_pilot_init(&pilot, &player.cls, pilot.credits);
                        nov_pilot_seed_stock(&pilot, &store, &player.cls);
                    }
                    break;
                case SDLK_SPACE:
                    if (mode == MODE_SPACE) {
                        fire_primary = 1;
                    }
                    break;
                case SDLK_x:
                    if (mode == MODE_SPACE) {
                        fire_secondary = 1;
                    }
                    break;
                default:
                    break;
                }
            }
        }

        /*
         * Debug: NOV_KEYS="p" injects hotkeys, one per frame, so headless
         * captures can drive the UI (screenshot/CI only). It runs on the
         * main menu and, once a game is under way, in flight — which is
         * what lets an in-flight key like J be checked without a display.
         */
        if (menu_phase == 1 || mode == MODE_SPACE) {
            const char *inject = getenv("NOV_KEYS");
            /* One key per frame: modals consume input the frame they open. */
            if (inject != NULL && keys_injected < (int)strlen(inject)) {
                char c = inject[keys_injected];

                /* '.' is a no-op tick, to wait for a screen to settle. */
                if (c != '.') {
                    SDL_Event ke;

                    memset(&ke, 0, sizeof(ke));
                    ke.type = SDL_KEYDOWN;
                    ke.key.keysym.sym = (SDL_Keycode)c;
                    SDL_PushEvent(&ke);
                }
                keys_injected++;
            }
        }

        /*
         * Commit modal results (PE: each 00486ed0 branch acts after its
         * dialog returns). OK applies, Cancel discards; both close.
         */
        if (mode == MODE_MENU && menu_overlay != 0 &&
            menu_dlg_action != NOV_DLG_ACT_NONE) {
            int act = menu_dlg_action;
            int ovl = menu_overlay;
            menu_dlg_action = NOV_DLG_ACT_NONE;
            (void)nov_sound_play("snd-601");

            if (ovl == 1 && act == NOV_DLG_ACT_KEYS) {
                /* "Key Settings" swaps the prefs dialog for DITL 4002. */
                keys_backup = prefs.keys;
                keys_armed = -1;
                build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                                  keys_ditl_ok, keys_armed);
                menu_overlay = 5;
            } else if (ovl == 5) { /* Key Settings */
                if (act == NOV_DLG_ACT_KEYS) {
                    /* "Set Default" restores the built-in bindings. */
                    nov_keys_defaults(&prefs.keys);
                    keys_armed = -1;
                    build_keys_dialog(&menu_dlg, &prefs.keys, &keys_ditl,
                                      keys_ditl_ok, keys_armed);
                } else {
                    if (act == NOV_DLG_ACT_OK) {
                        (void)nov_prefs_save(&prefs, root);
                        printf("Key settings saved.\n");
                    } else {
                        prefs.keys = keys_backup;
                        printf("Key settings cancelled.\n");
                    }
                    keys_armed = -1;
                    build_prefs_dialog(&menu_dlg, &prefs, &prefs_ditl,
                                       prefs_ditl_ok, &store);
                    menu_overlay = 1;
                }
            } else if (ovl == 1) { /* Preferences */
                if (act == NOV_DLG_ACT_OK) {
                    (void)nov_prefs_save(&prefs, root);
                    apply_prefs(&prefs, win);
                    printf("Preferences saved (volume %d, brightness %d, "
                           "glows %s, windowed %s).\n",
                           prefs.volume, prefs.brightness,
                           prefs.engine_glows ? "on" : "off",
                           prefs.windowed ? "yes" : "no");
                } else {
                    (void)nov_prefs_load(&prefs, root); /* discard edits */
                    apply_prefs(&prefs, win);
                    printf("Preferences cancelled.\n");
                }
                menu_overlay = 0;
                SDL_StopTextInput();
            } else if (ovl == 2) { /* About */
                menu_overlay = 0;
            } else if (ovl == 3) { /* New pilot */
                if (act == NOV_DLG_ACT_OK) {
                    nov_char start_char;
                    nov_pilot_init(&pilot, &player.cls, 0);
                    snprintf(pilot.name, sizeof(pilot.name), "%s",
                             newp_name[0] != '\0' ? newp_name : "Captain");
                    snprintf(pilot.ship_name, sizeof(pilot.ship_name), "%s",
                             newp_ship[0] != '\0' ? newp_ship : "Starbird");
                    pilot.gender = newp_gender != 0;
                    pilot.strict = newp_strict != 0;
                    nov_misn_log_init(&missions);
                    nov_escort_init(&escorts);
                    nov_calendar_init(&cal);
                    /*
                     * PE NewPilot 00489d70 seeds everything from the chär
                     * template; with no chär in the scenario nov_char_default
                     * hands back the engine's own fallbacks instead.
                     */
                    if (nov_char_default(&start_char, &store) != NOV_OK) {
                        printf("No chär resource; using built-in start.\n");
                    }
                    /*
                     * --ship overrides the template's hull, for looking at
                     * a specific ship without hunting for a pilot that
                     * flies one.
                     */
                    if (ship_override >= 128) {
                        start_char.ship_index =
                            (nov_i16)(ship_override - 128);
                        printf("Starting ship overridden to %d.\n",
                               (int)ship_override);
                    }
                    apply_char_start(&start_char, &store, &pilot, &player,
                                     &world, &hyper, &cal, &legal, &legal_map,
                                     &govts);
                    nov_pilot_seed_stock(&pilot, &store, &player.cls);
                    (void)nov_port_rebuild_ship(&player.cls, &store, player.id,
                                                &pilot);
                    nov_combat_free(&combat);
                    nov_combat_init(&combat);
                    (void)nov_combat_load_ship(&combat, &store, &player.cls);
                    nov_player_vitals_init(&vitals, &player.cls);
                    /* PE phase 0: the OnStart bit string runs last. */
                    if (start_char.on_start[0] != '\0') {
                        (void)nov_bits_apply(&pilot.bits, start_char.on_start);
                    }
                    menu_pilot_loaded = 1;
                    menu_sel = NOV_MENU_RESUME;
                    /*
                     * PE NewPilot writes the pilot file right away (name
                     * from FUN_00497900); F5/F9 then stick to it.
                     */
                    {
                        nov_save_blob blob;
                        char path[600];
                        const char *base;
                        ensure_pilots_dir(root);
                        pilot_file_path_new(path, sizeof(path), root,
                                            newp_file);
                        base = strrchr(path, '/');
                        snprintf(pilot_file, sizeof(pilot_file), "%.79s",
                                 base != NULL ? base + 1 : path);
                        build_save_blob(&blob, &pilot, &player, &vitals,
                                        &cal, world.syst.id, &escorts,
                                        &legal, &missions);
                        if (nov_save_write(path, &blob) == NOV_OK) {
                            printf("Pilot file created: %s\n", path);
                        } else {
                            printf("Pilot file save FAILED: %s\n", path);
                        }
                    }
                    {
                        char datebuf[96];
                        nov_calendar_format(&cal, &store, datebuf,
                                            sizeof(datebuf));
                        printf("New pilot %s aboard %s (%s%s) — $%d, %s, "
                               "%s in %s. Enter Ship (E) to fly.\n",
                               pilot.name, pilot.ship_name,
                               pilot.gender ? "male" : "female",
                               pilot.strict ? ", strict" : "",
                               pilot.credits, player.cls.name, datebuf,
                               world.syst.name);
                    }
                } else {
                    printf("New pilot cancelled.\n");
                }
                menu_overlay = 0;
                SDL_StopTextInput();
            } else if (ovl == 4) { /* Open pilot */
                if (act == NOV_DLG_ACT_OK && open_count > 0 &&
                    open_sel >= 0 && open_sel < open_count &&
                    strstr(open_names[open_sel], ".plt") != NULL) {
                    /* CE .plt import (PilotFileRead 004cb260 port). */
                    char path[600];
                    static nov_plt plt;
                    snprintf(path, sizeof(path), "%s/Pilots/%s", root,
                             open_names[open_sel]);
                    if (nov_plt_load(&plt, path) == NOV_OK &&
                        game_ship_load(&player, &store,
                                       (nov_i16)(128 + plt.ship_class)) ==
                            NOV_OK) {
                        int oi;
                        nov_pilot_init(&pilot, &player.cls, plt.credits);
                        pilot.credits = plt.credits;
                        for (oi = 0; oi < 6; oi++) {
                            pilot.cargo[oi] = plt.cargo[oi];
                        }
                        for (oi = 0; oi < 0x200; oi++) {
                            if (plt.outfits[oi] > 0) {
                                (void)nov_pilot_add_outf(
                                    &pilot, (nov_i16)(128 + oi),
                                    plt.outfits[oi], 0);
                            }
                        }
                        pilot.bits = plt.bits;
                        pilot.combat_rating = plt.rating;
                        {
                            int vi;
                            for (vi = 0; vi < 0x800; vi++) {
                                if (plt.visited[vi] != 0) {
                                    nov_pilot_spob_mark_visited(
                                        &pilot, (nov_i16)(128 + vi));
                                }
                            }
                        }
                        {
                            nov_ship_class rebuilt;
                            if (nov_port_rebuild_ship(&rebuilt, &store,
                                                      player.id,
                                                      &pilot) == NOV_OK) {
                                player.cls = rebuilt;
                            }
                        }
                        nov_player_vitals_init(&vitals, &player.cls);
                        nov_misn_log_init(&missions);
                        nov_escort_init(&escorts);
                        nov_calendar_init(&cal);
                        nov_legal_init(&legal, &legal_map, &govts);
                        place_at_first_stellar(&player, &world);
                        menu_pilot_loaded = 1;
                        menu_sel = NOV_MENU_RESUME;
                        snprintf(pilot_file, sizeof(pilot_file), "%s",
                                 open_names[open_sel]);
                        printf("Imported CE pilot %s — ship %d, $%d, "
                               "%d outfit stacks. Enter Ship (E).\n",
                               open_names[open_sel], (int)player.id,
                               pilot.credits, pilot.inv_count);
                    } else {
                        printf("CE pilot import failed: %s\n", path);
                    }
                    menu_overlay = 0;
                } else if (act == NOV_DLG_ACT_OK && open_count > 0 &&
                    open_sel >= 0 && open_sel < open_count) {
                    char path[600];
                    nov_save_blob blob;
                    snprintf(path, sizeof(path), "%s/Pilots/%s", root,
                             open_names[open_sel]);
                    if (nov_save_read(path, &blob) == NOV_OK) {
                        apply_save_blob(&blob, &pilot, &player, &vitals,
                                        &combat, &missions, &escorts, &cal,
                                        &world, &store, &hyper);
                        nov_legal_init(&legal, &legal_map, &govts);
                        nov_save_unpack_legal(&blob, &legal);
                        pilot.legal = nov_legal_get(&legal, world.syst.id);
                        menu_pilot_loaded = 1;
                        menu_sel = NOV_MENU_RESUME;
                        /* F5/F9 keep saving to the opened file (PE). */
                        snprintf(pilot_file, sizeof(pilot_file), "%s",
                                 open_names[open_sel]);
                        printf("Opened %s — %s $%d day %d. Enter Ship (E).\n",
                               open_names[open_sel],
                               pilot.name[0] ? pilot.name : "(unnamed)",
                               pilot.credits, cal.day + 1);
                    } else {
                        printf("Open pilot: failed to read %s\n", path);
                    }
                } else if (act == NOV_DLG_ACT_OK) {
                    printf("Open pilot: no file selected.\n");
                }
                menu_overlay = 0;
            } else if (ovl == 5) { /* Confirm (ALRT STR# 140) */
                menu_overlay = 0;
                if (act == NOV_DLG_ACT_OK && confirm_kind == 1) {
                    menu_confirm_new = 1; /* next N press starts fresh */
                    /* PE re-rolls STR# 128 defaults on every entry. */
                    if (nov_strl_get_one(&store, 128, rand() % 3 + 1,
                                         newp_name,
                                         sizeof(newp_name)) != NOV_OK) {
                        snprintf(newp_name, sizeof(newp_name), "%s",
                                 "Captain");
                    }
                    if (nov_strl_get_one(&store, 128, rand() % 3 + 4,
                                         newp_ship,
                                         sizeof(newp_ship)) != NOV_OK) {
                        snprintf(newp_ship, sizeof(newp_ship), "%s",
                                 "Starbird");
                    }
                    if (nov_strl_get_one(&store, 128, rand() % 3 + 7,
                                         newp_file,
                                         sizeof(newp_file)) != NOV_OK) {
                        snprintf(newp_file, sizeof(newp_file), "%s",
                                 "New Pilot");
                    }
                    newp_gender = 1;
                    newp_strict = 0;
                    build_new_pilot_dialog(&menu_dlg, newp_name,
                                           sizeof(newp_name), newp_ship,
                                           sizeof(newp_ship), newp_file,
                                           sizeof(newp_file), &newp_gender,
                                           &newp_strict);
                    menu_overlay = 3;
                    SDL_StartTextInput();
                } else if (act == NOV_DLG_ACT_OK && confirm_kind == 2) {
                    running = 0;
                }
                confirm_kind = 0;
            }
        }

        now = SDL_GetTicks();
        dt = (float)(now - prev_ticks) / 1000.0f;
        prev_ticks = now;
        if (dt > 0.05f) {
            dt = 0.05f;
        }
        if (dt < 0.0f) {
            dt = 0.0f;
        }

        nov_sound_tick(dt);

        /*
         * PE reports every 0x78 ticks of its 60 Hz clock, i.e. two seconds,
         * as frames * 60 / elapsed_ticks rounded.
         */
        if (fps_show) {
            Uint32 fnow = SDL_GetTicks();

            fps_frames++;
            if (fnow - fps_since >= 2000u) {
                char fbuf[32];
                int n = (int)((float)fps_frames * 1000.0f /
                                  (float)(fnow - fps_since) +
                              0.5f);

                if (nov_strl_get_one(&store, 2002, 283, fbuf,
                                     sizeof(fbuf)) != NOV_OK) {
                    snprintf(fbuf, sizeof(fbuf), "%s", "fps");
                }
                printf("%d %s\n", n, fbuf);
                fps_frames = 0;
                fps_since = fnow;
            }
        }

        /*
         * Ambient spaceport sound upkeep. A looped sound (timer 0) is
         * restarted whenever it has stopped; a timed one replays every
         * 8-16 s. A negative timer means this stellar has no ambient.
         */
        if (mode == MODE_LANDED && landed != NULL &&
            landed->spob.cust_snd_id >= 128 && ambient_timer >= 0.0f) {
            char tag[32];

            snprintf(tag, sizeof(tag), "snd-%d",
                     (int)landed->spob.cust_snd_id);
            if (ambient_timer == 0.0f) {
                /*
                 * Looped (spöb Flags2 0x0010): PE restarts the sound
                 * whenever FUN_004d6770 reports it has stopped. The sound
                 * layer now tracks how long each cue lasts, taken from the
                 * snd resource, so the same test works here.
                 */
                if (!nov_sound_playing(tag)) {
                    (void)nov_sound_play_for(
                        tag, snd_duration(&store, landed->spob.cust_snd_id));
                }
            } else {
                ambient_timer -= dt;
                if (ambient_timer <= 0.0f) {
                    (void)nov_sound_play(tag);
                    ambient_timer = (float)(480 + rand() % 480) / 60.0f;
                }
            }
        }

        if (mode == MODE_SPACE) {
            player_frame pf;

            nov_profile_begin(2); /* UpdatePlayer */
            pf.keys = SDL_GetKeyboardState(NULL);
            pf.km = &prefs.keys;
            pf.player = &player; pf.vitals = &vitals; pf.pilot = &pilot;
            pf.combat = &combat; pf.world = &world; pf.traffic = &traffic;
            pf.store = &store; pf.dt = dt; pf.cal = &cal;
            pf.missions = &missions; pf.escorts = &escorts; pf.legal = &legal;
            pf.hyper_state = &hyper_state; pf.hyper = &hyper;
            pf.galaxy = &galaxy; pf.nebulae = &nebulae;
            pf.active_nebu = &active_nebu; pf.ren = ren;
            pf.nebu_tex = &nebu_tex; pf.nebu_w = &nebu_w; pf.nebu_h = &nebu_h;
            pf.fire_primary = &fire_primary;
            pf.fire_secondary = &fire_secondary;
            pf.afterburning = &afterburning; pf.ab_drain = &ab_drain;
            pf.fuel_regen_accum = &fuel_regen_accum;
            pf.fuel_tenths = &fuel_tenths; pf.land_dwell = &land_dwell;
            pf.tex = &tex; pf.last_frame = &last_frame;
            update_player(&pf);
            nov_profile_end(2);

            nov_combat_step(&combat, dt);
            nov_world_step(&world, dt);
            /*
             * PE AI layer: govt-derived FOF, then the per-AiType order
             * decision (docs/re/ai-and-npcs.md) before motion/steering.
             */
            /*
             * Destinations first: an idle ship must see "a stellar is
             * available" so it picks GoStel instead of leaving the system.
             */
            assign_traffic_destinations(&traffic, &world);
            /* PE: the player has no govt; hostility is legal-record based. */
            nov_traffic_refresh_fof(&traffic, &govts, &ranks, (nov_i16)-1,
                                    pilot.legal);
            {
                int ni;
                for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
                    nov_npc *n = &traffic.npcs[ni];
                    float ndx;
                    float ndy;
                    int hostile_near;
                    if (!n->alive || n->role == 1) {
                        continue; /* wingmen use the escort path */
                    }
                    ndx = player.body.x - n->body.x;
                    ndy = player.body.y - n->body.y;
                    hostile_near = n->fof == NOV_FOF_HOSTILE && vitals.alive;
                    /*
                     * PE: hyper out only as the fallback when no stellar is
                     * available — not gated on the player's fuel.
                     */
                    nov_npc_ai_order_step(n, &govts, ndx, ndy, hostile_near,
                                          vitals.alive, hostile_near,
                                          !n->has_dest,
                                          traffic.player_scanned);
                }
            }
            /*
             * PE 00401800: an inspecting police ship that gets within
             * 100px of the player on both axes resolves the scan (a
             * 76-in-100 roll per frame, so it lands almost at once).
             * Mission cargo whose ScanMask overlaps the government's
             * is confiscated: the mission fails, the smuggling crime
             * is queued, ScanFine (flat, or -N = N% of cash) is
             * deducted, and the ship turns on you. A clean scan just
             * marks you scanned for this system visit. Jünk cargo and
             * cloak-based unscannability are not modelled yet.
             */
            if (!traffic.player_scanned && vitals.alive) {
                int si;

                for (si = 0; si < NOV_MAX_NPCS; si++) {
                    nov_npc *sn = &traffic.npcs[si];
                    const nov_govt *sg;
                    float sdx;
                    float sdy;
                    int slot;

                    if (!sn->alive || sn->role != 0 ||
                        sn->ai_order != NOV_AIO_INSPECT) {
                        continue;
                    }
                    sdx = player.body.x - sn->body.x;
                    sdy = player.body.y - sn->body.y;
                    if (fabsf(sdx) > 100.0f || fabsf(sdy) > 100.0f) {
                        continue;
                    }
                    if (rand() % 100 > 75) {
                        continue;
                    }
                    sg = nov_govt_get(&govts, sn->gov);
                    if (sg == NULL) {
                        continue;
                    }
                    traffic.player_scanned = 1;
                    slot = nov_misn_contraband_slot(&missions,
                                                    sg->scan_mask);
                    if (slot >= 0) {
                        char sl[160];
                        nov_misn_world mw;
                        int attack = 0;
                        int fine = nov_legal_scan_fine(&govts, sn->gov,
                                                       pilot.legal, 1,
                                                       pilot.credits,
                                                       &attack);

                        if (nov_strl_get_one(&store, 2002, 286, sl,
                                             sizeof(sl)) == NOV_OK) {
                            printf("%s: %s\n", sn->name, sl);
                        }
                        nov_misn_world_init(&mw, &store, world.syst.id, 0,
                                            &cal);
                        mw.ranks = &ranks;
                        mw.legal = &legal;
                        mw.legal_map = &legal_map;
                        nov_misn_fail_scanned(&missions, slot, &pilot,
                                              &mw);
                        nov_traffic_push_crime(&traffic, sn->gov,
                                               NOV_CRIME_SMUGGLE);
                        if (fine > 0) {
                            printf("You have been fined %d credits.\n",
                                   fine);
                            pilot.credits -= fine;
                        }
                        /*
                         * PE: the scanner turns on you (order 4). The
                         * grudge flag keeps it hostile through the
                         * per-frame FOF refresh.
                         */
                        sn->fof = NOV_FOF_HOSTILE;
                        sn->ai_state = NOV_AI_ENGAGE;
                        sn->took_damage = 1;
                    } else {
                        int attack = 0;

                        (void)nov_legal_scan_fine(&govts, sn->gov,
                                                  pilot.legal, 0,
                                                  pilot.credits, &attack);
                        if (attack) {
                            sn->fof = NOV_FOF_HOSTILE;
                            sn->ai_state = NOV_AI_ENGAGE;
                            sn->took_damage = 1;
                        } else {
                            printf("%s scans your ship and moves on.\n",
                                   sn->name);
                        }
                    }
                    break;
                }
            }
            /* PE CalcAIOdds context: govt pools + rating-scaled player. */
            /*
             * Asteroids (PE frame slots 15 and 23: spawn 00421830, update
             * 00436910). The field re-fills toward the system's Asteroids
             * count and each rock drifts and spins.
             */
            if (roid_syst != world.syst.id) {
                roid_syst = world.syst.id;
                nov_asteroid_field_enter(&roids, &store, &world.syst);
            }
            nov_asteroid_spawn(&roids, player.body.x, player.body.y,
                               nov_status_view_w(&sbar, win_w), win_h,
                               star_rnd);
            nov_asteroid_step(&roids, dt);
            /*
             * PE 0042cd10 also owns stellar animation: AnimDelay paces
             * it, Frame0Bias holds frame 0, and Flags2 0x0080 flips
             * which state moves.
             */
            {
                int si2;

                for (si2 = 0; si2 < world.stellar_count; si2++) {
                    nov_stellar_anim_step(&world.stellars[si2], dt,
                                          star_rnd);
                }
            }
            /*
             * The player's guided shots track their target, and the
             * target's jamming gets a roll against each new seeker
             * (Bible gövt InhJam vs wëap JamVuln).
             */
            /* A ship that went through a gate lights it as it passes. */
            {
                nov_i16 gu = nov_traffic_take_gate_used(&traffic);

                if (gu >= 128) {
                    int gi;

                    for (gi = 0; gi < world.stellar_count; gi++) {
                        if (world.stellars[gi].spob.id == gu) {
                            world.stellars[gi].gate_active = NOV_GATE_LIT_S;
                            break;
                        }
                    }
                }
            }
            /*
             * Sensor interference: one roll per frame decides whether the
             * scope is blanked (PE 0045d030), with ModType 24 subtracting
             * from the system's Interference.
             */
            sbar.radar_blank = nov_interf_blank(
                (int)world.syst.interference, pilot.interference_mod,
                jam_roll);
            /*
             * ModType 32: chain into the next hop of the course while the
             * multi-jump allowance lasts.
             */
            if (g_multi_jump_left > 0 && !hyper_state.active &&
                mode == MODE_SPACE) {
                nov_i16 nxt =
                    nov_map_dest_syst(&map, world.syst.hyperlinks);

                if (nxt < 0 ||
                    begin_hyper_jump(&hyper_state, &player, &vitals, &world,
                                     &pilot, &store, nxt) != NOV_OK) {
                    g_multi_jump_left = 0;
                }
            }
            /* Seeker 0x0008: static confuses guided weapons too. */
            (void)nov_combat_apply_interference(
                &combat,
                nov_interf_effective((int)world.syst.interference,
                                     pilot.interference_mod),
                jam_roll);
            /*
             * Bible ModType 48 "IFF scrambler": any government carrying
             * this class value is fooled into treating the player as
             * friendly, so its ships stop shooting.
             */
            if (pilot.iff_scramble >= 0) {
                int si4;

                for (si4 = 0; si4 < NOV_MAX_NPCS; si4++) {
                    nov_npc *sn = &traffic.npcs[si4];

                    if (sn->alive && sn->role == 0 &&
                        nov_govt_has_class(&govts, sn->gov,
                                           pilot.iff_scramble)) {
                        sn->fof = NOV_FOF_FRIENDLY;
                        if (sn->ai_state == NOV_AI_ENGAGE) {
                            sn->ai_state = NOV_AI_CRUISE;
                        }
                    }
                }
            }
            /*
             * Reinforcements (PE CanCallReinforcements 00413610): a
             * hostile that is losing calls in the system's flët, unless
             * the player's ModType 44 inhibitor silences it.
             */
            if (g_reinforce_cooldown > 0.0f) {
                g_reinforce_cooldown -= dt;
            }
            if (world.syst.reinforce_fleet >= 128) {
                int ri2;

                for (ri2 = 0; ri2 < NOV_MAX_NPCS; ri2++) {
                    const nov_npc *rn = &traffic.npcs[ri2];
                    nov_reinforce_req rq;
                    const nov_flet *rf;
                    int blocked = 0;

                    if (!rn->alive || rn->fof != NOV_FOF_HOSTILE ||
                        rn->role != 0) {
                        continue;
                    }
                    rf = (world.syst.reinforce_fleet - 128 >= 0 &&
                          world.syst.reinforce_fleet - 128 < NOV_FLET_MAX &&
                          flets.loaded[world.syst.reinforce_fleet - 128])
                             ? &flets.f[world.syst.reinforce_fleet - 128]
                             : NULL;
                    memset(&rq, 0, sizeof(rq));
                    rq.npc_gov = rn->gov;
                    rq.fleet_id = world.syst.reinforce_fleet;
                    rq.fleet_gov = rf != NULL ? rf->govt : (nov_i16)-1;
                    rq.odds = rn->odds;
                    rq.odds_threshold = 0.0f;
                    rq.cooldown_left = g_reinforce_cooldown;
                    rq.already_blocked = g_reinforce_blocked;
                    rq.inhibit_class = pilot.reinf_inhibit;

                    if (!nov_reinforce_can_call(&govts, &rq, &blocked)) {
                        if (blocked) {
                            g_reinforce_blocked = 1;
                        }
                        continue;
                    }
                    if (rf != NULL) {
                        nov_i16 ships[32];
                        int rn2 = nov_flet_roster(
                            rf, ships,
                            (int)(sizeof(ships) / sizeof(ships[0])),
                            flet_rnd);
                        int k;
                        int up = 0;

                        for (k = 0; k < rn2; k++) {
                            int slot = nov_traffic_spawn_special(
                                &traffic, &store, ships[k],
                                player.body.x + (float)(rand() % 800 - 400),
                                player.body.y + (float)(rand() % 800 - 400),
                                (float)(rand() % 360), NOV_FOF_HOSTILE, 0);

                            if (slot < 0) {
                                break;
                            }
                            traffic.npcs[slot].gov = rf->govt;
                            up++;
                        }
                        if (up > 0) {
                            printf("Sensors detect a %s reinforcement fleet "
                                   "approaching.\n",
                                   rf->name);
                        }
                    }
                    /* PE resets the cooldown from the system's interval. */
                    g_reinforce_cooldown =
                        (float)world.syst.reinforce_interval / NOV_TICK_HZ;
                    break;
                }
            }
            /* Publish the player's own jamming for incoming seekers. */
            nov_traffic_set_player_jam(&traffic, pilot.jam, jam_roll);
            {
                int ti2 = nov_traffic_nearest_hostile(&traffic, -1, NULL);

                if (ti2 >= 0 && traffic.npcs[ti2].alive) {
                    const nov_npc *tn2 = &traffic.npcs[ti2];
                    int tjam[NOV_JAM_TYPES];

                    nov_combat_seek(&combat, dt, tn2->body.x, tn2->body.y, 1);
                    nov_jam_from_govt(
                        tn2->gov >= 128 ? nov_govt_get(&govts, tn2->gov)
                                        : NULL,
                        tn2->ai_type, tjam);
                    (void)nov_combat_apply_jamming(&combat, tjam, jam_roll);
                }
            }
            /*
             * Bible ModType 49 "repair system": "will occasionally repair
             * the ship when it's disabled". Rolled on the same one-second
             * tick as the bomb, and it lifts the hull just past the
             * disable threshold so the ship comes back under control.
             */
            if (pilot.has_repair_sys && !vitals.alive && (rand() % 20) == 0) {
                float need = vitals.max_armor *
                             nov_ship_disable_armor_frac(&player.cls);

                if (vitals.armor < need) {
                    vitals.armor = need + 1.0f;
                }
                vitals.alive = 1;
                printf("Repair droids bring the ship back online.\n");
            }
            if (check_bombs(&pilot, &store, &traffic, &vitals,
                            player.body.x, player.body.y, &bomb_accum, dt)) {
                (void)player_escape_pod(&pilot, &store);
                place_at_first_stellar(&player, &world);
                nov_player_vitals_refill(&vitals);
                printf("Respawned (deaths=%d).\n", vitals.deaths);
            }
            /*
             * Stellar gravity (PE StellarGravityStep 0043adb0). Bible:
             * "mostly here for laughs. It severely confuses the AI."
             * No CE stellar sets it; a plug-in can.
             */
            (void)nov_world_gravity_step(
                &world, player.body.x, player.body.y, &player.body.vx,
                &player.body.vy, dt,
                nov_world_grav_exempt(pilot.has_inertial_damp,
                                      pilot.has_grav_resist));
            {
                int gi;

                for (gi = 0; gi < NOV_MAX_NPCS; gi++) {
                    nov_npc *gn = &traffic.npcs[gi];

                    if (!gn->alive) {
                        continue;
                    }
                    (void)nov_world_gravity_step(&world, gn->body.x,
                                                 gn->body.y, &gn->body.vx,
                                                 &gn->body.vy, dt, 0);
                }
            }
            /*
             * Bible Flags2 0x0100: "stellar is deadly - all ships that
             * touch it are destroyed immediately." ModType 42 resists it.
             */
            if (vitals.alive && !pilot.has_deadly_resist) {
                int si2;

                for (si2 = 0; si2 < world.stellar_count; si2++) {
                    const nov_stellar *ws = &world.stellars[si2];
                    float ddx;
                    float ddy;

                    if (!ws->valid ||
                        (ws->spob.flags2 & NOV_SPOB2_DEADLY) == 0u) {
                        continue;
                    }
                    ddx = player.body.x - ws->wx;
                    ddy = player.body.y - ws->wy;
                    if (ddx * ddx + ddy * ddy >
                        ws->radius * ws->radius) {
                        continue;
                    }
                    printf("*** %s consumed your ship ***\n",
                           ws->spob.name);
                    (void)nov_traffic_spawn_explosion(&traffic, &store,
                                                      player.body.x,
                                                      player.body.y, 5);
                    vitals.shields = 0.0f;
                    vitals.armor = 0.0f;
                    vitals.alive = 0;
                    vitals.deaths++;
                    break;
                }
            }
            {
                int rg = nov_world_regen_step(&world, dt);

                if (rg >= 0) {
                    printf("%s has regenerated.\n",
                           world.stellars[rg].spob.name);
                    if (world.stellars[rg].spob.on_regen[0] != '\0') {
                        (void)nov_bits_apply(
                            &pilot.bits, world.stellars[rg].spob.on_regen);
                    }
                }
            }
            {
                int ri;

                for (ri = 0; ri < NOV_MAX_SHOTS; ri++) {
                    const nov_shot *sh = &combat.shots[ri];
                    int hit;
                    int si;

                    if (!sh->alive) {
                        continue;
                    }
                    /*
                     * Stellars take damage too (PE 00437e20). A destroyed
                     * one runs its OnDestroy bit string and costs the
                     * player the destroy crime TEN times over.
                     *
                     * Only a planet-type weapon (wëap Flags2 0x0400) can
                     * touch a stellar at all — CE ships none, so in the
                     * shipping scenario worlds are simply not shootable.
                     */
                    for (si = 0; sh->planet_type && si < world.stellar_count;
                         si++) {
                        const nov_stellar *ws = &world.stellars[si];
                        float sdx;
                        float sdy;

                        if (!ws->valid || ws->destroyed ||
                            ws->spob.strength <= 0) {
                            continue;
                        }
                        sdx = sh->x - ws->wx;
                        sdy = sh->y - ws->wy;
                        if (sdx * sdx + sdy * sdy >
                            ws->radius * ws->radius) {
                            continue;
                        }
                        /*
                         * Bible Strength: "combined mass and energy
                         * damage"; PE subtracts exactly that sum.
                         */
                        if (nov_world_damage_stellar(
                                &world, si,
                                (nov_i32)sh->mass_damage +
                                    (nov_i32)sh->energy_damage)) {
                            int ci;

                            printf("%s destroyed.\n", ws->spob.name);
                            if (ws->spob.on_destroy[0] != '\0') {
                                (void)nov_bits_apply(&pilot.bits,
                                                     ws->spob.on_destroy);
                            }
                            for (ci = 0; ci < NOV_STELLAR_DESTROY_CRIMES;
                                 ci++) {
                                (void)nov_legal_apply(
                                    &legal, &legal_map, &govts,
                                    world.syst.id, ws->spob.government,
                                    NOV_CRIME_KILL);
                            }
                            pilot.legal =
                                nov_legal_get(&legal, world.syst.id);
                        }
                        combat.shots[ri].alive = 0;
                        break;
                    }
                    if (!combat.shots[ri].alive) {
                        continue;
                    }
                    hit = nov_asteroid_find(&roids, sh->x, sh->y, 24.0f);
                    if (hit < 0) {
                        continue;
                    }
                    {
                        nov_roid_debris deb;

                        if (nov_asteroid_hit(&roids, hit, 20, &deb,
                                             star_rnd) >= 0) {
                            int b;

                            /* Each box is one unit of the yield cargo. */
                            for (b = 0; b < deb.yield_qty && b < 8; b++) {
                                (void)nov_traffic_spawn_ore(
                                    &traffic, deb.x + (float)(b * 7 - 14),
                                    deb.y + (float)(b * 5 - 10), 1, 30.0f,
                                    deb.yield_type);
                            }
                            if (g_prefs_weapon_fx && deb.explode_type >= 0) {
                                (void)nov_traffic_spawn_explosion(
                                    &traffic, &store, deb.x, deb.y,
                                    deb.explode_type);
                            }
                            printf("Asteroid destroyed%s%s\n",
                                   deb.yield_qty > 0 ? " — ore scattered" : "",
                                   deb.frag_count > 0 ? " — it breaks up" : "");
                        }
                        combat.shots[ri].alive = 0;
                    }
                }
            }
            /*
             * Display pass (PE FrameSimUpdate slots 16, 20 and 22): compute
             * each object's visibility, screen position and frame here,
             * inside the simulation tick. The blit later only reads this.
             */
            nov_profile_begin(4); /* Display */
            {
                int di;
                int vw = nov_status_view_w(&sbar, win_w);
                int level = nov_starfield_brightness(world.syst.murk + pilot.murk_mod);

                /*
                 * The camera for this frame's placements. The draw pass
                 * recomputes it after SDL_GetWindowSize; without this the
                 * placements read an uninitialized (in practice one frame
                 * stale) camera.
                 */
                cam_x = player.body.x - (float)vw * 0.5f;
                cam_y = player.body.y - (float)win_h * 0.5f;

                nov_disp_clear(disp_stellar, NOV_WORLD_MAX_STELLARS);
                nov_disp_clear(disp_roid, NOV_ROID_MAX);
                nov_disp_clear(disp_star, NOV_STARFIELD_MAX);
                nov_disp_clear(disp_ship, NOV_MAX_NPCS);

                /* Slot 17: ships. */
                for (di = 0; di < NOV_MAX_NPCS; di++) {
                    const nov_npc *n = &traffic.npcs[di];
                    int sw;
                    int sh;

                    if (!n->alive) {
                        continue;
                    }
                    sw = n->sprite.width > 0 ? n->sprite.width : 32;
                    sh = n->sprite.height > 0 ? n->sprite.height : 32;
                    nov_disp_place(&disp_ship[di], n->body.x, n->body.y,
                                   cam_x, cam_y, sw, sh,
                                   npc_display_frame(n));
                    /* A cloaked ship fades rather than vanishing. */
                    if (nov_npc_cloaked(n)) {
                        disp_ship[di].alpha = NOV_DISP_FULL / 4;
                    }
                }
                nov_disp_cull(disp_ship, NOV_MAX_NPCS, vw, win_h, 96);

                /* Slot 16: stellars. */
                for (di = 0; di < world.stellar_count; di++) {
                    const nov_stellar *ws = &world.stellars[di];
                    int sw;
                    int sh;

                    if (!ws->valid) {
                        continue;
                    }
                    sw = 0;
                    sh = 0;
                    (void)nov_stellar_current_sprite(ws, &sw, &sh);
                    if (sw <= 0) {
                        sw = 32;
                    }
                    if (sh <= 0) {
                        sh = 32;
                    }
                    nov_disp_place(&disp_stellar[di], ws->wx, ws->wy, cam_x,
                                   cam_y, sw, sh, ws->frame);
                }
                nov_disp_cull(disp_stellar, world.stellar_count, vw, win_h,
                              80);

                /* Slot 22 shares its updater with the mini-asteroids. */
                for (di = 0; di < NOV_ROID_MAX; di++) {
                    const nov_asteroid *a = &roids.rock[di];
                    int fr = 0;

                    if (!a->active || !roids.have_sprite[a->type]) {
                        continue;
                    }
                    if (roids.sprite[a->type].frame_count > 0) {
                        fr = (int)a->frame % roids.sprite[a->type].frame_count;
                        if (fr < 0) {
                            fr += roids.sprite[a->type].frame_count;
                        }
                    }
                    nov_disp_place(&disp_roid[di], a->x, a->y, cam_x, cam_y,
                                   roids.sprite[a->type].width,
                                   roids.sprite[a->type].height, fr);
                }
                nov_disp_cull(disp_roid, NOV_ROID_MAX, vw, win_h, 64);

                /* Slot 20: the starfield, already wrapped above. */
                for (di = 0; di < NOV_STARFIELD_MAX; di++) {
                    int sx;
                    int sy;

                    if (!starfield.stars[di].active || !starfield.has_sprite) {
                        continue;
                    }
                    nov_starfield_screen_pos(&starfield, di, vw, win_h,
                                             player.body.x, player.body.y,
                                             &sx, &sy);
                    disp_star[di].visible = 1;
                    disp_star[di].x = sx;
                    disp_star[di].y = sy;
                    disp_star[di].frame = starfield.stars[di].frame;
                    nov_disp_shade(&disp_star[di], level);
                }
            }
            nov_profile_end(4);

            nov_profile_begin(3); /* Traffic */
            nov_traffic_set_player_info(&traffic, &govts,
                                        player.cls.strength,
                                        base_ship_strength);
            nov_traffic_step_v(&traffic, dt, world.width, world.height,
                               player.body.x, player.body.y,
                               player.body.heading_deg, player.body.vx,
                               player.body.vy, &store);
            nov_profile_end(3);
            /* Player scoops floating cargo it flies over. */
            {
                float pd = 0.0f;
                int pi = nov_traffic_nearest_pickup(&traffic, player.body.x,
                                                    player.body.y, &pd);
                if (pi >= 0 && pd < 40.0f) {
                    const nov_pickup *pk = &traffic.pickups[pi];
                    int free_hold = nov_pilot_cargo_free(&pilot);
                    int got = pk->tons;

                    /*
                     * Bible röid YieldQty: a resource box is granted
                     * "when a scoop-equipped ship runs over it" — an
                     * asteroid box needs ModType 31. Jettisoned cargo
                     * does not.
                     */
                    if (pk->from_asteroid && !pilot.has_mining_scoop) {
                        got = 0;
                    }
                    if (got > free_hold) {
                        got = free_hold;
                    }
                    if (got > 0) {
                        int slot = (pk->commodity >= 0 &&
                                    pk->commodity < 6)
                                       ? pk->commodity
                                       : 0;

                        (void)nov_traffic_take_pickup(&traffic, pi);
                        pilot.cargo[slot] += got;
                        printf("Scooped %d tons of %s.\n", got,
                               nov_trade_name(slot));
                    }
                }
            }
            /*
             * PE assistance arrival: a ship dispatched with Refuel or
             * Repair tops the player up once it reaches them, prints
             * STR# 2002 idx 0x180 "Repairs complete", then leaves.
             */
            {
                int ai2;
                for (ai2 = 0; ai2 < NOV_MAX_NPCS; ai2++) {
                    nov_npc *an = &traffic.npcs[ai2];
                    float adx;
                    float ady;
                    if (!an->alive || !an->assist_target) {
                        continue;
                    }
                    adx = an->body.x - player.body.x;
                    ady = an->body.y - player.body.y;
                    if (adx * adx + ady * ady > 160.0f * 160.0f) {
                        continue;
                    }
                    if (an->ai_order == NOV_AIO_REPAIR) {
                        /* PE tops armour up until not disabled. */
                        float need = vitals.max_armor *
                                     nov_ship_disable_armor_frac(&player.cls);
                        char msg[120];
                        if (vitals.armor < need) {
                            vitals.armor = need + 1.0f;
                        }
                        vitals.alive = 1;
                        if (nov_strl_get_one(&store, 2002, 0x180, msg,
                                             sizeof(msg)) == NOV_OK) {
                            printf("%s: %s\n", an->name, msg);
                        }
                    } else {
                        int add = vitals.max_fuel - vitals.fuel;
                        if (add > 0) {
                            vitals.fuel = vitals.max_fuel;
                            printf("%s transferred %d fuel.\n", an->name,
                                   add);
                        }
                    }
                    /* PE: the helper leaves afterwards (order 0xE). */
                    an->assist_target = 0;
                    an->ai_order = NOV_AIO_HYPOUT;
                }
            }
            /*
             * PE HypOut/JumpIn churn: ships leave and new ones arrive.
             * Centred on the SYSTEM, not the player — player-centred
             * reaping despawned docked ships the moment the player flew
             * off, and never collected leavers while the player was
             * parked next to them.
             */
            (void)nov_traffic_hyper_churn(&traffic, &store, world.syst.id,
                                          world.width * 0.5f,
                                          world.height * 0.5f, dt,
                                          18.0f, 8, &traffic_arrival_accum);
            /* Whole fleets drop in far less often than single traders. */
            flet_accum += dt;
            if (flet_accum >= 90.0f) {
                flet_accum = 0.0f;
                if (flets.count > 0 && (rand() % 3) == 0) {
                    spawn_fleet(&traffic, &store, &world, &govts,
                                &pilot.bits, pilot.legal, player.body.x,
                                player.body.y);
                }
            }
            /*
             * Captain Hector (PE FUN_0046ac50; flag-gated engine feature).
             * PE rolls once per 30 Hz frame: odds 1/25000 (<15 days),
             * 1/10000 (<30), 1/4000 (<60), 1/500 after; only one alive.
             * Damage tier ×2/3/5 past 40/60/90 days. Spawn taunt STR#
             * 30000 idx 5+rand(3) from day 30.
             */
            if (hector_on) {
                hector_accum += dt;
                while (hector_accum >= 1.0f / 30.0f) {
                    int odds;
                    int hi;
                    int have = 0;
                    hector_accum -= 1.0f / 30.0f;
                    for (hi = 0; hi < NOV_MAX_NPCS; hi++) {
                        if (traffic.npcs[hi].alive &&
                            traffic.npcs[hi].is_hector) {
                            have = 1;
                            break;
                        }
                    }
                    if (have) {
                        continue;
                    }
                    odds = cal.day < 15   ? 25000
                           : cal.day < 30 ? 10000
                           : cal.day < 60 ? 4000
                                          : 500;
                    if (rand() % odds != 0) {
                        continue;
                    }
                    {
                        int mult = cal.day > 90   ? 5
                                   : cal.day > 60 ? 3
                                   : cal.day > 40 ? 2
                                                  : 1;
                        float ang = (float)(rand() % 360) *
                                    (float)(M_PI / 180.0);
                        float dist = 500.0f + (float)(rand() % 300);
                        nov_i16 hship = hector_ship_id(&store, player.id);
                        if (nov_traffic_spawn_hector(
                                &traffic, &store, hship,
                                player.body.x + sinf(ang) * dist,
                                player.body.y - cosf(ang) * dist,
                                mult) >= 0) {
                            if (cal.day >= 30) {
                                char taunt[200];
                                if (nov_strl_get_one(&store, 30000,
                                                     5 + rand() % 3, taunt,
                                                     sizeof(taunt)) ==
                                    NOV_OK) {
                                    printf("%s\n", taunt);
                                }
                            }
                            printf("Captain Hector has arrived!\n");
                        }
                    }
                }
            }
            (void)nov_traffic_apply_hits(&traffic, &combat, &store);
            /*
             * PE ApplyShotDamage → FUN_00466fc0: kills and disables the
             * player causes update the per-system legal record, which
             * spreads to allies/enemies (docs/re/legal-record.md).
             */
            if (traffic.crime_count > 0) {
                int ci;
                for (ci = 0; ci < traffic.crime_count; ci++) {
                    (void)nov_legal_apply(&legal, &legal_map, &govts,
                                          world.syst.id,
                                          traffic.crimes[ci].victim_govt,
                                          traffic.crimes[ci].crime);
                }
                nov_traffic_clear_crimes(&traffic);
                /* Existing gates read pilot.legal for the current system. */
                pilot.legal = nov_legal_get(&legal, world.syst.id);
                printf("Legal record in %s: %d\n", world.syst.name,
                       pilot.legal);
            }
            {
                /* PE post-knockback clamp cap: GetMaxSpeed ×1.5 (×1.8 AB). */
                float knock_cap = 0.0f;
                nov_ship_motion_params(&player.cls, &knock_cap, NULL, NULL);
                knock_cap *= NOV_PLAYER_SPEED_BONUS *
                             (afterburning ? NOV_AFTERBURN_SPEED_MULT : 1.0f);
                /*
                 * Stellars with a Weapon shoot back (PE 0042d890). They
                 * only bother when the player's standing makes them
                 * hostile — or, with Flags2 0x0200, once a demand for
                 * tribute has provoked them.
                 */
                {
                    int si3;

                    (void)nov_world_stellar_fire(
                        &world, dt, player.body.x, player.body.y,
                        vitals.alive && pilot.legal < 0);
                    for (si3 = 0; si3 < world.stellar_count; si3++) {
                        nov_stellar *ws = &world.stellars[si3];

                        if (!ws->has_weapon) {
                            continue;
                        }
                        nov_combat_step(&ws->combat, dt);
                        if (nov_traffic_apply_combat_hits_player(
                                &traffic, &ws->combat, ws->spob.name, 0, 1, 0,
                                &vitals, player.body.x, player.body.y,
                                &player.body.vx, &player.body.vy,
                                (float)player.cls.mass, knock_cap, &store)) {
                            (void)player_escape_pod(&pilot, &store);
                            place_at_first_stellar(&player, &world);
                            nov_player_vitals_refill(&vitals);
                            printf("Respawned (deaths=%d).\n",
                                   vitals.deaths);
                        }
                    }
                }
                if (nov_traffic_apply_hits_player(
                        &traffic, &vitals, player.body.x, player.body.y,
                        &player.body.vx, &player.body.vy,
                        (float)player.cls.mass, knock_cap, &store)) {
                    /* Respawn near first stellar after a beat. */
                    (void)player_escape_pod(&pilot, &store);
                    place_at_first_stellar(&player, &world);
                    nov_player_vitals_refill(&vitals);
                    printf("Respawned (deaths=%d). "
                           "Shields/armor/fuel restored.\n",
                           vitals.deaths);
                }
            }
            {
                int ei;
                /* 0 = no living wingman (also when none hired). */
                int escort_alive = 0;
                for (ei = 0; ei < NOV_MAX_NPCS; ei++) {
                    if (traffic.npcs[ei].alive && traffic.npcs[ei].role == 1) {
                        escort_alive = 1;
                        break;
                    }
                }
                {
                    nov_misn_world mw;
                    /* Bible combat rating tracks kills; legal +1 per new kill (MVP). */
                    if (traffic.kill_count > pilot.combat_rating) {
                        int dk =
                            traffic.kill_count - pilot.combat_rating;
                        pilot.combat_rating = traffic.kill_count;
                        pilot.legal += dk;
                    }
                    nov_misn_world_init(&mw, &store, world.syst.id, 0, &cal);
                    mw.ranks = &ranks;
            mw.legal = &legal;
            mw.legal_map = &legal_map;
                    nov_misn_update_combat_goals(&missions, traffic.kill_count,
                                                 escort_alive, &pilot, &mw);
                    nov_misn_update_special_goals(&missions, &traffic, &pilot,
                                                  &mw);
                }
            }
        } else if (mode == MODE_HYPER) {
            /* Freeze flight; still tick stellar animations for backdrop. */
            player.body.thrust = 0;
            player.body.turn = 0;
            fire_primary = 0;
            fire_secondary = 0;
            nov_world_step(&world, dt);
        }

        frames_per = player.shan.frames_per > 0 ? player.shan.frames_per : 36;
        frame = (player.shan.flags & NOV_SHAN_SKEW_FIX) != 0u
                    ? nov_shan_skew_frame(&player.shan,
                                          player.body.heading_deg)
                    : nov_body_frame(&player.body, frames_per);
        /* Bible shän Flags 0x0001 banking sets / 0x0008 sequence. */
        {
            int set = nov_shan_bank_row(&player.shan, player.body.bank);
            if (set == 0) {
                set = nov_shan_seq_set(&player.shan,
                                       (float)SDL_GetTicks() / 1000.0f);
            }
            if (set > 0 &&
                player.sprite.frame_count >= (set + 1) * frames_per) {
                frame += set * frames_per;
            }
        }
        if (frame >= player.sprite.frame_count) {
            frame %= player.sprite.frame_count;
        }

        if (frame != last_frame || tex == NULL) {
            if (tex != NULL) {
                SDL_DestroyTexture(tex);
            }
            tex = frame_texture(ren, &player.sprite, frame);
            last_frame = frame;
        }

        SDL_GetWindowSize(win, &win_w, &win_h);
        nov_status_bar_layout(&sbar, win_w, win_h);
        {
            int view_w = nov_status_view_w(&sbar, win_w);
            cam_x = player.body.x - (float)view_w * 0.5f;
            cam_y = player.body.y - (float)win_h * 0.5f;
            /*
             * PE re-seeds the field on every system entry (FUN_0046ebf0)
             * and then, each frame, scrolls by the camera delta and wraps
             * (FUN_0046ee50 / FUN_0042e590).
             */
            /* The map's green ring needs the dominated stellar's system. */
            {
                int di;
                int any_here = 0;

                for (di = 0; di < world.stellar_count; di++) {
                    if (world.stellars[di].valid &&
                        nov_pilot_spob_dominated(&pilot,
                                                 world.stellars[di].spob.id)) {
                        any_here = 1;
                        break;
                    }
                }
                g_dominated_syst = any_here ? world.syst.id : -1;
            }
            if (star_syst != world.syst.id) {
                star_syst = world.syst.id;
                nov_starfield_seed(&starfield, view_w, win_h, player.body.x,
                                   player.body.y,
                                   world.syst.murk + pilot.murk_mod,
                                   prefs.parallax, star_rnd);
                star_prev_x = player.body.x;
                star_prev_y = player.body.y;
            }
            {
                /*
                 * PE GameLoop 00417aa3: the star scroll delta is DOUBLED
                 * (_DAT_005751f8 = 2.0) while DAT_00596d34 is set, which
                 * is the "x2 warp" selector — true whenever the longer
                 * Warp up.x2 sound is the one playing, i.e. during a
                 * hyperspace departure that is still more than 10 degrees
                 * off its departure vector. It makes the field streak
                 * harder exactly while the ship is swinging round.
                 */
                float sdx = star_prev_x - player.body.x;
                float sdy = star_prev_y - player.body.y;

                if (hyper_state.active && hyper_state.x2) {
                    sdx *= 2.0f;
                    sdy *= 2.0f;
                }
                nov_starfield_scroll(&starfield, sdx, sdy);
            }
            star_prev_x = player.body.x;
            star_prev_y = player.body.y;
            nov_starfield_wrap(&starfield, view_w, win_h, player.body.x,
                               player.body.y, star_rnd);
        }

        nearest =
            nov_world_nearest(&world, player.body.x, player.body.y, &near_dist);
        land_tgt = NULL;
        land_near = NULL;
        if (mode == MODE_SPACE) {
            land_near = nov_world_approach_target(
                &world, player.body.x, player.body.y, player.body.vx,
                player.body.vy, 0.0f);
            if (land_dwell >= NOV_LAND_DWELL_S) {
                land_tgt = nov_world_land_target(
                    &world, player.body.x, player.body.y, player.body.vx,
                    player.body.vy, 0.0f);
            }
        }

        if (mode == MODE_LANDED && landed != NULL) {
            if (land_screen == LAND_OUTFIT && outfit_shop.count > 0) {
                const nov_outf *o = &outfit_shop.items[outfit_shop.selected];
                snprintf(title, sizeof(title),
                         "OUTFIT %.60s [%d/%d] %.60s  %d cr  mass %d  owned %d | "
                         "credits %d free %dt | Esc back",
                         landed->spob.name, outfit_shop.selected + 1,
                         outfit_shop.count, o->name, (int)o->cost, (int)o->mass,
                         nov_pilot_owned(&pilot, o->id), pilot.credits,
                         pilot.free_mass);
            } else if (land_screen == LAND_SHIPYARD && ship_shop.count > 0) {
                const nov_ship_class *c = &ship_shop.items[ship_shop.selected];
                int net = (int)c->cost - nov_port_trade_in_full(&player.cls, &pilot, &store);
                if (net < 0) {
                    net = 0;
                }
                snprintf(title, sizeof(title),
                         "SHIPYARD %.60s [%d/%d] %.60s  net %d cr (list %d) | "
                         "credits %d | Esc back",
                         landed->spob.name, ship_shop.selected + 1,
                         ship_shop.count, c->name, net, (int)c->cost,
                         pilot.credits);
            } else if (land_screen == LAND_MISSIONS) {
                if (misn_offer_count > 0) {
                    const nov_misn *m = &misn_offers[misn_offer_sel].def;
                    snprintf(title, sizeof(title),
                             "MISSIONS %.60s [%d/%d] %.60s  pay %d  active %d | "
                             "Enter accept Esc",
                             landed->spob.name, misn_offer_sel + 1,
                             misn_offer_count, m->name, (int)m->pay_val,
                             missions.active_count);
                } else {
                    snprintf(title, sizeof(title),
                             "MISSIONS %.60s — no offers | Esc",
                             landed->spob.name);
                }
            } else if (land_screen == LAND_BAR) {
                snprintf(title, sizeof(title),
                         "BAR: %.60s — Done/Gamble/Holovid/Hire/Missions/Info "
                         "| credits %d | Esc hub",
                         landed->spob.name, pilot.credits);
            } else if (land_screen == LAND_GAMBLE) {
                snprintf(title, sizeof(title),
                         "GAMBLE — pick a face (stake ≤1000) | credits %d | "
                         "Esc back",
                         pilot.credits);
            } else if (land_screen == LAND_NEWS) {
                snprintf(title, sizeof(title),
                         "HOLOVID NEWS — click or Esc to close");
            } else if (land_screen == LAND_PLAYER) {
                snprintf(title, sizeof(title),
                         "PILOT INFO — click or Esc to close");
            } else if (land_screen == LAND_MAPINFO) {
                snprintf(title, sizeof(title),
                         "NAVIGATION — click or Esc to close");
            } else if (land_screen == LAND_ESCORTS) {
                snprintf(title, sizeof(title),
                         "ESCORTS (%d/%d) — list/Dismiss/Done | Esc bar",
                         escorts.count, NOV_ESCORT_MAX);
            } else {
                snprintf(title, sizeof(title),
                         "PORT %.60s — %s  tech %d | credits %d fuel %d | "
                         "↑↓ Enter | L leave",
                         landed->spob.name,
                         hub_n > 0 ? hub_name(hub_ids[hub_sel]) : "-",
                         (int)landed->spob.tech_level, pilot.credits,
                         vitals.fuel);
            }
        } else if (mode == MODE_MENU) {
            snprintf(title, sizeof(title),
                     "EV Nova — Main Menu  ↑↓ Enter  N/O/Q/E/P/A");
        } else if (mode == MODE_MAP && galaxy.selected >= 0) {
            const nov_galaxy_sys *gs = &galaxy.sys[galaxy.selected];
            int linked = nov_galaxy_linked(&galaxy, world.syst.id, gs->id);
            snprintf(title, sizeof(title),
                     "GALAXY from %.60s → %s (#%d)%s  fuel %d  "
                     "Tab %s  ↑↓  J jump  Esc",
                     world.syst.name, gs->name, (int)gs->id,
                     linked ? " [LINK]" : "",
                     vitals.fuel,
                     map_links_only ? "links" : "all");
        } else if (mode == MODE_HYPER && hyper.count > 0) {
            snprintf(title, sizeof(title),
                     "HYPER %.60s → [%d/%d] %s (#%d)  fuel %d/%d  "
                     "↑↓ select  J/Enter jump  Esc cancel",
                     world.syst.name, hyper.selected + 1, hyper.count,
                     hyper.name[hyper.selected], (int)hyper.id[hyper.selected],
                     vitals.fuel, vitals.max_fuel);
        } else {
            snprintf(title, sizeof(title),
                     "%.60s — %.60s  day %d  S %.0f/%.0f A %.0f  F %d  $%d  "
                     "misn %d | %.60s%s  [H hyper]",
                     world.syst.name, player.cls.name, cal.day + 1,
                     (double)vitals.shields, (double)vitals.max_shields,
                     (double)vitals.armor, vitals.fuel, pilot.credits,
                     missions.active_count,
                     nearest ? nearest->spob.name : "-",
                     land_tgt ? " [L]" : "");
        }
        SDL_SetWindowTitle(win, title);

        if (mode == MODE_MENU) {
            static const char *items[6] = {
                "New Pilot", "Open Pilot", "Quit",
                "Resume", "Preferences", "About"};
            int yi;
            int si;
            Uint32 menu_now = SDL_GetTicks();
            /* Splash auto-advance (PE FUN_004aaf60 then main screen). */
            if (menu_phase == 0 && menu_splash_until != 0 &&
                menu_now >= menu_splash_until) {
                menu_phase = 1;
                printf("  main screen (after splash)\n");
            }
            SDL_SetRenderDrawColor(ren, 8, 10, 22, 255);
            SDL_RenderClear(ren);
            if (menu_phase == 0 && menu_splash_tex != NULL) {
                /*
                 * PE SplashDraw 004aaf60: PICT 131 centered UNSCALED on
                 * black. Downscale uniformly only if the window is smaller.
                 */
                SDL_Rect dst;
                float sc = 1.0f;
                if (menu_splash_w > win_w || menu_splash_h > win_h) {
                    float sx = (float)win_w /
                               (float)(menu_splash_w > 0 ? menu_splash_w : 1);
                    float sy = (float)win_h /
                               (float)(menu_splash_h > 0 ? menu_splash_h : 1);
                    sc = sx < sy ? sx : sy;
                }
                dst.w = (int)((float)menu_splash_w * sc + 0.5f);
                dst.h = (int)((float)menu_splash_h * sc + 0.5f);
                dst.x = (win_w - dst.w) / 2;
                dst.y = (win_h - dst.h) / 2;
                SDL_RenderCopy(ren, menu_splash_tex, NULL, &dst);
                /* PE draws nothing over the splash art. */
                present_frame(ren, win_w, win_h, &running);
                continue;
            }
            /* PE MainScreenAnimTick: slides 60 fps + logo flicker + snd cues. */
            {
                nov_menu_anim_ev aev;
                nov_menu_anim_tick_ev(&menu_anim, menu_now, 0, &aev);
                for (si = 0; si < 3; si++) {
                    if (aev.slide_started[si]) {
                        (void)nov_sound_play("snd-602"); /* slide start, 50 */
                    }
                    if (aev.slide_finished[si]) {
                        (void)nov_sound_play("snd-603"); /* slide end, 50 */
                    }
                }
            }
            /*
             * One uniform art transform (MainScreenTitleDraw origin; engine
             * scales to cover). Art and every cölr position share it.
             */
            nov_menu_xform_cover(win_w, win_h, &menu_xf);
            if (menu_title_tex != NULL && menu_title_w > 0 && menu_title_h > 0) {
                SDL_Rect dst;
                dst.x = (int)(menu_xf.ox + 0.5f);
                dst.y = (int)(menu_xf.oy + 0.5f);
                dst.w = (int)(1024.0f * menu_xf.scale + 0.5f);
                dst.h = (int)(768.0f * menu_xf.scale + 0.5f);
                SDL_RenderCopy(ren, menu_title_tex, NULL, &dst);
            }
            /* Logo spïn 606: random-flicker frame (MainScreenDrawAnims). */
            if (menu_logo_n > 0) {
                int lf = nov_menu_anim_logo_frame(&menu_anim);
                SDL_Texture *ltx =
                    (lf >= 0 && lf < menu_logo_n) ? menu_logo_tex[lf] : NULL;
                if (ltx != NULL) {
                    SDL_Rect dst;
                    nov_menu_xform_apply(&menu_xf,
                                         menu_colr.loaded ? menu_colr.logo_x
                                                          : 191,
                                         menu_colr.loaded ? menu_colr.logo_y
                                                          : 162,
                                         &dst.x, &dst.y);
                    dst.w = (int)((float)menu_logo_cw * menu_xf.scale + 0.5f);
                    dst.h = (int)((float)menu_logo_ch * menu_xf.scale + 0.5f);
                    SDL_SetTextureBlendMode(ltx, SDL_BLENDMODE_BLEND);
                    SDL_RenderCopy(ren, ltx, NULL, &dst);
                }
            }
            /* Slides spïn 608–610 while animating (MainScreenDrawAnims). */
            for (si = 0; si < 3; si++) {
                int sf = nov_menu_anim_slide_draw_frame(&menu_anim, si);
                if (sf < 0 || sf >= menu_slide_n[si]) {
                    continue;
                }
                if (menu_slide_tex[si][sf] == NULL) {
                    continue;
                }
                {
                    SDL_Rect dst;
                    nov_menu_xform_apply(&menu_xf,
                                         menu_colr.loaded
                                             ? menu_colr.slide_x[si]
                                             : 343,
                                         menu_colr.loaded
                                             ? menu_colr.slide_y[si]
                                             : 399 + si * 63,
                                         &dst.x, &dst.y);
                    dst.w = (int)((float)menu_slide_cw[si] * menu_xf.scale +
                                  0.5f);
                    dst.h = (int)((float)menu_slide_ch[si] * menu_xf.scale +
                                  0.5f);
                    SDL_SetTextureBlendMode(menu_slide_tex[si][sf],
                                            SDL_BLENDMODE_BLEND);
                    SDL_RenderCopy(ren, menu_slide_tex[si][sf], NULL, &dst);
                }
            }
            /* Button rects from cölr via the shared transform. */
            if (menu_colr.loaded) {
                for (yi = 0; yi < 6; yi++) {
                    nov_menu_xform_apply(&menu_xf, menu_colr.btn_x[yi],
                                         menu_colr.btn_y[yi], &menu_btns[yi].x,
                                         &menu_btns[yi].y);
                    menu_btns[yi].w = (int)((float)(menu_btn_sizes[yi][0] > 0
                                                        ? menu_btn_sizes[yi][0]
                                                        : 100) *
                                                menu_xf.scale +
                                            0.5f);
                    menu_btns[yi].h = (int)((float)(menu_btn_sizes[yi][1] > 0
                                                        ? menu_btn_sizes[yi][1]
                                                        : 60) *
                                                menu_xf.scale +
                                            0.5f);
                }
            } else {
                nov_menu_layout_buttons6(
                    win_w, win_h, NULL,
                    menu_btn_loaded ? (const int (*)[2])menu_btn_sizes : NULL,
                    menu_btns);
            }
            /*
             * PE buttons (spïn 600–605): frame 0 always; frame 1 only while
             * mouse-pressed on the button (MainScreenClickTrack). Hover is
             * shown by the rollover sprite, never by the button art.
             */
            {
                int mx0;
                int my0;
                Uint32 mstate = SDL_GetMouseState(&mx0, &my0);
                int over = menu_hit_mask6(mx0, my0, menu_btns, menu_btn_sp);
                if (menu_pressed >= 0 &&
                    (mstate & SDL_BUTTON(SDL_BUTTON_LEFT)) == 0) {
                    menu_pressed = -1; /* release landed outside window */
                    menu_press_off = 0;
                } else if (menu_pressed >= 0) {
                    /*
                     * PE MainScreenClickTrack drag: sliding onto a different
                     * button re-presses it (snd 600, frame 1 moves); sliding
                     * off all buttons plays snd 601 once (cancel-feel).
                     */
                    if (over >= 0 &&
                        nov_menu_anim_btn_visible(&menu_anim, over)) {
                        if (over != menu_pressed) {
                            menu_pressed = over;
                            (void)nov_sound_play("snd-600");
                        }
                        menu_press_off = 0;
                    } else if (!menu_press_off) {
                        menu_press_off = 1;
                        (void)nov_sound_play("snd-601");
                    }
                }
                for (yi = 0; yi < 6; yi++) {
                    SDL_Rect r;
                    int fr =
                        (yi == menu_pressed && over == menu_pressed) ? 1 : 0;
                    if (!nov_menu_anim_btn_visible(&menu_anim, yi)) {
                        continue;
                    }
                    r.x = menu_btns[yi].x;
                    r.y = menu_btns[yi].y;
                    r.w = menu_btns[yi].w;
                    r.h = menu_btns[yi].h;
                    if (menu_btn_tex[yi][0] != NULL) {
                        SDL_Texture *tx = menu_btn_tex[yi][fr];
                        if (tx == NULL) {
                            tx = menu_btn_tex[yi][0];
                        }
                        SDL_SetTextureBlendMode(tx, SDL_BLENDMODE_BLEND);
                        SDL_RenderCopy(ren, tx, NULL, &r);
                    } else {
                        nov_port_draw_slice_btn(ren, &pui, &r, items[yi],
                                                yi == menu_sel);
                    }
                }
                /*
                 * Rollover spïn 607 (MainScreenHoverTick + RolloverDraw):
                 * frame = hovered button (keyboard selection counts as
                 * hover), neutral last frame otherwise; alpha = level/32.
                 */
                if (menu_roll_n > 0 && menu_anim.slide_done &&
                    menu_overlay == 0) {
                    int neutral = menu_roll_n - 1;
                    /*
                     * PE: no mouse hit → neutral glyph frame. Arrow-key
                     * navigation (engine aid; PE has hotkeys only) shows the
                     * selected button's icon until the mouse moves again.
                     */
                    int target = over >= 0 ? over
                                 : menu_kb_nav ? menu_sel
                                               : -1;
                    nov_menu_hover_tick(&menu_hover, menu_now, target,
                                        neutral);
                    if (menu_hover.level > 0 && menu_hover.cur >= 0 &&
                        menu_hover.cur < menu_roll_n &&
                        menu_roll_tex[menu_hover.cur] != NULL) {
                        SDL_Rect dst;
                        SDL_Texture *rtx = menu_roll_tex[menu_hover.cur];
                        nov_menu_xform_apply(&menu_xf,
                                             menu_colr.loaded
                                                 ? menu_colr.logo2_x
                                                 : 444,
                                             menu_colr.loaded
                                                 ? menu_colr.logo2_y
                                                 : 335,
                                             &dst.x, &dst.y);
                        dst.w = (int)((float)menu_roll_cw * menu_xf.scale +
                                      0.5f);
                        dst.h = (int)((float)menu_roll_ch * menu_xf.scale +
                                      0.5f);
                        SDL_SetTextureBlendMode(rtx, SDL_BLENDMODE_BLEND);
                        SDL_SetTextureAlphaMod(
                            rtx, (Uint8)(menu_hover.level * 255 /
                                         NOV_MENU_HOVER_MAX));
                        SDL_RenderCopy(ren, rtx, NULL, &dst);
                        SDL_SetTextureAlphaMod(rtx, 255);
                    }
                }
            }
            /*
             * PE MainScreenCompose pilot panel (pilot loaded): STR# 2002
             * labels at art (cx−190/cx+120), values at (cx−185/cx+125),
             * rows y = cy+250…cy+346. Values limited to engine state
             * (pilot name / subtitle / thumbnail are residuals).
             */
            if (menu_pilot_loaded && menu_anim.slide_done) {
                char valbuf[64];
                int px;
                int py;
                /*
                 * Pilot-panel ship image.
                 *
                 * The PE draws the target-display pict (PICT 3000+id−128)
                 * here, and it comes out wrong: that art is a 128x64
                 * schematic with the ship sitting off to one side of a
                 * striped panel, so on the menu it reads as a squashed
                 * sliver pushed left of centre. The original has the same
                 * problem — its PICT 3000+ uses live in the outfitter
                 * (FUN_0048ea70) and shipyard (FUN_004903c0), where that
                 * framing suits the target display it was drawn for.
                 *
                 * This is a deliberate departure: draw the hull the way
                 * the game draws it in space, centred in the gap between
                 * the two columns of panel text.
                 */
                {
                    int fr = 0;
                    SDL_Texture *stex;

                    if (player.sprite.frame_count > 0) {
                        stex = frame_texture(ren, &player.sprite, fr);
                        if (stex != NULL) {
                            SDL_Rect dst;
                            int lw = 0;
                            int gap_l;
                            int cx;
                            int cy;
                            int tx;
                            int ty;
                            int k;
                            const char *lt[3];

                            /* Widest thing in the left column. */
                            lt[0] = pilot.name;
                            lt[1] = pilot.ship_name;
                            lt[2] = player.cls.name;
                            for (k = 0; k < 3; k++) {
                                int w = nov_font_text_w(
                                    lt[k] != NULL ? lt[k] : "", 1);

                                if (w > lw) {
                                    lw = w;
                                }
                            }
                            for (k = 0; k < 3; k++) {
                                int w = nov_font_text_w(menu_pnl_lbl[k], 1);

                                if (w > lw) {
                                    lw = w;
                                }
                            }
                            /* Centre between the columns, and on the rows. */
                            gap_l = 327 + lw;
                            cx = (gap_l + 632) / 2;
                            cy = (634 + 730) / 2;
                            nov_menu_xform_apply(&menu_xf, cx, cy, &tx, &ty);
                            dst.w = (int)((float)player.sprite.width *
                                              menu_xf.scale + 0.5f);
                            dst.h = (int)((float)player.sprite.height *
                                              menu_xf.scale + 0.5f);
                            dst.x = tx - dst.w / 2;
                            dst.y = ty - dst.h / 2;
                            SDL_SetTextureBlendMode(stex, SDL_BLENDMODE_BLEND);
                            SDL_RenderCopy(ren, stex, NULL, &dst);
                            SDL_DestroyTexture(stex);
                        }
                    }
                }
                SDL_SetRenderDrawColor(ren, 190, 200, 220, 255);
#define MENU_PNL(axc, ayc, s)                                            \
    do {                                                                 \
        nov_menu_xform_apply(&menu_xf, (axc), (ayc), &px, &py);          \
        nov_font_draw(ren, px, py, (s), 1);                              \
    } while (0)
                MENU_PNL(322, 634, menu_pnl_lbl[0]); /* 251 pilot label */
                MENU_PNL(327, 646,
                         pilot.name[0] != '\0' ? pilot.name : "(unnamed)");
                MENU_PNL(322, 670, menu_pnl_lbl[1]); /* 255 ship label */
                MENU_PNL(327, 682,
                         pilot.ship_name[0] != '\0' ? pilot.ship_name
                                                    : player.cls.name);
                MENU_PNL(322, 706, menu_pnl_lbl[2]); /* 256 class label */
                MENU_PNL(327, 718, player.cls.name);
                MENU_PNL(632, 634, menu_pnl_lbl[3]); /* 278 system label */
                MENU_PNL(637, 646, menu_pnl_lbl[4]); /* 279 (2nd line) */
                MENU_PNL(637, 658, world.syst.name);
                MENU_PNL(632, 682, menu_pnl_lbl[5]); /* 254 rating label */
                snprintf(valbuf, sizeof(valbuf), "%d", pilot.combat_rating);
                MENU_PNL(637, 694, valbuf);
                MENU_PNL(632, 718, menu_pnl_lbl[6]); /* 252 date label */
                snprintf(valbuf, sizeof(valbuf), "Day %d", cal.day + 1);
                MENU_PNL(637, 730, valbuf);
#undef MENU_PNL
            } else if (!menu_pilot_loaded && menu_anim.slide_done &&
                       menu_pnl_nopilot[0] != '\0' && menu_title_tex != NULL) {
                /*
                 * PE MainScreenCompose, no pilot: STR# 2002 idx 0x114 in a
                 * centered box at (cx±150, cy+310) — art (512, 694).
                 */
                int px;
                int py;
                nov_menu_xform_apply(&menu_xf, 512, 694, &px, &py);
                SDL_SetRenderDrawColor(ren, 190, 200, 220, 255);
                nov_font_draw(ren,
                              px - (int)strlen(menu_pnl_nopilot) *
                                       NOV_FONT_CELL_W / 2,
                              py, menu_pnl_nopilot, 1);
            }
            if (menu_overlay != 0) {
                int ox;
                int oy;
                int mx0;
                int my0;
                int hov;
                SDL_GetMouseState(&mx0, &my0);
                dialog_origin(&menu_dlg, win_w, win_h, &ox, &oy);
                hov = nov_dialog_hit(&menu_dlg, mx0 - ox, my0 - oy);
                draw_dialog(ren, &menu_dlg, win_w, win_h, hov,
                            menu_overlay == 4 ? (const char (*)[64])open_names
                                              : NULL,
                            menu_overlay == 4 ? open_count : 0);
            } else if (menu_title_tex == NULL) {
                /* Text-fallback menu only — PE draws no hint bar. */
                SDL_SetRenderDrawColor(ren, 200, 210, 230, 255);
                nov_font_draw(ren, 40, win_h - 36,
                              "N/O/Q/E/P/A  |  Enter  |  click buttons", 1);
            }
            present_frame(ren, win_w, win_h, &running);
            continue;
        }

        if (mode == MODE_MAP) {
            int view_w = nov_status_view_w(&sbar, win_w);
            const char *tname = NULL;
            int tland = 0;
            if (land_tgt != NULL) {
                tname = land_tgt->spob.name;
                tland = 1;
            } else if (land_near != NULL) {
                tname = land_near->spob.name;
            } else if (nearest != NULL) {
                tname = nearest->spob.name;
            }
            draw_galaxy_full(ren, view_w, win_h, &galaxy, &nebulae,
                             world.syst.id, &map, &world.syst, &pui, &legal,
                             map_dominated_syst, &govts, &missions);
            if (map_find_open) {
                draw_dialog(ren, &map_find_dlg, win_w, win_h, -1, NULL, 0);
            }
            nov_status_draw(ren, &sbar, win_w, win_h, &world, &traffic, &vitals,
                            &combat, &pilot, player.cls.name, tname, tland,
                            player.body.x, player.body.y, map.nav_mode,
                            map_syst_name(&galaxy,
                                          nov_map_dest_syst(
                                              &map, world.syst.hyperlinks)),
                            hyper_jump_ready(&player, &vitals, &world, &pilot, &store));
            present_frame(ren, win_w, win_h, &running);
            continue;
        }

        {
            int view_w = nov_status_view_w(&sbar, win_w);
            float cx = (float)view_w * 0.5f;
            float cy = (float)win_h * 0.5f;
            const char *tname = NULL;
            int tland = 0;
            if (land_tgt != NULL) {
                tname = land_tgt->spob.name;
                tland = 1;
            } else if (land_near != NULL) {
                tname = land_near->spob.name;
            } else if (nearest != NULL) {
                tname = nearest->spob.name;
            }

            /* Bible sÿst BkgndColor: RRGGBB, zero meaning pure black. */
            SDL_SetRenderDrawColor(ren,
                                   (Uint8)((world.syst.bkgnd_color >> 16) &
                                           0xffu),
                                   (Uint8)((world.syst.bkgnd_color >> 8) &
                                           0xffu),
                                   (Uint8)(world.syst.bkgnd_color & 0xffu),
                                   255);
            SDL_RenderClear(ren);

            /*
             * When landed, PE shows only the port dialog (no flight view).
             * Drawing stellars+land boxes under the spaceport PICT leaks through
             * the PICT's transparent wells — so skip the world entirely here.
             */
            if (mode == MODE_LANDED && landed != NULL) {
                nov_draw_landed_overlay(ren, view_w, win_h, landed, land_tex,
                                    land_screen, hub_sel, hub_n, hub_ids,
                                    &outfit_shop, &ship_shop, misn_offers,
                                    misn_offer_count, misn_offer_sel, &missions,
                                    &store, &pui, &pilot, trade_sel,
                                    pilot.credits, pilot.free_mass, &world.syst,
                                    &galaxy, &escorts, player.cls.name,
                                    player.cls.name);
            } else {
                /*
                 * No in-flight nebula bitmap: the Bible says nëbu images are
                 * "displayed in the background of the star map" and have no
                 * effect in game, and the PE flight path draws only
                 * BkgndColor plus the star sprites.
                 */
                /*
                 * The PE's "camera" for stars is the player position
                 * itself (ship +0x18/+0x1c), not the view's top-left —
                 * nov_starfield_screen_pos re-adds the viewport centre.
                 * Passing cam_x here would offset the draw from the wrap
                 * band by half a screen and stars would blink out mid-view.
                 */
                draw_stars(ren, &starfield, disp_star);
                /*
                 * Nebula art sits over the starfield and under everything
                 * else — its transparent holes are what let the stars
                 * show through. The texture was already being loaded per
                 * system; it just was never drawn.
                 */
                draw_nebula(ren, nebu_tex, nebu_w, nebu_h, view_w, win_h,
                            cam_x, cam_y);
                /* Asteroids sit between the stars and the stellars. */
                {
                    int ai;

                    for (ai = 0; ai < NOV_ROID_MAX; ai++) {
                        const nov_asteroid *a = &roids.rock[ai];
                        SDL_Texture *at;
                        SDL_Rect ad;

                        if (!disp_roid[ai].visible) {
                            continue;
                        }
                        at = frame_texture(ren,
                                           (nov_sprite *)&roids.sprite[a->type],
                                           disp_roid[ai].frame);
                        if (at == NULL) {
                            continue;
                        }
                        ad.w = roids.sprite[a->type].width;
                        ad.h = roids.sprite[a->type].height;
                        ad.x = disp_roid[ai].x;
                        ad.y = disp_roid[ai].y;
                        SDL_SetTextureBlendMode(at, SDL_BLENDMODE_BLEND);
                        SDL_RenderCopy(ren, at, NULL, &ad);
                        SDL_DestroyTexture(at);
                    }
                }
                draw_stellars(ren, &world, cam_x, cam_y, view_w, win_h,
                              land_near ? land_near : nearest, land_tgt,
                              disp_stellar);

                if (mode == MODE_SPACE || mode == MODE_HYPER) {
                    int ni;
                    draw_npcs(ren, &traffic, cam_x, cam_y, scale,
                              disp_ship);
                    if (mode == MODE_SPACE) {
                        draw_shots(ren, &combat, cam_x, cam_y);
                        for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
                            if (traffic.npcs[ni].alive) {
                                draw_shots(ren, &traffic.npcs[ni].combat, cam_x,
                                           cam_y);
                            }
                        }
                        /* Stellar weapons shoot from their own pools. */
                        for (ni = 0; ni < world.stellar_count; ni++) {
                            if (world.stellars[ni].has_weapon) {
                                draw_shots(ren, &world.stellars[ni].combat,
                                           cam_x, cam_y);
                            }
                        }
                        draw_fx(ren, &traffic, cam_x, cam_y);
                    }
                    /* Bible shän 0x0001|0x0002: glow whenever turning. */
                    if (mode == MODE_SPACE && player.has_glow &&
                        g_prefs_glows &&
                        (player.body.thrust != 0 ||
                         (player.body.turn != 0 &&
                          nov_shan_glow_on_turn(&player.shan)))) {
                        draw_engine_glow(ren, &player.glow, player.glow_w,
                                         player.glow_h, frame, cx, cy, scale);
                    }
                    if (tex != NULL) {
                        SDL_Rect dst;
                        dst.w = player.sprite.width * scale;
                        dst.h = player.sprite.height * scale;
                        dst.x = (int)cx - dst.w / 2;
                        dst.y = (int)cy - dst.h / 2;
                        SDL_RenderCopy(ren, tex, NULL, &dst);
                    }
                }

                if (mode == MODE_HYPER) {
                    draw_hyper_map(ren, view_w, win_h, &world.syst, &hyper);
                }
            }

            nov_status_draw(ren, &sbar, win_w, win_h, &world, &traffic, &vitals,
                            &combat, &pilot, player.cls.name, tname, tland,
                            player.body.x, player.body.y, map.nav_mode,
                            map_syst_name(&galaxy,
                                          nov_map_dest_syst(
                                              &map, world.syst.hyperlinks)),
                            hyper_jump_ready(&player, &vitals, &world, &pilot, &store));
        }

        present_frame(ren, win_w, win_h, &running);
    }

done:
    nov_port_ui_free(&pui);
    nov_status_bar_free(&sbar);
    if (tex != NULL) {
        SDL_DestroyTexture(tex);
    }
    if (nebu_tex != NULL) {
        SDL_DestroyTexture(nebu_tex);
    }
    if (land_tex != NULL) {
        SDL_DestroyTexture(land_tex);
    }
    if (menu_title_tex != NULL) {
        SDL_DestroyTexture(menu_title_tex);
    }
    if (menu_splash_tex != NULL) {
        SDL_DestroyTexture(menu_splash_tex);
    }
    {
        int bi, fr;
        for (bi = 0; bi < 3; bi++) {
            for (fr = 0; fr < 2; fr++) {
                if (menu_btn_tex[bi][fr] != NULL) {
                    SDL_DestroyTexture(menu_btn_tex[bi][fr]);
                }
            }
            nov_sprite_free(&menu_btn_sp[bi]);
        }
    }
    if (ren != NULL) {
        SDL_DestroyRenderer(ren);
    }
    if (win != NULL) {
        SDL_DestroyWindow(win);
    }
    nov_sound_shutdown();
    SDL_Quit();
    nov_traffic_free(&traffic);
    nov_combat_free(&combat);
    game_ship_clear(&player);
    nov_world_clear(&world);
    nov_galaxy_free(&galaxy);
    nov_nebu_set_free(&nebulae);
    nov_store_free(&store);
    return rc;
}
