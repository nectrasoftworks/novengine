#ifndef NOV_TRADE_H
#define NOV_TRADE_H

#include "nov_spob.h"
#include "nov_types.h"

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
 * Unit price at this stellar (PE FUN_0048c730):
 *   mult ≈ 1.25 (default)
 *   low  → base/mult  (min 5)
 *   med  → base
 *   high → base*mult  (min 5)
 *   none → 0
 */
int nov_trade_unit_price(const nov_spob *spob, int cargo_type);

/* 1 if spob has commodity exchange (flags1 & 0x2) and any cargo level. */
int nov_spob_has_trade(const nov_spob *s);

const char *nov_trade_name(int cargo_type);
const char *nov_trade_abbrev(int cargo_type);

#ifdef __cplusplus
}
#endif

#endif /* NOV_TRADE_H */
