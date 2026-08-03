#include "nov_char.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/*
 * Rebase an id field that indexes a resource table: below 0x80 means
 * unset, otherwise the index is v − 0x80.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — match, its convention.
 */
static nov_i16 rebase(nov_i16 v)
{
    return (v < 0x80) ? (nov_i16)-1 : (nov_i16)(v - 0x80);
}

/*
 * Copy a fixed-width, NUL-padded C string field out of the record.
 *
 * PE: none — string plumbing.
 */
static void copy_str(char *dst, size_t dst_sz, const nov_u8 *src, size_t n)
{
    size_t i;

    if (n >= dst_sz) {
        n = dst_sz - 1u;
    }
    for (i = 0; i < n && src[i] != 0; i++) {
        dst[i] = (char)src[i];
    }
    dst[i] = '\0';
}

/*
 * The engine's own defaults, used when no chär resource resolves. Not
 * scenario data.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — subset, its no-resource branch.
 */
void nov_char_fallback(nov_char *out)
{
    int i;

    if (out == NULL) {
        return;
    }
    memset(out, 0, sizeof(*out));
    out->id = -1;
    out->cash = NOV_CHAR_DEF_CASH;
    out->ship_index = 0;
    out->kills = 0;
    for (i = 0; i < 4; i++) {
        out->systems[i] = -1;
        out->govts[i] = -1;
        out->intro_pict[i] = -1;
    }
    out->intro_text = -1;
    out->start_day = NOV_CHAR_DEF_DAY;
    out->start_month = NOV_CHAR_DEF_MONTH;
    out->start_year = NOV_CHAR_DEF_YEAR;
}

/*
 * Decode one chär record.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — close, PE reads the intro picture
 * sequence in a separate pass (FUN_004cd3b0) and applies the fields
 * rather than storing them.
 */
int nov_char_parse(nov_char *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < (size_t)NOV_CHAR_SIZE) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }

    /* PE clamps negative cash to zero rather than rejecting the record. */
    out->cash = (nov_i32)nov_read_be32(data + 0x00);
    if (out->cash < 0) {
        out->cash = 0;
    }

    /*
     * ShipType is the one rebased field the PE does not treat as "unset":
     * an out-of-range value falls back to index 0 (the first ship).
     */
    {
        nov_i16 st = nov_read_be16s(data + 0x04);
        out->ship_index = (st < 0x80) ? (nov_i16)0 : (nov_i16)(st - 0x80);
    }

    for (i = 0; i < 4; i++) {
        nov_i16 g;

        out->systems[i] = rebase(nov_read_be16s(data + 0x06 + i * 2));
        /*
         * Government ids stay RAW. PE rebases them by -0x80 because its
         * runtime sÿst/spöb tables are rebased too (loader 004bdcdd), but
         * ours keep the on-disk 128-based ids and nov_govt_get indexes by
         * them, so rebasing here would compare 0-based against 128-based
         * and silently match nothing.
         */
        g = nov_read_be16s(data + 0x0e + i * 2);
        out->govts[i] = (g >= 128) ? g : (nov_i16)-1;
        out->status[i] = nov_read_be16s(data + 0x16 + i * 2);
    }
    out->kills = nov_read_be16s(data + 0x1e);

    /*
     * PE FUN_004cd3b0: a picture id below 0x80 disables that slot and
     * zeroes its delay; otherwise the delay is clamped to 0..300 seconds.
     * Note the picture id is NOT rebased — it is used as a PICT id.
     */
    for (i = 0; i < 4; i++) {
        nov_i16 pict = nov_read_be16s(data + 0x20 + i * 2);
        nov_i16 delay = nov_read_be16s(data + 0x28 + i * 2);

        if (pict < 0x80) {
            out->intro_pict[i] = -1;
            out->pict_delay[i] = 0;
        } else {
            if (delay < 0) {
                delay = 0;
            }
            if (delay > NOV_CHAR_MAX_PICT_DELAY) {
                delay = NOV_CHAR_MAX_PICT_DELAY;
            }
            out->intro_pict[i] = pict;
            out->pict_delay[i] = delay;
        }
    }
    out->intro_text = nov_read_be16s(data + 0x30);

    copy_str(out->on_start, sizeof(out->on_start), data + 0x32, 0x100);
    out->flags = nov_read_be16(data + 0x132);
    out->start_day = nov_read_be16s(data + 0x134);
    out->start_month = nov_read_be16s(data + 0x136);
    out->start_year = nov_read_be16s(data + 0x138);
    copy_str(out->date_prefix, sizeof(out->date_prefix), data + 0x13a, 0x10);
    copy_str(out->date_suffix, sizeof(out->date_suffix), data + 0x14a, 0x10);
    return NOV_OK;
}

