#ifndef NOV_OUTF_H
#define NOV_OUTF_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Subset of oütf fields for the outfit shop. */
typedef struct nov_outf {
    nov_i16 id;
    char    name[256];
    nov_i16 disp_weight;
    nov_i16 mass;
    nov_i16 tech_level;
    nov_i16 mod_type; /* primary ModType (Bible) */
    nov_i16 mod_val;
    nov_i16 max; /* max installable */
    /*
     * Bible BuyRandom: "the percent chance that an item of this type will
     * be available for purchase on a given day, from 1-100. Values less
     * than 1 or greater than 100 are interpreted as 100." Disk +0x3f0,
     * clamped 0..100 by the loader.
     */
    nov_i16 buy_random;
    nov_i16 flags; /* disk Flags; PE runtime +0x16 uses same bit meanings */
    nov_i32 cost;
    /*
     * ModType2-4 / ModVal2-4 (disk +0x12/+0x16/+0x1a and +0x14/+0x18/
     * +0x1c → PE runtime +0x06..+0x0a / +0x0e..+0x12). The availability
     * predicate 00491950 and the stats rebuild scan all four slots.
     */
    nov_i16 mod_type2[3];
    nov_i16 mod_val2[3];
    /*
     * The two Contribute and two Require u32 halves (disk +0x1e/+0x22
     * and +0x26/+0x2a → PE runtime +0x368/+0x36c and +0x370/+0x374).
     * [0] is the disk-first half; the check is per-half:
     * (require[i] & contribute[i]) == require[i] (PE FUN_0046cd80).
     * In stock data half [1] bit 0 is the universal ship contribution
     * and the licence bits live in half [0].
     */
    nov_u32 contribute[2];
    nov_u32 require[2];
    /*
     * CE strings, each a 255-byte field: Availability test @0x2e,
     * OnPurchase set @0x12d, OnSell @0x22c (PE runtime +0x6a/+0x169/
     * +0x268, loader 004bd3c0 @004bf5c2..004bf628). Records 361/362
     * carry expressions shifted one byte late on disk; the PE reads
     * them as empty and so do we.
     */
    char availability[256];
    char on_purchase[256];
    char on_sell[256];
    /*
     * Display names, 64-byte C-string fields (PE loader copies 0x3f
     * bytes each): ShortName @0x32b is the shop's own label, LCName
     * @0x36b and LCPlural @0x3ab are the lower-case singular and plural
     * the player-info screen writes ("a light blaster", "two light
     * blasters"). Bible: outfits sharing a non-empty LCName are listed
     * together as one type — the PE computes that grouping at load
     * (004c0bb2 compares each LCName against every earlier one and
     * stores the match in runtime +0x20), so it is string equality on
     * this field, not a stored id.
     */
    char short_name[64];
    char lc_name[64];
    char lc_plural[64];
    nov_i16 item_class; /* disk +0x3ec → PE runtime +0x18 */
    nov_u16 scan_mask;  /* disk +0x3ee → PE runtime +0x28 */
    /*
     * Bible RequireGovt (disk +0x3f2 → PE runtime +0x22): where the
     * Require bits apply. −1 everywhere; 128–383 only on that govt's or
     * an ally's stellars; 1128–1383 also independents; 2128–2383
     * anywhere except that govt/allies; 3128–3383 anywhere except that
     * govt/allies/independents. The loader forces any other value
     * (stock data uses 127 and 0 as fillers) to −1; so does the parser.
     */
    nov_i16 require_govt;
} nov_outf;

