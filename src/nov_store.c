#include "nov_store.h"

#include "nov_endian.h"
#include "nov_path.h"
#include "nov_rez.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Strip a resource name's trailing designer comment.
 *
 * Nova's authors write `Recover Stolen Art;Special Klavs 03b` and the
 * game shows `Recover Stolen Art`: everything from the last semicolon
 * on is a note to themselves. 700 of CE's 8477 named resources carry
 * one — 578 of the 791 missions, 26 of the 31 ranks, 55 ships, 18
 * outfits — so this is not a curiosity, it is most of the text the
 * player reads.
 *
 * The PE walks the Pascal string backwards: the first `;` it meets ends
 * the name, and it then keeps shortening across trailing spaces and any
 * further semicolons until it finds a real character.
 *
 * PE: FUN_004cd230 — match, called from the resource loader
 * (FUN_004bd3c0, ten sites) and the mission loader (0043c1fc), so every
 * name in the game arrives already trimmed.
 */
void nov_store_trim_name(char *name)
{
    size_t len;
    int found = 0;

    if (name == NULL) {
        return;
    }
    len = strlen(name);
    while (len > 0) {
        char c = name[len - 1];

        if (!found) {
            if (c != ';') {
                break;
            }
            found = 1;
            len--;
        } else if (c == ' ' || c == ';') {
            len--;
        } else {
            break;
        }
    }
    if (found) {
        name[len] = '\0';
        return;
    }
    /*
     * No trailing semicolon, so look for one inside: the comment runs
     * from the last `;` to the end.
     */
    {
        char *semi = strrchr(name, ';');

        if (semi == NULL) {
            return;
        }
        while (semi > name && (semi[-1] == ' ' || semi[-1] == ';')) {
            semi--;
        }
        *semi = '\0';
    }
}

/*
 * PE: none — the PE's equivalent is the lazily created archive list
 * DAT_00864f38 (FUN_004ff850, first call into LoadResourceMap); this
 * engine hands the store around explicitly instead of using a global.
 */
void nov_store_init(nov_store *store)
{
    if (store == NULL) {
        return;
    }
    memset(store, 0, sizeof(*store));
}

/*
 * PE: none — the PE never unloads its archives; the process exit is the
 * teardown. This exists so the tools and tests can run a load twice.
 */
void nov_store_free(nov_store *store)
{
    size_t i;

    if (store == NULL) {
        return;
    }
    if (store->files != NULL) {
        for (i = 0; i < store->file_count; i++) {
            free(store->files[i].path);
            free(store->files[i].data);
            free(store->files[i].offsets);
            free(store->files[i].lengths);
        }
        free(store->files);
    }
    free(store->refs);
    memset(store, 0, sizeof(*store));
}

/*
 * PE: none — growth policy for the flat ref array. The PE sizes its
 * per-type tables exactly once from the catalog's own counts
 * (LoadResourceMap FUN_004ce4d0) and never grows them.
 */
static int store_ensure_ref_cap(nov_store *store, size_t need)
{
    nov_res_ref *nr;
    size_t nc;

    if (need <= store->ref_cap) {
        return NOV_OK;
    }
    nc = store->ref_cap ? store->ref_cap * 2u : 256u;
    while (nc < need) {
        nc *= 2u;
    }
    nr = (nov_res_ref *)realloc(store->refs, nc * sizeof(*nr));
    if (nr == NULL) {
        return NOV_ERR_NOMEM;
    }
    store->refs = nr;
    store->ref_cap = nc;
    return NOV_OK;
}

/*
 * Returns 1 and writes *out_index if found.
 *
 * PE: FUN_004cdfa0 — close, same (type, id) lookup. The PE walks the
 * loaded-archive list (DAT_00864f38) through a per-type table per
 * archive and returns the first hit; this scans one flat array, which is
 * why nov_store_add_rez overwrites an existing pair in place rather than
 * appending.
 */
static int store_find_index(const nov_store *store,
                            const nov_type *type,
                            nov_i16 id,
                            size_t *out_index)
{
    size_t i;
    for (i = 0; i < store->ref_count; i++) {
        if (store->refs[i].id == id && nov_type_eq(&store->refs[i].type, type)) {
            if (out_index != NULL) {
                *out_index = i;
            }
            return 1;
        }
    }
    return 0;
}

/*
 * Open one .rez, parse its resource.map, and merge the catalog into the
 * store. A later archive redefining a (type, id) pair overwrites the
 * earlier ref, which is what gives plug-ins their precedence.
 *
 * PE: FUN_004ce4d0 [LoadResourceMap] — close, same sequence: open the
 * BRGR container, find the entry named "resource.map", parse it
 * big-endian, and register the archive. The PE keeps the catalog as
 * per-type tables hanging off the archive and resolves precedence by
 * walking the archive list at lookup time; this flattens it at load
 * time. The entry-density guard here has no PE counterpart — the PE
 * trusts its own data files.
 */
