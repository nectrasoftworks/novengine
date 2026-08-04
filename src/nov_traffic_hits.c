/*
 * Shot resolution and boarding: booms, explosions, nov_damage_apply,
 * the player-team and enemy hit pools, disable checks and the boarding
 * attempt — split from nov_traffic.c.
 */
#include "nov_traffic.h"
#include "nov_traffic_internal.h"
#include "nov_rank.h"

#include "nov_ion.h"
#include "nov_rnd.h"

#include "nov_dude.h"
#include "nov_outf.h"
#include "nov_board.h"
#include "nov_legal.h"
#include "nov_endian.h"
#include "nov_ship.h"
#include "nov_strl.h"
#include "nov_syst.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * The PE's nearest equivalent is FUN_00421500: a 32-slot FX pool at
 * DAT_005912b8, stride 0x18, allocated by scanning for the first slot
 * whose age float has gone past its life — the same first-free scan as
 * this function's, with x, y, the source weapon index and a duration
 * filled in and the sprite fetched from the DAT_00596700 sheet table.
 * That pool is the shot-impact FX. The full-ship bööm may still be the
 * pseudo-class 0x2ff path (AI_Routines short-circuits on it, FUN_0042e160
 * updates it); its own spawn site remains unlocated, and this function
 * serves both roles for us.
 *
 * PE: FUN_00421500 — close, the pool scan and fill; the PE's pool is
 * global where ours lives on the traffic context.
 */
static int spawn_boom_id(nov_traffic *t,
                         const nov_store *store,
                         float x,
                         float y,
                         nov_i16 boom_id,
                         int delay_frames)
{
    nov_type t_boom;
    nov_type t_spin;
    nov_type t_rled;
    const nov_res_ref *bref;
    const nov_res_ref *sref;
    const nov_res_ref *rref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_i16 frame_adv = 100;
    nov_i16 gfx = 0;
    nov_i16 spin_id;
    nov_i16 rled_id;
    int i;
    int ci;
    nov_fx *f;

    for (i = 0; i < NOV_MAX_FX; i++) {
        if (!t->fx[i].alive) {
            break;
        }
    }
    if (i >= NOV_MAX_FX) {
        return NOV_ERR_NOMEM;
    }
    f = &t->fx[i];
    memset(f, 0, sizeof(*f));

    if (boom_id < 128) {
        boom_id = 128;
    }
    if (boom_id > 191) {
        if (boom_id >= 1000 && boom_id <= 1063) {
            boom_id = (nov_i16)(128 + (boom_id - 1000));
        } else {
            boom_id = 128;
        }
    }

    /*
     * Already decoded this bööm? Share it. Explosions are spawned from
     * every landed shot and every asteroid kill, and each decode is a
     * resource-table scan plus a calloc and decode of the whole sheet.
     */
    ci = boom_id - 128;
    if (ci >= 0 && ci < NOV_BOOM_CACHE && t->boom_have[ci]) {
        f->sprite = t->boom_sprite[ci];
        f->has_sprite = 1;
        frame_adv = t->boom_frame_adv[ci];
    } else {

    (void)nov_type_parse("boom", &t_boom);
    (void)nov_type_parse("spin", &t_spin);
    (void)nov_type_parse("rled", &t_rled);
    bref = nov_store_find(store, &t_boom, boom_id);
    if (bref != NULL) {
        blob = nov_store_data(store, bref, &len);
        if (blob != NULL && len >= 6u) {
            frame_adv = nov_read_be16s(blob + 0);
            gfx = nov_read_be16s(blob + 4);
            if (frame_adv <= 0) {
                frame_adv = 100;
            }
            if (gfx < 0) {
                gfx = 0;
            }
        }
    }
    spin_id = (nov_i16)(400 + gfx);
    sref = nov_store_find(store, &t_spin, spin_id);
    if (sref == NULL) {
        sref = nov_store_find(store, &t_spin, 400);
    }
    if (sref != NULL) {
        blob = nov_store_data(store, sref, &len);
        if (blob != NULL && len >= 4u) {
            rled_id = nov_read_be16s(blob + 0);
            rref = nov_store_find(store, &t_rled, rled_id);
            if (rref != NULL) {
                blob = nov_store_data(store, rref, &len);
                if (blob != NULL &&
                    nov_rle_decode(&f->sprite, blob, (size_t)len) == NOV_OK) {
                    f->has_sprite = 1;
                }
            }
        }
    }
    if (ci >= 0 && ci < NOV_BOOM_CACHE && f->has_sprite) {
        /* The cache owns it from here; fx slots only borrow. */
        t->boom_sprite[ci] = f->sprite;
        t->boom_frame_adv[ci] = frame_adv;
        t->boom_have[ci] = 1;
    }
    }

    f->alive = 1;
    f->x = x;
    f->y = y;
    /* A delayed boom ages up from below zero and shows nothing until 0. */
    f->age = -(float)delay_frames / 30.0f;
    f->frame_adv = (float)frame_adv;
    if (f->has_sprite && f->sprite.frame_count > 0) {
        f->duration = (float)f->sprite.frame_count * (100.0f / f->frame_adv) /
                      30.0f;
        if (f->duration < 0.15f) {
            f->duration = 0.15f;
        }
    } else {
        f->duration = 0.45f;
    }
    return NOV_OK;
}

