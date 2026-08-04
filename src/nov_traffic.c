#include "nov_traffic.h"
#include "nov_outf.h"
#include "nov_traffic_internal.h"
#include "nov_rank.h"

#include "nov_ion.h"
#include "nov_rnd.h"

#include "nov_dude.h"
#include "nov_board.h"
#include "nov_legal.h"
#include "nov_endian.h"
#include "nov_rmap.h"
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
 * PE: FUN_004b0c20 — subset, the ship-table reset; PE's tables are
 * allocated once in Setup.c (FUN_004ac560) and only cleared here.
 */
void nov_traffic_init(nov_traffic *t)
{
    if (t == NULL) {
        return;
    }
    memset(t, 0, sizeof(*t));
    t->gate_used = -1; /* 0 is not a valid spöb id, but be explicit */
}

/*
 * PE: none — hands the pool what PE reads from globals (the combat
 * rating lives at DAT_00735444).
 */
void nov_traffic_set_player_record(nov_traffic *t, int kills,
                                   int rating_points)
{
    if (t == NULL) {
        return;
    }
    t->kill_count = kills > 0 ? kills : 0;
    t->rating_points = rating_points > 0 ? rating_points : 0;
}

/*
 * PE: none — same, for the terms CalcAIOdds reads out of globals.
 */
void nov_traffic_set_bits(nov_traffic *t, const struct nov_bits *bits)
{
    if (t != NULL) {
        t->bits = bits;
    }
}

/* PE: none — caches the player/base strengths CalcAIOdds reads. */
void nov_traffic_set_player_info(nov_traffic *t,
                                 const nov_govt_table *govts,
                                 int player_strength,
                                 int base_strength)
{
    if (t == NULL) {
        return;
    }
    t->govts = govts;
    t->player_strength = player_strength > 0 ? player_strength : 1;
    t->base_strength = base_strength > 0 ? base_strength : 1;
}

/*
 * PE: none — records which stellar the destination is, so the caller can
 * tell a berth from a gate; PE keeps the stellar index at ship+0x6c and
 * the gate case in the mapper.
 */
int nov_traffic_set_dest_spob(nov_traffic *t, int index, float x, float y,
                              nov_i16 spob_id, int is_gate)
{
    if (!nov_traffic_set_dest(t, index, x, y)) {
        return 0;
    }
    t->npcs[index].dest_spob = spob_id;
    t->npcs[index].dest_is_gate = is_gate ? 1 : 0;
    return 1;
}

/*
 * PE: none — hand-off so the caller, which owns the world, can light the
 * gate up.
 */
nov_i16 nov_traffic_take_gate_used(nov_traffic *t)
{
    nov_i16 g;

    if (t == NULL) {
        return -1;
    }
    g = t->gate_used;
    t->gate_used = -1;
    return g;
}

/*
 * PE: FUN_0040c790 — close, PE's handlers pick their own stellar and set
 * GoStel with the destination at ship+0x6c; here the caller supplies it.
 */
int nov_traffic_set_dest(nov_traffic *t, int index, float x, float y)
{
    nov_npc *n;
    if (t == NULL || index < 0 || index >= NOV_MAX_NPCS) {
        return 0;
    }
    n = &t->npcs[index];
    if (!n->alive) {
        return 0;
    }
    n->dest_x = x;
    n->dest_y = y;
    n->has_dest = 1;
    n->dest_spob = -1;
    n->dest_is_gate = 0;
    /* PE pairs the destination with the GoStel order. */
    if (n->ai_order == NOV_AIO_HIJACK || n->ai_order == NOV_AIO_WAIT) {
        n->ai_order = NOV_AIO_GOSTEL;
    }
    return 1;
}

/*
 * PE: none — exists because the destination pass is outside the AI here;
 * PE's handlers ask themselves (FUN_0040c790) inside the same gates.
 */
int nov_traffic_wants_dest(const nov_traffic *t, int index)
{
    const nov_npc *n;
    if (t == NULL || index < 0 || index >= NOV_MAX_NPCS) {
        return 0;
    }
    n = &t->npcs[index];
    if (!n->alive || n->role == 1 || n->disabled || n->has_dest) {
        return 0;
    }
    /*
     * A docked ship sits out its dwell before wanting anywhere new —
     * handing it a destination mid-dwell is what re-docked ships at
     * their own berth forever (PE gates every handler on the timer).
     */
    if (n->dock_dwell > 0.0f) {
        return 0;
    }
    /* Ships already fighting or leaving have somewhere to be. */
    if (n->ai_order == NOV_AIO_FIGHTSH || n->ai_order == NOV_AIO_HYPOUT ||
        n->ai_order == NOV_AIO_DEFRET || n->ai_order == NOV_AIO_INSPECT) {
        return 0;
    }
    return 1;
}

/*
 * PE: none — population counter for the churn cap.
 */
int nov_traffic_live_count(const nov_traffic *t)
{
    int i;
    int n = 0;
    if (t == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (t->npcs[i].alive && t->npcs[i].role != 1) {
            n++;
        }
    }
    return n;
}

/*
 * PE: FUN_00408150 — subset, states 3 FlyHypD / 4 HypJmp for the
 * departure half (a leaving carrier taking its wing is JmpPar); the
 * arrival pacing is the engine's, PE has no timed drip (pe-engine-map
 * R18).
 */
int nov_traffic_hyper_churn(nov_traffic *t,
                            const nov_store *store,
                            nov_i16 syst_id,
                            float cx,
                            float cy,
                            float dt,
                            float secs_per_arrival,
                            int max_ships,
                            float *accum)
{
    int i;
    int spawned = 0;

    if (t == NULL || dt <= 0.0f) {
        return 0;
    }
    /* Departures: a ship ordered HypOut leaves once it is well clear. */
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_npc *n = &t->npcs[i];
        float dx;
        float dy;
        if (!n->alive || n->role == 1) {
            continue;
        }
        if (n->ai_order != NOV_AIO_HYPOUT) {
            continue;
        }
        dx = n->body.x - cx;
        dy = n->body.y - cy;
        /* The PE's departure radius is 1000 px (_DAT_00575098 = 1e6,
         * the squared threshold), not 2200 — traffic vanished at more
         * than twice the distance here. */
        if (dx * dx + dy * dy > 1000.0f * 1000.0f) {
            int fi;
            printf("%s jumped out of the system.\n", n->name);
            /*
             * PE JmpPar (state 13): fighters hyper out with their
             * parent — a departing carrier takes its wing along.
             */
            for (fi = 0; fi < NOV_MAX_NPCS; fi++) {
                if (t->npcs[fi].alive && t->npcs[fi].parent == i) {
                    nov_traffic_despawn(t, fi);
                }
            }
            nov_traffic_despawn(t, i);
        }
    }

    /* Arrivals: paced by secs_per_arrival, capped by max_ships. */
    if (store == NULL || secs_per_arrival <= 0.0f || accum == NULL) {
        return 0;
    }
    *accum += dt;
    while (*accum >= secs_per_arrival) {
        *accum -= secs_per_arrival;
        if (nov_traffic_live_count(t) >= max_ships) {
            continue;
        }
        /* Arrive on the system edge, heading inward (PE JumpIn). */
        if (nov_traffic_spawn_system(t, store, syst_id, cx, cy, 1) == NOV_OK) {
            spawned++;
        }
    }
    return spawned;
}

/*
 * PE: FUN_00466fc0 — close, PE writes the per-system legal record inline
 * from ApplyShotDamage; we queue the crimes for the caller to apply.
 */
