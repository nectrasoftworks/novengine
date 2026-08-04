#ifndef NOV_TRAFFIC_H
#define NOV_TRAFFIC_H

#include "nov_ai.h"
#include "nov_rank.h"
#include "nov_ai_move.h"
#include "nov_combat.h"
#include "nov_phys.h"
#include "nov_rle.h"
#include "nov_shan.h"
#include "nov_ship.h"
#include "nov_store.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NOV_MAX_NPCS = 24,
    NOV_MAX_FX = 32
};

/* S2 AI state machine (docs/re/ai-and-npcs.md). */
enum {
    NOV_AI_CRUISE = 0,
    NOV_AI_ENGAGE = 1,
    NOV_AI_FLEE = 2,
    NOV_AI_HOLD = 3,
    /* PE movement state 15: approach + plunder a disabled ship. */
    NOV_AI_BOARD = 4
};

/* Friend/foe toward the player (MVP). */
enum {
    NOV_FOF_NEUTRAL = 0,
    NOV_FOF_HOSTILE = 1,
    NOV_FOF_FRIENDLY = 2
};

typedef struct nov_npc {
    int            alive;
    nov_i16        ship_id;
    char           name[64];
    /*
     * The line under the name on the target display (PE 0045f530's
     * subtitle chain): a mission ship's ShipSubtitle when it has one,
     * else the përs or hull subtitle the caller filled in.
     */
    char           subtitle[64];
    nov_ship_class cls;
    nov_shan       shan;
    nov_sprite     sprite;
    nov_sprite     glow; /* engine glow; optional */
    /* Bible alternating sprites (shän AltImageID), drawn over the hull. */
    nov_sprite     alt;
    int            has_alt;
    /* Bible running lights (shän LightImageID + BlinkMode). */
    nov_sprite     lights;
    int            has_lights;
    int            lights_w;
    int            lights_h;
    int            has_glow;
    int            glow_w;
    int            glow_h;
    nov_body       body;
    nov_combat     combat; /* own weapons + shot pool */
    float          shields;
    float          armor;
    float          max_shields;
    float          max_armor;
    float          radius; /* hit half-extent (PE ABS AABB uses same R) */
    float          aggro_range;
    float          fire_range;
    int            ai_state;   /* NOV_AI_* */
    int            fof;        /* NOV_FOF_* vs player */
    float          courage;    /* flee when armor/max < courage */
    float          odds;       /* PE CalcAIOdds score (ship+0xc914) */
    int            role;       /* 0 traffic, 1 escort, 2 mission */
    /*
     * The mission slot that owns this ship, -1 for none. PE ship record
     * +0xc8d2: every goal check compares it against the slot being
     * tested, so a ship only ever advances its own mission. Two
     * simultaneous board missions do not feed each other.
     *
     * misn_id is the owning mission's resource id and misn_ordinal is
     * which of its ShipCount ships this is, counted from one. The id
     * makes the link survive slot reuse: a mission that ends frees its
     * slot, and an auto-started one can take it the same frame, so the
     * slot number alone would hand the old ships to the new mission.
     */
    int            misn_slot;
    nov_i16        misn_id;
    nov_i16        misn_ordinal;
    int            disabled;   /* 1 when armor below PE disable threshold */
    /*
     * PE AI layer (docs/re/ai-and-npcs.md): AiType selects the handler,
     * ai_order is ship+0xc8c8, courage_class is ship+0xc8cc, gov is the
     * government id used for relations / MaxOdds.
     */
    int            ai_type;       /* nov_ai_type; 0 = unset → warship rules */
    int            ai_order;      /* nov_ai_order */
    int            courage_class; /* 1 timid / 2 brave / 4 fearless */
    nov_i16        gov;           /* government id, -1 independent */
    int            took_damage;   /* PE grudge +0x96 */
    int            scanned;       /* police already inspected the player */
    nov_u16        booty;         /* dëde Booty flags (boarding loot) */
    /*
     * Credits this ship carries, or zero to work it out from the hull as
     * everybody else does. A përs sets it from its own Credits field.
     */
    int            credits;
    /*
     * PE GoStel: idle traffic flies to a stellar and docks there rather than
     * milling about. Destination is supplied by the caller (which owns the
     * world); reaching it ends the ship's visit.
     */
    float          dest_x;
    float          dest_y;
    int            has_dest;
    int            untouchable;   /* dëde flag 0x0100: no hits with player */
    /* gövt Flags 0x0800: this government's ships cannot be disabled. */
    int            no_disable;
    /*
     * Captain Hector (PE përs slot 0x3ff, FUN_0046ac50): flag-gated
     * shareware enforcer. hector_mult scales his shot damage ×2/3/5 by
     * nag tier (ApplyShotDamage 004192d0); kills of him earn no credit.
     */
    int            is_hector;
    int            hector_mult;
    /*
     * PE ship+0xc8d0: the përs (special ship) record this NPC is, or
     * −1. A përs with a LinkMission offers it when hailed.
     */
    nov_i16        pers_id;
    /* The përs's Coward %, for the shield-retreat threshold. */
    nov_i16        pers_coward;
    /*
     * PE ship+0x8c: the spöb whose defence fleet this ship belongs to, or
     * -1. Set by the defender launch (00421fd0) and read by the comm
     * predicate IsAttackingMe (0040f780), which treats a defence-fleet
     * ship as attacking you even when it has not fired yet.
     */
    nov_i16        def_stellar;
    /*
     * Ionization charge (Bible wëap Ionization / shïp Deionize +
     * IonizeMax). A fully ionized ship is "nearly immobilized until the
     * ionization charge dissipates" — see nov_ion.h.
     */
    float          ion;
    /*
     * PE GetMaxSpeed NPC chain (004642e0, audit A1): per-ship factor
     * ship+0x40 rolled at spawn from shïp Skill (disk +0x60, clamp
     * 1..50): uniform in [1−V/100, 1+V/100] (FUN_0046b870 ×0.01).
     * Escorts multiply in the player ×1.5 bonus (parent == 0).
     */
    float          speed_mult;
    /* PE movement-state steering (FUN_00408150; nov_ai_move). */
    nov_ai_move    mov;
    /*
     * PE boarding (state 15 / order Plunder): pirates (dëde Booty set)
     * board disabled ships. board_victim = slot being boarded;
     * plundered mirrors PE's been-plundered flag so a hulk is only
     * robbed once; being_boarded is the victim-side +0xb9 flag.
     */
    int            board_victim;
    int            plundered;
    int            being_boarded;
    /*
     * PE fighter bays (0040d9a0/0041e640): fighters carry their
     * carrier's slot at ship+0x9a (−1 = none). Launched class = the
     * bay weapon's AmmoType (as a shïp id), AiType 5, carrier's govt.
     */
    int            parent;
    /*
     * From class default outfits (PE mem +0x14/+0x24, FUN_00467e80):
     * has_afterburner mirrors ship+0xbd; the cloak nibbles come from
     * the ModType-17 ModVal ((v>>4)&0xf fuel, (v>>8)&0xf shields).
     * cloak level runs 0..32 (IsCloaked 0046c7a0: >24 engaging, >8
     * fading, >=16 otherwise); cloak_dir +1 cloaking / −1 fading.
     */
    /*
     * PE assistance dispatch (00410c30 / 00410c70): this ship is
     * flying to the player under the Refuel or Repair order and will
     * top up fuel / armour when it arrives.
     */
    /*
     * PE dock dwell (mapper 00405590): on arriving at a stellar the
     * ship records it at +0x92, clears its order and state, and waits
     * ship+0x4c frames before leaving — random(200)+300, or
     * random(75)+100 for fighters (class flags2 & 2).
     */
    float          dock_dwell;   /* seconds remaining docked */
    /*
     * The stellar this ship is docked at, or -1 (PE +0x92). The PE does
     * not delete a docking ship: it clears the order, remembers the
     * stellar and waits out a dwell timer before flying on.
     */
    nov_i16        docked_at;
    nov_i16        dest_spob;    /* where it is heading, or -1 */
    /*
     * The destination is a hypergate or wormhole. Reaching one is a
     * transit, not a dock — the ship goes through and leaves the system
     * (Bible gövt Flags2 0x0040 / 0x0080 make some governments prefer
     * exactly that over a plain hyperspace jump).
     */
    int            dest_is_gate;
    int            assist_target;
    int            has_afterburner;
    int            has_cloak;
    /*
     * Cloak ModVal packs a fuel drain and a shield drain. We model NPC
     * shields but not NPC fuel, so only the shield half has anything to
     * act on; the fuel figure is kept for save/load fidelity.
     */
    int            cloak_fuel_drain;
    int            cloak_shield_drain;
    /* The device's whole ModVal, for its behaviour bits. */
    int            cloak_mod_val;
    /*
     * Cloaked from outside: somebody in this ship's formation is running
     * an area cloak (ModVal 0x1000), so it is hidden whether or not it
     * carries a device of its own. Set by the frame before the AI runs.
     */
    int            cloak_forced;
    float          cloak;
    int            cloak_dir;
} nov_npc;

