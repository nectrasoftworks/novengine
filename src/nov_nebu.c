#include "nov_nebu.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/* PE: none — the PE's nëbu table is a fixed 32-slot global. */
void nov_nebu_set_init(nov_nebu_set *set)
{
    if (set == NULL) {
        return;
    }
    memset(set, 0, sizeof(*set));
}

/* PE: none — frees the decoded art; the PE holds PicHandles for life. */
void nov_nebu_set_free(nov_nebu_set *set)
{
    int i;
    if (set == NULL) {
        return;
    }
    for (i = 0; i < set->count; i++) {
        nov_image_free(&set->items[i].image);
    }
    memset(set, 0, sizeof(*set));
}

/*
 * Load nëbu 128..159 and one PICT each.
 *
 * TODO(RE): find the PE function that fills the nëbu table DAT_005914a0
 * (32 slots, stride 0x208). The field layout used here — XPos, YPos,
 * XSize, YSize at +0/+2/+4/+6 and PICT 9500 + 7n + i — is verified from
 * the consumer, MapDraw FUN_004a51f0 (docs/re/map.md §3.1). The PE also
 * keeps two enable bytes at +0x08/+0x09 and picks the size variant by
 * required width at draw time, where we pick one at load time.
 */
int nov_nebu_set_load(nov_nebu_set *set, const nov_store *store)
{
    nov_type t_nebu;
    nov_type t_pict;
    size_t i;

    if (set == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    nov_nebu_set_free(set);
    (void)nov_type_parse("nebu", &t_nebu);
    (void)nov_type_parse("pict", &t_pict);

    /* Scan store for all nebu refs by trying IDs 128..159 */
    for (i = 128; i < 160 && set->count < NOV_MAX_NEBULAE; i++) {
        const nov_res_ref *ref = nov_store_find(store, &t_nebu, (nov_i16)i);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_nebu *n;
        nov_i16 pict_id;
        const nov_res_ref *pref;
        int s;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL || len < 8u) {
            continue;
        }
        n = &set->items[set->count];
        memset(n, 0, sizeof(*n));
        n->id = (nov_i16)i;
        snprintf(n->name, sizeof(n->name), "%s", ref->name);
        n->x = nov_read_be16s(blob + 0);
        n->y = nov_read_be16s(blob + 2);
        n->w = nov_read_be16s(blob + 4);
        n->h = nov_read_be16s(blob + 6);

        /*
         * Bible: first nebula PICTs 9500–9506, second 9507–9513, …
         * Prefer 100% scale slot (index 2 of 7). Fall back to 50% then 25%.
         */
        for (s = 2; s >= 0; s--) {
            pict_id = (nov_i16)(9500 + ((int)i - 128) * 7 + s);
            pref = nov_store_find(store, &t_pict, pict_id);
            if (pref == NULL) {
                continue;
            }
            blob = nov_store_data(store, pref, &len);
            if (blob == NULL) {
                continue;
            }
            if (nov_pict_decode(&n->image, blob, (size_t)len) == NOV_OK) {
                n->has_image = 1;
                break;
            }
        }

        printf("  nebula %d \"%s\" map(%d,%d)+(%d,%d) art=%s\n", (int)n->id,
               n->name, (int)n->x, (int)n->y, (int)n->w, (int)n->h,
               n->has_image ? "yes" : "no");
        set->count++;
    }
    printf("Loaded %d nebulae\n", set->count);
    return set->count > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * Which nebula's map rect contains a galaxy point.
 *
 * PE: none — the PE never asks. nëbu is star-map decoration with no
 * effect on play (Bible, "The nëbu resource"); this query exists only for
 * our in-flight backdrop.
 */
const nov_nebu *nov_nebu_at(const nov_nebu_set *set, nov_i16 sx, nov_i16 sy)
{
    int i;
    if (set == NULL) {
        return NULL;
    }
    for (i = 0; i < set->count; i++) {
        const nov_nebu *n = &set->items[i];
        if (sx >= n->x && sy >= n->y && sx < (nov_i16)(n->x + n->w) &&
            sy < (nov_i16)(n->y + n->h)) {
            return n;
        }
    }
    return NULL;
}
