#include "nov_world.h"

#include "nov_bits.h"
#include "nov_port.h"
#include "nov_endian.h"
#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* Large enough for Sol wormhole at x=10000 with margin. */
#define NOV_DEFAULT_WORLD 24000.0f

/*
 * PE: none — our own world extents; the PE keeps system geometry in
 * globals sized by the display.
 */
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

/*
 * PE: none — frees the sprites we own; the PE's stellar art lives in a
 * shared table that outlives the system.
 */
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
 * Load spïn 1000+`type` into `sp`. A spïn record is i16 spritesID, maskID,
 * xSize, ySize, … (12 bytes typical). The stellar display updater picks
 * between Type and DeadType each frame; we hold the two a stellar can
 * actually use.
 *
 * PE: none — the PE loads every spïn 1000+Type once into the shared table
 * DAT_00596300; we load only the one or two a stellar can use.
 */
static int load_type_sprite(const nov_store *store,
                            nov_i16 type,
                            nov_sprite *sp,
                            int *out_w,
                            int *out_h,
                            int *out_have)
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

    *out_have = 0;
    *out_w = 0;
    *out_h = 0;
    nov_sprite_free(sp);
    memset(sp, 0, sizeof(*sp));

    if (type < 0 || type > 255) {
        return NOV_OK;
    }
    spin_id = (nov_i16)(NOV_STELLAR_SPIN_BASE + type);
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
    if (nov_rle_decode(sp, blob, (size_t)len) != NOV_OK) {
        return NOV_OK;
    }
    *out_have = 1;
    *out_w = xsz > 0 ? (int)xsz : sp->width;
    *out_h = ysz > 0 ? (int)ysz : sp->height;
    return NOV_OK;
}

/*
 * Load both the live and the destroyed art. DeadType is already resolved
 * to Type by the parser when the record says "no different graphic", so
 * the two are equal for most stellars and only one load happens.
 *
 * PE: none — sprite ownership differs; see load_type_sprite.
 */
static int load_stellar_sprite(nov_stellar *st, const nov_store *store)
{
    (void)load_type_sprite(store, st->spob.graphics, &st->sprite,
                           &st->disp_w, &st->disp_h, &st->has_sprite);
    if (st->spob.dead_type != st->spob.graphics) {
        (void)load_type_sprite(store, st->spob.dead_type, &st->dead_sprite,
                               &st->dead_w, &st->dead_h,
                               &st->has_dead_sprite);
    } else {
        st->has_dead_sprite = 0;
    }
    st->frame = 0;
    st->anim_t = 0.0f;
    /*
     * Bible AnimDelay: "the time to wait between frames, in 30ths of a
     * second". A stellar with several frames and no delay authored steps
     * once per tick.
     */
    st->anim_delay = 0.0f;
    if (st->sprite.frame_count > 1 || st->dead_sprite.frame_count > 1) {
        st->anim_delay = st->spob.anim_delay > 0
                             ? (float)st->spob.anim_delay / 30.0f
                             : (1.0f / 30.0f);
    }
    return NOV_OK;
}


/*
 * Which art to draw right now.
 *
 * PE: FUN_0042cd10 — subset, the Type / DeadType choice out of the PE's
 * stellar display updater.
 */
const nov_sprite *nov_stellar_current_sprite(const nov_stellar *st,
                                             int *out_w,
                                             int *out_h)
{
    if (st == NULL) {
        return NULL;
    }
    if (st->destroyed && st->has_dead_sprite) {
        if (out_w != NULL) {
            *out_w = st->dead_w;
        }
        if (out_h != NULL) {
            *out_h = st->dead_h;
        }
        return &st->dead_sprite;
    }
    if (!st->has_sprite) {
        return NULL;
    }
    if (out_w != NULL) {
        *out_w = st->disp_w;
    }
    if (out_h != NULL) {
        *out_h = st->disp_h;
    }
    return &st->sprite;
}

