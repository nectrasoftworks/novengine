#include "nov_peports.h"

#include <stddef.h>

/*
 * Trade Center, DLOG 1001. PE FUN_004a06a0 fetches items 1, 13, 14 in
 * that order and captions them 4, 1, 2.
 *
 * PE: FUN_004a06a0 — subset, its table.
 */
const nov_pe_button nov_pe_row_trade[NOV_PE_ROW_TRADE_N] = {
    { 1, 4 },  /* Done */
    { 13, 1 }, /* Buy */
    { 14, 2 }  /* Sell */
};

/*
 * Outfitter, DLOG 1002. Items 1, 7, 4, 10, 11 — note 7 comes before 4,
 * so ordinal order is not item order and the table cannot be sorted.
 *
 * PE: FUN_0049fbb0 — subset, its table.
 */
const nov_pe_button nov_pe_row_outfit[NOV_PE_ROW_OUTFIT_N] = {
    { 1, 4 },   /* Done */
    { 7, 1 },   /* Buy */
    { 4, 2 },   /* Sell */
    { 10, 18 }, /* scroll up */
    { 11, 19 }  /* scroll down */
};

/*
 * Shipyard, DLOG 1004. Ordinal 1's caption is conditional — see
 * NOV_PE_CAPTION_HIRE_ESCORT.
 *
 * PE: FUN_0049f6f0 — subset, its table.
 */
const nov_pe_button nov_pe_row_shipyard[NOV_PE_ROW_SHIPYARD_N] = {
    { 7, 4 },   /* Done */
    { 1, 3 },   /* Buy Ship, or Hire Escort */
    { 10, 47 }, /* Info */
    { 12, 18 }, /* scroll up */
    { 13, 19 }  /* scroll down */
};

/*
 * Mission BBS, DLOG 1006.
 *
 * PE: FUN_004a1290 — subset, its table.
 */
const nov_pe_button nov_pe_row_bbs[NOV_PE_ROW_BBS_N] = {
    { 1, 25 }, /* Accept */
    { 7, 0 }   /* Leave */
};

/*
 * Escorts, DLOG 1022.
 *
 * PE: FUN_004a1520 — subset, its table.
 */
const nov_pe_button nov_pe_row_escort[NOV_PE_ROW_ESCORT_N] = {
    { 1, 4 },  /* Done */
    { 5, 34 }  /* Dismiss */
};

/*
 * PE: FUN_004a06a0 and its four siblings — match.
 */
nov_pe_button_state nov_pe_button_draw_state(int ordinal,
                                             int highlight,
                                             const int *enabled,
                                             int count)
{
    if (ordinal < 0 || ordinal >= count) {
        return NOV_PE_BUTTON_DISABLED;
    }
    /*
     * Disabled first. The PE's loop is if (!enabled) … else if (ordinal
     * == highlight) …, so a disabled button never reaches the highlight
     * test even when it is the one being pressed.
     */
    if (enabled == NULL || !enabled[ordinal]) {
        return NOV_PE_BUTTON_DISABLED;
    }
    if (ordinal == highlight) {
        return NOV_PE_BUTTON_HILITE;
    }
    return NOV_PE_BUTTON_NORMAL;
}
