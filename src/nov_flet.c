#include "nov_flet.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * Parse one flët record. The PE reads the same fields in its flët loader
 * block into DAT_005914a4.
 *
 * PE: FUN_004bd3c0 — subset, only the fields the engine consumes.
 */
int nov_flet_parse(nov_flet *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int i;
    size_t k;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < (size_t)NOV_FLET_SIZE) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }

    {
        nov_i16 lead = nov_read_be16s(data + 0x00);

        /* PE: a LeadShipType below 0x80 falls back to the first ship. */
        out->lead_ship = (lead < 128) ? (nov_i16)128 : lead;
    }
    for (i = 0; i < NOV_FLET_ESCORTS; i++) {
        nov_i16 e = nov_read_be16s(data + 0x02 + (size_t)i * 2u);

        if (e < 128) {
            /* PE disables the slot and zeroes its counts together. */
            out->escort[i] = -1;
            out->min[i] = 0;
            out->max[i] = 0;
            continue;
        }
        out->escort[i] = e;
        out->min[i] = nov_read_be16s(data + 0x0a + (size_t)i * 2u);
        out->max[i] = nov_read_be16s(data + 0x12 + (size_t)i * 2u);
        if (out->min[i] < 0) {
            out->min[i] = 0;
        }
        if (out->max[i] < out->min[i]) {
            out->max[i] = out->min[i];
        }
    }
    {
        nov_i16 g = nov_read_be16s(data + 0x1a);

        out->govt = (g < 128) ? (nov_i16)-1 : g;
    }
    out->link_syst = nov_read_be16s(data + 0x1c);

    for (k = 0; k + 1 < sizeof(out->appear_on) && data[0x1e + k]; k++) {
        out->appear_on[k] = (char)data[0x1e + k];
    }
    out->appear_on[k] = '\0';

    out->quote = nov_read_be16s(data + 0x11e);
    if (out->quote < 128) {
        out->quote = -1; /* STR# ids start at 128; 0 means "no quote" */
    }
    out->flags = nov_read_be16(data + 0x120);
    return NOV_OK;
}

/*
 * Read every flët in the store into the table.
 *
 * PE: FUN_004bd3c0 — subset, the flët block. It walks 256 slots, ids
 * 128-383 (against our NOV_FLET_MAX of 512); the id resolution and
 * dangling warnings the old note described belong to the DÜDE arm, not
 * this one.
 */
