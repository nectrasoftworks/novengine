#ifndef NOV_SHIP_H
#define NOV_SHIP_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Flight-relevant subset of a shïp resource (big-endian on disk). */
enum { NOV_SHIP_MAX_WEAPONS = 8 };

typedef struct nov_ship_weapon_slot {
    nov_i16 weap_id; /* -1 / 0 = empty */
    nov_i16 count;   /* how many of this weapon mounted */
    nov_i16 ammo;    /* load; -1 = N/A or unlimited */
} nov_ship_weapon_slot;

/*
 * The hull the escape pod puts you in — PE 00451313 writes class index
 * 0x2ff, and CE names ship 895 "Escape Pod".
 */
#define NOV_SHIP_ESCAPE_POD 895

typedef struct nov_ship_class {
    nov_i16 id;
    char    name[256];
    /*
     * Bible SubTitle, disk +0x6e6 (PE loader 004bd3c0 → type record
     * +0xac). Shown under the name on the target display.
     */
    char    subtitle[64];

    nov_i16 cargo;       /* Holds (abs value = tons; negative forbids mass exp) */
    nov_i16 shields;
    nov_i16 accel;       /* 300 ≈ average */
    nov_i16 speed;       /* top speed, 300 ≈ average */
    nov_i16 turn;        /* Maneuver: 10 = 30°/sec */
    nov_i16 fuel;        /* 100 = 1 jump */
    nov_i16 free_mass;
    nov_i16 armor;
    nov_i16 shield_rech;
    nov_i16 armor_rech; /* Bible ArmorRech @disk +0x36 (PE mem +0x54) */
    /*
     * Bible FuelRegen @disk +0x5e (PE mem +0x34): frames per fuel unit.
     * Regen runs for classes with flags 0x0008 (fuel scoop) — and for
     * every NPC regardless (GetFuelRegen 00463b30).
     */
    nov_i16 fuel_regen;
    /*
     * Second flag word (PE mem +0x9ea ← disk +0x62): 0x40 inertialess;
     * NPC auto-cloak policy bits 0x100 (while reloading), 0x200
     * (retreating), 0x400 (hyper phases), 0x800 (traveling), 0x1000
     * (attacking beyond 165 px), 0x2000 (idle) — FUN_00411d00.
     */
    nov_u16 flags2;
    /*
     * Default outfits (PE mem +0x14 ids / +0x24 counts, 8 slots ←
     * disk +0x4e/+0x370 ids, +0x56/+0x378 counts): NPCs derive their
     * afterburner (+0xbd) and cloak (GetCloakFuelDrain) from these.
     */
    nov_i16 default_outf_id[8];
    nov_i16 default_outf_count[8];
    nov_i16 mass;       /* ship Mass @ +0x3e — outfit price/mass scale (PE +0x9ee) */
    nov_i16 max_gun;
    nov_i16 max_tur;
    nov_i16 tech_level;
    nov_i32 cost; /* purchase price */
    /*
     * Bible InherentAI @0x42, the AI a ship flies with as your escort:
     * 1 and 2 are the cargo carriers, 3 and 4 the warships. Missions
     * gate on the pair (Flags 0x2000 / 0x4000). Every CE hull sets it.
     */
    nov_i16 inherent_ai;
    nov_i16 crew;     /* Bible Crew @68; 0 = cannot board/capture */
    nov_i16 strength; /* Bible Strength @70; capture odds weight */
    /*
     * Ionization (Bible). Deionize is "the rate at which this ship type
     * dissipates ionization charge. A value of 100 equals 1 point of ion
     * energy per 1/30th of a second"; IonizeMax is "the amount of ion
     * charge at which a ship of this type will be considered fully
     * ionized". Disk +0x36a / +0x36c, from the PE ship loader, which
     * scales Deionize by 0.01 and floors IonizeMax at 0.
     */
    nov_i16 deionize;
    nov_i16 ionize_max;
    /*
     * Bible Skill @0x60 → PE mem +0x9f8, clamped 1..50: NPC speed
     * variance % (spawn rolls uniform ±V% — FUN_0046b870).
     */
    nov_i16 skill_var;
    nov_u16 flags;    /* Bible Flags @74; 0x0010 = disable at 10% armor */
    /*
     * Bible InherentGovt, disk +0x48, decoded by range exactly as the PE
     * loader does (004bd3c0 → type record +0x9f4 / +0x9f6):
     *   128..383   both attributes and combat govt = v - 128
     *   1128..1383 combat govt only  = v - 1128
     *   2128..2383 attributes govt only = v - 2128
     *   anything else → neither
     * Either being set makes that government's ïntf the player's HUD
     * while flying this hull (gövt Interface).
     */
    nov_i16 inherent_govt;      /* "attributes" govt, -1 unset */
    nov_i16 inherent_combat_govt; /* -1 unset */
    /* CE Availability control-bit test @+108 (255-byte field; blank = true). */
    char availability[256];
    /*
     * AppearOn, disk +0x16b — a SECOND and quite separate control-bit
     * test. Availability gates whether the shipyard will sell you one;
     * AppearOn gates whether the class exists in the universe at all.
     * The PE copies it to class +0x2ea, evaluates it into the byte at
     * +0xa41 (00448514), and reads that byte to zero the class's spawn
     * weight (00426380) and twice more inside the düde ship-type
     * weighting (0046b4fb, 0046b53d).
     *
     * 135 of the 288 shipped classes set it, against 87 for Availability,
     * and the two carry different expressions on the same hull — the Fed
     * Destroyer sells on `b78 & P30` and appears on `!b333`. It gates the
     * whole Rebel navy, every cloaked Polaris variant, and the seven
     * "you already bought one" pirate hulls that test b8888.
     */
    char appear_on[256];
    /* Bible BuyRandom: 0 = never for sale. -1 = unset (treat as 100). */
    /*
     * Bible BuyRandom / HireRandom, disk +0x388 / +0x38a (the PE loader
     * clamps both to 100). BuyRandom is "the percent chance that a ship
     * of this type will be available for purchase on a given day. A
     * BuyRandom of 0 means this ship will never be made available";
     * HireRandom is the same for hiring it as an escort.
     */
    nov_i16 buy_random;
    nov_i16 hire_random;
    /*
     * Shipyard display weight (disk +0x3c → PE +0xa0e): the catalog
     * sorts on it descending, exactly like the outfitter's DispWeight.
     */
    nov_i16 disp_weight;
    /*
     * The extended flag word (disk +0x726 → PE +0x9ec) the shipyard
     * builder 00469e90 gates on: 0x100 Availability applies, 0x200
     * Require applies, 0x4000 later same-DispWeight hulls dedup. Its
     * low bits carry the fighter-bay marks (0x1/0x2) the AI reads.
     */
    nov_u16 shop_flags;
    /*
     * The escort economy (Bible UpgradeTo / EscUpgrdCost / EscSellValue,
     * disk +0x728 / +0x72a / +0x72e → PE type record +0xa22 / +0x64 /
     * +0x68). UpgradeTo is the hull an escort of this class becomes at a
     * shipyard — the PE rebases it to an index and stores −1 when it is
     * under 128, which is the Bible's "0 or −1 means it can't be
     * upgraded". EscSellValue at or below zero means a tenth of the
     * hull's cost (Bible), which is what every stock hull uses.
     */
    nov_i16 upgrade_to;      /* ship id, or -1 */
    nov_i32 upgrade_cost;
    nov_i32 sell_value;      /* <= 0 → cost / 10 */
    /*
     * The hull's Contribute and Require u32 halves (disk +0x64/+0x68 and
     * +0x380/+0x384 → PE type record +0xa30/+0xa34 and +0xa38/+0xa3c,
     * loader 004bd3c0 @004c1e01). Contribute ORs into the player's mask
     * for oütf/mïsn Require checks (FUN_0046cca0); in stock data every
     * buyable hull contributes bit 0 of half [1], which nearly every
     * oütf requires. Require gates the shipyard the same way the oütf
     * pair gates the outfitter.
     */
    nov_u32 contribute[2];
    nov_u32 require[2];
    /*
     * Cargo hold expandability (PE type record byte +0xa40): a negative
     * disk Cargo means a fixed hold — the loader stores the capacity
     * positive and clears the flag (004c19f9/004c4300). The availability
     * predicate 00491950 refuses cargo-reducing outfits (ModType 2,
     * negative ModVal) on such hulls.
     */
    nov_u8  cargo_expandable;

    /* First 4 stock weapons live in the early binary block (EVNEW). */
    nov_ship_weapon_slot weapons[NOV_SHIP_MAX_WEAPONS];
    int                  weapon_count; /* number of non-empty slots among first 4 */
} nov_ship_class;

