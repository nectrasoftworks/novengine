#ifndef NOV_DESC_H
#define NOV_DESC_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { NOV_DESC_MAX = 2048 };

typedef struct nov_desc {
    nov_i16 id;
    char    text[NOV_DESC_MAX];
} nov_desc;

/* Load dësc resource; returns NOV_OK or error. text is always NUL-terminated. */
int nov_desc_load(nov_desc *out, const nov_store *store, nov_i16 id);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DESC_H */