/*
 * Spawn an explosion from an ExplodeType field. wëap, röid and spöb all
 * encode it the same way (Bible): 0-63 is bööm 128+type, and 1000-1063
 * is the same explosion plus a scatter of smaller ones scaled by the
 * blast radius. A negative or out-of-band value spawns NOTHING — the
 * guard at the top of FUN_004211d0 — and the "default bööm 128" some
 * callers want belongs to HandleShot's non-flak expiry path, a
 * different call site; those callers pass 0.
 *
 * The scatter, constants read from the binary (0.04/0.16 counts, 0.5
 * box, 0.25 back-off): radius x 0.04 type-1 booms inside the
 * half-radius box offset back a quarter radius, each delayed
 * rnd(8)+4 frames; then radius x 0.16 type-0 booms inside the
 * full-radius box offset back half, delayed rnd(16)+8.
 *
 * PE: FUN_004211d0 — match, less its param_5 sound arm.
 */
int nov_traffic_spawn_explosion(nov_traffic *t,
                                const nov_store *store,
                                float x,
                                float y,
                                int explode_type,
                                int blast_radius)
{
    int base;

    if (t == NULL) {
        return NOV_ERR_ARG;
    }
    if (explode_type < 0 || explode_type >= 1064 ||
        (explode_type >= 64 && explode_type <= 999)) {
        return NOV_OK;
    }
    base = explode_type;
    if (explode_type >= 1000) {
        int n1 = (int)((double)blast_radius * 0.04);
        int n2 = (int)((double)blast_radius * 0.16);
        int half = (int)((double)blast_radius * 0.5);
        float back1 = (float)((double)blast_radius * 0.25);
        float back2 = (float)((double)blast_radius * 0.5);
        int k;

        base = explode_type - 1000;
        for (k = 0; k < n1; k++) {
            float px = x + (float)nov_rnd(half) - back1;
            float py = y + (float)nov_rnd(half) - back1;

            (void)spawn_boom_id(t, store, px, py, 129, nov_rnd(8) + 4);
        }
        for (k = 0; k < n2; k++) {
            float px = x + (float)nov_rnd(blast_radius) - back2;
            float py = y + (float)nov_rnd(blast_radius) - back2;

            (void)spawn_boom_id(t, store, px, py, 128, nov_rnd(16) + 8);
        }
    }
    return spawn_boom_id(t, store, x, y, (nov_i16)(128 + base), 0);
}

/*
 * Bible: energy → shields first (overflow to armor); mass → armor.
 */
/*
 * PE ApplyShotDamage 004192d0 (clean-room):
 *  - energy damage only ever hits shields; shields go negative down to
 *    −max_shields × 0.1 (_DAT_00575208);
 *  - mass damage hits armor only once shields ≤ 0;
 *  - weap flag 0x20 (pass-through): mass straight to armor, energy skipped.
 * Armor may go ≤ 0 (caller destroys); PE does not clamp at 0 here.
 */
#define NOV_SHIELD_UNDER_FRAC 0.1f /* PE _DAT_00575208 */

/*
 * no_kill mirrors PE param_9 (ApplyShotDamage 004192d0): a shooter that
 * intends to board never destroys — armor floors at 1.0 instead.
 *
 * PE: FUN_004192d0 [ApplyShotDamage] — subset, the damage core; the
 * knockback, legal record and the can't-disable snap-back live in the
 * callers or are open (audit A4).
 */
void nov_damage_apply(float *shields,
                      float *armor,
                      float max_shields,
                      nov_i16 energy,
                      nov_i16 mass,
                      int shield_pierce,
                      int no_kill)
{
    if (shield_pierce) {
        if (mass > 0) {
            if (no_kill && *armor > 0.0f && *armor - (float)mass <= 0.0f) {
                *armor = 1.0f;
            } else {
                *armor -= (float)mass;
            }
        }
        return;
    }
    if (energy > 0) {
        *shields -= (float)energy;
    }
    if (*shields <= 0.0f) {
        float floor_s;
        if (mass > 0) {
            if (no_kill && *armor > 0.0f && *armor - (float)mass <= 0.0f) {
                *armor = 1.0f;
            } else {
                *armor -= (float)mass;
            }
        }
        floor_s = -(max_shields > 0.0f ? max_shields : 0.0f) *
                  NOV_SHIELD_UNDER_FRAC;
        if (*shields < floor_s) {
            *shields = floor_s;
        }
    }
    if (*armor < 0.0f) {
        *armor = 0.0f; /* engine: destroyed-check uses <= 0 right after */
    }
}