/* Bible Flags: disable threshold 10% armor instead of 33%. */
#define NOV_SHIP_FLAG_DISAB_10 0x0010
/* Bible Flags: "Show % armor on target display instead of 'Shields Down'". */
#define NOV_SHIP_FLAG_ARMOR_DISP 0x0100
/* Bible Flags: "Don't show armor or shield state on status display". */
#define NOV_SHIP_FLAG_HIDE_STATUS 0x0200
/*
 * Bible shïp Flags: "Ship's turrets have a blind spot to the front /
 * sides / rear". The hull's blind spots and the weapon's own are ORed
 * together — either one refuses the shot (PE FUN_0046b360).
 */
#define NOV_SHIP_FLAG_BLIND_FRONT 0x1000
#define NOV_SHIP_FLAG_BLIND_SIDES 0x2000
#define NOV_SHIP_FLAG_BLIND_REAR  0x4000

/*
 * Bible shïp Flags2 0x0008: "ship can be fired on by point defense
 * systems". 129 CE hulls set it, the Shuttle among them, so a point
 * defence turret is a working anti-ship weapon whenever nothing is
 * incoming — not the missile-only device the name suggests.
 */
#define NOV_SHIP_FLAG2_PD_TARGET 0x0008u

/* Bible shïp Flags2 0x0040: the hull is inherently inertialess. */
#define NOV_SHIP_FLAG2_INERTIALESS 0x0040u

