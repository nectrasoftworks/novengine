#ifndef NOV_JUNK_H
#define NOV_JUNK_H

#include "nov_bits.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * jünk — specialised commodities sold and bought at a few named
 * stellars (Bible). The PE keeps them in the 0x80-entry, 0x526-stride
 * table at DAT_005914bc (loader 004bd3c0 @004c58c5: disk +0x00 SoldAt
 * → runtime +0x0, +0x10 BoughtAt → +0x10 — both id-to-index converted —
 * +0x20 BasePrice, +0x22 Flags → +0x24, +0x24 ScanMask → +0x26, the
 * resource name → +0x28, LCName/Abbrev strings, BuyOn +0xa6 → +0x328,
 * SellOn +0x1a5 → +0x427). The player's tonnage aboard lives at
 * +0x22 of each runtime record and persists in the pilot file; the
 * engine keeps it on nov_pilot instead (pilot.junk).
 *
 * The commodity exchange (0048c730) seats at most two jünk rows under
 * the six standard ones: slot 6 is the type this stellar BUYS from the
 * player (BoughtAt match, price base × spread, gated by BuyOn), slot 7
 * the type it SELLS (SoldAt match, price base ÷ spread, gated by
 * SellOn) — buy at the source cheap, haul it to the buyer dear.
 */

enum { NOV_JUNK_MAX = 128 };

/* Bible Flags. No stock CE record sets either. */
#define NOV_JUNK_FLAG_TRIBBLES   0x0001u /* multiplies in the hold */
#define NOV_JUNK_FLAG_PERISHABLE 0x0002u /* decays away in the hold */

typedef struct nov_junk {
    nov_i16 id;
    char    name[64];     /* resource name; the exchange row label */
    nov_i16 sold_at[8];   /* spöb ids; -1 unused (0 normalizes to -1) */
    nov_i16 bought_at[8];
    nov_i16 base_price;
    nov_u16 flags;
    nov_u16 scan_mask;    /* vs gövt ScanMask: contraband when ANDs */
    char    lc_name[64];  /* player-info line, e.g. "machine parts" */
    char    abbrev[64];   /* status-bar short name, e.g. "Parts" */
    char    buy_on[256];  /* ncb gating the bought-here row */
    char    sell_on[256]; /* ncb gating the sold-here row */
} nov_junk;

typedef struct nov_junk_table {
    nov_junk def[NOV_JUNK_MAX];
    nov_u8   loaded[NOV_JUNK_MAX];
    int      count;
} nov_junk_table;

int nov_junk_parse(nov_junk *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

void nov_junk_table_init(nov_junk_table *t);

/* Load every jünk in the store (ids 128..255). Returns the count. */
int nov_junk_table_load(nov_junk_table *t, const nov_store *store);

/*
 * The record this stellar buys from the player (exchange slot 6), or
 * -1. First loaded record whose BoughtAt list names the spöb and whose
 * BuyOn test passes — the PE takes the first match and stops.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its DAT_007d4bb2 scan.
 */
int nov_junk_bought_here(const nov_junk_table *t,
                         nov_i16 spob_id,
                         const nov_bits *bits);

/*
 * The record this stellar sells to the player (exchange slot 7), or -1.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its DAT_007d4bb4 scan.
 */
int nov_junk_sold_here(const nov_junk_table *t,
                       nov_i16 spob_id,
                       const nov_bits *bits);

/*
 * A jünk row's unit price: base × spread on the bought-here row, base ÷
 * spread on the sold-here row, truncated as the PE's float-to-int casts
 * are. No five-credit floor — the exchange only applies that to the six
 * standard commodities.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match.
 */
int nov_junk_price(nov_i16 base_price, float spread, int bought_here_row);

#ifdef __cplusplus
}
#endif

#endif /* NOV_JUNK_H */
