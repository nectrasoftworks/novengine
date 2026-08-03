#include "nov_rmap.h"

#include "nov_endian.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * MacRoman high bytes used in Nova type fourccs → UTF-8.
 *
 * PE: none — the PE never displays a type code, so it has no need to
 * transcode one; this exists for the command-line tools.
 */
static int macroman_to_utf8(unsigned char c, char *out, size_t out_sz)
{
    /* Minimal table for Nova resource type diacritics. */
    struct {
        unsigned char mac;
        const char *utf8;
    } tab[] = {
        {0x8A, "ä"}, /* a diaeresis — shän, chär, ränk */
        {0x91, "ë"}, /* e diaeresis — dësc, flët, nëbu, përs, rlë*, wëap, crön uses 9A? */
        {0x95, "ï"}, /* i diaeresis — mïsn, shïp, spïn, ïntf */
        {0x9A, "ö"}, /* o diaeresis — bööm, gövt, cölr, öops, spöb, röid */
        {0x9F, "ü"}, /* u diaeresis — düde, jünk, oütf, csüm */
        {0xD8, "ÿ"}, /* sÿst — MacRoman y with diaeresis */
    };
    size_t i;
    size_t n;

    if (c < 0x80u) {
        if (out_sz < 2u) {
            return -1;
        }
        out[0] = (char)c;
        out[1] = '\0';
        return 1;
    }
    for (i = 0; i < sizeof(tab) / sizeof(tab[0]); i++) {
        if (tab[i].mac == c) {
            n = strlen(tab[i].utf8);
            if (out_sz <= n) {
                return -1;
            }
            memcpy(out, tab[i].utf8, n + 1u);
            return (int)n;
        }
    }
    /* Fallback \xHH */
    if (out_sz < 5u) {
        return -1;
    }
    (void)snprintf(out, out_sz, "\\x%02X", (unsigned)c);
    return 4;
}

/*
 * PE: none — display helper for the tools; see macroman_to_utf8.
 */
void nov_type_format(const nov_type *t, char *out, size_t out_sz)
{
    size_t o = 0;
    int i;

    if (out == NULL || out_sz == 0) {
        return;
    }
    out[0] = '\0';
    if (t == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        char tmp[8];
        int n = macroman_to_utf8((unsigned char)t->bytes[i], tmp, sizeof(tmp));
        if (n < 0 || o + (size_t)n + 1u > out_sz) {
            break;
        }
        memcpy(out + o, tmp, (size_t)n);
        o += (size_t)n;
        out[o] = '\0';
    }
}

/*
 * PE: FUN_004cdfa0 — match, the PE compares the fourcc as one 32-bit
 * word while scanning its per-type tables; the bytes and the sense are
 * the same.
 */
int nov_type_eq(const nov_type *a, const nov_type *b)
{
    if (a == NULL || b == NULL) {
        return 0;
    }
    return memcmp(a->bytes, b->bytes, 4) == 0;
}

