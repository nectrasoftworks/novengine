#include "nov_pers.h"

#include "nov_endian.h"
#include "nov_bits.h"
#include "nov_govt.h"
#include "nov_ship.h"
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
    /* The loader bounds it: outside 128..383 is no government at all. */
    if (out->govt < 0x80 || out->govt > 0x17f) {
        out->govt = -1;
    }
    out->ai_type = nov_read_be16s(data + 0x04);
    out->aggression = nov_read_be16s(data + 0x06);
    out->coward = nov_read_be16s(data + 0x08);
    out->credits = (nov_i32)nov_read_be32(data + 0x24);
    out->shield_mod = nov_read_be16s(data + 0x28);
    out->comm_quote = nov_read_be16s(data + 0x2c);
    out->hail_quote = nov_read_be16s(data + 0x2e);
    out->link_mission = nov_read_be16s(data + 0x30);
    out->flags = nov_read_be16(data + 0x32);
    {
        int k;

        for (k = 0; k < 4; k++) {
            out->weap_type[k] = nov_read_be16s(data + 0x0c + (size_t)k * 2u);
            out->weap_count[k] = nov_read_be16s(data + 0x14 + (size_t)k * 2u);
            out->ammo_load[k] = nov_read_be16s(data + 0x1c + (size_t)k * 2u);
        }
    }
    if (size > 0x34u) {
        size_t rem = size - 0x34u;
        size_t n = rem < 255u ? rem : 255u;
        size_t k;

        for (k = 0; k < n && data[0x34 + k] != 0; k++) {
            out->active_on[k] = (char)data[0x34 + k];
        }
        out->active_on[k] = '\0';
    }
    /* Grant fields past the 256-byte ActiveOn (disk +0x134..+0x139). */
    out->grant_class = -1;
    out->grant_prob = 0;
    out->grant_count = 0;
    if (size >= 0x13au) {
        out->grant_class = nov_read_be16s(data + 0x134);
        out->grant_prob = nov_read_be16s(data + 0x136);
        out->grant_count = nov_read_be16s(data + 0x138);
    }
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

/*
 * Turn a band offset into a government id. The PE compares against
 * syst+8, which holds a 0-BASED INDEX, so offset -1 means independent —
 * and that is the whole reason the first band starts at 9999 rather than
 * at 10000. Reading it as a plain id lost the independent case.
 *
 * PE: FUN_004235c0 — match, its `sVar3 - 10000` against syst+8.
 */
static nov_i16 band_govt(int v, int base)
{
    int idx = v - base;

    return idx < 0 ? (nov_i16)-1 : (nov_i16)(idx + NOV_GOVT_FIRST_ID);
}

/*
 * May this person be met here?
 *
 * The upper bounds are the PE's, not the Bible's: each band runs to the
 * start of the next, not to base + 255. And the last three bands are all
 * guarded on the system HAVING a government (`-1 < sVar13`), which the
 * 20000 "not this government" band needs most of all — without it every
 * one of the 91 independent shipped systems satisfies it.
 *
 * PE: FUN_004235c0 — close, its LinkSyst chain; the PE's first arm
 * compares LinkSyst against the raw system INDEX, which this cannot
 * express because it is handed a resource id. No shipped përs has a
 * LinkSyst below 128 other than -1, so that arm is unreachable in stock
 * data.
 */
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
    /*
     * The PE's second arm compares LinkSyst to the 0-based system INDEX
     * (id - 128) with no range test, on top of the id match — so a
     * person whose LinkSyst is itself a valid index is met in TWO
     * systems: the one their LinkSyst names and the one whose index
     * equals it. 29 shipped përs sit in that overlap.
     */
    if (v == (int)syst_id - 128) {
        return 1;
    }
    /* The id band runs to 9999 in the PE, not 2175. */
    if (v >= 128 && v < 9999) {
        return syst_id == (nov_i16)v;
    }
    if (v >= 9999 && v < 15000) {
        return syst_govt == band_govt(v, 10000);
    }
    /* The rest need the system to have a government at all. */
    if (syst_govt < 0) {
        return 0;
    }
    if (v >= 15000 && v < 20000) {
        g = band_govt(v, 15000);
        return syst_govt == g || nov_govt_allied(govts, syst_govt, g);
    }
    if (v >= 20000 && v < 25000) {
        return syst_govt != band_govt(v, 20000);
    }
    if (v >= 25000 && v < 30000) {
        return nov_govt_enemy(govts, syst_govt, band_govt(v, 25000));
    }
    return 0;
}

