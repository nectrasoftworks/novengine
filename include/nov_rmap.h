#ifndef NOV_RMAP_H
#define NOV_RMAP_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One catalog entry from resource.map (266 bytes on disk). */
typedef struct nov_rmap_entry {
    nov_u32  rez_index;   /* 1-based BRGR resource index */
    nov_type type;        /* Mac fourcc */
    nov_i16  id;          /* classic Mac resource ID */
    char     name[256];   /* MacRoman, NUL-terminated after load */
} nov_rmap_entry;

typedef struct nov_rmap {
    nov_rmap_entry *entries;
    size_t          entry_count;
} nov_rmap;

/* Parse a resource.map blob. */
int nov_rmap_parse(nov_rmap *map, const nov_u8 *data, size_t size);

void nov_rmap_free(nov_rmap *map);

/*
 * Format a type fourcc for display.
 * Writes up to out_sz bytes (NUL-terminated). Uses UTF-8 for known
 * MacRoman diacritics used by Nova types; other high bytes as \xHH.
 *
 * PE: none — the PE never displays a type code.
 */
void nov_type_format(const nov_type *t, char *out, size_t out_sz);

/*
 * Parse user type string into fourcc.
 * Accepts exact 4 MacRoman bytes, or ASCII aliases: ship, misn, shan, ...
 * Returns NOV_OK or NOV_ERR_ARG.
 *
 * PE: none — the PE has the fourcc as a literal at every site.
 */
int nov_type_parse(const char *text, nov_type *out);

/* Case-sensitive fourcc compare. */
int nov_type_eq(const nov_type *a, const nov_type *b);

#ifdef __cplusplus
}
#endif

#endif /* NOV_RMAP_H */