/* ASCII aliases (lowercase) → MacRoman fourcc used by Nova / EVNEW. */
static const struct {
    const char *alias;
    unsigned char mac[4];
} k_type_aliases[] = {
    {"boom", {0x62, 0x9A, 0x9A, 0x6D}}, /* bööm */
    {"char", {'c', 'h', 0x8A, 'r'}},
    {"cicn", {'c', 'i', 'c', 'n'}},
    {"colr", {'c', 0x9A, 'l', 'r'}},
    {"cron", {'c', 'r', 0x9A, 'n'}},
    {"desc", {'d', 0x91, 's', 'c'}},
    {"dude", {'d', 0x9F, 'd', 'e'}},
    {"ebug", {0x91, 'b', 'u', 'g'}}, /* ëbug: engine debug flags */
    {"flet", {'f', 'l', 0x91, 't'}},
    {"govt", {'g', 0x9A, 'v', 't'}},
    {"intf", {0x95, 'n', 't', 'f'}},
    {"junk", {'j', 0x9F, 'n', 'k'}},
    {"misn", {'m', 0x95, 's', 'n'}},
    {"nebu", {'n', 0x91, 'b', 'u'}},
    {"oops", {0x9A, 'o', 'p', 's'}},
    {"outf", {'o', 0x9F, 't', 'f'}},
    {"pers", {'p', 0x91, 'r', 's'}},
    {"pict", {'P', 'I', 'C', 'T'}},
    {"rank", {'r', 0x8A, 'n', 'k'}},
    {"rle8", {'r', 'l', 0x91, '8'}},
    {"rled", {'r', 'l', 0x91, 'D'}},
    {"roid", {'r', 0x9A, 'i', 'd'}},
    {"shan", {'s', 'h', 0x8A, 'n'}},
    {"ship", {'s', 'h', 0x95, 'p'}},
    {"snd", {'s', 'n', 'd', ' '}},
    {"spin", {'s', 'p', 0x95, 'n'}},
    {"spob", {'s', 'p', 0x9A, 'b'}},
    {"str", {'S', 'T', 'R', ' '}},
    {"str#", {'S', 'T', 'R', '#'}},
    {"syst", {'s', 0xD8, 's', 't'}},
    {"weap", {'w', 0x91, 'a', 'p'}},
};

/*
 * PE: none — alias-table helper; the PE always has the real fourcc as a
 * literal (0x64917363 for dësc, 0x53545223 for STR#) and never parses a
 * type name.
 */
static int ascii_ieq4(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 4; i++) {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') {
            ca = (char)(ca - 'A' + 'a');
        }
        if (cb >= 'A' && cb <= 'Z') {
            cb = (char)(cb - 'A' + 'a');
        }
        if (ca != cb) {
            return 0;
        }
    }
    return 1;
}

/*
 * Turn an ASCII alias ("ship", "desc") into the MacRoman fourcc the
 * catalog actually carries, or accept four raw bytes.
 *
 * PE: none — see ascii_ieq4; the callers here name types in source and
 * on the command line, which the PE has no equivalent of.
 */
int nov_type_parse(const char *text, nov_type *out)
{
    size_t i;
    size_t n;
    char lower[16];

    if (text == NULL || out == NULL) {
        return NOV_ERR_ARG;
    }
    n = strlen(text);
    if (n == 4) {
        /* Raw four bytes (may include high MacRoman if shell allows). */
        memcpy(out->bytes, text, 4);
        /* Also try alias if pure ASCII match exists. */
        for (i = 0; i < sizeof(k_type_aliases) / sizeof(k_type_aliases[0]); i++) {
            if (ascii_ieq4(text, k_type_aliases[i].alias) ||
                (strlen(k_type_aliases[i].alias) == 4 &&
                 ascii_ieq4(text, k_type_aliases[i].alias))) {
                /* Prefer known Mac form for 4-letter aliases like "ship" */
            }
        }
        /* If pure ASCII alias of length 4, remap */
        {
            int pure = 1;
            for (i = 0; i < 4; i++) {
                if ((unsigned char)text[i] >= 0x80u) {
                    pure = 0;
                    break;
                }
            }
            if (pure) {
                for (i = 0; i < sizeof(k_type_aliases) / sizeof(k_type_aliases[0]);
                     i++) {
                    size_t al = strlen(k_type_aliases[i].alias);
                    if (al == 4 && ascii_ieq4(text, k_type_aliases[i].alias)) {
                        memcpy(out->bytes, k_type_aliases[i].mac, 4);
                        return NOV_OK;
                    }
                }
            }
        }
        return NOV_OK;
    }

    /* Shorter aliases: ship, misn, snd, ... */
    if (n >= sizeof(lower)) {
        return NOV_ERR_ARG;
    }
    for (i = 0; i < n; i++) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        lower[i] = c;
    }
    lower[n] = '\0';

    for (i = 0; i < sizeof(k_type_aliases) / sizeof(k_type_aliases[0]); i++) {
        if (strcmp(lower, k_type_aliases[i].alias) == 0) {
            memcpy(out->bytes, k_type_aliases[i].mac, 4);
            return NOV_OK;
        }
    }
    return NOV_ERR_ARG;
}

