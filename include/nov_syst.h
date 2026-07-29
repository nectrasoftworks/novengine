#ifndef NOV_SYST_H
#define NOV_SYST_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { NOV_SYST_MAX_STELLARS = 16, NOV_SYST_MAX_HYPER = 16 };

typedef struct nov_syst {
    nov_i16 id;
    char    name[256];
    nov_i16 galaxy_x; /* map position */
    nov_i16 galaxy_y;
    nov_i16 hyperlinks[NOV_SYST_MAX_HYPER]; /* system IDs or -1 */
    nov_i16 stellars[NOV_SYST_MAX_STELLARS];  /* spöb IDs or -1 */
    nov_i16 num_ships;
    nov_i16 government;
} nov_syst;

int nov_syst_parse(nov_syst *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Count valid (id > 0) stellar slots. */
int nov_syst_stellar_count(const nov_syst *s);

/* Count hyperlink slots with id > 0 (may include name-duplicates). */
int nov_syst_hyper_count(const nov_syst *s);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SYST_H */
