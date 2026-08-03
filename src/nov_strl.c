#include "nov_strl.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <string.h>

/*
 * MacRoman high bytes to Unicode. STR# text is MacRoman, and the PE
 * copies each Pascal string whole and unexamined
 * (FUN_004b8ca0: `FUN_004eef30(param_1, puVar3, (byte)*puVar3 + 1)`).
 *
 * Both readers here used to replace every byte outside [32,127) with a
 * space, which silently damages 2486 of the shipped strings — curly
 * apostrophes and quotes, bullets, a degree sign, and 37 embedded
 * carriage returns. STR# 7100 is the përs comm-quote pool and 2002 is
 * the fragment list the news composer draws from, so "you've been
 * tampering" rendered as "you ve been tampering" and multi-line strings
 * lost their breaks.
 *
 * The text layer renders UTF-8, so the faithful thing is to translate
 * rather than discard. A carriage return becomes a newline, which is
 * what nov_font_draw already breaks on.
 *
 * PE: none — the PE hands MacRoman bytes to a MacRoman toolbox.
 */
static const unsigned short k_macroman_high[128] = {
    0x00C4, 0x00C5, 0x00C7, 0x00C9, 0x00D1, 0x00D6, 0x00DC, 0x00E1,
    0x00E0, 0x00E2, 0x00E4, 0x00E3, 0x00E5, 0x00E7, 0x00E9, 0x00E8,
    0x00EA, 0x00EB, 0x00ED, 0x00EC, 0x00EE, 0x00EF, 0x00F1, 0x00F3,
    0x00F2, 0x00F4, 0x00F6, 0x00F5, 0x00FA, 0x00F9, 0x00FB, 0x00FC,
    0x2020, 0x00B0, 0x00A2, 0x00A3, 0x00A7, 0x2022, 0x00B6, 0x00DF,
    0x00AE, 0x00A9, 0x2122, 0x00B4, 0x00A8, 0x2260, 0x00C6, 0x00D8,
    0x221E, 0x00B1, 0x2264, 0x2265, 0x00A5, 0x00B5, 0x2202, 0x2211,
    0x220F, 0x03C0, 0x222B, 0x00AA, 0x00BA, 0x03A9, 0x00E6, 0x00F8,
    0x00BF, 0x00A1, 0x00AC, 0x221A, 0x0192, 0x2248, 0x2206, 0x00AB,
    0x00BB, 0x2026, 0x00A0, 0x00C0, 0x00C3, 0x00D5, 0x0152, 0x0153,
    0x2013, 0x2014, 0x201C, 0x201D, 0x2018, 0x2019, 0x00F7, 0x25CA,
    0x00FF, 0x0178, 0x2044, 0x20AC, 0x2039, 0x203A, 0xFB01, 0xFB02,
    0x2021, 0x00B7, 0x201A, 0x201E, 0x2030, 0x00C2, 0x00CA, 0x00C1,
    0x00CB, 0x00C8, 0x00CD, 0x00CE, 0x00CF, 0x00CC, 0x00D3, 0x00D4,
    0xF8FF, 0x00D2, 0x00DA, 0x00DB, 0x00D9, 0x0131, 0x02C6, 0x02DC,
    0x00AF, 0x02D8, 0x02D9, 0x02DA, 0x00B8, 0x02DD, 0x02DB, 0x02C7
};

/*
 * Copy `n` MacRoman bytes into `out` as UTF-8, NUL-terminated. Stops
 * cleanly on a short buffer rather than emitting half a sequence.
 *
 * PE: none — see the table above.
 */
static void macroman_copy(char *out, size_t out_sz, const nov_u8 *src, size_t n)
{
    size_t o = 0;
    size_t j;

    if (out == NULL || out_sz == 0) {
        return;
    }
    for (j = 0; j < n; j++) {
        unsigned char c = src[j];
        unsigned cp;

        if (c == '\r' || c == '\n') {
            cp = '\n';
        } else if (c < 0x80u) {
            cp = c;
        } else {
            cp = k_macroman_high[c - 0x80u];
        }
        if (cp < 0x80u) {
            if (o + 1 >= out_sz) {
                break;
            }
            out[o++] = (char)cp;
        } else if (cp < 0x800u) {
            if (o + 2 >= out_sz) {
                break;
            }
            out[o++] = (char)(0xc0u | (cp >> 6));
            out[o++] = (char)(0x80u | (cp & 0x3fu));
        } else {
            if (o + 3 >= out_sz) {
                break;
            }
            out[o++] = (char)(0xe0u | (cp >> 12));
            out[o++] = (char)(0x80u | ((cp >> 6) & 0x3fu));
            out[o++] = (char)(0x80u | (cp & 0x3fu));
        }
    }
    out[o] = '\0';
}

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

        if (off + n > (size_t)len) {
            break;
        }
        macroman_copy(out->lines[i], sizeof(out->lines[i]), data + off, n);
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
            macroman_copy(out, out_sz, data + off, n);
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
