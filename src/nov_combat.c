#include "nov_combat.h"

#include "nov_jam.h"
#include "nov_rnd.h"

#include "nov_endian.h"
#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * PE: none — our per-ship weapon and shot pools; PE's are process-wide
 * tables allocated once in Setup.c (FUN_004ac560).
 */
void nov_combat_init(nov_combat *c)
{
    int i;
    if (c == NULL) {
        return;
    }
    memset(c, 0, sizeof(*c));
    c->primary = 0;
    c->secondary = 1;
    /* Bible default AmmoType -1: unlimited until stores are supplied. */
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        c->weapons[i].ammo = -1;
    }
}

/*
 * PE: none — releases our decoded sprites; PE's tables outlive the ships.
 */
void nov_combat_free(nov_combat *c)
{
    int i;
    if (c == NULL) {
        return;
    }
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        nov_sprite_free(&c->weapons[i].sprite);
    }
    memset(c, 0, sizeof(*c));
}

/*
 * PE: FUN_004b0c20 — subset, the shot-pool clear PE does when it resets
 * its tables.
 */
void nov_combat_clear_shots(nov_combat *c)
{
    if (c == NULL) {
        return;
    }
    memset(c->shots, 0, sizeof(c->shots));
    c->shot_count = 0;
}

/*
 * Load rleD via spin 3000+graphics:
 *   spin: i16 spritesID, i16 maskID, i16 xSize, i16 ySize, …
 *
 * PE: none — resource decode for our renderer; PE hands the same
 * spïn 3000+Graphic to SpriteWorld at startup.
 */
static int load_weap_sprite(nov_weapon_runtime *wr, const nov_store *store)
{
    nov_type t_spin;
    nov_type t_rled;
    nov_i16 spin_id;
    nov_i16 rled_id;
    const nov_res_ref *sref;
    const nov_res_ref *rref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    wr->has_sprite = 0;
    nov_sprite_free(&wr->sprite);
    memset(&wr->sprite, 0, sizeof(wr->sprite));

    if (wr->def.graphics < 0 || wr->def.graphics > 255) {
        return NOV_OK;
    }
    spin_id = (nov_i16)(NOV_WEAP_SPIN_BASE + wr->def.graphics);
    (void)nov_type_parse("spin", &t_spin);
    (void)nov_type_parse("rled", &t_rled);

    sref = nov_store_find(store, &t_spin, spin_id);
    if (sref == NULL) {
        return NOV_OK;
    }
    blob = nov_store_data(store, sref, &len);
    if (blob == NULL || len < 4u) {
        return NOV_OK;
    }
    rled_id = nov_read_be16s(blob + 0);
    if (rled_id < 0) {
        return NOV_OK;
    }

    rref = nov_store_find(store, &t_rled, rled_id);
    if (rref == NULL) {
        return NOV_OK;
    }
    blob = nov_store_data(store, rref, &len);
    if (blob == NULL) {
        return NOV_OK;
    }
    if (nov_rle_decode(&wr->sprite, blob, (size_t)len) == NOV_OK) {
        wr->has_sprite = 1;
    }
    return NOV_OK;
}


/*
 * Load a single wëap into slot 0 of a fresh combat — used by stellars,
 * which mount exactly one weapon with unlimited ammunition (Bible spöb
 * Weapon: "a single projectile or missile type weapon, with unlimited
 * ammunition").
 *
 * PE: none — PE indexes the global wëap table (DAT_005912b4) by id
 * instead of giving a stellar a loadout of its own.
 */
