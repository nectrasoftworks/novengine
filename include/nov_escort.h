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
} nov_escort_slot;

typedef struct nov_escort_fleet {
    nov_escort_slot slots[NOV_ESCORT_MAX];
    int             count;
} nov_escort_fleet;

void nov_escort_init(nov_escort_fleet *f);

/* PE FUN_00468920 clean-room: 1 if count < NOV_ESCORT_MAX. */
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