/*
 * PE: none — the PE's catalog lives for the process lifetime and is
 * released with the archive (FUN_00500f80); this is a scratch parse the
 * store copies out of.
 */
void nov_rmap_free(nov_rmap *map)
{
    if (map == NULL) {
        return;
    }
    free(map->entries);
    memset(map, 0, sizeof(*map));
}

/*
 * Parse the big-endian type catalog out of a resource.map blob: a header
 * of {fourcc, entries_offset, count} triples, then 266-byte entries of
 * {rez_index, fourcc, id, name[256]}.
 *
 * PE: FUN_004ce4d0 [LoadResourceMap] — match, same header, same swaps
 * and the same disk stride 0x10A (the PE re-lays each entry out at 0x110
 * in memory, which is layout, not format).
 */
int nov_rmap_parse(nov_rmap *map, const nov_u8 *data, size_t size)
{
    nov_u32 constant;
    nov_u32 type_count;
    size_t off;
    nov_u32 t;
    nov_rmap_entry *entries = NULL;
    size_t entry_count = 0;
    size_t entry_cap = 0;

    if (map == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(map, 0, sizeof(*map));

    if (size < 8u) {
        return NOV_ERR_FORMAT;
    }
    /*
     * The leading word is the type-table OFFSET, not a constant: the PE
     * computes the table as map_base + BE32(map[0]). EVNEW writes 8 on
     * every shipped archive, so the two only diverge on maps something
     * else produced.
     */
    constant = nov_read_be32(data + 0);
    type_count = nov_read_be32(data + 4);
    if (constant < 8u || (size_t)constant >= size) {
        if (type_count == 0u || type_count > 4096u) {
            return NOV_ERR_FORMAT;
        }
        constant = 8u;
    }
    if (type_count == 0u) {
        return NOV_OK;
    }
    if (size < (size_t)constant + (size_t)type_count * 12u) {
        return NOV_ERR_FORMAT;
    }

    off = constant;
    for (t = 0; t < type_count; t++) {
        nov_type typ;
        nov_u32 entries_offset;
        nov_u32 count;
        nov_u32 e;

        memcpy(typ.bytes, data + off, 4);
        entries_offset = nov_read_be32(data + off + 4);
        count = nov_read_be32(data + off + 8);
        off += 12u;

        if (count == 0u) {
            continue;
        }
        if ((size_t)entries_offset + (size_t)count * 266u > size) {
            free(entries);
            return NOV_ERR_FORMAT;
        }

        if (entry_count + (size_t)count > entry_cap) {
            size_t new_cap = entry_cap ? entry_cap * 2u : 256u;
            nov_rmap_entry *ne;
            while (new_cap < entry_count + (size_t)count) {
                new_cap *= 2u;
            }
            ne = (nov_rmap_entry *)realloc(entries, new_cap * sizeof(*ne));
            if (ne == NULL) {
                free(entries);
                return NOV_ERR_NOMEM;
            }
            entries = ne;
            entry_cap = new_cap;
        }

        for (e = 0; e < count; e++) {
            const nov_u8 *row = data + entries_offset + (size_t)e * 266u;
            nov_rmap_entry *ent = &entries[entry_count];

            ent->rez_index = nov_read_be32(row + 0);
            memcpy(ent->type.bytes, row + 4, 4);
            ent->id = nov_read_be16s(row + 8);
            memcpy(ent->name, row + 10, 256);
            ent->name[255] = '\0';
            /* Prefer type from row; fall back to group type. */
            if (ent->type.bytes[0] == 0 && ent->type.bytes[1] == 0 &&
                ent->type.bytes[2] == 0 && ent->type.bytes[3] == 0) {
                ent->type = typ;
            }
            entry_count++;
        }
    }

    map->entries = entries;
    map->entry_count = entry_count;
    return NOV_OK;
}
