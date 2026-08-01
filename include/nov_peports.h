#ifndef NOV_PEPORTS_H
#define NOV_PEPORTS_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The spaceport sub-dialogs' button rows, as the PE lays them out.
 * See docs/re/spaceport.md §4.
 *
 * Each sub-dialog has its own drawer in the FUN_0049f1f0 … FUN_004a2f50
 * family, and they are all the same function with different tables: fetch
 * a fixed list of DITL item rects, decide an enabled flag per button, then
 * draw each one disabled, highlighted or normal. FUN_004a2f50 is the odd
 * one out — it is not a row at all but the art loader that fills the nine
 * three-slice button PICTs (7500+ and 7600+) the others draw with.
 *
 * What is modelled here is the part that is data: which DITL item each
 * button is, and which caption it takes. The enable predicates are per
 * dialog and reach into shop state we do not hold yet; see below.
 */

/* Draw states the PE passes to its button blitter. */
typedef enum nov_pe_button_state {
    NOV_PE_BUTTON_DISABLED = -1,
    NOV_PE_BUTTON_NORMAL = 0,
    NOV_PE_BUTTON_HILITE = 1
} nov_pe_button_state;

typedef struct nov_pe_button {
    int ditl_item; /* 1-based DITL item number */
    int caption;   /* index into the dialog's STR# 150 caption cache */
} nov_pe_button;

/*
 * The five rows. Ordinals are positions in these arrays, and that is what
 * the drawer compares its highlight argument against — not the DITL item
 * number, which is neither contiguous nor in order.
 *
 * The caption indices are ZERO-based here, matching the PE's own table.
 * docs/re/spaceport.md quotes them one higher because it counts STR# 150
 * entries from 1; the same off-by-one as the legal-status ladder.
 *
 * PE: FUN_004a06a0 / FUN_0049fbb0 / FUN_0049f6f0 / FUN_004a1290 /
 * FUN_004a1520 — subset, the item and caption tables each one holds.
 */
#define NOV_PE_ROW_TRADE_N 3
#define NOV_PE_ROW_OUTFIT_N 5
#define NOV_PE_ROW_SHIPYARD_N 5
#define NOV_PE_ROW_BBS_N 2
#define NOV_PE_ROW_ESCORT_N 2

extern const nov_pe_button nov_pe_row_trade[NOV_PE_ROW_TRADE_N];
extern const nov_pe_button nov_pe_row_outfit[NOV_PE_ROW_OUTFIT_N];
extern const nov_pe_button nov_pe_row_shipyard[NOV_PE_ROW_SHIPYARD_N];
extern const nov_pe_button nov_pe_row_bbs[NOV_PE_ROW_BBS_N];
extern const nov_pe_button nov_pe_row_escort[NOV_PE_ROW_ESCORT_N];

/*
 * The shipyard's second button changes caption rather than its slot: it
 * reads "Buy Ship" in a shipyard and "Hire Escort" where the dialog is
 * hiring. nov_pe_row_shipyard carries the buy caption; swap in this one
 * for the hire case.
 *
 * PE: FUN_0049f6f0 — subset, the branch at the top of its caption table.
 */
#define NOV_PE_CAPTION_HIRE_ESCORT 12

/*
 * How the PE draws button `ordinal` given which one is highlighted.
 *
 * Note the precedence: disabled wins over highlighted. A button that is
 * both the highlight target and disabled draws disabled, because the PE
 * tests the enable flag first and never reaches the highlight compare.
 * `highlight` of -1 (or any ordinal not in the row) simply highlights
 * nothing.
 *
 * PE: FUN_004a06a0 and its four siblings — match, the three-way choice
 * at the centre of each one's loop.
 */
nov_pe_button_state nov_pe_button_draw_state(int ordinal,
                                             int highlight,
                                             const int *enabled,
                                             int count);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PEPORTS_H */
