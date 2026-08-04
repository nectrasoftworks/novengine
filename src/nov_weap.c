#include "nov_weap.h"

#include "nov_endian.h"
#include "nov_ship.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>

/*
 * wëap binary (EVNEW CWeapResource::Load), big-endian, 134 bytes:
 *  0 reload, lifetime, mass_dmg, energy_dmg, guidance, speed,
 *    ammo_type, graphics, inaccuracy, sound, impact, ...
 *
 * PE: FUN_004bd3c0 — subset, the wëap arm of PE's object-data loader,
 * which copies the resource into the 200-byte records at DAT_005912b4
 * (Speed there is already divided by DAT_00575e48 = 100). We parse the
 * fields the engine acts on.
 */
int nov_weap_parse(nov_weap *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 24u) {
        return NOV_ERR_FORMAT;
    }

    out->id = id;
    out->reload = nov_read_be16s(data + 0);
    out->lifetime = nov_read_be16s(data + 2);
    out->mass_damage = nov_read_be16s(data + 4);
    out->energy_damage = nov_read_be16s(data + 6);
    out->guidance = nov_read_be16s(data + 8);
    out->speed = nov_read_be16s(data + 10);
    out->ammo_type = nov_read_be16s(data + 12);
    out->graphics = nov_read_be16s(data + 14);
    out->inaccuracy = nov_read_be16s(data + 16);
    out->sound = nov_read_be16s(data + 18);
    out->exit_type = -1; /* Bible: −1 = fire from the ship centre */
    out->impact = nov_read_be16s(data + 20);
    out->explode_type = nov_read_be16s(data + 22);
    if (size >= 30u) {
        out->prox_radius = nov_read_be16s(data + 24);
        out->blast_radius = nov_read_be16s(data + 26);
        out->flags = nov_read_be16(data + 28);
    }
    /*
     * Seeker @0x1e and Decay @0x22, with SmokeSet between them and
     * Particles after — the Bible's order, and it lands exactly on
     * BeamLength at 0x30 with PartColor's four bytes at 0x2c.
     */
    if (size >= 0x24u) {
        out->seeker = nov_read_be16(data + 0x1e);
        out->decay = nov_read_be16s(data + 0x22);
    }
    /*
     * Submunitions, disk +0x3e..+0x44 → PE runtime +0x7a/+0x7c/+0x7e/
     * +0x80 (spawner FUN_00420d30). Offsets verified against the shipped
     * Multi-Torpedo and Nanites — see nov_weap.h.
     */
    out->sub_type = -1;
    if (size >= 0x46u) {
        out->sub_count = nov_read_be16s(data + 0x3e);
        out->sub_type = nov_read_be16s(data + 0x40);
        out->sub_theta = nov_read_be16s(data + 0x42);
        /* Loader normalisation: SubTheta -1 reads as 0, so those
         * submunitions stack straight ahead rather than fanning one
         * degree apart. */
        if (out->sub_theta == -1) {
            out->sub_theta = 0;
        }
        out->sub_limit = nov_read_be16s(data + 0x44);
    }
    /* ExitType: disk +0x58 → PE weap mem+0x6c (spawner 0041fd30). */
    if (size >= 0x4au) {
        out->flags2 = nov_read_be16(data + 0x48);
    }
    if (size >= 0x4cu) {
        out->ionization = nov_read_be16s(data + 0x4a);
        if (out->ionization < 0) {
            out->ionization = 0;
        }
    }
    if (size >= 0x66u) {
        int k;

        for (k = 0; k < 4; k++) {
            nov_i16 v = nov_read_be16s(data + 0x5e + (size_t)k * 2u);

            if (v < 0) {
                v = 0;
            }
            if (v > 100) {
                v = 100;
            }
            out->jam_vuln[k] = v;
        }
    }
    /*
     * Durability is disk +0x68, not +0x5a. The loader is explicit —
     * weap+0x6e comes from disk +0x68 and weap+0xb4 from disk +0x5a —
     * and the spawner fills each shot's health from weap+0x6e. The
     * shipped data settles it twice over: the two columns are disjoint,
     * +0x68 nonzero on the eight guided munitions point defence shoots
     * at (IR/Radar/Grav/EW/Hellhound Missile, Raven Rocket, Raven
     * Turret, EMP Torp.) and +0x5a nonzero on the rapid-fire guns and
     * beams (both chainguns, Pulse Laser, Polaron and Ion Cannon, the
     * Graviton Beams). +0x5a is BurstCount.
     *
     * Read from +0x5a, every missile in the game had durability 0 and
     * died to the first PD hit — which is what the old comment here
     * concluded from the data rather than from the loader.
     */
    if (size >= 0x6au) {
        nov_i16 dur = nov_read_be16s(data + 0x68);
        out->durability = dur > 0 ? dur : 0;
    }
    if (size >= 0x5au) {
        nov_i16 et = nov_read_be16s(data + 0x58);
        out->exit_type = (et >= 0 && et < 4) ? et : (nov_i16)-1;
    }
    /* BurstCount / BurstReload: shipped data, nine weapons use them. */
    if (size >= 0x5eu) {
        nov_i16 bc = nov_read_be16s(data + 0x5a);
        nov_i16 br = nov_read_be16s(data + 0x5c);

        out->burst_count = bc > 0 ? bc : 0;
        out->burst_reload = br > 0 ? br : 0;
    }
    if (size >= 0x3eu) {
        out->beam_length = nov_read_be16s(data + 0x30);
        out->beam_width = nov_read_be16s(data + 0x32);
        out->falloff = nov_read_be16s(data + 0x34);
        out->beam_color = ((nov_u32)nov_read_be16(data + 0x36) << 16) |
                          (nov_u32)nov_read_be16(data + 0x38);
        out->corona_color = ((nov_u32)nov_read_be16(data + 0x3a) << 16) |
                            (nov_u32)nov_read_be16(data + 0x3c);
        /*
         * PE loader: a beam with no authored falloff gets the default 16,
         * and the corona is what that value shapes.
         */
        if (out->beam_length > 0 && out->falloff < 1) {
            out->falloff = 16;
        }
    }
    /* Turn rate, disk +0x6a → PE weap +0x58 as raw x 0.1 deg/frame. */
    if (size >= 0x6cu) {
        out->turn_rate = nov_read_be16s(data + 0x6a);
    }
    /* Bible MaxAmmo: disk +0x6c → PE weap +0x1e (loader 004bfe14). */
    if (size >= 0x6eu) {
        out->max_ammo = nov_read_be16s(data + 0x6c);
    }
    if (size >= 0x72u) {
        out->li_density = nov_read_be16s(data + 0x6e);
        out->li_amplitude = nov_read_be16s(data + 0x70);
        /*
         * PE loader: lightning needs at least two zig-zags per 100 px, has
         * no corona at all, and requires a core width and amplitude of at
         * least one — the Bible says the same in prose.
         */
        if (out->li_density > 0) {
            if (out->li_density < 2) {
                out->li_density = 2;
            }
            out->falloff = 0;
            if (out->beam_width < 1) {
                out->beam_width = 1;
            }
            if (out->li_amplitude < 1) {
                out->li_amplitude = 1;
            }
        }
    }

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "weap %d", (int)id);
    }
    /* First link only; whoever holds a store folds the chain in. */
    out->travel_px = nov_weap_travel_px(NULL, out);
    return NOV_OK;
}

