#ifndef NOV_WORLD_H
#define NOV_WORLD_H

#include "nov_combat.h"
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
/* No-sprite landing radius: a flat 75 (PE), not a width-scaled figure. */
#define NOV_LAND_WIDTH_NO_SPRITE 75.0f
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
    /*
     * spin 1000+DeadType, loaded only when DeadType differs from Type.
     * PE 0042cd10 swaps to it for the whole time the stellar is
     * destroyed.
     */
    nov_sprite dead_sprite;
    int        has_dead_sprite;
    int        dead_w;
    int        dead_h;
    int        frame;      /* displayed frame (PE spob +0x476) */
    int        next_frame; /* advancing source frame (PE spob +0x478) */
    float      anim_t;
    float      anim_delay; /* seconds per frame from spob AnimDelay (30ths) */
    /*
     * Destructible state (PE stellar tick 00437e20, runtime spöb +0x3c
     * armour and +0x47c regen countdown). armour starts at the spöb's
     * Strength; a stellar with Strength <= 0 is invincible.
     */
    nov_i32    armour;
    int        destroyed;
    /*
     * Days of DeadTime left while destroyed (PE spöb runtime +0x47c,
     * armed from +0x47a when the stellar dies — StellarTick 004381b5).
     * The DAY tick counts it down; -1 idle. A negative DeadTime pins it
     * at 1 forever; 0 regenerates at the next day boundary.
     */
    nov_i16    regen_days;
    /* Domination: who holds it and what is left of its defence fleet. */
    nov_dom_state dom;
    /*
     * Seconds a hypergate or wormhole stays lit after something goes
     * through (PE keeps the active gate in DAT_00597a10 with a countdown
     * in DAT_00597a0e). Only a live gate animates — see
     * nov_stellar_animates.
     */
    float      gate_active;
#define NOV_GATE_LIT_S 3.0f
    /*
     * The stellar's own weapon (Bible spöb Weapon), in slot 0. PE
     * 0042d890 fires it at the nearest valid target in range once its
     * reload has elapsed; a dominated stellar never fires.
     */
    nov_combat combat;
    int        has_weapon;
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
 *
 * PE: FUN_00437e20 [StellarTick] — subset, the damage half.
 */
#define NOV_STELLAR_DESTROY_CRIMES 10

int nov_world_damage_stellar(nov_world *w, int index, nov_i32 damage);

/*
 * The sprite to draw for a stellar right now — PE stellar display updater
 * 0042cd10, which asks "is it destroyed?" and then picks Type or DeadType.
 * Returns NULL when there is no art. *out_w / *out_h receive the display
 * size that goes with it.
 *
 * PE: FUN_0042cd10 — subset, the Type / DeadType choice.
 */
const nov_sprite *nov_stellar_current_sprite(const nov_stellar *st,
                                             int *out_w,
                                             int *out_h);

/*
 * Whether the stellar animates in its current state. Bible Flags2 0x0080:
 * "the stellar's graphic is animated after it's been destroyed and static
 * when it is not destroyed. The normal behavior is the opposite of this."
 * The PE reads the flag and the destroyed state and XORs them.
 *
 * PE: FUN_0042cd10 — subset, the animate-or-not test.
 */
int nov_stellar_animates(const nov_stellar *st);

/*
 * Advance a stellar's animation by `dt` seconds, honouring AnimDelay,
 * Frame0Bias (Flags2 aside, frame 0 is held Frame0Bias times longer) and
 * the two frame-order flags: 0x0001 returns to frame 0 between frames,
 * 0x0002 picks the next frame at random, never twice in a row. `rnd`
 * takes an exclusive upper bound.
 *
 * PE: FUN_0042cd10 — close, frame timing done per stellar rather than
 * through the PE's sprite library.
 */
void nov_stellar_anim_step(nov_stellar *st, float dt, int (*rnd)(int));

/*
 * Whether this stellar's weapon is willing to fire at all right now: it
 * has one, is not destroyed, is not dominated (PE 004629e0 refuses for a
 * stellar the player holds), and — with Flags2 0x0200 — has been
 * provoked by a demand for tribute.
 *
 * PE: FUN_004629e0 — subset, the willing-to-shoot predicate.
 */
int nov_stellar_can_fire(const nov_stellar *st);

/*
 * Run every armed stellar's weapon for one step against a target at
 * (tx,ty) — PE 0042d890. Each stellar counts down its own reload, then
 * fires when the target is hostile and inside the shot's reach. Returns
 * how many fired this step.
 *
 * PE: FUN_0042d890 — close, the PE picks its own target.
 */
int nov_world_stellar_fire(nov_world *w,
                           float dt,
                           float tx,
                           float ty,
                           int target_hostile);

