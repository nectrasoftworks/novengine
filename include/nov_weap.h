#ifndef NOV_WEAP_H
#define NOV_WEAP_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct nov_store;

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
    /*
     * Bible Seeker, disk +0x1e — "flags that control how a guided weapon
     * (Guidance = 1) behaves, as well as some misc flags for other weapon
     * types". A word of its own, immediately after Flags, and nothing to
     * do with it: CE uses only 0x0001, 0x0002 and 0x0008 here, which is
     * exactly the documented set.
     */
    nov_u16 seeker;
    /*
     * Bible Decay, disk +0x22: "remove one point of mass & energy damage
     * every time this number of frames goes by". -1 or 0 is ignored.
     * Twenty-four CE weapons decay, the railguns and the Polaron torpedo
     * family among them.
     */
    nov_i16 decay;
    /*
     * Bible Durability, disk +0x68 → PE weapon record +0x6e: "for guided
     * weapons, this is how many point defense hits a shot from this
     * weapon can take before it is destroyed. Set to 0 for weapons that
     * are immediately destroyed by any PD hits." Eight CE weapons set
     * it, from the IR Missile's 4 up to the Raven Rocket's 55, so point
     * defence in the stock game is a war of attrition against the bigger
     * munitions rather than a one-hit answer to all of them.
     */
    nov_i16 durability;
    /*
     * Submunitions, disk +0x3e..+0x44. The offsets were located from the
     * shipped data rather than the Bible's field order: at 0x3e the
     * Polaron Multi-Torp. reads as 5 x weap 148 "Polaron Torp." with a
     * 45-degree spread, and Nanites read as 1 x themselves — both real,
     * and no other candidate offset decoded to anything sane.
     *
     * SubTheta's sign chooses the pattern (PE FUN_00420d30):
     *   > 0  each submunition gets heading + uniform in [-theta, +theta]
     *   < 0  an evenly-spaced fan, |theta| degrees between neighbours,
     *        centred on the parent's heading
     *   = 0  all straight ahead
     * SubLimit caps recursive splits; <= 0 means uncapped, which with a
     * self-referencing SubType (Nanites) is a shot that never dies.
     */
    nov_i16 sub_count; /* +0x3e; 0 = no submunitions */
    nov_i16 sub_type;  /* +0x40; weap id, -1 none */
    nov_i16 sub_theta; /* +0x42; degrees, sign picks the pattern */
    nov_i16 sub_limit; /* +0x44; recursion cap, <= 0 uncapped */
    /*
     * Burst fire, disk +0x5a / +0x5c: BurstCount shots leave at the
     * normal Reload cadence, then the weapon waits BurstReload before
     * the next burst. Nonzero on nine shipped weapons (both chainguns
     * among them); zero means an ordinary continuous gun.
     */
    nov_i16 burst_count;  /* +0x5a */
    nov_i16 burst_reload; /* +0x5c */
    /*
     * Bible wëap Flags2, disk +0x48 (PE loader maps it to runtime +0x22).
     * Only the bits the engine acts on are named.
     */
    nov_u16 flags2;
    /*
     * Bible Ionization: "the amount of ionization energy to add to the
     * ship that gets hit by this weapon. When a ship is ionized it becomes
     * nearly immobilized until the ionization charge dissipates."
     * Disk +0x4a (PE loader maps it to runtime +0x6a).
     */
    nov_i16 ionization;
    /*
     * Bible JamVuln1-4: "the weapon's vulnerability to the four different
     * types of jamming, from 0 to 100%. Ignored if the weapon is not a
     * guided weapon." Disk +0x5e, each clamped to 0..100 by the loader.
     * CE makes the mapping plain: the IR, Radar, Gravimetric and EW
     * missiles are 100% vulnerable to types 1-4 respectively.
     */
    nov_i16 jam_vuln[4];
    /*
     * Lightning beams (Bible LiDensity / LiAmplitude, disk +0x6e / +0x70).
     * LiDensity is "the number of zig-zags the beam will make per 100
     * pixels"; zero means a normal straight beam. The PE loader forces a
     * lightning beam to have no corona, a BeamWidth of at least 1 and an
     * amplitude of at least 1.
     */
    nov_i16 li_density;
    nov_i16 li_amplitude;
    /*
     * Bible MaxAmmo (disk +0x6c → PE weap record +0x1e, loader
     * 004bfe14): "the maximum amount of ammo per each instance of this
     * weapon" — the cap is MaxAmmo × installed launcher count
     * (IsOutfitAtMax 004656a0). 0 or −1 means the oütf resource's Max
     * field governs instead.
     */
    /*
     * Guided turn rate, disk +0x6a: the loader stores it x 0.1 at PE
     * weap+0x58 (the double at 0x00575e58), degrees per frame. It
     * steers the homing arc and the confused-seeker swerve.
     */
    nov_i16 turn_rate;
    nov_i16 max_ammo;
    /*
     * Bible ExitType (disk +0x58 → PE weap mem+0x6c, range-checked
     * −1 < v < 4 in the shot spawner 0041fd30): which shän exit point
     * class this weapon fires from — −1 ship centre, 0 Gun, 1 Turret,
     * 2 Guided, 3 Beam.
     */
    nov_i16 exit_type;
    /*
     * Beam fields (Bible BeamLength / BeamWidth / Falloff / BeamColor /
     * CoronaColor). Disk offsets verified across all 16 CE beam weapons:
     * lengths 100–400, widths 1–3, falloff 0 (lightning) or 2–16, and colours
     * that match the real game (BioRelay red, Solar Lance yellow, Ion cyan).
     */
    nov_i16 beam_length; /* +0x30 */
    nov_i16 beam_width;  /* +0x32 (radius; 0 = corona only) */
    nov_i16 falloff;     /* +0x34 */
    nov_u32 beam_color;  /* +0x36, 00RRGGBB */
    nov_u32 corona_color; /* +0x3a, 00RRGGBB */
    /*
     * How far a shot travels, in pixels — the loader-derived field the
     * PE keeps at weap+0x5c and point defence ranges from. The parser
     * seeds it from this weapon alone; nov_weap_travel_px with a store
     * folds in the submunition chain the way the PE loader does.
     */
    float   travel_px;
} nov_weap;