/*
 * PE: FUN_0041f330 [SpillCargo] — subset, the box count.
 */
int nov_traffic_spill_boxes(int tons)
{
    float f;
    int v;

    if (tons <= 0) {
        return 0;
    }
    f = (float)tons / 5.0f;
    /* Truncated — 0041f330's conversion is the x87 idiom. 8 tons is
     * one box in the original and was two here. */
    v = (int)f;
    if (v < 1) {
        v = 1;
    }
    if (v > 12) {
        v = 12;
    }
    return v;
}

/*
 * Retire an NPC the player just killed: crime, kill credit, boom, booty.
 *
 * The PE splits this across two functions: FUN_004192d0's tail decides
 * the ship is dead and charges the crime, and FUN_0044fff0 is the
 * ship-destroyed handler proper — escape pods, onDeath control bits and
 * the news hooks, none of which we run. This is the overlap of the two.
 * Both the ship a shot landed on and anything caught in its blast come
 * through here — splash victims used to be clamped to zero armor and then
 * left alive forever as indestructible hulks.
 *
 * PE: FUN_004192d0 [ApplyShotDamage] — close, its destroyed-ship tail:
 * the crime, the explosion and the kill credit. PE's rating accumulator
 * (FUN_0046f1e0) adds 1 below Strength 5 and Strength × _DAT_00575870
 * above it; we add raw Strength.
 */
static void resolve_player_kill(nov_traffic *t,
                                const nov_store *store,
                                nov_npc *n)
{
    if (t == NULL || n == NULL || !n->alive || n->armor > 0.0f) {
        return;
    }
    if (n->is_hector) {
        /* PE person 0x3ff earns no kill credit or crime. */
        printf("Captain Hector has been driven off... for now.\n");
    } else {
        /*
         * The PE charges TWO crimes for a kill — the disable (kind 1)
         * and the kill (kind 3) — but neither for a stellar's own
         * defender (victim +0x8c == -1 gate): shooting down a world's
         * guardian is not a crime against its government.
         */
        if (n->def_stellar < 128) {
            nov_traffic_push_crime(t, n->gov, NOV_CRIME_DISABLE);
            nov_traffic_push_crime(t, n->gov, NOV_CRIME_KILL);
        }
        printf("Destroyed %s  (kills=%d)\n", n->name, t->kill_count + 1);
    }
    (void)spawn_boom_id(t, store, n->body.x, n->body.y, 133, 0);
    /*
     * A destroyed ship carrying booty spills part of its hold as a
     * floating pickup for the Scoop state.
     */
    if (n->booty != 0u) {
        int tons = (int)(n->cls.cargo > 0 ? n->cls.cargo : 0) / 4;
        if (tons > 0) {
            (void)nov_traffic_spawn_pickup(t, n->body.x, n->body.y, tons,
                                           60.0f);
        }
    }
    /*
     * A mission special that dies is its mission's business (PE mission
     * record +0x2a). The combat path cannot reach the mission log, so
     * the loss is left here for nov_misn_update_special_goals to drain.
     */
    if (n->role == 2 && n->misn_slot >= 0 && n->misn_slot < NOV_MISN_SLOTS) {
        t->misn_kills[n->misn_slot]++;
    }
    traffic_forget_slot(t, (int)(n - t->npcs));
    n->alive = 0;
    nov_sprite_free(&n->sprite);
    nov_sprite_free(&n->alt);
    nov_sprite_free(&n->lights);
    nov_sprite_free(&n->glow);
    n->has_glow = 0;
    nov_combat_free(&n->combat);
    if (!n->is_hector) {
        t->kill_count++;
        /* PE FUN_0046f1e0: rating += victim class Strength. */
        t->rating_points += n->cls.strength > 0 ? n->cls.strength : 1;
    }
}

/* PE: FUN_0043b710 — match, squared distance between two points. */
static float dist2_to(const nov_shot *s, float x, float y)
{
    float dx = x - s->x;
    float dy = y - s->y;
    return dx * dx + dy * dy;
}