int nov_combat_load_one(nov_combat *c,
                        const nov_store *store,
                        nov_i16 weap_id)
{
    nov_type t_weap;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_weapon_runtime *wr;

    if (c == NULL || store == NULL || weap_id < 128) {
        return NOV_ERR_ARG;
    }
    nov_combat_free(c);
    nov_combat_init(c);
    (void)nov_type_parse("weap", &t_weap);
    ref = nov_store_find(store, &t_weap, weap_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    wr = &c->weapons[0];
    if (nov_weap_parse(&wr->def, weap_id, ref->name, blob, (size_t)len) !=
        NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    wr->loaded = 1;
    wr->ammo = -1;
    wr->cooldown = 0.0f;
    (void)load_weap_sprite(wr, store);
    return NOV_OK;
}

/*
 * PE: none — copies the class's wëap defs into a per-ship runtime; PE
 * keeps only the per-slot reload timers on the ship (+0xf8 + i*200) and
 * reads the defs out of the global table.
 */
int nov_combat_load_ship(nov_combat *c,
                         const nov_store *store,
                         const nov_ship_class *ship)
{
    nov_type t_weap;
    int i;

    if (c == NULL || store == NULL || ship == NULL) {
        return NOV_ERR_ARG;
    }

    nov_combat_free(c);
    nov_combat_init(c);
    (void)nov_type_parse("weap", &t_weap);

    /*
     * All eight banks. The shïp loader reads eight stock weapon slots and
     * the runtime array is eight wide; stopping at four here left the
     * second half loaded with nothing.
     */
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        const nov_ship_weapon_slot *slot = &ship->weapons[i];
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_weapon_runtime *wr = &c->weapons[i];

        wr->loaded = 0;
        wr->cooldown = 0.0f;
        if (slot->weap_id <= 0 || slot->count <= 0) {
            continue;
        }
        ref = nov_store_find(store, &t_weap, slot->weap_id);
        if (ref == NULL) {
            fprintf(stderr, "nov: missing wëap %d\n", (int)slot->weap_id);
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_weap_parse(&wr->def, slot->weap_id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        wr->loaded = 1;
        /* The loader's weap+0x5c pass: fold the submunition chain in. */
        wr->def.travel_px = nov_weap_travel_px(store, &wr->def);
        /* Unlimited until the caller supplies stores (Bible AmmoType -1). */
        wr->ammo = -1;
        (void)load_weap_sprite(wr, store);
        printf("  weapon[%d] %s ×%d  spd=%.0f life=%.2fs reload=%.2fs "
               "inacc=%d° spin=%d%s\n",
               i, wr->def.name, (int)slot->count,
               (double)nov_weap_speed_cs(&wr->def),
               (double)nov_weap_lifetime_s(&wr->def),
               (double)nov_weap_reload_s(&wr->def), (int)wr->def.inaccuracy,
               NOV_WEAP_SPIN_BASE + (int)wr->def.graphics,
               wr->has_sprite ? "" : " (no sprite)");
    }

    /*
     * Which trigger a weapon sits on is the weapon's own business, not
     * its slot's: Flags 0x0002 puts it on the second trigger. `primary`
     * is kept as the representative primary — the AI and the range
     * readouts want one weapon to reason about — but the pilot's primary
     * trigger fires all of them, so nothing here decides what shoots.
     */
    c->primary = -1;
    c->secondary = -1;
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        if (!c->weapons[i].loaded) {
            continue;
        }
        if (nov_weap_is_secondary(&c->weapons[i].def)) {
            if (c->secondary < 0) {
                c->secondary = i;
            }
        } else if (c->primary < 0) {
            c->primary = i;
        }
    }
    if (c->primary < 0) {
        c->primary = 0;
    }
    return NOV_OK;
}

/*
 * The Flags2 0x0800 arm of the cycle below, over the state this pool
 * holds: a cloaked owner is refused anything without Flags2 0x4000, and
 * an ammo-fed weapon with an empty magazine is refused.
 *
 * PE: FUN_00468990 — subset, its cloak and ammo arms; the fuel and
 * carried-target arms read ship state this pool does not keep.
 */
static int cycle_can_fire(const nov_combat *c, const nov_weapon_runtime *wr)
{
    if (c->cloaked && (wr->def.flags2 & NOV_WEAP2_FIRE_CLOAKED) == 0u) {
        return 0;
    }
    return wr->ammo != 0;
}

/*
 * PE: 0044eab4 — match, the secondary cycle.
 *
 * Walks forward from the current secondary and takes the next mounted
 * weapon that sits on the second trigger (Flags 0x0002), wrapping. The
 * manual is explicit about what this key is for: "if you can't find it
 * with the W key, then it's safe to assume it's a primary weapon". A
 * ship carrying nothing but guns has no secondary to offer.
 *
 * Second trigger alone is not enough. The PE also demands (0044ebea)
 * Guidance below 9 — or exactly 99, the fighter bays — so a
 * point-defence turret or beam carrying the secondary bit never lands
 * on the W key; and a Flags2 0x0800 weapon is offered only when the
 * fire predicate would let it shoot right now (0044ec2b), so an empty
 * launcher so flagged drops out of the cycle.
 */
int nov_combat_next_secondary(nov_combat *c)
{
    int i;
    int start;

    if (c == NULL) {
        return -1;
    }
    start = (c->secondary >= 0) ? c->secondary : 0;
    for (i = 1; i <= NOV_SHIP_MAX_WEAPONS; i++) {
        int k = (start + i) % NOV_SHIP_MAX_WEAPONS;
        const nov_weapon_runtime *wr = &c->weapons[k];

        if (!wr->loaded || !nov_weap_is_secondary(&wr->def)) {
            continue;
        }
        if (wr->def.guidance >= 9 && wr->def.guidance != NOV_GUIDE_FIGHTER_BAY) {
            continue;
        }
        if ((wr->def.flags2 & NOV_WEAP2_SELECT_FIREABLE) != 0u &&
            !cycle_can_fire(c, wr)) {
            continue;
        }
        c->secondary = k;
        return k;
    }
    /* Nothing on the second trigger: leave it where it was. */
    return c->secondary;
}

/*
 * The PE reaches this from FUN_00422210, step 13 of its frame: that
 * walks the whole shot table at DAT_005914b0 and calls HandleShot per
 * live entry. We keep the pool per combat context instead, so the walk
 * is the loop below and there is no separate table pass.
 *
 * PE: FUN_00435830 [HandleShot] — subset, the shot advance and expiry.
 * That anchor takes a shot record and only ASSIGNS a reload slot once —
 * it has no per-frame reload decrement (the reload countdown lives in
 * the fire predicate). PE's integrator also runs blast on expiry,
 * proximity arming, guided revalidation and frame animation (audit A4).
 */
void nov_combat_step(nov_combat *c, float dt)
{
    int i;

    if (c == NULL || dt <= 0.0f) {
        return;
    }
    c->frame_no++;
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        if (c->weapons[i].cooldown > 0.0f) {
            c->weapons[i].cooldown -= dt;
            if (c->weapons[i].cooldown < 0.0f) {
                c->weapons[i].cooldown = 0.0f;
            }
        }
    }
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        nov_shot *s = &c->shots[i];
        if (!s->alive) {
            continue;
        }
        /*
         * A shot held over for its detonation is collected here whether
         * or not anybody made use of it, so a flak burst out of anyone's
         * reach cannot sit in the pool forever.
         */
        if (s->expired) {
            s->alive = 0;
            s->expired = 0;
            continue;
        }
        /*
         * A confused seeker does not fly straight: the 999 arm of
         * FUN_00431530 swerves it — heading plus or minus the weapon's
         * turn rate each frame, the side flipping with the global frame
         * counter's phase (DAT_00597992 % 300 < 150) — and while
         * confused it rolls a 1-in-1000 chance per frame of turning on
         * whoever fired it (Seeker 0x8000).
         */
        if (s->confused && s->beam_len == 0) {
            float spd = sqrtf(s->vx * s->vx + s->vy * s->vy);

            if (c->frame_no % 300 < 150) {
                s->heading_deg -= s->turn_deg;
            } else {
                s->heading_deg += s->turn_deg;
            }
            while (s->heading_deg < 0.0f) {
                s->heading_deg += 360.0f;
            }
            while (s->heading_deg >= 360.0f) {
                s->heading_deg -= 360.0f;
            }
            if (spd > 0.0f) {
                float rad = s->heading_deg * (float)(3.14159265358979 / 180.0);

                s->vx = sinf(rad) * spd;
                s->vy = -cosf(rad) * spd;
            }
            if ((s->seeker_flags & NOV_SEEK_ATTACK_PARENT) != 0u &&
                nov_rnd(1000) == 0) {
                s->confused = 0;
                s->seeking = 1;
                s->team = (s->team == NOV_TEAM_PLAYER) ? NOV_TEAM_ENEMY
                                                       : NOV_TEAM_PLAYER;
            }
        }
        s->x += s->vx * dt;
        s->y += s->vy * dt;
        s->life_left -= dt;
        s->age_s += dt;
        if (s->life_left <= 0.0f) {
            /*
             * PE HandleShot 00435830: at the end of the lifespan, a
             * weapon carrying Flags 0x8000 puts up its explosion and
             * runs the whole blast sweep where it died — which is what
             * makes a flak weapon a flak weapon. Everything else simply
             * stops existing.
             */
            if ((s->weap_flags & NOV_WEAP_FLAG_DETONATE_END) != 0u) {
                s->expired = 1;
            } else {
                s->alive = 0;
            }
        }
    }
}

