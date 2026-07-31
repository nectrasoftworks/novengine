#ifndef NOV_STORE_H
#define NOV_STORE_H

#include "nov_rmap.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct nov_res_ref {
    nov_type type;
    nov_i16  id;
    char     name[256];
    nov_u32  source;      /* which loaded .rez file (0-based) */
    nov_u32  rez_index;   /* index inside that file */
    nov_u32  length;
} nov_res_ref;

typedef struct nov_store {
    /* Owned archive images */
    struct nov_store_file {
        char   *path;
        nov_u8 *data;
        size_t  size;
        /* Per-index offset/length tables (1-based; slot 0 unused) */
        nov_u32 *offsets;
        nov_u32 *lengths;
        size_t   max_index;
    } *files;
    size_t file_count;

    nov_res_ref *refs;
    size_t       ref_count;
    size_t       ref_cap;
} nov_store;

void nov_store_init(nov_store *store);
void nov_store_free(nov_store *store);

/*
 * Load one .rez and merge its catalog into the store.
 * Later loads override earlier (type,id) pairs (plug-in semantics).
 */
int nov_store_add_rez(nov_store *store, const char *path);

/*
 * Load a game root directory:
 *   <root>/Nova.rez (optional)
 *   <root>/Nova Files/  (all .rez files)
 *   <root>/Nova Plug-ins/ or Plug-ins/
 * Alphabetical within each folder. Plug-ins last so they win.
 */
int nov_store_load_game_dir(nov_store *store, const char *root);

/* Lookup. Returns NULL if absent. */
const nov_res_ref *nov_store_find(const nov_store *store,
                                  const nov_type *type,
                                  nov_i16 id);

/* Borrow payload pointer (valid until store freed). */
const nov_u8 *nov_store_data(const nov_store *store,
                             const nov_res_ref *ref,
                             nov_u32 *out_len);

/* Count refs of a given type (pass NULL type for all). */
size_t nov_store_count_type(const nov_store *store, const nov_type *type);


/*
 * ëbug — the engine's own debug-flag array (resource 128, 64 bytes = 32
 * i16 flags). PE 004cd0ca fetches it, indexes it by the caller's flag
 * number and returns whether that entry is non-zero. CE ships it all
 * zeroed, so every debug flag is off in the shipping game; a developer
 * build would flip one to enable a diagnostic path.
 *
 * Returns 0 when the resource is absent or the index is out of range.
 */
int nov_debug_flag(const nov_store *store, int index);

#ifdef __cplusplus
}
#endif

#endif /* NOV_STORE_H */