/*
 * The blast sweep, shared by every path that can end a shot.
 *
 * PE FUN_00437780 runs it over the one global ship array, so the player
 * is simply entry 0 of the sweep; we hold the player outside the NPC
 * table, which is why they arrive here as a separate argument. Three
 * details of that loop are easy to get backwards, so they are spelled
 * out:
 *
 *   - the reach test is the square box ABS(dx) <= R && ABS(dy) <= R, and
 *     the mass/energy damage inside it is FLAT. The falloff belongs to
 *     ionization alone (FUN_0046f3f0, called right after the damage).
 *   - the damage call passes its "this is an attack" argument as zero, so
 *     nobody caught in a blast decides who to blame for it. Only the ship
 *     the shot actually struck holds a grudge.
 *   - a ship is never caught by its own blast — with one exception. The
 *     PE's skip is `target == owner && (Flags & 0x0100 || owner != 0)`,
 *     and owner 0 is the player. So the player, and only the player, eats
 *     their own blast unless the weapon carries "blast doesn't hurt the
 *     player". Fifteen stock weapons lack that bit, every stock missile
 *     among them.
 *
 * `direct_npc` is the ship the shot struck, already damaged and skipped;
 * pass NULL when it was the player who was struck, and pass `pv` NULL in
 * that same case so the direct victim is not hit twice.
 *
 * PE: FUN_00437780 — match, its BlastRadius loop.
 */
static void apply_blast(nov_traffic *t,
                        const nov_store *store,
                        const nov_shot *s,
                        const nov_npc *direct_npc,
                        const nov_npc *owner_npc,
                        nov_player_vitals *pv,
                        float px,
                        float py,
                        int owner_is_player)
{
    float r;
    int bi;

    if (s->blast_radius <= 0) {
        return;
    }
    r = (float)s->blast_radius;

    for (bi = 0; bi < NOV_MAX_NPCS; bi++) {
        nov_npc *bn = &t->npcs[bi];

        /*
         * FUN_00437780 skips exactly four things: the direct victim,
         * dead ships, out-of-range ship types, and the owner under the
         * Flags 0x0100 rule. Escorts are ordinary entries in the PE's
         * ship array and take blast from every source — an enemy
         * missile bursting beside a wingman hurts the wingman.
         */
        if (!bn->alive || bn == direct_npc || bn == owner_npc) {
            continue;
        }
        if (fabsf(bn->body.x - s->x) > r || fabsf(bn->body.y - s->y) > r) {
            continue;
        }
        bn->ion = nov_ion_add(bn->ion,
                              nov_weap_blast_ion((int)s->ionization,
                                                 dist2_to(s, bn->body.x,
                                                          bn->body.y),
                                                 s->blast_radius),
                              (int)bn->cls.ionize_max);
        nov_damage_apply(&bn->shields, &bn->armor, bn->max_shields,
                         (nov_i16)s->energy_damage, (nov_i16)s->mass_damage,
                         s->shield_pierce, s->disable_only);
        resolve_player_kill(t, store, bn);
    }

    if (pv == NULL || !pv->alive) {
        return;
    }
    if (owner_is_player &&
        (s->weap_flags & NOV_WEAP_FLAG_BLAST_SPARES_PLAYER) != 0u) {
        return;
    }
    if (fabsf(px - s->x) > r || fabsf(py - s->y) > r) {
        return;
    }
    pv->ion = nov_ion_add(pv->ion,
                          nov_weap_blast_ion((int)s->ionization,
                                             dist2_to(s, px, py),
                                             s->blast_radius),
                          pv->ionize_max);
    pv->cloak_took_hit = 1;
    nov_damage_apply(&pv->shields, &pv->armor, pv->max_shields,
                     (nov_i16)s->energy_damage, (nov_i16)s->mass_damage,
                     s->shield_pierce, s->disable_only);
    if (pv->armor <= 0.0f) {
        printf("*** You were destroyed by a weapon blast ***\n");
        (void)spawn_boom_id(t, store, px, py, 133, 0);
        pv->alive = 0;
        pv->deaths++;
    }
}

/*
 * Resolve NOV_TEAM_PLAYER shots from one combat pool vs traffic NPCs.
 * Bible damage order: energy→shields then mass→armor (GHIDRA-BIBLE).
 * Wingman fire uses player team (docs/re/escorts.md; fleet AI FUN_00468920 /
 * HandleShip 00417600) so this path must cover escort combat pools too —
 * not only the pilot's shots (campaign-playable #4).
 *
 * PE: FUN_00435830 [HandleShot] — close, its hit pass: the square AABB,
 * the blast sweep and the knockback clamp to GetMaxSpeed. PE walks one
 * global shot pool where this walks a pool per shooter.
 */