/* IsCloaked (PE 0046c7a0) over the engine cloak level/direction. */
/*
 * PE: FUN_0046c7a0 — match.
 */
int nov_npc_cloaked(const nov_npc *n);

/*
 * The cloak level test itself, for anyone who keeps the level and
 * direction but is not an NPC.
 *
 * PE: FUN_0046c7a0 [IsCloaked] — match.
 */
int nov_cloak_level_hides(float level, int dir);


/*
 * Floating pickups (PE table DAT_005914a8, stride 0x28, 0x40 slots:
 * +0x04 position, +0x14 lifetime, +0x24 live flag). A destroyed ship
 * spills part of its hold; ships in the Scoop state fly to the
 * nearest live one.
 */
enum { NOV_MAX_PICKUPS = 64 };

typedef struct nov_pickup {
    int   alive;
    float x;
    float y;
    /*
     * A pod keeps the velocity of the ship that dropped it plus a push
     * roughly opposite its facing (PE +0xc/+0x10, set by 0041f800), so
     * jettisoned cargo trails behind you instead of hanging still.
     */
    float vx;
    float vy;
    float life;  /* seconds remaining (PE +0x14) */
    int   tons;  /* cargo carried */
    /*
     * Bible röid YieldQty: a resource box is granted "when a scoop-equipped
     * ship runs over it" — an asteroid box needs ModType 31, ordinary
     * jettisoned cargo does not. `commodity` is the röid YieldType (0-6),
     * or -1 for plain cargo.
     */
    int   from_asteroid;
    int   commodity;
} nov_pickup;

/* bööm ids run 128..191, so a decoded explosion cache needs 64 slots. */
enum { NOV_BOOM_CACHE = 64 };

typedef struct nov_fx {
    int        alive;
    float      x;
    float      y;
    float      age;
    float      duration;
    float      frame_adv; /* Bible FrameAdvance; 100 = 1 game frame per sprite frame */
    /*
     * Borrowed from the traffic pool's bööm cache, not owned — several
     * explosions of the same type share one decode. Freed with the pool.
     */
    nov_sprite sprite;
    int        has_sprite;
} nov_fx;

