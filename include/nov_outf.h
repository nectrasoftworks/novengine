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
    /* CE strings: Availability test @0x2e, OnPurchase set @0x12e, OnSell @0x22e */
    char availability[256];
    char on_purchase[256];
    char on_sell[256];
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
#define NOV_OUTF_FLAG_SELL_ANYWHERE 0x0800 /* sellable regardless of tech */
#define NOV_OUTF_FLAG_PRICE_X_SHIP 0x0200 /* cost *= ship mass field */
#define NOV_OUTF_FLAG_MASS_X_SHIP  0x0400 /* mass *= ship*0.01 */

int nov_outf_parse(nov_outf *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Outfit description dësc id = 3000 + (outf_id - 128). */
nov_i16 nov_outf_desc_id(nov_i16 outf_id);

/* PE FUN_0046e910: unit price with optional ship mass scale. */
nov_i32 nov_outf_price(const nov_outf *item, nov_i16 ship_mass_field);

/* PE FUN_0046e950: mass tons with optional proportional scale. */
int nov_outf_mass_tons(const nov_outf *item, nov_i16 ship_mass_field);

/*
 * A cloaking device's ModVal is nibble-packed, and TWO different PE
 * functions read TWO different nibbles out of it:
 *
 *   (ModVal >> 4) & 0xf   FUN_00464db0, verified at 00464df9
 *   (ModVal >> 8) & 0xf   FUN_00465090
 *
 * The second is the one that drains fuel. HandleShip calls FUN_00465090
 * at 0043428f, refuses to cloak when the ship has less fuel than it
 * returns, and otherwise subtracts it scaled by 0.0333 per frame. Our
 * own notes had the >>4 nibble labelled "fuel drain"; that is the other
 * one, and what it feeds is still open — see docs/re/MISSING-RUNTIME.md.
 *
 * PE: FUN_00465090 / FUN_00464db0 — match, one nibble each.
 */
int nov_outf_cloak_fuel_drain(nov_i16 mod_val);
int nov_outf_cloak_nibble_lo(nov_i16 mod_val);

#ifdef __cplusplus
}
#endif

#endif /* NOV_OUTF_H */
