#ifndef NOV_REZ_H
#define NOV_REZ_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct nov_rez_entry {
    nov_u32 index;       /* 1-based resource number */
    nov_u32 offset;      /* absolute file offset of payload */
    nov_u32 length;      /* payload size in bytes */
    char   *name;        /* heap copy, or NULL */
} nov_rez_entry;

typedef struct nov_rez {
    char          *path;
    nov_u8        *data;       /* full file image */
    size_t         size;
    nov_rez_entry *entries;
    size_t         entry_count;
    size_t         map_index;  /* index of resource.map entry, or (size_t)-1 */
} nov_rez;

/* Load entire .rez into memory and parse the old BRGR directory. */
int nov_rez_open(nov_rez *rez, const char *path);

/* Release heap owned by rez. Safe on zeroed struct. */
void nov_rez_close(nov_rez *rez);

/* Pointer + length for 1-based index. Returns NULL if missing. */
const nov_u8 *nov_rez_data(const nov_rez *rez, nov_u32 index, nov_u32 *out_len);

/* Find entry by exact C-string name (e.g. "resource.map"). */
const nov_rez_entry *nov_rez_find_name(const nov_rez *rez, const char *name);

#ifdef __cplusplus
}
#endif

#endif /* NOV_REZ_H */