typedef struct nov_player_vitals {
    /* Ionization charge, as for NPCs, plus the hull's own limits. */
    float ion;
    int   ionize_max; /* shïp IonizeMax + oütf ModType 40 */
    int   deionize;   /* shïp Deionize + oütf ModType 39 */
    float shields;
    float armor;
    float max_shields;
    float max_armor;
    float radius;
    int   fuel;     /* ship fuel units; Bible 100 ≈ 1 hyper jump */
    int   max_fuel;
    int   alive;
    int   deaths;
    /*
     * Cloaking, the same 0..32 level and direction NPCs carry. The drains
     * are the two nibbles of the ModType 17 outfit's ModVal: fuel per
     * second and shield per second. A ship with fewer shields in hand
     * than the shield drain cannot cloak at all (HandleShip 004342b1).
     */
    int   has_cloak;
    float cloak;
    int   cloak_dir;
    int   cloak_fuel_drain;
    int   cloak_shield_drain;
    int   cloak_want;   /* the pilot has asked for it */
    int   cloak_fuel_tenths; /* fractional fuel carried between frames */
    /*
     * The device's whole ModVal. The behaviour bits live here — visible
     * on radar, drops shields on activation, deactivates on damage, area
     * cloak — and in CE they are the entire character of a cloak, since
     * no stock device drains fuel at all.
     */
    int   cloak_mod_val;
    /* Set by whatever hurt us this frame, read once by the cloak step. */
    int   cloak_took_hit;
    /*
     * Whether the device was actually running last step, as against
     * cloak_want, which is only what the pilot asked for. The
     * drop-shields charge is levied on the change between them.
     */
    int   cloak_engaged;
} nov_player_vitals;

/*
 * Advance the player's cloak one step and pay for it.
 *
 * The level runs 0..32 at 32 a second in whichever direction the pilot
 * asked for, and while it hides them the two drains come off shields and
 * fuel at their own per-second rates. A ship that cannot pay stops
 * cloaking rather than going without: HandleShip refuses to engage when
 * the shield drain is more than the shields in hand.
 *
 * PE: HandleShip 00434260 — close, its cloak block; the PE's own level
 * advance is inside HandleShip's larger state machine.
 */
void nov_player_cloak_step(nov_player_vitals *v, float dt);

/* Is the player hidden right now? PE: FUN_0046c7a0 — match. */
int nov_player_cloaked(const nov_player_vitals *v);

/* Fuel consumed per hyperspace jump (Nova convention). */
#define NOV_FUEL_PER_JUMP 100

/*
 * Crimes the player committed this frame (PE calls FUN_00466fc0 straight from
 * ApplyShotDamage; the engine queues them so nov_legal stays independent of
 * the combat pools). Drained by the caller each frame.
 */
enum { NOV_TRAFFIC_MAX_CRIMES = 8 };

typedef struct nov_crime_event {
    nov_i16 victim_govt;
    int     crime; /* nov_legal_crime */
} nov_crime_event;

/* Mission slots, mirroring NOV_MISN_ACTIVE_MAX without the include. */
enum { NOV_MISN_SLOTS = 16 };


typedef struct nov_traffic {
    nov_npc npcs[NOV_MAX_NPCS];
    nov_fx  fx[NOV_MAX_FX];
    nov_pickup pickups[NOV_MAX_PICKUPS];
    /*
     * The player's jamming profile (oütf ModTypes 33-36), so incoming
     * NPC seekers can be rolled against it. Set by the caller each frame
     * via nov_traffic_set_player_jam.
     */
    int        player_jam[4];
    int        player_jam_set;
    int      (*jam_roll)(int);
    nov_i16    gate_used; /* set when a ship transits; -1 otherwise */
    /*
     * Explosions used to re-scan the resource table and re-decode their
     * rlëD on every single hit — a ~640KB calloc and decode per landed
     * shot. There are only 64 bööm types, so decode each once and let the
     * fx slots share it.
     */
    nov_sprite boom_sprite[NOV_BOOM_CACHE];
    nov_i16    boom_frame_adv[NOV_BOOM_CACHE];
    int        boom_have[NOV_BOOM_CACHE];
    int     kill_count;
    nov_crime_event crimes[NOV_TRAFFIC_MAX_CRIMES];
    int             crime_count;
    /*
     * PE CalcAIOdds context (004133f0, audit A3): ally pool = allied
     * governments, hostile pool = enemy governments or attackers
     * targeting self; the player joins the hostile pool at class
     * Strength × clamp(rating / (shuttle Strength × 6400), 1, 2).
     * rating_points mirrors DAT_00735444 (Σ Strength of kills).
     */
    const nov_govt_table *govts;
    /* Player control bits, for the AppearOn gate on spawned classes. */
    const struct nov_bits *bits;
    int     player_strength;   /* player class Strength */
    int     base_strength;     /* shïp 128 Strength (rating scale base) */
    int     rating_points;     /* Σ Strength of ships the player killed */
    /*
     * Set once a police scan of the player resolves (PE keeps a scan
     * timestamp at player+0xa4; the engine keeps it per system visit —
     * nov_traffic_init on system entry clears it).
     */
    int     player_scanned;
    /*
     * Mission specials destroyed since the mission layer last looked,
     * indexed by owning slot. The PE keeps this count in the mission
     * record itself (+0x2a); we cannot write there from the combat
     * path, so the kill is left here and drained each tick.
     */
    int            misn_kills[NOV_MISN_SLOTS];
} nov_traffic;