static int apply_player_team_pool(nov_traffic *t,
                                  nov_combat *combat,
                                  const nov_store *store,
                                  nov_player_vitals *blast_player,
                                  float player_x,
                                  float player_y,
                                  int owner_is_player)
{
    int hits = 0;
    int si;
    int ni;

    if (t == NULL || combat == NULL) {
        return 0;
    }

    for (si = 0; si < NOV_MAX_SHOTS; si++) {
        nov_shot *s = &combat->shots[si];
        if (!s->alive || s->team != NOV_TEAM_PLAYER) {
            continue;
        }
        /* Flak: it ran out of life, so it goes off where it stands. */
        if (s->expired) {
            (void)nov_combat_split_shot(combat, store, s, 1);
            (void)nov_traffic_spawn_explosion(t, store, s->x, s->y,
                                              s->explode_type,
                                              s->blast_radius);
            apply_blast(t, store, s, NULL, NULL, blast_player, player_x,
                        player_y, owner_is_player);
            s->alive = 0;
            s->expired = 0;
            continue;
        }
        for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
            nov_npc *n = &t->npcs[ni];
            float dx;
            float dy;
            float spd;

            if (!n->alive) {
                continue;
            }
            /* Player-team shots never friendly-fire wingmen. */
            if (n->role == 1) {
                continue;
            }
            /*
             * dëde flag 0x0100: this ship and the player cannot hit each
             * other, so the player's fire passes straight through.
             */
            if (n->untouchable && s->team == NOV_TEAM_PLAYER) {
                continue;
            }
            dx = s->x - n->body.x;
            dy = s->y - n->body.y;
            /*
             * PE HandleShot blast path: ABS(dx) <= R && ABS(dy) <= R
             * (Chebyshev / square AABB). Same R as ship hit half-extent.
             */
            {
                /*
                 * Bible ProxRadius widens the trigger — the shot goes off
                 * on approach instead of on contact — and a beam reaches
                 * along its whole length rather than only at its muzzle.
                 */
                float reach = n->radius + (float)s->prox_radius;

                if (s->beam_len > 0) {
                    float rad = s->heading_deg *
                                (float)(3.14159265358979 / 180.0);
                    float ux = sinf(rad);
                    float uy = -cosf(rad);
                    /* Distance along the beam, clamped to its length. */
                    float along = -dx * ux + -dy * uy;

                    if (along < 0.0f) {
                        along = 0.0f;
                    }
                    if (along > (float)s->beam_len) {
                        along = (float)s->beam_len;
                    }
                    dx = (s->x + ux * along) - n->body.x;
                    dy = (s->y + uy * along) - n->body.y;
                }
                if (fabsf(dx) > reach || fabsf(dy) > reach) {
                    continue;
                }
            }

            /* Ion weapons build charge on whatever they hit. */
            n->ion = nov_ion_add(n->ion, s->ionization,
                                 (int)n->cls.ionize_max);
            {
                /* Bible Decay: the flight has cost it some of both. */
                int lost = nov_weap_decay_loss((int)s->decay, s->age_s);
                float em = s->energy_damage - (float)lost;
                float mm = s->mass_damage - (float)lost;
                if (em < 0.0f) { em = 0.0f; }
                if (mm < 0.0f) { mm = 0.0f; }
                nov_damage_apply(&n->shields, &n->armor, n->max_shields,
                                 (nov_i16)em, (nov_i16)mm, s->shield_pierce,
                                 s->disable_only);
            }
            /*
             * PE grudge (+0x96): a hit from the player's side is
             * remembered — it drives the traders' shot-at reaction and
             * keeps the ship hostile through the per-frame FOF refresh
             * until a bribe or a cleared target forgives it.
             */
            n->took_damage = 1;

            /*
             * PE ApplyShotDamage knockback: Δv = Impact / ship Mass toward
             * (shot → ship), then |v| clamped to GetMaxSpeed (0043b6a0).
             * Negative Impact is a tractor (CE weap 171 "Flower of
             * Spring"): pulls toward the shot, zeroed inside a 50 px
             * component-wise dead zone (DAT_0057522c).
             * Continuous units: ×NOV_TICK_HZ (PE step is px/frame).
             */
            if (s->impact < 0.0f &&
                (fabsf(n->body.x - s->x) < 50.0f ||
                 fabsf(n->body.y - s->y) < 50.0f)) {
                /* tractor dead zone — no pull */
            } else if (s->impact != 0.0f) {
                float kx = n->body.x - s->x;
                float ky = n->body.y - s->y;
                float kd = sqrtf(kx * kx + ky * ky);
                float mass = (float)(n->cls.mass > 0 ? n->cls.mass : 20);
                float k = s->impact / mass * (float)NOV_TICK_HZ;
                float max_cs;
                if (kd < 0.1f) {
                    /* Shot at ship center: fall back to shot heading. */
                    kd = sqrtf(s->vx * s->vx + s->vy * s->vy);
                    kx = s->vx;
                    ky = s->vy;
                }
                if (kd > 0.1f) {
                    n->body.vx += (kx / kd) * k;
                    n->body.vy += (ky / kd) * k;
                }
                nov_ship_motion_params(&n->cls, &max_cs, NULL, NULL);
                spd = sqrtf(n->body.vx * n->body.vx +
                            n->body.vy * n->body.vy);
                if (spd > max_cs && spd > 0.0f) {
                    n->body.vx *= max_cs / spd;
                    n->body.vy *= max_cs / spd;
                }
            }

            (void)nov_traffic_spawn_explosion(t, store, s->x, s->y,
                                              s->explode_type,
                                              s->blast_radius);

            /*
             * Bible BlastRadius: "the radius of the weapon's blast
             * effect". Everything else inside it takes the same damage —
             * the ship that was hit directly has already had its share.
             */
            /*
             * PE FUN_00437780 splits the shot on impact too, before the
             * blast: a Polaron Multi-Torp. that lands still throws its
             * five torpedoes.
             */
            (void)nov_combat_split_shot(combat, store, s, 0);
            apply_blast(t, store, s, n, NULL, blast_player,
                        player_x, player_y, owner_is_player);

            s->alive = 0;
            hits++;

            resolve_player_kill(t, store, n);
            break;
        }
    }
    return hits;
}

