#include "nov_traffic.h"
#include "nov_rank.h"

#include "nov_ion.h"

#include "nov_dude.h"
#include "nov_outf.h"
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

void nov_traffic_init(nov_traffic *t)
{
    if (t == NULL) {
        return;
    }
    memset(t, 0, sizeof(*t));
    t->gate_used = -1; /* 0 is not a valid spöb id, but be explicit */
}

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
        if (dx * dx + dy * dy > 2200.0f * 2200.0f) {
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

void nov_traffic_push_crime(nov_traffic *t, nov_i16 victim_govt, int crime)
{
    if (t == NULL || t->crime_count >= NOV_TRAFFIC_MAX_CRIMES) {
        return;
    }
    t->crimes[t->crime_count].victim_govt = victim_govt;
    t->crimes[t->crime_count].crime = crime;
    t->crime_count++;
}

void nov_traffic_clear_crimes(nov_traffic *t)
{
    if (t != NULL) {
        t->crime_count = 0;
    }
}

void nov_radar_blip_rgb(const nov_npc *n, int *out_r, int *out_g, int *out_b)
{
    int r = 220, g = 60, b = 50; /* hostile default */
    if (n != NULL) {
        if (n->role == 1 || n->fof == NOV_FOF_FRIENDLY) {
            r = 80;
            g = 220;
            b = 120;
        } else if (n->fof == NOV_FOF_NEUTRAL) {
            r = 220;
            g = 200;
            b = 60;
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
    for (i = 0; i < NOV_MAX_FX; i++) {
        nov_sprite_free(&t->fx[i].sprite);
    }
    memset(t, 0, sizeof(*t));
}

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

static float heading_to(float from_x, float from_y, float to_x, float to_y)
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

/* Signed shortest turn delta in (-180, 180]. */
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

int nov_npc_cloaked(const nov_npc *n)
{
    if (n == NULL || !n->has_cloak) {
        return 0;
    }
    /* PE 0046c7a0: >24 while engaging, >8 while fading out, >=16 else. */
    if (n->cloak > 24.0f && n->cloak_dir >= 0) {
        return 1;
    }
    if (n->cloak > 8.0f && n->cloak_dir < 0) {
        return 1;
    }
    return n->cloak >= 16.0f;
}

/*
 * PE NPCs derive afterburner (+0xbd, FUN_0046b260) and cloak
 * (FUN_00467e80 NPC branch) from the class default outfits.
 */
static void resolve_default_outfits(nov_npc *n, const nov_store *store)
{
    int i;
    nov_type t_outf;
    if (n == NULL || store == NULL) {
        return;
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
        if (item.mod_type == NOV_MOD_AFTERBURNER) {
            n->has_afterburner = 1;
        } else if (item.mod_type == NOV_MOD_CLOAK) {
            n->has_cloak = 1;
            n->cloak_fuel_drain = (item.mod_val >> 4) & 0xf;
            n->cloak_shield_drain = (item.mod_val >> 8) & 0xf;
        }
    }
}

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
    n->role = 0;
    n->parent = -1;
    n->pers_id = -1;
    n->dock_dwell = 0.0f;
    n->docked_at = -1;
    n->dest_spob = -1;
    n->board_victim = -1;
    n->cloak_dir = -1;
    resolve_default_outfits(n, store);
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
            (float)((rand() % (2 * v + 1)) + 100 - v) * 0.01f;
    }
    n->alive = 1;
    return NOV_OK;
}

int nov_traffic_spawn_special(nov_traffic *t,
                              const nov_store *store,
                              nov_i16 ship_id,
                              float x,
                              float y,
                              float heading,
                              int fof,
                              int role)
{
    int i;
    int rc = nov_traffic_spawn_ship(t, store, ship_id, x, y, heading);
    if (rc != NOV_OK) {
        return -1;
    }
    /* Last spawned is the first free slot that is now alive — find it. */
    for (i = NOV_MAX_NPCS - 1; i >= 0; i--) {
        if (t->npcs[i].alive && t->npcs[i].ship_id == ship_id &&
            t->npcs[i].role == 0) {
            /* Prefer most recently filled: match position. */
            float dx = t->npcs[i].body.x - x;
            float dy = t->npcs[i].body.y - y;
            if (dx * dx + dy * dy < 4.0f) {
                t->npcs[i].fof = fof;
                t->npcs[i].role = role;
                if (fof == NOV_FOF_HOSTILE) {
                    t->npcs[i].ai_state = NOV_AI_ENGAGE;
                }
                return i;
            }
        }
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (t->npcs[i].alive && t->npcs[i].role == 0) {
            t->npcs[i].fof = fof;
            t->npcs[i].role = role;
            return i;
        }
    }
    return -1;
}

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
    ship_id = nov_dude_first_ship(store, dude_id);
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

        n->def_stellar = spob_id;
        n->gov = govt;
        /* PE launches them stationary, pointed out from the stellar. */
        n->body.vx = 0.0f;
        n->body.vy = 0.0f;
        n->ai_state = NOV_AI_ENGAGE;
        n->ai_order = NOV_AIO_DEFRET;
    }
    return slot;
}

void nov_traffic_set_player_jam(nov_traffic *t, const int *jam,
                                int (*roll100)(void))
{
    int i;

    if (t == NULL) {
        return;
    }
    t->jam_roll = roll100;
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
            t->pickups[i].tons = tons;
            t->pickups[i].life = life > 0.0f ? life : 60.0f;
            t->pickups[i].from_asteroid = 0;
            t->pickups[i].commodity = -1;
            return i;
        }
    }
    return -1;
}

int nov_traffic_spawn_ore(nov_traffic *t, float x, float y, int tons,
                          float life, int commodity)
{
    int rc = nov_traffic_spawn_pickup(t, x, y, tons, life);
    int i;

    if (rc != 0 && rc != NOV_OK) {
        return rc;
    }
    /* Tag the slot we just filled. */
    for (i = 0; i < NOV_MAX_PICKUPS; i++) {
        if (t->pickups[i].alive && t->pickups[i].x == x &&
            t->pickups[i].y == y && !t->pickups[i].from_asteroid) {
            t->pickups[i].from_asteroid = 1;
            t->pickups[i].commodity = commodity;
            break;
        }
    }
    return rc;
}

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
    if (dude.ai_type > 0) {
        fresh->ai_type = dude.ai_type;
    }
    /* The original ship simply stops existing (PE clears +0xb8). */
    nov_traffic_despawn(t, victim);
    return idx;
}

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

float nov_npc_heading_err(const nov_npc *n, float tx, float ty)
{
    float want;
    if (n == NULL) {
        return 0.0f;
    }
    want = heading_to(n->body.x, n->body.y, tx, ty);
    return angle_delta(n->body.heading_deg, want);
}

