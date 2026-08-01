#ifndef NOV_DIALOG_H
#define NOV_DIALOG_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Custom modal widgets standing in for PE's Mac DLOG/DITL dialogs
 * (MainScreenAction 00486ed0 → prefs 00488650 / about 00486120 /
 * new-pilot 0048a7e0, plus ALRT confirms via STR# 140).
 *
 * Pure state + hit-testing; drawing lives in main.c so this stays
 * SDL-free and unit-testable. Item rects are in PE dialog-local
 * coordinates (DITL space) and are placed by the caller.
 *
 * PE: none — the PE uses the Mac Dialog Manager throughout; the item
 * array it builds from a DITL (FUN_004cef50) is the closest thing.
 */

enum {
    NOV_DLG_ITEM_MAX = 40,
    NOV_DLG_TEXT_MAX = 64
};

typedef enum nov_dlg_kind {
    NOV_DLG_ITEM_LABEL = 0,
    NOV_DLG_ITEM_BUTTON,
    NOV_DLG_ITEM_CHECK,
    NOV_DLG_ITEM_EDIT,   /* single-line text field */
    NOV_DLG_ITEM_RADIO,
    NOV_DLG_ITEM_STEPPER, /* value with up/down arrows + label */
    NOV_DLG_ITEM_LIST     /* scrollable row list (save files) */
} nov_dlg_kind;

typedef struct nov_dlg_item {
    nov_dlg_kind kind;
    int          x;
    int          y;
    int          w;
    int          h;
    char         label[NOV_DLG_TEXT_MAX];
    /* CHECK/RADIO: 0/1. STEPPER: current value. LIST: selected row. */
    int         *value;   /* bound storage (may be NULL for labels) */
    int          min;     /* STEPPER bounds / RADIO group id */
    int          max;
    char        *text;    /* EDIT buffer (caller-owned) */
    size_t       text_sz;
    int          action;  /* BUTTON: returned action code */
    int          enabled;
} nov_dlg_item;

typedef struct nov_dialog {
    char         title[NOV_DLG_TEXT_MAX];
    int          w; /* dialog size in PE-local units */
    int          h;
    nov_dlg_item items[NOV_DLG_ITEM_MAX];
    int          count;
    int          focus;    /* index of focused EDIT/LIST item, or -1 */
    int          list_top; /* first visible LIST row */
} nov_dialog;

/* Button action codes (PE: DITL item 1 = OK, Cancel where present). */
enum {
    NOV_DLG_ACT_NONE = 0,
    NOV_DLG_ACT_OK = 1,
    NOV_DLG_ACT_CANCEL = 2,
    NOV_DLG_ACT_KEYS = 3, /* prefs "Key Settings" (DITL 16) */
    NOV_DLG_ACT_DELETE = 4
};

void nov_dialog_init(nov_dialog *d, const char *title, int w, int h);

/* Append items; returns the new item's index or -1 when full. PE: none. */
int nov_dialog_add_label(nov_dialog *d, int x, int y, const char *text);
int nov_dialog_add_button(nov_dialog *d,
                          int x,
                          int y,
                          int w,
                          int h,
                          const char *label,
                          int action);
int nov_dialog_add_check(nov_dialog *d,
                         int x,
                         int y,
                         int w,
                         int h,
                         const char *label,
                         int *value);
int nov_dialog_add_edit(nov_dialog *d,
                        int x,
                        int y,
                        int w,
                        int h,
                        const char *label,
                        char *buf,
                        size_t buf_sz);
int nov_dialog_add_radio(nov_dialog *d,
                         int x,
                         int y,
                         int w,
                         int h,
                         const char *label,
                         int *value,
                         int group,
                         int on_value);
int nov_dialog_add_stepper(nov_dialog *d,
                           int x,
                           int y,
                           int w,
                           int h,
                           const char *label,
                           int *value,
                           int min,
                           int max);
int nov_dialog_add_list(nov_dialog *d,
                        int x,
                        int y,
                        int w,
                        int h,
                        int *selected,
                        int row_count);

/* Item index at dialog-local (mx,my), or -1. PE: none — FindDialogItem. */
int nov_dialog_hit(const nov_dialog *d, int mx, int my);

/*
 * Click an item: toggles CHECK, sets RADIO, focuses EDIT/LIST, steps a
 * STEPPER (right half = +1, left half = −1), selects a LIST row given the
 * row height. Returns a button's action code, else NOV_DLG_ACT_NONE.
 *
 * PE: none — control tracking lives in the Dialog Manager.
 */
int nov_dialog_click(nov_dialog *d, int index, int mx, int my, int row_h);

/* Type into the focused EDIT item (printable ASCII). PE: none. */
void nov_dialog_text_input(nov_dialog *d, const char *utf8);
/* Backspace on the focused EDIT item. PE: none. */
void nov_dialog_backspace(nov_dialog *d);

/* Move LIST selection by delta, keeping list_top in view. PE: none. */
void nov_dialog_list_move(nov_dialog *d, int delta, int row_count, int visible);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DIALOG_H */