int nov_store_add_rez(nov_store *store, const char *path)
{
    nov_rez rez;
    int rc;
    const nov_rez_entry *map_ent;
    const nov_u8 *map_data;
    nov_u32 map_len = 0;
    nov_rmap rmap;
    size_t file_i;
    size_t i;
    size_t max_index = 0;
    struct nov_store_file *sf;
    void *tmp;

    if (store == NULL || path == NULL) {
        return NOV_ERR_ARG;
    }

    rc = nov_rez_open(&rez, path);
    if (rc != NOV_OK) {
        return rc;
    }

    map_ent = nov_rez_find_name(&rez, "resource.map");
    if (map_ent == NULL) {
        /* Some tiny files may lack a map; still keep raw blobs usable later. */
        nov_rez_close(&rez);
        return NOV_ERR_FORMAT;
    }
    map_data = rez.data + map_ent->offset;
    map_len = map_ent->length;

    memset(&rmap, 0, sizeof(rmap));
    rc = nov_rmap_parse(&rmap, map_data, (size_t)map_len);
    if (rc != NOV_OK) {
        nov_rez_close(&rez);
        return rc;
    }

    for (i = 0; i < rez.entry_count; i++) {
        if (rez.entries[i].index > max_index) {
            max_index = rez.entries[i].index;
        }
    }

    /*
     * offsets/lengths below are direct-mapped by index, so max_index sets
     * the allocation — and index is base_id + i with base_id an unchecked
     * 32-bit field from the group header. A 49-byte archive naming one
     * entry at base_id 0xFFFFFFF0 asks for two 16GiB tables.
     *
     * Shipped archives are exactly dense (max_index == entry_count), so
     * requiring the table to stay within a small multiple of the entries
     * it actually holds leaves ample room for sparse numbering while
     * keeping the allocation tied to the size of the file.
     */
    if (rez.entry_count == 0u || max_index >= rez.entry_count * 8u + 1024u) {
        nov_rmap_free(&rmap);
        nov_rez_close(&rez);
        return NOV_ERR_FORMAT;
    }

    tmp = realloc(store->files, (store->file_count + 1u) * sizeof(*store->files));
    if (tmp == NULL) {
        nov_rmap_free(&rmap);
        nov_rez_close(&rez);
        return NOV_ERR_NOMEM;
    }
    store->files = (struct nov_store_file *)tmp;
    file_i = store->file_count;
    sf = &store->files[file_i];
    memset(sf, 0, sizeof(*sf));

    sf->path = (char *)malloc(strlen(path) + 1u);
    if (sf->path == NULL) {
        nov_rmap_free(&rmap);
        nov_rez_close(&rez);
        return NOV_ERR_NOMEM;
    }
    memcpy(sf->path, path, strlen(path) + 1u);

    /* Steal file image from rez */
    sf->data = rez.data;
    sf->size = rez.size;
    rez.data = NULL;

    sf->max_index = max_index;
    sf->offsets = (nov_u32 *)calloc(max_index + 1u, sizeof(nov_u32));
    sf->lengths = (nov_u32 *)calloc(max_index + 1u, sizeof(nov_u32));
    if (sf->offsets == NULL || sf->lengths == NULL) {
        free(sf->offsets);
        free(sf->lengths);
        free(sf->path);
        free(sf->data);
        nov_rmap_free(&rmap);
        nov_rez_close(&rez);
        return NOV_ERR_NOMEM;
    }
    for (i = 0; i < rez.entry_count; i++) {
        nov_u32 idx = rez.entries[i].index;
        sf->offsets[idx] = rez.entries[i].offset;
        sf->lengths[idx] = rez.entries[i].length;
    }

    store->file_count++;

    for (i = 0; i < rmap.entry_count; i++) {
        const nov_rmap_entry *e = &rmap.entries[i];
        size_t existing_i = 0;
        nov_res_ref *ref;
        nov_u32 len = 0;

        if (e->rez_index == 0u || (size_t)e->rez_index > max_index) {
            continue;
        }
        len = sf->lengths[e->rez_index];
        if (len == 0u && sf->offsets[e->rez_index] == 0u) {
            continue;
        }

        if (store_find_index(store, &e->type, e->id, &existing_i)) {
            ref = &store->refs[existing_i];
        } else {
            if (store_ensure_ref_cap(store, store->ref_count + 1u) != NOV_OK) {
                nov_rmap_free(&rmap);
                nov_rez_close(&rez);
                return NOV_ERR_NOMEM;
            }
            ref = &store->refs[store->ref_count++];
            memset(ref, 0, sizeof(*ref));
        }

        ref->type = e->type;
        ref->id = e->id;
        memcpy(ref->name, e->name, 256);
        ref->name[255] = '\0';
        nov_store_trim_name(ref->name);
        ref->source = (nov_u32)file_i;
        ref->rez_index = e->rez_index;
        ref->length = len;
    }

    nov_rmap_free(&rmap);
    nov_rez_close(&rez); /* frees entries/path; data already stolen */
    return NOV_OK;
}