/* Bible ModType values we apply in-engine. */
enum {
    NOV_MOD_WEAPON = 1,
    NOV_MOD_CARGO = 2,
    NOV_MOD_AMMO = 3,
    NOV_MOD_SHIELD = 4,
    NOV_MOD_SHIELD_RECH = 5,
    NOV_MOD_ARMOR = 6,
    NOV_MOD_ACCEL = 7,
    NOV_MOD_SPEED = 8,
    NOV_MOD_TURN = 9,
    NOV_MOD_FUEL = 12,
    NOV_MOD_DENSITY_SCAN = 13, /* fat radar blips for Mass>=100 (0045d600) */
    NOV_MOD_IFF = 14,          /* colorized radar (PlayerHasIFF 004654b0) */
    /* ModVal nibble-packed cloak params (GetCloakFuelDrain 00464db0). */
    NOV_MOD_CLOAK = 17,
    /* Ramscoop: adds 1/ModVal fuel units per 30 Hz frame (00463b30). */
    NOV_MOD_RAMSCOOP = 18,
    /*
     * Auto-refueller. The Bible's ModType table says 19 is "ignored", but
     * FUN_004250f0 scans every owned outfit for ModType 0x13 on landing and
     * tops the tank up at 1 cr per unit (capped by the player's credits).
     * The binary wins.
     */
    /*
     * Hyperspace distance mod: widens or narrows the no-jump zone whose
     * standard radius is 1000 px (Bible line 3805; PE JumpRadiusSq
     * 00465610 sums ModVal * count over every owned outfit of this type).
     */
    NOV_MOD_JUMP_DIST = 23,
    NOV_MOD_AUTOREFUEL = 19,
    /*
     * Fast jumping: skips the brake-and-align phase of a hyperspace
     * departure. PE HasFastJump 0046d080 tests shipclass flags2 0x20 or
     * this ModType (0x25); Bible line 3897 agrees.
     */
    NOV_MOD_FAST_JUMP = 37,
    /*
     * Bible ModType 41 "gravity resistance": exempts the player's ship
     * from stellar Gravity. PE StellarGravityStep's per-ship predicate
     * (0046e120) scans the player's outfits for it and caches the answer.
     */
    /*
     * The rest of the Bible's ModType table, named so nothing is silently
     * unrecognised. Those marked "ignored" the Bible itself documents as
     * having no ModVal.
     */
    NOV_MOD_ESCAPE_POD = 11,      /* ignored; survive destruction */
    NOV_MOD_MAP = 16,             /* ModVal = jumps of the galaxy revealed */
    NOV_MOD_AUTOEJECT = 20,       /* ignored; needs an escape pod */
    NOV_MOD_CLEAN_RECORD = 21,    /* govt id to clear, or -1 for all */
    NOV_MOD_HYPER_SPEED = 22,     /* +/- days per jump, floor 1 */
    NOV_MOD_INTERFERENCE = 24,    /* subtract from system Interference */
    NOV_MOD_IGNORED_26 = 26,
    NOV_MOD_RAISE_MAX = 27,       /* ModVal = another outfit whose Max rises */
    NOV_MOD_MURK = 28,            /* +/- the system's murkiness */
    NOV_MOD_CLOAK_SCAN = 30,      /* 0x1 radar, 0x2 on screen */
    NOV_MOD_MINING_SCOOP = 31,
    NOV_MOD_MULTI_JUMP = 32,      /* extra jumps per hyperspace entry */
    /*
     * Paint job: ModVal is a 15-bit RGB the PE unpacks into the player
     * tint globals at purchase (00427770 → DAT_00733b4a/4c/4e). Like a
     * map or a record cleaner it is consumed, never inventoried.
     */
    NOV_MOD_PAINT = 43,
    NOV_MOD_JAM1 = 33,            /* jamming types 1-4 */
    NOV_MOD_JAM2 = 34,
    NOV_MOD_JAM3 = 35,
    NOV_MOD_JAM4 = 36,
    NOV_MOD_INERTIAL_DAMP = 38,   /* makes the ship inertialess */
    NOV_MOD_ION_DISSIPATE = 39,   /* 100 = 1 ion point per 1/30 s */
    NOV_MOD_ION_ABSORB = 40,      /* extra ionization capacity */
    NOV_MOD_REINF_INHIBIT = 44,   /* govt class barred from reinforcing */
    NOV_MOD_MAX_GUNS = 45,
    NOV_MOD_MAX_TURRETS = 46,
    NOV_MOD_BOMB = 47,            /* destroys the player; ModVal = dësc */
    NOV_MOD_IFF_SCRAMBLE = 48,    /* govt class fooled into friendliness */
    NOV_MOD_REPAIR_SYS = 49,      /* occasionally repairs while disabled */
    NOV_MOD_NONLETHAL_BOMB = 50,  /* ModVal = bööm shown when it blows */
    NOV_MOD_GRAVITY_RESIST = 41,
    /* Bible ModType 42 "resist deadly stellars" (spöb Flags2 0x0100). */
    NOV_MOD_DEADLY_RESIST = 42,
    /* Armor recharge booster: ModVal/1000 per frame (004638e0). */
    NOV_MOD_ARMOR_RECH = 29,
    /* ModVal marines added to the boarding crew (PE FUN_00484230 uses 0x19). */
    NOV_MOD_MARINES = 25,
    /* ModVal = fuel units/sec while burning (Bible; PE GetAfterburnerFuelRate
     * 0046e060 = ModVal * 1/30 per tick). docs/re/afterburner.md */
    NOV_MOD_AFTERBURNER = 15
};

