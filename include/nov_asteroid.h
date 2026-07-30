#ifndef NOV_ASTEROID_H
#define NOV_ASTEROID_H

#include "nov_rle.h"
#include "nov_store.h"
#include "nov_syst.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Asteroids — clean-room port of PE FUN_00421830 (spawn) and FUN_00436910
 * (update), table DAT_005912d8.
 *
 * The field is 16 fixed slots of stride 0x24:
 *   +0x04 x, +0x08 y, +0x0c vx, +0x10 vy (floats)
 *   +0x14 frame, +0x18 spin rate (floats)
 *   +0x1c strength (i16), +0x1e type index (i16), +0x20 active (u8)
 *
 * How many are alive at once comes from the system's Asteroids field
 * (sÿst +0x94, "0 to 16"), and which types may appear from AstTypes
 * (sÿst +0x1f4), a bitmask over röid 128..143.
 */

#define NOV_ROID_MAX 16
#define NOV_ROID_FIRST_ID 128

/* röid record (Bible: "röid resources 128-143"). Verified against CE. */
typedef struct nov_roid {
    nov_i16 id;
    char    name[64];
    nov_i16 strength;   /* +0: armour equivalent */
    nov_i16 spin_rate;  /* +2: 100 = 30 frames/sec */
    nov_i16 yield_type; /* +4: 0-5 commodity, 1000-1127 jünk */
    nov_i16 yield_qty;  /* +6: average boxes ejected, +/- 50%; 0 = none */
} nov_roid;

typedef struct nov_asteroid {
    int   active;
    float x;
    float y;
    float vx;
    float vy;
    float frame;
    float spin;
    int   strength;
    int   type; /* 0..15, index into the röid table */
} nov_asteroid;

typedef struct nov_asteroid_field {
    nov_asteroid rock[NOV_ROID_MAX];
    nov_roid     types[NOV_ROID_MAX];
    int          have_type[NOV_ROID_MAX];
    /* Art: spïn 800 + type index (PE 004ade5a loads exactly that range). */
    nov_sprite   sprite[NOV_ROID_MAX];
    int          have_sprite[NOV_ROID_MAX];
    int          want;      /* sÿst Asteroids */
    nov_u16      ast_types; /* sÿst AstTypes bitmask */
} nov_asteroid_field;

int nov_roid_parse(nov_roid *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

#define NOV_ROID_SPIN_BASE 800

void nov_asteroid_field_init(nov_asteroid_field *f);
void nov_asteroid_field_free(nov_asteroid_field *f);

/* Load the röid table and adopt a system's Asteroids / AstTypes. */
void nov_asteroid_field_enter(nov_asteroid_field *f,
                              const nov_store *store,
                              const nov_syst *syst);

/* GameRandom(n) -> [0, n). */
typedef int (*nov_roid_rnd)(int n);

/*
 * Spawn one asteroid if the field is below the system's count. PE seeds
 * inside a screen-sized box centred on the player (width + 128), with a
 * velocity of (rand(400) - 200) * 0.01 per axis, a random start frame, and
 * a spin of (rand(41) + 80) * SpinRate * 0.01 negated half the time. The
 * type is drawn by rejection-sampling rand(16) against AstTypes.
 */
void nov_asteroid_spawn(nov_asteroid_field *f,
                        float player_x,
                        float player_y,
                        int view_w,
                        int view_h,
                        nov_roid_rnd rnd);

/* Integrate positions and spin; drop anything that has been destroyed. */
void nov_asteroid_step(nov_asteroid_field *f, float dt);

/*
 * Hit an asteroid for `damage`. Returns the slot destroyed, or -1. On
 * destruction *out_yield_type / *out_yield_qty describe the boxes to eject
 * (PE: YieldQty +/- 50%).
 */
int nov_asteroid_hit(nov_asteroid_field *f,
                     int slot,
                     int damage,
                     int *out_yield_type,
                     int *out_yield_qty,
                     nov_roid_rnd rnd);

/* Nearest live asteroid within `radius` of a point, or -1. */
int nov_asteroid_find(const nov_asteroid_field *f,
                      float x,
                      float y,
                      float radius);

#ifdef __cplusplus
}
#endif

#endif /* NOV_ASTEROID_H */
