#ifndef NOV_NEBU_H
#define NOV_NEBU_H

#include "nov_pict.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { NOV_MAX_NEBULAE = 32 };

typedef struct nov_nebu {
    nov_i16   id;
    char      name[256];
    nov_i16   x; /* galaxy map coords */
    nov_i16   y;
    nov_i16   w;
    nov_i16   h;
    nov_image image; /* best (largest) PICT, may be empty */
    int       has_image;
} nov_nebu;

typedef struct nov_nebu_set {
    nov_nebu items[NOV_MAX_NEBULAE];
    int      count;
} nov_nebu_set;

void nov_nebu_set_init(nov_nebu_set *set);
void nov_nebu_set_free(nov_nebu_set *set);

/*
 * Load all nëbu + PICT 9500+(id-128)*7+2 (100% scale).
 *
 * TODO(RE): the PE's nëbu loader (fills DAT_005914a0) is not located; the
 * field layout is verified from MapDraw FUN_004a51f0.
 */
int nov_nebu_set_load(nov_nebu_set *set, const nov_store *store);

/* Which nebula contains galaxy point (sx,sy), or NULL. PE: none. */
const nov_nebu *nov_nebu_at(const nov_nebu_set *set, nov_i16 sx, nov_i16 sy);

#ifdef __cplusplus
}
#endif

#endif /* NOV_NEBU_H */