/*
 * Fill a shot from a weapon definition, the caller having already
 * settled where it starts, which way it points and how fast it goes.
 * Everything below this line is a property of the weapon, so a shot
 * spawned by a splitting torpedo is built exactly as one fired from a
 * gun is.
 *
 * PE: FUN_0041fd30 — match, its per-shot field fill.
 */
static void stamp_shot(nov_shot *s,
                       const nov_weap *def,
                       int team,
                       float x,
                       float y,
                       float heading_deg,
                       float vx,
                       float vy,
                       float life_s)
{
    memset(s, 0, sizeof(*s));
    s->alive = 1;
    s->team = team;
    s->x = x;
    s->y = y;
    s->vx = vx;
    s->vy = vy;
    s->heading_deg = heading_deg;
    s->life_left = life_s;
    s->weap_id = def->id;
    s->mass_damage = def->mass_damage;
    s->energy_damage = def->energy_damage;
    s->explode_type = def->explode_type;
    /*
     * Signed: negative Impact is a tractor (CE wëap 171, "Flower of
     * Spring"), and the pull is handled where the shot lands. Clamping
     * it to zero here made that handling unreachable.
     */
    s->impact = (float)def->impact;
    s->shield_pierce =
        (def->flags & NOV_WEAP_FLAG_PASS_SHIELDS) != 0u;
    s->weap_flags = def->flags;
    s->disable_only = (def->flags2 & NOV_WEAP2_DISABLE_ONLY) != 0u;
    s->weap_flags2 = def->flags2;
    s->health = def->durability > 0 ? (int)def->durability : 0;
    s->pd_round = def->guidance == NOV_GUIDE_PD_TURRET;
    s->decay = def->decay;
    s->age_s = 0.0f;
    s->expired = 0;
    s->planet_type = nov_weap_is_planet_type(def);
    s->ionization = def->ionization;
    s->seeker_flags = def->seeker;
    s->seeking = nov_weap_is_guided(def);
    s->prox_radius = def->prox_radius > 0 ? (int)def->prox_radius
                                             : 0;
    s->blast_radius = def->blast_radius > 0
                          ? (int)def->blast_radius
                          : 0;
    /*
     * A beam is drawn as a line from the muzzle rather than flown;
     * BeamLength is its reach. Everything else stays a projectile.
     */
    if (nov_weap_is_beam(def)) {
        s->beam_len = def->beam_length > 0
                          ? (int)def->beam_length
                          : 100;
        s->beam_w = def->beam_width > 0 ? (int)def->beam_width : 1;
        s->beam_rgb = def->beam_color;
        s->corona_rgb = def->corona_color;
        s->falloff = (int)def->falloff;
        s->li_density = (int)def->li_density;
        s->li_amplitude = (int)def->li_amplitude;
        /* It reaches its full length at once, so it does not travel. */
        s->vx = 0.0f;
        s->vy = 0.0f;
    }
    s->turn_away = 0.0f;
    /*
     * The fixed jam draws (PE shot+0x38): one rnd(JamVuln+1) per type,
     * zero when the weapon is not vulnerable at all. Everything the jam
     * test will ever decide about this shot is decided here.
     */
    {
        int k;

        for (k = 0; k < 4; k++) {
            s->jam_draw[k] = def->jam_vuln[k] < 1
                                 ? 0
                                 : nov_rnd((int)def->jam_vuln[k] + 1);
        }
    }
    s->turn_deg = (float)def->turn_rate * 0.1f;
    /*
     * PE shot+0x34: a random frame of the 36-frame set unless wëap
     * Flags 0x0004 pins the start, so shots do not animate in lockstep.
     */
    s->frame = (def->flags & NOV_WEAP_FLAG_ANIM_FIRST) != 0u
                   ? 0
                   : nov_rnd(36);
}

