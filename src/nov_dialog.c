#include "nov_dialog.h"

#include <stdio.h>
#include <string.h>

/*
 * Start an empty dialog of the given PE-local size.
 *
 * PE: none — the PE's dialogs are Mac DLOG/DITL resources instantiated by
 * the Dialog Manager (FUN_004cf760); nothing builds one item by item.
 */
void nov_dialog_init(nov_dialog *d, const char *title, int w, int h)
{
    if (d == NULL) {
        return;
    }
    memset(d, 0, sizeof(*d));
    snprintf(d->title, sizeof(d->title), "%s", title != NULL ? title : "");
    d->w = w > 0 ? w : 320;
    d->h = h > 0 ? h : 200;
    d->focus = -1;
}

/*
 * Append one item and hand back a pointer for the caller to finish.
 *
 * PE: none — the PE fills the same array by walking a DITL
 * (FUN_004cef50), so the items come from the resource, not from code.
 */
static nov_dlg_item *push(nov_dialog *d, nov_dlg_kind kind, int x, int y,
                          int w, int h, const char *label)
{
    nov_dlg_item *it;
    if (d == NULL || d->count >= NOV_DLG_ITEM_MAX) {
        return NULL;
    }
    it = &d->items[d->count++];
    memset(it, 0, sizeof(*it));
    it->kind = kind;
    it->x = x;
    it->y = y;
    it->w = w;
    it->h = h;
    it->enabled = 1;
    if (label != NULL) {
        snprintf(it->label, sizeof(it->label), "%s", label);
    }
    return it;
}

/* PE: none — see push: the PE's static text comes from DITL type 8. */
int nov_dialog_add_label(nov_dialog *d, int x, int y, const char *text)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_LABEL, x, y, 0, 12, text);
    return it != NULL ? d->count - 1 : -1;
}

/* PE: none — see push: the PE's buttons come from DITL type 4. */
int nov_dialog_add_button(nov_dialog *d, int x, int y, int w, int h,
                          const char *label, int action)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_BUTTON, x, y, w, h, label);
    if (it == NULL) {
        return -1;
    }
    it->action = action;
    return d->count - 1;
}

/* PE: none — see push: the PE's checkboxes come from DITL type 5. */
int nov_dialog_add_check(nov_dialog *d, int x, int y, int w, int h,
                         const char *label, int *value)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_CHECK, x, y, w, h, label);
    if (it == NULL) {
        return -1;
    }
    it->value = value;
    return d->count - 1;
}

/* PE: none — see push: the PE's text fields come from DITL type 16. */
int nov_dialog_add_edit(nov_dialog *d, int x, int y, int w, int h,
                        const char *label, char *buf, size_t buf_sz)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_EDIT, x, y, w, h, label);
    if (it == NULL) {
        return -1;
    }
    it->text = buf;
    it->text_sz = buf_sz;
    if (d->focus < 0) {
        d->focus = d->count - 1; /* first field takes focus (PE behavior) */
    }
    return d->count - 1;
}

/* PE: none — see push: the PE's radio buttons come from DITL type 6. */
int nov_dialog_add_radio(nov_dialog *d, int x, int y, int w, int h,
                         const char *label, int *value, int group,
                         int on_value)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_RADIO, x, y, w, h, label);
    if (it == NULL) {
        return -1;
    }
    it->value = value;
    it->min = group;
    it->max = on_value;
    return d->count - 1;
}

/*
 * One widget standing in for the PE's label + value + up/down arrow trio
 * (prefs DITL 4003 items 4/5/6-7 and 23/24/25-26).
 *
 * PE: none — the PE draws three separate userItems.
 */
int nov_dialog_add_stepper(nov_dialog *d, int x, int y, int w, int h,
                           const char *label, int *value, int min, int max)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_STEPPER, x, y, w, h, label);
    if (it == NULL) {
        return -1;
    }
    it->value = value;
    it->min = min;
    it->max = max;
    return d->count - 1;
}

/* PE: none — stands in for a Mac List Manager list. */
int nov_dialog_add_list(nov_dialog *d, int x, int y, int w, int h,
                        int *selected, int row_count)
{
    nov_dlg_item *it = push(d, NOV_DLG_ITEM_LIST, x, y, w, h, NULL);
    if (it == NULL) {
        return -1;
    }
    it->value = selected;
    it->min = 0;
    it->max = row_count;
    d->focus = d->count - 1;
    return d->count - 1;
}

/*
 * Item index at dialog-local (mx, my), skipping labels and disabled items.
 *
 * PE: none — the Dialog Manager's FindDialogItem, which the PE reaches
 * through its modal loop (FUN_004cfdd0) rather than as its own call.
 */