/* Spawn a floating cargo pickup; returns the slot or −1. */
/*
 * Spawn an explosion at a point from an ExplodeType field (0-63 -> bööm
 * 128+type, 1000-1063 the same with a scatter, negative -> bööm 128).
 * Shared by weapon impacts, asteroid destruction and stellar destruction.
 *
 * PE: Bible ExplodeType — match.
 */
/*
 * ExplodeType 0-63 is bööm 128+type; 1000-1063 the same plus a
 * blast-radius-scaled scatter of small booms; anything else — negatives
 * included — spawns NOTHING (FUN_004211d0's guard). Callers wanting the
 * expiry default pass 0.
 */
int nov_traffic_spawn_explosion(nov_traffic *t,
                                const nov_store *store,
                                float x,
                                float y,
                                int explode_type,
                                int blast_radius);

/*
 * Spawn an asteroid resource box: needs a mining scoop to collect, and
 * credits the röid's YieldType commodity.
 *
 * PE: Bible röid YieldType — close, the slot fill itself carries a
 * TODO(RE) in nov_traffic.c.
 */
int nov_traffic_spawn_ore(nov_traffic *t, float x, float y, int tons,
                          float life, int commodity);

/*
 * Drop one cargo pod. `vx`/`vy` are the dropping ship's velocity; the
 * spawner adds the PE's own random push.
 *
 * PE: FUN_0041f800 [SpawnCargoPod] — match: it takes the first slot
 * whose life has run out, copies the ship's position and velocity,
 * lives rnd(90)+180 frames, and pushes the pod off the ship's heading.
 */
int nov_traffic_spawn_pickup_v(nov_traffic *t, float x, float y, float vx,
                               float vy, float heading_deg, int tons);

/*
 * The still-life form: a pod with no drift, for callers that have no
 * ship behind them (an asteroid box).
 *
 * PE: FUN_0041f800 [SpawnCargoPod] — subset, no velocity.
 */
int nov_traffic_spawn_pickup(nov_traffic *t, float x, float y, int tons,
                             float life);
/*
 * Nearest live pickup to (x,y), or −1.
 *
 * PE: FUN_00408150 — subset, the Scoop state's table scan.
 */
int nov_traffic_nearest_pickup(const nov_traffic *t, float x, float y,
                               float *out_dist);
/*
 * Collect a pickup (returns its tons and frees the slot).
 *
 * PE: FUN_00408150 — subset, the Scoop state's collection.
 */
int nov_traffic_take_pickup(nov_traffic *t, int idx);

/* Install the odds context (call after loading govts / changing ship). */
/*
 * Seed the player's lifetime kill record. kill_count and rating_points are
 * carried across a system refresh, but a fresh pool — a loaded pilot, a new
 * game — starts at zero and has to be told what the pilot already did.
 *
 * PE: none — PE reads the rating from a global (DAT_00735444).
 */
void nov_traffic_set_player_record(nov_traffic *t, int kills,
                                   int rating_points);

/*
 * PE: none — hands over what CalcAIOdds reads from globals.
 */
void nov_traffic_set_player_info(nov_traffic *t,
                                 const nov_govt_table *govts,
                                 int player_strength,
                                 int base_strength);

/*
 * PE HypOut / JumpIn traffic churn (docs/re/ai-and-npcs.md): ships whose
 * order is HypOut leave once they are far enough out, and new arrivals fade
 * in over time so a system is never static.
 *
 * `dt` seconds; `secs_per_arrival` paces new ships (0 disables arrivals);
 * `max_ships` caps the population. Returns arrivals spawned this call.
 *
 * PE: FUN_00408150 — subset, states 3/4 for the departures; the arrival
 * pacing is ours.
 */
/*
 * How many cargo boxes a dying ship's hold scatters: tons / 5
 * (_DAT_00575278), rounded half away from zero, clamped to 1..12. Zero
 * (or negative) tons scatters nothing. The same function fails any
 * cargo mission the dead ship was carrying — "Mission failed." — which
 * lives with the mission log, not here.
 *
 * PE: FUN_0041f330 [SpillCargo] — subset, the box count.
 */
int nov_traffic_spill_boxes(int tons);

int nov_traffic_hyper_churn(nov_traffic *t,
                            const nov_store *store,
                            nov_i16 syst_id,
                            float cx,
                            float cy,
                            float dt,
                            float secs_per_arrival,
                            int max_ships,
                            float *accum);

/*
 * Give an NPC a stellar to fly to (PE order GoStel). Clears on arrival.
 * Returns 1 when the destination was accepted.
 *
 * PE: FUN_0040c790 — close, PE's handlers pick the stellar themselves.
 */
int nov_traffic_set_dest(nov_traffic *t, int index, float x, float y);

/*
 * As nov_traffic_set_dest, remembering which stellar the target is and
 * whether it is a gate (which the ship transits rather than docks at).
 *
 * PE: none — bookkeeping around nov_traffic_set_dest.
 */
int nov_traffic_set_dest_spob(nov_traffic *t, int index, float x, float y,
                              nov_i16 spob_id, int is_gate);

/*
 * The gate a ship went through this frame, or -1. The caller owns the
 * world, so it reads this to light the gate up; cleared on read.
 *
 * PE: none — hand-off between two modules the PE does not split.
 */
nov_i16 nov_traffic_take_gate_used(nov_traffic *t);

/*
 * 1 when this NPC has no destination and would otherwise mill about, so the
 * caller can hand it a stellar. Escorts and disabled ships are excluded.
 *
 * PE: none — the destination pass is outside the AI here.
 */
int nov_traffic_wants_dest(const nov_traffic *t, int index);

