#ifndef NOV_GALAXY_H
#define NOV_GALAXY_H

#include "nov_spob.h"
#include "nov_store.h"
#include "nov_syst.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NOV_GALAXY_MAX = 512,
    NOV_GALAXY_NAME = 48
};

typedef struct nov_galaxy_sys {
    nov_i16 id;
    nov_i16 gx;
    nov_i16 gy;
    char    name[NOV_GALAXY_NAME];
    nov_i16 links[NOV_SYST_MAX_HYPER];
    int     link_count;
    int     visited; /* 1 once player has been there */
    /*
     * Does the system hold a stellar the player could land on? PE's map
     * colour rule (FUN_00466260) paints a system light grey when it has
     * none. Computed once at load; a landable stellar is one with CanLand
     * set and the uninhabited flag clear.
     */
    int     landable;
    nov_i16 govt;
    /*
     * Strictest MinStatus over the system's landable stellars — the record
     * you need to be allowed down anywhere here. Bible: -32767 is
     * "ignored", so a system with any always-open stellar keeps that.
     */
    nov_i16 min_status;
} nov_galaxy_sys;

typedef struct nov_galaxy {
    /*
     * spöb id -> containing system id, built during load. The map needs it
     * to mark the systems holding an active mission's stellars.
     *
     * INDEXED BY `spöb id - 128`, not by the id. Stellar ids start at 128
     * and CE's run to 1420, so the rebase is what lets 0x800 entries cover
     * the whole range — and reading it raw silently returns the system of
     * whichever stellar sits 128 ids further on. Use map_spob_syst(), or
     * the same subtraction, and never the bare id.
     */
    nov_i16 spob_syst[0x800];
    nov_galaxy_sys sys[NOV_GALAXY_MAX];
    int            count;
    int            selected; /* index into sys[], or -1 */
    int            min_x;
    int            max_x;
    int            min_y;
    int            max_y;
} nov_galaxy;

void nov_galaxy_init(nov_galaxy *g);

/*
 * The PE's exploration level for a system (sÿst runtime +0x90): 0 you
 * have never heard of it, 1 you have seen it named from a neighbour,
 * 2 you have been there. The map draws a name at 1 and unlocks goods
 * and services at 2 (docs/re/map.md §10.2).
 *
 * PE: sÿst +0x90 — match, derived here from the visited flags and the
 * hyperlink graph rather than stored.
 */
int nov_galaxy_known_level(const nov_galaxy *g, nov_i16 syst_id);
void nov_galaxy_free(nov_galaxy *g);

/* Scan store for all sÿst resources; name-dedupe keeps lowest id. */
int nov_galaxy_load(nov_galaxy *g, const nov_store *store);

/*
 * Bible oütf ModType 16 "map": "1 and up — how many jumps away from the
 * current system to reveal". Marks every system within `jumps` hyperlink
 * hops of `from_id` as visited, and returns how many were newly revealed.
 *
 * PE: Bible oütf ModType 16 "map" — match.
 */
int nov_galaxy_reveal(nov_galaxy *g, nov_i16 from_id, int jumps);

/* Mark system visited by id (no-op if unknown). */
void nov_galaxy_visit(nov_galaxy *g, nov_i16 syst_id);

/* Index of system id, or -1. */
int nov_galaxy_find(const nov_galaxy *g, nov_i16 syst_id);

/*
 * Resolve any system id to the canonical id of its duplicate group — the
 * entry our loader kept for that galaxy position — or -1 when the id
 * names nothing. A NULL galaxy returns the id unchanged, so a caller
 * without one degrades to raw comparison.
 *
 * PE: FUN_0046b920 [SystResolve] — close; see nov_galaxy.c.
 */
int nov_galaxy_resolve(const nov_galaxy *g,
                       const struct nov_store *store,
                       nov_i16 syst_id);

/* 1 if dest is a hyperlink of from (by id). */
int nov_galaxy_linked(const nov_galaxy *g, nov_i16 from_id, nov_i16 dest_id);

/*
 * Where a wormhole leads. Two regimes, chosen by whether the wormhole
 * has its own HyperLink entries:
 *
 *   - with links: a random one of them, and the destination is that
 *     stellar's system. CE uses this to build one-way and restricted
 *     wormhole webs.
 *   - without: a random OTHER wormhole anywhere in the galaxy — any
 *     spöb with Flags2 0x2000 that is not this one and not in the
 *     current system. The classic "you could end up anywhere".
 *
 * Both picks are rejection-sampled in the PE (roll, test, reroll); with
 * `rnd` supplied the same shape runs here. Returns the destination
 * system id, or -1 when the wormhole connects to nothing — the PE shows
 * its "not connected" dialog on that.
 *
 * PE: FUN_00456ca0 — match; the classifier FUN_0046ebb0 is the link
 * count.
 */
nov_i16 nov_galaxy_wormhole_dest(const nov_galaxy *g,
                                 const nov_store *store,
                                 const nov_spob *gate,
                                 nov_i16 cur_syst,
                                 int (*rnd)(int));

/* Select next/prev system: if only_linked, cycle among from_id's links. */
void nov_galaxy_select_delta(nov_galaxy *g,
                             nov_i16 from_id,
                             int delta,
                             int only_linked);

#ifdef __cplusplus
}
#endif

#endif /* NOV_GALAXY_H */