void nov_traffic_push_crime(nov_traffic *t, nov_i16 victim_govt, int crime)
{
    if (t == NULL || t->crime_count >= NOV_TRAFFIC_MAX_CRIMES) {
        return;
    }
    t->crimes[t->crime_count].victim_govt = victim_govt;
    t->crimes[t->crime_count].crime = crime;
    t->crime_count++;
}

/*
 * PE: none — drains the queue the PE has no need of.
 */
void nov_traffic_clear_crimes(nov_traffic *t)
{
    if (t != NULL) {
        t->crime_count = 0;
    }
}

/*
 * PE: FUN_0045d600 [RadarDraw] — subset, the FOF blip colours; PE gates
 * them on an IFF outfit (ModType 14) and blinks the current target.
 */
void nov_radar_blip_rgb(const nov_npc *n, int *out_r, int *out_g, int *out_b)
{
    /*
     * The PE's five categories (FUN_00465f00), in its order — the player
     * (cyan) is drawn separately, so an NPC blip is one of four: a
     * DISABLED ship (a preference triple, a mid grey stand-in here); one
     * currently ATTACKING the player (FUN_0040f6d0, pure red — NOT mere
     * government FOF); the player's own ESCORT (a preference triple,
     * green stand-in); or everything else (pure BLUE). There is no
     * "neutral yellow" — that category was ours.
     */
    int r = 0, g = 0, b = 255; /* default: pure blue */

    if (n != NULL) {
        if (n->disabled) {
            r = 128;
            g = 128;
            b = 128; /* DAT_00733b5c preference; grey stand-in */
        } else if (n->fof == NOV_FOF_HOSTILE &&
                   n->ai_state == NOV_AI_ENGAGE) {
            r = 255;
            g = 0;
            b = 0; /* is-attacking-the-player (0040f6d0 stand-in) */
        } else if (n->role == 1) {
            r = 0;
            g = 220;
            b = 0; /* DAT_00733b32 preference; escort green stand-in */
        }
    }
    if (out_r) {
        *out_r = r;
    }
    if (out_g) {
        *out_g = g;
    }
    if (out_b) {
        *out_b = b;
    }
}

/*
 * PE: none — releases our decoded sprites; PE's tables live for the
 * process (Setup.c FUN_004ac560).
 */
void nov_traffic_free(nov_traffic *t)
{
    int i;
    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_sprite_free(&t->npcs[i].sprite);
        nov_sprite_free(&t->npcs[i].alt);
        nov_sprite_free(&t->npcs[i].lights);
        nov_sprite_free(&t->npcs[i].glow);
        nov_combat_free(&t->npcs[i].combat);
    }
    /* fx borrow from the bööm cache; the cache is what owns the decodes. */
    for (i = 0; i < NOV_BOOM_CACHE; i++) {
        nov_sprite_free(&t->boom_sprite[i]);
        t->boom_have[i] = 0;
    }
    memset(t, 0, sizeof(*t));
}

/*
 * PE: FUN_004b3350 — subset, the player reset's shield, armor and fuel
 * fields (via FUN_00463550, FUN_004637a0 and GetMaxFuel); the rest of
 * that reset is ship state we keep elsewhere.
 */
void nov_player_vitals_init(nov_player_vitals *p, const nov_ship_class *cls)
{
    if (p == NULL) {
        return;
    }
    memset(p, 0, sizeof(*p));
    p->max_shields = (float)(cls && cls->shields > 0 ? cls->shields : 0);
    p->max_armor = (float)(cls && cls->armor > 0 ? cls->armor : 100);
    p->shields = p->max_shields;
    p->armor = p->max_armor;
    p->max_fuel = (cls && cls->fuel > 0) ? (int)cls->fuel : 100;
    p->fuel = p->max_fuel;
    p->radius = 18.0f;
    p->alive = 1;
    p->deaths = 0;
    /* Ionization limits come from the hull; outfits adjust them after. */
    p->ion = 0.0f;
    p->ionize_max = (cls != NULL) ? (int)cls->ionize_max : 0;
    p->deionize = (cls != NULL && cls->deionize > 0) ? (int)cls->deionize
                                                     : 100;
}

/*
 * PE: FUN_004b3350 — subset, the same top-up without re-reading the hull.
 */
void nov_player_vitals_refill(nov_player_vitals *p)
{
    if (p == NULL) {
        return;
    }
    p->ion = 0.0f;
    p->shields = p->max_shields;
    p->armor = p->max_armor;
    p->fuel = p->max_fuel;
    p->alive = 1;
}

/*
 * PE: FUN_00463680 — close, GetShieldRech and GetArmorRech (004638e0)
 * supply the per-frame rates; the player's ModType 5 / 29 boosters are
 * baked into the class before it gets here (audit A5).
 */
void nov_player_vitals_recharge(nov_player_vitals *p,
                                const nov_ship_class *cls,
                                float dt)
{
    float rate;
    if (p == NULL || !p->alive || dt <= 0.0f) {
        return;
    }
    /* PE/Bible: ShieldRech 1000 = 1 shield point per frame @ 30 Hz. */
    if (cls != NULL && cls->shield_rech > 0 && p->max_shields > 0.0f &&
        p->shields < p->max_shields) {
        rate = ((float)cls->shield_rech / 1000.0f) * NOV_TICK_HZ;
        p->shields += rate * dt;
        if (p->shields > p->max_shields) {
            p->shields = p->max_shields;
        }
    }
    if (cls != NULL && cls->armor_rech > 0 && p->max_armor > 0.0f &&
        p->armor < p->max_armor) {
        rate = ((float)cls->armor_rech / 1000.0f) * NOV_TICK_HZ;
        p->armor += rate * dt;
        if (p->armor > p->max_armor) {
            p->armor = p->max_armor;
        }
    }
}

/*
 * PE: none — resource decode for our renderer; PE loads shïp, shän and
 * the rlëD sheets into SpriteWorld at startup ("loading ship sprites").
 */