/*
 * Load one chär by resource id.
 *
 * PE: none — the PE has no fetch-a-chär-by-id at all: FUN_004cd4b0 and
 * FUN_004cd3b0 both fetch by resource NAME (FUN_004ce300), and
 * FUN_004cd290 is the default-chär scan nov_char_default mirrors.
 */
int nov_char_load(nov_char *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (nov_type_parse("char", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_char_parse(out, id, ref->name, blob, (size_t)len);
}

/*
 * The template a new pilot starts from: the FIRST chär by catalog index
 * with the default flag (FUN_004cd290 iterates the type 1-based and
 * stops at the first record with Flags bit 0), else the first at all.
 * "Lowest id" only restates that because the catalog is id-ordered.
 *
 * PE: FUN_00489d70 [NewPilot] — subset, PE lists every chär in a popup
 * and only preselects the flagged one; we take it without asking.
 */
int nov_char_default(nov_char *out, const nov_store *store)
{
    nov_type t;
    size_t i;
    nov_i16 best = -1;
    nov_i16 first = -1;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    nov_char_fallback(out);
    if (nov_type_parse("char", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    /*
     * Bible: the template with Flags bit 0 is the default, and if more than
     * one sets it the lowest id wins. With none set we still have to start
     * somewhere, so fall back to the lowest id present.
     */
    for (i = 0; i < store->ref_count; i++) {
        const nov_res_ref *ref = &store->refs[i];
        nov_char tmp;
        const nov_u8 *blob;
        nov_u32 len = 0;

        if (!nov_type_eq(&ref->type, &t)) {
            continue;
        }
        if (first < 0 || ref->id < first) {
            first = ref->id;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL) {
            continue;
        }
        if (nov_char_parse(&tmp, ref->id, ref->name, blob, (size_t)len) !=
            NOV_OK) {
            continue;
        }
        if ((tmp.flags & NOV_CHAR_FLAG_DEFAULT) != 0u &&
            (best < 0 || ref->id < best)) {
            best = ref->id;
        }
    }

    if (best >= 0) {
        return nov_char_load(out, store, best);
    }
    if (first >= 0) {
        return nov_char_load(out, store, first);
    }
    return NOV_ERR_NOTFOUND;
}

/*
 * Choose the starting system: rejection-sample the four slots until one
 * of the populated ones comes up.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — match.
 */
nov_i16 nov_char_pick_system(const nov_char *c, int (*rnd4)(void))
{
    int valid = 0;
    int i;
    int guard;

    if (c == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (c->systems[i] >= 0) {
            valid++;
        }
    }
    /* With no usable entry PE lands the player in system index 0. */
    if (valid < 1 || rnd4 == NULL) {
        return 0;
    }
    /*
     * PE rejection-samples GameRandom(4) until it hits a populated slot.
     * The guard only bounds a pathological RNG; with valid >= 1 the loop
     * terminates with probability 1.
     */
    for (guard = 0; guard < 1000; guard++) {
        int k = rnd4();

        if (k >= 0 && k < 4 && c->systems[k] >= 0) {
            return c->systems[k];
        }
    }
    for (i = 0; i < 4; i++) {
        if (c->systems[i] >= 0) {
            return c->systems[i];
        }
    }
    return 0;
}

/*
 * Seed the legal record from the template's Govt/Status pairs: allies of
 * Govt[i] get +Status[i], enemies −Status[i], everyone else is left
 * alone. Returns how many systems were set.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — match.
 */
int nov_char_apply_legal(const nov_char *c,
                         nov_legal *legal,
                         const nov_legal_map *map,
                         const nov_govt_table *govts)
{
    int changed = 0;
    int i;

    if (c == NULL || legal == NULL || map == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        int s;

        if (c->govts[i] < 0) {
            continue;
        }
        for (s = 0; s < NOV_LEGAL_MAX_SYST; s++) {
            nov_i16 sg = map->syst[s].govt;

            if (sg < -1) {
                continue; /* no such system */
            }
            if (nov_govt_allied(govts, sg, c->govts[i])) {
                nov_legal_set(legal, (nov_i16)s, c->status[i]);
                changed++;
            } else if (nov_govt_enemy(govts, sg, c->govts[i])) {
                nov_legal_set(legal, (nov_i16)s, -c->status[i]);
                changed++;
            }
        }
    }
    return changed;
}
