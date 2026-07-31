#include "nov_world.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* Large enough for Sol wormhole at x=10000 with margin. */
#define NOV_DEFAULT_WORLD 24000.0f

void nov_world_init(nov_world *w)
{
    if (w == NULL) {
        return;
    }
    memset(w, 0, sizeof(*w));
    w->width = NOV_DEFAULT_WORLD;
    w->height = NOV_DEFAULT_WORLD;
    w->origin_x = NOV_DEFAULT_WORLD * 0.5f;
    w->origin_y = NOV_DEFAULT_WORLD * 0.5f;
}

void nov_world_clear(nov_world *w)
{
    int i;
    if (w == NULL) {
        return;
    }
    for (i = 0; i < w->stellar_count; i++) {
        nov_sprite_free(&w->stellars[i].sprite);
    }
    nov_world_init(w);
}

/*
 * spob Type N → spin 1000+N:
 *   i16 spritesID, maskID, xSize, ySize, … (12 bytes typical)
 */
static int load_stellar_sprite(nov_stellar *st, const nov_store *store)
{
    nov_type t_spin;
    nov_type t_rled;
    nov_type t_rle8;
    nov_i16 spin_id;
    nov_i16 rled_id;
    nov_i16 xsz = 0;
    nov_i16 ysz = 0;
    const nov_res_ref *sref;
    const nov_res_ref *rref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    st->has_sprite = 0;
    st->disp_w = 0;
    st->disp_h = 0;
    nov_sprite_free(&st->sprite);
    memset(&st->sprite, 0, sizeof(st->sprite));

    if (st->spob.graphics < 0 || st->spob.graphics > 255) {
        return NOV_OK;
    }
    spin_id = (nov_i16)(NOV_STELLAR_SPIN_BASE + st->spob.graphics);
    (void)nov_type_parse("spin", &t_spin);
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);

    sref = nov_store_find(store, &t_spin, spin_id);
    if (sref == NULL) {
        return NOV_OK;
    }
    blob = nov_store_data(store, sref, &len);
    if (blob == NULL || len < 8u) {
        return NOV_OK;
    }
    rled_id = nov_read_be16s(blob + 0);
    xsz = nov_read_be16s(blob + 4);
    ysz = nov_read_be16s(blob + 6);
    if (rled_id < 0) {
        return NOV_OK;
    }

    rref = nov_store_find(store, &t_rled, rled_id);
    if (rref == NULL) {
        rref = nov_store_find(store, &t_rle8, rled_id);
    }
    if (rref == NULL) {
        return NOV_OK;
    }
    blob = nov_store_data(store, rref, &len);
    if (blob == NULL) {
        return NOV_OK;
    }
    if (nov_rle_decode(&st->sprite, blob, (size_t)len) != NOV_OK) {
        return NOV_OK;
    }
    st->has_sprite = 1;
    st->disp_w = xsz > 0 ? (int)xsz : st->sprite.width;
    st->disp_h = ysz > 0 ? (int)ysz : st->sprite.height;
    st->frame = 0;
    st->anim_t = 0.0f;
    /*
     * spob AnimDelay is in 30ths of a second (Bible). Default 1 if unset.
     * Field is after flags2 in EVNEW — optional; use 1/30s if multi-frame.
     */
    st->anim_delay = st->sprite.frame_count > 1 ? (1.0f / 30.0f) : 0.0f;
    return NOV_OK;
}

static float stellar_land_radius(const nov_spob *s, int disp_w, int disp_h)
{
    float size;
    (void)s;
    /*
     * PE TryLandOrDock: radius = StellarSpriteWidth x 1.75, rounded.
     * SpriteWidth (00462390) yields the sprite's bounds width, 32 when
     * the frame index is out of range, and StellarSpriteWidth
     * (00462410) yields 150 when the stellar has no sprite at all.
     * PE applies no floor to the result.
     */
    size = (float)(disp_w > 0 ? disp_w : (disp_h > 0 ? disp_h : 0));
    if (size <= 0.0f) {
        size = NOV_LAND_WIDTH_NO_SPRITE;
    }
    return (float)(int)(size * NOV_LAND_RADIUS_SCALE + 0.5f);
}

static int speed_ok(float vx, float vy, float vmax_cs)
{
    float vmax = (vmax_cs > 0.0f) ? vmax_cs : NOV_LAND_VMAX_CS;
    float avx = (vx < 0.0f) ? -vx : vx;
    float avy = (vy < 0.0f) ? -vy : vy;
    return avx <= vmax && avy <= vmax;
}

static int in_aabb(float x, float y, const nov_stellar *st, float half)
{
    float dx = x - st->wx;
    float dy = y - st->wy;
    float adx = (dx < 0.0f) ? -dx : dx;
    float ady = (dy < 0.0f) ? -dy : dy;
    return adx < half && ady < half;
}