/* Bible wëap Flags 0x0020: weapon passes through shields (PE ApplyShotDamage
 * 004192d0 param_11 — mass damage straight to armor, energy skipped). */
/*
 * Bible wëap Flags, all sixteen. The ones that change a fight are used
 * below; the graphic and smoke bits are named so nobody has to go back
 * to the Bible to find out what a hex constant meant.
 */
#define NOV_WEAP_FLAG_SPIN          0x0001u /* spin the graphic continuously */
#define NOV_WEAP_FLAG_SECOND_TRIG   0x0002u /* fired by the secondary trigger */
#define NOV_WEAP_FLAG_ANIM_FIRST    0x0004u /* cycling: always start on frame 0 */
#define NOV_WEAP_FLAG_SKIP_FAST     0x0008u /* guided: don't fire at turn > 3 */
#define NOV_WEAP_FLAG_LOOP_SOUND    0x0010u /* sound loops instead of retriggering */
#define NOV_WEAP_FLAG_PASS_SHIELDS 0x0020u
#define NOV_WEAP_FLAG_SIMULTANEOUS  0x0040u /* a whole bank fires at once */
#define NOV_WEAP_FLAG_NO_PD         0x0080u /* point defence can't target it */
/*
 * "Weapon's blast doesn't hurt the player". The PE reads it only when
 * the firer is the player and the blast is sweeping over the firer:
 * NPCs are never caught by their own blast, whatever this bit says.
 */
#define NOV_WEAP_FLAG_BLAST_SPARES_PLAYER 0x0100u
#define NOV_WEAP_FLAG_SMOKE_SMALL   0x0200u
#define NOV_WEAP_FLAG_SMOKE_BIG     0x0400u
#define NOV_WEAP_FLAG_SMOKE_LONG    0x0800u
#define NOV_WEAP_FLAG_BLIND_FRONT   0x1000u /* turret blind spot, front */
#define NOV_WEAP_FLAG_BLIND_SIDES   0x2000u
#define NOV_WEAP_FLAG_BLIND_REAR    0x4000u
#define NOV_WEAP_FLAG_DETONATE_END  0x8000u /* flak: burst at end of lifespan */

