#ifndef NOV_TRADE_H
#define NOV_TRADE_H

#include "nov_spob.h"
#include "nov_types.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Six standard commodities (STR# 4000 / PE FUN_00469d30 cases 0–5). */
enum {
    NOV_CARGO_FOOD = 0,
    NOV_CARGO_INDUSTRIAL = 1,
    NOV_CARGO_MEDICAL = 2,
    NOV_CARGO_LUXURY = 3,
    NOV_CARGO_METAL = 4,
    NOV_CARGO_EQUIPMENT = 5,
    NOV_CARGO_TYPES = 6
};

/* PE level: 0 = no trade, 1 = low, 2 = medium, 4 = high (FUN_00469d30). */
int nov_trade_level(const nov_spob *spob, int cargo_type);

/* STR# 4004 base prices: 75, 350, 750, 900, 200, 550. */
int nov_trade_base_price(int cargo_type);

/*
 * Price spread multiplier (PE FUN_0048c730 preamble):
 *   1.25 normally, 1.10 when the player's legal record in this system is
 *   negative (criminals get thinner margins), 1.50 when the stellar sets the
 *   wide-spread flag. Pass legal_record and wide_spread from the caller.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match.
 */
#define NOV_TRADE_MULT_DEFAULT 1.25f
#define NOV_TRADE_MULT_CRIMINAL 1.10f
#define NOV_TRADE_MULT_WIDE 1.50f

float nov_trade_mult(int legal_record, int wide_spread);

/*
 * Unit price at this stellar (PE FUN_0048c730):
 *   low  → base/mult  (min 5)
 *   med  → base
 *   high → base*mult  (min 5)
 *   none → 0
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — subset, no crön or mission-cargo
 * adjustment.
 */
int nov_trade_unit_price(const nov_spob *spob, int cargo_type);

/* Same, with the PE spread multiplier applied (legal record aware). */
int nov_trade_unit_price_mult(const nov_spob *spob,
                             int cargo_type,
                             int legal_record,
                             int wide_spread);

/*
 * Quantity one buy/sell click moves (PE FUN_0048c730 items 0xd/0xe):
 * 10 at a time, or the amount typed when the modifier key is held.
 * Returns the clamped amount given what is affordable and what fits.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — close, PE's modifier opens an
 * amount dialog instead of lifting the cap in place.
 */
int nov_trade_click_qty(int affordable, int space_or_held, int modifier_held);

/*
 * One round of the amount prompt's accept loop (DLOG 1003). The field
 * opens prefilled with `max`. On OK, the entry either passes — return
 * the quantity, >= 0 — or is refused with a beep: return -1 and write
 * what the PE refills the field with before selecting it again:
 *
 *   mixed entry     → its digits only ("1a2" → "12")
 *   empty entry     → left empty
 *   negative number → "0" (only reachable via overflow)
 *   over the cap    → the cap
 *
 * An over-cap or negative ask is NOT accepted at the clamp — the PE
 * re-prompts with the clamp in the field and the player confirms it.
 *
 * PE: FUN_0049e8e0 [TradeQuantityPrompt] — match, the loop's arithmetic
 * and refill rules; the dialog chrome around it is the caller's.
 */
int nov_trade_prompt_filter(const char *text,
                            int max,
                            char *refill,
                            size_t refill_sz);

/* 1 if spob has commodity exchange (flags1 & 0x2) and any cargo level. */
int nov_spob_has_trade(const nov_spob *s);

const char *nov_trade_name(int cargo_type);
const char *nov_trade_abbrev(int cargo_type);

#ifdef __cplusplus
}
#endif

#endif /* NOV_TRADE_H */
