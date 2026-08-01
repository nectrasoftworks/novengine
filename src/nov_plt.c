#include "nov_plt.h"

#include "nov_endian.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Read a CE .plt record. Big-endian, fixed offsets, no encryption — the
 * field map is docs/re/pilot-file-ce.md.
 *
 * PE: FUN_004cb260 [PilotFileRead] — subset. Same offsets and the same
 * "warn and zero an out-of-range id rather than fail" policy, but the
 * sixteen 0x8e6-byte mission runtime images at +0x295e, the escort/fleet
 * slots at +0x1a and the per-system tables past +0xe6ce are recognised
 * and skipped rather than imported.
 */
int nov_plt_parse(nov_plt *out, const nov_u8 *data, size_t size)
{
    int i;
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < (size_t)NOV_PLT_MIN_SIZE) {
        return NOV_ERR_FORMAT;
    }
    /* PE FUN_008725b0: leading stellar index must be < 0x800. */
    if ((nov_u16)nov_read_be16(data + 0) >= 0x800u &&
        nov_read_be16s(data + 0) != -1) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    out->stellar = nov_read_be16s(data + 0x00);
    out->ship_class = nov_read_be16s(data + 0x02);
    for (i = 0; i < 6; i++) {
        out->cargo[i] = nov_read_be16s(data + 0x04 + i * 2);
        if (out->cargo[i] < 0) {
            out->cargo[i] = 0;
        }
    }
    out->month = nov_read_be16s(data + 0x14);
    out->year = nov_read_be16s(data + 0x16);
    out->day = nov_read_be16s(data + 0x18);
    out->credits = (nov_i32)nov_read_be32(data + 0x281a);
    out->rating = (nov_i32)nov_read_be32(data + 0xe94e);
    for (i = 0; i < 0x200; i++) {
        out->outfits[i] = nov_read_be16s(data + 0x101a + i * 2);
        if (out->outfits[i] < 0) {
            out->outfits[i] = 0;
        }
    }
    for (i = 0; i < 0x100; i++) {
        out->weapons[i] = nov_read_be16s(data + 0x241a + i * 2);
        out->ammo[i] = nov_read_be16s(data + 0x261a + i * 2);
        if (out->weapons[i] < 0) {
            out->weapons[i] = 0;
        }
        if (out->ammo[i] < 0) {
            out->ammo[i] = 0;
        }
    }
    /* Control bits: PE stores one byte per bit (+0xb7be, 10 000). */
    for (i = 0; i < NOV_BITS_MAX; i++) {
        if (data[0xb7be + i] != 0) {
            nov_bits_set(&out->bits, i);
        }
    }
    memcpy(out->visited, data + 0xdece, sizeof(out->visited));
    return NOV_OK;
}

/*
 * Slurp a .plt file and parse it.
 *
 * PE: FUN_004c9e90 [OpenPilot] — subset, the PE opens the file through
 * its resource helpers (FUN_004f1df0 / FUN_004f2310 / FUN_00500120),
 * loads it whole exactly as here, and then drives the alert dialogs its
 * return codes select; this just reports an error code.
 */
int nov_plt_load(nov_plt *out, const char *path)
{
    FILE *f;
    long sz;
    nov_u8 *buf;
    int rc;
    if (out == NULL || path == NULL) {
        return NOV_ERR_ARG;
    }
    f = fopen(path, "rb");
    if (f == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < NOV_PLT_MIN_SIZE) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    buf = (nov_u8 *)malloc((size_t)sz);
    if (buf == NULL) {
        fclose(f);
        return NOV_ERR_NOMEM;
    }
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(buf);
        fclose(f);
        return NOV_ERR_IO;
    }
    fclose(f);
    rc = nov_plt_parse(out, buf, (size_t)sz);
    free(buf);
    return rc;
}