/* Distance at which a ship counts as having arrived (docked). */
#define NOV_TRAFFIC_DOCK_DIST 140.0f

/*
 * Closest a spawn may appear to the reference point. Traffic belongs to the
 * system, so ships never materialise beside the player.
 */
#define NOV_TRAFFIC_SPAWN_MIN 1800.0f

/*
 * Live non-escort NPC count (population for the churn cap).
 *
 * PE: none — counter over our table.
 */
int nov_traffic_live_count(const nov_traffic *t);

/*
 * Queue a crime (no-op when the queue is full).
 *
 * PE: FUN_00466fc0 — close, PE writes the legal record inline.
 */
void nov_traffic_push_crime(nov_traffic *t, nov_i16 victim_govt, int crime);
/*
 * Clear the queue after the caller has applied it.
 *
 * PE: none — the queue is ours.
 */
void nov_traffic_clear_crimes(nov_traffic *t);

/*
 * PE: FUN_004b0c20 — subset, the ship-table reset.
 */
struct nov_bits;
void nov_traffic_init(nov_traffic *t);
/* Supply the player bits the AppearOn spawn gate consults. */
void nov_traffic_set_bits(nov_traffic *t, const struct nov_bits *bits);
/*
 * PE: none — releases our decoded sprites.
 */
void nov_traffic_free(nov_traffic *t);

/*
 * PE: FUN_004b3350 — subset, the player reset's shield/armor/fuel fields.
 */
void nov_player_vitals_init(nov_player_vitals *p, const nov_ship_class *cls);
/*
 * PE: FUN_004b3350 — subset, the same top-up.
 */
void nov_player_vitals_refill(nov_player_vitals *p);

/*
 * Shield/armor recharge from ship fields (ShieldRech: 1000 = 1/frame).
 *
 * PE: FUN_00463680 — close, GetShieldRech and GetArmorRech (004638e0).
 */
void nov_player_vitals_recharge(nov_player_vitals *p,
                                const nov_ship_class *cls,
                                float dt);

/*
 * Spawn up to `count` NPC ships near (cx,cy) using system dude tables when
 * available; falls back to a few stock Fed/trader hulls.
 *
 * PE: FUN_004259b0 — close, PE spawns the system's dëde groups.
 */
int nov_traffic_spawn_system(nov_traffic *t,
                             const nov_store *store,
                             nov_i16 syst_id,
                             float cx,
                             float cy,
                             int count);

/*
 * Leave/hyper-style system refresh: free + init + spawn_system.
 * Prevents NPC accumulation when re-entering space (must not stack on top of
 * prior traffic). Returns spawn_system result.
 *
 * PE: none — pool teardown around nov_traffic_spawn_system.
 */
int nov_traffic_refresh_system(nov_traffic *t,
                               const nov_store *store,
                               nov_i16 syst_id,
                               float cx,
                               float cy,
                               int count);

/*
 * Spawn one ship at a world position (escorts / specials). Returns the
 * slot it filled, like the _special / _hector / _defender spawners, or a
 * negative error. Callers that need to dress the new ship must use this
 * rather than scanning the pool for a matching hull: an older ship of the
 * same class in a higher slot will match first.
 *
 * PE: FUN_004254b0 — close, PE's ship-slot allocator and field init.
 */
int nov_traffic_spawn_ship(nov_traffic *t,
                           const nov_store *store,
                           nov_i16 ship_id,
                           float x,
                           float y,
                           float heading);

/*
 * Spawn mission special ship with explicit FOF/role (Bible ShipBehav/ShipGoal).
 * role typically 2 = mission special. Returns slot index or -1.
 *
 * PE: none — wrapper that stamps FOF and role.
 */
int nov_traffic_spawn_special(nov_traffic *t,
                              const nov_store *store,
                              nov_i16 ship_id,
                              float x,
                              float y,
                              float heading,
                              int fof,
                              int role);

/*
 * Launch one stellar defender — PE 00421fd0. The ship comes from the
 * stellar's DefenseDude, starts on the stellar's position with a random
 * heading and zero velocity, takes the stellar's government, is marked
 * with `spob_id` (ship+0x8c) and attacks the player. Returns the slot, or
 * -1 when the düde has no ship or the table is full.
 *
 * PE: FUN_00421fd0 — close, the hull comes from the dëde's first ship
 * rather than a weighted pick.
 */
int nov_traffic_launch_defender(nov_traffic *t,
                                const nov_store *store,
                                nov_i16 dude_id,
                                nov_i16 spob_id,
                                nov_i16 govt,
                                float x,
                                float y,
                                int heading_deg);

/*
 * 1 if any live ship still belongs to this stellar's defence fleet.
 *
 * PE: none — scans for the marker the launch set (PE ship+0x8c).
 */
int nov_traffic_defenders_alive(const nov_traffic *t, nov_i16 spob_id);

/*
 * Publish the player's jamming percentages so hostile seekers get rolled
 * against them. Pass NULL to clear. `roll100` must return [0,100).
 *
 * PE: none — publishes what PE reads from the outfits at each roll.
 */
void nov_traffic_set_player_jam(nov_traffic *t, const int *jam,
                                int (*rnd)(int));

/*
 * PE mission ship-swap (0041cf40, reached from the hail mission offer
 * when the përs carries flag 0x0040 and the mission wants one ship):
 * spawn the mission's dëde ship in place of `victim`, inheriting its
 * position, velocity and heading, then remove the original. Returns
 * the new slot index, or −1.
 *
 * PE: FUN_0041cf40 [MisnShipSpawn] — close, without the mïsn runtime
 * linkage PE keeps.
 */