int nov_weap_parse(nov_weap *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/*
 * Continuous units @ NOV_TICK_HZ (include nov_ship.h for that constant).
 *
 * PE: FUN_004bd3c0 — close, the loader's own scaling, in seconds.
 */
float nov_weap_speed_cs(const nov_weap *w);
float nov_weap_lifetime_s(const nov_weap *w);
float nov_weap_reload_s(const nov_weap *w);

/*
 * The PE loader's weap+0x5c pass (004bd3c0, after every wëap is read):
 * for Guidance -1/1/4/6/7/8/9, Lifetime × Speed/100 accumulated along
 * the SubType chain — a link that names itself adds Lifetime × SubLimit
 * × Speed/100 once more and stops — so a shot that splits reaches as
 * far as the whole chain does. Guidance 0/3/10 take BeamLength, and
 * everything else (freefall bombs, fighter bays) is zero. With a NULL
 * store only the first link is counted. The walk is capped at 256
 * links; the PE would spin forever on cyclic data, stock data has none.
 */
float nov_weap_travel_px(const struct nov_store *store, const nov_weap *w);

/*
 * Bible: Graphic 0–255 → spin resources 3000–3255.
 * Spin holds rleD id at +0 (see stock CE weapon spins).
 */
#define NOV_WEAP_SPIN_BASE 3000

int nov_weap_is_projectile(const nov_weap *w);

/*
 * Bible Guidance modes (wëap Guidance @+0x08). Verified against the Bible
 * table; PE HandleShot dispatches turret/beam/point-defence off these.
 */
enum {
    NOV_GUIDE_UNGUIDED = -1,
    NOV_GUIDE_BEAM = 0,
    NOV_GUIDE_HOMING = 1,
    NOV_GUIDE_TURRET_BEAM = 3,
    NOV_GUIDE_TURRET = 4,
    NOV_GUIDE_BOMB = 5,        /* launched at 80% of ship velocity */
    NOV_GUIDE_ROCKET = 6,      /* straight ahead, accelerates */
    NOV_GUIDE_FRONT_TURRET = 7,/* ±45° off the nose */
    NOV_GUIDE_REAR_TURRET = 8, /* ±45° off the tail */
    NOV_GUIDE_PD_TURRET = 9,   /* point defence */
    NOV_GUIDE_PD_BEAM = 10,
    NOV_GUIDE_FIGHTER_BAY = 99 /* AmmoType is a ship class id */
};

/* Freefall bombs inherit 80% of the launching ship's velocity (Bible). */
#define NOV_WEAP_BOMB_VEL_FRAC 0.8f
/* Quadrant turrets are limited to ±45° (Bible modes 7 and 8). */
#define NOV_WEAP_QUADRANT_DEG 45.0f

int nov_weap_is_beam(const nov_weap *w);
/*
 * Any mode that can aim independently of the hull's facing.
 *
 * PE: Bible wëap Guidance 3/4/7/8/9/10 — match.
 */
int nov_weap_is_turret(const nov_weap *w);
/*
 * Modes 9/10: fire themselves at incoming missiles and nearby ships.
 *
 * PE: Bible wëap Guidance 9/10 — match.
 */
int nov_weap_is_point_defense(const nov_weap *w);

/*
 * Is this weapon fired by the second trigger?
 *
 * Bible wëap Flags 0x0002, "Weapon fired by second trigger", and the
 * manual's account of what that means at the stick: "pressing the primary
 * trigger key will fire all primary weapons at once", while secondary
 * weapons "have to be selected individually by pressing the weapon
 * selection button". Every stock missile, torpedo and bomb sets it; no
 * stock gun, turret or beam does.
 *
 * PE: Bible wëap Flags 0x0002 — match.
 */
int nov_weap_is_secondary(const nov_weap *w);

/*
 * How much damage a shot has shed in `age_s` seconds of flight, for a
 * weapon whose Decay is `decay_frames`.
 *
 * Bible Decay: "-1 or 0 ignored; 1 and up: remove one point of mass &
 * energy damage every time this number of frames goes by (1 frame =
 * 1/30 sec.)". The same figure comes off both damage numbers at impact
 * (FUN_00437780's shot +0x32 subtraction), and the PE clamps each at
 * zero rather than letting a long shot heal anybody.
 *
 * The period is Decay + 1 frames. HandleShot adds the frame delta to an
 * accumulator, fires when the accumulator is strictly greater than
 * Decay, and only then resets it, so the frame that trips it is one past
 * the count. The Bible rounds that off; the code does not.
 *
 * PE: HandleShot 00435830 — match, its Decay accumulator.
 */
int nov_weap_decay_loss(int decay_frames, float age_s);

/*
 * What one shot takes off an asteroid's health.
 *
 * Two PE paths disagree about which damage figure, and both are here
 * because both are the PE. A projectile (FUN_00436ff0) subtracts the
 * weapon record's +4, which is EnergyDamage; a beam (FUN_0042f270)
 * subtracts +2, which is MassDamage. Flags2 0x8000 multiplies whichever
 * one applies by ten — the Bible calls that bit "x10 mass damage to
 * asteroids", which is what it means but not, on the projectile path,
 * what it does.
 *
 * PE: FUN_00436ff0 / FUN_0042f270 — match.
 */
int nov_weap_asteroid_damage(int mass_damage,
                             int energy_damage,
                             unsigned flags2,
                             int is_beam);

/*
 * Is a turret's target sitting in a blind spot, so the shot is refused?
 *
 * The PE cuts the circle into three sectors by the absolute angle
 * between the hull's heading and the bearing to the target: front below
 * 46 degrees, sides below 136, rear at 136 and above. Each sector has
 * its own bit, and the weapon's Flags and the hull's shïp Flags are ORed
 * — either one blinds the turret there.
 *
 * Only the full turret modes reach this (Guidance 3 and 4); the
 * quadrant turrets have their own +/-45 test and everything else fires
 * along the hull.
 *
 * PE: FUN_0046b360 — match.
 */
int nov_weap_turret_blind(unsigned weap_flags,
                          unsigned ship_flags,
                          float hull_heading_deg,
                          float target_bearing_deg);

/*
 * Bible Flags2 0x0400: "weapon is a planet-type weapon, and can only hit
 * planet-type ships or destroyable stellars". PE 00437e20 tests this
 * before letting a shot touch a stellar's Strength — CE ships no such
 * weapon, so in the shipping scenario no stellar can be shot down.
 */
/* Bible wëap Flags2 0x0020: don't launch submunitions when the shot expires. */
/* Bible wëap Flags2 0x1000: "weapon can disable but not destroy". */
#define NOV_WEAP2_DISABLE_ONLY 0x1000u
/* Bible wëap Flags2 0x4000: "weapon can be fired while cloaked". */
#define NOV_WEAP2_FIRE_CLOAKED 0x4000u
/* Bible wëap Flags2 0x8000: "weapon does x10 mass damage to asteroids". */
#define NOV_WEAP2_ASTEROID_X10 0x8000u
#define NOV_WEAP2_NO_SUB_EXPIRE 0x0020u
#define NOV_WEAP2_PLANET_TYPE  0x0400u
/*
 * Bible Flags2 0x0800: the next-secondary cycle offers this weapon only
 * when the fire predicate FUN_00468990 says it could fire right now, so
 * an empty launcher drops off the W key instead of being selected dry.
 */
#define NOV_WEAP2_SELECT_FIREABLE 0x0800u
/* "Weapon can disable but not destroy." */
#define NOV_WEAP2_DISABLE_ONLY 0x1000u
/* "Weapon does x10 mass damage to asteroids." */
#define NOV_WEAP2_X10_ASTEROID 0x8000u

int nov_weap_is_planet_type(const nov_weap *w);

/* Bible Seeker flags — the guided-weapon behaviour bits. */
#define NOV_SEEK_PASS_ASTEROIDS  0x0001u
#define NOV_SEEK_DECOY_ASTEROIDS 0x0002u
#define NOV_SEEK_CONFUSED_INTERF 0x0008u /* confused by sensor interference */
#define NOV_SEEK_TURN_AWAY_JAM   0x0010u /* turns away if jammed */
#define NOV_SEEK_NO_FIRE_IONIZED 0x0020u /* can't fire if ship is ionized */
#define NOV_SEEK_LOSE_LOCK_ANGLE 0x4000u
#define NOV_SEEK_ATTACK_PARENT   0x8000u /* may attack parent ship if jammed */

/*
 * 1 when this weapon actually seeks a target (Bible: guided weapons).
 *
 * PE: Bible wëap Guidance 1 — match.
 */
int nov_weap_is_guided(const nov_weap *w);

/*
 * Ionization delivered by a blast at squared distance `dist2` from the
 * centre, for a weapon whose BlastRadius is `blast_radius`.
 *
 * The falloff is linear in the SQUARED ratio, not in distance:
 *
 *     ion = base * (1 - dist2 / radius2)
 *
 * which falls off far more sharply near the rim than a linear-in-distance
 * ramp would. Beyond the radius it is zero, and exactly at the centre the
 * PE skips the scaling entirely rather than multiplying by one.
 *
 * The test is circular — dist2 against radius squared. Note that this is
 * the ionization curve only: the mass and energy damage a blast deals is
 * flat inside the square box its caller tests, with no falloff at all.
 *
 * PE: FUN_0046f3f0 — match.
 */
int nov_weap_blast_ion(int base, float dist2, int blast_radius);

/*
 * May a shot of `w` split at expiry, given how many splits led to it?
 * `depth` is 0 for a shot fired from a gun and parent+1 for each
 * generation of submunition.
 *
 * PE: FUN_00420d30 — subset, its entry guards: SubType set, SubCount
 * positive, and the depth check `limit > 0 && depth >= limit` refusing.
 */
int nov_weap_sub_allowed(const nov_weap *w, int depth);

/*
 * Heading for submunition `index` of `count`, in degrees.
 *
 * `rnd` takes an exclusive upper bound; it is only consulted for a
 * positive theta. The result is wrapped into [0, 360) exactly as the PE
 * wraps it — one conditional add and one conditional subtract, so an
 * input already in range passes through untouched.
 *
 * PE: FUN_00420d30 — subset, the heading arithmetic on runtime +0x7e.
 */
float nov_weap_sub_heading(float parent_heading,
                           int theta,
                           int index,
                           int count,
                           int (*rnd)(int));

/*
 * The snd resource a weapon fires with. Bible wëap Sound: "-1 silent but
 * deadly; 0-63 play this sound (snd ID 200-263)" — the field is an index
 * into that block, not a resource id. Returns -1 for silence.
 *
 * PE: Bible wëap Sound — match.
 */
nov_i16 nov_weap_sound_id(const nov_weap *w);
int nov_weap_is_fighter_bay(const nov_weap *w);

/*
 * Aim for one shot, in degrees (0 = up, CW+).
 *   full turrets (4, 3, 9, 10) → straight at the target
 *   front/rear quadrant (7, 8) → target clamped to ±45° of nose/tail,
 *       falling back to that facing when there is no target
 *   everything else            → the hull's heading
 * has_target = 0 uses the hull heading (or tail for mode 8).
 *
 * PE: Bible wëap Guidance — match.
 */
float nov_weap_aim_deg(const nov_weap *w,
                       float ship_heading_deg,
                       float target_bearing_deg,
                       int has_target);

/* Bible AmmoType semantics. */
typedef enum nov_weap_ammo_kind {
    NOV_AMMO_UNLIMITED = 0,
    NOV_AMMO_FROM_WEAPON = 1, /* draws from weapon id 128 + AmmoType */
    NOV_AMMO_SUICIDE = 2,     /* -999: firing destroys the ship */
    NOV_AMMO_FUEL = 3         /* <= -1000: abs(AmmoType+1000)/10 fuel/shot */
} nov_weap_ammo_kind;

int nov_weap_ammo_kind_of(const nov_weap *w);
/*
 * Weapon id supplying ammo (NOV_AMMO_FROM_WEAPON only), else -1.
 *
 * PE: Bible wëap AmmoType — match.
 */
nov_i16 nov_weap_ammo_source(const nov_weap *w);
/*
 * Fuel units per shot ×10 (NOV_AMMO_FUEL only): -1005 → 5 tenths.
 *
 * PE: Bible wëap AmmoType — match.
 */
int nov_weap_ammo_fuel_tenths(const nov_weap *w);

#ifdef __cplusplus
}
#endif

#endif /* NOV_WEAP_H */
