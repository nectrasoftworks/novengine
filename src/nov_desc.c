#include "nov_desc.h"

#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/*
 * Read a dësc resource as plain text: the payload is a C string, and
 * everything below space that is not a tab becomes one, with Mac CR
 * turned into LF.
 *
 * PE: FUN_004c6d50 — subset. The PE reads the same resource (fourcc
 * 0x64917363) and copies the same leading string, then also picks up the
 * trailing fields past its terminator — a graphic id, a 0x20-byte movie
 * name and a second id — expands tokens in place (FUN_0044a4d0) and runs
 * the leetspeak scrambler. Here token expansion is a separate step
 * (nov_desc_expand) and the trailing fields are not read.
 */
int nov_desc_load(nov_desc *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    size_t n;
    size_t i;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;

    (void)nov_type_parse("desc", &t);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || len == 0u) {
        return NOV_ERR_NOTFOUND;
    }

    n = (size_t)len;
    if (n >= NOV_DESC_MAX) {
        n = NOV_DESC_MAX - 1u;
    }
    /*
     * The text ENDS at the first NUL. FUN_004c6d50 copies it with a
     * strcpy and only then reads the tail — a graphic id at len+1, a
     * 0x20-byte movie name at len+3, and a second id at len+0x23.
     *
     * Taking the whole resource length and then folding control bytes to
     * spaces turned that tail into part of the description: NUL is below
     * 32, so the terminator itself became a space and everything after
     * it joined the text. 258 of the 3032 shipped dësc records have
     * non-zero bytes after the terminator — dësc 338, Aurora's landing
     * description, gained the literal "flyby.qt".
     */
    {
        const void *nul = memchr(blob, '\0', n);

        if (nul != NULL) {
            n = (size_t)((const nov_u8 *)nul - blob);
        }
    }
    memcpy(out->text, blob, n);
    out->text[n] = '\0';
    for (i = 0; i < n; i++) {
        if (out->text[i] == '\r') {
            out->text[i] = '\n';
        }
        if ((unsigned char)out->text[i] < 32u && out->text[i] != '\n' &&
            out->text[i] != '\t') {
            out->text[i] = ' ';
        }
    }
    /* Trim trailing whitespace. */
    i = strlen(out->text);
    while (i > 0u &&
           (out->text[i - 1u] == ' ' || out->text[i - 1u] == '\n' ||
            out->text[i - 1u] == '\t')) {
        out->text[--i] = '\0';
    }
    return NOV_OK;
}
