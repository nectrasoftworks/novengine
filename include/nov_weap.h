#ifndef NOV_WEAP_H
#define NOV_WEAP_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Guidance values (EVNEW / Bible). */
enum {
    NOV_WEAP_GUIDE_UNGUIDED = -1, /* also 0 in some data */
    NOV_WEAP_GUIDE_BEAM = 1,
    NOV_WEAP_GUIDE_HOMING = 2,
    NOV_WEAP_GUIDE_TURRET_BEAM = 3,
    NOV_WEAP_GUIDE_TURRET_PROJ = 4
    /* … more exist; unguided path is what we implement first */
};

typedef struct nov_weap {
    nov_i16 id;
    char    name[256];
    nov_i16 reload;      /* frames between shots */
    nov_i16 lifetime;    /* frames shot lives */
    nov_i16 mass_damage;
    nov_i16 energy_damage;
    nov_i16 guidance;
    nov_i16 speed;       /* px/frame * 100 */
    nov_i16 ammo_type;   /* -1 = unlimited */
    nov_i16 graphics;    /* 0–255 weapon graphic set */
    nov_i16 inaccuracy;  /* degrees-ish error */
    nov_i16 sound;
    nov_i16 impact;
    nov_i16 explode_type; /* -1 none; 0–63 boom index; 1000–1063 = type + random 0 */
    nov_i16 prox_radius;
    nov_i16 blast_radius;
    nov_u16 flags; /* Bible wëap Flags @+28 */
} nov_weap;

/* Bible wëap Flags 0x0020: weapon passes through shields (PE ApplyShotDamage
 * 004192d0 param_11 — mass damage straight to armor, energy skipped). */
#define NOV_WEAP_FLAG_PASS_SHIELDS 0x0020u

int nov_weap_parse(nov_weap *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Continuous units @ NOV_TICK_HZ (include nov_ship.h for that constant). */
float nov_weap_speed_cs(const nov_weap *w);
float nov_weap_lifetime_s(const nov_weap *w);
float nov_weap_reload_s(const nov_weap *w);

/*
 * Bible: Graphic 0–255 → spin resources 3000–3255.
 * Spin holds rleD id at +0 (see stock CE weapon spins).
 */
#define NOV_WEAP_SPIN_BASE 3000

int nov_weap_is_projectile(const nov_weap *w);

#ifdef __cplusplus
}
#endif

#endif /* NOV_WEAP_H */
