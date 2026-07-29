#include "nov_rez.h"

#include "nov_endian.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *nov_strdup(const char *s)
{
    size_t n;
    char *d;

    if (s == NULL) {
        return NULL;
    }
    n = strlen(s) + 1u;
    d = (char *)malloc(n);
    if (d == NULL) {
        return NULL;
    }
    memcpy(d, s, n);
    return d;
}

void nov_rez_close(nov_rez *rez)
{
    size_t i;

    if (rez == NULL) {
        return;
    }
    if (rez->entries != NULL) {
        for (i = 0; i < rez->entry_count; i++) {
            free(rez->entries[i].name);
        }
        free(rez->entries);
    }
    free(rez->data);
    free(rez->path);
    memset(rez, 0, sizeof(*rez));
    rez->map_index = (size_t)-1;
}

int nov_rez_open(nov_rez *rez, const char *path)
{
    FILE *fp;
    long file_sz;
    nov_u8 *data = NULL;
    size_t size;
    nov_u32 group_count;
    nov_u32 map_bytes;
    const nov_u8 *map;
    size_t map_off;
    nov_u32 g;
    nov_rez_entry *entries = NULL;
    size_t entry_count = 0;
    size_t entry_cap = 0;
    size_t map_index = (size_t)-1;
    int rc = NOV_ERR_FORMAT;

    if (rez == NULL || path == NULL) {
        return NOV_ERR_ARG;
    }
    memset(rez, 0, sizeof(*rez));
    rez->map_index = (size_t)-1;

    fp = fopen(path, "rb");
    if (fp == NULL) {
        return NOV_ERR_IO;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NOV_ERR_IO;
    }
    file_sz = ftell(fp);
    if (file_sz < 12) {
        fclose(fp);
        return NOV_ERR_FORMAT;
    }
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return NOV_ERR_IO;
    }

    size = (size_t)file_sz;
    data = (nov_u8 *)malloc(size);
    if (data == NULL) {
        fclose(fp);
        return NOV_ERR_NOMEM;
    }
    if (fread(data, 1, size, fp) != size) {
        free(data);
        fclose(fp);
        return NOV_ERR_IO;
    }
    fclose(fp);

    if (data[0] != 'B' || data[1] != 'R' || data[2] != 'G' || data[3] != 'R') {
        free(data);
        return NOV_ERR_FORMAT;
    }

    group_count = nov_read_le32(data + 4);
    map_bytes = nov_read_le32(data + 8);
    if (group_count == 0 || (size_t)12u + (size_t)map_bytes > size) {
        free(data);
        return NOV_ERR_FORMAT;
    }

    map = data + 12;
    map_off = 0;

    for (g = 0; g < group_count; g++) {
        nov_u32 base_id;
        nov_u32 count;
        nov_u32 i;

        if (map_off + 12u > (size_t)map_bytes) {
            goto fail;
        }
        /* type at +0 unused for Nova */
        base_id = nov_read_le32(map + map_off + 4);
        count = nov_read_le32(map + map_off + 8);
        map_off += 12u;

        if (count == 0) {
            continue;
        }
        if (map_off + (size_t)count * 12u > (size_t)map_bytes) {
            goto fail;
        }

        if (entry_count + (size_t)count > entry_cap) {
            size_t new_cap = entry_cap ? entry_cap * 2u : 64u;
            nov_rez_entry *ne;

            while (new_cap < entry_count + (size_t)count) {
                new_cap *= 2u;
            }
            ne = (nov_rez_entry *)realloc(entries, new_cap * sizeof(*ne));
            if (ne == NULL) {
                rc = NOV_ERR_NOMEM;
                goto fail;
            }
            entries = ne;
            entry_cap = new_cap;
        }

        for (i = 0; i < count; i++) {
            nov_u32 file_off;
            nov_u32 length;
            nov_u32 name_off;
            nov_rez_entry *e;

            file_off = nov_read_le32(map + map_off);
            length = nov_read_le32(map + map_off + 4);
            name_off = nov_read_le32(map + map_off + 8);
            map_off += 12u;

            file_off &= 0x1FFFFFFFu; /* strip Burger flags */

            e = &entries[entry_count];
            memset(e, 0, sizeof(*e));
            e->index = base_id + i;
            e->offset = file_off;
            e->length = length;
            e->name = NULL;

            if (name_off != 0u && name_off < map_bytes) {
                size_t nlen = 0;
                const nov_u8 *ns = map + name_off;

                while ((size_t)name_off + nlen < (size_t)map_bytes &&
                       ns[nlen] != 0) {
                    nlen++;
                }
                e->name = (char *)malloc(nlen + 1u);
                if (e->name == NULL) {
                    rc = NOV_ERR_NOMEM;
                    goto fail;
                }
                memcpy(e->name, ns, nlen);
                e->name[nlen] = '\0';
                if (strcmp(e->name, "resource.map") == 0) {
                    map_index = entry_count;
                }
            }

            if ((size_t)e->offset + (size_t)e->length > size) {
                goto fail;
            }

            entry_count++;
        }
    }

    rez->path = nov_strdup(path);
    if (rez->path == NULL) {
        rc = NOV_ERR_NOMEM;
        goto fail;
    }
    rez->data = data;
    rez->size = size;
    rez->entries = entries;
    rez->entry_count = entry_count;
    rez->map_index = map_index;
    return NOV_OK;

fail:
    if (entries != NULL) {
        size_t i;
        for (i = 0; i < entry_count; i++) {
            free(entries[i].name);
        }
        free(entries);
    }
    free(data);
    return rc;
}

const nov_u8 *nov_rez_data(const nov_rez *rez, nov_u32 index, nov_u32 *out_len)
{
    size_t i;

    if (rez == NULL) {
        return NULL;
    }
    for (i = 0; i < rez->entry_count; i++) {
        if (rez->entries[i].index == index) {
            if (out_len != NULL) {
                *out_len = rez->entries[i].length;
            }
            return rez->data + rez->entries[i].offset;
        }
    }
    return NULL;
}

const nov_rez_entry *nov_rez_find_name(const nov_rez *rez, const char *name)
{
    size_t i;

    if (rez == NULL || name == NULL) {
        return NULL;
    }
    for (i = 0; i < rez->entry_count; i++) {
        if (rez->entries[i].name != NULL &&
            strcmp(rez->entries[i].name, name) == 0) {
            return &rez->entries[i];
        }
    }
    return NULL;
}
