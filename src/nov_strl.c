#include "nov_strl.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <string.h>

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

const char *nov_strl_get(const nov_strl *list, int one_based)
{
    if (list == NULL || one_based < 1 || one_based > list->count) {
        return "";
    }
    return list->lines[one_based - 1];
}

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
