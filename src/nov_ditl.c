#include "nov_ditl.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <string.h>

int nov_ditl_item_hit(const nov_ditl_item *it, int x, int y)
{
    if (it == NULL) {
        return 0;
    }
    return x >= (int)it->left && x < (int)it->right && y >= (int)it->top &&
           y < (int)it->bottom;
}

int nov_ditl_hit(const nov_ditl *d, int lx, int ly)
{
    int i;
    int hit = 0;
    if (d == NULL) {
        return 0;
    }
    for (i = 0; i < d->count; i++) {
        if (!d->items[i].enabled) {
            continue;
        }
        if (nov_ditl_item_hit(&d->items[i], lx, ly)) {
            hit = i + 1; /* 1-based, last wins */
        }
    }
    return hit;
}

int nov_ditl_parse(nov_ditl *out, nov_i16 id, const nov_u8 *data, size_t size)
{
    size_t off;
    int count;
    int i;

    if (out == NULL || data == NULL || size < 2u) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    count = (int)nov_read_be16(data) + 1;
    if (count < 0) {
        return NOV_ERR_FORMAT;
    }
    if (count > NOV_DITL_MAX_ITEMS) {
        count = NOV_DITL_MAX_ITEMS;
    }
    off = 2;
    out->bound_top = 32767;
    out->bound_left = 32767;
    out->bound_bottom = -32768;
    out->bound_right = -32768;

    for (i = 0; i < count && off + 14u <= size; i++) {
        nov_ditl_item *it = &out->items[i];
        nov_u8 typ;
        nov_u8 tlen;
        size_t j;

        off += 4; /* placeholder handle */
        it->top = nov_read_be16s(data + off);
        off += 2;
        it->left = nov_read_be16s(data + off);
        off += 2;
        it->bottom = nov_read_be16s(data + off);
        off += 2;
        it->right = nov_read_be16s(data + off);
        off += 2;
        typ = data[off++];
        tlen = data[off++];
        it->type = (nov_u8)(typ & 0x7fu);
        it->enabled = (typ & 0x80u) == 0u;
        it->title[0] = '\0';
        if (tlen > 0u && off + tlen <= size) {
            size_t n = tlen;
            if (n >= NOV_DITL_TITLE_MAX) {
                n = NOV_DITL_TITLE_MAX - 1u;
            }
            for (j = 0; j < n; j++) {
                char c = (char)data[off + j];
                it->title[j] = (c >= 32 && c < 127) ? c : ' ';
            }
            it->title[n] = '\0';
            off += tlen;
            if ((tlen & 1u) != 0u) {
                off++; /* word-align */
            }
        }

        if (it->top < out->bound_top) {
            out->bound_top = it->top;
        }
        if (it->left < out->bound_left) {
            out->bound_left = it->left;
        }
        if (it->bottom > out->bound_bottom) {
            out->bound_bottom = it->bottom;
        }
        if (it->right > out->bound_right) {
            out->bound_right = it->right;
        }
        out->count++;
    }
    return NOV_OK;
}

int nov_ditl_load(nov_ditl *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    memcpy(t.bytes, "DITL", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_ditl_parse(out, id, blob, (size_t)len);
}

int nov_dlog_parse(nov_dlog *out, nov_i16 id, const nov_u8 *data, size_t size)
{
    if (out == NULL || data == NULL || size < 8u) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    out->top = nov_read_be16s(data + 0);
    out->left = nov_read_be16s(data + 2);
    out->bottom = nov_read_be16s(data + 4);
    out->right = nov_read_be16s(data + 6);
    out->width = (int)out->right - (int)out->left;
    out->height = (int)out->bottom - (int)out->top;
    if (out->width < 1) {
        out->width = 1;
    }
    if (out->height < 1) {
        out->height = 1;
    }
    return NOV_OK;
}

int nov_dlog_load(nov_dlog *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    memcpy(t.bytes, "DLOG", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_dlog_parse(out, id, blob, (size_t)len);
}