/*
 * PE: FUN_0041fd30 — subset, the free-slot scan of the shot pool
 * (DAT_005914b0, 0x80 records of 0x48 bytes).
 */
static nov_shot *alloc_shot(nov_combat *c)
{
    int i;
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        if (!c->shots[i].alive) {
            if (i + 1 > c->shot_count) {
                c->shot_count = i + 1;
            }
            return &c->shots[i];
        }
    }
    return NULL;
}

/*
 * Deterministic spread in degrees (no libc rand; stable across platforms).
 *
 * The range is [-N, N-1], not [-N, +N]. Both PE fire sites draw the same
 * way — `rnd(2N)` then subtract N, at FUN_0041fd30 and FUN_0043a310 —
 * and rnd(n) returns 0..n-1, so there are 2N outcomes and the spread is
 * asymmetric by one degree. Treating it as symmetric made every
 * inaccurate weapon a degree wider and half a degree clockwise of the
 * original.
 *
 * PE: Bible wëap Inaccuracy — close, PE rolls it randomly at fire; the
 * sequence here is deterministic so tests reproduce.
 */
static float inaccuracy_deg(int seed, int inaccuracy)
{
    int r;
    if (inaccuracy <= 0) {
        return 0.0f;
    }
    /* 0..2N-1 mapped to [-N, N-1] */
    r = seed % (2 * inaccuracy);
    return (float)(r - inaccuracy);
}

/*
 * PE: none — accessor; PE reads the supply straight out of the pilot's
 * outfit counts (Bible AmmoType).
 */
void nov_combat_set_ammo(nov_combat *c, int slot_index, int rounds)
{
    if (c == NULL || slot_index < 0 || slot_index >= NOV_SHIP_MAX_WEAPONS) {
        return;
    }
    c->weapons[slot_index].ammo = rounds;
}

/*
 * PE: none — accessor.
 */