static int load_ship_visual(const nov_store *store,
                            nov_i16 ship_id,
                            nov_ship_class *cls,
                            nov_shan *shan,
                            nov_sprite *sp,
                            char *name,
                            size_t name_sz)
{
    nov_type t_ship;
    nov_type t_shan;
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *ship_ref;
    const nov_res_ref *shan_ref;
    const nov_res_ref *img;
    const nov_u8 *blob;
    nov_u32 len = 0;

    (void)nov_type_parse("ship", &t_ship);
    (void)nov_type_parse("shan", &t_shan);
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);

    ship_ref = nov_store_find(store, &t_ship, ship_id);
    shan_ref = nov_store_find(store, &t_shan, ship_id);
    if (ship_ref == NULL || shan_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ship_ref, &len);
    if (blob == NULL ||
        nov_ship_parse(cls, ship_id, ship_ref->name, blob, (size_t)len) !=
            NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    blob = nov_store_data(store, shan_ref, &len);
    if (blob == NULL || nov_shan_parse(shan, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    img = nov_store_find(store, &t_rled, shan->base_image_id);
    if (img == NULL) {
        img = nov_store_find(store, &t_rle8, shan->base_image_id);
    }
    if (img == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, img, &len);
    if (blob == NULL || nov_rle_decode(sp, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    if (name != NULL && name_sz > 0 && name != cls->name) {
        /* memmove: callers pass sibling members of one nov_npc, and
         * GCC's -Wrestrict cannot see that they never overlap. */
        size_t cn = strlen(cls->name);

        if (cn >= name_sz) {
            cn = name_sz - 1;
        }
        memmove(name, cls->name, cn);
        name[cn] = '\0';
    }
    return NOV_OK;
}

/*
 * PE: none — same, for the shän glow, light and alt sheets.
 */
static int load_glow_sprite(const nov_store *store,
                            nov_i16 image_id,
                            nov_sprite *out)
{
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || image_id < 128) {
        return NOV_ERR_ARG;
    }
    nov_sprite_free(out);
    memset(out, 0, sizeof(*out));
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);
    ref = nov_store_find(store, &t_rled, image_id);
    if (ref == NULL) {
        ref = nov_store_find(store, &t_rle8, image_id);
    }
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_rle_decode(out, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    return NOV_OK;
}

/*
 * PE: FUN_004259b0 — subset, PE spawns the whole dëde by probability;
 * this only reports its first usable hull, for callers that want one.
 */
nov_i16 nov_dude_first_ship(const nov_store *store, nov_i16 dude_id)
{
    nov_type t_dude;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    int i;

    (void)nov_type_parse("dude", &t_dude);
    ref = nov_store_find(store, &t_dude, dude_id);
    if (ref == NULL) {
        return -1;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || len < 40u) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        nov_i16 sid = nov_read_be16s(blob + 8 + (size_t)i * 2u);
        if (sid >= 128) {
            return sid;
        }
    }
    return -1;
}

/*
 * PE: FUN_0043b670 [HeadingFromTo] — match.
 */
float traffic_heading_to(float from_x, float from_y, float to_x, float to_y)
{
    float dx = to_x - from_x;
    float dy = to_y - from_y;
    float deg = atan2f(dx, -dy) * (float)(180.0 / M_PI);
    while (deg < 0.0f) {
        deg += 360.0f;
    }
    while (deg >= 360.0f) {
        deg -= 360.0f;
    }
    return deg;
}

/*
 * Signed shortest turn delta in (-180, 180].
 *
 * PE: none — arithmetic helper.
 */
static float angle_delta(float from_deg, float to_deg)
{
    float d = to_deg - from_deg;
    while (d > 180.0f) {
        d -= 360.0f;
    }
    while (d <= -180.0f) {
        d += 360.0f;
    }
    return d;
}

/*
 * PE: FUN_0046c7a0 [IsCloaked] — match.
 *
 * Three thresholds, all strictly greater-than, and all three read out of
 * the binary rather than guessed: 24 at 0x00575840, 8 at 0x00575844 and
 * 16 at 0x00575848. Above 24 while engaging, above 8 while fading out,
 * above 16 otherwise. The asymmetry is the point — a ship is hidden late
 * on the way in and early on the way out, so decloaking to shoot costs
 * real time.
 */
int nov_cloak_level_hides(float level, int dir)
{
    if (level > 24.0f && dir >= 0) {
        return 1;
    }
    if (level > 8.0f && dir < 0) {
        return 1;
    }
    return level > 16.0f;
}

/*
 * PE: FUN_0046c7a0 — match.
 */
int nov_npc_cloaked(const nov_npc *n)
{
    if (n == NULL) {
        return 0;
    }
    /*
     * A ship under somebody else's area cloak has no device of its own
     * and is hidden all the same, so the level is what counts, not the
     * hardware.
     */
    if (!n->has_cloak && !n->cloak_forced && n->cloak <= 0.0f) {
        return 0;
    }
    return nov_cloak_level_hides(n->cloak, n->cloak_dir);
}

/* PE: FUN_0046c7a0 — match. */
int nov_player_cloaked(const nov_player_vitals *v)
{
    if (v == NULL || !v->has_cloak) {
        return 0;
    }
    return nov_cloak_level_hides(v->cloak, v->cloak_dir);
}

/* PE: HandleShip 00434260 — close, its cloak block. */
void nov_player_cloak_step(nov_player_vitals *v, float dt)
{
    int want;

    if (v == NULL || !v->has_cloak || dt <= 0.0f) {
        if (v != NULL && !v->has_cloak) {
            v->cloak = 0.0f;
            v->cloak_dir = -1;
        }
        return;
    }
    want = v->cloak_want;
    /*
     * "Cloak deactivates when ship takes damage". Four of the six stock
     * devices say so, both Cloaking Organs among them, which is what
     * makes a Vell-os pilot's cloak a way out of a fight rather than a
     * way to stay in one.
     */
    if (v->cloak_took_hit) {
        v->cloak_took_hit = 0;
        if (((unsigned)v->cloak_mod_val & NOV_CLOAK_OFF_ON_HIT) != 0) {
            want = 0;
        }
    }
    /*
     * A shield-draining cloak needs the shields in hand before it will
     * engage — the PE compares the drain against the shields and gives
     * up when it is short, which is what makes a shield cloak useless in
     * the middle of a fight.
     */
    if (want && v->cloak_shield_drain > 0 &&
        v->shields < (float)v->cloak_shield_drain) {
        want = 0;
    }
    if (want && v->cloak_fuel_drain > 0 && v->fuel <= 0) {
        want = 0;
    }
    /*
     * "Immediately drops shields on activation" — the Fed and Rebel
     * devices, which is the whole reason they are free to run. Charged
     * once, on the frame the cloak starts coming up.
     */
    if (want && !v->cloak_engaged &&
        ((unsigned)v->cloak_mod_val & NOV_CLOAK_DROP_SHIELDS) != 0) {
        v->shields = 0.0f;
    }
    v->cloak_engaged = want;
    v->cloak_want = want;
    v->cloak_dir = want ? 1 : -1;
    /*
     * One level a frame, the same rate NPCs use. This number is OURS.
     *
     * The PE's own rate has been looked for and not found, so save the
     * next reader the search: the level lives at ship +0x64 and is read
     * by IsCloaked (FUN_0046c7a0) and by Decloak (FUN_00468190), but it
     * is not written by anything in the frame. FUN_00419210 is the
     * frame's whole per-object sweep and EVERY one of its passes has now
     * been read: HandleShip, FUN_00428340 (per ship), the HandleShot
     * walk, FUN_0042cd10 (stellar sprites), FUN_0042e160 (effects),
     * FUN_0042c660 (explosions), FUN_0042c1b0 (debris), FUN_0042d890
     * (stellar defence fire), FUN_00436910 (asteroids), FUN_0042e590
     * (starfield), FUN_0042eac0 and FUN_0042ede0 (the two bracket
     * overlays). None touches +0x64. Neither do FUN_004680d0 (Cloak) or
     * FUN_00468190 (Decloak), which set only the direction at +0xc8d8,
     * nor FUN_00411d00, which decides whether to cloak and never how
     * fast.
     *
     * What is left is the sprite layer itself — SpriteWorld — which is
     * where a fade would naturally be integrated and which is a
     * placeholder in this port.
     *
     * Until that rate is known, wëap ModVal 0x0001 "faster fading"
     * cannot be implemented without inventing a multiplier, and both
     * Cloaking Organs set it.
     */
    v->cloak += (want ? 1.0f : -1.0f) * dt * 30.0f;
    if (v->cloak > 32.0f) {
        v->cloak = 32.0f;
    }
    if (v->cloak < 0.0f) {
        v->cloak = 0.0f;
    }
    if (!nov_player_cloaked(v)) {
        return;
    }
    if (v->cloak_shield_drain > 0) {
        v->shields -= (float)v->cloak_shield_drain * dt;
        if (v->shields < 0.0f) {
            v->shields = 0.0f;
        }
    }
    if (v->cloak_fuel_drain > 0) {
        /* Fuel is a whole number, so the fraction is carried over. */
        v->cloak_fuel_tenths +=
            (int)((float)v->cloak_fuel_drain * dt * 10.0f + 0.5f);
        while (v->cloak_fuel_tenths >= 10 && v->fuel > 0) {
            v->fuel--;
            v->cloak_fuel_tenths -= 10;
        }
    }
}

/*
 * The cloak an NPC flies comes from its class default outfits; the
 * afterburner does NOT — FUN_0046b260 reads shïp Flags2 alone:
 *
 *   0x0400 refuses outright;
 *   0x0040 always grants;
 *   0x0020 grants when rnd(1344) + 256 <= rating / shuttle-Strength,
 *          the rating being the player's accumulator (rating_points).
 *
 * So late-game traffic — as the accumulator climbs past 256 x the
 * shuttle's Strength — starts outrunning the player, which reading it
 * off a ModType-15 default outfit never did.
 *
 * PE: FUN_0046b260 — match, the afterburner arm; the cloak nibbles are
 * GetCloakFuelDrain 00464db0.
 */
static void resolve_default_outfits(nov_traffic *t, nov_npc *n,
                                    const nov_store *store)
{
    int i;
    nov_type t_outf;
    unsigned f2;

    if (n == NULL || store == NULL) {
        return;
    }
    f2 = n->cls.flags2;
    if ((f2 & 0x0400u) != 0u) {
        n->has_afterburner = 0;
    } else if ((f2 & 0x0040u) != 0u) {
        n->has_afterburner = 1;
    } else if ((f2 & 0x0020u) != 0u && t != NULL) {
        /* shipclass[0] is the Shuttle (id 128); its Strength gates it. */
        int base = 1;
        nov_type t_ship;
        const nov_res_ref *sref;

        if (nov_type_parse("ship", &t_ship) == NOV_OK &&
            (sref = nov_store_find(store, &t_ship, 128)) != NULL) {
            const nov_u8 *sb;
            nov_u32 sl = 0;
            nov_ship_class shuttle;

            sb = nov_store_data(store, sref, &sl);
            if (sb != NULL &&
                nov_ship_parse(&shuttle, 128, sref->name, sb, (size_t)sl) ==
                    NOV_OK &&
                shuttle.strength > 0) {
                base = shuttle.strength;
            }
        }
        n->has_afterburner =
            nov_rnd(0x540) + 0x100 <= t->rating_points / base ? 1 : 0;
    }

    (void)nov_type_parse("outf", &t_outf);
    for (i = 0; i < 8; i++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        if (n->cls.default_outf_count[i] <= 0 ||
            n->cls.default_outf_id[i] < 128) {
            continue;
        }
        ref = nov_store_find(store, &t_outf, n->cls.default_outf_id[i]);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, n->cls.default_outf_id[i], ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        {
            /* Any of the four mod slots may carry the cloak (#51). */
            nov_i16 cv = 0;

            if (nov_outf_find_mod(&item, NOV_MOD_CLOAK, &cv)) {
                n->has_cloak = 1;
                n->cloak_fuel_drain = (cv >> 4) & 0xf;
                n->cloak_shield_drain = (cv >> 8) & 0xf;
                n->cloak_mod_val = cv;
            }
        }
    }
}

/*
 * PE: FUN_004254b0 — close, PE's ship-slot allocator and field init,
 * including the Skill speed roll FUN_0046b870; the sprite and weapon
 * loading is ours, and the FOF here is still the ship-id heuristic that
 * nov_traffic_refresh_fof overwrites.
 */
int nov_traffic_spawn_ship(nov_traffic *t,
                           const nov_store *store,
                           nov_i16 ship_id,
                           float x,
                           float y,
                           float heading)
{
    int i;
    nov_npc *n;
    float hx;
    float hy;

    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (!t->npcs[i].alive) {
            break;
        }
    }
    if (i >= NOV_MAX_NPCS) {
        return NOV_ERR_NOMEM;
    }
    n = &t->npcs[i];
    memset(n, 0, sizeof(*n));
    n->def_stellar = -1;
    nov_combat_init(&n->combat);
    if (load_ship_visual(store, ship_id, &n->cls, &n->shan, &n->sprite, n->name,
                         sizeof(n->name)) != NOV_OK) {
        return NOV_ERR_NOTFOUND;
    }
    n->has_glow = 0;
    n->glow_w = 0;
    n->glow_h = 0;
    if (n->shan.glow_image_id >= 128) {
        if (load_glow_sprite(store, n->shan.glow_image_id, &n->glow) ==
            NOV_OK) {
            n->has_glow = 1;
            n->glow_w = n->shan.glow_x_size > 0 ? n->shan.glow_x_size
                                                : n->glow.width;
            n->glow_h = n->shan.glow_y_size > 0 ? n->shan.glow_y_size
                                                : n->glow.height;
        }
    }
    n->has_alt = 0;
    if (n->shan.alt_image_id >= 128 &&
        load_glow_sprite(store, n->shan.alt_image_id, &n->alt) == NOV_OK) {
        n->has_alt = 1;
    }
    n->has_lights = 0;
    n->lights_w = 0;
    n->lights_h = 0;
    if (n->shan.light_image_id >= 128) {
        if (load_glow_sprite(store, n->shan.light_image_id, &n->lights) ==
            NOV_OK) {
            n->has_lights = 1;
            n->lights_w = n->shan.light_x_size > 0 ? n->shan.light_x_size
                                                   : n->lights.width;
            n->lights_h = n->shan.light_y_size > 0 ? n->shan.light_y_size
                                                   : n->lights.height;
        }
    }
    (void)nov_combat_load_ship(&n->combat, store, &n->cls);
    nov_body_init(&n->body, x, y, heading);
    n->ship_id = ship_id;
    n->max_shields = (float)(n->cls.shields > 0 ? n->cls.shields : 0);
    n->max_armor = (float)(n->cls.armor > 0 ? n->cls.armor : 1);
    n->shields = n->max_shields;
    n->armor = n->max_armor;
    hx = (float)(n->shan.base_x_size > 0 ? n->shan.base_x_size : 32);
    hy = (float)(n->shan.base_y_size > 0 ? n->shan.base_y_size : 32);
    n->radius = (hx < hy ? hx : hy) * 0.40f;
    if (n->radius < 10.0f) {
        n->radius = 10.0f;
    }
    n->aggro_range = 900.0f;
    n->fire_range = 650.0f;
    n->ai_state = NOV_AI_CRUISE;
    /* Heuristic FOF until gövt tables: even ship IDs tend trader/friendly. */
    n->fof = ((int)ship_id % 3 == 0) ? NOV_FOF_FRIENDLY : NOV_FOF_HOSTILE;
    n->courage = 0.35f;
    /*
     * Courage class from rnd(3) ^ 2 (PE nov_ai_move_init): the XOR maps
     * {0,1,2} to {2,3,0}, so class 1 — the 0.30 timid retreat tier — is
     * NEVER rolled for ordinary traffic; ships are brave (2), fearless
     * (0/3), and none are the jumpy kind. Deterministic per spawn.
     */
    n->courage_class = (int)((unsigned)ship_id * 2654435761u >> 13) % 3;
    n->courage_class ^= 2;
    n->role = 0;
    n->misn_slot = -1;
    n->misn_id = -1;
    n->misn_ordinal = 0;
    n->parent = -1;
    n->pers_id = -1;
    n->dock_dwell = 0.0f;
    n->docked_at = -1;
    n->dest_spob = -1;
    n->board_victim = -1;
    n->cloak_dir = -1;
    resolve_default_outfits(t, n, store);
    /*
     * PE FUN_004254b0: ship+0x40 = FUN_0046b870(class) — per-ship speed
     * factor uniform in [1−V/100, 1+V/100], V = shïp Skill (1..50).
     */
    {
        int v = n->cls.skill_var >= 1 ? n->cls.skill_var : 1;
        if (v > 50) {
            v = 50;
        }
        n->speed_mult =
            (float)(nov_rnd(2 * v + 1) + 100 - v) * 0.01f;
    }
    n->alive = 1;
    return i;
}

/*
 * PE: none — wrapper that stamps FOF and role onto a fresh slot.
 */
int nov_traffic_spawn_special(nov_traffic *t,
                              const nov_store *store,
                              nov_i16 ship_id,
                              float x,
                              float y,
                              float heading,
                              int fof,
                              int role)
{
    /*
     * The spawn reports which slot it filled. This used to hunt for it by
     * matching hull, role and position, which picks the wrong ship when a
     * live one of the same class sits at the same spot — exactly what the
     * mission ship-swap does, where the replacement appears on top of the
     * victim it is about to replace.
     */
    int i = nov_traffic_spawn_ship(t, store, ship_id, x, y, heading);

    if (i < 0) {
        return -1;
    }
    t->npcs[i].fof = fof;
    t->npcs[i].role = role;
    if (fof == NOV_FOF_HOSTILE) {
        t->npcs[i].ai_state = NOV_AI_ENGAGE;
    }
    return i;
}

/*
 * PE: FUN_00421fd0 — match, the stellar defender launch: it comes off
 * the stellar at FULL SPEED on its OWN random heading (GetMaxSpeed then
 * add_polar(rnd(360), maxSpeed)), marked with the stellar and set on
 * the player. The caller's heading only orients the hull; the velocity
 * is the defender's own. The hull is the dëde's first ship rather than
 * a weighted pick.
 */
int nov_traffic_launch_defender(nov_traffic *t,
                                const nov_store *store,
                                nov_i16 dude_id,
                                nov_i16 spob_id,
                                nov_i16 govt,
                                float x,
                                float y,
                                int heading_deg)
{
    nov_i16 ship_id;
    int slot;

    if (t == NULL || dude_id < 128) {
        return -1;
    }
    /*
     * The hull is a WEIGHTED pick over the dëde's ship list (FUN_00421fd0
     * -> FUN_0046b4b0), not its first ship — a multi-ship defence dëde
     * launches a random member. #51.
     */
    {
        nov_dude dude;

        if (nov_dude_load(&dude, store, dude_id) == NOV_OK) {
            ship_id = nov_dude_pick_ship(&dude, (unsigned)(x * 3.0f + y));
        } else {
            ship_id = nov_dude_first_ship(store, dude_id);
        }
    }
    if (ship_id < 0) {
        return -1;
    }
    slot = nov_traffic_spawn_special(t, store, ship_id, x, y,
                                     (float)heading_deg, NOV_FOF_HOSTILE, 0);
    if (slot < 0) {
        return -1;
    }
    {
        nov_npc *n = &t->npcs[slot];

        float ms = 0.0f;
        float rad;
        int rh = nov_rnd(360);

        const nov_govt *dg =
            govt >= 128 ? nov_govt_get(t->govts, govt) : NULL;

        n->def_stellar = spob_id;
        n->gov = govt;
        n->no_disable = dg != NULL && (dg->flags & NOV_GOVT_NO_RECORD) != 0u;
        /* Full speed on the defender's own random heading (0042216d). */
        nov_ship_motion_params(&n->cls, &ms, NULL, NULL);
        rad = (float)rh * (float)(M_PI / 180.0);
        n->body.vx = ms * (float)sin((double)rad);
        n->body.vy = -ms * (float)cos((double)rad);
        n->body.heading_deg = (float)rh;
        n->ai_state = NOV_AI_ENGAGE;
        n->ai_order = NOV_AIO_DEFRET;
    }
    return slot;
}

/*
 * PE: none — publishes what PE reads from the player's outfits
 * (ModTypes 33-36) at each jam roll.
 */
void nov_traffic_set_player_jam(nov_traffic *t, const int *jam,
                                int (*rnd)(int))
{
    int i;

    if (t == NULL) {
        return;
    }
    t->jam_roll = rnd;
    if (jam == NULL) {
        t->player_jam_set = 0;
        return;
    }
    t->player_jam_set = 0;
    for (i = 0; i < 4; i++) {
        t->player_jam[i] = jam[i];
        if (jam[i] > 0) {
            t->player_jam_set = 1;
        }
    }
}

/*
 * PE: none — scans for the marker nov_traffic_launch_defender set
 * (PE's ship+0x8c).
 */
int nov_traffic_defenders_alive(const nov_traffic *t, nov_i16 spob_id)
{
    int i;

    if (t == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (t->npcs[i].alive && t->npcs[i].def_stellar == spob_id) {
            return 1;
        }
    }
    return 0;
}

/*
 * TODO(RE): find the PE function that fills a pickup slot. The table is
 * DAT_005914a8 — 0x40 records of 0x28 (+0x04 position, +0x14 lifetime,
 * +0x24 live), allocated in Setup.c (FUN_004ac560) and read by the Scoop
 * state in FUN_00408150; the write side has not been located.
 */
int nov_traffic_spawn_pickup(nov_traffic *t, float x, float y, int tons,
                             float life)
{
    int i;
    if (t == NULL || tons <= 0) {
        return -1;
    }
    for (i = 0; i < NOV_MAX_PICKUPS; i++) {
        if (!t->pickups[i].alive) {
            t->pickups[i].alive = 1;
            t->pickups[i].x = x;
            t->pickups[i].y = y;
            t->pickups[i].vx = 0.0f;
            t->pickups[i].vy = 0.0f;
            t->pickups[i].tons = tons;
            t->pickups[i].life = life > 0.0f ? life : 60.0f;
            t->pickups[i].from_asteroid = 0;
            t->pickups[i].commodity = -1;
            return i;
        }
    }
    return -1;
}

/*
 * PE: FUN_0041f800 [SpawnCargoPod] — close; see nov_traffic.h. The
 * scatter and the life match now, but the PE also walks the pod's
 * POSITION back off the tail before it touches the velocity —
 * 0043b4a0(heading + 180, round(sprite span * 0.5), slot + 4) — so its
 * pods start half a sprite behind the ship and ours start stacked on the
 * ship's centre. That needs the hull's sprite span, which this call does
 * not carry.
 */
int nov_traffic_spawn_pickup_v(nov_traffic *t, float x, float y, float vx,
                               float vy, float heading_deg, int tons)
{
    int slot = nov_traffic_spawn_pickup(t, x, y, tons, 0.0f);
    float away;
    float push;

    if (slot < 0) {
        return -1;
    }
    /* Life is rnd(90) + 180 frames at 30 Hz: six to nine seconds. */
    t->pickups[slot].life = (float)(nov_rnd(90) + 180) / 30.0f;
    /*
     * The push goes off the ship's tail, scattered. Two independent
     * rolls make the angle — rnd(30) added, rnd(15) taken away — so the
     * spread is 45 degrees wide and its mean sits 7.5 degrees off the
     * tail, not centred on it. The heading is truncated to a whole
     * degree first (0041fa7d), and the speed is (rnd(40) + 30) / 100.
     */
    away = (float)(int)heading_deg + 180.0f +
           (float)(nov_rnd(30) - nov_rnd(15));
    push = (float)(nov_rnd(40) + 30) / 100.0f;
    /*
     * The push uses the engine's add_polar convention (FUN_0043b4a0,
     * every other site): x += sin(a) x mag, y -= cos(a) x mag. Using
     * cos/sin the other way round pushed the pod 90 degrees rotated and
     * mirrored off its intended tail direction. #51.
     */
    {
        double rad = (double)away * 3.14159265358979323846 / 180.0;

        t->pickups[slot].vx = vx + push * (float)sin(rad);
        t->pickups[slot].vy = vy - push * (float)cos(rad);
    }
    return slot;
}

/*
 * PE: Bible röid YieldType — close, an ore box is a pickup tagged with
 * the asteroid's commodity and needing a mining scoop; the underlying
 * slot fill carries the TODO on nov_traffic_spawn_pickup.
 */
int nov_traffic_spawn_ore(nov_traffic *t, float x, float y, int tons,
                          float life, int commodity)
{
    /*
     * spawn_pickup returns the slot it filled, or -1. Testing it against
     * NOV_OK (which is 0) treated every slot but the first as an error and
     * returned before the tagging below, so ore past the first box was
     * scoopable without a mining scoop and credited as commodity 0.
     */
    int slot = nov_traffic_spawn_pickup(t, x, y, tons, life);

    if (slot < 0) {
        return slot;
    }
    t->pickups[slot].from_asteroid = 1;
    t->pickups[slot].commodity = commodity;
    return NOV_OK;
}

/*
 * PE: FUN_00408150 — subset, the Scoop state's scan of the pickup table
 * for the nearest live entry.
 */
int nov_traffic_nearest_pickup(const nov_traffic *t, float x, float y,
                               float *out_dist)
{
    int i;
    int best = -1;
    float best_d = 1.0e12f;
    if (t == NULL) {
        return -1;
    }
    /* PE scans the whole table and keeps the nearest live entry. */
    for (i = 0; i < NOV_MAX_PICKUPS; i++) {
        float dx;
        float dy;
        float d;
        if (!t->pickups[i].alive || t->pickups[i].life <= 0.0f) {
            continue;
        }
        dx = t->pickups[i].x - x;
        dy = t->pickups[i].y - y;
        d = sqrtf(dx * dx + dy * dy);
        if (d < best_d) {
            best_d = d;
            best = i;
        }
    }
    if (best >= 0 && out_dist != NULL) {
        *out_dist = best_d;
    }
    return best;
}

/*
 * PE: FUN_00408150 — subset, the collection at the end of the Scoop
 * state, reduced to freeing the slot and reporting the tonnage.
 */
int nov_traffic_take_pickup(nov_traffic *t, int idx)
{
    int tons;
    if (t == NULL || idx < 0 || idx >= NOV_MAX_PICKUPS ||
        !t->pickups[idx].alive) {
        return 0;
    }
    tons = t->pickups[idx].tons;
    t->pickups[idx].alive = 0;
    return tons;
}

/*
 * PE: FUN_0041cf40 [MisnShipSpawn] — close. It has NO victim: it
 * allocates a fresh slot, honours a mission's pinned ShipType, and
 * otherwise walks the dëde twice (enabled hulls first). It despawns
 * nothing. Our `victim` argument is the engine's own accounting — the
 * ship being replaced in a mission's roster — and the caller decides
 * its fate; we no longer destroy a live NPC the original leaves flying.
 * PE keeps the mïsn runtime linkage this does not.
 */
int nov_traffic_swap_mission_ship(nov_traffic *t,
                                  const nov_store *store,
                                  int victim,
                                  nov_i16 dude_id,
                                  int fof)
{
    nov_dude dude;
    nov_i16 ship_id;
    int idx;
    nov_npc *old;
    nov_npc *fresh;

    if (t == NULL || store == NULL || victim < 0 || victim >= NOV_MAX_NPCS) {
        return -1;
    }
    old = &t->npcs[victim];
    if (!old->alive) {
        return -1;
    }
    /* PE picks the hull from the mission's dëde ship list. */
    if (dude_id < 128 || nov_dude_load(&dude, store, dude_id) != NOV_OK) {
        return -1;
    }
    ship_id = nov_dude_pick_ship(&dude, (unsigned)(victim * 31 + 7));
    if (ship_id < 128) {
        return -1;
    }
    idx = nov_traffic_spawn_special(t, store, ship_id, old->body.x,
                                    old->body.y, old->body.heading_deg, fof,
                                    2);
    if (idx < 0) {
        return -1;
    }
    /* PE copies position, velocity and heading onto the new hull. */
    fresh = &t->npcs[idx];
    fresh->body.vx = old->body.vx;
    fresh->body.vy = old->body.vy;
    fresh->body.heading_deg = old->body.heading_deg;
    fresh->gov = dude.govt;
    {
        const nov_govt *dg =
            dude.govt >= 128 ? nov_govt_get(t->govts, dude.govt) : NULL;

        fresh->no_disable =
            dg != NULL && (dg->flags & NOV_GOVT_NO_RECORD) != 0u;
    }
    if (dude.ai_type > 0) {
        fresh->ai_type = dude.ai_type;
    }
    /*
     * The original keeps flying — FUN_0041cf40 despawns nobody. The
     * caller that wanted a slot returned gets the fresh one; whether
     * the victim leaves is the mission's business, not the spawner's.
     */
    return idx;
}

/*
 * PE: FUN_0046ac50 — subset, the përs 0x3ff spawn; the ×2 speed is
 * GetMaxSpeed's _DAT_005757a8 term and the damage tiers belong to
 * ApplyShotDamage (audit A1/A4).
 */
int nov_traffic_spawn_hector(nov_traffic *t,
                             const nov_store *store,
                             nov_i16 ship_id,
                             float x,
                             float y,
                             int dmg_mult)
{
    int idx = nov_traffic_spawn_special(t, store, ship_id, x, y, 0.0f,
                                        NOV_FOF_HOSTILE, 0);
    nov_npc *n;
    if (idx < 0) {
        return -1;
    }
    n = &t->npcs[idx];
    n->is_hector = 1;
    n->hector_mult = dmg_mult >= 1 ? dmg_mult : 1;
    n->ai_type = NOV_AITYPE_INTERCEPTOR; /* PE sets +0x88 = 4 */
    n->gov = -1;                         /* PE sets +0x98 = -1 */
    n->courage = 0.0f;                   /* never flees */
    /* PE GetMaxSpeed ×2 for person 0x3ff (_DAT_005757a8). */
    n->cls.speed = (nov_i16)(n->cls.speed * 2);
    snprintf(n->name, sizeof(n->name), "%s", "Captain Hector");
    return idx;
}

/*
 * PE: none — helper over traffic_heading_to.
 */
float nov_npc_heading_err(const nov_npc *n, float tx, float ty)
{
    float want;
    if (n == NULL) {
        return 0.0f;
    }
    want = traffic_heading_to(n->body.x, n->body.y, tx, ty);
    return angle_delta(n->body.heading_deg, want);
}

/*
 * PE: FUN_00462bd0 — close, the nearest-ship scan that skips the
 * player's own escorts and the cloaked; PE compares squared distance and
 * also drops the dying and the disabled.
 */
static int traffic_nearest_at(const nov_traffic *t,
                              float x,
                              float y,
                              int exclude_index,
                              int hostile_only,
                              float *out_dist)
{
    int i;
    int best = -1;
    float best_d = 1.0e12f;
    if (t == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *o = &t->npcs[i];
        float dx;
        float dy;
        float d;
        if (i == exclude_index || !o->alive) {
            continue;
        }
        if (hostile_only) {
            if (o->role == 1) {
                continue; /* other escorts */
            }
            if (o->fof != NOV_FOF_HOSTILE) {
                continue;
            }
        }
        if (nov_npc_cloaked(o)) {
            continue; /* PE cannot target cloaked ships */
        }
        dx = o->body.x - x;
        dy = o->body.y - y;
        d = sqrtf(dx * dx + dy * dy);
        if (d < best_d) {
            best_d = d;
            best = i;
        }
    }
    if (out_dist != NULL && best >= 0) {
        *out_dist = best_d;
    }
    return best;
}

/*
 * PE: none — wrapper over traffic_nearest_at.
 */
int nov_traffic_nearest_hostile_at(const nov_traffic *t,
                                   float x,
                                   float y,
                                   int exclude_index,
                                   float *out_dist)
{
    return traffic_nearest_at(t, x, y, exclude_index, 1, out_dist);
}

/*
 * PE: none — wrapper over traffic_nearest_at.
 */
int nov_traffic_nearest_ship_at(const nov_traffic *t,
                                float x,
                                float y,
                                int exclude_index,
                                float *out_dist)
{
    return traffic_nearest_at(t, x, y, exclude_index, 0, out_dist);
}

/*
 * Player target selection — PE FUN_00461bd0 / FUN_00461f60 (cycle) and
 * FUN_00462bd0 / FUN_00462850 (nearest). See docs/re/keys.md.
 *
 * A candidate must be alive, uncloaked, and not one of the player's own
 * escorts unless the caller asks for them. Being disabled disqualifies a
 * ship from the plain nearest-ship search but not from the cycle, which
 * is what lets `alt` reach a derelict you mean to board.
 *
 * PE: FUN_00461bd0 — subset, the candidate test: alive (ship+0xb8), not
 * cloaked, escorts only when the modifier asks. The PE's two further
 * gates — the candidate in the player's system and not in its death
 * throes — have no counterpart state here: our pool is a single system
 * and a ship is removed the frame it dies, so there is no dying-but-
 * targetable window to exclude.
 */
static int target_ok(const nov_npc *o, int include_escorts,
                     int include_disabled)
{
    if (o == NULL || !o->alive) {
        return 0;
    }
    if (nov_npc_cloaked(o)) {
        return 0;
    }
    if (o->role == 1 && !include_escorts) {
        return 0;
    }
    if (o->disabled && !include_disabled) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_00461bd0 — close, the forward walk (FUN_00461f60 is PE's
 * backward twin); PE stops at slot 0x3f and leaves `cur` alone when
 * nothing qualifies, where this wraps the ring and returns -1.
 */
int nov_traffic_target_cycle(const nov_traffic *t,
                             int cur,
                             int include_escorts,
                             int backward)
{
    int step = backward ? -1 : 1;
    int i;

    if (t == NULL) {
        return -1;
    }
    /*
     * The PE walks outward from the current slot and stops at the first
     * candidate, so a full lap lands back where it started rather than
     * on -1. Starting from -1 walks the whole array; going backward from
     * -1 starts at the top end.
     */
    if (cur < 0 || cur >= NOV_MAX_NPCS) {
        cur = backward ? NOV_MAX_NPCS : -1;
    }
    for (i = 1; i <= NOV_MAX_NPCS; i++) {
        int idx = cur + i * step;

        while (idx < 0) {
            idx += NOV_MAX_NPCS;
        }
        idx %= NOV_MAX_NPCS;
        if (target_ok(&t->npcs[idx], include_escorts, 1)) {
            return idx;
        }
    }
    return -1;
}

/*
 * PE: FUN_00462bd0 / FUN_00462850 — close, the two nearest-ship walks.
 *
 * Plain R (FUN_00462bd0) takes the nearest HOSTILE: the PE accepts a
 * candidate only if 0040f6d0 says it is alive, undisabled, unbusy and
 * aiming at the player, or if it is fighting a live player escort. Our
 * per-ship model keeps a friend-or-foe standing rather than the PE's
 * live target links, so "hostile to the player" stands in for both
 * arms — a passing trader or your own government's patrol is never
 * offered.
 *
 * The `any` variant (FUN_00462850, Alt) drops the hostility gate AND
 * the disabled test — which is how a derelict gets selected for
 * boarding — but skips ships still emerging from hyperspace
 * (order 21, via FUN_004159c0).
 */
int nov_traffic_target_nearest(const nov_traffic *t,
                               float x,
                               float y,
                               int any,
                               float *out_dist)
{
    int i;
    int best = -1;
    float best_d = 0.0f;

    if (t == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *o = &t->npcs[i];
        float dx;
        float dy;
        float d2;

        if (!target_ok(o, 0, any)) {
            continue;
        }
        if (!any && o->fof != NOV_FOF_HOSTILE) {
            continue;
        }
        if (any && o->ai_order == NOV_AIO_EMERGE) {
            continue;
        }
        dx = o->body.x - x;
        dy = o->body.y - y;
        d2 = dx * dx + dy * dy; /* PE compares squared distance */
        if (best < 0 || d2 < best_d) {
            best_d = d2;
            best = i;
        }
    }
    if (out_dist != NULL && best >= 0) {
        *out_dist = sqrtf(best_d);
    }
    return best;
}

/*
 * PE: none — slot-reuse guard for a stored index; PE clears ship+0x70
 * explicitly (Alt+N at 0044b824) rather than re-testing it.
 */
int nov_traffic_target_valid(const nov_traffic *t, int index)
{
    if (t == NULL || index < 0 || index >= NOV_MAX_NPCS) {
        return 0;
    }
    /*
     * Deliberately not target_ok: a ship you already have selected stays
     * selected when it cloaks or is disabled — the PE keeps drawing its
     * panel, and dropping the lock on a kill you are lining up would be
     * worse than showing a cloaked contact. Only death clears it.
     */
    return t->npcs[index].alive;
}

/*
 * PE: none — wrapper that reads a ship's own position out of the table.
 */
int nov_traffic_nearest_hostile(const nov_traffic *t,
                                int self_index,
                                float *out_dist)
{
    const nov_npc *self;
    if (t == NULL || self_index < 0 || self_index >= NOV_MAX_NPCS) {
        return -1;
    }
    self = &t->npcs[self_index];
    if (!self->alive) {
        return -1;
    }
    return nov_traffic_nearest_hostile_at(t, self->body.x, self->body.y,
                                          self_index, out_dist);
}

/*
 * PE: FUN_0041ba80 [SpawnSystemTraffic] — close: the same dude pick,
 * class/govt/AiType inheritance and the ±750 spawn box around the
 * system origin; the AvgShips count handling and the fallback hull
 * list are ours, and the AiType-3 at-a-stellar start is not kept.
 * FUN_004259b0 is a caller of this fill.
 */
int nov_traffic_spawn_system(nov_traffic *t,
                             const nov_store *store,
                             nov_i16 syst_id,
                             float cx,
                             float cy,
                             int count)
{
    nov_type t_syst;
    const nov_res_ref *sref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_syst syst;
    int have_syst = 0;
    int i;
    int spawned = 0;
    static const nov_i16 fallback_ships[] = {128, 129, 133, 142, 144};

    if (t == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }

    memset(&syst, 0, sizeof(syst));
    (void)nov_type_parse("syst", &t_syst);
    sref = nov_store_find(store, &t_syst, syst_id);
    if (sref != NULL) {
        blob = nov_store_data(store, sref, &len);
        if (blob != NULL &&
            nov_syst_parse(&syst, syst_id, sref->name, blob, (size_t)len) ==
                NOV_OK) {
            have_syst = 1;
        }
    }
    /*
     * count <= 0 means "whatever this system should hold": Bible AvgShips
     * ±50 %, and 0 for a genuinely empty system.
     */
    if (count <= 0) {
        count = have_syst ? nov_syst_ship_count(&syst, (unsigned)syst_id * 7u)
                          : 0;
        if (count <= 0) {
            return NOV_ERR_NOTFOUND; /* empty system: no traffic */
        }
    }
    if (count > NOV_MAX_NPCS) {
        count = NOV_MAX_NPCS;
    }

    for (i = 0; i < count && spawned < count; i++) {
        nov_i16 ship_id = -1;
        /*
         * The PE's initial fill (FUN_0041ba80) scatters each ship
         * uniformly in a ±750 px box around the system origin —
         * rnd(1500) − 750 per axis — with one exception: an AiType 3
         * ship starts AT a stellar, offset by a random-heading polar
         * step, because a trader belongs on approach rather than in
         * deep space. We keep our deterministic hash in place of its
         * live rolls so a re-entry looks stable, over the PE's box.
         *
         * PE: FUN_0041ba80 — close, the ±750 box; the AiType-3
         * at-a-stellar start and the live randomness are not kept.
         */
        unsigned hash = (unsigned)syst_id * 2654435761u +
                        (unsigned)(i + 1) * 40503u;
        float x = cx + (float)((int)(hash % 1500u) - 750);
        float y = cy + (float)((int)((hash >> 11) % 1500u) - 750);
        float ang = (float)(hash % 3600u) * (float)(M_PI / 1800.0);
        /* Face roughly inward so arrivals look like they are flying in. */
        float h = ang * (float)(180.0 / M_PI) + 180.0f;

        nov_dude dude;
        int have_dude = 0;

        nov_i16 dude_id = have_syst
                              ? nov_syst_pick_dude(&syst,
                                                   (unsigned)(i * 31 + 17))
                              : (nov_i16)-1;
        if (dude_id >= 128 && nov_dude_load(&dude, store, dude_id) == NOV_OK) {
            have_dude = 1;
            /* Bible Probability weights; vary the roll per slot. */
            ship_id = nov_dude_pick_ship(&dude, (unsigned)(i * 37 + 11));
        }
        if (ship_id < 128) {
            ship_id = fallback_ships[i % 5];
        }
        {
            int k = nov_traffic_spawn_ship(t, store, ship_id, x, y, h);
            /*
             * AppearOn (PE class +0xa41, evaluated at 00448514 and read
             * to zero the spawn weight at 00426380): a class whose
             * AppearOn expression is false does not exist in the
             * universe at all. 135 shipped classes set it — the whole
             * Rebel navy, the cloaked Polaris variants, the "you already
             * bought one" pirate hulls — so a fresh pilot must not meet
             * them before the story unlocks them.
             */
            if (k >= 0 && t->bits != NULL &&
                !nov_ship_appears(&t->npcs[k].cls, t->bits)) {
                nov_traffic_despawn(t, k);
                k = -1;
            }
            if (k >= 0) {
                spawned++;
                {
                    if (have_dude) {
                        /*
                         * Bible: ships inherit the dude's AI type and govt
                         * (AIType 0 = keep the ship's own inherent type).
                         */
                        t->npcs[k].gov = dude.govt;
                        /*
                         * PE GetMaxSpeed govt term (audit A1): × govt+0x64
                         * = SkillMult × 0.01, on top of the Skill roll.
                         */
                        if (dude.govt >= 128) {
                            nov_govt g;
                            if (nov_govt_load(&g, store, dude.govt) ==
                                NOV_OK) {
                                t->npcs[k].speed_mult *=
                                    nov_govt_speed_mult(&g);
                                t->npcs[k].no_disable =
                                    (g.flags & NOV_GOVT_NO_RECORD) != 0u;
                            }
                        }
                        if (dude.ai_type > 0) {
                            t->npcs[k].ai_type = dude.ai_type;
                        }
                        t->npcs[k].booty = dude.booty;
                        if ((dude.flags & NOV_DUDE_FLAG_NO_PLAYER_HIT) != 0u) {
                            t->npcs[k].untouchable = 1;
                        }
                    } else {
                        t->npcs[k].gov = -1;
                    }
                    printf("  traffic: %s (#%d) at (%.0f,%.0f)  S/A %.0f/%.0f  "
                           "guns=%s\n",
                           t->npcs[k].name, (int)ship_id, (double)x, (double)y,
                           (double)t->npcs[k].shields,
                           (double)t->npcs[k].armor,
                           t->npcs[k].combat.primary >= 0 &&
                                   t->npcs[k]
                                       .combat.weapons[t->npcs[k].combat.primary]
                                       .loaded
                               ? t->npcs[k]
                                     .combat.weapons[t->npcs[k].combat.primary]
                                     .def.name
                               : "none");
                }
            }
        }
    }
    printf("Spawned %d NPC ships (they shoot back)\n", spawned);
    return spawned > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * PE: none — pool teardown around nov_traffic_spawn_system, carrying the
 * player's own record across.
 */
int nov_traffic_refresh_system(nov_traffic *t,
                               const nov_store *store,
                               nov_i16 syst_id,
                               float cx,
                               float cy,
                               int count)
{
    int kills;
    int rating;
    const nov_govt_table *govts;
    int player_strength;
    int base_strength;

    if (t == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    /*
     * kill_count and rating_points describe the player, not the system's
     * traffic, and both are read as lifetime totals — the combat rating,
     * the kill baselines bounty missions are measured against, and the
     * factor hostiles scale the player's threat by. Refreshing the pool
     * used to zero them, which froze the rating after the first system
     * change and made bounty goals unreachable. Carry them over.
     */
    kills = t->kill_count;
    rating = t->rating_points;
    govts = t->govts;
    player_strength = t->player_strength;
    base_strength = t->base_strength;

    nov_traffic_free(t);
    nov_traffic_init(t);

    t->kill_count = kills;
    t->rating_points = rating;
    t->govts = govts;
    t->player_strength = player_strength;
    t->base_strength = base_strength;

    return nov_traffic_spawn_system(t, store, syst_id, cx, cy, count);
}



/*
 * PE: none — drops the dangling slot indices a death leaves behind
 * (parent, board target, assist target); PE's equivalents are the same
 * indices into the same 64-slot table, cleared where each is used.
 */
void traffic_forget_slot(nov_traffic *t, int index)
{
    int i;

    if (t == NULL || index < 0 || index >= NOV_MAX_NPCS) {
        return;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_npc *o = &t->npcs[i];
        if (i == index) {
            continue;
        }
        /*
         * A fighter whose carrier died: left pointing at the slot, it
         * station-keeps on — and mirrors the cloak of — whatever arrival
         * lands there next.
         */
        if (o->parent == index) {
            o->parent = -1;
        }
        /*
         * A boarder that died mid-plunder leaves its victim flagged as
         * being boarded for good, so no other pirate will ever take it.
         */
        if (o->being_boarded && t->npcs[index].board_victim == i) {
            o->being_boarded = 0;
        }
        if (o->board_victim == index) {
            o->board_victim = -1;
            if (o->ai_state == NOV_AI_BOARD) {
                o->ai_state = NOV_AI_CRUISE;
            }
        }
        if (o->assist_target == index) {
            o->assist_target = -1;
        }
    }
}

/*
 * TODO(RE): find PE's ship-slot release — the counterpart to
 * FUN_004254b0, which claims a slot by setting the alive byte at
 * ship+0xb8. Something clears it when a ship leaves the system, and that
 * function has not been located.
 */
void nov_traffic_despawn(nov_traffic *t, int index)
{
    nov_npc *n;
    if (t == NULL || index < 0 || index >= NOV_MAX_NPCS) {
        return;
    }
    n = &t->npcs[index];
    if (!n->alive) {
        return;
    }
    traffic_forget_slot(t, index);
    n->alive = 0;
    nov_sprite_free(&n->sprite);
    nov_sprite_free(&n->alt);
    nov_sprite_free(&n->lights);
    nov_sprite_free(&n->glow);
    n->has_alt = 0;
    n->has_lights = 0;
    n->has_glow = 0;
    nov_combat_free(&n->combat);
}