int nov_traffic_nearest_hostile(const nov_traffic *t,
                                int self_index,
                                float *out_dist)
{
    int i;
    int best = -1;
    float best_d = 1.0e12f;
    const nov_npc *self;
    if (t == NULL || self_index < 0 || self_index >= NOV_MAX_NPCS) {
        return -1;
    }
    self = &t->npcs[self_index];
    if (!self->alive) {
        return -1;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_npc *o = &t->npcs[i];
        float dx;
        float dy;
        float d;
        if (i == self_index || !o->alive) {
            continue;
        }
        if (o->role == 1) {
            continue; /* other escorts */
        }
        if (o->fof != NOV_FOF_HOSTILE) {
            continue;
        }
        if (nov_npc_cloaked(o)) {
            continue; /* PE: cloaked ships cannot be targeted */
        }
        dx = o->body.x - self->body.x;
        dy = o->body.y - self->body.y;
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

float nov_ai_calc_odds(float self_strength,
                       float ally_strength,
                       float hostile_strength)
{
    float denom;
    if (self_strength < 0.0f) {
        self_strength = 0.0f;
    }
    if (ally_strength < 0.0f) {
        ally_strength = 0.0f;
    }
    if (hostile_strength < 0.0f) {
        hostile_strength = 0.0f;
    }
    /* PE: if sVar1 == 0 then sVar1 = 1 before divide. */
    denom = self_strength + ally_strength;
    if (denom < 1.0f) {
        denom = 1.0f;
    }
    return hostile_strength / denom;
}

int nov_ai_should_flee(float armor, float max_armor, float courage, float odds)
{
    float armor_frac;
    (void)odds; /* PE does not export odds→FLEE constants yet */
    armor_frac = max_armor > 0.0f ? (armor / max_armor) : 1.0f;
    /* PE courage flee only (docs/re/ai-and-npcs.md). */
    return armor_frac < courage ? 1 : 0;
}

int nov_govt_has_class(const nov_govt_table *govts, nov_i16 npc_gov,
                       nov_i16 class_val)
{
    const nov_govt *g = nov_govt_get(govts, npc_gov);
    int k;

    if (g == NULL || class_val < 0) {
        return 0;
    }
    for (k = 0; k < 4; k++) {
        if (g->class_id[k] == class_val) {
            return 1;
        }
    }
    return 0;
}

int nov_reinforce_allowed(const nov_govt_table *govts, nov_i16 npc_gov,
                          int inhibit_class)
{
    if (inhibit_class == NOV_REINF_NO_INHIBITOR) {
        return 1; /* the player carries no inhibitor */
    }
    if (inhibit_class == -1) {
        return 0; /* -1 inhibits everyone, whatever their government */
    }
    return !nov_govt_has_class(govts, npc_gov, (nov_i16)inhibit_class);
}

int nov_reinforce_can_call(const nov_govt_table *govts,
                           const nov_reinforce_req *r,
                           int *out_block)
{
    if (out_block != NULL) {
        *out_block = 0;
    }
    if (r == NULL || r->npc_gov < 0 || r->fleet_id < 0) {
        return 0;
    }
    if (r->cooldown_left > 0.0f) {
        return 0;
    }
    if (r->already_blocked) {
        return 0;
    }
    /* PE: a ship that is not losing does not call for help. */
    if (r->odds <= 0.0f || r->odds <= r->odds_threshold) {
        return 0;
    }
    /* The fleet only answers its own government or an ally. */
    if (r->fleet_gov >= 0 && r->npc_gov != r->fleet_gov &&
        !nov_govt_allied(govts, r->npc_gov, r->fleet_gov)) {
        return 0;
    }
    /*
     * The inhibitor is checked against both the caller's government and
     * the fleet's, so blocking either end silences the call.
     */
    if (!nov_reinforce_allowed(govts, r->npc_gov, r->inhibit_class) ||
        (r->fleet_gov >= 0 &&
         !nov_reinforce_allowed(govts, r->fleet_gov, r->inhibit_class))) {
        if (out_block != NULL) {
            *out_block = 1;
        }
        return 0;
    }
    return 1;
}

int nov_traffic_fof_from_govt(const nov_govt_table *govts,
                              const nov_rank_table *ranks,
                              nov_i16 npc_gov,
                              nov_i16 player_gov,
                              int player_legal_record)
{
    const nov_govt *g = nov_govt_get(govts, npc_gov);

    if (g == NULL) {
        return NOV_FOF_NEUTRAL; /* independent / unknown govt */
    }
    if ((g->flags & NOV_GOVT_NEVER_ATTACK) != 0u) {
        return NOV_FOF_FRIENDLY;
    }
    /*
     * Rank flag 0x0100: this govt (or an ally of the rank's govt) will
     * not auto-attack the player. PE keeps govt+0x84 for it and reads
     * it from the AI target pick and is-hostile tests (0046e860(g,0));
     * it suppresses initiation, not alliance.
     */
    if (ranks != NULL &&
        nov_rank_grants(ranks, govts, npc_gov, NOV_RANK_F_NO_AUTO_ATTACK)) {
        if (player_gov >= 0 && nov_govt_allied(govts, npc_gov, player_gov)) {
            return NOV_FOF_FRIENDLY;
        }
        return NOV_FOF_NEUTRAL;
    }
    if (nov_govt_hostile_to_player(g, player_legal_record)) {
        return NOV_FOF_HOSTILE;
    }
    /* Enemies of the flag the player flies shoot on sight. */
    if (player_gov >= 0 && nov_govt_enemy(govts, npc_gov, player_gov)) {
        return NOV_FOF_HOSTILE;
    }
    if (player_gov >= 0 && nov_govt_allied(govts, npc_gov, player_gov)) {
        return NOV_FOF_FRIENDLY;
    }
    return NOV_FOF_NEUTRAL;
}

void nov_traffic_refresh_fof(nov_traffic *t,
                            const nov_govt_table *govts,
                            const nov_rank_table *ranks,
                            nov_i16 player_gov,
                            int player_legal_record)
{
    int i;
    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_npc *n = &t->npcs[i];
        if (!n->alive || n->role == 1) {
            continue; /* wingmen stay friendly */
        }
        /*
         * PE grudge (+0x96): a ship the player's side has shot — or a
         * scanner that caught contraband — stays hostile regardless of
         * what govt + legal record would say, until the grudge is
         * forgiven (bribe, or the AI clearing its target). Without this
         * the refresh un-hostiled a busted scanner one frame later.
         */
        if (n->took_damage) {
            n->fof = NOV_FOF_HOSTILE;
            continue;
        }
        n->fof = nov_traffic_fof_from_govt(govts, ranks, n->gov, player_gov,
                                          player_legal_record);
    }
}

void nov_npc_ai_order_step(nov_npc *n,
                           const nov_govt_table *govts,
                           float target_dx,
                           float target_dy,
                           int has_target,
                           int target_alive,
                           int enemy_available,
                           int can_hyper,
                           int player_scanned)
{
    nov_ai_in in;
    nov_ai_out out;
    const nov_govt *g;

    if (n == NULL || !n->alive) {
        return;
    }
    memset(&in, 0, sizeof(in));
    in.ai_type = n->ai_type > 0 ? n->ai_type : NOV_AITYPE_WARSHIP;
    in.order = n->ai_order;
    in.disabled = n->disabled;
    in.has_target = has_target;
    in.target_dx = target_dx;
    in.target_dy = target_dy;
    in.target_alive = target_alive;
    in.took_damage = n->took_damage;
    in.has_parent = n->role == 1;
    in.parent_is_player = n->role == 1;
    in.shields = n->shields;
    in.max_shields = n->max_shields;
    in.courage_class = n->courage_class > 0 ? n->courage_class
                                            : NOV_AI_COURAGE_TIMID;
    in.odds = n->odds;
    in.enemy_available = enemy_available;
    in.can_hyper = can_hyper;
    /* A handed-out destination is PE's "a stellar is available" case. */
    in.stellar_target = n->has_dest;

    g = nov_govt_get(govts, n->gov);
    in.govt_max_odds = g != NULL ? nov_govt_max_odds_ratio(g) : 1.0f;
    in.govt_retreats = g != NULL ? ((g->flags & NOV_GOVT_RETREATS) != 0u) : 1;
    /*
     * PE 00401800's scan gate: warships and interceptors of a
     * government with a SmugPenalty run inspections of the player.
     */
    in.is_police = (in.ai_type == NOV_AITYPE_WARSHIP ||
                    in.ai_type == NOV_AITYPE_INTERCEPTOR) &&
                   g != NULL && g->smug_penalty != 0;
    in.player_scanned = player_scanned;

    nov_ai_decide(&in, &out);
    n->ai_order = out.order;
    if (out.clear_target) {
        n->took_damage = 0;
    }
    switch (out.order) {
    case NOV_AIO_FIGHTSH:
    case NOV_AIO_INSPECT:
        n->ai_state = NOV_AI_ENGAGE;
        break;
    case NOV_AIO_DEFRET:
    case NOV_AIO_HYPOUT:
        n->ai_state = NOV_AI_FLEE;
        break;
    case NOV_AIO_WAIT:
        n->ai_state = NOV_AI_HOLD;
        break;
    default:
        n->ai_state = NOV_AI_CRUISE;
        break;
    }
}

void nov_npc_ai_think(nov_npc *n,
                      float dist_to_focus,
                      int focus_alive,
                      int wingman)
{
    float armor_frac;
    if (n == NULL || !n->alive) {
        return;
    }
    armor_frac =
        n->max_armor > 0.0f ? (n->armor / n->max_armor) : 1.0f;

    /* PE courage flee (AI_Routines); odds field written separately (CalcAIOdds). */
    if (nov_ai_should_flee(n->armor, n->max_armor, n->courage, n->odds)) {
        n->ai_state = NOV_AI_FLEE;
        return;
    }
    /* Leave FLEE once armor recovers past courage (+ hysteresis 0.15 bible MVP). */
    if (n->ai_state == NOV_AI_FLEE && armor_frac >= n->courage + 0.15f) {
        n->ai_state = NOV_AI_CRUISE;
    }

    if (wingman) {
        /* Escort wingman: fight hostiles; form-up (cruise) when none. */
        if (!focus_alive) {
            n->ai_state = NOV_AI_CRUISE;
            return;
        }
        if (dist_to_focus < n->aggro_range) {
            n->ai_state = NOV_AI_ENGAGE;
        } else if (n->ai_state == NOV_AI_ENGAGE &&
                   dist_to_focus > n->aggro_range * 1.25f) {
            n->ai_state = NOV_AI_CRUISE;
        } else if (n->ai_state != NOV_AI_ENGAGE) {
            n->ai_state = NOV_AI_CRUISE;
        }
        return;
    }

    /* Traffic vs player: FOF_FRIENDLY never engages player. */
    if (n->fof == NOV_FOF_FRIENDLY || n->fof == NOV_FOF_NEUTRAL) {
        n->ai_state = NOV_AI_CRUISE;
        return;
    }
    if (!focus_alive) {
        n->ai_state = NOV_AI_CRUISE;
        return;
    }
    if (dist_to_focus < n->aggro_range) {
        n->ai_state = NOV_AI_ENGAGE;
    } else if (n->ai_state == NOV_AI_ENGAGE &&
               dist_to_focus > n->aggro_range * 1.25f) {
        n->ai_state = NOV_AI_CRUISE;
    }
}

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
         * Traffic belongs to the system, not to the player: scatter it well
         * away from the camera (the original never materialises ships next to
         * you) and let each one fly to its stellar. Deterministic per system
         * and slot so a re-entry looks stable.
         */
        unsigned hash = (unsigned)syst_id * 2654435761u +
                        (unsigned)(i + 1) * 40503u;
        float ang = (float)(hash % 3600u) * (float)(M_PI / 1800.0);
        float dist = NOV_TRAFFIC_SPAWN_MIN +
                     (float)((hash >> 8) % 3400u);
        float x = cx + cosf(ang) * dist;
        float y = cy + sinf(ang) * dist;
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
        if (nov_traffic_spawn_ship(t, store, ship_id, x, y, h) == NOV_OK) {
            int k;
            spawned++;
            for (k = NOV_MAX_NPCS - 1; k >= 0; k--) {
                if (t->npcs[k].alive && t->npcs[k].ship_id == ship_id) {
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
                    break;
                }
            }
        }
    }
    printf("Spawned %d NPC ships (they shoot back)\n", spawned);
    return spawned > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

