#ifndef NOV_COMBAT_H
#define NOV_COMBAT_H

#include "nov_rle.h"
#include "nov_shan.h"
#include "nov_ship.h"
#include "nov_store.h"
#include "nov_weap.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NOV_MAX_SHOTS = 128,
    NOV_TEAM_PLAYER = 0,
    NOV_TEAM_ENEMY = 1
};

typedef struct nov_shot {
    int       alive;
    int       team; /* NOV_TEAM_PLAYER or NOV_TEAM_ENEMY */
    float     x;
    float     y;
    float     vx;
    float     vy;
    float     heading_deg;
    float     life_left; /* seconds */
    /*
     * Bible Decay, and how far the shot has flown to earn it. The PE
     * carries the accumulated loss on the shot at +0x32 and subtracts it
     * from BOTH the mass and the energy damage at the moment of impact,
     * clamped at zero (FUN_00437780). A blast is not decayed: its damage
     * is read straight back out of the weapon record.
     */
    nov_i16   decay;   /* frames per point lost; <= 0 never decays */
    /*
     * Flags 0x8000, "shot detonates at the end of its lifespan". The
     * shot outlives its own timer by one step so the hit pass can set
     * off the blast where it died; whoever consumes it clears it, and
     * the next step clears it regardless so nothing can linger.
     */
    int       expired;
    /*
     * How many splits led to this shot: 0 from a gun, parent + 1 for
     * each generation. SubLimit is measured against it (PE shot +0x36).
     */
    int       sub_depth;
    /*
     * Flags2 0x1000, "weapon can disable but not destroy": the PE marks
     * the shot (+0x44) at spawn and hands it to ApplyShotDamage as the
     * same argument a boarding party's fire uses, which floors the
     * victim's armor at one rather than letting it through zero.
     */
    int       disable_only;
    /* Flags2, for the asteroid multiplier and the cloak rule. */
    nov_u16   weap_flags2;
    /*
     * Bible Durability, carried on the shot (PE shot +0x40, filled from
     * the weapon record's +0x6e by the spawner). Point defence subtracts
     * from it, and destroys the shot on the first hit that finds it
     * already at zero or below. Every guided weapon CE ships has a
     * Durability of zero, so every missile in the stock game dies to one
     * hit.
     */
    int       health;
    /*
     * A point-defence round in flight. The PE marks a Guidance 9 shot by
     * registering it with the collision callback at LAB_00438630, which
     * fires only against the homing-shot category; this flag is that
     * registration, and nov_pd_resolve is that callback.
     */
    int       pd_round;
    /*
     * Confused by sensor interference (PE shot +0x30, set to 999 at
     * spawn when a guided weapon carries Seeker 0x0008 and the roll
     * against the system's interference succeeds). Such a shot does not
     * home, and point defence will not spend a round on it.
     */
    int       confused;
    /*
     * Interference confusion is decided ONCE against the system's
     * value (PE spawner 0041fd30 stamps shot+0x30 = 999 at birth); this
     * marks that the one roll has been taken.
     */
    int       interf_rolled;
    /* wëap turn rate x 0.1, degrees per frame — the swerve speed. */
    float     turn_deg;
    float     age_s;   /* seconds in flight */
    nov_i16   weap_id;
    nov_i16   mass_damage;
    nov_i16   energy_damage;
    nov_i16   explode_type; /* for hit FX */
    float     impact;       /* knockback magnitude (Bible Impact) */
    int       shield_pierce; /* weap flag 0x20: mass damage bypasses shields */
    /*
     * The rest of the weapon's Flags word, carried on the shot because
     * that is where they are asked about: whether its blast spares the
     * player (0x0100), whether point defence can shoot it (0x0080), and
     * whether it detonates when its lifespan runs out (0x8000).
     */
    nov_u16   weap_flags;
    /*
     * wëap Flags2 0x0400. PE 00437e20 only lets a planet-type shot touch
     * a stellar's Strength, so a normal gun cannot destroy a world.
     */
    int       planet_type;
    /* wëap Ionization: charge added to whatever this shot hits. */
    int       ionization;
    /*
     * Beam weapons (Bible Guidance 0, 3 and 10). A beam is not a
     * travelling projectile: it exists as a line from the firing ship
     * along its heading for BeamLength pixels, and is drawn rather than
     * moved. `beam_len` is 0 for an ordinary shot.
     */
    int       beam_len;
    int       beam_w;
    nov_u32   beam_rgb;
    nov_u32   corona_rgb;
    int       falloff;
    int       li_density;   /* zig-zags per 100 px; 0 = straight beam */
    int       li_amplitude;
    /*
     * Bible ProxRadius, "the radius of the weapon's proximity fuse", and
     * BlastRadius, "the radius of the weapon's blast effect". A shot with
     * a proximity fuse detonates on approach rather than on contact; one
     * with a blast radius damages everything inside it when it does.
     */
    int       prox_radius;
    int       blast_radius;
    /*
     * Guided-weapon tracking. The wëap record DOES carry a turn rate
     * (disk +0x6a, PE weap+0x58); our seeker still steers directly at
     * its target each frame, a documented divergence. What defeats it
     * is jamming, which is why JamVuln exists and is "ignored if the
     * weapon is not a guided weapon".
     *
     * `seeking` is cleared when the shot is jammed into losing its lock;
     * NOV_JAM_TURN_AWAY flips it to fly directly away instead.
     */
    int       seeking;
    float     turn_away;   /* 1 when jammed into fleeing the target */
    nov_u16   seeker_flags;/* the weapon's Seeker bits, for the jam paths */
    /*
     * One fixed draw per jamming type, stamped at spawn as
     * rnd(JamVuln+1) — PE FUN_0041fd30, shot+0x38. The jam test
     * compares these against the target's strengths every frame, so a
     * shot's fate against a given jammer is sealed when it leaves the
     * rail.
     */
    int       jam_draw[4];
    /*
     * Starting sprite frame: 0 with wëap Flags 0x0004, else rnd(36) —
     * PE FUN_0041fd30, shot+0x34 — which is why the original's shots
     * do not animate in lockstep.
     */
    int       frame;
} nov_shot;