/*
 * PE: none — fans apply_player_team_pool over the pilot's pool and every
 * wingman's; PE has the single pool and needs no such sweep.
 */
int nov_traffic_apply_hits(nov_traffic *t,
                           nov_combat *player_combat,
                           const nov_store *store,
                           nov_player_vitals *player,
                           float player_x,
                           float player_y)
{
    int hits = 0;
    int ei;

    if (t == NULL || player_combat == NULL) {
        return 0;
    }

    /*
     * The pilot's own pool is the one case where the blast can reach back
     * at whoever fired it — PE FUN_00437780 exempts every ship but the
     * player from its own blast.
     */
    hits += apply_player_team_pool(t, player_combat, store, player,
                                   player_x, player_y, 1);

    /* Wingman combat pools fire NOV_TEAM_PLAYER — must resolve here. */
    for (ei = 0; ei < NOV_MAX_NPCS; ei++) {
        nov_npc *esc = &t->npcs[ei];
        if (!esc->alive || esc->role != 1) {
            continue;
        }
        hits += apply_player_team_pool(t, &esc->combat, store, player,
                                       player_x, player_y, 0);
    }
    return hits;
}

/*
 * Apply one combatant's live enemy shots to the player. Split out of
 * nov_traffic_apply_hits_player so anything that owns a shot pool can use
 * it — NPC ships and, since stellars can mount a weapon of their own
 * (Bible spöb Weapon), stellars too. Returns 1 if the player died.
 *
 * PE: FUN_00435830 [HandleShot] — close, the same hit pass aimed at the
 * player, with damage through 004192d0 and the afterburner-aware
 * knockback clamp. The hyper-countdown knockback suppression is applied
 * at the caller, which passes NULL velocity pointers while a jump spins
 * up so a hit damages without shoving the player off the departure
 * vector.
 */