int nov_combat_get_ammo(const nov_combat *c, int slot_index)
{
    if (c == NULL || slot_index < 0 || slot_index >= NOV_SHIP_MAX_WEAPONS) {
        return 0;
    }
    return c->weapons[slot_index].ammo;
}

/*
 * PE: Bible wëap AmmoType — match, the fuel cost of a slot's weapon.
 */
int nov_combat_fuel_cost_tenths(const nov_combat *c, int slot_index)
{
    if (c == NULL || slot_index < 0 || slot_index >= NOV_SHIP_MAX_WEAPONS) {
        return 0;
    }
    if (!c->weapons[slot_index].loaded) {
        return 0;
    }
    return nov_weap_ammo_fuel_tenths(&c->weapons[slot_index].def);
}

/*
 * PE: FUN_0041fd30 — subset, its two index-range entry checks. The
 * reload-timer and ammo gates the old note claimed here are in
 * FUN_00468990 (the fire predicate), not this function.
 */
int nov_combat_slot_ready(const nov_combat *c, int slot_index)
{
    const nov_weapon_runtime *wr;
    if (c == NULL || slot_index < 0 || slot_index >= NOV_SHIP_MAX_WEAPONS) {
        return 0;
    }
    wr = &c->weapons[slot_index];
    if (!wr->loaded || wr->cooldown > 0.0f) {
        return 0;
    }
    return wr->ammo == 0 ? 0 : 1;
}

/*
 * PE: none — wrapper for callers with no target bearing.
 */
int nov_combat_fire(nov_combat *c,
                    const nov_ship_class *ship,
                    const nov_shan *shan,
                    int slot_index,
                    float x,
                    float y,
                    float heading_deg,
                    float ship_vx,
                    float ship_vy,
                    int team)
{
    return nov_combat_fire_aimed(c, ship, shan, slot_index, x, y, heading_deg,
                                 ship_vx, ship_vy, team, 0.0f, 0);
}

/* PE: FUN_00468990 — subset, the cloak arm of the fire predicate. */
void nov_combat_set_cloaked(nov_combat *c, int cloaked)
{
    if (c != NULL) {
        c->cloaked = cloaked ? 1 : 0;
    }
}

/* PE: 00433254 — the reload pin on Seeker 0x0020 weapons while full. */
void nov_combat_set_ionized(nov_combat *c, int ionized)
{
    if (c != NULL) {
        c->ionized = ionized ? 1 : 0;
    }
}

/*
 * PE: FUN_0041fd30 — close, PE's shot spawner: slot allocation, the
 * ExitType range check and the exit-point cycling match; the inaccuracy
 * roll is deterministic here and beams are spawned as zero-velocity
 * shots rather than handed to the beam resolver 0042f270.
 */