int nov_traffic_swap_mission_ship(nov_traffic *t,
                                  const nov_store *store,
                                  int victim,
                                  nov_i16 dude_id,
                                  int fof);

/*
 * Spawn Captain Hector (PE FUN_0046ac50, flag-gated engine feature):
 * hostile, AiType 4 (interceptor), no government, top speed ×2
 * (GetMaxSpeed `_DAT_005757a8`), damage ×dmg_mult (1/2/3/5 by nag tier).
 * Returns slot index or -1. Callers must ensure only one is alive.
 *
 * PE: FUN_0046ac50 — subset, the përs 0x3ff spawn.
 */
int nov_traffic_spawn_hector(nov_traffic *t,
                             const nov_store *store,
                             nov_i16 ship_id,
                             float x,
                             float y,
                             int dmg_mult);

/*
 * First ship type id from dëde resource, or -1.
 *
 * PE: FUN_004259b0 — subset, PE spawns the whole list by probability.
 */
nov_i16 nov_dude_first_ship(const nov_store *store, nov_i16 dude_id);

/*
 * Radar blip RGB for an NPC (PLAY-GAPS R19 / status bar).
 * Escort (role=1) or FOF_FRIENDLY → green; NEUTRAL → amber; else hostile red.
 * Pure rule for unit tests; used by nov_status radar draw.
 *
 * PE: FUN_0045d600 [RadarDraw] — subset, the FOF colours.
 */
void nov_radar_blip_rgb(const nov_npc *n, int *out_r, int *out_g, int *out_b);

/*
 * Friend/foe toward the player from government data (replaces the ship-id
 * heuristic). PE: never-attack → friendly, always-attack / xenophobe /
 * record past CrimeTol → hostile, enemies of the player's own govt →
 * hostile, otherwise neutral. player_gov may be -1 (independent).
 *
 * PE: FUN_0040faa0 — close, PE answers per query rather than caching a
 * three-way verdict.
 */
int nov_traffic_fof_from_govt(const nov_govt_table *govts,
                              const nov_rank_table *ranks,
                              nov_i16 npc_gov,
                              nov_i16 player_gov,
                              int player_legal_record);

/*
 * Apply nov_traffic_fof_from_govt to every live non-escort NPC.
 *
 * PE: none — the cache is ours.
 */
void nov_traffic_refresh_fof(nov_traffic *t,
                            const nov_govt_table *govts,
                            const nov_rank_table *ranks,
                            nov_i16 player_gov,
                            int player_legal_record);

/*
 * Bible oütf ModType 48 "IFF scrambler": "a govt class value. Any govt
 * with this value in its Class1-4 fields will be fooled into thinking
 * the player is a friendly ship and will not attack." 1 when `npc_gov`
 * carries `class_val` in its class list.
 *
 * PE: Bible gövt Class1-4 — match.
 */
int nov_govt_has_class(const nov_govt_table *govts, nov_i16 npc_gov,
                       nov_i16 class_val);

/*
 * Bible oütf ModType 44 "reinforcement inhibitor": "a govt class value.
 * Any govt with this value in its Class1-4 fields will be prevented from
 * calling in reinforcements while the player is in the system and has
 * this outfit. Setting this field to -1 will inhibit reinforcements for
 * all ships regardless of govt."
 *
 * `inhibit_class` is the player's ModType 44 value, or INT_MIN when they
 * carry no such outfit (-1 is a real value meaning "everyone"). Returns
 * 1 when `npc_gov` may still call for help.
 *
 * PE: Bible oütf ModType 44 — match.
 */
int nov_reinforce_allowed(const nov_govt_table *govts, nov_i16 npc_gov,
                          int inhibit_class);

/* What a reinforcement call needs to know, gathered by the caller. */
typedef struct nov_reinforce_req {
    nov_i16 npc_gov;        /* the calling ship's government, or -1 */
    nov_i16 fleet_id;       /* the system's flët, or -1 */
    nov_i16 fleet_gov;      /* that fleet's government, or -1 */
    float   odds;           /* the caller's CalcAIOdds score */
    float   odds_threshold; /* the fleet government's tolerance */
    float   cooldown_left;  /* nonzero while a call is barred (day gate) */
    int     already_blocked;/* a previous call was inhibited here */
    int     inhibit_class;  /* the player's ModType 44, or the unset marker */
    /*
     * The PE's second parameter: 1 skips the odds tolerance entirely —
     * passed from the hail path at 0047f5f4, where help is asked for
     * rather than earned by losing; the two AI handlers pass 0.
     */
    int     force;
} nov_reinforce_req;

/*
 * PE CanCallReinforcements 00413610, in order: the caller must have a
 * government, the system must name a fleet, its cooldown must have run
 * out, no earlier call may have been blocked here, the caller must
 * actually be losing (odds above zero and above the fleet government's
 * tolerance), and the caller's government must be the fleet's or allied
 * with it. The ModType 44 inhibitor is checked last, and when it bites
 * the PE marks the system so it stops trying.
 *
 * Returns 1 when the fleet may be called. *out_block is set when the
 * inhibitor stopped it, which is what the caller records.
 *
 * PE: FUN_00413610 — match, the gates; the spawn is the caller's.
 */
int nov_reinforce_can_call(const nov_govt_table *govts,
                           const nov_reinforce_req *r,
                           int *out_block);

/*
 * AI step: state machine (cruise/engage/flee), FOF, fire when lined up.
 * Also advances NPC shot lifetimes and explosion FX.
 */
/*
 * Per-frame AI + motion. player_heading_deg is for escort form-up slots
 * (0° = up, CW+; same as nov_body). Pass 0 if unknown.
 *
 * PE: none — wrapper over nov_traffic_step_v.
 */