/* PE: FUN_004235c0 — close, its two 256-slot adds over the class defaults. */
void nov_pers_apply_weapons(nov_ship_class *cls, const nov_pers *p)
{
    int k;

    if (cls == NULL || p == NULL) {
        return;
    }
    for (k = 0; k < 4; k++) {
        nov_i16 want = p->weap_type[k];
        int slot = -1;
        int free_slot = -1;
        int i;

        if (want < 128) {
            continue; /* -1 or 0: no weapon */
        }
        for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
            if (cls->weapons[i].weap_id == want) {
                slot = i;
                break;
            }
            if (free_slot < 0 && cls->weapons[i].weap_id < 128) {
                free_slot = i;
            }
        }
        if (slot < 0) {
            if (p->weap_count[k] <= 0 || free_slot < 0) {
                continue; /* nothing to remove, or nowhere to put it */
            }
            slot = free_slot;
            cls->weapons[slot].weap_id = want;
            cls->weapons[slot].count = 0;
            cls->weapons[slot].ammo = -1;
        }
        cls->weapons[slot].count =
            (nov_i16)(cls->weapons[slot].count + p->weap_count[k]);
        if (cls->weapons[slot].count <= 0) {
            /* Driven to nothing: the Bible's way of removing a mount. */
            cls->weapons[slot].weap_id = -1;
            cls->weapons[slot].count = 0;
            cls->weapons[slot].ammo = -1;
            continue;
        }
        if (p->ammo_load[k] > 0) {
            cls->weapons[slot].ammo = p->ammo_load[k];
        }
    }
    cls->weapon_count = 0;
    for (k = 0; k < NOV_SHIP_MAX_WEAPONS; k++) {
        if (cls->weapons[k].weap_id >= 128 && cls->weapons[k].count > 0) {
            cls->weapon_count++;
        }
    }
}

/*
 * The retired set. The PE keeps the same fact on its përs table's +0x620
 * byte and writes the table into the pilot file (FUN_004c7dd0), which is
 * why a person you have finished with stays finished with.
 *
 * PE: FUN_004c7dd0 — subset, the përs active byte the pilot file carries.
 */
int nov_pers_is_retired(const nov_u8 *set, nov_i16 id)
{
    int i = (int)id - NOV_PERS_FIRST_ID;

    if (set == NULL || i < 0 || i >= NOV_PERS_TABLE) {
        return 0;
    }
    return (set[i >> 3] & (nov_u8)(1u << (i & 7))) != 0;
}

/* PE: FUN_004c7dd0 — subset, the përs active byte the pilot file carries. */
void nov_pers_retire(nov_u8 *set, nov_i16 id)
{
    int i = (int)id - NOV_PERS_FIRST_ID;

    if (set == NULL || i < 0 || i >= NOV_PERS_TABLE) {
        return;
    }
    set[i >> 3] |= (nov_u8)(1u << (i & 7));
}

/* PE: FUN_004235c0 — close; see nov_pers.h for what is and is not here. */
nov_i16 nov_pers_pick(const nov_store *store,
                      nov_i16 syst_id,
                      nov_i16 syst_govt,
                      const nov_govt_table *govts,
                      const nov_bits *bits,
                      const nov_u8 *retired,
                      const nov_i16 *present,
                      int present_count,
                      int (*rnd)(int))
{
    nov_type t;
    nov_i16 pick;
    nov_pers p;
    int i;

    if (store == NULL || rnd == NULL ||
        nov_type_parse("pers", &t) != NOV_OK) {
        return -1;
    }
    /*
     * The rejection sample: one uniform draw over the table, and the
     * person appears only if that draw landed on a candidate. The PE
     * draws over 0x3fe (1022), one short of the 1023-slot scan, so the
     * very last table slot is never picked — we drew the full 0x3ff.
     * (The PE also strikes out a candidate whose government carries flag
     * 0x800 when its caller's second argument is set; we have no such
     * parameter, so that gate is not applied.)
     */
    pick = (nov_i16)(NOV_PERS_FIRST_ID + rnd(NOV_PERS_TABLE - 1));
    if (nov_pers_is_retired(retired, pick)) {
        return -1;
    }
    if (nov_pers_load(&p, store, pick) != NOV_OK) {
        return -1;
    }
    if (p.ship_type < 128 || p.ai_type <= 0) {
        return -1;
    }
    if (!nov_pers_link_ok(&p, syst_id, syst_govt, govts)) {
        return -1;
    }
    if (p.active_on[0] != '\0' && bits != NULL &&
        !nov_bits_eval(bits, p.active_on)) {
        return -1;
    }
    for (i = 0; i < present_count && present != NULL; i++) {
        if (present[i] == pick) {
            return -1; /* already out there */
        }
    }
    return pick;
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