int nov_traffic_apply_combat_hits_player(nov_traffic *t,
                                         nov_combat *c,
                                         const nov_npc *owner,
                                         const char *killer_name,
                                         int killer_is_hector,
                                         int killer_hector_mult,
                                         int killer_disables_only,
                                         nov_player_vitals *player,
                                         float player_x,
                                         float player_y,
                                         float *player_vx,
                                         float *player_vy,
                                         float player_mass_tons,
                                         float player_max_speed,
                                         const nov_store *store)
{
    int si;
    int killed = 0;

    if (c == NULL || player == NULL || !player->alive) {
        return 0;
    }
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            nov_shot *s = &c->shots[si];
            float dx;
            float dy;
            float spd;

            if (!s->alive || s->team != NOV_TEAM_ENEMY) {
                continue;
            }
            /* Their flak goes off on its timer too, and we may be in it. */
            if (s->expired) {
                (void)nov_combat_split_shot(c, store, s, 1);
                (void)nov_traffic_spawn_explosion(t, store, s->x, s->y,
                                                  s->explode_type,
                                                  s->blast_radius);
                apply_blast(t, store, s, NULL, owner, player, player_x,
                            player_y, 0);
                s->alive = 0;
                s->expired = 0;
                if (!player->alive) {
                    return 1;
                }
                continue;
            }
            dx = s->x - player_x;
            dy = s->y - player_y;
            /* PE HandleShot ABS AABB hit (same as NPC path). */
            if (fabsf(dx) > player->radius || fabsf(dy) > player->radius) {
                continue;
            }

            {
                /* PE 004192d0: Hector's shots scale ×2/3/5 by nag tier. */
                int hm = killer_hector_mult > 1 ? killer_hector_mult : 1;
                int lost = nov_weap_decay_loss((int)s->decay, s->age_s);
                float em = s->energy_damage - (float)lost;
                float mm = s->mass_damage - (float)lost;
                if (em < 0.0f) { em = 0.0f; }
                if (mm < 0.0f) { mm = 0.0f; }
                /* ModVal 0x0008: a hit shakes the cloak loose. */
                player->cloak_took_hit = 1;
                player->ion = nov_ion_add(player->ion, s->ionization,
                                          player->ionize_max);
                nov_damage_apply(&player->shields, &player->armor,
                                  player->max_shields,
                                  (nov_i16)(em * (float)hm),
                                  (nov_i16)(mm * (float)hm),
                                  s->shield_pierce,
                                  /*
                                   * PE param_9: boarders shoot to
                                   * disable, never to kill — and so does
                                   * any weapon carrying Flags2 0x1000.
                                   */
                                  killer_disables_only || s->disable_only);
            }

            /*
             * PE ApplyShotDamage knockback: Δv = Impact/Mass shot→ship,
             * then |v| clamped immediately to GetMaxSpeed — with the ×1.8
             * afterburner cap when the burner is lit (caller passes the
             * effective cap incl. player ×1.5 and afterburn ×1.8).
             * nov_body_step no longer clamps coasting speed, so this is
             * the only bound on impact pile-up. Negative Impact = tractor
             * pull, dead inside 50 px per-axis (DAT_0057522c).
             */
            if (s->impact < 0.0f &&
                (fabsf(player_x - s->x) < 50.0f ||
                 fabsf(player_y - s->y) < 50.0f)) {
                /* tractor dead zone */
            } else if (s->impact != 0.0f && player_vx != NULL &&
                       player_vy != NULL) {
                float kx = player_x - s->x;
                float ky = player_y - s->y;
                float kd = sqrtf(kx * kx + ky * ky);
                float mass = player_mass_tons > 0.0f ? player_mass_tons : 20.0f;
                float k = s->impact / mass * (float)NOV_TICK_HZ;
                if (kd < 0.1f) {
                    kd = sqrtf(s->vx * s->vx + s->vy * s->vy);
                    kx = s->vx;
                    ky = s->vy;
                }
                if (kd > 0.1f) {
                    *player_vx += (kx / kd) * k;
                    *player_vy += (ky / kd) * k;
                }
                if (player_max_speed > 0.0f) {
                    spd = sqrtf(*player_vx * *player_vx +
                                *player_vy * *player_vy);
                    if (spd > player_max_speed) {
                        *player_vx *= player_max_speed / spd;
                        *player_vy *= player_max_speed / spd;
                    }
                }
            }

            (void)nov_traffic_spawn_explosion(t, store, s->x, s->y,
                                              s->explode_type,
                                              s->blast_radius);
            /*
             * The shot went off on the player, so the player is the one
             * ship the sweep must not touch again — everyone else
             * standing next to us takes it.
             */
            (void)nov_combat_split_shot(c, store, s, 0);
            apply_blast(t, store, s, NULL, owner, NULL, player_x, player_y,
                        0);
            s->alive = 0;

            if (player->armor <= 0.0f) {
                if (killer_is_hector && store != NULL) {
                    /* PE 004192d0: kill taunt STR# 30000 idx 8+rand(6). */
                    char taunt[200];
                    if (nov_strl_get_one(store, 30000, 8 + nov_rnd(6), taunt,
                                         sizeof(taunt)) == NOV_OK) {
                        printf("%s\n", taunt);
                    }
                }
                printf("*** You were destroyed by %s ***\n",
                       killer_name != NULL ? killer_name : "an unknown attacker");
                (void)spawn_boom_id(t, store, player_x, player_y, 133, 0);
                player->alive = 0;
                player->deaths++;
                killed = 1;
                return killed;
            }
    }
    return killed;
}

/*
 * PE: none — fans the per-NPC pools at the player; the dëde 0x0100
 * no-hit flag is applied here in the other direction.
 */
int nov_traffic_apply_hits_player(nov_traffic *t,
                                  nov_player_vitals *player,
                                  float player_x,
                                  float player_y,
                                  float *player_vx,
                                  float *player_vy,
                                  float player_mass_tons,
                                  float player_max_speed,
                                  const nov_store *store)
{
    int ni;
    int killed = 0;

    if (t == NULL || player == NULL || !player->alive) {
        return 0;
    }
    for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
        nov_npc *n = &t->npcs[ni];

        if (!n->alive) {
            continue;
        }
        if (n->untouchable) {
            continue; /* the same flag, in the other direction */
        }
        if (nov_traffic_apply_combat_hits_player(
                t, &n->combat, n, n->name, n->is_hector, n->hector_mult,
                n->booty != 0u && !n->is_hector, player, player_x,
                player_y, player_vx, player_vy, player_mass_tons,
                player_max_speed, store)) {
            return 1;
        }
    }
    return killed;
}

