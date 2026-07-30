#include "nov_asteroid.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <stdio.h>
#include <string.h>

int nov_roid_parse(nov_roid *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < 8u) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }
    out->strength = nov_read_be16s(data + 0);
    out->spin_rate = nov_read_be16s(data + 2);
    out->yield_type = nov_read_be16s(data + 4);
    out->yield_qty = nov_read_be16s(data + 6);
    return NOV_OK;
}

void nov_asteroid_field_init(nov_asteroid_field *f)
{
    if (f == NULL) {
        return;
    }
    memset(f, 0, sizeof(*f));
}

void nov_asteroid_field_free(nov_asteroid_field *f)
{
    int i;

    if (f == NULL) {
        return;
    }
    for (i = 0; i < NOV_ROID_MAX; i++) {
        if (f->have_sprite[i]) {
            nov_sprite_free(&f->sprite[i]);
        }
    }
    memset(f, 0, sizeof(*f));
}

/* spïn 800 + type -> rlëD, exactly as PE 004ade5a loads them. */
static void load_sprite(nov_asteroid_field *f, const nov_store *store, int i)
{
    nov_type t_spin;
    nov_type t_rled;
    const nov_res_ref *sref;
    const nov_res_ref *rref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_i16 rled_id;

    if (nov_type_parse("spin", &t_spin) != NOV_OK ||
        nov_type_parse("rled", &t_rled) != NOV_OK) {
        return;
    }
    sref = nov_store_find(store, &t_spin,
                          (nov_i16)(NOV_ROID_SPIN_BASE + i));
    if (sref == NULL) {
        return;
    }
    blob = nov_store_data(store, sref, &len);
    if (blob == NULL || len < 8u) {
        return;
    }
    rled_id = nov_read_be16s(blob + 0);
    if (rled_id < 0) {
        return;
    }
    rref = nov_store_find(store, &t_rled, rled_id);
    if (rref == NULL) {
        return;
    }
    blob = nov_store_data(store, rref, &len);
    if (blob == NULL || nov_rle_decode(&f->sprite[i], blob, (size_t)len) !=
                            NOV_OK) {
        return;
    }
    f->have_sprite[i] = 1;
}

void nov_asteroid_field_enter(nov_asteroid_field *f,
                              const nov_store *store,
                              const nov_syst *syst)
{
    int i;

    if (f == NULL) {
        return;
    }
    nov_asteroid_field_free(f);
    if (syst != NULL) {
        f->want = syst->asteroids;
        f->ast_types = syst->ast_types;
        if (f->want < 0) {
            f->want = 0;
        }
        if (f->want > NOV_ROID_MAX) {
            f->want = NOV_ROID_MAX;
        }
    }
    if (store == NULL) {
        return;
    }
    for (i = 0; i < NOV_ROID_MAX; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;

        if (nov_type_parse("roid", &t) != NOV_OK) {
            return;
        }
        ref = nov_store_find(store, &t, (nov_i16)(NOV_ROID_FIRST_ID + i));
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_roid_parse(&f->types[i], (nov_i16)(NOV_ROID_FIRST_ID + i),
                           ref->name, blob, (size_t)len) != NOV_OK) {
            continue;
        }
        f->have_type[i] = 1;
        load_sprite(f, store, i);
    }
}

static int live_count(const nov_asteroid_field *f)
{
    int n = 0;
    int i;

    for (i = 0; i < NOV_ROID_MAX; i++) {
        if (f->rock[i].active) {
            n++;
        }
    }
    return n;
}