void nov_traffic_step(nov_traffic *t,
                      float dt,
                      float world_w,
                      float world_h,
                      float player_x,
                      float player_y,
                      float player_heading_deg);

/*
 * As nov_traffic_step, plus the player velocity so hostile AI can
 * lead-aim its approach (PE FUN_0043b740).
 *
 * PE: FUN_004156a0 — close, FrameSimUpdate's per-ship update slot.
 */
void nov_traffic_step_v(nov_traffic *t,
                        float dt,
                        float world_w,
                        float world_h,
                        float player_x,
                        float player_y,
                        float player_heading_deg,
                        float player_vx,
                        float player_vy,
                        const nov_store *store);

/*
 * Escort form-up world point for wingman slot (0..n). Clean-room diamond trail
 * behind player (PLAY-GAPS R17; PE slot matrix unexported).
 * hold_dist ≈ 80 px for slot 0.
 */
/*
 * Escort station-keeping bands (PE FormFly, order 0xc, in AIMoveExec
 * 00405590). There is NO formation matrix and no per-escort slot: an
 * escort simply keeps station on the PLAYER, and how loosely it may drift
 * comes from its own turn rate.
 *
 *   inner = round((10.0 - turn_deg_per_frame) * 30.0)
 *   outer = round((10.0 - turn_deg_per_frame) * 60.0)
 *
 * (_DAT_005750a0 = 10.0f, _DAT_005750c0 = 30.0f, _DAT_005750d0 = 60.0f;
 * shipclass +0x38 is the shïp Turn field scaled by 0.1.) A nimble escort
 * therefore holds a tighter station than a sluggish one.
 *
 * The test is per-axis, not radial: outside `inner` on EITHER axis the
 * escort closes, and outside `outer` on either axis it closes hard.
 *
 * PE: FUN_00405590 — subset, FormFly's per-axis bands.
 */
void nov_escort_bands(float turn_rate_deg_s, float *out_inner,
                      float *out_outer);

/*
 * Apply one shot's damage (PE ApplyShotDamage 004192d0). Energy damage
 * only ever hits shields, which may go negative down to
 * -max_shields * 0.1; mass damage reaches armour only once shields have
 * reached zero. `shield_pierce` is the wëap pass-through flag, which sends
 * mass straight to armour and skips shields entirely. `no_kill` is PE's
 * param_9: a shooter that means to board floors armour at 1 instead of
 * destroying. Exposed so the rule can be tested directly.
 *
 * PE: FUN_004192d0 [ApplyShotDamage] — subset, the damage core.
 */
void nov_damage_apply(float *shields,
                      float *armor,
                      float max_shields,
                      nov_i16 energy,
                      nov_i16 mass,
                      int shield_pierce,
                      int no_kill);

/*
 * Pure AI transition for tests.
 * wingman=0: hostile traffic vs player (FOF_HOSTILE engages player).
 * wingman=1: escort (role=1) — engage nearest hostile at dist_to_focus; never
 * permanently locked to CRUISE (docs/re/escorts.md).
 *
 * PE: none — the engine's own state layer (audit A2).
 */
void nov_npc_ai_think(nov_npc *n,
                      float dist_to_focus,
                      int focus_alive,
                      int wingman);

/*
 * PE order layer driver: builds a nov_ai_in from the NPC, runs
 * nov_ai_decide, writes back npc.ai_order and maps the order onto the motion
 * state (FIGHTSH → ENGAGE, DEFRET/HYPOUT → FLEE, others → CRUISE).
 * govts may be NULL (then MaxOdds defaults to even and retreat is allowed).
 *
 * PE: FUN_00401000 [AI_Routines] — subset, the per-frame entry.
 */
void nov_npc_ai_order_step(nov_npc *n,
                           const nov_govt_table *govts,
                           float target_dx,
                           float target_dy,
                           int has_target,
                           int target_alive,
                           int enemy_available,
                           int can_hyper,
                           int player_scanned);

/*
 * PE CalcAIOdds 004133f0 (clean-room):
 *   odds = hostile_strength_sum / max(self_strength + ally_strength, 1)
 * Stored at ship+0xc914 in PE (npc.odds here).
 *
 * PE: FUN_004133f0 [CalcAIOdds] — subset, the ratio; the caller pools.
 */
float nov_ai_calc_odds(float self_strength,
                       float ally_strength,
                       float hostile_strength);

/*
 * PE courage flee only (docs/re/ai-and-npcs.md): armor/max < courage.
 * `odds` is accepted for API stability / future PE export; not used for the
 * flee decision until PE names odds→FLEE constants.
 *
 * PE: FUN_00402e50 — close, PE retreats on shields, not armor.
 */
int nov_ai_should_flee(float armor, float max_armor, float courage, float odds);

/*
 * Heading error deg in [-180,180] toward target point.
 *
 * PE: none — helper over FUN_0043b670's bearing.
 */
float nov_npc_heading_err(const nov_npc *n, float tx, float ty);

/*
 * Index of the nearest HOSTILE non-escort NPC to (x,y), or -1.
 * `exclude_index` drops one slot from the search — an NPC asking about its own
 * surroundings passes its slot; the player passes -1, since the player flies
 * outside the NPC pool and so has no slot to exclude.
 *
 * PE: FUN_00462bd0 — close, the nearest-ship scan narrowed to hostiles.
 */
int nov_traffic_nearest_hostile_at(const nov_traffic *t,
                                   float x,
                                   float y,
                                   int exclude_index,
                                   float *out_dist);

