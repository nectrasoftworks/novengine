#include "nov_rank.h"

#include "nov_endian.h"
#include "nov_legal.h"
#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int slot_of(nov_i16 id)
{
    int s = (int)id - NOV_RANK_FIRST_ID;

    return (s >= 0 && s < NOV_RANK_MAX) ? s : -1;
}

static void copy_field(char *dst, size_t dst_sz, const nov_u8 *src, size_t n)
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

int nov_rank_parse(nov_rank *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < (size_t)NOV_RANK_SIZE) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    if (name != NULL) {
        const char *semi;

        snprintf(out->name, sizeof(out->name), "%s", name);
        /* PE strips a ';' comment from the resource name. */
        semi = strchr(out->name, ';');
        if (semi != NULL) {
            out->name[semi - out->name] = '\0';
        }
    }
    out->weight = nov_read_be16s(data + 0x00);
    /*
     * AffilGovt is 128-based on disk and stays that way: our govt table is
     * indexed by the raw id (nov_govt_get) and sÿst/spöb governments are
     * raw too, so rebasing as PE does — its runtime tables ARE rebased —
     * would compare 0-based ids against 128-based ones and match nothing.
     */
    {
        nov_i16 g = nov_read_be16s(data + 0x02);

        out->govt = (g < 128) ? (nov_i16)-1 : g;
    }
    /* PE 004c60f7 rewrites any PriceMod below 1 to 100, so 0 is "unchanged". */
    out->price_mod = nov_read_be16s(data + 0x04);
    if (out->price_mod < 1) {
        out->price_mod = 100;
    }
    out->salary = (nov_i32)nov_read_be32(data + 0x06);
    out->salary_cap = (nov_i32)nov_read_be32(data + 0x0a);
    out->contribute_lo = nov_read_be32(data + 0x0e);
    out->contribute_hi = nov_read_be32(data + 0x12);
    out->flags = nov_read_be16(data + 0x16);
    copy_field(out->conv_name, sizeof(out->conv_name), data + 0x18, 64);
    copy_field(out->short_name, sizeof(out->short_name), data + 0x58, 64);
    return NOV_OK;
}

void nov_rank_table_init(nov_rank_table *t)
{
    if (t == NULL) {
        return;
    }
    memset(t, 0, sizeof(*t));
}

