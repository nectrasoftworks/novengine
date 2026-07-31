#ifndef NOV_WORLD_H
#define NOV_WORLD_H

#include "nov_dominate.h"
#include "nov_rle.h"
#include "nov_spob.h"
#include "nov_store.h"
#include "nov_syst.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NOV_WORLD_MAX_STELLARS = 16
};

/*
 * Land half-extent (AABB). Default 0x4B; with art R = width * 1.75.
 * See docs/re/GHIDRA-BIBLE.md §6.4.
 */
/*
 * PE landing radius = stellar sprite width x 1.75 (_DAT_005756a0),
 * rounded (TryLandOrDock 00457580). The width comes from
 * StellarSpriteWidth 00462410 -> SpriteWidth 00462390:
 *   sprite present with a valid frame -> bounds right - left
 *   sprite present, frame out of range -> 32
 *   stellar has no sprite at all      -> 150 (and PE warns)
 * so the fallback radii are 32 x 1.75 = 56 and 150 x 1.75 = 263.
 */
#define NOV_LAND_RADIUS_SCALE 1.75f
#define NOV_LAND_WIDTH_NO_FRAME 32.0f
#define NOV_LAND_WIDTH_NO_SPRITE 150.0f
#define NOV_LAND_RADIUS_DEFAULT 75.0f

/* Per-frame |vx|,|vy| cap 0.75 → continuous @ 30 Hz. */
#define NOV_LAND_VMAX_CS (0.75f * 30.0f)

/* PE approach messaging half-extent (0xFA). */
#define NOV_LAND_NEAR_R 250.0f

/*
 * Frames of continuous in-box+slow required before commit (PE timer vs 0x2ee
 * is longer; we use 15 frames @ 30 Hz = 0.5 s as playable dwell matching
 * “must hold approach” without 25 s waits). Scaled in continuous seconds:
 */
#define NOV_LAND_DWELL_S (15.0f / 30.0f)

/* Bible: spob Type N → spin resources 1000–1255. */
#define NOV_STELLAR_SPIN_BASE 1000

typedef struct nov_stellar {
    nov_spob   spob;
    float      wx; /* world pixels */
    float      wy;
    float      radius; /* land AABB half-extent (|dx|,|dy| < radius) */
    int        valid;

    /* Visual from spin 1000+Type → rleD */
    nov_sprite sprite;
    int        has_sprite;
    int        disp_w; /* preferred display size from spin xSize */
    int        disp_h;
    int        frame;
    float      anim_t;
    float      anim_delay; /* seconds per frame from spob AnimDelay (30ths) */
    /*
     * Destructible state (PE stellar tick 00437e20, runtime spöb +0x3c
     * armour and +0x47c regen countdown). armour starts at the spöb's
     * Strength; a stellar with Strength <= 0 is invincible.
     */
    nov_i32    armour;
    int        destroyed;
    float      regen_left; /* seconds; only meaningful while destroyed */
    /* Domination: who holds it and what is left of its defence fleet. */
    nov_dom_state dom;
} nov_stellar;



typedef struct nov_world {
    nov_syst    syst;
    nov_stellar stellars[NOV_WORLD_MAX_STELLARS];
    int         stellar_count;
    float       width;
    float       height;
    float       origin_x; /* world coords of system (0,0) */
    float       origin_y;
} nov_world;

/*
 * Damage a stellar. Returns 1 on the frame it is destroyed, which is when
 * the caller should run its OnDestroy string, show its ExplodType and
 * apply the legal penalty. PE 00437e20 charges the destroy crime TEN times
 * against the stellar's government.
 */
#define NOV_STELLAR_DESTROY_CRIMES 10

int nov_world_damage_stellar(nov_world *w, int index, nov_i32 damage);

/*
 * Advance destroyed stellars toward regeneration. Returns the index of one
 * that regenerated this step (so the caller can run OnRegen), else -1.
 * Bible DeadTime: 0 regenerates at the end of every day, -1 never.
 */
int nov_world_regen_step(nov_world *w, float dt);

void nov_world_init(nov_world *w);
void nov_world_clear(nov_world *w);

/*
 * Load system by resource ID (e.g. 130 = Sol). Places stellars in a large
 * world with system (0,0) at the center. Loads planet/station sprites.
 */
int nov_world_load_system(nov_world *w, const nov_store *store, nov_i16 syst_id);

/* Advance multi-frame stellar animations (wormholes, etc.). */
void nov_world_step(nov_world *w, float dt);

/* Nearest stellar to (x,y); returns NULL if none. Sets *out_dist if non-NULL. */
const nov_stellar *nov_world_nearest(const nov_world *w,
                                     float x,
                                     float y,
                                     float *out_dist);

/*
 * Port land target (inhabited CanLand only):
 *   AABB |dx|<R && |dy|<R, |vx| and |vy| each <= vmax
 * Pass vmax_cs <= 0 to use NOV_LAND_VMAX_CS.
 * If dwell_s > 0, caller must have held conditions for that long (use
 * nov_world_land_approach to track).
 */
const nov_stellar *nov_world_land_target(const nov_world *w,
                                         float x,
                                         float y,
                                         float vx,
                                         float vy,
                                         float vmax_cs);

/* In near-box (R=250) of a port-landable, slow enough — for approach UI. */
const nov_stellar *nov_world_approach_target(const nov_world *w,
                                             float x,
                                             float y,
                                             float vx,
                                             float vy,
                                             float vmax_cs);

/* Hypergate or wormhole in land AABB + speed gate (transit, not port). */
const nov_stellar *nov_world_transit_target(const nov_world *w,
                                            float x,
                                            float y,
                                            float vx,
                                            float vy,
                                            float vmax_cs);

/*
 * Update approach dwell for port landing. Returns current land target if
 * dwell satisfied, else NULL. Resets dwell when leaving box or too fast.
 */
const nov_stellar *nov_world_land_update(nov_world *w,
                                         float x,
                                         float y,
                                         float vx,
                                         float vy,
                                         float dt,
                                         float *io_dwell_s);

#ifdef __cplusplus
}
#endif

#endif /* NOV_WORLD_H */