/*
 * Does this stellar animate in its current state?
 *
 * PE: FUN_0042cd10 — subset, the animate-or-not test (Flags2 0x0080 XOR
 * destroyed, plus the gate rule).
 */
int nov_stellar_animates(const nov_stellar *st)
{
    int inverted;

    if (st == NULL) {
        return 0;
    }
    /*
     * A hypergate or wormhole is not a spinning planet: PE 0042cd10 only
     * runs its animation while the gate is actually in use, and its
     * frames are split into an "opening" half and a "working" half at
     * CustPicID (see nov_stellar_anim_step). A gate that is no longer in
     * use still animates until it has closed back down to frame 0.
     */
    if (nov_spob_is_hypergate(&st->spob)) {
        return st->gate_active > 0.0f || st->frame > 0;
    }
    inverted = (st->spob.flags2 & NOV_SPOB2_ANIM_DEAD) != 0u;
    /* Normally animated while alive; the flag swaps which state moves. */
    return st->destroyed ? inverted : !inverted;
}

/*
 * Advance one stellar's animation.
 *
 * PE: FUN_0042cd10 — match. It keeps a per-stellar timer (spob+0x490 +=
 * frameDelta, compared against AnimDelay at +0x470); the gate branch is
 * the hypergate flag 0x1000 alone (wormholes take the plain strip);
 * AnimDelay 0 steps every frame; and the out-of-range split defaults to
 * floor(frames/2).
 */
