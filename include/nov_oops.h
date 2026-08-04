#ifndef NOV_OOPS_H
#define NOV_OOPS_H

#include "nov_bits.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * öops — planetary "disasters" (Bible): a per-day chance that one
 * commodity's price at one stellar becomes BasePrice + PriceDelta for
 * Duration days, with the resource's name shown in the commodity
 * exchange while it runs.
 *
 * PE runtime: the 0x100-entry, 0x210-stride table at DAT_0059149c,
 * loaded by 004bd3c0 (disk +0 Stellar → +0x0, +2 Commodity → +0x4,
 * +4 PriceDelta → +0x6, +6 Duration → +0x8, +8 Freq → +0xa,
 * +0xa ActivateOn → +0xe), rolled daily by FUN_00424f90, and read by
 * the trade center 0048c730 for the price override.
 */

enum { NOV_OOPS_MAX = 256 };

typedef struct nov_oops {
    nov_i16 id;
    char    name[64]; /* the disaster line the exchange shows */
    /*
     * Bible Stellar: 128-1628 a spöb id; -1 any inhabited stellar
     * (rolled at activation, PE re-rolls random(0x800) until the slot
     * is live and not flagged uninhabited); -2 nothing — news-only
     * records that the daily roll never activates.
     */
    nov_i16 stellar;
    nov_i16 commodity;   /* 0 food … 5 equipment */
    nov_i16 price_delta; /* added to the commodity's BASE price */
    nov_i16 duration;    /* days it runs; PE re-arms a negative one */
    nov_i16 freq;        /* percent chance per day to start */
    char    activate_on[256]; /* ncb test; blank = always */
} nov_oops;

/* Live state, PE table +0x2 (stellar index; we keep the id) / +0xc. */
typedef struct nov_oops_state {
    nov_i16 active_spob; /* spöb id, -1 idle */
    nov_i16 days_left;   /* -1 idle */
} nov_oops_state;

typedef struct nov_oops_table {
    nov_oops       def[NOV_OOPS_MAX];
    nov_oops_state st[NOV_OOPS_MAX];
    nov_u8         loaded[NOV_OOPS_MAX];
    int            count;
} nov_oops_table;

int nov_oops_parse(nov_oops *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

void nov_oops_table_init(nov_oops_table *t);

/* Load every öops in the store (ids 128..128+255). Returns the count. */
int nov_oops_table_load(nov_oops_table *t, const nov_store *store);

/*
 * One game day: running disasters count down; idle records roll
 * rnd(100)+1 <= Freq, gated by ActivateOn against `bits`. `pick_spob`
 * (nullable) resolves Stellar -1 to a spöb id; with none such records
 * stay idle.
 *
 * PE: FUN_00424f90 [OopsDayTick] — close; the PE's +0x20d byte (it
 * blocks the re-roll and re-arms Duration < 0 records at two days) is
 * unread — no stock record needs it — and expired records here become
 * eligible again the next day, the PE's default path.
 */
void nov_oops_day(nov_oops_table *t,
                  const nov_bits *bits,
                  nov_i16 (*pick_spob)(void *user),
                  void *user);

/*
 * The disaster running at this stellar for this commodity, or NULL.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its öops scan.
 */
const nov_oops *nov_oops_active_at(const nov_oops_table *t,
                                   nov_i16 spob_id,
                                   int commodity);

/*
 * Price while a disaster runs: the commodity's BASE price plus the
 * delta, floored at five — the level spread does not apply.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match. Pass the ordinary
 * price through; it is returned unchanged when nothing is active or
 * the commodity is not traded here (price <= 0).
 */
int nov_oops_price_override(const nov_oops_table *t,
                            nov_i16 spob_id,
                            int commodity,
                            int price);

#ifdef __cplusplus
}
#endif

#endif /* NOV_OOPS_H */