void nov_asteroid_spawn(nov_asteroid_field *f,
                        float player_x,
                        float player_y,
                        int view_w,
                        int view_h,
                        nov_roid_rnd rnd)
{
    int slot;
    int type = -1;
    int guard;
    nov_asteroid *a;

    if (f == NULL || rnd == NULL) {
        return;
    }
    /* PE bails when the system wants none, or names no asteroid types. */
    if (f->want < 1 || f->ast_types == 0u) {
        return;
    }
    if (live_count(f) >= f->want) {
        return;
    }
    for (slot = 0; slot < NOV_ROID_MAX; slot++) {
        if (!f->rock[slot].active) {
            break;
        }
    }
    if (slot >= NOV_ROID_MAX) {
        return;
    }
    /*
     * PE rejection-samples rand(16) until the drawn type's bit is set in
     * AstTypes. Guarded here only against a caller passing a mask whose
     * bits name types the scenario does not ship.
     */
    for (guard = 0; guard < 1000; guard++) {
        int k = rnd(NOV_ROID_MAX);

        if (k >= 0 && k < NOV_ROID_MAX &&
            (f->ast_types & (nov_u16)(1u << k)) != 0u && f->have_type[k]) {
            type = k;
            break;
        }
    }
    if (type < 0) {
        return;
    }

    a = &f->rock[slot];
    a->active = 1;
    a->type = type;
    /* Seeded in a screen-sized box around the player, widened by 128. */
    {
        int w = view_w + 0x80;
        int h = view_h;

        if (w < 1) {
            w = 1;
        }
        if (h < 1) {
            h = 1;
        }
        a->x = (float)rnd(w) + player_x - (float)w * 0.5f;
        a->y = (float)rnd(h) + player_y - (float)h * 0.5f;
    }
    a->vx = (float)(rnd(400) - 200) * 0.01f;
    a->vy = (float)(rnd(400) - 200) * 0.01f;
    a->frame = 0.0f;
    /* (rand(41) + 80) * SpinRate * 0.01, sign flipped half the time. */
    a->spin = (float)(rnd(0x29) + 0x50) *
              (float)f->types[type].spin_rate * 0.01f;
    if (rnd(2) == 0) {
        a->spin = -a->spin;
    }
    a->strength = f->types[type].strength;
}

void nov_asteroid_step(nov_asteroid_field *f, float dt)
{
    int i;

    if (f == NULL || dt <= 0.0f) {
        return;
    }
    for (i = 0; i < NOV_ROID_MAX; i++) {
        nov_asteroid *a = &f->rock[i];

        if (!a->active) {
            continue;
        }
        /* PE marks a destroyed rock with a strength below -31999. */
        if (a->strength < -31999) {
            a->active = 0;
            continue;
        }
        a->x += a->vx * dt;
        a->y += a->vy * dt;
        a->frame += a->spin * dt;
    }
}

int nov_asteroid_hit(nov_asteroid_field *f,
                     int slot,
                     int damage,
                     int *out_yield_type,
                     int *out_yield_qty,
                     nov_roid_rnd rnd)
{
    nov_asteroid *a;
    const nov_roid *r;
    int qty;

    if (f == NULL || slot < 0 || slot >= NOV_ROID_MAX) {
        return -1;
    }
    a = &f->rock[slot];
    if (!a->active) {
        return -1;
    }
    a->strength -= damage;
    if (a->strength > 0) {
        return -1;
    }
    a->active = 0;
    r = &f->types[a->type];
    qty = r->yield_qty;
    if (qty > 0 && rnd != NULL) {
        /* Bible: "approximately that number ... (+/- 50%)". */
        int span = qty;
        int half = qty / 2;

        qty = qty - half + rnd(span > 0 ? span + 1 : 1);
    }
    if (out_yield_type != NULL) {
        *out_yield_type = r->yield_qty > 0 ? r->yield_type : -1;
    }
    if (out_yield_qty != NULL) {
        *out_yield_qty = r->yield_qty > 0 ? qty : 0;
    }
    return slot;
}

int nov_asteroid_find(const nov_asteroid_field *f,
                      float x,
                      float y,
                      float radius)
{
    int best = -1;
    float best_d2 = 0.0f;
    int i;

    if (f == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_ROID_MAX; i++) {
        float dx;
        float dy;
        float d2;

        if (!f->rock[i].active) {
            continue;
        }
        dx = f->rock[i].x - x;
        dy = f->rock[i].y - y;
        d2 = dx * dx + dy * dy;
        if (d2 > radius * radius) {
            continue;
        }
        if (best < 0 || d2 < best_d2) {
            best = i;
            best_d2 = d2;
        }
    }
    return best;
}