int nov_combat_fire_aimed(nov_combat *c,
                          const nov_ship_class *ship,
                          const nov_shan *shan,
                          int slot_index,
                          float x,
                          float y,
                          float heading_deg,
                          float ship_vx,
                          float ship_vy,
                          int team,
                          float target_bearing_deg,
                          int has_target)
{
    const nov_ship_weapon_slot *slot;
    nov_weapon_runtime *wr;
    float speed;
    float life;
    int mounts;
    int volley;
    int n = 0;
    int m;
    static int fire_seq;

    float fire_base;
    if (team != NOV_TEAM_ENEMY) {
        team = NOV_TEAM_PLAYER;
    }

    if (c == NULL || ship == NULL || slot_index < 0 ||
        slot_index >= NOV_SHIP_MAX_WEAPONS) {
        return 0;
    }
    slot = &ship->weapons[slot_index];
    wr = &c->weapons[slot_index];
    if (!wr->loaded || !nov_weap_is_projectile(&wr->def)) {
        return 0;
    }
    if (wr->cooldown > 0.0f) {
        return 0;
    }
    if (wr->ammo == 0) {
        return 0; /* out of rounds */
    }

    /*
     * How many of the bank go off on one pull. FUN_0046f2c0 answers
     * this: without Flags 0x0040 it is one, and with it the whole bank.
     * The cooldown below is the other half of the same rule — a bank
     * firing one gun at a time reloads in Reload/mounts, so the stream
     * comes out at the same rate a simultaneous volley would, spread
     * out instead of stacked. Six CE weapons carry the bit.
     */
    mounts = slot->count > 0 ? (int)slot->count : 1;
    volley = (wr->def.flags & NOV_WEAP_FLAG_SIMULTANEOUS) != 0u ? mounts : 1;

    /*
     * PE FUN_00468990, the fire predicate: a cloaked ship is refused any
     * weapon that does not carry Flags2 0x4000, "weapon can be fired
     * while cloaked". Four CE weapons carry it.
     */
    if (c->cloaked &&
        (wr->def.flags2 & NOV_WEAP2_FIRE_CLOAKED) == 0u) {
        return 0;
    }

    /*
     * A fully ionized ship cannot fire a Seeker-0x0020 weapon: the PE
     * pins its reload to 1.0 every frame while the charge is at or
     * above IonizeMax (00433254).
     */
    if (c->ionized &&
        (wr->def.seeker & NOV_SEEK_NO_FIRE_IONIZED) != 0u) {
        return 0;
    }

    /*
     * A full turret will not shoot into its own blind spot. The hull's
     * shïp Flags and the weapon's own are ORed, either one refusing, and
     * the sectors are the PE's: front under 46 degrees off the nose,
     * sides under 136, rear beyond that. Only Guidance 3 and 4 reach it
     * — the quadrant turrets have their own test and everything else
     * fires along the hull.
     */
    if (has_target && ship != NULL &&
        (wr->def.guidance == NOV_GUIDE_TURRET ||
         wr->def.guidance == NOV_GUIDE_TURRET_BEAM) &&
        nov_weap_turret_blind((unsigned)wr->def.flags,
                              (unsigned)ship->flags, heading_deg,
                              target_bearing_deg)) {
        return 0;
    }

    /*
     * Turret modes aim off the hull (Bible Guidance 3/4/7/8/9/10); plain
     * guns and rockets fire along the hull heading.
     */
    fire_base = nov_weap_aim_deg(&wr->def, heading_deg, target_bearing_deg,
                                has_target);

    speed = nov_weap_speed_cs(&wr->def);
    life = nov_weap_lifetime_s(&wr->def);
    if (life <= 0.0f) {
        life = 0.5f;
    }

    fire_seq++;

    for (m = 0; m < volley; m++) {
        nov_shot *s = alloc_shot(c);
        float h;
        float rad;
        float ox = 0.0f;
        float oy = 0.0f;
        float vx;
        float vy;

        if (s == NULL) {
            break;
        }

        /*
         * Bible: the exit point is chosen by the weapon's ExitType
         * (−1 ship centre, 0 Gun, 1 Turret, 2 Guided, 3 Beam) — the
         * shot spawner 0041fd30 range-checks it the same way. The
         * class names are conventional: CE turrets use 0, 1, 2 and 3.
         */
        if (wr->def.exit_type >= 0) {
            /* Successive shots cycle the class's four exit points. */
            nov_shan_gun_world_offset(shan, wr->def.exit_type,
                                      (wr->mount_turn + m) & 3, heading_deg,
                                      &ox, &oy);
        }

        /*
         * Inaccuracy: up to ±N degrees as the shot leaves the ship
         * (Nova Bible). Applied once at fire — not a per-frame spread.
         */
        h = fire_base +
            inaccuracy_deg(fire_seq * 17 + m * 31 + slot_index * 13,
                           (int)wr->def.inaccuracy);

        rad = h * (float)(M_PI / 180.0);
        /*
         * A shot INHERITS the shooter's velocity and adds the muzzle
         * speed on top. FUN_0041fd30 seeds the shot's velocity from the
         * ship's (+0x20/+0x24) and then calls add_polar on it:
         *
         *   shot[0xc] = ship[0x20];
         *   shot[0x10] = ship[0x24];
         *   ...
         *   FUN_0043b4a0(trunc(heading), weapdef[0x2c], &shot[0xc]);
         *
         * Firing at absolute muzzle speed made it impossible to outrun
         * your own shots, and closing on a target added nothing to their
         * reach.
         */
        /*
         * FUN_0041fd30 treats freefall munitions (Guidance 5 bomb, 6
         * rocket) specially, but ONLY for the player's own ship (index
         * 0): it drops the muzzle-speed add so the shot leaves at the
         * ship's velocity, and for a Guidance-5 bomb scales that velocity
         * by 0.8 (_DAT_005752a0). An NPC bomb keeps the muzzle add and is
         * NOT scaled. We have no ship index here, so the player team
         * stands in — escorts ride along with it, which the PE would
         * count as NPCs. #51.
         */
        {
            int freefall = wr->def.guidance == NOV_GUIDE_BOMB ||
                           wr->def.guidance == NOV_GUIDE_ROCKET;
            int player_shot = team == NOV_TEAM_PLAYER;

            if (freefall && player_shot) {
                vx = ship_vx;
                vy = ship_vy;
                if (wr->def.guidance == NOV_GUIDE_BOMB) {
                    vx = ship_vx * NOV_WEAP_BOMB_VEL_FRAC;
                    vy = ship_vy * NOV_WEAP_BOMB_VEL_FRAC;
                }
            } else {
                vx = ship_vx + sinf(rad) * speed;
                vy = ship_vy - cosf(rad) * speed;
            }
        }

        stamp_shot(s, &wr->def, team, x + ox, y + oy, h, vx, vy, life);
        n++;
    }

    if (n > 0) {
        float reload = nov_weap_reload_s(&wr->def);

        /*
         * PE FUN_00414550: a simultaneous bank waits the whole Reload;
         * anything else waits `fired * Reload / mounts`, which for the
         * single shot it just took is Reload/mounts.
         */
        if ((wr->def.flags & NOV_WEAP_FLAG_SIMULTANEOUS) != 0u) {
            wr->cooldown = reload;
        } else {
            wr->cooldown = (float)n * reload / (float)mounts;
        }
        wr->mount_turn = (wr->mount_turn + n) % (mounts > 0 ? mounts : 1);
        /* The PE spends one round per gun that actually fired. */
        if (wr->ammo > 0) {
            wr->ammo -= n;
            if (wr->ammo < 0) {
                wr->ammo = 0;
            }
        }
    }
    return n;
}