void nov_stellar_anim_step(nov_stellar *st, float dt, int (*rnd)(int))
{
    const nov_sprite *sp;
    float step;
    int frames;

    if (st == NULL || dt <= 0.0f) {
        return;
    }
    /* A lit gate burns down its timer whether or not it has frames. */
    if (st->gate_active > 0.0f) {
        st->gate_active -= dt;
        if (st->gate_active < 0.0f) {
            st->gate_active = 0.0f;
        }
    }
    /*
     * AnimDelay 0 means EVERY frame, not never: the PE steps when
     * frames <= its per-stellar timer, and 0 <= timer is always true.
     * All 35 shipped hypergates sit in the zero bucket, so a zero here
     * must animate, not freeze. A step of 0 is clamped to dt below so
     * exactly one frame advances per call.
     */
    sp = nov_stellar_current_sprite(st, NULL, NULL);
    if (sp == NULL) {
        return;
    }
    frames = sp->frame_count;
    if (frames < 2 || !nov_stellar_animates(st)) {
        return;
    }
    if (st->frame < 0 || st->frame >= frames) {
        st->frame = 0;
    }
    if (st->next_frame < 0 || st->next_frame >= frames) {
        st->next_frame = 0;
    }

    /*
     * Hypergates and wormholes (PE 0042cd10, gate branch): the frame
     * strip is split at CustPicID — below it is the "opening" animation,
     * from it up the "working" loop; out of range the split defaults to
     * half the strip. While in use the gate opens once (0 → split) and
     * then loops only the working half (the random-frame flag draws from
     * that half; Frame0Bias extends the split frame). When no longer in
     * use it finishes the working strip, drops to split−1, and plays the
     * opening backwards down to frame 0, where it rests closed. Cycling
     * the whole strip modulo is what made gates open and shut forever.
     */
    if (nov_spob_is_hypergate(&st->spob)) {
        int split = st->spob.cust_pic_id;
        int active = st->gate_active > 0.0f;

        /* Out-of-range CustPicID splits at floor(frames/2), as the PE. */
        if (split < 1 || split >= frames - 1) {
            split = frames / 2;
        }
        step = st->anim_delay;
        if (active && st->frame == split && st->spob.frame0_bias > 1) {
            step *= (float)st->spob.frame0_bias;
        }
        if (step <= 0.0f) {
            step = dt; /* AnimDelay 0: one frame per call */
        }
        st->anim_t += dt;
        while (st->anim_t >= step) {
            st->anim_t -= step;
            if (active) {
                if (st->frame < split) {
                    st->frame++;
                } else if ((st->spob.flags2 & NOV_SPOB2_RANDOM_FRAME) != 0u &&
                           rnd != NULL && frames - split > 1) {
                    int next = st->frame;
                    int guard = 0;

                    while (next == st->frame && guard++ < 32) {
                        next = split + rnd(frames - split);
                    }
                    st->frame = next;
                } else {
                    st->frame++;
                    if (st->frame >= frames) {
                        st->frame = split;
                    }
                }
            } else if (st->frame >= split) {
                if ((st->spob.flags2 & NOV_SPOB2_RANDOM_FRAME) == 0u &&
                    st->frame < frames - 1) {
                    st->frame++;
                } else {
                    st->frame = split - 1;
                }
            } else if (st->frame > 0) {
                st->frame--;
            } else {
                break; /* closed */
            }
            step = st->anim_delay;
            if (active && st->frame == split && st->spob.frame0_bias > 1) {
                step *= (float)st->spob.frame0_bias;
            }
            if (step <= 0.0f) {
                step = dt;
            }
        }
        return;
    }

    /*
     * Bible Frame0Bias: "if greater than 1, this is used as a multiplier
     * to extend the display time of the first frame". PE applies it only
     * while frame 0 is showing.
     *
     * The PE keeps TWO frame counters (spob +0x476 the displayed frame,
     * +0x478 the advancing source) and, unlike a plain modulo counter,
     * resets its timer to ZERO on each step and advances AT MOST one
     * frame per call — it discards the timer remainder rather than
     * carrying it. Frame0Bias only ever multiplies the delay, never
     * bounds the frame. #51.
     */
    step = st->anim_delay;
    if (st->frame == 0 && st->spob.frame0_bias > 1) {
        step *= (float)st->spob.frame0_bias;
    }
    if (step <= 0.0f) {
        step = dt; /* AnimDelay 0: one frame per call */
    }

    st->anim_t += dt;
    if (st->anim_t < step) {
        return;
    }
    st->anim_t = 0.0f; /* PE clears the timer; it does not subtract. */

    if ((st->spob.flags2 & NOV_SPOB2_FRAME0_BETWEEN) != 0u) {
        /*
         * 0x0001: frame 0 is shown after each subsequent frame, so the
         * sequence is 0, 1, 0, 2, 0, 3 ... The source counter (+0x478)
         * carries which real frame comes next and steps over frame 0 —
         * a plain modulo counter cannot, and animated 0, 1, 0, 1 here.
         */
        if (st->frame != 0) {
            st->frame = 0;
        } else {
            st->frame = st->next_frame;
            if ((st->spob.flags2 & NOV_SPOB2_RANDOM_FRAME) == 0u) {
                st->next_frame = (st->next_frame + 1) % frames;
                if (st->next_frame == 0) {
                    st->next_frame = 1;
                }
            } else if (rnd != NULL && frames > 1) {
                int guard = 0;

                do {
                    st->next_frame = rnd(frames);
                } while ((st->next_frame == 0 ||
                          st->next_frame == st->frame) && guard++ < 32);
            }
        }
    } else if ((st->spob.flags2 & NOV_SPOB2_RANDOM_FRAME) != 0u &&
               rnd != NULL) {
        /* 0x0002: never the same frame twice in a row. */
        int next = st->frame;
        int guard = 0;

        while (next == st->frame && guard++ < 32) {
            next = rnd(frames);
        }
        st->frame = next;
    } else {
        st->frame = (st->frame + 1) % frames;
    }
}


/*
 * PE: FUN_004629e0 — subset, the "is this stellar willing to shoot"
 * predicate.
 */