int nov_rank_table_load(nov_rank_table *t, const nov_store *store)
{
    nov_type ty;
    size_t i;

    if (t == NULL || store == NULL) {
        return 0;
    }
    nov_rank_table_init(t);
    if (nov_type_parse("rank", &ty) != NOV_OK) {
        return 0;
    }
    for (i = 0; i < store->ref_count; i++) {
        const nov_res_ref *r = &store->refs[i];
        const nov_u8 *blob;
        nov_u32 len = 0;
        int s;

        if (!nov_type_eq(&r->type, &ty)) {
            continue;
        }
        s = slot_of(r->id);
        if (s < 0) {
            continue;
        }
        blob = nov_store_data(store, r, &len);
        if (blob == NULL ||
            nov_rank_parse(&t->rank[s], r->id, r->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        t->loaded[s] = 1;
        t->count++;
    }
    return t->count;
}

const nov_rank *nov_rank_get(const nov_rank_table *t, nov_i16 id)
{
    int s;

    if (t == NULL) {
        return NULL;
    }
    s = slot_of(id);
    if (s < 0 || !t->loaded[s]) {
        return NULL;
    }
    return &t->rank[s];
}

int nov_rank_is_active(const nov_rank_table *t, nov_i16 id)
{
    int s;

    if (t == NULL) {
        return 0;
    }
    s = slot_of(id);
    return (s >= 0 && t->loaded[s] && t->active[s]) ? 1 : 0;
}

/*
 * The four sweeps share this shape: walk every slot, clear the ones that are
 * active, loaded, of the same government and not permanent. `skip_self` is
 * the PE's `slot != self` guard, present on the activate paths only (on the
 * deactivate paths self already fails the active test). `lower_only` adds
 * the Weight comparison used by 0x0010 / 0x0020.
 */
static void sweep_same_govt(nov_rank_table *t,
                            int self,
                            int skip_self,
                            int lower_only)
{
    int i;

    for (i = 0; i < NOV_RANK_MAX; i++) {
        if (!t->loaded[i] || !t->active[i]) {
            continue;
        }
        if (skip_self && i == self) {
            continue;
        }
        if (t->rank[i].govt != t->rank[self].govt) {
            continue;
        }
        if ((t->rank[i].flags & NOV_RANK_F_PERMANENT) != 0u) {
            continue;
        }
        if (lower_only && !(t->rank[i].weight < t->rank[self].weight)) {
            continue;
        }
        t->active[i] = 0;
    }
}

void nov_rank_activate(nov_rank_table *t, nov_i16 id)
{
    int s;

    if (t == NULL) {
        return;
    }
    s = slot_of(id);
    if (s < 0 || !t->loaded[s]) {
        return;
    }
    /* The sweeps run on the inactive -> active transition only. */
    if (t->active[s]) {
        return;
    }
    t->active[s] = 1;
    if ((t->rank[s].flags & NOV_RANK_F_DEACT_SAME_ON) != 0u) {
        sweep_same_govt(t, s, 1, 0);
    }
    if ((t->rank[s].flags & NOV_RANK_F_DEACT_LOWER_ON) != 0u) {
        sweep_same_govt(t, s, 1, 1);
    }
}

void nov_rank_deactivate(nov_rank_table *t, nov_i16 id)
{
    int s;

    if (t == NULL) {
        return;
    }
    s = slot_of(id);
    if (s < 0 || !t->loaded[s]) {
        return;
    }
    if (!t->active[s]) {
        return;
    }
    /*
     * An explicit Lxxx clears even a permanent rank; only the implicit
     * sweeps honour 0x0008.
     */
    t->active[s] = 0;
    if ((t->rank[s].flags & NOV_RANK_F_DEACT_SAME_OFF) != 0u) {
        sweep_same_govt(t, s, 0, 0);
    }
    if ((t->rank[s].flags & NOV_RANK_F_DEACT_LOWER_OFF) != 0u) {
        sweep_same_govt(t, s, 0, 1);
    }
}

void nov_rank_on_crime(nov_rank_table *t,
                       int crime,
                       int from_mission,
                       int victim_no_record)
{
    int i;

    if (t == NULL) {
        return;
    }
    /*
     * PE 00466fc0 returns early for a government that keeps no legal record,
     * and only revokes when the crime is not attached to a mission.
     */
    if (victim_no_record || from_mission) {
        return;
    }
    for (i = 0; i < NOV_RANK_MAX; i++) {
        nov_u16 f;

        if (!t->loaded[i] || !t->active[i]) {
            continue;
        }
        f = t->rank[i].flags;
        if ((f & NOV_RANK_F_REVOKE_ANY_CRIME) != 0u) {
            t->active[i] = 0;
            continue;
        }
        /* 0x0004 is narrower: only disabling (1) or destroying (3). */
        if ((f & NOV_RANK_F_REVOKE_AFFIL) != 0u &&
            (crime == NOV_CRIME_DISABLE || crime == NOV_CRIME_KILL)) {
            t->active[i] = 0;
        }
    }
}

float nov_rank_price_mult(const nov_rank_table *t,
                          const nov_govt_table *govts,
                          nov_i16 spob_govt)
{
    float mult = 1.0f;
    int i;

    if (t == NULL || spob_govt < 0) {
        return 1.0f;
    }
    for (i = 0; i < NOV_RANK_MAX; i++) {
        if (!t->loaded[i] || !t->active[i] || t->rank[i].govt < 0) {
            continue;
        }
        if (!nov_govt_allied(govts, spob_govt, t->rank[i].govt)) {
            continue;
        }
        /* Ranks stack multiplicatively: two 50% ranks give 25%. */
        mult *= (float)t->rank[i].price_mod * 0.01f;
    }
    return mult;
}

nov_i32 nov_rank_adjust_price(nov_i32 base,
                              float mult,
                              int item_tech,
                              int spob_tech)
{
    float p;
    nov_i32 v;

    if (base <= 0) {
        return 0;
    }
    p = (float)base;
    /*
     * Low-tech goods are cheaper at a high-tech port: 3% off per tech level
     * of difference, but only below tech 6 and only above 99 credits.
     */
    if (item_tech < 6 && spob_tech < 6 && item_tech < spob_tech && base > 99) {
        p = floorf((float)base *
                       (float)(100 - 3 * (spob_tech - item_tech)) * 0.01f +
                   0.5f);
    }
    v = (nov_i32)floorf(p * mult + 0.5f);
    /* Round to a presentable number, exactly as the PE does. */
    if (v > 100000) {
        v = (v / 1000) * 1000;
    } else if (v > 10000) {
        v = (v / 100) * 100;
    } else if (v > 100) {
        v = (v / 10) * 10;
    }
    if (v < 1) {
        v = 1;
    }
    return v;
}

nov_i32 nov_rank_daily_salary(const nov_rank_table *t, nov_i32 credits)
{
    nov_i32 total = 0;
    int i;

    if (t == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_RANK_MAX; i++) {
        const nov_rank *r = &t->rank[i];

        if (!t->loaded[i] || !t->active[i] || r->salary == 0) {
            continue;
        }
        /*
         * PE tests credits BEFORE the payment with a strict <, and a cap
         * below 1 means uncapped. There is no government or location test:
         * salary accrues wherever the player is.
         */
        if (credits < r->salary_cap || r->salary_cap < 1) {
            credits += r->salary;
            total += r->salary;
            if (credits < 0) {
                total -= credits; /* the PE floors credits at zero */
                credits = 0;
            }
        }
    }
    return total;
}

int nov_rank_grants(const nov_rank_table *t,
                    const nov_govt_table *govts,
                    nov_i16 govt,
                    nov_u16 flag)
{
    int i;

    if (t == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_RANK_MAX; i++) {
        if (!t->loaded[i] || !t->active[i]) {
            continue;
        }
        if ((t->rank[i].flags & flag) == 0u) {
            continue;
        }
        if (t->rank[i].govt < 0) {
            continue;
        }
        /* PE spreads these to allied governments, not just the same one. */
        if (govt == t->rank[i].govt ||
            nov_govt_allied(govts, govt, t->rank[i].govt)) {
            return 1;
        }
    }
    return 0;
}
