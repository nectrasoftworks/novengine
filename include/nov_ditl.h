#ifndef NOV_DITL_H
#define NOV_DITL_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Classic Mac DITL item type (low 7 bits). High bit = disabled.
 *
 * PE: FUN_004cef50 [DITL walk] — match, it switches on the same values.
 */
enum {
    NOV_DITL_USER = 0,
    NOV_DITL_BTN = 4,
    NOV_DITL_CHK = 5,
    NOV_DITL_RADIO = 6,
    NOV_DITL_CTRL = 7,
    NOV_DITL_STAT = 8,
    NOV_DITL_EDIT = 16,
    NOV_DITL_ICON = 32,
    NOV_DITL_PICT = 64
};

enum { NOV_DITL_MAX_ITEMS = 32, NOV_DITL_TITLE_MAX = 64 };

typedef struct nov_ditl_item {
    nov_i16 top;
    nov_i16 left;
    nov_i16 bottom;
    nov_i16 right;
    nov_u8  type;     /* low 7 bits */
    int     enabled;  /* 1 if type high bit clear */
    char    title[NOV_DITL_TITLE_MAX]; /* text/btn title if present */
} nov_ditl_item;

typedef struct nov_ditl {
    nov_i16        id;
    int            count;
    nov_ditl_item  items[NOV_DITL_MAX_ITEMS];
    /* Bounding box of all items (local coords). */
    nov_i16        bound_top;
    nov_i16        bound_left;
    nov_i16        bound_bottom;
    nov_i16        bound_right;
} nov_ditl;

/* DLOG: dialog window size (width/height from rect). PE: 008730a1. */
typedef struct nov_dlog {
    nov_i16 id;
    nov_i16 top;
    nov_i16 left;
    nov_i16 bottom;
    nov_i16 right;
    int     width;
    int     height;
} nov_dlog;

/* PE: FUN_004cef50 [DITL walk] — subset; loads go through FUN_004cf760. */
int nov_ditl_parse(nov_ditl *out, nov_i16 id, const nov_u8 *data, size_t size);
int nov_ditl_load(nov_ditl *out, const nov_store *store, nov_i16 id);

/* PE: 008730a1 [DLOG bounds] — subset; the PE also centres the window. */
int nov_dlog_parse(nov_dlog *out, nov_i16 id, const nov_u8 *data, size_t size);
int nov_dlog_load(nov_dlog *out, const nov_store *store, nov_i16 id);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DITL_H */