int nov_stellar_can_fire(const nov_stellar *st)
{
    if (st == NULL || !st->valid || !st->has_weapon) {
        return 0;
    }
    /* PE target predicate 004629e0: a dominated stellar never shoots. */
    if (st->dom.dominated || st->destroyed) {
        return 0;
    }
    /*
     * Bible Flags2 0x0200: the weapon "will only fire when provoked
     * (i.e. only when the player is trying to dominate it)".
     */
    if ((st->spob.flags2 & NOV_SPOB2_WEAP_PROVOKED) != 0u &&
        !st->dom.provoked) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_0042d890 — close, the per-stellar reload and the range gate; the
 * PE picks the nearest valid target itself where we are handed one.
 */
int nov_world_stellar_fire(nov_world *w,
                           float dt,
                           float tx,
                           float ty,
                           int target_hostile)
{
    int i;
    int fired = 0;

    if (w == NULL) {
        return 0;
    }
    for (i = 0; i < w->stellar_count; i++) {
        nov_stellar *st = &w->stellars[i];
        const nov_weap *wd;
        float dx;
        float dy;
        float range;
        float bearing;

        if (!nov_stellar_can_fire(st)) {
            continue;
        }
        /* PE decrements the stellar's reload each frame before firing. */
        if (st->dom.reload > 0.0f) {
            st->dom.reload -= dt;
            continue;
        }
        if (!target_hostile) {
            continue;
        }
        wd = &st->combat.weapons[0].def;
        dx = tx - st->wx;
        dy = ty - st->wy;
        /* PE compares squared distance against the shot's reach. */
        range = nov_weap_speed_cs(wd) * nov_weap_lifetime_s(wd);
        if (range <= 0.0f || dx * dx + dy * dy > range * range) {
            continue;
        }
        /* Same screen convention as the ship AI: 0 = up, clockwise. */
        bearing = atan2f(dx, -dy) * (float)(180.0 / 3.14159265358979323846);
        while (bearing < 0.0f) {
            bearing += 360.0f;
        }
        if (nov_combat_fire_aimed(&st->combat, NULL, NULL, 0, st->wx, st->wy,
                                  bearing, 0.0f, 0.0f, NOV_TEAM_ENEMY,
                                  bearing, 1) > 0) {
            st->dom.reload = nov_weap_reload_s(wd);
            fired++;
        }
    }
    return fired;
}


/*
 * PE 0046e2f0 clamps the squared distance so a ship sitting on top of a
 * stellar is not flung to infinity. Distances are scaled by 0.01 first —
 * the same hundredths-of-a-pixel unit the asteroid and shot code uses —
 * and the floor on the SCALED square is 30.0 (the float at 0x00575860),
 * so the pull stops growing about 550 pixels out. A floor of 0.01 here
 * let it keep growing to within ten pixels, three thousand times too
 * strong at the bottom, which slingshotted anything that drifted close.
 */
#define NOV_GRAV_UNIT 0.01f
#define NOV_GRAV_MIN_D2 30.0f

/*
 * All four arms are here now. The hull flag (arm 1) is shïp disk +0x726
 * bit 0x20 — a different bit in a different word from the inertialess
 * flag — and the player-only gate on the outfit scan (arm 3) is the
 * caller's, which is why an NPC must pass has_grav_resist = 0. No
 * shipped hull sets the flag, so arm 1 is plug-in-only.
 *
 * PE: FUN_0046e120 — match.
 */
int nov_world_grav_exempt(int hull_exempt,
                          int inertialess,
                          int has_grav_resist)
{
    /* Arms 1 and 2 answer for anyone; arm 4 is the caller's to gate. */
    if (hull_exempt || inertialess) {
        return 1;
    }
    return has_grav_resist ? 1 : 0;
}

/*
 * PE: FUN_0043adb0 — match.
 */
int nov_world_gravity_step(const nov_world *w,
                           float x,
                           float y,
                           float *vx,
                           float *vy,
                           float dt,
                           int exempt)
{
    int i;
    int pulled = 0;

    if (w == NULL || vx == NULL || vy == NULL || dt <= 0.0f || exempt) {
        return 0;
    }
    for (i = 0; i < w->stellar_count; i++) {
        const nov_stellar *st = &w->stellars[i];
        float dx;
        float dy;
        float d2;
        float a;
        float len;

        if (!st->valid || st->spob.gravity == 0) {
            continue;
        }
        pulled = 1;
        dx = (x - st->wx) * NOV_GRAV_UNIT;
        dy = (y - st->wy) * NOV_GRAV_UNIT;
        d2 = dx * dx + dy * dy;
        if (d2 < NOV_GRAV_MIN_D2) {
            d2 = NOV_GRAV_MIN_D2;
        }
        a = (float)st->spob.gravity * dt / d2;
        /* Positive Gravity pulls, so the acceleration points stellar-ward. */
        len = sqrtf(dx * dx + dy * dy);
        if (len <= 0.0f) {
            continue;
        }
        *vx -= (dx / len) * a;
        *vy -= (dy / len) * a;
    }
    return pulled;
}

/*
 * PE: FUN_00462410 [GetStellarSpriteSize] — match.
 */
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
        /* No sprite at all: the PE lands within a flat 75, not the
         * width-scaled figure it uses for a real sprite. */
        return NOV_LAND_WIDTH_NO_SPRITE;
    }
    return (float)(int)(size * NOV_LAND_RADIUS_SCALE + 0.5f);
}