/*
 * PE: FUN_00420d30 — match.
 *
 * The parent's own weapon says how many children there are and how they
 * are aimed; the child's weapon says how fast they go and how long they
 * live. The PE reads exactly that way, and a child of Guidance 6 — a
 * freefall bomb — inherits the parent's velocity instead of building one
 * from its heading.
 */
int nov_combat_split_shot(nov_combat *c,
                          const nov_store *store,
                          const nov_shot *parent,
                          int at_expiry)
{
    nov_type wt;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 blen = 0;
    nov_weap pdef;
    nov_weap sdef;
    float speed;
    float life;
    int i;
    int made = 0;

    if (c == NULL || store == NULL || parent == NULL ||
        nov_type_parse("weap", &wt) != NOV_OK) {
        return 0;
    }
    ref = nov_store_find(store, &wt, parent->weap_id);
    if (ref == NULL || (blob = nov_store_data(store, ref, &blen)) == NULL ||
        nov_weap_parse(&pdef, parent->weap_id, ref->name, blob,
                       (size_t)blen) != NOV_OK) {
        return 0;
    }
    if (!nov_weap_sub_allowed(&pdef, parent->sub_depth)) {
        return 0;
    }
    /* "Don't launch submunitions when the shot expires" — expiry only. */
    if (at_expiry && (pdef.flags2 & NOV_WEAP2_NO_SUB_EXPIRE) != 0u) {
        return 0;
    }
    ref = nov_store_find(store, &wt, pdef.sub_type);
    if (ref == NULL || (blob = nov_store_data(store, ref, &blen)) == NULL ||
        nov_weap_parse(&sdef, pdef.sub_type, ref->name, blob,
                       (size_t)blen) != NOV_OK) {
        return 0;
    }
    speed = nov_weap_speed_cs(&sdef);
    life = nov_weap_lifetime_s(&sdef);
    if (life <= 0.0f) {
        life = 0.5f;
    }

    for (i = 0; i < (int)pdef.sub_count; i++) {
        nov_shot *s = alloc_shot(c);
        float h;
        float rad;
        float vx;
        float vy;

        if (s == NULL) {
            break;
        }
        h = nov_weap_sub_heading(parent->heading_deg, (int)pdef.sub_theta, i,
                                 (int)pdef.sub_count, nov_rnd);
        rad = h * (float)(M_PI / 180.0);
        vx = sinf(rad) * speed;
        vy = -cosf(rad) * speed;
        /*
         * The parent's velocity is inherited by a Guidance-6 (rocket)
         * child — FUN_00420d30 compares against 6, not 5. Guidance 5,
         * the freefall bombs, is handled elsewhere and differently (the
         * spawner scales the SHIP's velocity); a bomb submunition
         * starts from its own fan speed like everything else.
         */
        if (sdef.guidance == NOV_GUIDE_ROCKET) {
            vx = parent->vx;
            vy = parent->vy;
        }
        stamp_shot(s, &sdef, parent->team, parent->x, parent->y, h, vx, vy,
                   life);
        s->sub_depth = parent->sub_depth + 1;
        /*
         * The PE's target arm: a Guidance-9 child keeps the parent's
         * target (our PD rounds re-acquire through nov_pd_resolve, so
         * pd_round from the stamp covers it), and a child whose weapon
         * carries Flags2 0x0010 acquires a target of its own and turns
         * toward it. Shots here have no per-shot target — the pool
         * seeks one point — so "acquires its own" is modelled as the
         * child seeking whatever the pool is currently given.
         */
        /*
         * The "fire toward the nearest target" bit is read from the
         * PARENT weapon (FUN_00420d30 tests parent Flags2 0x0010), not
         * the child — a submunition seeks when its LAUNCHER says so. #51.
         */
        if ((pdef.flags2 & 0x0010u) != 0u) {
            s->seeking = 1;
        }
        made++;
    }
    return made;
}