int nov_traffic_refresh_system(nov_traffic *t,
                               const nov_store *store,
                               nov_i16 syst_id,
                               float cx,
                               float cy,
                               int count)
{
    if (t == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    nov_traffic_free(t);
    nov_traffic_init(t);
    return nov_traffic_spawn_system(t, store, syst_id, cx, cy, count);
}

void nov_escort_bands(float turn_rate_deg_s, float *out_inner,
                      float *out_outer)
{
    /* PE works in degrees per 30 Hz frame; ours are continuous. */
    float per_frame = turn_rate_deg_s / NOV_TICK_HZ;
    float base = 10.0f - per_frame;

    if (out_inner != NULL) {
        *out_inner = (float)(int)(base * 30.0f + 0.5f);
    }
    if (out_outer != NULL) {
        *out_outer = (float)(int)(base * 60.0f + 0.5f);
    }
}

void nov_traffic_step(nov_traffic *t,
                      float dt,
                      float world_w,
                      float world_h,
                      float player_x,
                      float player_y,
                      float player_heading_deg)
{
    nov_traffic_step_v(t, dt, world_w, world_h, player_x, player_y,
                       player_heading_deg, 0.0f, 0.0f, NULL);
}

void nov_traffic_step_v(nov_traffic *t,
                        float dt,
                        float world_w,
                        float world_h,
                        float player_x,
                        float player_y,
                        float player_heading_deg,
                        float player_vx,
                        float player_vy,
                        const nov_store *store)
{
    int i;

    if (t == NULL || dt <= 0.0f) {
        return;
    }

    for (i = 0; i < NOV_MAX_NPCS; i++) {
        nov_npc *n = &t->npcs[i];
        float dx;
        float dy;
        float dist;
        float err;
        float tx;
        float ty;
        int wingman;
        int fire_team;
        int hi = -1;

        if (!n->alive) {
            continue;
        }

        wingman = (n->role == 1) ? 1 : 0;
        tx = player_x;
        ty = player_y;
        fire_team = NOV_TEAM_ENEMY;
        dist = 0.0f;

        /*
         * PE CalcAIOdds 004133f0: walk all live ships (same-system pool here),
         * accumulate class Strength for friendlies vs hostiles, write ratio.
         * No invented player weight or aggro filter — PE uses class/visibility
         * helpers (FUN_0040faa0) for the player; those constants stay RE-first.
         */
        {
            float self_s = (float)(n->cls.strength > 0 ? n->cls.strength : 1);
            float ally_s = 0.0f;
            float host_s = 0.0f;
            int j;
            for (j = 0; j < NOV_MAX_NPCS; j++) {
                const nov_npc *o = &t->npcs[j];
                float os;
                int related = 0;
                if (j == i || !o->alive || o->disabled) {
                    continue;
                }
                os = (float)(o->cls.strength > 0 ? o->cls.strength : 1);
                /*
                 * PE CalcAIOdds pools (004133f0): allied government →
                 * ally; enemy government OR attacking me → hostile.
                 */
                if (t->govts != NULL && n->gov >= 128 && o->gov >= 128) {
                    if (nov_govt_allied(t->govts, o->gov, n->gov)) {
                        ally_s += os;
                        related = 1;
                    } else if (nov_govt_enemy(t->govts, o->gov, n->gov)) {
                        host_s += os;
                        related = 1;
                    }
                }
                if (!related) {
                    /* FOF fallback for independents (gov −1). */
                    if (o->role == 1 || o->fof == NOV_FOF_FRIENDLY) {
                        if (n->fof == NOV_FOF_HOSTILE) {
                            host_s += os;
                        } else {
                            ally_s += os;
                        }
                    } else if (o->fof == NOV_FOF_HOSTILE) {
                        if (n->fof == NOV_FOF_HOSTILE) {
                            ally_s += os;
                        } else {
                            host_s += os;
                        }
                    }
                }
            }
            /*
             * Player term: hostile ships count the player at class
             * Strength × clamp(rating/(base×6400), 1, 2)
             * (_DAT_005750d8 = 1.0, _DAT_005751a0/00575040 = 2.0).
             */
            if (n->fof == NOV_FOF_HOSTILE && t->player_strength > 0) {
                float f = (float)t->rating_points /
                          ((float)t->base_strength * 6400.0f);
                if (f < 1.0f) {
                    f = 1.0f;
                }
                if (f > 2.0f) {
                    f = 2.0f;
                }
                host_s += (float)t->player_strength * f;
            }
            n->odds = nov_ai_calc_odds(self_s, ally_s, host_s);
        }

        if (wingman) {
            /* Escort: fight nearest HOSTILE; form-up on player when idle. */
            hi = nov_traffic_nearest_hostile(t, i, &dist);
            if (hi >= 0) {
                tx = t->npcs[hi].body.x;
                ty = t->npcs[hi].body.y;
                nov_npc_ai_think(n, dist, 1, 1);
                fire_team = NOV_TEAM_PLAYER; /* wingman shots hurt hostiles */
            } else {
                dx = player_x - n->body.x;
                dy = player_y - n->body.y;
                dist = sqrtf(dx * dx + dy * dy);
                nov_npc_ai_think(n, dist, 0, 1); /* no hostile → cruise */
                tx = player_x;
                ty = player_y;
            }
        } else {
            dx = player_x - n->body.x;
            dy = player_y - n->body.y;
            dist = sqrtf(dx * dx + dy * dy);
            /*
             * The order layer (nov_npc_ai_order_step, PE AI_Routines)
             * already mapped busy orders to their states this frame;
             * re-thinking here reset a healthy leaver's FLEE — and an
             * inspecting cop's ENGAGE — straight back to CRUISE, undoing
             * the order every frame. Think only for ships whose order
             * leaves the state free.
             */
            if (n->ai_state != NOV_AI_BOARD &&
                n->ai_order != NOV_AIO_HYPOUT &&
                n->ai_order != NOV_AIO_DEFRET &&
                n->ai_order != NOV_AIO_INSPECT &&
                n->ai_order != NOV_AIO_REFUEL &&
                n->ai_order != NOV_AIO_REPAIR) {
                nov_npc_ai_think(n, dist, 1, 0);
            }
            fire_team = NOV_TEAM_ENEMY;
            /*
             * PE order Plunder (13) → state 15: a pirate (dëde Booty)
             * that is not fighting heads for the nearest disabled,
             * unplundered hulk and boards it.
             */
            if (n->ai_state != NOV_AI_ENGAGE &&
                n->ai_state != NOV_AI_FLEE && n->booty != 0u) {
                if (n->ai_state != NOV_AI_BOARD) {
                    int j;
                    int best = -1;
                    float best_d = 1.0e9f;
                    for (j = 0; j < NOV_MAX_NPCS; j++) {
                        const nov_npc *o = &t->npcs[j];
                        float odx;
                        float ody;
                        float d2;
                        if (j == i || !o->alive || !o->disabled ||
                            o->plundered || o->being_boarded) {
                            continue;
                        }
                        odx = o->body.x - n->body.x;
                        ody = o->body.y - n->body.y;
                        d2 = odx * odx + ody * ody;
                        if (d2 < best_d) {
                            best_d = d2;
                            best = j;
                        }
                    }
                    if (best >= 0 && best_d < 1600.0f * 1600.0f) {
                        n->ai_state = NOV_AI_BOARD;
                        n->board_victim = best;
                        n->mov.board_timer = -1.0f;
                        t->npcs[best].being_boarded = 1;
                    }
                } else {
                    nov_npc *v = (n->board_victim >= 0 &&
                                  n->board_victim < NOV_MAX_NPCS)
                                     ? &t->npcs[n->board_victim]
                                     : NULL;
                    if (v == NULL || !v->alive || !v->disabled ||
                        v->plundered) {
                        if (v != NULL) {
                            v->being_boarded = 0;
                        }
                        n->ai_state = NOV_AI_CRUISE;
                        n->board_victim = -1;
                    }
                }
            }
        }

        n->body.thrust = 0;
        n->body.turn = 0;

        /* PE dock dwell: sit still until the timer runs out. */
        if (n->dock_dwell > 0.0f) {
            n->dock_dwell -= dt;
            if (n->dock_dwell <= 0.0f) {
                n->dock_dwell = 0.0f;
                /*
                 * PE 00405590 re-idles the ship to HiJack and lets the
                 * idle handler pick the next stellar or hyper out. Our
                 * destination pass always finds a stellar when one
                 * exists, which would keep every ship in traffic
                 * forever, so the hyper-out arm of that choice is
                 * rolled here: half the departures leave the system.
                 */
                n->ai_order = (rand() % 2 == 0) ? NOV_AIO_HYPOUT
                                                : NOV_AIO_HIJACK;
                n->docked_at = -1;
            }
            nov_body_wrap(&n->body, world_w, world_h);
            nov_combat_step(&n->combat, dt);
            continue;
        }

        /*
         * PE HandleShip recharges every ship each frame when not
         * disabled: shield rate = class ShieldRech×0.001/frame
         * (00463680; escorts — AiType 5 — recharge shields ×1.333
         * `_DAT_00575760`), armor = ArmorRech×0.001/frame (004638e0,
         * zero while disabled).
         */
        if (!n->disabled) {
            if (n->cls.shield_rech > 0 && n->max_shields > 0.0f &&
                n->shields < n->max_shields) {
                float sr = ((float)n->cls.shield_rech / 1000.0f) *
                           (float)NOV_TICK_HZ;
                if (n->role == 1) {
                    sr *= 1.333f;
                }
                n->shields += sr * dt;
                if (n->shields > n->max_shields) {
                    n->shields = n->max_shields;
                }
            }
            if (n->cls.armor_rech > 0 && n->max_armor > 0.0f &&
                n->armor < n->max_armor) {
                float ar = ((float)n->cls.armor_rech / 1000.0f) *
                           (float)NOV_TICK_HZ;
                n->armor += ar * dt;
                if (n->armor > n->max_armor) {
                    n->armor = n->max_armor;
                }
            }
        }

        /*
         * PE NPC auto-cloak (FUN_00411d00): class flags2 picks when to
         * cloak — 0x800 traveling, 0x2000 idle, 0x200 retreating,
         * 0x1000 attacking beyond 165 px per axis; fighters mirror the
         * carrier. Level fades over 0..32 (IsCloaked hysteresis
         * 24/16/8); shield-drain cloaks bleed nibble/sec and drop when
         * shields run dry (CanStayCloaked 00467e80).
         */
        if (n->has_cloak && !n->disabled) {
            int want = 0;
            nov_u16 f2 = n->cls.flags2;
            if ((f2 & 0x0800u) != 0u && n->ai_state == NOV_AI_CRUISE &&
                n->has_dest) {
                want = 1;
            }
            if ((f2 & 0x2000u) != 0u && n->ai_state == NOV_AI_CRUISE &&
                !n->has_dest) {
                want = 1;
            }
            if ((f2 & 0x0200u) != 0u && n->ai_state == NOV_AI_FLEE) {
                want = 1;
            }
            if ((f2 & 0x1000u) != 0u && n->ai_state == NOV_AI_ENGAGE &&
                (fabsf(player_x - n->body.x) > 165.0f ||
                 fabsf(player_y - n->body.y) > 165.0f)) {
                want = 1;
            }
            if (n->parent >= 0 && n->parent < NOV_MAX_NPCS &&
                t->npcs[n->parent].alive &&
                nov_npc_cloaked(&t->npcs[n->parent])) {
                want = 1;
            }
            if (want && n->cloak_shield_drain > 0 && n->shields <= 0.0f) {
                want = 0; /* CanStayCloaked: shield cloak needs shields */
            }
            n->cloak_dir = want ? 1 : -1;
            n->cloak += (want ? 1.0f : -1.0f) * dt * 30.0f;
            if (n->cloak > 32.0f) {
                n->cloak = 32.0f;
            }
            if (n->cloak < 0.0f) {
                n->cloak = 0.0f;
            }
            if (nov_npc_cloaked(n) && n->cloak_shield_drain > 0) {
                n->shields -= (float)n->cloak_shield_drain * dt;
                if (n->shields < 0.0f) {
                    n->shields = 0.0f;
                }
            }
        }

        /* PE disable: armor below Bible 33%/10% threshold → no thrust/fire. */
        {
            float thr = nov_ship_disable_armor_frac(&n->cls);
            float af =
                n->max_armor > 0.0f ? (n->armor / n->max_armor) : 1.0f;
            int was_disabled = n->disabled;
            n->disabled = (af < thr) ? 1 : 0;
            if (n->disabled && !was_disabled) {
                /* PE ApplyShotDamage records the disable as a crime. */
                nov_traffic_push_crime(t, n->gov, NOV_CRIME_DISABLE);
            }
            if (n->disabled) {
                /* PE HandleShip: damp vx/vy by 0.995/frame when disabled. */
                nov_body_damp_disabled(&n->body, dt);
            }
        }
        if (n->disabled) {
            n->ai_state = NOV_AI_HOLD;
            n->body.thrust = 0;
            n->body.turn = 0;
            nov_body_step_boost(&n->body, &n->cls, dt,
                                n->speed_mult > 0.0f ? n->speed_mult
                                                     : 1.0f);
            nov_body_wrap(&n->body, world_w, world_h);
            nov_combat_step(&n->combat, dt);
            continue;
        }

        if (n->ai_state == NOV_AI_BOARD && n->board_victim >= 0 &&
            n->board_victim < NOV_MAX_NPCS) {
            /* PE state 15: match velocity, creep on top, sit, plunder. */
            nov_npc *v = &t->npcs[n->board_victim];
            if (nov_ai_move_board(&n->mov, &n->body, &n->cls, &v->body,
                                  dt)) {
                v->plundered = 1;
                v->being_boarded = 0;
                printf("%s plundered the disabled %s.\n", n->name, v->name);
                n->ai_state = NOV_AI_CRUISE;
                n->board_victim = -1;
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->ai_order == NOV_AIO_HYPOUT && !n->has_dest &&
                   n->ai_state != NOV_AI_ENGAGE) {
            /*
             * PE FlyHypD (00405590 state 3): a departing ship burns
             * outward until it is clear of the system; HypJmp then
             * despawns it — here, the churn reaper once it is far
             * enough from the system centre. Before this branch the
             * HYPOUT order had no movement code at all, so every ship
             * that ever decided to leave just froze where it was.
             */
            float fx = world_w * 0.5f;
            float fy = world_h * 0.5f;

            if (fabsf(n->body.x - fx) < 1.0f &&
                fabsf(n->body.y - fy) < 1.0f) {
                /* Undocking from a dead-centre berth: leave along the
                 * current heading instead of atan2(0,0)'s due north. */
                float rad = n->body.heading_deg * (float)(3.14159265 / 180.0);

                fx = n->body.x - sinf(rad);
                fy = n->body.y + cosf(rad);
            }
            nov_ai_move_flee(&n->mov, &n->body, &n->cls, fx, fy,
                             n->has_afterburner, dt);
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->ai_state == NOV_AI_ENGAGE && dist > 1.0f) {
            /*
             * PE T+F / VeerOff / AfterBurn (00408150 states 6/16/17):
             * lead-aim toward the target, veer off head-on passes at
             * ±135°, afterburn the approach when able.
             */
            float tvx = 0.0f;
            float tvy = 0.0f;
            float t_head = 0.0f;
            float shot_speed = 0.0f;
            if (wingman && hi >= 0) {
                tvx = t->npcs[hi].body.vx;
                tvy = t->npcs[hi].body.vy;
                t_head = t->npcs[hi].body.heading_deg;
            } else if (!wingman) {
                tvx = player_vx;
                tvy = player_vy;
                t_head = player_heading_deg;
            }
            {
                int guided = 0;
                if (n->combat.primary >= 0 &&
                    n->combat.weapons[n->combat.primary].loaded) {
                    /* wëap speed = px/frame × 100 → px/s. */
                    shot_speed =
                        (float)n->combat.weapons[n->combat.primary]
                            .def.speed /
                        100.0f * (float)NOV_TICK_HZ;
                    guided =
                        n->combat.weapons[n->combat.primary].def.guidance ==
                        1;
                }
                nov_ai_move_attack(&n->mov, &n->body, &n->cls, tx, ty, tvx,
                                   tvy, t_head, shot_speed, guided,
                                   n->has_afterburner, i, dt);
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
            /*
             * Turrets fire while merely in range (they aim themselves);
             * fixed guns still need the nose on target.
             */
            err = nov_npc_heading_err(n, tx, ty);
            if (n->combat.primary >= 0 && dist < n->fire_range) {
                const nov_weap *wd = &n->combat.weapons[n->combat.primary].def;
                int turret = nov_weap_is_turret(wd);
                if (turret || fabsf(err) < 18.0f) {
                    float bearing = heading_to(n->body.x, n->body.y, tx, ty);
                    (void)nov_combat_fire_aimed(
                        &n->combat, &n->cls, &n->shan, n->combat.primary,
                        n->body.x, n->body.y, n->body.heading_deg, n->body.vx,
                        n->body.vy, fire_team, bearing, 1);
                }
            }
            /*
             * PE fighter bays (0040d9a0 → 0041e640): a fighting carrier
             * launches from any type-99 bay off cooldown. Fighter class
             * = the bay's AmmoType shïp id; it inherits position,
             * velocity, heading, government, AiType 5, parent = carrier.
             */
            if (store != NULL) {
                int bi;
                for (bi = 0; bi < NOV_SHIP_MAX_WEAPONS; bi++) {
                    nov_weapon_runtime *wr = &n->combat.weapons[bi];
                    int fidx;
                    if (!wr->loaded || wr->def.guidance != 99 ||
                        wr->ammo == 0 || wr->cooldown > 0.0f ||
                        wr->def.ammo_type < 128) {
                        continue;
                    }
                    fidx = nov_traffic_spawn_special(
                        t, store, wr->def.ammo_type, n->body.x, n->body.y,
                        n->body.heading_deg, n->fof, 0);
                    if (fidx >= 0) {
                        nov_npc *f = &t->npcs[fidx];
                        f->body.vx = n->body.vx;
                        f->body.vy = n->body.vy;
                        f->gov = n->gov;
                        f->ai_type = NOV_AITYPE_ESCORT;
                        f->parent = i;
                        f->ai_state = NOV_AI_ENGAGE;
                        printf("%s launches a %s.\n", n->name, f->name);
                    }
                    wr->cooldown =
                        (float)(wr->def.reload > 0 ? wr->def.reload : 30) /
                        (float)NOV_TICK_HZ;
                    if (wr->ammo > 0) {
                        wr->ammo--;
                    }
                    break; /* one launch per frame */
                }
            }
        } else if (n->ai_state == NOV_AI_FLEE && dist > 1.0f) {
            /* PE RunAwy (state 5): away-bearing, slack 20°. */
            nov_ai_move_flee(&n->mov, &n->body, &n->cls, tx, ty,
                             n->has_afterburner, dt);
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (wingman) {
            /*
             * Form-up on fleet slot behind player (not pure chase → orbit).
             * Thrust only when roughly facing the slot; brake when overshooting.
             */
            /*
             * PE FormFly: station-keep on the PLAYER inside a per-axis
             * band derived from this escort's own turn rate. We used to
             * invent a trailing fleet slot, which is the wrong shape
             * entirely — escorts converge on the player, not on a lattice.
             */
            float fx = player_x;
            float fy = player_y;
            float inner;
            float outer;
            float spd;
            float approach;
            float tr = 0.0f;

            nov_ship_motion_params(&n->cls, NULL, NULL, &tr);
            nov_escort_bands(tr, &inner, &outer);
            dx = fx - n->body.x;
            dy = fy - n->body.y;
            dist = sqrtf(dx * dx + dy * dy);
            spd = sqrtf(n->body.vx * n->body.vx + n->body.vy * n->body.vy);
            /* Closing rate toward slot (positive = approaching). */
            approach = 0.0f;
            if (dist > 1.0f) {
                approach = -(n->body.vx * dx + n->body.vy * dy) / dist;
            }
            err = nov_npc_heading_err(n, fx, fy);
            if (err > 8.0f) {
                n->body.turn = 1;
            } else if (err < -8.0f) {
                n->body.turn = -1;
            }
            if (fabsf(dx) > outer || fabsf(dy) > outer) {
                /* Beyond the outer band: close hard when nosed-in. */
                if (fabsf(err) < 25.0f) {
                    n->body.thrust = 1;
                }
            } else if (fabsf(dx) > inner || fabsf(dy) > inner) {
                /* Near: creep in; reverse if closing too fast. */
                if (approach > 50.0f || spd > 60.0f) {
                    n->body.thrust = -1;
                } else if (fabsf(err) < 20.0f && spd < 45.0f) {
                    n->body.thrust = 1;
                }
            } else {
                /* In slot: align with player; kill residual speed. */
                float herr = player_heading_deg - n->body.heading_deg;
                while (herr > 180.0f) {
                    herr -= 360.0f;
                }
                while (herr <= -180.0f) {
                    herr += 360.0f;
                }
                n->body.turn = 0;
                if (herr > 8.0f) {
                    n->body.turn = 1;
                } else if (herr < -8.0f) {
                    n->body.turn = -1;
                }
                if (spd > 15.0f) {
                    n->body.thrust = -1;
                } else {
                    n->body.thrust = 0;
                    /* Soft hold: bleed velocity so we do not orbit out. */
                    n->body.vx *= 0.90f;
                    n->body.vy *= 0.90f;
                }
            }
        } else if (n->has_dest) {
            /*
             * PE GoStel → FlyStel → KillSpd (00405590/00408150): fly in
             * with a 5° slack, slow to ×0.25 speed inside 500 px, brake
             * at 0.98/frame inside the turn-rate arrival radius, dock
             * once |v| < 0.35 px/frame.
             */
            if (nov_ai_move_goto(&n->mov, &n->body, &n->cls, n->dest_x,
                                 n->dest_y, dt)) {
                /*
                 * PE does not delete a docking ship: it clears the
                 * order, remembers the stellar and waits out a dwell
                 * timer — random(200)+300 frames, or random(75)+100
                 * for fighters (class flags2 & 2) — before flying on.
                 */
                int frames;

                /*
                 * A hypergate or wormhole is not a berth: the ship goes
                 * through and is gone from the system. Governments with
                 * Flags2 0x0040 / 0x0080 route their traffic this way in
                 * preference to a plain hyperspace jump, so this is a
                 * normal departure, not an edge case. Parking on the gate
                 * instead is what left ships loitering on top of them.
                 */
                if (n->dest_is_gate) {
                    t->gate_used = n->dest_spob;
                    n->alive = 0;
                    n->has_dest = 0;
                    n->dest_spob = -1;
                    n->dest_is_gate = 0;
                    continue;
                }
                frames = (n->cls.flags2 & 0x0002u) != 0u
                             ? (rand() % 75 + 100)
                             : (rand() % 200 + 300);
                n->has_dest = 0;
                n->ai_order = NOV_AIO_HIJACK;
                n->body.vx = 0.0f;
                n->body.vy = 0.0f;
                n->dock_dwell = (float)frames / 30.0f;
                n->docked_at = n->dest_spob;
                n->dest_spob = -1;
                printf("%s docked.\n", n->name);
                continue;
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->ai_state == NOV_AI_CRUISE && n->booty != 0u &&
                   !n->has_dest &&
                   nov_traffic_nearest_pickup(t, n->body.x, n->body.y,
                                              NULL) >= 0) {
            /*
             * PE Scoop (state 21): fly to the nearest floating pickup
             * and collect it on contact.
             */
            int pi = nov_traffic_nearest_pickup(t, n->body.x, n->body.y,
                                                NULL);
            float pdx = t->pickups[pi].x - n->body.x;
            float pdy = t->pickups[pi].y - n->body.y;
            if (pdx * pdx + pdy * pdy < 40.0f * 40.0f) {
                int got = nov_traffic_take_pickup(t, pi);
                if (got > 0) {
                    printf("%s scooped %d tons of cargo.\n", n->name, got);
                }
            } else {
                nov_ai_move_scoop(&n->mov, &n->body, &n->cls,
                                  t->pickups[pi].x, t->pickups[pi].y, dt);
                n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
            }
        } else if (n->assist_target) {
            /*
             * PE Refuel (9) / Repair (0xF) run their approach as
             * Chase (state 9): straight pursuit until 200 px, then a
             * velocity-matched intercept so the helper arrives with
             * the player rather than overshooting.
             */
            nov_ai_move_chase(&n->mov, &n->body, &n->cls, player_x, player_y,
                              dt);
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else if (n->parent >= 0 && n->parent < NOV_MAX_NPCS &&
                   t->npcs[n->parent].alive) {
            /*
             * PE FormFly (state 12) / ChaseSwarm (18): an idle fighter
             * keeps station on its carrier. Far out it flies in with
             * the goto steering; once within swarm range it holds
             * formation with the ChaseSwarm slack (turn + 20°).
             * Losing the carrier reverts it to a plain ship, as PE's
             * give-up rule does.
             */
            float pdx = t->npcs[n->parent].body.x - n->body.x;
            float pdy = t->npcs[n->parent].body.y - n->body.y;
            if (pdx * pdx + pdy * pdy <=
                NOV_AIM_CHASE_DIRECT * NOV_AIM_CHASE_DIRECT) {
                nov_ai_move_chase_swarm(&n->mov, &n->body, &n->cls,
                                        t->npcs[n->parent].body.x,
                                        t->npcs[n->parent].body.y, dt);
            } else {
                (void)nov_ai_move_goto(&n->mov, &n->body, &n->cls,
                                       t->npcs[n->parent].body.x,
                                       t->npcs[n->parent].body.y, dt);
            }
            n->body.thrust = n->mov.thrust_mult > 0.0f ? 1 : 0;
        } else {
            if (n->parent >= 0) {
                n->parent = -1; /* carrier gone → fight on alone */
            }
            /* No destination yet: hold station instead of milling about. */
            float spd = sqrtf(n->body.vx * n->body.vx +
                              n->body.vy * n->body.vy);
            if (spd > 20.0f) {
                n->body.thrust = -1;
            }
        }

        /*
         * PE steering scales thrust and the speed target per movement
         * state (VeerOff ×1.5, AfterBurn ×2.75 / cap ×1.8, FlyStel
         * approach ×0.25) on top of the A1 per-ship factor.
         */
        /*
         * Ionization: the charge bleeds off at the hull's Deionize rate,
         * and while it lasts the ship is "nearly immobilized" — the
         * factor scales both its speed target and its thrust.
         */
        n->ion = nov_ion_decay(n->ion, (int)n->cls.deionize, dt);
        {
            float mob = nov_ion_mobility(n->ion, (int)n->cls.ionize_max);

            nov_body_step_boost2(
                &n->body, &n->cls, dt,
                (n->speed_mult > 0.0f ? n->speed_mult : 1.0f) *
                    (n->mov.speed_mult > 0.0f ? n->mov.speed_mult : 1.0f) *
                    mob,
                (n->mov.thrust_mult > 1.0f ? n->mov.thrust_mult : 1.0f) *
                    mob);
        }
        n->mov.thrust_mult = 0.0f;
        n->mov.speed_mult = 1.0f;
        nov_body_wrap(&n->body, world_w, world_h);
        /*
         * Guided shots track whatever this ship is shooting at, and the
         * player's own jamming (oütf ModTypes 33-36) gets its roll
         * against each new seeker heading their way.
         */
        if (n->fof == NOV_FOF_HOSTILE && t->player_jam_set) {
            (void)nov_combat_apply_jamming(&n->combat, t->player_jam,
                                           t->jam_roll);
        }
        nov_combat_seek(&n->combat, dt, player_x, player_y,
                        n->fof == NOV_FOF_HOSTILE);
        nov_combat_step(&n->combat, dt);
    }

    /* PE ages the pickup table's lifetime field each frame. */
    for (i = 0; i < NOV_MAX_PICKUPS; i++) {
        if (!t->pickups[i].alive) {
            continue;
        }
        t->pickups[i].life -= dt;
        if (t->pickups[i].life <= 0.0f) {
            t->pickups[i].alive = 0;
        }
    }

    for (i = 0; i < NOV_MAX_FX; i++) {
        nov_fx *f = &t->fx[i];
        if (!f->alive) {
            continue;
        }
        f->age += dt;
        if (f->age >= f->duration) {
            f->alive = 0;
            nov_sprite_free(&f->sprite);
            f->has_sprite = 0;
        }
    }
}

static int spawn_boom_id(nov_traffic *t,
                         const nov_store *store,
                         float x,
                         float y,
                         nov_i16 boom_id)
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

    f->alive = 1;
    f->x = x;
    f->y = y;
    f->age = 0.0f;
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
 * encode it the same way (Bible): 0-63 is bööm 128+type, and 1000-1063 is
 * the same explosion "plus a random number of type-0 explosions around
 * it". -1 means none, but every caller in the PE that reaches here with a
 * negative value still shows the default bööm 128.
 */
int nov_traffic_spawn_explosion(nov_traffic *t,
                                const nov_store *store,
                                float x,
                                float y,
                                int explode_type)
{
    nov_i16 boom_id;

    if (t == NULL) {
        return NOV_ERR_ARG;
    }
    boom_id = (nov_i16)explode_type;
    if (explode_type < 0) {
        boom_id = 128;
    } else if (explode_type < 64) {
        boom_id = (nov_i16)(128 + explode_type);
    }
    return spawn_boom_id(t, store, x, y, boom_id);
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
 * Resolve NOV_TEAM_PLAYER shots from one combat pool vs traffic NPCs.
 * Bible damage order: energy→shields then mass→armor (GHIDRA-BIBLE).
 * Wingman fire uses player team (docs/re/escorts.md; fleet AI FUN_00468920 /
 * HandleShip 00417600) so this path must cover escort combat pools too —
 * not only the pilot's shots (campaign-playable #4).
 */
static int apply_player_team_pool(nov_traffic *t,
                                  nov_combat *combat,
                                  const nov_store *store)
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
            nov_damage_apply(&n->shields, &n->armor, n->max_shields,
                              s->energy_damage, s->mass_damage,
                              s->shield_pierce, 0);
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
                                              s->explode_type);

            /*
             * Bible BlastRadius: "the radius of the weapon's blast
             * effect". Everything else inside it takes the same damage —
             * the ship that was hit directly has already had its share.
             */
            if (s->blast_radius > 0) {
                int bi;

                for (bi = 0; bi < NOV_MAX_NPCS; bi++) {
                    nov_npc *bn = &t->npcs[bi];
                    float bdx;
                    float bdy;
                    float br = (float)s->blast_radius;

                    if (!bn->alive || bn == n || bn->role == 1) {
                        continue;
                    }
                    bdx = bn->body.x - s->x;
                    bdy = bn->body.y - s->y;
                    if (fabsf(bdx) > br || fabsf(bdy) > br) {
                        continue;
                    }
                    bn->ion = nov_ion_add(bn->ion, s->ionization,
                                          (int)bn->cls.ionize_max);
                    nov_damage_apply(&bn->shields, &bn->armor,
                                     bn->max_shields, s->energy_damage,
                                     s->mass_damage, s->shield_pierce, 0);
                    /* Blast victims hold the same grudge as direct hits. */
                    bn->took_damage = 1;
                }
            }

            s->alive = 0;
            hits++;

            if (n->armor <= 0.0f) {
                if (n->is_hector) {
                    /* PE: person 0x3ff earns no kill credit or crime. */
                    printf("Captain Hector has been driven off... "
                           "for now.\n");
                } else {
                    /* PE ApplyShotDamage: a kill by the player is a crime. */
                    nov_traffic_push_crime(t, n->gov, NOV_CRIME_KILL);
                    printf("Destroyed %s  (kills=%d)\n", n->name,
                           t->kill_count + 1);
                }
                (void)spawn_boom_id(t, store, n->body.x, n->body.y, 133);
                /*
                 * A destroyed ship carrying booty spills part of its
                 * hold as a floating pickup for the Scoop state.
                 */
                if (n->booty != 0u) {
                    int tons = (int)(n->cls.cargo > 0 ? n->cls.cargo : 0) / 4;
                    if (tons > 0) {
                        (void)nov_traffic_spawn_pickup(t, n->body.x,
                                                       n->body.y, tons,
                                                       60.0f);
                    }
                }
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
                    t->rating_points +=
                        n->cls.strength > 0 ? n->cls.strength : 1;
                }
            }
            break;
        }
    }
    return hits;
}

int nov_traffic_apply_hits(nov_traffic *t,
                           nov_combat *player_combat,
                           const nov_store *store)
{
    int hits = 0;
    int ei;

    if (t == NULL || player_combat == NULL) {
        return 0;
    }

    hits += apply_player_team_pool(t, player_combat, store);

    /* Wingman combat pools fire NOV_TEAM_PLAYER — must resolve here. */
    for (ei = 0; ei < NOV_MAX_NPCS; ei++) {
        nov_npc *esc = &t->npcs[ei];
        if (!esc->alive || esc->role != 1) {
            continue;
        }
        hits += apply_player_team_pool(t, &esc->combat, store);
    }
    return hits;
}

/*
 * Apply one combatant's live enemy shots to the player. Split out of
 * nov_traffic_apply_hits_player so anything that owns a shot pool can use
 * it — NPC ships and, since stellars can mount a weapon of their own
 * (Bible spöb Weapon), stellars too. Returns 1 if the player died.
 */
int nov_traffic_apply_combat_hits_player(nov_traffic *t,
                                         nov_combat *c,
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
            dx = s->x - player_x;
            dy = s->y - player_y;
            /* PE HandleShot ABS AABB hit (same as NPC path). */
            if (fabsf(dx) > player->radius || fabsf(dy) > player->radius) {
                continue;
            }

            {
                /* PE 004192d0: Hector's shots scale ×2/3/5 by nag tier. */
                int hm = killer_hector_mult > 1 ? killer_hector_mult : 1;
                player->ion = nov_ion_add(player->ion, s->ionization,
                                          player->ionize_max);
                nov_damage_apply(&player->shields, &player->armor,
                                  player->max_shields,
                                  (nov_i16)(s->energy_damage * hm),
                                  (nov_i16)(s->mass_damage * hm),
                                  s->shield_pierce,
                                  /* PE param_9: boarders shoot to
                                   * disable, never to kill. */
                                  killer_disables_only);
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
                                              s->explode_type);
            s->alive = 0;

            if (player->armor <= 0.0f) {
                if (killer_is_hector && store != NULL) {
                    /* PE 004192d0: kill taunt STR# 30000 idx 8+rand(6). */
                    char taunt[200];
                    if (nov_strl_get_one(store, 30000, 8 + rand() % 6, taunt,
                                         sizeof(taunt)) == NOV_OK) {
                        printf("%s\n", taunt);
                    }
                }
                printf("*** You were destroyed by %s ***\n",
                       killer_name != NULL ? killer_name : "an unknown attacker");
                (void)spawn_boom_id(t, store, player_x, player_y, 133);
                player->alive = 0;
                player->deaths++;
                killed = 1;
                return killed;
            }
    }
    return killed;
}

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
                t, &n->combat, n->name, n->is_hector, n->hector_mult,
                n->booty != 0u && !n->is_hector, player, player_x,
                player_y, player_vx, player_vy, player_mass_tons,
                player_max_speed, store)) {
            return 1;
        }
    }
    return killed;
}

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
    thr = nov_ship_disable_armor_frac(&n->cls);
    frac = n->max_armor > 0.0f ? (n->armor / n->max_armor) : 1.0f;
    return frac < thr ? 1 : 0;
}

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
        bin.capturable = 1;
        bin.player_crew = player_crew;
        bin.player_strength = player_strength;
        bin.roll = seed;
        nov_board_roll(&bin, &loot);
        capture_pct = loot.capture_pct;

        /* Boarding is a crime against the victim's government. */
        nov_traffic_push_crime(t, n->gov, NOV_CRIME_BOARD);

        r = seed % 100u;
        if ((int)r < capture_pct) {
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