/*
 * PE: FUN_00457580 [TryLandOrDock] — subset, the per-axis |v| gate.
 */
static int speed_ok(float vx, float vy, float vmax_cs)
{
    float vmax = (vmax_cs > 0.0f) ? vmax_cs : NOV_LAND_VMAX_CS;
    float avx = (vx < 0.0f) ? -vx : vx;
    float avy = (vy < 0.0f) ? -vy : vy;
    return avx <= vmax && avy <= vmax;
}

/*
 * PE: FUN_00457580 [TryLandOrDock] — subset, the axis-aligned box test.
 */
static int in_aabb(float x, float y, const nov_stellar *st, float half)
{
    float dx = x - st->wx;
    float dy = y - st->wy;
    float adx = (dx < 0.0f) ? -dx : dx;
    float ady = (dy < 0.0f) ? -dy : dy;
    return adx < half && ady < half;
}

/*
 * Build the one system we hold: its stellars, their art and their
 * destructible and domination state.
 *
 * PE: none — the PE has every sÿst and spöb resident from FUN_004bd3c0 and
 * only moves an index; nothing there corresponds to loading a system.
 */
int nov_world_load_system(nov_world *w,
                          const nov_store *store,
                          nov_i16 syst_id,
                          const struct nov_pilot *pilot)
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
        st->regen_days = -1;
        nov_dom_init(&st->dom, &spob);
        /*
         * The surviving defense count is persistent (PE spöb +0x466):
         * a fleet thinned on an earlier visit stays thinned.
         */
        if (pilot != NULL && spob.id >= 128 && spob.id < 128 + 0x800) {
            nov_i16 left = nov_pilot_def_left(pilot, spob.id);

            if (left >= 0) {
                st->dom.fleet_left = left;
            }
        }
        nov_combat_init(&st->combat);
        st->has_weapon =
            spob.weapon >= 128 &&
            nov_combat_load_one(&st->combat, store, spob.weapon) == NOV_OK;
        /*
         * Bible Flags2 0x0040: "Stellar starts the game destroyed".
         * PE FUN_004b4690 (the new-pilot world reset) does exactly this:
         * armour written to -1 and the regen countdown seeded from
         * DeadTime — with a negative DeadTime clamped to 1 there, which
         * we do not copy because our regen path treats negative DeadTime
         * as "never comes back" and seeding 1 would resurrect it.
         *
         * PE: FUN_004b4690 — close, the START_DEAD arm.
         */
        /*
         * The PE's START_DEAD arm has no Strength condition — Flags2
         * 0x0040 alone starts the stellar destroyed (no shipped spöb
         * sets it, so this is plug-in-only).
         */
        if ((spob.flags2 & NOV_SPOB2_START_DEAD) != 0u) {
            st->destroyed = 1;
            st->armour = -1;
            st->regen_days = spob.dead_time;
        }
        /*
         * The pilot's galaxy-wide life map overrides the authored
         * state: a world destroyed (or regenerated) from another
         * system arrives here in the state the script left it in.
         */
        if (pilot != NULL) {
            nov_i16 dead = nov_pilot_spob_dead(pilot, spob.id);

            if (dead == -2) {
                st->destroyed = 0;
                st->regen_days = -1;
                st->armour = spob.strength;
            } else if (dead == -1) {
                st->destroyed = 1;
                st->armour = -1;
                st->regen_days = -1; /* never comes back; tick pins it */
            } else if (dead > 0) {
                st->destroyed = 1;
                st->armour = -1;
                st->regen_days = dead - 1;
            }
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

/*
 * PE: FUN_0042cd10 — subset, the animation half of the PE's stellar
 * display pass.
 */
void nov_world_step(nov_world *w, float dt)
{
    int i;
    if (w == NULL || dt <= 0.0f) {
        return;
    }
    /*
     * Defer to the one animator that knows the rules — which stellars
     * animate at all, that a destroyed one uses its own sprite, and that a
     * gate rests closed at frame 0 instead of cycling forever. This used
     * to cycle the strip modulo itself, which both ran alongside
     * nov_stellar_anim_step in the space tick (animating everything at up
     * to double rate) and reopened gates that had just shut.
     *
     * Callers with a random source should drive nov_stellar_anim_step
     * directly; without one, gates with the random-frame flag simply walk
     * their working strip in order.
     */
    for (i = 0; i < w->stellar_count; i++) {
        if (w->stellars[i].valid) {
            nov_stellar_anim_step(&w->stellars[i], dt, NULL);
        }
    }
}

/*
 * PE FUN_00462db0 — what F5 selects: the nearest stellar you can land or
 * dock at. A hypergate or wormhole counts only when you are already
 * close to it, since selecting a distant gate is never what you meant.
 *
 * Distances are compared squared, as the PE does, so no sqrt runs in the
 * scan at all.
 *
 * PE: FUN_00462db0 — match.
 */
int nov_world_select_best(const nov_world *w, float x, float y)
{
    int best = -1;
    float best_d2 = 0.0f;
    int i;

    if (w == NULL) {
        return -1;
    }
    for (i = 0; i < w->stellar_count; i++) {
        const nov_stellar *st = &w->stellars[i];
        float dx;
        float dy;
        float d2;

        if (!st->valid || (st->spob.flags1 & NOV_SPOB_CAN_LAND) == 0u) {
            continue;
        }
        dx = x - st->wx;
        dy = y - st->wy;
        d2 = dx * dx + dy * dy;
        if ((st->spob.flags2 &
             (NOV_SPOB2_HYPERGATE | NOV_SPOB2_WORMHOLE)) != 0u &&
            d2 > NOV_STELLAR_GATE_SELECT_R * NOV_STELLAR_GATE_SELECT_R) {
            continue;
        }
        if (best < 0 || d2 < best_d2) {
            best = i;
            best_d2 = d2;
        }
    }
    return best;
}

/*
 * The PE's number keys index the system's own spöb slot list. Our
 * stellars are built from that list in order but skip entries whose
 * resource is missing, so on a scenario with a broken reference slot N
 * here is the Nth stellar that actually loaded rather than the Nth slot.
 * That only differs on data the PE would warn about anyway.
 *
 * PE: none — the PE's number keys index sÿst+0x2a directly
 * (docs/re/keys.md); this indexes the stellars that actually loaded.
 */
int nov_world_stellar_slot(const nov_world *w, int n)
{
    if (w == NULL || n < 0 || n >= w->stellar_count) {
        return -1;
    }
    return w->stellars[n].valid ? n : -1;
}

/*
 * Nearest stellar of any kind, for the UI.
 *
 * PE: none — the PE's nearest-stellar scan is FUN_00462db0, which also
 * gates on landability; nothing there returns the plain nearest.
 */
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

/*
 * PE: FUN_00457580 [TryLandOrDock] — subset, the box, speed and
 * landability gate; the dwell and the landing sequence follow separately.
 */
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
        if (!st->valid ||
            !nov_spob_can_land_state(&st->spob, st->destroyed)) {
            continue;
        }
        if (in_aabb(x, y, st, st->radius)) {
            return st;
        }
    }
    return NULL;
}