/*
 * PE: FUN_0046f500 — match, the PE's directory walk also reports a bad
 * archive (" - failed or has no resource fork") and keeps going rather
 * than aborting the load.
 */
static int add_rez_cb(const char *path, void *user)
{
    nov_store *store = (nov_store *)user;
    int rc = nov_store_add_rez(store, path);
    if (rc != NOV_OK) {
        fprintf(stderr, "nov: warning: failed to load %s (%d)\n", path, rc);
        /* Continue loading other files. */
        return NOV_OK;
    }
    return NOV_OK;
}

/*
 * Load a whole game folder: Nova.rez, then "Nova Files", then the
 * plug-in folder — plug-ins last so they win.
 *
 * PE: FUN_004bd160 — close, the same folders in the same order (the PE
 * loads Nova.rez earlier, from WinMain FUN_004d2a80, and quits with an
 * alert when "Nova Files" is missing). This also accepts being pointed
 * at a bare folder of .rez files, and treats a missing plug-in folder as
 * nothing to do.
 */
int nov_store_load_game_dir(nov_store *store, const char *root)
{
    char sub[1024];
    int any = 0;

    if (store == NULL || root == NULL) {
        return NOV_ERR_ARG;
    }

    /* Optional root Nova.rez */
    if (nov_path_join(sub, sizeof(sub), root, "Nova.rez") == NOV_OK) {
        FILE *fp = fopen(sub, "rb");
        if (fp != NULL) {
            fclose(fp);
            if (nov_store_add_rez(store, sub) == NOV_OK) {
                any = 1;
            }
        }
    }

    if (nov_path_join(sub, sizeof(sub), root, "Nova Files") == NOV_OK &&
        nov_path_is_dir(sub)) {
        if (nov_path_foreach_suffix(sub, ".rez", add_rez_cb, store) == NOV_OK) {
            any = 1;
        }
    }

    if (nov_path_join(sub, sizeof(sub), root, "Nova Plug-ins") == NOV_OK &&
        nov_path_is_dir(sub)) {
        (void)nov_path_foreach_suffix(sub, ".rez", add_rez_cb, store);
    } else if (nov_path_join(sub, sizeof(sub), root, "Plug-ins") == NOV_OK &&
               nov_path_is_dir(sub)) {
        (void)nov_path_foreach_suffix(sub, ".rez", add_rez_cb, store);
    }

    /* Also accept being pointed directly at a folder of .rez files */
    if (!any && nov_path_is_dir(root)) {
        if (nov_path_foreach_suffix(root, ".rez", add_rez_cb, store) == NOV_OK) {
            any = 1;
        }
    }

    if (!any || store->ref_count == 0) {
        return NOV_ERR_NOTFOUND;
    }
    return NOV_OK;
}

/*
 * PE: FUN_004cdfa0 — match (see store_find_index); the PE returns the
 * catalog entry itself, as this does.
 */
const nov_res_ref *nov_store_find(const nov_store *store,
                                  const nov_type *type,
                                  nov_i16 id)
{
    size_t i;
    if (store == NULL || type == NULL) {
        return NULL;
    }
    if (!store_find_index(store, type, id, &i)) {
        return NULL;
    }
    return &store->refs[i];
}

/*
 * Borrow the payload bytes behind a ref. Valid until the store is freed.
 *
 * PE: FUN_00501740 — close, the PE reads the payload off disk on first
 * use and caches it behind a lock count (FUN_004ce250 is the
 * find-then-fetch pair this and nov_store_find make up); the whole
 * archive is already resident here, so this is a pointer into it.
 */
const nov_u8 *nov_store_data(const nov_store *store,
                             const nov_res_ref *ref,
                             nov_u32 *out_len)
{
    const struct nov_store_file *sf;

    if (store == NULL || ref == NULL) {
        return NULL;
    }
    if ((size_t)ref->source >= store->file_count) {
        return NULL;
    }
    sf = &store->files[ref->source];
    if (ref->rez_index == 0u || (size_t)ref->rez_index > sf->max_index) {
        return NULL;
    }
    if (out_len != NULL) {
        *out_len = sf->lengths[ref->rez_index];
    }
    return sf->data + sf->offsets[ref->rez_index];
}

/*
 * PE: none — census helper for the tools and tests. The PE keeps the
 * per-type counts in its tables and never has to count.
 */
size_t nov_store_count_type(const nov_store *store, const nov_type *type)
{
    size_t i;
    size_t n = 0;

    if (store == NULL) {
        return 0;
    }
    if (type == NULL) {
        return store->ref_count;
    }
    for (i = 0; i < store->ref_count; i++) {
        if (nov_type_eq(&store->refs[i].type, type)) {
            n++;
        }
    }
    return n;
}

