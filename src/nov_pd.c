/*
 * Point defence: one ship's pass at the missiles coming for it.
 *
 * See nov_pd.h for the shape of PE FUN_0043a310 and for exactly which
 * parts of it are reproduced here and which are modelled.
 */
#include "nov_pd.h"

#include "nov_weap.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* PE: FUN_0043a310 — match, its range derivation. */
float nov_pd_range(const nov_weap *w)
{
    float r;

    if (w == NULL) {
        return 0.0f;
    }
    if (w->guidance == NOV_GUIDE_PD_BEAM) {
        return w->beam_length > 0 ? (float)w->beam_length : 0.0f;
    }
    /* The PE rounds the weapon's own reach to a whole pixel, then × 1.5. */
    r = nov_weap_speed_cs(w) * nov_weap_lifetime_s(w);
    return floorf(r + 0.5f) * 1.5f;
}

/*
 * PE: FUN_0043a310 — close, its incoming-shot test; the PE also requires
 * the missile to be aimed at the defender or its leader, which our shots
 * cannot answer.
 */
int nov_pd_shot_targetable(const nov_shot *s, int defender_team)
{
    if (s == NULL || !s->alive) {
        return 0;
    }
    /* Only homing weapons can be intercepted. */
    if (!s->seeking) {
        return 0;
    }
    if ((s->weap_flags & NOV_WEAP_FLAG_NO_PD) != 0u) {
        return 0;
    }
    return s->team != defender_team ? 1 : 0;
}

/* PE: FUN_0043a310 — subset, its weapon scan. */
int nov_pd_pick_weapon(const nov_combat *c, int cloaked)
{
    int i;

    if (c == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        const nov_weapon_runtime *wr = &c->weapons[i];

        if (!wr->loaded || !nov_weap_is_point_defense(&wr->def)) {
            continue;
        }
        if (wr->cooldown > 0.0f || wr->ammo == 0) {
            continue;
        }
        if (cloaked &&
            (wr->def.flags2 & NOV_WEAP2_FIRE_CLOAKED) == 0u) {
            continue;
        }
        return i;
    }
    return -1;
}

/* PE: FUN_0043a310 — subset, its second scan's per-ship tests. */
int nov_pd_ship_targetable(const nov_pd_ship *s)
{
    if (s == NULL || !s->alive || s->cls == NULL) {
        return 0;
    }
    if ((s->cls->flags2 & NOV_SHIP_FLAG2_PD_TARGET) == 0u) {
        return 0;
    }
    if (s->disabled || !s->hostile) {
        return 0;
    }
    return 1;
}

/*
 * Bearing from (x, y) to (tx, ty) in degrees, 0 = up, clockwise.
 *
 * PE: FUN_0043b670 — match, the bearing between two points.
 */
static float bearing_to(float x, float y, float tx, float ty)
{
    return (float)(atan2((double)(tx - x), (double)-(ty - y)) * 180.0 / M_PI);
}

/* PE: FUN_0043a310 — close; see nov_pd.h for what is modelled. */
int nov_pd_run(nov_combat *defender,
               const nov_ship_class *hull,
               int team,
               float x,
               float y,
               float heading_deg,
               int cloaked,
               nov_combat **pools,
               int pool_count,
               const nov_pd_ship *ships,
               int ship_count,
               int *out_slot,
               float *out_bearing)
{
    int slot;
    const nov_weap *w;
    float reach;
    float best2 = 0.0f;
    nov_shot *best = NULL;
    int p;
    int dmg;

    if (out_slot != NULL) {
        *out_slot = -1;
    }
    if (defender == NULL || pools == NULL || pool_count <= 0) {
        return 0;
    }
    slot = nov_pd_pick_weapon(defender, cloaked);
    if (slot < 0) {
        return 0;
    }
    w = &defender->weapons[slot].def;
    reach = nov_pd_range(w);
    if (reach <= 0.0f) {
        return 0;
    }

    for (p = 0; p < pool_count; p++) {
        int i;

        if (pools[p] == NULL || pools[p] == defender) {
            continue;
        }
        for (i = 0; i < NOV_MAX_SHOTS; i++) {
            nov_shot *s = &pools[p]->shots[i];
            float dx;
            float dy;
            float d2;
            float bearing;

            if (!nov_pd_shot_targetable(s, team)) {
                continue;
            }
            dx = s->x - x;
            dy = s->y - y;
            d2 = dx * dx + dy * dy;
            if (d2 > reach * reach) {
                continue;
            }
            if (best != NULL && d2 >= best2) {
                continue;
            }
            /*
             * A turret will not swing into its own blind spot for a
             * missile any more than it will for a ship.
             */
            bearing = bearing_to(x, y, s->x, s->y);
            if (nov_weap_turret_blind((unsigned)w->flags,
                                      hull != NULL ? (unsigned)hull->flags
                                                   : 0u,
                                      heading_deg, bearing)) {
                continue;
            }
            best = s;
            best2 = d2;
        }
    }

    /*
     * Nothing incoming, so look for a ship. The PE only reaches this
     * scan when the first one came up empty, which is why a turret busy
     * with missiles stops shooting at hulls.
     */
    if (best == NULL) {
        int bs = -1;
        int si;

        for (si = 0; si < ship_count && ships != NULL; si++) {
            float d2;
            float bearing;
            float dx;
            float dy;

            if (!nov_pd_ship_targetable(&ships[si])) {
                continue;
            }
            dx = ships[si].x - x;
            dy = ships[si].y - y;
            d2 = dx * dx + dy * dy;
            if (d2 > reach * reach) {
                continue;
            }
            if (bs >= 0 && d2 >= best2) {
                continue;
            }
            bearing = bearing_to(x, y, ships[si].x, ships[si].y);
            if (nov_weap_turret_blind((unsigned)w->flags,
                                      hull != NULL ? (unsigned)hull->flags
                                                   : 0u,
                                      heading_deg, bearing)) {
                continue;
            }
            bs = si;
            best2 = d2;
            if (out_bearing != NULL) {
                *out_bearing = bearing;
            }
        }
        if (bs < 0) {
            return 0;
        }
        if (out_slot != NULL) {
            *out_slot = slot;
        }
        return 2;
    }

    /*
     * LAB_00438630, the collision callback a Guidance 9 shot is
     * registered with: "100% of mass damage plus 50% of energy damage",
     * in the Bible's own words under Durability. Note the order — the
     * PE takes the damage off a shot whose Durability is still above
     * zero and lets it fly on regardless, and destroys it on the NEXT
     * hit. So a Durability of one is two hits, not one, and a Durability
     * of zero is one hit, which is every guided weapon CE ships.
     */
    dmg = (int)w->mass_damage + (int)w->energy_damage / 2;
    if (best->health > 0) {
        best->health -= dmg;
    } else {
        best->alive = 0;
        best->expired = 0;
    }

    /*
     * PE FUN_0043a310 adds the reload rather than assigning it, and
     * divides by the number mounted exactly as an ordinary bank does.
     */
    {
        int mounts = 1;
        if (hull != NULL && hull->weapons[slot].count > 0) {
            mounts = (int)hull->weapons[slot].count;
        }
        defender->weapons[slot].cooldown +=
            nov_weap_reload_s(w) / (float)mounts;
    }
    if (defender->weapons[slot].ammo > 0) {
        defender->weapons[slot].ammo--;
    }
    return 1;
}