/*
 * PE: FUN_004687b0 — match. Its FIRST arm reads the GOVERNMENT: a ship
 * whose govt carries Flags 0x0800 is a DERELICT — always disabled, a
 * boardable hulk (Wraith, Derelicts, the Association of Free Traders).
 * Its DEFENCE arm is the opposite: a non-player ship tied to a stellar
 * (def_stellar set) is never disabled, so a stellar's own defenders
 * cannot be hulked and boarded. Only past those does the armour
 * fraction decide, at a third of MaxArmor.
 */
int nov_npc_is_disabled(const nov_npc *n)
{
    float frac;
    float thr;
    if (n == NULL || !n->alive) {
        return 0;
    }
    if (n->disabled) {
        return 1;
    }
    if (n->no_disable) {
        return 1; /* gövt Flags 0x0800: a derelict is ALWAYS disabled */
    }
    if (n->def_stellar >= 128) {
        return 0; /* a stellar's defender cannot be hulked */
    }
    thr = nov_ship_disable_armor_frac(&n->cls);
    frac = n->max_armor > 0.0f ? (n->armor / n->max_armor) : 1.0f;
    return frac < thr ? 1 : 0;
}

/*
 * PE: FUN_00462850 — close, PE's include-disabled nearest-target scan is
 * what makes a hulk selectable to board; the crew > 0 gate is Bible and
 * the range cap is ours.
 */
int nov_traffic_find_boardable(const nov_traffic *t,
                               float player_x,
                               float player_y,
                               float range)
{
    int i;
    int best = -1;
    float best_d = range;
    if (t == NULL || range <= 0.0f) {
        return -1;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *n = &t->npcs[i];
        float dx, dy, d;
        if (!n->alive || n->role == 1) {
            continue;
        }
        /* Bible: crew 0 cannot be boarded (drones, etc.). */
        if (n->cls.crew <= 0) {
            continue;
        }
        if (!nov_npc_is_disabled(n)) {
            continue;
        }
        dx = n->body.x - player_x;
        dy = n->body.y - player_y;
        d = sqrtf(dx * dx + dy * dy);
        if (d < best_d) {
            best_d = d;
            best = i;
        }
    }
    return best;
}

/*
 * PE: FUN_00484230 — subset, the capture odds and what is aboard (rolled
 * by nov_board_roll); PE's plunder dialog FUN_00482940 is the caller's.
 */
int nov_traffic_board_attempt(nov_traffic *t,
                              int npc_index,
                              int player_crew,
                              int player_strength,
                              unsigned seed,
                              int *out_loot)
{
    nov_npc *n;
    int enemy_crew;
    int enemy_str;
    int capture_pct;
    unsigned r;

    if (out_loot) {
        *out_loot = 0;
    }
    if (t == NULL || npc_index < 0 || npc_index >= NOV_MAX_NPCS) {
        return 0;
    }
    n = &t->npcs[npc_index];
    if (!n->alive || !nov_npc_is_disabled(n) || n->cls.crew <= 0) {
        return 0;
    }

    enemy_crew = n->cls.crew > 0 ? (int)n->cls.crew : 1;
    enemy_str = n->cls.strength > 0 ? (int)n->cls.strength : 1;
    (void)enemy_crew;
    (void)enemy_str;
    if (player_crew < 1) {
        player_crew = 1;
    }
    if (player_strength < 1) {
        player_strength = 50;
    }

    /*
     * PE FUN_00484230 capture odds and FUN_00482940 loot roll
     * (docs/re/boarding.md) — no invented ratios.
     */
    {
        nov_board_in bin;
        nov_board_loot loot;
        memset(&bin, 0, sizeof(bin));
        bin.target = &n->cls;
        bin.booty = n->booty;
        bin.carried_credits = n->credits;
        bin.capturable = 1;
        bin.player_crew = player_crew;
        bin.player_strength = player_strength;
        bin.roll = seed;
        nov_board_roll(&bin, &loot);
        capture_pct = loot.capture_pct;

        /* Boarding is a crime against the victim's government. */
        nov_traffic_push_crime(t, n->gov, NOV_CRIME_BOARD);

        /* PE FUN_00482940 item 7: roll <= pct, not < — one point more
         * generous to the player than a strict compare every attempt. */
        r = seed % 100u;
        if ((int)r <= capture_pct) {
            return 1; /* capture */
        }
        /*
         * Otherwise the player plunders: PE offers cargo/money/outfits/fuel
         * with an escalating danger counter; the engine reports the money
         * value of one grab here and leaves the menu to the caller.
         */
        if (loot.credits > 0) {
            if (out_loot) {
                *out_loot = loot.credits;
            }
            return 2;
        }
        if (loot.cargo_qty > 0 || loot.fuel > 0) {
            if (out_loot) {
                *out_loot = 0;
            }
            return 2;
        }
    }
    return 0; /* nothing worth taking / repelled */
}