/*
 * PE: FUN_00457580 [TryLandOrDock] — subset, the 250 px approach box the
 * PE messages from.
 */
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
        if (!st->valid ||
            !nov_spob_can_land_state(&st->spob, st->destroyed)) {
            continue;
        }
        /* The approach box is a FLAT 250 (PE) — it does not widen
         * with the stellar's landing radius. */
        near_r = NOV_LAND_NEAR_R;
        if (in_aabb(x, y, st, near_r)) {
            return st;
        }
    }
    return NULL;
}

/*
 * PE: FUN_00457580 [TryLandOrDock] — subset, the hypergate / wormhole arm.
 */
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
        /*
         * The PE applies the CanLand gate (FUN_0046e3f0) to everything
         * and only branches on the transit flags AFTER the approach
         * succeeds — so a transit body with CanLand clear is refused.
         * Sixteen shipped hypergates carry Flags1 0x30 (bit 0 clear) and
         * are not enterable in the original; our scan let them through.
         */
        if (!nov_spob_can_land_state(&st->spob, st->destroyed)) {
            continue;
        }
        if (in_aabb(x, y, st, st->radius)) {
            return st;
        }
    }
    return NULL;
}

/*
 * PE: FUN_00457580 [TryLandOrDock] — close, the dwell hold; the PE's timer
 * runs longer than NOV_LAND_DWELL_S (residual R11).
 */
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