int nov_world_load_system(nov_world *w, const nov_store *store, nov_i16 syst_id)
{
    nov_type t_syst;
    nov_type t_spob;
    const nov_res_ref *sref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_syst syst;
    int i;
    int n = 0;

    if (w == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }

    (void)nov_type_parse("syst", &t_syst);
    (void)nov_type_parse("spob", &t_spob);

    sref = nov_store_find(store, &t_syst, syst_id);
    if (sref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, sref, &len);
    if (blob == NULL ||
        nov_syst_parse(&syst, syst_id, sref->name, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    nov_world_clear(w);
    w->width = NOV_DEFAULT_WORLD;
    w->height = NOV_DEFAULT_WORLD;
    w->origin_x = NOV_DEFAULT_WORLD * 0.5f;
    w->origin_y = NOV_DEFAULT_WORLD * 0.5f;
    w->syst = syst;

    for (i = 0; i < NOV_SYST_MAX_STELLARS && n < NOV_WORLD_MAX_STELLARS; i++) {
        nov_i16 sid = syst.stellars[i];
        const nov_res_ref *pref;
        nov_spob spob;
        nov_stellar *st;

        if (sid <= 0) {
            continue;
        }
        pref = nov_store_find(store, &t_spob, sid);
        if (pref == NULL) {
            fprintf(stderr, "nov: warning: system %d missing spöb %d\n",
                    (int)syst_id, (int)sid);
            continue;
        }
        blob = nov_store_data(store, pref, &len);
        if (blob == NULL ||
            nov_spob_parse(&spob, sid, pref->name, blob, (size_t)len) != NOV_OK) {
            continue;
        }

        st = &w->stellars[n];
        memset(st, 0, sizeof(*st));
        st->spob = spob;
        st->wx = w->origin_x + (float)spob.x_pos;
        st->wy = w->origin_y + (float)spob.y_pos;
        st->valid = 1;
        (void)load_stellar_sprite(st, store);
        st->radius = stellar_land_radius(&spob, st->disp_w, st->disp_h);
        /* PE seeds current armour from Strength (runtime +0x3c <- +0x40). */
        st->armour = spob.strength;
        st->destroyed = 0;
        st->regen_left = 0.0f;
        nov_dom_init(&st->dom, &spob);
        /* Bible Flags2 0x0040: "Stellar starts the game destroyed". */
        if ((spob.flags2 & NOV_SPOB2_START_DEAD) != 0u && spob.strength > 0) {
            st->destroyed = 1;
            st->armour = -1;
            st->regen_left = (float)spob.dead_time;
        }
        n++;
    }
    w->stellar_count = n;

    if (n == 0) {
        return NOV_ERR_NOTFOUND;
    }

    printf("System %d \"%s\": %d stellar(s)", (int)syst.id, syst.name, n);
    for (i = 0; i < n; i++) {
        const nov_stellar *st = &w->stellars[i];
        printf("\n  %s (#%d) at (%.0f,%.0f) r=%.0f gfx=%d spin=%d "
               "%dx%d×%d%s%s%s",
               st->spob.name, (int)st->spob.id, (double)st->wx, (double)st->wy,
               (double)st->radius, (int)st->spob.graphics,
               NOV_STELLAR_SPIN_BASE + (int)st->spob.graphics, st->disp_w,
               st->disp_h, st->has_sprite ? st->sprite.frame_count : 0,
               st->has_sprite ? "" : " [no art]",
               nov_spob_can_land(&st->spob) ? " [land]" : "",
               (st->spob.flags1 & NOV_SPOB_STATION) ? " [station]" : "");
    }
    printf("\n");
    return NOV_OK;
}

void nov_world_step(nov_world *w, float dt)
{
    int i;
    if (w == NULL || dt <= 0.0f) {
        return;
    }
    for (i = 0; i < w->stellar_count; i++) {
        nov_stellar *st = &w->stellars[i];
        if (!st->valid || !st->has_sprite || st->sprite.frame_count <= 1) {
            continue;
        }
        st->anim_t += dt;
        if (st->anim_delay > 0.0f && st->anim_t >= st->anim_delay) {
            int steps = (int)(st->anim_t / st->anim_delay);
            st->anim_t -= (float)steps * st->anim_delay;
            st->frame = (st->frame + steps) % st->sprite.frame_count;
        }
    }
}

const nov_stellar *nov_world_nearest(const nov_world *w,
                                     float x,
                                     float y,
                                     float *out_dist)
{
    const nov_stellar *best = NULL;
    float best_d = 0.0f;
    int i;

    if (w == NULL) {
        return NULL;
    }
    for (i = 0; i < w->stellar_count; i++) {
        const nov_stellar *st = &w->stellars[i];
        float dx;
        float dy;
        float d;
        if (!st->valid) {
            continue;
        }
        dx = x - st->wx;
        dy = y - st->wy;
        d = sqrtf(dx * dx + dy * dy);
        if (best == NULL || d < best_d) {
            best = st;
            best_d = d;
        }
    }
    if (out_dist != NULL && best != NULL) {
        *out_dist = best_d;
    }
    return best;
}

const nov_stellar *nov_world_land_target(const nov_world *w,
                                         float x,
                                         float y,
                                         float vx,
                                         float vy,
                                         float vmax_cs)
{
    int i;
    if (w == NULL || !speed_ok(vx, vy, vmax_cs)) {
        return NULL;
    }
    for (i = 0; i < w->stellar_count; i++) {
        const nov_stellar *st = &w->stellars[i];
        if (!st->valid || !nov_spob_can_land(&st->spob)) {
            continue;
        }
        if (in_aabb(x, y, st, st->radius)) {
            return st;
        }
    }
    return NULL;
}

const nov_stellar *nov_world_approach_target(const nov_world *w,
                                             float x,
                                             float y,
                                             float vx,
                                             float vy,
                                             float vmax_cs)
{
    int i;
    if (w == NULL || !speed_ok(vx, vy, vmax_cs)) {
        return NULL;
    }
    for (i = 0; i < w->stellar_count; i++) {
        const nov_stellar *st = &w->stellars[i];
        float near_r;
        if (!st->valid || !nov_spob_can_land(&st->spob)) {
            continue;
        }
        near_r = st->radius > NOV_LAND_NEAR_R ? st->radius : NOV_LAND_NEAR_R;
        if (in_aabb(x, y, st, near_r)) {
            return st;
        }
    }
    return NULL;
}

const nov_stellar *nov_world_transit_target(const nov_world *w,
                                            float x,
                                            float y,
                                            float vx,
                                            float vy,
                                            float vmax_cs)
{
    int i;
    if (w == NULL || !speed_ok(vx, vy, vmax_cs)) {
        return NULL;
    }
    for (i = 0; i < w->stellar_count; i++) {
        const nov_stellar *st = &w->stellars[i];
        if (!st->valid || !nov_spob_is_transit(&st->spob)) {
            continue;
        }
        if (in_aabb(x, y, st, st->radius)) {
            return st;
        }
    }
    return NULL;
}

const nov_stellar *nov_world_land_update(nov_world *w,
                                         float x,
                                         float y,
                                         float vx,
                                         float vy,
                                         float dt,
                                         float *io_dwell_s)
{
    const nov_stellar *in_box;
    float dwell = 0.0f;

    if (io_dwell_s != NULL) {
        dwell = *io_dwell_s;
    }
    in_box = nov_world_land_target(w, x, y, vx, vy, 0.0f);
    if (in_box == NULL) {
        dwell = 0.0f;
        if (io_dwell_s) {
            *io_dwell_s = 0.0f;
        }
        return NULL;
    }
    dwell += dt > 0.0f ? dt : 0.0f;
    if (io_dwell_s) {
        *io_dwell_s = dwell;
    }
    if (dwell >= NOV_LAND_DWELL_S) {
        return in_box;
    }
    return NULL;
}

int nov_world_damage_stellar(nov_world *w, int index, nov_i32 damage)
{
    nov_stellar *st;

    if (w == NULL || index < 0 || index >= w->stellar_count) {
        return 0;
    }
    st = &w->stellars[index];
    if (!st->valid || st->destroyed) {
        return 0;
    }
    /* Bible: "Set this to 0 or -1 for an invincible stellar." */
    if (st->spob.strength <= 0) {
        return 0;
    }
    st->armour -= damage;
    if (st->armour > 0) {
        return 0;
    }
    st->armour = 0;
    st->destroyed = 1;
    /*
     * DeadTime: 0 regenerates at the end of the day, -1 never. We hold a
     * seconds countdown; the day case is driven by the caller's calendar.
     */
    st->regen_left = (st->spob.dead_time > 0)
                         ? (float)st->spob.dead_time
                         : 0.0f;
    return 1;
}

int nov_world_regen_step(nov_world *w, float dt)
{
    int i;

    if (w == NULL || dt <= 0.0f) {
        return -1;
    }
    for (i = 0; i < w->stellar_count; i++) {
        nov_stellar *st = &w->stellars[i];

        if (!st->valid || !st->destroyed) {
            continue;
        }
        if (st->spob.dead_time < 0) {
            continue; /* never regenerates on its own */
        }
        if (st->spob.dead_time == 0) {
            continue; /* the caller regenerates these on the day tick */
        }
        st->regen_left -= dt;
        if (st->regen_left <= 0.0f) {
            st->destroyed = 0;
            st->armour = st->spob.strength;
            st->regen_left = 0.0f;
            return i;
        }
    }
    return -1;
}