int nov_flet_load(nov_flet_table *t, const nov_store *store)
{
    nov_type ty;
    size_t i;

    if (t == NULL || store == NULL) {
        return 0;
    }
    memset(t, 0, sizeof(*t));
    if (nov_type_parse("flet", &ty) != NOV_OK) {
        return 0;
    }
    for (i = 0; i < store->ref_count; i++) {
        const nov_res_ref *ref = &store->refs[i];
        const nov_u8 *blob;
        nov_u32 len = 0;
        int slot = (int)ref->id - 128;

        if (!nov_type_eq(&ref->type, &ty) || slot < 0 ||
            slot >= NOV_FLET_MAX) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_flet_parse(&t->f[slot], ref->id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        t->loaded[slot] = 1;
        t->count++;
    }
    return t->count;
}

/*
 * Does LinkSyst let this fleet appear in this system?
 *
 * PE: FUN_00425280 — subset, the LinkSyst band test out of the fleet
 * spawner.
 */
int nov_flet_link(const nov_flet *f,
                  nov_i16 syst_id,
                  nov_i16 syst_govt,
                  const nov_govt_table *govts)
{
    int v;
    nov_i16 g;

    if (f == NULL) {
        return 0;
    }
    v = f->link_syst;
    if (v < 0) {
        return 1; /* any system */
    }
    if (v >= 128 && v <= 2175) {
        return syst_id == (nov_i16)v;
    }
    /*
     * An unbanded LinkSyst also matches the raw 0-based system INDEX,
     * with no range test: 004252ea compares the index parameter against
     * LinkSyst directly, before the 128-rebase arm above. So LinkSyst X
     * matches both system id X and system id X + 128.
     *
     * This is live data — 22 of the 128 shipped flëts carry a plain
     * LinkSyst (198 at 521, 210 and 238 at 376, 222 at 310, 243 and 244
     * at 315, and sixteen more), and with 545 systems spanning ids
     * 128-1127 every one of those values names a valid second system.
     */
    if (syst_id >= 128 && (int)(syst_id - 128) == v) {
        return 1;
    }
    /*
     * The four banded forms all name a government by (band base + 128),
     * and the last three are guarded on the system HAVING a government —
     * `-1 < sVar2` in FUN_00425280, the same guard përs LinkSyst carries.
     * The 20000 "anywhere but this government" band needs it most: 91 of
     * the shipped systems are independent, and without it every one of
     * them satisfies the test.
     */
    if (v >= 10000 && v <= 10255) {
        g = (nov_i16)(v - 10000 + 128);
        return syst_govt == g;
    }
    if (syst_govt < 0) {
        return 0;
    }
    if (v >= 15000 && v <= 15255) {
        g = (nov_i16)(v - 15000 + 128);
        return syst_govt == g || nov_govt_allied(govts, syst_govt, g);
    }
    if (v >= 20000 && v <= 20255) {
        g = (nov_i16)(v - 20000 + 128);
        return syst_govt != g;
    }
    if (v >= 25000 && v <= 25255) {
        g = (nov_i16)(v - 25000 + 128);
        return nov_govt_enemy(govts, syst_govt, g);
    }
    return 0;
}

/*
 * LinkSyst plus the AppearOn control-bit test.
 *
 * PE: FUN_00425280 — close, the PE reads a cached AppearOn result off the
 * fleet record rather than evaluating the expression here.
 */
int nov_flet_can_appear(const nov_flet *f,
                        nov_i16 syst_id,
                        nov_i16 syst_govt,
                        const nov_govt_table *govts,
                        const nov_bits *bits)
{
    if (f == NULL) {
        return 0;
    }
    if (!nov_flet_link(f, syst_id, syst_govt, govts)) {
        return 0;
    }
    /* Bible: a blank AppearOn is ignored. */
    if (f->appear_on[0] != '\0' && !nov_bits_eval(bits, f->appear_on)) {
        return 0;
    }
    return 1;
}

/*
 * Roll one fleet's roster: flagship first, then rand(Min..Max) of each
 * escort type.
 *
 * PE: FUN_004259b0 — subset, the roster; the PE also places the ships,
 * sets their government and rolls freighter cargo.
 */
int nov_flet_roster(const nov_flet *f,
                    nov_i16 *out,
                    int max_out,
                    int (*rnd)(int))
{
    int n = 0;
    int i;

    if (f == NULL || out == NULL || max_out < 1) {
        return 0;
    }
    out[n++] = f->lead_ship;
    for (i = 0; i < NOV_FLET_ESCORTS; i++) {
        int span = f->max[i] - f->min[i] + 1;
        int count = f->min[i];
        int draw;
        int k;

        if (span < 1) {
            span = 1;
        }
        /*
         * The PE takes an UNCONDITIONAL rnd(span) per slot — a disabled
         * slot has min/max zeroed, so span is 1 and the draw is 0, but
         * FUN_004683b0 still advances the Lehmer state. Skipping the draw
         * on disabled slots desynchronised the shared RNG stream after
         * about one slot in five (512 PE draws over the shipped flëts,
         * we took 408).
         */
        draw = rnd != NULL ? rnd(span) : 0;
        if (f->escort[i] < 128) {
            continue;
        }
        count += draw;
        for (k = 0; k < count && n < max_out; k++) {
            out[n++] = f->escort[i];
        }
    }
    return n;
}

/*
 * Pick a fleet that may appear here, or NULL.
 *
 * PE: FUN_00425280 — close, the PE rolls rand(256) once over the whole
 * table and gives up when that slot is not eligible; ours picks uniformly
 * among the eligible fleets.
 */
const nov_flet *nov_flet_pick(const nov_flet_table *t,
                              nov_i16 syst_id,
                              nov_i16 syst_govt,
                              const nov_govt_table *govts,
                              const nov_bits *bits,
                              int (*rnd)(int))
{
    int idx[NOV_FLET_MAX];
    int n = 0;
    int i;

    if (t == NULL) {
        return NULL;
    }
    for (i = 0; i < NOV_FLET_MAX; i++) {
        if (t->loaded[i] &&
            nov_flet_can_appear(&t->f[i], syst_id, syst_govt, govts, bits)) {
            idx[n++] = i;
        }
    }
    if (n < 1) {
        return NULL;
    }
    return &t->f[idx[(rnd != NULL) ? rnd(n) % n : 0]];
}

/*
 * Substitute a random digit for each '#'.
 *
 * The run matters. The FIRST '#' of a contiguous run rolls 1-9; only the
 * ones after it roll 0-9, so a number can never come out with a leading
 * zero. Any other character resets the run.
 *
 * PE: FUN_004259b0 — match, its rnd(9) + '1' / rnd(10) + '0' pair.
 */
void nov_flet_quote_digits(char *s, int (*rnd)(int))
{
    size_t i;
    int in_run = 0;

    if (s == NULL) {
        return;
    }
    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] != '#') {
            in_run = 0;
            continue;
        }
        if (in_run) {
            s[i] = (char)('0' + ((rnd != NULL) ? rnd(10) % 10 : 0));
        } else {
            s[i] = (char)('1' + ((rnd != NULL) ? rnd(9) % 9 : 0));
        }
        in_run = 1;
    }
}
