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
    out->impact = nov_read_be16s(data + 20);
    out->explode_type = nov_read_be16s(data + 22);
    if (size >= 30u) {
        out->prox_radius = nov_read_be16s(data + 24);
        out->blast_radius = nov_read_be16s(data + 26);
        out->flags = nov_read_be16(data + 28);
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

int nov_weap_is_projectile(const nov_weap *w)
{
    if (w == NULL) {
        return 0;
    }
    /* Beams need a separate path; skip for now. */
    if (w->guidance == NOV_WEAP_GUIDE_BEAM ||
        w->guidance == NOV_WEAP_GUIDE_TURRET_BEAM) {
        return 0;
    }
    return 1;
}
