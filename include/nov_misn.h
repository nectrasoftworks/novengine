#ifndef NOV_MISN_H
#define NOV_MISN_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Where on a planet the mission is offered (Bible AvailLoc). */
enum {
    NOV_MISN_LOC_COMPUTER = 0,
    NOV_MISN_LOC_BAR = 1,
    NOV_MISN_LOC_SHIP = 2,
    NOV_MISN_LOC_SPACEPORT = 3,
    NOV_MISN_LOC_TRADE = 4,
    NOV_MISN_LOC_SHIPYARD = 5,
    NOV_MISN_LOC_OUTFIT = 6
};

/* Subset of mïsn fields for delivery-style missions. */
typedef struct nov_misn {
    nov_i16 id;
    char    name[256];
    nov_i16 avail_stel;
    nov_i16 avail_loc;
    nov_i16 avail_record;
    nov_i16 avail_rating;
    nov_i16 avail_random; /* 1–100; 100 = always */
    nov_i16 travel_stel;
    nov_i16 return_stel;
    nov_i16 cargo_type;
    nov_i16 cargo_qty;
    nov_i16 pickup_mode;
    nov_i16 dropoff_mode;
    nov_i32 pay_val; /* credits if > 0 */
    nov_i16 ship_count;
} nov_misn;

enum { NOV_MISN_OFFER_MAX = 32, NOV_MISN_ACTIVE_MAX = 8 };

typedef struct nov_misn_offer {
    nov_misn def;
    int      active_slot; /* -1 if not accepted */
} nov_misn_offer;

typedef struct nov_misn_active {
    int     used;
    nov_misn def;
    nov_i16 accept_spob;   /* where accepted */
    nov_i16 travel_spob;   /* resolved target, or -1 */
    nov_i16 return_spob;   /* resolved return, or -1 */
    int     visited_travel; /* 1 after landing on travel if needed */
} nov_misn_active;

typedef struct nov_misn_log {
    nov_misn_active active[NOV_MISN_ACTIVE_MAX];
    int             active_count;
} nov_misn_log;

void nov_misn_log_init(nov_misn_log *log);

int nov_misn_parse(nov_misn *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* desc ID for mission briefing: 4000 + (id - 128). */
nov_i16 nov_misn_desc_id(nov_i16 misn_id);

/*
 * Build offer list for a port. avail_loc is NOV_MISN_LOC_* filter.
 * seed changes availability roll (use system+day).
 */
int nov_misn_build_offers(nov_misn_offer *out,
                          int max_out,
                          const nov_store *store,
                          nov_i16 spob_id,
                          int avail_loc,
                          unsigned seed);

/* Accept into log; returns slot index or -1. Resolves random stellars simply. */
int nov_misn_accept(nov_misn_log *log,
                    const nov_misn *def,
                    nov_i16 accept_spob,
                    const nov_store *store,
                    nov_i16 current_syst_id);

/*
 * Call on successful port land. Completes matching missions, pays credits.
 * Returns credits earned this land (>=0).
 */
int nov_misn_on_land(nov_misn_log *log,
                     nov_i16 spob_id,
                     int *out_completed);

#ifdef __cplusplus
}
#endif

#endif /* NOV_MISN_H */