/*
 * Index of the nearest targetable NPC to (x,y) whatever its allegiance, or
 * -1. This is what hailing wants: the PE hails the player's current target,
 * which may be a friendly trader asking to be paid, or the player's own
 * escort awaiting orders. Cloaked ships stay untargetable.
 *
 * PE: FUN_00462bd0 — close, the same scan without the hostile filter.
 */
int nov_traffic_nearest_ship_at(const nov_traffic *t,
                                float x,
                                float y,
                                int exclude_index,
                                float *out_dist);

/*
 * Index of the nearest HOSTILE non-escort NPC to NPC `self_index`, or -1.
 *
 * PE: none — wrapper that reads the ship's own position.
 */
int nov_traffic_nearest_hostile(const nov_traffic *t,
                                int self_index,
                                float *out_dist);

/*
 * Player target selection, PE-faithful (docs/re/keys.md).
 *
 * Cycle from `cur` (pass -1 for "none selected") to the next targetable
 * slot, wrapping; returns -1 only when nothing at all qualifies. The PE
 * skips the player's own fighters and escorts unless ctrl is held, which
 * is `include_escorts`; shift reverses the walk, which is `backward`.
 *
 * PE: FUN_00461bd0 — close, PE stops at the top slot instead of wrapping
 * (FUN_00461f60 is its backward twin).
 */
int nov_traffic_target_cycle(const nov_traffic *t,
                             int cur,
                             int include_escorts,
                             int backward);

/*
 * Nearest targetable NPC to (x,y), or -1. `include_disabled` is the PE's
 * alt modifier: without it a disabled ship is skipped, with it a
 * derelict can be selected so it can be boarded.
 *
 * PE: FUN_00462bd0 — match; PE keeps the include-disabled variant as a
 * second function (FUN_00462850).
 */
/*
 * Plain R (any = 0) takes the nearest HOSTILE ship; Alt (any = 1)
 * takes the nearest anything — disabled included, which is how a
 * derelict gets boarded — except ships still emerging from hyperspace.
 */
int nov_traffic_target_nearest(const nov_traffic *t,
                               float x,
                               float y,
                               int any,
                               float *out_dist);

/*
 * Whether a stored target index still refers to a live ship. Slots are
 * reused, so this must be checked every frame that the selection is
 * used; a cloaked or disabled target stays valid, only death clears it.
 *
 * PE: none — slot-reuse guard; PE clears ship+0x70 explicitly.
 */
int nov_traffic_target_valid(const nov_traffic *t, int index);

/*
 * Player-team shots vs NPCs: pilot combat pool + escort (role=1) pools.
 * Wingmen fire NOV_TEAM_PLAYER (docs/re/escorts.md); both must damage hostiles.
 *
 * PE: none — PE has one shot pool and needs no such sweep.
 */
int nov_traffic_apply_hits(nov_traffic *t,
                           nov_combat *player_combat,
                           const nov_store *store,
                           nov_player_vitals *player,
                           float player_x,
                           float player_y);

/*
 * Enemy shots vs player vitals. Returns 1 if player was destroyed this frame.
 * player_max_speed: effective speed cap for the PE post-knockback |v| clamp
 * (GetMaxSpeed incl. player ×1.5 and afterburn ×1.8; 0 = no clamp).
 */
/*
 * Apply one combatant's live enemy shots to the player; 1 if the player
 * died. Used for NPC ships and for stellars, which can mount a weapon of
 * their own (Bible spöb Weapon).
 *
 * PE: FUN_00435830 [HandleShot] — close, the hit pass aimed at the player.
 */
int nov_traffic_apply_combat_hits_player(nov_traffic *t,
                                         nov_combat *c,
                                         const nov_npc *owner,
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
                                         const nov_store *store);

/*
 * PE: none — fans the per-NPC pools at the player.
 */
int nov_traffic_apply_hits_player(nov_traffic *t,
                                  nov_player_vitals *player,
                                  float player_x,
                                  float player_y,
                                  float *player_vx,
                                  float *player_vy,
                                  float player_mass_tons,
                                  float player_max_speed,
                                  const nov_store *store);

/*
 * PE disable: armor/max < 0.33 (or 0.10 if ship Flags 0x0010).
 * Bible: crew 0 cannot be boarded.
 *
 * PE: FUN_004687b0 — close, PE also uses the outfit flag and escort state.
 */
int nov_npc_is_disabled(const nov_npc *n);

/*
 * S7 boarding (docs/re/boarding.md, FUN_00482940 DLOG 1011).
 * Nearest disabled, boardable NPC in range. Returns index or -1.
 *
 * PE: FUN_00462850 — close, PE's include-disabled target scan.
 */
int nov_traffic_find_boardable(const nov_traffic *t,
                               float player_x,
                               float player_y,
                               float range);

/*
 * Board attempt. capture_boost 0–100 adds to capture chance (marines MVP).
 * Returns: 0 fail, 1 capture (caller hires escort), 2 plunder (credits in *out_loot).
 * Uses PE-style odds from strength/crew when available; seed for tests.
 *
 * PE: FUN_00484230 — subset, the odds and the loot roll.
 */
int nov_traffic_board_attempt(nov_traffic *t,
                              int npc_index,
                              int player_crew,
                              int player_strength,
                              unsigned seed,
                              int *out_loot);

/*
 * Remove NPC after board outcome (capture/plunder/fail).
 *
 * TODO(RE): PE's ship-slot release — the counterpart to FUN_004254b0,
 * which claims a slot by setting ship+0xb8 — has not been located.
 */
void nov_traffic_despawn(nov_traffic *t, int index);

#ifdef __cplusplus
}
#endif

#endif /* NOV_TRAFFIC_H */
