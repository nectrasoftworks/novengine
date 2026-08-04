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
 *
 * PE: FUN_00421830 + FUN_00436910 — match.
 */

#define NOV_ROID_MAX 16
#define NOV_ROID_FIRST_ID 128

/*
 * röid record — 0x28 bytes, offsets and clamps from the PE loader's röid
 * block inside FUN_004bd3c0 (which releases the handle with size 0x28).
 *
 * PE: FUN_004bd3c0 [resource loader] — subset, its röid block.
 */
typedef struct nov_roid {
    nov_i16 id;
    char    name[64];
    nov_i16 strength;   /* +0x00: armour equivalent; PE forces >= 1 */
    nov_i16 spin_rate;  /* +0x02: 100 = 30 frames/sec */
    nov_i16 yield_type; /* +0x04: 0-6 commodity, 1000-1127 jünk, else -1 */
    nov_i16 yield_qty;  /* +0x06: average boxes ejected, +/- 50%; 0 = none */
    nov_i16 part_count; /* +0x08: particles thrown off on destruction */
    nov_u32 part_color; /* +0x0a: 00RRGGBB */
    /*
     * +0x0e / +0x10 FragType1&2, stored here as 0-based type indices (the
     * resource authors them as röid ids 128-143), -1 for none. Bible: with
     * both set the engine picks between them per sub-asteroid.
     */
    nov_i16 frag_type[2];
    nov_i16 frag_count;   /* +0x12: average sub-asteroids, +/- 50% */
    nov_i16 explode_type; /* +0x14: 0-63, or +1000 for a spread; -1 none */
    nov_i16 mass;         /* +0x16: used when weapons hit asteroids */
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

/*
 * Load the röid table and adopt a system's Asteroids / AstTypes.
 *
 * PE: none — the PE loads röid once at startup and reads the sÿst fields
 * directly when it spawns.
 */
void nov_asteroid_field_enter(nov_asteroid_field *f,
                              const nov_store *store,
                              const nov_syst *syst);

/* GameRandom(n) -> [0, n). PE: FUN_004683b0 — match, supplied by caller. */
typedef int (*nov_roid_rnd)(int n);

/*
 * Spawn one asteroid if the field is below the system's count. PE seeds
 * inside a screen-sized box centred on the player (width + 128), with a
 * velocity of (rand(400) - 200) * 0.01 per axis, a random start frame, and
 * a spin of (rand(41) + 80) * SpinRate * 0.01 negated half the time. The
 * type is drawn by rejection-sampling rand(16) against AstTypes.
 *
 * PE: FUN_00421830 [AsteroidSpawn] — match.
 */
void nov_asteroid_spawn(nov_asteroid_field *f,
                        float player_x,
                        float player_y,
                        int view_w,
                        int view_h,
                        nov_roid_rnd rnd,
                        int edge);

/*
 * Integrate positions and spin; drop anything that has been destroyed.
 *
 * PE: FUN_00436910 [AsteroidUpdate] — close, seconds instead of frames.
 */
void nov_asteroid_step(nov_asteroid_field *f, float dt);

/*
 * What a destroyed asteroid leaves behind — PE AsteroidDestroy 00462550,
 * which runs these four steps in this order.
 *
 * PE: FUN_00462550 [AsteroidDestroy] — match.
 */
typedef struct nov_roid_debris {
    /* 1. Resource boxes: round(YieldQty * (rand(101) + 50) / 100). */
    int   yield_type; /* commodity 0-6 or jünk 1000-1127; -1 for none */
    int   yield_qty;
    int   box_size;   /* PE (typeIndex >> 2) + 1, i.e. spïn 500 + this */
    /* 2. Particle burst, skipped when count is 0. */
    int     part_count;
    nov_u32 part_color;
    /* 3. Explosion, -1 for none. */
    int   explode_type;
    /* 4. Sub-asteroids, already spawned into the field by nov_asteroid_hit. */
    int   frag_count;
    float x;
    float y;
} nov_roid_debris;

/*
 * Hit an asteroid for `damage`. Returns the slot destroyed, or -1 if it
 * survived. On destruction *out (when given) describes the debris and the
 * sub-asteroids have already been placed in free slots of the same field.
 *
 * PE: FUN_00462550 [AsteroidDestroy] — match.
 */
int nov_asteroid_hit(nov_asteroid_field *f,
                     int slot,
                     int damage,
                     nov_roid_debris *out,
                     nov_roid_rnd rnd);

/* Nearest live asteroid within `radius` of a point, or -1. PE: none. */
int nov_asteroid_find(const nov_asteroid_field *f,
                      float x,
                      float y,
                      float radius);

#ifdef __cplusplus
}
#endif

#endif /* NOV_ASTEROID_H */