/*
 * Is this ship inertialess right now? Two independent sources, and the
 * PE checks the hull's first:
 *
 *   - the hull carries Flags2 0x0040, which settles it for anyone flying
 *     it, player or NPC;
 *   - otherwise, only the player can become inertialess, by carrying a
 *     ModType 38 inertial dampener. An NPC without the hull flag is never
 *     inertialess however it is outfitted.
 *
 * `is_player` and `has_inertial_damp` describe the pilot; pass 0 for both
 * when asking about an NPC.
 *
 * PE: FUN_0046df70 [IsInertialess] — match. (Ghidra has no function
 * defined at that address; the listing is the source here.)
 */
int nov_ship_inertialess(const nov_ship_class *cls,
                         int is_player,
                         int has_inertial_damp);

/*
 * What an escort of this class sells for: EscSellValue, or a tenth of
 * the hull's cost when the field is unset.
 *
 * PE: FUN_004229d0 [SettleEscortOrders] — match, its EscSellValue read
 * and the Bible's stated default.
 */
nov_i32 nov_ship_escort_sell_value(const nov_ship_class *cls);

/* Armor fraction at which ship is disabled (boardable). */
float nov_ship_disable_armor_frac(const nov_ship_class *cls);

/*
 * Does this class exist in the universe right now?
 *
 * Evaluates AppearOn. The PE caches the answer per class in the byte at
 * +0xa41, recomputed whenever control bits change (00448514), and reads
 * it to zero the class's spawn weight (00426380) and inside the düde
 * ship-type weighting (0046b4fb, 0046b53d). A blank expression is true.
 *
 * NOT YET CONSULTED BY THE SPAWNER — the traffic path has no bits to
 * hand it. Until it is, 135 shipped classes that the original hides
 * behind a story bit can appear for a brand-new pilot.
 *
 * PE: FUN_00448090 @00448514 — subset, the evaluation; the PE caches the
 * result and we would recompute.
 */
struct nov_bits;
int nov_ship_appears(const nov_ship_class *cls, const struct nov_bits *bits);

/* Parse blob from resource.map entry (uses ref name if provided). */
int nov_ship_parse(nov_ship_class *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Shipyard dësc id = 13000 + (ship_id - 128). Bible + PE FUN_004bd3c0. */
nov_i16 nov_ship_desc_id(nov_i16 ship_id);

/* Original sim tick rate used for unit conversion (see docs/re/physics-and-landing.md). */
#define NOV_TICK_HZ 30.0f

/*
 * Convert Bible / on-disk ship fields to continuous-time units.
 *
 * Original (per frame @ ~30 Hz) — Ghidra ship load FUN_004bd3c0:
 *   v_max = speed / 100
 *   a     = accel / 10000
 *   turn  = maneuver * 0.1 °/frame  (= maneuver * 3 °/s)
 *
 * Continuous:
 *   max_speed  → pixels / second   = (speed/100) * NOV_TICK_HZ
 *   accel      → pixels / second²  = (accel/10000) * NOV_TICK_HZ²
 *   turn_rate  → degrees / second  = turn * 3
 *   heading 0° = nose up, clockwise positive
 *
 * See docs/re/GHIDRA-BIBLE.md §5.2.
 */
void nov_ship_motion_params(const nov_ship_class *cls,
                            float *out_max_speed,
                            float *out_accel,
                            float *out_turn_rate);


/*
 * Days a hyperspace jump takes for a hull of this mass. Bible, shïp Mass:
 * "this doesn't affect acceleration or speed at all, but it does affect
 * travel time in hyperspace" —
 *     1-99      1 day per jump
 *     100-199   2 days
 *     200 and up 3 days
 * oütf ModType 22 adjusts the result, which "still can't go below 1
 * day/jump".
 *
 * PE: Bible shïp Mass jump-time table — match.
 */
int nov_ship_jump_days(int mass, int hyper_speed_mod);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SHIP_H */
