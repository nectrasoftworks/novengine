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
 * "warn and zero an out-of-range id rather than fail" policy, but a good
 * deal is recognised and skipped rather than imported:
 *
 *   +0x12    fuel
 *   +0x1a    0x800 x i16 per-system known/explored flags -> syst +0x90
 *   +0x141a  0x800 x i16 per-system LEGAL RECORD -> DAT_00733bc8
 *   +0x281e  16 x 0x14 mission STATUS blocks. Byte 0 is the active
 *            flag; +6 is the mission linkage handed to FUN_0043f080.
 *   +0x295e  16 x 0x8e6 mission RUNTIME images. From FUN_004cb260's
 *            fix-up loop, the load-bearing fields of an active slot are:
 *              +0x45  a DAY OFFSET, not the id: FUN_0043f080 is a
 *                     date-advance helper that writes current-date +
 *                     misn[+0x45] days into the status block's +6 date
 *                     field. The mission RESOURCE id (needed to re-parse
 *                     the def) is elsewhere in the image and is not yet
 *                     located — the blocker for the import.
 *              +0x47  STR# id and +0x49 1-based index → ship name
 *              +0x4f  STR# id and +0x51 1-based index → subtitle
 *              +0x55  flags; bit 0x10 copies +0x61 into +0x6b
 *              +0x67  zeroed on load
 *              +0x69  re-randomised to rnd(0x46) + 0x46
 *              +0x6d, +0xad  the two resolved 63-char strings
 *            The bulk of the image is the parsed mïsn, re-derivable from
 *            the store — so a faithful import reads the status block's
 *            active flag and the id at image +0x45, re-parses the def,
 *            and restores the per-instance state. Not yet mapped in
 *            full; the import step is #46.
 *   +0xe6ce  64 x i16 escort ship types (the comment here used to call
 *            this the legal record; the legal record is +0x141a)
 *   +0xe74e  64 x i16 fighter ship types, then three 64-entry flag runs
 *
 * A CE pilot is also two resources, not one. This reads the first
 * (0xe952 bytes); the second carries the përs active and grudge sets,
 * öops state, jünk holdings, mïsn availability, the reinforcement and
 * domination countdowns and the ränk active set.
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
    /*
     * Month, DAY, year — in that order. The write sites settle it:
     * PilotFileRead does `+0x14 -> 0x73545a`, `+0x16 -> 0x73545c`,
     * `+0x18 -> 0x735458` (004cbe71..004cbe91), and NewPilot packs the
     * same three globals from the chär record as year at 0x735458,
     * month at 0x73545a, day at 0x73545c — which is how the shipped
     * chär's 23 / 6 / 1177 becomes the 23rd of June 1177.
     *
     * Read the middle two the other way round and every imported CE
     * pilot arrives on day 1177 of year 23.
     */
    out->month = nov_read_be16s(data + 0x14);
    out->day = nov_read_be16s(data + 0x16);
    out->year = nov_read_be16s(data + 0x18);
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
    /*
     * Active missions: sixteen 0x14-byte status blocks at +0x281e and
     * sixteen 0x8e6-byte runtime images at +0x295e. A slot is active
     * when the status block's byte 0 is non-zero; its mission index is
     * the runtime image's +0x4d, rebased by +128 to the resource id
     * (MisnBegin FUN_0043f100 writes param_1 there and zeroes the
     * availability slot DAT_00734c20[param_1], confirming param_1 is
     * the id - 128 index). Re-parsing the def and the per-instance state
     * is the caller's; this stops the silent drop.
     */
    out->misn_count = 0;
    for (i = 0; i < 16; i++) {
        size_t st_off = 0x281e + (size_t)i * 0x14;
        size_t rt_off = 0x295e + (size_t)i * 0x8e6;
        nov_i16 idx;

        if (data[st_off] == 0) {
            continue; /* inactive slot */
        }
        idx = nov_read_be16s(data + rt_off + 0x4d);
        if (idx < 0 || idx >= 0x800) {
            continue; /* out of range: warn-and-skip, as the PE does */
        }
        out->misn_id[out->misn_count++] = (nov_i16)(idx + 128);
    }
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
