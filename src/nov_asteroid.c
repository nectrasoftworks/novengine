#include "nov_asteroid.h"

#include "nov_endian.h"
#include "nov_rmap.h"
#include "nov_ship.h" /* NOV_TICK_HZ */

#include <stdio.h>
#include <string.h>

/*
 * One röid record, with the loader's own clamps.
 *
 * PE: FUN_004bd3c0 [resource loader] — subset, its röid block: Strength
 * forced to >= 1, the YieldType/YieldQty pair cleared together, FragType
 * accepted as either a röid id or a bare index, and ExplodeType range-
 * checked like a wëap's.
 */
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
    /* PE: a strength below 1 would make the rock unkillable; forced to 1. */
    if (out->strength < 1) {
        out->strength = 1;
    }
    out->spin_rate = nov_read_be16s(data + 2);
    out->yield_type = nov_read_be16s(data + 4);
    out->yield_qty = nov_read_be16s(data + 6);
    /* PE clears the pair together, quantity first, then the type range. */
    if (out->yield_qty < 0) {
        out->yield_qty = 0;
        out->yield_type = -1;
    }
    /*
     * Bible: "0-5 this type of standard cargo, 1000-1127 this type of jünk".
     * The PE's accepted range is 0..6 and 1000..1127 — one wider than the
     * Bible on the commodity side.
     */
    if (out->yield_type < 0 ||
        (out->yield_type > 6 && out->yield_type < 1000) ||
        out->yield_type > 1127) {
        out->yield_type = -1;
        out->yield_qty = 0;
    }
    out->frag_type[0] = -1;
    out->frag_type[1] = -1;
    out->explode_type = -1;
    if (size >= 0x18u) {
        int k;

        out->part_count = nov_read_be16s(data + 0x08);
        if (out->part_count < 0) {
            out->part_count = 0;
        }
        out->part_color = nov_read_be32(data + 0x0a) & 0x00ffffffu;
        for (k = 0; k < 2; k++) {
            nov_i16 ft = nov_read_be16s(data + 0x0e + (size_t)k * 2u);

            /*
             * FragType is authored as a röid id (128-143) but the PE also
             * accepts a bare 0..15 index; anything else means "no
             * sub-asteroids". Stored here as the 0-based type index.
             */
            if (ft >= 128 && ft <= 143) {
                ft = (nov_i16)(ft - 128);
            } else if (ft < 0 || ft > 15) {
                ft = -1;
            }
            out->frag_type[k] = ft;
        }
        out->frag_count = nov_read_be16s(data + 0x12);
        if (out->frag_count < 0) {
            out->frag_count = 0;
        }
        out->explode_type = nov_read_be16s(data + 0x14);
        /* Same shape as wëap ExplodeType: 0-63, or 1000-1063 for a spread. */
        if (out->explode_type < 0 ||
            (out->explode_type > 63 && out->explode_type < 1000) ||
            out->explode_type > 1063) {
            out->explode_type = -1;
        }
        out->mass = nov_read_be16s(data + 0x16);
    }
    return NOV_OK;
}

/* PE: none — the PE's field is a fixed 16-slot global, DAT_005912d8. */
void nov_asteroid_field_init(nov_asteroid_field *f)
{
    if (f == NULL) {
        return;
    }
    memset(f, 0, sizeof(*f));
}

/* PE: none — drops the decoded art; the PE's sprites live for the process. */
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

/*
 * spïn 800 + type -> rlëD, exactly as PE 004ade5a loads them.
 *
 * PE: 004ade5a [asteroid spïn load, inside FUN_004ad960] — match.
 */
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

/*
 * Adopt a system: load the röid table and take its Asteroids count and
 * AstTypes mask.
 *
 * PE: none — the PE loads röid once at startup (inside FUN_004bd3c0) and
 * reads sÿst +0x94 / +0x1f4 straight from the system record each time it
 * spawns (FUN_00421830); nothing collects them per entry.
 */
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

/* PE: none — the PE counts the active flags inline in FUN_00421830. */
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

/*
 * Top the field up to the system's Asteroids count, one rock per call.
 *
 * The PE splits this in two: FUN_004216b0 is the FILL — it reads the
 * sÿst Asteroids count (syst+0x94) and calls the spawner that many
 * times on system entry, with the "no asteroids here" flag set when the
 * count is zero — and FUN_00421830 is the per-rock spawner it calls.
 * Our one function called repeatedly is both halves.
 *
 * PE: FUN_00421830 [AsteroidSpawn] — match; FUN_004216b0 is the fill
 * loop over this.
 */
