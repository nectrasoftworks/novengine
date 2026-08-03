#include "nov_pers.h"

#include "nov_endian.h"
#include "nov_govt.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

/*
 * Parse one përs record. The PE reads the same fields in the përs block
 * of its master resource loader, into the table at DAT_005912d4.
 *
 * PE: FUN_004bd3c0 — subset, only the fields the engine consumes.
 */
int nov_pers_parse(nov_pers *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 0x34u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    out->link_syst = nov_read_be16s(data + 0x00);
    out->govt = nov_read_be16s(data + 0x02);
    out->ai_type = nov_read_be16s(data + 0x04);
    out->aggression = nov_read_be16s(data + 0x06);
    out->coward = nov_read_be16s(data + 0x08);
    out->credits = (nov_i32)nov_read_be32(data + 0x24);
    out->shield_mod = nov_read_be16s(data + 0x28);
    out->comm_quote = nov_read_be16s(data + 0x2c);
    out->hail_quote = nov_read_be16s(data + 0x2e);
    out->link_mission = nov_read_be16s(data + 0x30);
    out->flags = nov_read_be16(data + 0x32);
    /* PE: ids below 0x80 mean "unset"; otherwise they are 128-based. */
    if (out->link_mission < 0x80) {
        out->link_mission = -1;
    }
    if (out->govt < 0x80) {
        out->govt = -1;
    }
    /*
     * PE: disk +0x0a → mem +0x0a, valid range 0x80..0x37f (else 0),
     * then rebased by −0x80 and checked against the shïp table.
     */
    out->ship_type = -1;
    {
        nov_i16 st = nov_read_be16s(data + 0x0a);
        if (st >= 0x80 && st <= 0x37f) {
            out->ship_type = st;
        }
    }
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }
    return NOV_OK;
}

/* PE: Bible përs LinkSyst — match; the same four bands flët uses. */
int nov_pers_link_ok(const nov_pers *p,
                     nov_i16 syst_id,
                     nov_i16 syst_govt,
                     const nov_govt_table *govts)
{
    int v;
    nov_i16 g;

    if (p == NULL) {
        return 0;
    }
    v = p->link_syst;
    if (v < 0) {
        return 1; /* anywhere */
    }
    if (v >= 128 && v <= 2175) {
        return syst_id == (nov_i16)v;
    }
    /* The bands name a government by index: band offset + 128. */
    if (v >= 10000 && v <= 10255) {
        return syst_govt == (nov_i16)(v - 10000 + 128);
    }
    if (v >= 15000 && v <= 15255) {
        g = (nov_i16)(v - 15000 + 128);
        return syst_govt == g || nov_govt_allied(govts, syst_govt, g);
    }
    if (v >= 20000 && v <= 20255) {
        return syst_govt != (nov_i16)(v - 20000 + 128);
    }
    if (v >= 25000 && v <= 25255) {
        return nov_govt_enemy(govts, syst_govt,
                              (nov_i16)(v - 25000 + 128));
    }
    return 0;
}

/*
 * Read one përs by resource id.
 *
 * PE: none — the PE has every përs resident from load; we fetch on demand.
 */
int nov_pers_load(nov_pers *out, const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (nov_type_parse("pers", &t) != NOV_OK) {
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
    return nov_pers_parse(out, id, ref->name, blob, (size_t)len);
}

/*
 * Does hailing this person put its LinkMission on the table?
 *
 * PE: FUN_00454910 — subset, the LinkMission + flag 0x0200 gate.
 */
int nov_pers_offers_mission(const nov_pers *p)
{
    if (p == NULL || p->link_mission < 128) {
        return 0;
    }
    /* PE 00454910: flag 0x0200 suppresses the hail mission offer. */
    return (p->flags & NOV_PERS_FLAG_NO_HAIL_MISN) == 0u;
}