/*
 * See nov_weap.h. The accumulation is float at every step, as the PE's
 * is: (float)Lifetime × the stored Speed/100, added into a float.
 *
 * PE: FUN_004bd3c0 — match, its weap+0x5c pass.
 */
float nov_weap_travel_px(const struct nov_store *store, const nov_weap *w)
{
    float acc = 0.0f;
    nov_weap cur;
    int g;
    int depth;

    if (w == NULL) {
        return 0.0f;
    }
    g = w->guidance;
    if (g == NOV_GUIDE_BEAM || g == NOV_GUIDE_TURRET_BEAM ||
        g == NOV_GUIDE_PD_BEAM) {
        return (float)w->beam_length;
    }
    /*
     * Guidance -1, 1, 4 and 6..9 walk the chain; anything else — the
     * freefall bombs and the fighter bays — is left at zero.
     */
    if (g != NOV_GUIDE_UNGUIDED && g != NOV_GUIDE_HOMING &&
        g != NOV_GUIDE_TURRET &&
        !(g >= NOV_GUIDE_ROCKET && g <= NOV_GUIDE_PD_TURRET)) {
        return 0.0f;
    }
    cur = *w;
    for (depth = 0; depth < 256; depth++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;

        acc += (float)cur.lifetime * ((float)cur.speed / 100.0f);
        if (cur.sub_count < 1) {
            break;
        }
        /*
         * A link that submunitions into itself adds its own leg
         * SubLimit more times and ends the walk.
         */
        if (cur.sub_type == cur.id) {
            if (cur.sub_limit > 0) {
                acc += (float)cur.lifetime * (float)cur.sub_limit *
                       ((float)cur.speed / 100.0f);
            }
            break;
        }
        if (store == NULL) {
            break;
        }
        (void)nov_type_parse("weap", &t);
        ref = nov_store_find(store, &t, cur.sub_type);
        if (ref == NULL) {
            break;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_weap_parse(&cur, cur.sub_type, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            break;
        }
    }
    return acc;
}

/*
 * PE: FUN_004bd3c0 — match, the loader's Speed / DAT_00575e48 per frame,
 * expressed per second.
 */
float nov_weap_speed_cs(const nov_weap *w)
{
    float spd;
    if (w == NULL) {
        return 0.0f;
    }
    /* Bible: Speed = pixels per frame * 100 */
    spd = (float)w->speed / 100.0f;
    if (spd < 0.0f) {
        spd = 0.0f;
    }
    return spd * NOV_TICK_HZ;
}

/*
 * PE: FUN_004bd3c0 — close, PE keeps the field in frames and counts it
 * down; we hand out seconds.
 */
float nov_weap_lifetime_s(const nov_weap *w)
{
    if (w == NULL || w->lifetime <= 0) {
        return 0.0f;
    }
    return (float)w->lifetime / NOV_TICK_HZ;
}

/*
 * PE: FUN_004bd3c0 — close, Reload stays in frames in PE; we hand out
 * seconds and substitute a floor when the field is unset.
 */
float nov_weap_reload_s(const nov_weap *w)
{
    if (w == NULL || w->reload <= 0) {
        return 0.05f;
    }
    return (float)w->reload / NOV_TICK_HZ;
}

/*
 * PE: Bible wëap Guidance 0/3/10 — match.
 */
int nov_weap_is_beam(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    return (w->guidance == NOV_GUIDE_BEAM ||
            w->guidance == NOV_GUIDE_TURRET_BEAM ||
            w->guidance == NOV_GUIDE_PD_BEAM)
               ? 1
               : 0;
}

/*
 * PE: Bible wëap Guidance 3/4/7/8/9/10 — match.
 */
int nov_weap_is_turret(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    switch (w->guidance) {
    case NOV_GUIDE_TURRET_BEAM:
    case NOV_GUIDE_TURRET:
    case NOV_GUIDE_FRONT_TURRET:
    case NOV_GUIDE_REAR_TURRET:
    case NOV_GUIDE_PD_TURRET:
    case NOV_GUIDE_PD_BEAM:
        return 1;
    default:
        return 0;
    }
}

/*
 * PE: Bible wëap Guidance 9/10 — match.
 */
int nov_weap_is_point_defense(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    return (w->guidance == NOV_GUIDE_PD_TURRET ||
            w->guidance == NOV_GUIDE_PD_BEAM)
               ? 1
               : 0;
}

/* PE: Bible wëap Flags 0x0002 — match. */
int nov_weap_is_secondary(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    return (w->flags & NOV_WEAP_FLAG_SECOND_TRIG) != 0u;
}

/* PE: HandleShot 00435830 — match, its Decay accumulator. */
int nov_weap_decay_loss(int decay_frames, float age_s)
{
    float frames;

    if (decay_frames <= 0 || age_s <= 0.0f) {
        return 0;
    }
    frames = age_s * NOV_TICK_HZ;
    /*
     * The PE adds the frame delta to an accumulator, fires when the
     * accumulator is strictly GREATER than Decay, and only then resets
     * it. So a period is Decay + 1 frames, not Decay — the Bible rounds
     * that off and the code does not.
     */
    return (int)(frames / (float)(decay_frames + 1));
}

/*
 * PE: FUN_0042f270 — match, its asteroid-hit damage (FUN_00436ff0 is the
 * ship-hit handler and never touches asteroids). One PE step is left
 * out: a global "double damage" cheat (DAT_00596d34, a GameLoop pref/key
 * toggle) that would multiply this by 2. It is 0 in normal play, so
 * omitting it changes nothing unless that cheat is modelled — which it
 * is not here. #51.
 */
int nov_weap_asteroid_damage(int mass_damage,
                             int energy_damage,
                             unsigned flags2,
                             int is_beam)
{
    int d = is_beam ? mass_damage : energy_damage;

    if (d < 0) {
        d = 0;
    }
    if ((flags2 & NOV_WEAP2_ASTEROID_X10) != 0u) {
        d *= 10;
    }
    return d;
}

/*
 * PE: Bible wëap Guidance 99 — match.
 */
int nov_weap_is_fighter_bay(const nov_weap *w)
{
    return (w != NULL && w->guidance == NOV_GUIDE_FIGHTER_BAY) ? 1 : 0;
}

/*
 * PE: none — arithmetic helper.
 */
static float wrap_deg(float d)
{
    while (d < 0.0f) {
        d += 360.0f;
    }
    while (d >= 360.0f) {
        d -= 360.0f;
    }
    return d;
}

/*
 * PE: none — arithmetic helper.
 */
static float delta_deg(float from, float to)
{
    float d = to - from;
    while (d > 180.0f) {
        d -= 360.0f;
    }
    while (d <= -180.0f) {
        d += 360.0f;
    }
    return d;
}

/* PE: FUN_0046b360 — match. */
int nov_weap_turret_blind(unsigned weap_flags,
                          unsigned ship_flags,
                          float hull_heading_deg,
                          float target_bearing_deg)
{
    float d = delta_deg(hull_heading_deg, target_bearing_deg);
    unsigned bit;

    if (d < 0.0f) {
        d = -d;
    }
    /*
     * The PE rounds the hull heading to a whole degree before taking the
     * difference, and compares the integer result against 46 and 136.
     */
    if (d < 46.0f) {
        bit = NOV_WEAP_FLAG_BLIND_FRONT; /* 0x1000, same value both sides */
    } else if (d < 136.0f) {
        bit = NOV_WEAP_FLAG_BLIND_SIDES;
    } else {
        bit = NOV_WEAP_FLAG_BLIND_REAR;
    }
    return ((weap_flags & bit) != 0u || (ship_flags & bit) != 0u) ? 1 : 0;
}

/*
 * PE: Bible wëap Guidance — match, the per-mode aim (full turrets bear on
 * the target, 7 and 8 clamp to their ±45° quadrant, the rest fire along
 * the hull).
 */
float nov_weap_aim_deg(const nov_weap *w,
                       float ship_heading_deg,
                       float target_bearing_deg,
                       int has_target)
{
    float centre;
    float d;

    if (w == NULL) {
        return ship_heading_deg;
    }
    switch (w->guidance) {
    case NOV_GUIDE_TURRET:
    case NOV_GUIDE_TURRET_BEAM:
    case NOV_GUIDE_PD_TURRET:
    case NOV_GUIDE_PD_BEAM:
        /* Full turrets bear straight on the target. */
        return has_target ? wrap_deg(target_bearing_deg)
                          : wrap_deg(ship_heading_deg);
    case NOV_GUIDE_FRONT_TURRET:
    case NOV_GUIDE_REAR_TURRET:
        centre = (w->guidance == NOV_GUIDE_REAR_TURRET)
                     ? wrap_deg(ship_heading_deg + 180.0f)
                     : wrap_deg(ship_heading_deg);
        if (!has_target) {
            return centre; /* Bible: fires straight ahead with no target */
        }
        d = delta_deg(centre, target_bearing_deg);
        if (d > NOV_WEAP_QUADRANT_DEG) {
            d = NOV_WEAP_QUADRANT_DEG;
        }
        if (d < -NOV_WEAP_QUADRANT_DEG) {
            d = -NOV_WEAP_QUADRANT_DEG;
        }
        return wrap_deg(centre + d);
    default:
        return wrap_deg(ship_heading_deg);
    }
}

/*
 * PE: Bible wëap AmmoType — match.
 */
int nov_weap_ammo_kind_of(const nov_weap *w)
{
    if (w == NULL) {
        return NOV_AMMO_UNLIMITED;
    }
    if (w->ammo_type == -999) {
        return NOV_AMMO_SUICIDE;
    }
    if (w->ammo_type <= -1000) {
        return NOV_AMMO_FUEL;
    }
    if (w->ammo_type >= 0 && w->ammo_type <= 255) {
        return NOV_AMMO_FROM_WEAPON;
    }
    return NOV_AMMO_UNLIMITED;
}

/*
 * PE: Bible wëap AmmoType — match.
 */
nov_i16 nov_weap_ammo_source(const nov_weap *w)
{
    if (w == NULL || nov_weap_ammo_kind_of(w) != NOV_AMMO_FROM_WEAPON) {
        return -1;
    }
    /* Bible: AmmoType 3 means weapon id 128 + 3. */
    return (nov_i16)(128 + w->ammo_type);
}

/*
 * PE: Bible wëap AmmoType — match.
 */
int nov_weap_ammo_fuel_tenths(const nov_weap *w)
{
    int v;
    if (w == NULL || nov_weap_ammo_kind_of(w) != NOV_AMMO_FUEL) {
        return 0;
    }
    /* -1005 → abs(-1005 + 1000) = 5 tenths of a fuel unit. */
    v = (int)w->ammo_type + 1000;
    return v < 0 ? -v : v;
}

/*
 * PE: Bible wëap Guidance — match, the modes that fly as a shot; beams
 * and bays take their own paths in PE too.
 */
int nov_weap_is_projectile(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    /* Beams and fighter bays need their own paths. */
    if (nov_weap_is_beam(w) || nov_weap_is_fighter_bay(w)) {
        return 0;
    }
    return 1;
}

/*
 * PE: Bible wëap Flags2 0x0400 — match; PE 00437e20 gates stellar damage
 * on it.
 */
int nov_weap_is_planet_type(const nov_weap *w)
{
    return w != NULL && (w->flags2 & NOV_WEAP2_PLANET_TYPE) != 0u;
}

/*
 * PE: Bible wëap Guidance 1 — match.
 */
int nov_weap_is_guided(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    /*
     * Only Guidance 1 seeks. The Bible is explicit — the Seeker field
     * "controls how a guided weapon (Guidance = 1) behaves" — so the
     * turret and rocket forms are not guided and JamVuln does not apply
     * to them, however they are aimed.
     */
    return w->guidance == NOV_GUIDE_HOMING;
}

/*
 * PE: Bible wëap Sound — match (0-63 → snd 200-263, -1 silent).
 */
nov_i16 nov_weap_sound_id(const nov_weap *w)
{
    /*
     * PE: the runtime lookup (&DAT_00591574)[weap[0xe]] (#79) is a cache
     * of the sounds pre-decoded from snd 200 + index at startup, so the
     * effective id is the Bible's 200 + Sound (0..63) — settled.
     */
    if (w == NULL || w->sound < 0 || w->sound > 63) {
        return -1;
    }
    return (nov_i16)(200 + w->sound);
}


/*
 * PE: FUN_0046f3f0 — match.
 *
 * Three arms, in the PE's order. Beyond the radius is zero; exactly at
 * the centre the PE's `else if (0 < dist2)` guard fails and the base
 * damage passes through untouched; everything between is scaled and
 * TRUNCATED — the FIST/FSUBP idiom at 0046f467, not a round, with the
 * scale computed at the FPU's 53-bit precision off float inputs. At
 * exactly the radius the scale is zero, so the rim does nothing — the
 * blast circle is open, not closed.
 */
int nov_weap_blast_ion(int base, float dist2, int blast_radius)
{
    float r2;
    double scaled;

    if (blast_radius <= 0) {
        return 0;
    }
    r2 = (float)blast_radius * (float)blast_radius;
    if (r2 < dist2) {
        return 0;
    }
    if (dist2 <= 0.0f) {
        return base;
    }
    scaled = (double)base * (1.0 - (double)dist2 / (double)r2);
    if (scaled <= 0.0) {
        return 0;
    }
    return (int)scaled;
}

/*
 * PE: FUN_00420d30 — subset, its entry guards.
 */
int nov_weap_sub_allowed(const nov_weap *w, int depth)
{
    if (w == NULL || w->sub_type == -1 || w->sub_count < 1) {
        return 0;
    }
    /* limit > 0 and this shot already at it: no further splits. */
    if (w->sub_limit > 0 && w->sub_limit <= depth) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_00420d30 — subset, the heading arithmetic.
 *
 * Positive theta rolls per submunition: heading + theta - rnd(2*theta+1),
 * a uniform spread over [-theta, +theta]. Negative theta is deterministic:
 * back up by |theta|*(count-1)/2 (integer halving, as the PE does it) and
 * step forward |theta| per index, giving an evenly spaced fan centred on
 * the parent. Zero passes the heading through.
 */
float nov_weap_sub_heading(float parent_heading,
                           int theta,
                           int index,
                           int count,
                           int (*rnd)(int))
{
    float h = parent_heading;

    if (theta > 0) {
        int roll = (rnd != NULL) ? rnd(theta * 2 + 1) : 0;

        h += (float)(theta - roll);
    } else if (theta < 0) {
        int spread = -theta;

        h -= (float)((spread * (count - 1)) / 2);
        h += (float)(spread * index);
    }
    /* The PE wraps with one conditional add and one subtract, not fmod. */
    if (h < 0.0f) {
        h += 360.0f;
    }
    if (h >= 360.0f) {
        h -= 360.0f;
    }
    return h;
}
