#include "nov_weap.h"

#include "nov_endian.h"
#include "nov_ship.h"

#include <stdio.h>
#include <string.h>

/*
 * wëap binary (EVNEW CWeapResource::Load), big-endian, 134 bytes:
 *  0 reload, lifetime, mass_dmg, energy_dmg, guidance, speed,
 *    ammo_type, graphics, inaccuracy, sound, impact, ...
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
    if (size >= 0x5au) {
        nov_i16 et = nov_read_be16s(data + 0x58);
        out->exit_type = (et >= 0 && et < 4) ? et : (nov_i16)-1;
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
    return NOV_OK;
}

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

float nov_weap_lifetime_s(const nov_weap *w)
{
    if (w == NULL || w->lifetime <= 0) {
        return 0.0f;
    }
    return (float)w->lifetime / NOV_TICK_HZ;
}

float nov_weap_reload_s(const nov_weap *w)
{
    if (w == NULL || w->reload <= 0) {
        return 0.05f;
    }
    return (float)w->reload / NOV_TICK_HZ;
}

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

int nov_weap_is_fighter_bay(const nov_weap *w)
{
    return (w != NULL && w->guidance == NOV_GUIDE_FIGHTER_BAY) ? 1 : 0;
}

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

nov_i16 nov_weap_ammo_source(const nov_weap *w)
{
    if (w == NULL || nov_weap_ammo_kind_of(w) != NOV_AMMO_FROM_WEAPON) {
        return -1;
    }
    /* Bible: AmmoType 3 means weapon id 128 + 3. */
    return (nov_i16)(128 + w->ammo_type);
}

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

int nov_weap_is_planet_type(const nov_weap *w)
{
    return w != NULL && (w->flags2 & NOV_WEAP2_PLANET_TYPE) != 0u;
}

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

nov_i16 nov_weap_sound_id(const nov_weap *w)
{
    if (w == NULL || w->sound < 0 || w->sound > 63) {
        return -1;
    }
    return (nov_i16)(200 + w->sound);
}

