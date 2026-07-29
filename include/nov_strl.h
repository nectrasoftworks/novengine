#ifndef NOV_STRL_H
#define NOV_STRL_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* STR# string list (Mac). Index is 1-based in resource tools; we store 0-based. */
enum { NOV_STRL_MAX = 128, NOV_STRL_LINE = 96 };

typedef struct nov_strl {
    nov_i16 id;
    int     count;
    char    lines[NOV_STRL_MAX][NOV_STRL_LINE];
} nov_strl;

int nov_strl_load(nov_strl *out, const nov_store *store, nov_i16 id);

/* 1-based index as in ResEdit / Nova; returns "" if missing. */
const char *nov_strl_get(const nov_strl *list, int one_based);

/* STR# 150 button labels (Bible / PE). */
enum {
    NOV_BTN_LEAVE = 1,
    NOV_BTN_BUY = 2,
    NOV_BTN_SELL = 3,
    NOV_BTN_BUY_SHIP = 4,
    NOV_BTN_DONE = 5,
    NOV_BTN_RECHARGE = 6,
    NOV_BTN_TRADE = 7,
    NOV_BTN_OUTFIT = 8,
    NOV_BTN_SHIPYARD = 9,
    NOV_BTN_BAR = 10,
    NOV_BTN_GAMBLE = 11,
    NOV_BTN_HOLOVID = 12,
    NOV_BTN_HIRE = 13,
    NOV_BTN_MISSION_BBS = 16,
    NOV_BTN_ACCEPT = 26,
    NOV_BTN_OKAY = 27,
    NOV_BTN_SELECT = 33,
    NOV_BTN_CANCEL = 34,
    NOV_BTN_INFO = 48,
    NOV_BTN_YES = 50,
    NOV_BTN_NO = 51
};

#ifdef __cplusplus
}
#endif

#endif /* NOV_STRL_H */