typedef struct nov_weapon_runtime {
    nov_weap    def;
    nov_sprite  sprite; /* may be empty (pixels NULL) */
    int         has_sprite;
    float       cooldown; /* seconds until can fire again */
    int         loaded;   /* 1 if def is valid */
    /*
     * Rounds remaining for AmmoType 0..255 weapons; -1 = unlimited
     * (Bible AmmoType). Fuel-burning weapons keep -1 here and report their
     * cost through nov_combat_fuel_cost_tenths instead.
     */
    int         ammo;
    /*
     * Which of the bank's mounts fires next. A bank without Flags 0x0040
     * fires one gun at a time, so the exit point has to walk round on
     * its own rather than being indexed by a volley counter.
     */
    int         mount_turn;
} nov_weapon_runtime;

typedef struct nov_combat {
    nov_shot            shots[NOV_MAX_SHOTS];
    int                 shot_count; /* high-water; scan for alive */
    nov_weapon_runtime  weapons[NOV_SHIP_MAX_WEAPONS];
    int                 primary;   /* index into ship weapons[] */
    int                 secondary;
    /* The owner is hidden, so most weapons will not fire. */
    int                 cloaked;
    /*
     * The owner is FULLY ionized: a weapon whose Seeker word carries
     * 0x0020 has its reload pinned every frame in the PE (00433254)
     * and cannot fire until the charge falls back under IonizeMax.
     */
    int                 ionized;
    /* Frame counter (PE DAT_00597992): the confused swerve's metronome. */
    int                 frame_no;
} nov_combat;

void nov_combat_init(nov_combat *c);
void nov_combat_free(nov_combat *c);

/*
 * Kill all live projectiles (keep weapon loadout).
 *
 * PE: FUN_004b0c20 — subset, the shot-pool clear.
 */
void nov_combat_clear_shots(nov_combat *c);

/* Load weapon defs + optional rleD for a ship's stock loadout. */
/*
 * Load one wëap into slot 0 (stellars mount a single weapon with
 * unlimited ammunition — Bible spöb Weapon).
 *
 * PE: none — PE indexes the global wëap table by id.
 */
int nov_combat_load_one(nov_combat *c,
                        const nov_store *store,
                        nov_i16 weap_id);

int nov_combat_load_ship(nov_combat *c,
                         const nov_store *store,
                         const nov_ship_class *ship);

/*
 * PE: FUN_00435830 [HandleShot] — subset, reload timers plus shot
 * advance and expiry.
 */
void nov_combat_step(nov_combat *c, float dt);

/*
 * Fire a weapon slot.
 * WeapCount mounts use successive shän gun exits (not angular fan).
 * Inaccuracy is applied once at fire time as ±degrees (Bible), not per frame.
 * Returns number of shots spawned.
 */
/*
 * Fire one weapon slot. `target_bearing_deg` / `has_target` let turret modes
 * (Bible Guidance 3/4/7/8/9/10) aim independently of the hull; pass 0 for
 * plain forward guns. Freefall bombs inherit 80% of the ship velocity.
 * Returns the number of shots created.
 *
 * PE: FUN_0041fd30 — close, PE's shot spawner; the inaccuracy roll is
 * deterministic here.
 */
/*
 * Set on a combat pool while its owner is hidden. The fire predicate
 * FUN_00468990 refuses any weapon that does not carry Flags2 0x4000
 * while the ship is cloaked, so a cloaked ship is silent unless it is
 * carrying something meant to be fired that way.
 */
void nov_combat_set_cloaked(nov_combat *c, int cloaked);
/* Full ionization: Seeker-0x0020 weapons will not fire (PE 00433254). */
void nov_combat_set_ionized(nov_combat *c, int ionized);

