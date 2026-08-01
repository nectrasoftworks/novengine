/*
 * Spaceport button rows (PE FUN_0049f1f0 … FUN_004a2f50 family).
 */
#include "nov_peports.h"

#include <stdio.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

int main(void)
{
    int en[NOV_PE_ROW_OUTFIT_N];
    int i;

    for (i = 0; i < NOV_PE_ROW_OUTFIT_N; i++) {
        en[i] = 1;
    }

    /* The three-way choice, and its precedence. */
    expect(nov_pe_button_draw_state(0, 1, en, 3) == NOV_PE_BUTTON_NORMAL,
           "an enabled button that is not the target draws normal");
    expect(nov_pe_button_draw_state(1, 1, en, 3) == NOV_PE_BUTTON_HILITE,
           "the target draws highlighted");
    en[1] = 0;
    expect(nov_pe_button_draw_state(1, 1, en, 3) == NOV_PE_BUTTON_DISABLED,
           "but disabled beats highlighted, even for the target");
    en[1] = 1;

    expect(nov_pe_button_draw_state(0, -1, en, 3) == NOV_PE_BUTTON_NORMAL,
           "a highlight of -1 highlights nothing");
    expect(nov_pe_button_draw_state(9, 1, en, 3) == NOV_PE_BUTTON_DISABLED,
           "an ordinal past the row is disabled");
    expect(nov_pe_button_draw_state(0, 0, NULL, 3) == NOV_PE_BUTTON_DISABLED,
           "no enable array means nothing is drawable");

    /*
     * Ordinal order is not item order. The outfitter fetches item 7
     * before item 4, so sorting the table by item would silently swap
     * Buy and Sell.
     */
    expect(nov_pe_row_outfit[1].ditl_item == 7 &&
               nov_pe_row_outfit[2].ditl_item == 4,
           "the outfitter's Buy (item 7) precedes its Sell (item 4)");
    expect(nov_pe_row_shipyard[0].ditl_item == 7 &&
               nov_pe_row_shipyard[1].ditl_item == 1,
           "the shipyard's Done (item 7) precedes its Buy (item 1)");

    /* Done is caption 4 wherever it appears, except the BBS, which has none. */
    expect(nov_pe_row_trade[0].caption == 4 &&
               nov_pe_row_outfit[0].caption == 4 &&
               nov_pe_row_shipyard[0].caption == 4 &&
               nov_pe_row_escort[0].caption == 4,
           "Done is caption 4 in all four rows that have one");
    expect(nov_pe_row_bbs[0].caption == 25 && nov_pe_row_bbs[1].caption == 0,
           "the BBS leaves with caption 0 and accepts with 25");

    /* Both scrolling rows share the arrow captions. */
    expect(nov_pe_row_outfit[3].caption == 18 &&
               nov_pe_row_outfit[4].caption == 19 &&
               nov_pe_row_shipyard[3].caption == 18 &&
               nov_pe_row_shipyard[4].caption == 19,
           "the scroll arrows are captions 18 and 19 in both rows");

    /* The shipyard's conditional caption is a different slot's text. */
    expect(nov_pe_row_shipyard[1].caption != NOV_PE_CAPTION_HIRE_ESCORT,
           "the shipyard table holds Buy Ship, not Hire Escort");

    printf(fails ? "nov_test_peports: FAILED (%d)\n"
                 : "nov_test_peports: ALL PASS\n",
           fails);
    return fails ? 1 : 0;
}