/*
 * Stellar gravity — PE StellarGravityStep FUN_0043adb0, which walks the
 * system's stellars and, for every one with a non-zero Gravity, pulls
 * every non-exempt ship toward it.
 *
 * The acceleration is inverse-square in hundredths of a pixel:
 *
 *   dx = (ship.x - stellar.x) / 100,  dy likewise
 *   d2 = max(dx*dx + dy*dy, MIN_D2)
 *   a  = Gravity * dt / d2            toward the stellar
 *
 * (The PE takes |dx| and |dy| before squaring — a no-op, since squaring
 * discards the sign either way.) Bible: "positive for stellars that pull,
 * negative for stellars that push. Beware! This feature is mostly here
 * for laughs. It severely confuses the AI."
 *
 * Adds the pull for one step to (*vx, *vy). Returns 1 if any stellar
 * actually pulled, which is the PE's DAT_0073548c "gravity is live this
 * frame" flag. `exempt` skips the ship entirely — see nov_world_grav_exempt.
 *
 * PE: FUN_0043adb0 — match.
 */
int nov_world_gravity_step(const nov_world *w,
                           float x,
                           float y,
                           float *vx,
                           float *vy,
                           float dt,
                           int exempt);

/*
 * PE 0046e120: a ship is exempt from gravity when it is inertialess or
 * carries Bible ModType 41 "gravity resistance".
 *
 * PE: FUN_0046e120 — match.
 */
/*
 * FUN_0046e120 has FOUR arms and they are ordered:
 *
 *   1. shipclass +0x9ec & 0x20   -> exempt, whatever else is true
 *   2. IsInertialess(ship)       -> exempt
 *   3. ship +0x86 != 0           -> NOT exempt; an NPC stops here
 *   4. any owned ModType 41      -> exempt (player only, cached)
 *
 * `hull_exempt` is arm 1 — shïp disk +0x726 bit 0x20, which our parser
 * keeps as shop_flags. `has_grav_resist` is arm 4 and callers must pass
 * 0 for an NPC, since arm 3 makes the outfit scan player-only.
 */
#define NOV_SHIP_SHOP_GRAV_EXEMPT 0x0020u

int nov_world_grav_exempt(int hull_exempt,
                          int inertialess,
                          int has_grav_resist);

/*
 * One calendar day for the stellars, the PE's own arm of DayTick
 * (00466cb0): every living destructible stellar heals to full armour;
 * a destroyed one counts its DeadTime down in DAYS and regenerates when
 * it runs out — armour restored, OnRegen applied to `bits`, its index
 * written to `regen_idx` (up to `max_out`) for the caller to announce.
 * DeadTime -1 stellars have the counter pinned at one and never come
 * back on their own. Returns how many regenerated.
 *
 * PE: FUN_00466cb0 [DayTick] — match, its per-spöb loop's armour arm.
 */
struct nov_bits;
struct nov_pilot;
int nov_world_day_tick(nov_world *w,
                       struct nov_bits *bits,
                       int *regen_idx,
                       int max_out);

void nov_world_init(nov_world *w);
void nov_world_clear(nov_world *w);

/*
 * Load system by resource ID (e.g. 130 = Sol). Places stellars in a large
 * world with system (0,0) at the center. Loads planet/station sprites.
 *
 * PE: none — the PE has every sÿst and spöb resident and only moves an
 * index.
 */
/*
 * `pilot` (nullable) restores each stellar's surviving defense count
 * from the persistent record — the PE's resident spöb table keeps its
 * +0x466 across systems; a rebuilt world must not resurrect a thinned
 * fleet.
 */
int nov_world_load_system(nov_world *w,
                          const nov_store *store,
                          nov_i16 syst_id,
                          const struct nov_pilot *pilot);

/* Advance multi-frame stellar animations (wormholes, etc.). */
void nov_world_step(nov_world *w, float dt);

/* Nearest stellar to (x,y); returns NULL if none. Sets *out_dist if non-NULL. */
const nov_stellar *nov_world_nearest(const nov_world *w,
                                     float x,
                                     float y,
                                     float *out_dist);

/*
 * Stellar selection — the PE's nav mode 2 (ship +0x6a = 2, +0x6c = the
 * spöb). See docs/re/keys.md.
 *
 * nov_world_select_best is FUN_00462db0, what the PE's F5 runs: the
 * nearest stellar you can land or dock at (spöb Flags 0x0001), with
 * hypergates and wormholes eligible only inside
 * NOV_STELLAR_GATE_SELECT_R. Returns an index into `stellars`, or -1.
 *
 * PE: FUN_00462db0 — match.
 */
#define NOV_STELLAR_GATE_SELECT_R 500.0f

int nov_world_select_best(const nov_world *w, float x, float y);

/*
 * The stellar in slot `n` of the system's own list, which is what the
 * PE's number keys pick, or -1 when that slot is empty.
 *
 * PE: none — the PE's number keys index sÿst+0x2a directly.
 */
int nov_world_stellar_slot(const nov_world *w, int n);

/*
 * Port land target (inhabited CanLand only):
 *   AABB |dx|<R && |dy|<R, |vx| and |vy| each <= vmax
 * Pass vmax_cs <= 0 to use NOV_LAND_VMAX_CS.
 * If dwell_s > 0, caller must have held conditions for that long (use
 * nov_world_land_approach to track).
 *
 * PE: FUN_00457580 [TryLandOrDock] — subset, the box and speed gate.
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
 *
 * PE: FUN_00457580 [TryLandOrDock] — close, the PE's dwell runs longer.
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
