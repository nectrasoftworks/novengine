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
    char     name[256]; /* already trimmed of its ;comment at load */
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
 *
 * PE: FUN_004ce4d0 [LoadResourceMap] — close.
 */
int nov_store_add_rez(nov_store *store, const char *path);

/*
 * Load a game root directory:
 *   <root>/Nova.rez (optional)
 *   <root>/Nova Files/  (all .rez files)
 *   <root>/Nova Plug-ins/ or Plug-ins/
 * Alphabetical within each folder. Plug-ins last so they win.
 *
 * PE: FUN_004bd160 — close; the PE does not sort, and loads Nova.rez
 * from WinMain instead.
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
 * Strip a resource name's trailing designer comment in place — the
 * `;Special Klavs 03b` half of `Recover Stolen Art;Special Klavs 03b`.
 * The loader already does this to every name it stores; this is exposed
 * for anything that builds a name some other way.
 *
 * PE: FUN_004cd230 — match.
 */
void nov_store_trim_name(char *name);

#ifdef __cplusplus
}
#endif

#endif /* NOV_STORE_H */
