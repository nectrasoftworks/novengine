/*
 * novengine modal dialogs: the DLOG/DITL stand-in builders (keys,
 * prefs, map find, new/open pilot, about, confirm) and the shared
 * dialog draw path, carved out of main.c. App layer only.
 */
#include "nov_app.h"

#include "nov_dialog.h"
#include "nov_font.h"

#include <stdio.h>
#include <string.h>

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
 *
 * PE: DITL 4002 "new key prefs" — subset, geometry only; what each of the
 * PE's own slots binds is not recoverable from the material to hand.
 */
void build_keys_dialog(nov_dialog *d,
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

/*
 * Prefs from DITL 4003 rects when the resource is present, else a grid.
 *
 * PE: FUN_00488650 [Preferences, DLOG/DITL 4003] — subset. Every checkbox
 * maps to the PE's own global; the two arrow pairs become steppers, and
 * the PE has no Cancel here (docs/re/main-menu.md).
 */
void build_prefs_dialog(nov_dialog *d,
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
 *
 * PE: FUN_004aab30 [SystemFinder] — subset, the dialog only; the matching
 * is nov_map_name_matches and the PICT 199 icon is not drawn.
 */
void build_map_find_dialog(nov_dialog *d, char *text, size_t text_sz)
{
    nov_dialog_init(d, "Find System", 320, 120);
    (void)nov_dialog_add_label(d, 16, 16,
                               "Enter the name of a system to find:");
    (void)nov_dialog_add_edit(d, 24, 44, 264, 18, "System", text, text_sz);
    (void)nov_dialog_add_button(d, 60, 80, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
    (void)nov_dialog_add_button(d, 150, 80, 70, 20, "Find", NOV_DLG_ACT_OK);
}

/*
 * The trade amount prompt: caption, an edit field the caller prefills
 * with the cap, OK and Cancel.
 *
 * PE: FUN_0049e8e0 [TradeQuantityPrompt] — subset, the DLOG 1003 shell;
 * the accept loop it runs is nov_trade_prompt_filter, and the caption is
 * the caller's (PE reads STR# 2002 [371]/[372] by buy/sell mode).
 */
void build_trade_qty_dialog(nov_dialog *d,
                            const char *caption,
                            char *text,
                            size_t text_sz)
{
    nov_dialog_init(d, "Amount", 300, 120);
    (void)nov_dialog_add_label(d, 16, 16, caption);
    (void)nov_dialog_add_edit(d, 24, 44, 120, 18, "Amount", text, text_sz);
    (void)nov_dialog_add_button(d, 60, 80, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
    (void)nov_dialog_add_button(d, 150, 80, 70, 20, "OK", NOV_DLG_ACT_OK);
}

/*
 * New Pilot: name, ship name, gender, strict play, pilot-file name.
 *
 * PE: FUN_0048a7e0 [New Pilot dialog] — close, the PE collects the first
 * four and then asks for the file name in a separate 0x40-length prompt
 * (FUN_00497900); we fold that in as a fifth field.
 */
void build_new_pilot_dialog(nov_dialog *d,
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

/*
 * Open Pilot: a scrollable list of the .npil files under Pilots/, with
 * Open and Cancel.
 *
 * PE: FUN_004c9e90 [GetOpenFileNameA] — close, the PE hands the job to the
 * system file dialog; ours is in-engine so it needs no host picker.
 */
void build_open_pilot_dialog(nov_dialog *d, int *sel, int row_count)
{
    nov_dialog_init(d, "Open Pilot", 340, 240);
    (void)nov_dialog_add_label(d, 16, 28, "Select a pilot file:");
    (void)nov_dialog_add_list(d, 16, 46, 308, 122, sel, row_count);
    (void)nov_dialog_add_button(d, 250, 202, 70, 20, "Open", NOV_DLG_ACT_OK);
    (void)nov_dialog_add_button(d, 170, 202, 70, 20, "Cancel",
                                NOV_DLG_ACT_CANCEL);
}

/*
 * About box.
 *
 * PE: FUN_00486120 [About] — subset, static credits; the PE builds its
 * text blob at run time and hides a Konami-style easter egg in it.
 */
void build_about_dialog(nov_dialog *d)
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

/*
 * ALRT stand-in: message + Yes/No (PE STR# 140 idx 8 new-pilot, 10 quit).
 *
 * PE: FUN_004977d0 [yes/no confirm, DLOG 3002] — close, same two answers
 * (its items 1 and 5); the PE outlines item 1 as the default button.
 */
void build_confirm_dialog(nov_dialog *d, const char *msg)
{
    nov_dialog_init(d, "Confirm", 380, 160);
    (void)nov_dialog_add_label(d, 16, 38, msg);
    (void)nov_dialog_add_button(d, 290, 122, 70, 20, "Yes", NOV_DLG_ACT_OK);
    (void)nov_dialog_add_button(d, 210, 122, 70, 20, "No", NOV_DLG_ACT_CANCEL);
}

/*
 * Dialog origin: centered in the view (PE centers DLOGs on the screen).
 *
 * PE: FUN_004cf760 [NewDialog] — match; it re-centres the DLOG's own
 * bounds rect on the display, ignoring the stored top-left.
 */
void dialog_origin(const nov_dialog *d, int win_w, int win_h, int *ox,
                          int *oy)
{
    if (ox != NULL) {
        *ox = (win_w - d->w) / 2;
    }
    if (oy != NULL) {
        *oy = (win_h - d->h) / 2;
    }
}


/*
 * Draw a dialog: dimmed backdrop, panel, title bar, then every item.
 *
 * PE: none — our own chrome. The PE draws through the Mac Dialog Manager,
 * with PICT 7500-7502 supplying the button art.
 */
void draw_dialog(SDL_Renderer *ren,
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
    {
        /* The title bar is chrome, so it takes the system face too. */
        nov_font_face was = nov_font_set_face(NOV_FONT_SYSTEM);

        nov_font_draw(ren, ox + 8, oy + 5, d->title, 1);
        (void)nov_font_set_face(was);
    }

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
            /*
             * Button labels take the system face. The PE resolves the
             * generic name "SYSTEM" to `Charcoal,Lucida_Grande,Chicago`
             * (0x00579a40) and body text to `Geneva,...` (0x00579a90),
             * and Charcoal is shipped beside the executable for exactly
             * this. Centred, since the label is now measured rather than
             * a fixed number of cells wide.
             */
            {
                nov_font_face was = nov_font_set_face(NOV_FONT_SYSTEM);
                int lw = nov_font_text_w(it->label, 1);
                int lx;

                /*
                 * Charcoal is wider than Geneva at the same size, and
                 * these buttons were sized when every glyph was six
                 * pixels. A label that no longer fits drops to the body
                 * face rather than spilling over the border.
                 */
                if (lw > it->w - 8) {
                    (void)nov_font_set_face(NOV_FONT_SANS);
                    lw = nov_font_text_w(it->label, 1);
                }
                lx = (lw < it->w) ? x + (it->w - lw) / 2 : x + 4;
                nov_font_draw(ren, lx, y + (it->h - 8) / 2, it->label, 1);
                (void)nov_font_set_face(was);
            }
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
