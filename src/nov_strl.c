#include "nov_strl.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <string.h>

/*
 * Read a whole STR# list: a big-endian count, then that many Pascal
 * strings back to back.
 *
 * PE: FUN_004b8ca0 — close, the same walk over the same layout, but the
 * PE fetches one index per call and never holds the list; this caches
 * NOV_STRL_MAX entries at once for callers that want the lot.
 */
int nov_strl_load(nov_strl *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *data;
    nov_u32 len = 0;
    size_t off;
    int count;
    int i;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    memcpy(t.bytes, "STR#", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    data = nov_store_data(store, ref, &len);
    if (data == NULL || len < 2u) {
        return NOV_ERR_NOTFOUND;
    }
    count = (int)nov_read_be16(data);
    if (count < 0) {
        return NOV_ERR_FORMAT;
    }
    if (count > NOV_STRL_MAX) {
        count = NOV_STRL_MAX;
    }
    off = 2;
    for (i = 0; i < count && off < (size_t)len; i++) {
        unsigned n = data[off++];
        size_t j;
        size_t copy = n;
        if (off + n > (size_t)len) {
            break;
        }
        if (copy >= NOV_STRL_LINE) {
            copy = NOV_STRL_LINE - 1u;
        }
        for (j = 0; j < copy; j++) {
            unsigned char c = data[off + j];
            out->lines[i][j] = (c >= 32 && c < 127) ? (char)c : ' ';
        }
        out->lines[i][copy] = '\0';
        off += n;
        out->count++;
    }
    return NOV_OK;
}

/*
 * PE: none — accessor for the cached list above, which the PE has no
 * equivalent of.
 */
const char *nov_strl_get(const nov_strl *list, int one_based)
{
    if (list == NULL || one_based < 1 || one_based > list->count) {
        return "";
    }
    return list->lines[one_based - 1];
}

/*
 * Fetch one 1-based entry, walking the list rather than caching it, so
 * indices past NOV_STRL_MAX still resolve (STR# 2002's main-screen
 * labels sit at 251+).
 *
 * PE: FUN_004b8ca0 — close, the PE does exactly this walk over the same
 * layout; it first tries an external ini-style strings file keyed by
 * list and index (FUN_004bd000), which this engine has no equivalent of.
 */
int nov_strl_get_one(const nov_store *store,
                     nov_i16 id,
                     int one_based,
                     char *out,
                     size_t out_sz)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *data;
    nov_u32 len = 0;
    size_t off;
    int count;
    int i;

    if (out == NULL || out_sz == 0) {
        return NOV_ERR_ARG;
    }
    out[0] = '\0';
    if (store == NULL || one_based < 1) {
        return NOV_ERR_ARG;
    }
    memcpy(t.bytes, "STR#", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    data = nov_store_data(store, ref, &len);
    if (data == NULL || len < 2u) {
        return NOV_ERR_NOTFOUND;
    }
    count = (int)nov_read_be16(data);
    if (one_based > count) {
        return NOV_ERR_NOTFOUND;
    }
    off = 2;
    for (i = 1; i <= count && off < (size_t)len; i++) {
        unsigned n = data[off++];
        if (off + n > (size_t)len) {
            break;
        }
        if (i == one_based) {
            size_t j;
            size_t copy = n;
            if (copy >= out_sz) {
                copy = out_sz - 1u;
            }
            for (j = 0; j < copy; j++) {
                unsigned char c = data[off + j];
                out[j] = (c >= 32 && c < 127) ? (char)c : ' ';
            }
            out[copy] = '\0';
            return NOV_OK;
        }
        off += n;
    }
    return NOV_ERR_NOTFOUND;
}

/*
 * PE: FUN_004cd230 — match.
 *
 * The PE walks a Pascal string backwards and rewrites its length byte;
 * we walk a C string backwards and place a NUL. Same traversal, same
 * stopping rule: once a ';' has been seen, keep retreating over spaces
 * and further semicolons, and stop at the first character that is
 * neither.
 */
void nov_strl_strip_comment(char *s)
{
    size_t n;
    size_t i;
    int seen_semi = 0;
    size_t cut;

    if (s == NULL) {
        return;
    }
    n = strlen(s);
    if (n == 0) {
        return;
    }
    cut = n;
    for (i = n; i > 0; i--) {
        char c = s[i - 1];

        if (seen_semi) {
            if (c == ' ' || c == ';') {
                cut = i - 1;
            } else {
                break;
            }
        } else if (c == ';') {
            seen_semi = 1;
            cut = i - 1;
        }
    }
    if (seen_semi) {
        s[cut] = '\0';
    }
}

/*
 * PE: FUN_0046d250 — match.
 */
void nov_strl_pascal_to_c(unsigned char *s)
{
    unsigned int n;
    unsigned int i;

    if (s == NULL) {
        return;
    }
    n = s[0];
    for (i = 0; i < n; i++) {
        s[i] = s[i + 1];
    }
    s[n] = 0;
}