/* PE outfit flags (runtime +0x16 / disk Flags) — GHIDRA-BIBLE §12.4 */
#define NOV_OUTF_FLAG_GUN          0x0001
#define NOV_OUTF_FLAG_TURRET       0x0002
#define NOV_OUTF_FLAG_PERSISTENT   0x0004 /* stays with you across ships */
#define NOV_OUTF_FLAG_CANT_SELL    0x0008 /* Bible: "can't be sold" */
/*
 * Bible 0x0020: persistent when a mission's set expression changes the
 * player's ship. Ordinary persistence across a purchase or a capture is
 * still 0x0004.
 */
#define NOV_OUTF_FLAG_PERSIST_MISN 0x0020
#define NOV_OUTF_FLAG_SELL_ANYWHERE 0x0800 /* sellable regardless of tech */
#define NOV_OUTF_FLAG_PRICE_X_SHIP 0x0200 /* cost *= ship mass field */
#define NOV_OUTF_FLAG_MASS_X_SHIP  0x0400 /* mass *= ship*0.01 */
/*
 * Shelf-visibility gates the PE's list builder (0046a220) honors:
 * 0x0100 the Require bits hide the row; 0x1000 hide later rows with
 * this DispWeight; 0x4000 the Availability expression hides the row
 * (without it a false test still shows the item — just unbuyable).
 */
#define NOV_OUTF_FLAG_REQUIRE_HIDES 0x0100
#define NOV_OUTF_FLAG_DISP_DEDUP    0x1000
#define NOV_OUTF_FLAG_AVAIL_HIDES   0x4000

int nov_outf_parse(nov_outf *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Outfit description dësc id = 3000 + (outf_id - 128). */
nov_i16 nov_outf_desc_id(nov_i16 outf_id);

/*
 * First mod slot (primary, then 2-4) of the given ModType; PE scan order.
 * Returns 1 and writes the slot's ModVal, or returns 0.
 */
int nov_outf_find_mod(const nov_outf *item, nov_i16 mod_type, nov_i16 *val_out);

/* PE FUN_0046e910: unit price with optional ship mass scale. */
nov_i32 nov_outf_price(const nov_outf *item, nov_i16 ship_mass_field);

/* PE FUN_0046e950: mass tons with optional proportional scale. */
int nov_outf_mass_tons(const nov_outf *item, nov_i16 ship_mass_field);

/*
 * A cloaking device's ModVal is nibble-packed, and TWO different PE
 * functions read TWO different nibbles out of it:
 *
 *   (ModVal >> 4) & 0xf   FUN_00464db0 — units of FUEL per second
 *   (ModVal >> 8) & 0xf   FUN_00465090 — units of SHIELD per second
 *
 * Which way round they go was an open question in our notes, and it is
 * settled at HandleShip 00434260: the first value is subtracted from the
 * ship's fuel at +0x38, and FUN_00465090's return is compared against
 * and subtracted from the ship's SHIELDS at +0x54 — a ship with fewer
 * shields than the drain simply cannot cloak. Both are scaled by the
 * double 1/30 at 0x00575470 and the frame delta, so the nibble is the
 * number of units per second, which is exactly how the Bible lays the
 * bits out: 0x0010 one unit of fuel per second through 0x0080 eight,
 * and 0x0100 one unit of shield per second through 0x0800 eight.
 *
 * PE: FUN_00465090 / FUN_00464db0 — match, one nibble each.
 */
/*
 * The rest of the ModType 17 ModVal, which in CE is the whole character
 * of a cloaking device: not one of the six stock cloaks uses the fuel
 * nibble, and every one of them sets at least one of these.
 *
 *   Fed Cloaking Device      0x000e  radar, drop shields, off on damage
 *   Rebel Cloaking Device    0x0006  radar, drop shields
 *   Wraith Cloaking Device   0x0002  radar
 *   Cloaking Organ (8/s)     0x080b  fade fast, radar, off on damage
 *   Cloaking Organ (4/s)     0x0409  fade fast, off on damage
 */
#define NOV_CLOAK_FADE_FAST    0x0001u
#define NOV_CLOAK_ON_RADAR     0x0002u
#define NOV_CLOAK_DROP_SHIELDS 0x0004u
#define NOV_CLOAK_OFF_ON_HIT   0x0008u
#define NOV_CLOAK_AREA         0x1000u

int nov_outf_cloak_fuel_drain(nov_i16 mod_val);
int nov_outf_cloak_shield_drain(nov_i16 mod_val);

#ifdef __cplusplus
}
#endif

#endif /* NOV_OUTF_H */