int nov_combat_fire_aimed(nov_combat *c,
                          const nov_ship_class *ship,
                          const nov_shan *shan,
                          int slot_index,
                          float x,
                          float y,
                          float heading_deg,
                          float ship_vx,
                          float ship_vy,
                          int team,
                          float target_bearing_deg,
                          int has_target);

/*
 * Ammo plumbing (Bible AmmoType):
 *   set/get rounds for a slot (-1 = unlimited)
 *   fuel cost in tenths of a unit for AmmoType <= -1000 weapons
 *   1 when the slot can fire right now (loaded, off cooldown, has ammo)
 *
 * PE: Bible wëap AmmoType — match; PE reads the supply from the pilot's
 * outfit counts rather than a per-slot field.
 */
void nov_combat_set_ammo(nov_combat *c, int slot_index, int rounds);
int nov_combat_get_ammo(const nov_combat *c, int slot_index);
int nov_combat_fuel_cost_tenths(const nov_combat *c, int slot_index);

/*
 * Steer this pool's seeking shots at (tx,ty) for `dt` seconds. A shot
 * jammed into NOV_JAM_TURN_AWAY heads directly away instead. Shots that
 * are not seeking are untouched, so unguided fire is unaffected.
 *
 * PE: FUN_00435830 [HandleShot] — subset, the Guidance 1 re-aim.
 */
/*
 * Split a shot that has just ended into its submunitions.
 *
 * Bible SubCount / SubType / SubTheta / SubLimit. The PE fires these
 * from two places — the end of the lifespan (HandleShot 00435830, unless
 * Flags2 0x0020 says otherwise) and the moment of impact (FUN_00437780)
 * — and both land in the same spawner. Each child starts where the
 * parent died, carries its depth plus one, and takes its heading from
 * SubTheta: a random spread of ±theta when positive, an evenly spaced
 * fan centred on the parent when negative, straight ahead at zero.
 *
 * `store` supplies the child weapon, which need not be mounted on
 * anything. Set `at_expiry` when the parent ran out of life rather than
 * hitting something: Flags2 0x0020 refuses the split in that case only.
 * Returns how many were spawned.
 *
 * PE: FUN_00420d30 — match.
 */
int nov_combat_split_shot(nov_combat *c,
                          const nov_store *store,
                          const nov_shot *parent,
                          int at_expiry);

void nov_combat_seek(nov_combat *c, float dt, float tx, float ty,
                     int has_target);

/*
 * Test the target's jamming against every seeking shot in this pool,
 * applying the Bible's Seeker outcomes. Call it every frame with the
 * intended target's four jamming percentages: each shot carries fixed
 * draws from spawn, so the test is deterministic per shot — except the
 * Seeker 0x8000 attack-parent chance, an independent rnd(500) == 0 roll
 * per jammed frame, which is what `rnd` is for (pass nov_rnd or a pinned
 * source; NULL never retargets). Returns how many shots were defeated.
 *
 * PE: FUN_00431530 — match, its jam arm.
 */
int nov_combat_apply_jamming(nov_combat *c,
                             const int *target_jam,
                             int (*rnd)(int));

/*
 * Bible Seeker 0x0008, "confused by sensor interference": a seeker so
 * flagged is rolled ONCE against the effective Interference — the PE
 * decides it at spawn — and a confused shot swerves through the sky
 * rather than flying straight. Call every frame; each shot only ever
 * takes one roll. Returns how many shots were newly confused.
 *
 * PE: Bible wëap Seeker 0x0008 — match.
 */
int nov_combat_apply_interference(nov_combat *c,
                                  int effective_interference,
                                  int (*roll100)(void));
int nov_combat_slot_ready(const nov_combat *c, int slot_index);

/*
 * Advance the secondary trigger to the next loaded weapon, skipping the
 * one the primary trigger already holds. Returns the new secondary slot,
 * or -1 when the ship carries nothing else to put on it.
 *
 * With exactly two weapons this is a no-op that reports the slot it is
 * already on rather than -1: there IS a secondary, it just cannot
 * change. Only a ship with one weapon (or none) answers -1.
 *
 * A candidate needs more than the second-trigger bit: its Guidance must
 * be below 9 or exactly 99 (fighter bays), so point defence never lands
 * on the W key, and a Flags2 0x0800 weapon is offered only while the
 * fire predicate would let it shoot.
 *
 * PE: 0044eab4, the "next secondary weapon" arm of the flight key
 * dispatcher — match, the cycle; the key gate around it is
 * nov_keys_gate_allows.
 */
int nov_combat_next_secondary(nov_combat *c);

int nov_combat_fire(nov_combat *c,
                    const nov_ship_class *ship,
                    const nov_shan *shan,
                    int slot_index,
                    float x,
                    float y,
                    float heading_deg,
                    float ship_vx,
                    float ship_vy,
                    int team);

#ifdef __cplusplus
}
#endif

#endif /* NOV_COMBAT_H */
