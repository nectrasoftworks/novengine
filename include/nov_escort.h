#ifndef NOV_ESCORT_H
#define NOV_ESCORT_H

#include "nov_ship.h"
#include "nov_store.h"
#include "nov_traffic.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* PE FUN_00468920: max concurrent escorts before hire denied. */
enum { NOV_ESCORT_MAX = 6 };

typedef struct nov_escort_slot {
    int     used;
    nov_i16 ship_id;
    char    name[64];
    int     hire_cost;
    /*
     * Standing orders the escort dialog sets, settled on the next
     * landing at a shipyard. PE ship+0xbe and +0xbf.
     */
    int     sell_off;
    int     upgrade;
} nov_escort_slot;

typedef struct nov_escort_fleet {
    nov_escort_slot slots[NOV_ESCORT_MAX];
    int             count;
} nov_escort_fleet;

void nov_escort_init(nov_escort_fleet *f);

/*
 * Room for one more? PE FUN_00468920 counts live ships parented to the
 * player and not linked to a mission; we count roster entries. Six either
 * way, but the two disagree when mission escorts are out.
 */
int nov_escort_can_hire(const nov_escort_fleet *f);

/*
 * Hire hull id at cost. Returns slot index or -1.
 * cost <= 0 → use ship list cost/4 when store provided, else 10000.
 *
 * PE: FUN_00492f30 [ShipyardDialog] — close, the cost/4 default is ours.
 */
int nov_escort_hire(nov_escort_fleet *f,
                    const nov_store *store,
                    nov_i16 ship_id,
                    int cost,
                    int *credits);

int nov_escort_dismiss(nov_escort_fleet *f, int slot);

/* n-th used slot index (0-based among used), or -1. */
int nov_escort_nth_used(const nov_escort_fleet *f, int n);

/* PE DLOG 1012 dismiss: remove n-th used escort (list selection). */
int nov_escort_dismiss_nth(nov_escort_fleet *f, int n);

/*
 * Landing at a stellar with a shipyard settles two standing orders the
 * escort dialog can set per ship: sell it off, or upgrade it. The PE
 * sweeps both on landing (FUN_004229d0), gated on the stellar carrying
 * spöb Flags 0x0008.
 *
 * Selling credits the hull's full cost — not a trade-in fraction — and
 * frees the slot. Upgrading charges the same figure. Both report through
 * STR# 2002 298/299 ("escort was" / "escorts were") with 300 "sold for a
 * profit of" or 301 "upgraded at a cost of", which is why the count
 * matters and not just the total.
 *
 * `io_credits` takes the net; `out_sold` and `out_upgraded` receive the
 * counts. Returns how many slots changed.
 *
 * PE: FUN_004229d0 — subset, the two sweeps and their arithmetic; the
 * message assembly stays with the caller.
 */
int nov_escort_settle_orders(nov_escort_fleet *f,
                             const nov_store *store,
                             int shipyard_here,
                             int *io_credits,
                             int *out_sold,
                             int *out_upgraded);

/*
 * The fleet's contribution to the trade hold: every hired hull whose
 * class AiType is below 3 — the freighters — adds its class Cargo (PE
 * FUN_00469760's sweep; warships carry nothing for you).
 */
int nov_escort_cargo_capacity(const nov_escort_fleet *f,
                              const nov_store *store);

/* Spawn fleet as friendly NPCs near (px,py). Returns spawned count. */
int nov_escort_spawn_in_space(nov_escort_fleet *f,
                              nov_traffic *t,
                              const nov_store *store,
                              float px,
                              float py);

#ifdef __cplusplus
}
#endif

#endif /* NOV_ESCORT_H */