int nov_dialog_hit(const nov_dialog *d, int mx, int my)
{
    int i;
    if (d == NULL) {
        return -1;
    }
    for (i = 0; i < d->count; i++) {
        const nov_dlg_item *it = &d->items[i];
        if (it->kind == NOV_DLG_ITEM_LABEL || !it->enabled) {
            continue;
        }
        if (mx >= it->x && mx < it->x + it->w && my >= it->y &&
            my < it->y + it->h) {
            return i;
        }
    }
    return -1;
}

/*
 * Apply a click to one item and report a button's action code.
 *
 * PE: none — the PE's control tracking lives in the Dialog Manager and
 * each dialog's own filter proc.
 */
int nov_dialog_click(nov_dialog *d, int index, int mx, int my, int row_h)
{
    nov_dlg_item *it;
    if (d == NULL || index < 0 || index >= d->count) {
        return NOV_DLG_ACT_NONE;
    }
    it = &d->items[index];
    if (!it->enabled) {
        return NOV_DLG_ACT_NONE;
    }
    switch (it->kind) {
    case NOV_DLG_ITEM_BUTTON:
        return it->action;
    case NOV_DLG_ITEM_CHECK:
        if (it->value != NULL) {
            *it->value = *it->value ? 0 : 1;
        }
        break;
    case NOV_DLG_ITEM_RADIO:
        if (it->value != NULL) {
            *it->value = it->max;
        }
        break;
    case NOV_DLG_ITEM_EDIT:
        d->focus = index;
        break;
    case NOV_DLG_ITEM_STEPPER:
        if (it->value != NULL) {
            int step = (mx - it->x) * 2 >= it->w ? 1 : -1;
            int v = *it->value + step;
            if (v < it->min) {
                v = it->min;
            }
            if (v > it->max) {
                v = it->max;
            }
            *it->value = v;
        }
        break;
    case NOV_DLG_ITEM_LIST:
        d->focus = index;
        if (it->value != NULL && row_h > 0) {
            int row = d->list_top + (my - it->y) / row_h;
            if (row >= 0 && row < it->max) {
                *it->value = row;
            }
        }
        break;
    default:
        break;
    }
    return NOV_DLG_ACT_NONE;
}

/* PE: none — stands in for Mac TextEdit on the focused field. */
void nov_dialog_text_input(nov_dialog *d, const char *utf8)
{
    nov_dlg_item *it;
    size_t len;
    const char *p;
    if (d == NULL || utf8 == NULL || d->focus < 0 || d->focus >= d->count) {
        return;
    }
    it = &d->items[d->focus];
    if (it->kind != NOV_DLG_ITEM_EDIT || it->text == NULL || it->text_sz < 2) {
        return;
    }
    len = strlen(it->text);
    for (p = utf8; *p != '\0'; p++) {
        unsigned char c = (unsigned char)*p;
        if (c < 32 || c > 126) {
            continue; /* PE name fields are Mac-Roman printable */
        }
        if (len + 1 >= it->text_sz) {
            break;
        }
        it->text[len++] = (char)c;
    }
    it->text[len] = '\0';
}

/* PE: none — stands in for Mac TextEdit. */
void nov_dialog_backspace(nov_dialog *d)
{
    nov_dlg_item *it;
    size_t len;
    if (d == NULL || d->focus < 0 || d->focus >= d->count) {
        return;
    }
    it = &d->items[d->focus];
    if (it->kind != NOV_DLG_ITEM_EDIT || it->text == NULL) {
        return;
    }
    len = strlen(it->text);
    if (len > 0) {
        it->text[len - 1] = '\0';
    }
}

/* PE: none — stands in for Mac List Manager keyboard scrolling. */
void nov_dialog_list_move(nov_dialog *d, int delta, int row_count, int visible)
{
    int i;
    if (d == NULL || row_count <= 0) {
        return;
    }
    for (i = 0; i < d->count; i++) {
        nov_dlg_item *it = &d->items[i];
        int sel;
        if (it->kind != NOV_DLG_ITEM_LIST || it->value == NULL) {
            continue;
        }
        sel = *it->value + delta;
        if (sel < 0) {
            sel = 0;
        }
        if (sel >= row_count) {
            sel = row_count - 1;
        }
        *it->value = sel;
        if (visible > 0) {
            if (sel < d->list_top) {
                d->list_top = sel;
            } else if (sel >= d->list_top + visible) {
                d->list_top = sel - visible + 1;
            }
            if (d->list_top < 0) {
                d->list_top = 0;
            }
        }
        return;
    }
}