void nov_asteroid_spawn(nov_asteroid_field *f,
                        float player_x,
                        float player_y,
                        int view_w,
                        int view_h,
                        nov_roid_rnd rnd,
                        int edge)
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
    /*
     * Two seeding arms (PE FUN_00421830): the initial fill (param 0)
     * scatters in a screen box around the player; the per-frame top-up
     * (param 1, FrameSimUpdate) enters at the VIEW EDGE so replacement
     * rocks drift IN rather than popping into the middle of the screen.
     * #51.
     */
    {
        int w = view_w + 0x80;
        int h = view_h;

        if (w < 1) {
            w = 1;
        }
        if (h < 1) {
            h = 1;
        }
        if (edge) {
            /* On a random edge, just outside the box. */
            int side = rnd(4);

            if (side == 0) { /* left */
                a->x = player_x - (float)w * 0.5f;
                a->y = (float)rnd(h) + player_y - (float)h * 0.5f;
            } else if (side == 1) { /* right */
                a->x = player_x + (float)w * 0.5f;
                a->y = (float)rnd(h) + player_y - (float)h * 0.5f;
            } else if (side == 2) { /* top */
                a->x = (float)rnd(w) + player_x - (float)w * 0.5f;
                a->y = player_y - (float)h * 0.5f;
            } else { /* bottom */
                a->x = (float)rnd(w) + player_x - (float)w * 0.5f;
                a->y = player_y + (float)h * 0.5f;
            }
        } else {
            a->x = (float)rnd(w) + player_x - (float)w * 0.5f;
            a->y = (float)rnd(h) + player_y - (float)h * 0.5f;
        }
    }
    a->vx = (float)(rnd(400) - 200) * 0.01f;
    a->vy = (float)(rnd(400) - 200) * 0.01f;
    /*
     * The animation frame is SEEDED RANDOMLY, exactly as spawn_frag
     * already does it — FUN_00421830 rolls rnd(frameCount) into the
     * frame slot at +0x14. Starting every rock at 0 made a freshly
     * filled field tumble in visible lockstep.
     */
    a->frame = (f->have_sprite[type] && f->sprite[type].frame_count > 0)
                   ? (float)rnd(f->sprite[type].frame_count)
                   : 0.0f;
    /*
     * (rand(41) + 80) * SpinRate * 0.01 * 0.01, sign flipped half the
     * time. The PE applies 0.01 twice — once in the röid loader when it
     * stores SpinRate as a float, once here — which is what makes the
     * Bible's "a value of 100 is 30 frames per second" come out right:
     * 100 * 1.0 * 0.01 = one sprite frame per game frame.
     */
    a->spin = (float)(rnd(0x29) + 0x50) *
              ((float)f->types[type].spin_rate * 0.01f) * 0.01f;
    if (rnd(2) == 0) {
        a->spin = -a->spin;
    }
    a->strength = f->types[type].strength;
}

/*
 * Integrate drift and spin; retire anything already destroyed.
 *
 * PE: FUN_00436910 [AsteroidUpdate] — close, the PE integrates in frames
 * and we integrate in seconds, hence the NOV_TICK_HZ conversion.
 */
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
        /*
         * Velocity and spin are stored in the PE's per-frame units (its
         * update multiplies both by the frame delta, which is 1 for a
         * normal frame). Ours is real seconds, so the conversion is
         * x NOV_TICK_HZ — without it a rock drifts 0.03 px/s and looks
         * nailed to the sky.
         */
        a->x += a->vx * dt * NOV_TICK_HZ;
        a->y += a->vy * dt * NOV_TICK_HZ;
        a->frame += a->spin * dt * NOV_TICK_HZ;
        /*
         * The PE wraps the frame in the step, both ways — spin is
         * sign-flipped by rnd(2) at spawn, so half of all rocks count
         * down:
         *
         *   if (frame < 0.0f)          frame += frameCount;
         *   if (frameCount <= frame)   frame -= frameCount;
         *
         * The renderer already folds a negative index back, so nothing
         * was visibly wrong; without this the stored value simply walks
         * off in one direction for as long as the rock lives.
         */
        if (a->type >= 0 && a->type < NOV_ROID_MAX &&
            f->have_sprite[a->type] && f->sprite[a->type].frame_count > 0) {
            float fc = (float)f->sprite[a->type].frame_count;

            if (a->frame < 0.0f) {
                a->frame += fc;
            }
            if (a->frame >= fc) {
                a->frame -= fc;
            }
        }
    }
}

