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

/*
 * Fetch a single 1-based entry without the NOV_STRL_MAX cap (STR# 2002
 * main-screen labels sit at indices 251+). out always NUL-terminated.
 */
int nov_strl_get_one(const nov_store *store,
                     nov_i16 id,
                     int one_based,
                     char *out,
                     size_t out_sz);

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
    NOV_BTN_CLOSE_CHANNEL = 21,
    NOV_BTN_GREETINGS = 22,
    NOV_BTN_REQUEST_ASSIST = 23,
    NOV_BTN_OFFER_BRIBE = 24,
    NOV_BTN_BEG_MERCY = 25,
    NOV_BTN_RELEASE = 32,
    NOV_BTN_ABORT = 35,
    /* The plunder dialog's take buttons (PE DITL 1011). */
    NOV_BTN_CARGO = 40,
    NOV_BTN_CREDITS = 41,
    NOV_BTN_AMMO = 42,
    NOV_BTN_ENERGY = 43,
    NOV_BTN_CAPTURE_SHIP = 44,
    NOV_BTN_INFO = 48,
    NOV_BTN_YES = 50,
    NOV_BTN_NO = 51
};

/*
 * Strip a designer's trailing ";" comment from a resource name, in place.
 *
 * The PE scans BACKWARDS from the end, which is not the same as cutting
 * at the first ';'. Two consequences worth having:
 *
 *   "Federation; navy; rank"  keeps "Federation; navy" — only the LAST
 *                             comment goes, not everything after the
 *                             first semicolon;
 *   "Rank   ; note"           keeps "Rank" — the run of spaces before
 *                             the semicolon is eaten too, so names do
 *                             not come out with invisible padding.
 *
 * A name that is nothing but a comment collapses to empty.
 *
 * PE: FUN_004cd230 — match.
 */
void nov_strl_strip_comment(char *s);

/*
 * Convert a Mac Pascal string (leading length byte) to a C string in
 * place: every byte shifts down one and a NUL goes on the end. `s` must
 * have room for the terminator, which it does — the length byte it
 * overwrites is the room.
 *
 * PE: FUN_0046d250 — match; the PE unrolls the copy eight bytes at a
 * time, which changes nothing but the instruction count.
 */
void nov_strl_pascal_to_c(unsigned char *s);

#ifdef __cplusplus
}
#endif

#endif /* NOV_STRL_H */