/*
 * PE: FUN_00435830 [HandleShot] — subset, the Guidance 1 re-aim; PE also
 * revalidates the target, handles sub-munitions and arms the proximity
 * fuse on a delay (audit A4).
 */
void nov_combat_seek(nov_combat *c, float dt, float tx, float ty,
                     int has_target)
{
    int i;

    if (c == NULL || dt <= 0.0f || !has_target) {
        return;
    }
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        nov_shot *s = &c->shots[i];
        float dx;
        float dy;
        float len;
        float spd;

        if (!s->alive || !s->seeking) {
            continue;
        }
        dx = tx - s->x;
        dy = ty - s->y;
        if (s->turn_away > 0.0f) {
            /* Bible Seeker 0x0010: "turns away if jammed". */
            dx = -dx;
            dy = -dy;
        }
        len = sqrtf(dx * dx + dy * dy);
        if (len < 0.001f) {
            continue;
        }
        spd = sqrtf(s->vx * s->vx + s->vy * s->vy);
        if (spd <= 0.0f) {
            continue;
        }
        s->vx = (dx / len) * spd;
        s->vy = (dy / len) * spd;
        s->heading_deg = atan2f(dx, -dy) * (float)(180.0 / 3.14159265358979);
        while (s->heading_deg < 0.0f) {
            s->heading_deg += 360.0f;
        }
    }
}

/*
 * PE: FUN_00431530 — match, its jam arm: the stamped draws against the
 * target's strengths, the Seeker 0x0010 pairing for the outcome, and
 * the independent 1-in-500 attack-parent chance on top.
 */
int nov_combat_apply_jamming(nov_combat *c,
                             const int *target_jam,
                             int (*rnd)(int))
{
    int i;
    int hit = 0;

    if (c == NULL || target_jam == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        nov_shot *s = &c->shots[i];
        nov_jam_result r;

        /*
         * A still-seeking shot is re-tested every frame — the stamped
         * draws make the LOSE_LOCK / TURN_AWAY outcome idempotent, but
         * the attack-parent roll below fires afresh each jammed frame,
         * so an already-turned-away shot must NOT be skipped. #51.
         */
        if (!s->alive || !s->seeking) {
            continue;
        }
        r = nov_jam_check(s->jam_draw, s->seeker_flags, target_jam);
        if (r == NOV_JAM_NONE) {
            continue;
        }
        if (s->turn_away <= 0.0f) {
            /* Apply the jam outcome once. */
            if (r == NOV_JAM_TURN_AWAY) {
                s->turn_away = 1.0f;
            } else {
                s->seeking = 0;
            }
            hit++;
        }
        /*
         * Bible Seeker 0x8000 "may attack parent ship if jammed": not
         * an alternative outcome but a 1-in-500 roll EVERY jammed frame,
         * on top of whatever the jam already did (~17% over a shot's
         * life, not the 0.2% a single roll gives). The shot keeps
         * seeking and its team flips, so it hunts whoever launched it.
         */
        if ((s->seeker_flags & NOV_SEEK_ATTACK_PARENT) != 0u &&
            rnd != NULL && rnd(500) == 0) {
            s->team = (s->team == NOV_TEAM_PLAYER) ? NOV_TEAM_ENEMY
                                                   : NOV_TEAM_PLAYER;
            s->seeking = 1;
            s->turn_away = 0.0f;
        }
    }
    return hit;
}

/*
 * PE: FUN_0041fd30 — match, its spawn-time confusion roll: one
 * rnd(100), once per shot, against the system's Interference. The PE
 * takes it at the spawner; we take it on the shot's first pass through
 * here, which is the same one roll a frame later. Re-rolling every
 * frame confused essentially every seeker within moments instead of
 * roughly Interference percent of them.
 */
int nov_combat_apply_interference(nov_combat *c,
                                  int effective_interference,
                                  int (*roll100)(void))
{
    int i;
    int hit = 0;

    if (c == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MAX_SHOTS; i++) {
        nov_shot *s = &c->shots[i];

        if (!s->alive || !s->seeking || s->interf_rolled) {
            continue;
        }
        if ((s->seeker_flags & NOV_SEEK_CONFUSED_INTERF) == 0u) {
            continue;
        }
        s->interf_rolled = 1;
        if (effective_interference <= 0) {
            continue;
        }
        if (roll100 != NULL && roll100() >= effective_interference) {
            continue;
        }
        s->seeking = 0;
        /*
         * PE shot +0x30 = 999: a confused missile stops homing AND
         * drops off point defence's list — it is no longer coming for
         * anybody. What it does instead is the swerve in
         * nov_combat_step.
         */
        s->confused = 1;
        hit++;
    }
    return hit;
}