/*
 * Place one sub-asteroid at (x,y) — PE 00421e60. Same shape as the ambient
 * spawn but seeded on the parent's position and with half its velocity
 * spread. Silently does nothing when all 16 slots are busy, exactly as the
 * PE does.
 *
 * PE: FUN_00421e60 [sub-asteroid spawn] — match.
 */
static void spawn_frag(nov_asteroid_field *f,
                       int type,
                       float x,
                       float y,
                       nov_roid_rnd rnd)
{
    int i;

    if (type < 0 || type >= NOV_ROID_MAX || !f->have_type[type]) {
        return;
    }
    for (i = 0; i < NOV_ROID_MAX; i++) {
        nov_asteroid *a = &f->rock[i];

        if (a->active) {
            continue;
        }
        a->active = 1;
        a->type = type;
        a->x = x;
        a->y = y;
        a->vx = (float)(rnd(200) - 100) * 0.01f;
        a->vy = (float)(rnd(200) - 100) * 0.01f;
        a->frame = f->have_sprite[type] && f->sprite[type].frame_count > 0
                       ? (float)rnd(f->sprite[type].frame_count)
                       : 0.0f;
        a->spin = (float)(rnd(0x29) + 0x50) *
                  ((float)f->types[type].spin_rate * 0.01f) * 0.01f;
        if (rnd(2) == 0) {
            a->spin = -a->spin;
        }
        a->strength = f->types[type].strength;
        return;
    }
}

/*
 * Damage a rock; on destruction report its debris and place the
 * sub-asteroids.
 *
 * PE: FUN_00462550 [AsteroidDestroy] — match, the four steps in order:
 * resource boxes, particles, explosion, sub-asteroids.
 */
int nov_asteroid_hit(nov_asteroid_field *f,
                     int slot,
                     int damage,
                     nov_roid_debris *out,
                     nov_roid_rnd rnd)
{
    nov_asteroid *a;
    const nov_roid *r;
    nov_roid_debris d;
    float px;
    float py;
    int type;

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
    type = a->type;
    px = a->x;
    py = a->y;
    r = &f->types[type];

    memset(&d, 0, sizeof(d));
    d.yield_type = -1;
    d.explode_type = -1;
    d.x = px;
    d.y = py;

    /* 1. Resource boxes. */
    if (r->yield_qty > 0) {
        int roll = (rnd != NULL) ? rnd(0x65) : 50;

        d.yield_type = r->yield_type;
        /*
         * TRUNCATED: the PE is `(rnd(101) + 50) * YieldQty * 0.01`
         * (0x00575738) through the x87 truncate idiom, not rounded.
         */
        d.yield_qty = (int)(((long)r->yield_qty * (roll + 50)) / 100);
        d.box_size = (type >> 2) + 1;
    }
    /* 2. Particles. */
    d.part_count = r->part_count;
    d.part_color = r->part_color;
    /* 3. Explosion. */
    d.explode_type = r->explode_type;

    /*
     * 4. Sub-asteroids: rnd(FragCount) + FragCount/2 — the halving
     * FLOORS, `(n + 1 - (n < 0x80000000)) >> 1` being Ghidra's rendering
     * of the signed halve, which for a positive count is `n >> 1`.
     * Each fragment is FragType1 or FragType2, chosen at random when
     * both are set.
     *
     * The parent slot is freed LAST, not first: `*(param_1 + 8) = 0` is
     * the second-to-last statement of FUN_00462550, after the loop. With
     * all sixteen slots busy the original therefore spawns no fragments
     * at all, where freeing first always let one take the slot the
     * destroyed rock had just vacated.
     */
    if (r->frag_count > 0 &&
        (r->frag_type[0] >= 0 || r->frag_type[1] >= 0)) {
        int n = (rnd != NULL ? rnd(r->frag_count) : 0) + r->frag_count / 2;
        int k;

        for (k = 0; k < n; k++) {
            int ft;

            if (r->frag_type[0] >= 0 && r->frag_type[1] >= 0) {
                ft = r->frag_type[(rnd != NULL) ? rnd(2) : 0];
            } else {
                ft = (r->frag_type[0] >= 0) ? r->frag_type[0]
                                            : r->frag_type[1];
            }
            spawn_frag(f, ft, px, py, rnd);
            d.frag_count++;
        }
    }
    /* Only now is the parent's slot released. */
    a->active = 0;

    if (out != NULL) {
        *out = d;
    }
    return slot;
}

/*
 * Nearest live rock within a radius.
 *
 * PE: none — the PE tests shots against asteroids inside its shot handler
 * (FUN_00435830); there is no nearest-rock query.
 */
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