/*
 * PE: FUN_00437e20 [StellarTick] — subset, the damage and destruction
 * half; OnDestroy and the ten destroy crimes are the caller's.
 */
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
    /* The PE destroys strictly below zero (FUN_0046e3c0: armour < 0);
     * a stellar sitting at exactly 0 armour survives. */
    if (st->armour >= 0) {
        return 0;
    }
    st->destroyed = 1;
    /*
     * Arm the DeadTime counter in DAYS (PE StellarTick 004381b5 copies
     * +0x47a to +0x47c on death): 0 comes back at the next day boundary,
     * a negative value never does — the day tick pins it.
     */
    st->regen_days = st->spob.dead_time;
    return 1;
}

/*
 * PE: FUN_00466cb0 [DayTick] — match, its per-spöb armour arm: the
 * daily heal for living stellars, the day-count DeadTime, the OnRegen
 * string on the way back.
 */
int nov_world_day_tick(nov_world *w,
                       struct nov_bits *bits,
                       int *regen_idx,
                       int max_out)
{
    int i;
    int n = 0;

    if (w == NULL) {
        return 0;
    }
    for (i = 0; i < w->stellar_count; i++) {
        nov_stellar *st = &w->stellars[i];

        if (!st->valid) {
            continue;
        }
        if (!st->destroyed) {
            /* Living stellars heal to full every day (00466cb0). */
            if (st->spob.strength > 0) {
                st->armour = st->spob.strength;
            }
            st->regen_days = -1;
            continue;
        }
        if (st->spob.dead_time < 0) {
            st->regen_days = 1; /* pinned: never counts out */
            continue;
        }
        st->regen_days--;
        if (st->regen_days >= 1) {
            continue;
        }
        st->regen_days = -1;
        st->destroyed = 0;
        st->armour = st->spob.strength;
        if (bits != NULL && st->spob.on_regen[0] != '\0') {
            (void)nov_bits_apply(bits, st->spob.on_regen);
        }
        if (regen_idx != NULL && n < max_out) {
            regen_idx[n] = i;
        }
        n++;
    }
    return n;
}
