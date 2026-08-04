#ifndef NOV_PORT_H
#define NOV_PORT_H

#include "nov_outf.h"
#include "nov_pers.h"
#include "nov_weap.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_bits.h"
#include "nov_store.h"
#include "nov_govt.h"
#include "nov_junk.h"
#include "nov_rank.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    /*
     * One slot per oütf id. The PE keeps a 512-entry owned-count table
     * (DAT_005993b4) and builds its shop list over the same range, so
     * anything smaller is a cap the PE does not have: at 64 inventory
     * slots a player deep enough into a campaign simply could not own
     * another kind of outfit.
     */
    NOV_PORT_MAX_OUTFITS = 512,
    NOV_PORT_MAX_SHIPS = 48,
    NOV_PORT_INV_MAX = 512
};

typedef struct nov_port_outfit_list {
    nov_outf items[NOV_PORT_MAX_OUTFITS];
    int      count;
    int      selected;
} nov_port_outfit_list;

typedef struct nov_port_ship_list {
    nov_ship_class items[NOV_PORT_MAX_SHIPS];
    int            count;
    int            selected;
} nov_port_ship_list;

/* Owned outfit stack (id + count + last unit price for trade-in/sell). */
typedef struct nov_inv_slot {
    nov_i16 id;
    nov_i16 count;
    nov_i32 unit_price; /* price paid / catalog unit (PE trade-in uses 50%) */
} nov_inv_slot;

typedef struct nov_pilot {
    int         credits;
    nov_inv_slot inv[NOV_PORT_INV_MAX];
    int         inv_count;
    int         free_mass; /* remaining expansion space */
    /* Six standard commodities (PE player +0x7a..); tons. */
    int         cargo[6];
    /*
     * jünk holdings by record slot (id − 128); tons. The PE keeps these
     * at +0x22 of the runtime jünk table and persists them in the pilot
     * file; pilot state lives on the pilot here. GetCargoUsed counts
     * them (FUN_0046a5d0's second loop).
     */
    nov_i16     junk[NOV_JUNK_MAX];
    /*
     * Tons of mission cargo aboard — the sum of every live mission's own
     * quantity, which the PE keeps in the mission runtime (+0x14) and
     * never mixes into the six commodity holds. GetCargoUsed adds it in
     * (FUN_0046a5d0's first loop) so the hold fills, but nothing else
     * can reach it: the trade centre cannot sell it, one mission cannot
     * spend another's tonnage, and a police scan finds only the slot
     * whose ScanMask matched. nov_misn_sync_cargo keeps it true.
     */
    int         misn_cargo;
    /*
     * Set when the player is destroyed. The manual: a strict pilot who
     * dies "is truly dead", while an ordinary one reopens the file and
     * resumes from the last save. Neither respawns, so nothing clears
     * this except starting over.
     */
    int         dead;
    /*
     * Per-spöb defense-fleet survivors (PE spöb runtime +0x466, persisted
     * in the pilot file): −1 means untouched — the authored DefCount
     * governs — and a demand's wave launches write the thinned count
     * here so it survives leaving the system. While the stellar is
     * dominated the day tick regrows it at 1/450 per day (00466cb0).
     * Indexed by spöb id − 128.
     */
    nov_i16     def_left[0x800];
    /*
     * Galaxy-wide stellar life state, mirroring the PE's global spöb
     * table so a set-expression (Yxxx/Uxxx) can reach a world outside
     * the loaded system: 0 = no record (authored state governs), -2 =
     * known alive (overrides Flags2 START_DEAD), -1 = destroyed and
     * never coming back, and a positive value is destroyed with that
     * many day-ticks to regeneration. Indexed by spöb id - 128.
     */
    nov_i16     spob_dead[0x800];
    /*
     * Per-system reinforcement regeneration countdown in DAYS (PE sÿst
     * runtime +0xc4, decremented by the day tick 00466cb0). A call sets
     * it to the system's ReinfIntrval; the fleet cannot be called again
     * until it reaches zero. Persists across visits. Indexed by sÿst
     * id − 128; zero = available.
     */
    nov_i16     reinf_days[0x800];
    int         cargo_cap; /* abs(ship.cargo) holds */
    /* Control bits (S5; PE pilot bit table MVP). */
    nov_bits    bits; /* control bits S5 */
    /*
     * Bible legal record (current system MVP) + combat rating (kills).
     * Used by mïsn AvailRecord / AvailRating (Nova Bible).
     * Legal: signed; positive = good standing, negative = criminal.
     * Combat rating: PE kill/strength sum; Appendix I thresholds for labels.
     */
    int         legal;
    int         combat_rating;
    /*
     * PE DAT_00735444: the running sum of the Strength of everything the
     * player has killed. Hostiles scale the threat they assign the player
     * by it, so it is a lifetime figure and belongs with the pilot rather
     * than with whichever system's traffic happens to be loaded.
     */
    int         rating_points;
    /*
     * PE RadarDraw 0045d600: colorized blips only with an IFF outfit
     * (ModType 14, PlayerHasIFF 004654b0); density scanner (ModType 13)
     * fattens blips of ships with Mass >= 100. Cached by rebuild.
     */
    int         has_iff;
    int         has_density;
    int         has_autorefuel; /* outfit ModType 19, FUN_004250f0 */
    int         has_fastjump;   /* outfit ModType 37, HasFastJump 0046d080 */
    int         has_grav_resist;   /* ModType 41, gravity resistance */
    int         has_deadly_resist; /* ModType 42, resist deadly stellars */
    /*
     * The rest of the Bible's outfit modifiers, gathered as the inventory
     * is walked. Presence flags for the ones the Bible marks "ignored"
     * (they have no ModVal), sums for the ones that scale.
     */
    int         has_escape_pod;    /* 11 */
    int         has_autoeject;     /* 20 */
    int         has_mining_scoop;  /* 31 */
    int         has_repair_sys;    /* 49 */
    int         has_inertial_damp; /* 38 */
    /*
     * ModType 17, the cloaking device. The ModVal is kept whole because
     * both of its nibbles matter — fuel per second and shields per
     * second — and the Bible's other bits (faster fading, visible on
     * radar, drops shields on activation, deactivates on damage, area
     * cloak) live in the same word.
     */
    int         cloak_mod_val;
    /*
     * The people this pilot has finished with. A përs carrying Flags
     * 0x0100 retires once its LinkMission is accepted, and this is what
     * keeps it retired across a reload.
     */
    nov_u8      pers_retired[NOV_PERS_RETIRED_BYTES];
    int         map_jumps;         /* 16: jumps of galaxy revealed */
    int         hyper_speed_mod;   /* 22: +/- days per jump */
    int         interference_mod;  /* 24 */
    int         marines;           /* 25: positive ModVals — strength */
    /*
     * ModType 25 with a NEGATIVE ModVal: its magnitude goes straight
     * onto the finished capture percentage, after the division — a
     * flat bonus, not a scaled one (PE BoardScan FUN_00484230).
     */
    int         marines_flat;
    int         murk_mod;          /* 28 */
    int         cloak_scan;        /* 30: bit 0 radar, bit 1 on screen */
    int         multi_jump;        /* 32: extra jumps per entry */
    int         jam[4];            /* 33-36 */
    int         ion_dissipate;     /* 39 */
    int         ion_capacity;      /* 40 */
    int         max_gun_mod;       /* 45 */
    int         max_tur_mod;       /* 46 */
    /*
     * Bombs (PE FUN_0046d4b0 sets the kind at every stats rebuild, and
     * FUN_0044b120 runs the fuse). `bomb_kind` is 1 for a lethal ModType
     * 47 aboard, 2 for a nonlethal ModType 50, 0 for neither; the fuse
     * restarts from zero whenever the loadout is rebuilt, which is why
     * carrying a plot bomb between refits is survivable.
     */
    int         bomb_kind;
    nov_i16     bomb_outf;         /* the outfit carrying it, or -1 */
    nov_i16     bomb_desc;         /* 47: dësc to show, or -1 */
    nov_i16     nonlethal_boom;    /* 50: bööm to show, or -1 */
    nov_i16     reinf_inhibit;     /* 44: govt class, or -1 */
    nov_i16     iff_scramble;      /* 48: govt class, or -1 */
    /*
     * PE NewPilot 00489d70 / dialog 0048a7e0: pilot + ship names (random
     * defaults STR# 128), gender char 'm'/'f' → DAT_00734c1c (drives {G}
     * dësc strings), strict play → DAT_00596d2f (disables player bonuses).
     */
    char        name[64];
    char        ship_name[64];
    int         gender; /* 1 male (default), 0 female */
    int         strict; /* 1 = strict play */
    int         dominated_any; /* 1 if player has dominated ≥1 stellar */
    nov_i16     dominated_spob; /* last dominated spob id, or 0 */
    /*
     * Per-stellar visited flags (pilot file +0xdece). Landing fees are
     * charged only on the first visit (TryLandOrDock 00457580). The
     * runtime spöb byte +0x46 is the DOMINATED flag, not this — the
     * trade spread and the defense regrowth both read it as such.
     */
    unsigned char visited[(0x800 + 7) / 8];
    /*
     * Per-stellar domination. PE keeps a byte per spöb (2048 of them in the
     * pilot file); we pack them the same way as `visited`. Domination gives
     * free fuel, no landing fee, landing clearance regardless of your
     * record, and a better trade spread, so it has to be per-stellar rather
     * than "the last one you took".
     */
    unsigned char dominated[(0x800 + 7) / 8];
} nov_pilot;

/*
 * Fuel units the Recharge button buys, given the current tank and purse.
 * PE spaceport dialog 00491f30:
 *   deficit = round(GetMaxFuel(ship)) - round(ship fuel)
 *   if the stellar is not dominated: bought = min(deficit, credits),
 *                                    credits -= bought
 *   otherwise:                       bought = deficit, free
 * so the price is exactly 1 credit per unit and partial fills are allowed.
 * Returns the units to add; the caller deducts `dominated ? 0 : result`.
 *
 * PE: FUN_00491f30 [SpaceportDialog] — match, its Recharge branch.
 */
int nov_port_refuel_units(int fuel, int max_fuel, int credits, int dominated);

/* Visited-stellar flags by spöb id (id − 128 indexes the table). */
int nov_pilot_spob_visited(const nov_pilot *p, nov_i16 spob_id);

int nov_pilot_spob_dominated(const nov_pilot *p, nov_i16 spob_id);
void nov_pilot_spob_set_dominated(nov_pilot *p, nov_i16 spob_id, int on);
/* Any stellar at all (Bible MisnAvail AvailRecord -32001). */
int nov_pilot_dominates_any(const nov_pilot *p);
void nov_pilot_spob_mark_visited(nov_pilot *p, nov_i16 spob_id);

/*
 * The persistent defense-fleet record by spöb id: survivors left, or −1
 * when the authored DefCount still governs (PE spöb +0x466).
 */
nov_i16 nov_pilot_def_left(const nov_pilot *p, nov_i16 spob_id);
nov_i16 nov_pilot_spob_dead(const nov_pilot *p, nov_i16 spob_id);
void nov_pilot_set_spob_dead(nov_pilot *p, nov_i16 spob_id, nov_i16 state);
void nov_pilot_set_def_left(nov_pilot *p, nov_i16 spob_id, nov_i16 left);

/* Total cargo tons aboard (PE FUN_0046a5d0 subset: six commodities). */
int nov_pilot_cargo_used(const nov_pilot *p);
int nov_pilot_cargo_free(const nov_pilot *p);

/*
 * The trade center's free hold: the player's capacity plus what the
 * freighter escorts carry (nov_escort_cargo_capacity), the total
 * clamped at 32000 as FUN_00469760 clamps it, minus the cargo aboard.
 */
int nov_pilot_cargo_free_fleet(const nov_pilot *p, int escort_cap);

void nov_pilot_init(nov_pilot *p, const nov_ship_class *cls, int start_credits);

/*
 * The daily shop stock. The PE rerolls rnd(100)+1 per oütf and per shïp
 * (buy and hire separately) at every day boundary (00466cb0) and stocks
 * an item while its BuyRandom is at least the roll — so stock is
 * galaxy-uniform for the day, not per-stellar. Owning an outfit zeroes
 * its roll: an owned item never leaves the shelf.
 */
void nov_port_day_rolls(void);
void nov_port_reset_rolls(void);
int nov_port_outf_in_stock(nov_i16 outf_id, int buy_random, int owned);
int nov_port_ship_in_stock(nov_i16 ship_id, int buy_random);
int nov_port_ship_for_hire(nov_i16 ship_id, int hire_random);
/*
 * Bible BuyRandom, shared by shïp and oütf: the percent chance an item is
 * on sale on a given day. The roll has to be stable for that day at that
 * stellar — walking out of the outfitter and back in must not reshuffle
 * the stock — so it is a hash of the day, the stellar and the item
 * rather than a live RNG draw.
 *
 * An oütf value below 1 or above 100 means "always" (Bible); a shïp
 * BuyRandom of 0 means the hull is never offered, so callers pass that
 * through unchanged.
 *
 * TODO(RE): PE gates stock on a pair of runtime counters rather than a
 * roll — see nov_port_buy_available in nov_port.c.
 */
int nov_port_buy_available(int buy_random, int day, nov_i16 spob_id,
                           nov_i16 item_id);


/*
 * A hull available to hire as an escort at this stellar today. Bible
 * shïp HireRandom: "the percent chance that a ship of this type will be
 * available for hire on a given day", rolled the same stable way as
 * BuyRandom, and limited to what the stellar's tech level reaches.
 * Returns a raw shïp id, or -1 when nobody is recruiting.
 *
 * PE: FUN_00469e90 [BuildShipyardList] — subset, its hire mode.
 */
nov_i16 nov_port_pick_hireable(const nov_store *store, const nov_spob *spob);

int nov_pilot_owned(const nov_pilot *p, nov_i16 outf_id);

/*
 * Bible ModType 27 "increase maximum": "the ID number of another outfit
 * item (call it B) whose maximum value is to be increased. Item B's
 * standard maximum will be multiplied by the number of items the player
 * has that have a ModType of 27 and point to B."
 *
 * Returns the effective Max for `outf_id`, which is `base_max` times the
 * count of such outfits, or `base_max` when there are none. CE authors no
 * ModType 27, so this only ever fires for a plug-in.
 *
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — subset, its ModType-27 term.
 */
int nov_pilot_effective_max(const nov_pilot *p,
                            const nov_store *store,
                            nov_i16 outf_id,
                            int base_max);

/*
 * Afterburner fuel rate in units/sec: ModVal of the first owned ModType-15
 * outfit (PE PlayerHasAfterburner 00464760 + GetAfterburnerFuelRate 0046e060;
 * rate on disk is units/sec, PE stores ModVal/30 per tick). 0 = no burner.
 *
 * PE: FUN_0046e060 [GetAfterburnerFuelRate] — close, units per second.
 */
int nov_pilot_afterburn_rate(const nov_pilot *p, const nov_store *store);

/*
 * Summed outfit ModType 23 contribution to the no-jump radius, which the
 * PE adds to the standard 1000 px (JumpRadiusSq 00465610). May be negative;
 * the caller floors the total radius at zero.
 *
 * PE: FUN_00465610 [JumpRadiusSq] — subset, the ModType sum only.
 */
/*
 * Which way of seeing a cloaked ship is being asked about. The PE passes
 * these as the second argument to FUN_004652a0 and — note the crossover —
 * maps kind 0 onto ModVal bit 0x2 and kind 1 onto bit 0x1, so the caller's
 * numbering is the reverse of the bit numbering. Getting that backwards
 * gives a scanner that works everywhere except where it should.
 */
enum {
    NOV_PE_CLOAKSEE_SCREEN = 0, /* ModVal bit 0x2: drawn in the world */
    NOV_PE_CLOAKSEE_RADAR = 1   /* ModVal bit 0x1: a blip on the radar */
};

/*
 * A third ModType 30 capability, bit 0x8, with its own PE function
 * (FUN_0046ca60) rather than a `kind` argument. Two things distinguish
 * it: the PE asks only for the player — it returns false immediately for
 * a ship with a non-zero owner field — and it caches the answer in
 * DAT_007356c0 across frames instead of rescanning the outfits.
 *
 * Its readers are UpdatePlayer and two draw helpers (FUN_00461bd0,
 * FUN_00461f60), so it gates something the player sees rather than
 * something the simulation does. Exactly what is not yet traced.
 *
 * PE: FUN_0046ca60 — match, the bit and the player-only restriction; the
 * cache is an optimisation we do not need, since ours is already a
 * precomputed OR.
 */
#define NOV_PE_CLOAKSCAN_BIT3 0x8

struct nov_ship_class;
int nov_pilot_cloak_scan_bit3(const nov_pilot *p,
                              int is_player,
                              const struct nov_ship_class *cls,
                              const struct nov_store *store);

/*
 * Combat-rating name index for a rating-point total. STR# 138 entry
 * (index + 1) is the wording: 0 "No Ability" through 10 "Frightening".
 *
 * The ladder is a run of independent > tests, each overwriting the last
 * — the same shape as the legal-status ladder — with rungs at 1, 100,
 * 200, 400, 800, 1600, 3200, 6400, 12800 and 25600 points. Zero (or
 * below) is "No Ability"; one kill of anything is already "Little
 * Ability".
 *
 * PE: FUN_00469030 — match, the thresholds on DAT_00735444.
 */
int nov_pilot_rating_index(int rating_points);

/*
 * Write a money figure the way the game does, into `out` (>= 24 bytes).
 * Returns `out`.
 *
 * Three bands, and the third is the one that shows: under a thousand it
 * is a plain number; under a million it is thousands-separated, "123,456";
 * at a million and above it becomes "2.29M" — millions, a point, exactly
 * two hundredths taken by integer division (so it truncates, never
 * rounds), and an M. The separators are single-character Pascal strings
 * in the binary at 0x0056c7f8 (","), 0x0056c7fc ("0"), 0x0056c800 (".")
 * and 0x0056c804 ("M").
 *
 * PE: FUN_00465af0 [DrawCredits] — match.
 */
char *nov_fmt_credits(int amount, char *out, size_t out_sz);

/*
 * Can this pilot see cloaked ships, in the sense `kind` asks about?
 *
 * `scanned_marker` is the PE's ship+0xc8d0 == 0x3ff test, which short
 * circuits to true regardless of outfits; pass 0 unless you are modelling
 * that. Everything else comes from the summed ModVal of the pilot's
 * ModType 30 outfits.
 *
 * PE: FUN_004652a0 — match.
 */
int nov_pilot_sees_cloaked(const nov_pilot *p, int kind, int scanned_marker);

int nov_pilot_jump_radius_bonus(const nov_pilot *p, const nov_store *store);

/*
 * Fuel regen in units/sec (PE GetFuelRegen 00463b30, ×30 Hz):
 * class FuelRegen counts when flags 0x0008 (fuel scoop) is set —
 * 30/FuelRegen — plus 30/ModVal per owned ModType-18 ramscoop.
 * 0 = no regeneration.
 *
 * PE: FUN_00463b30 [GetFuelRegen] — close, units per second.
 */
float nov_pilot_fuel_regen_rate(const nov_pilot *p,
                                const nov_store *store,
                                const nov_ship_class *cls);
int nov_pilot_add_outf(nov_pilot *p, nov_i16 outf_id, int n, nov_i32 unit_price);
/* Remove up to n; returns number removed. Fills *out_price with unit_price. */
int nov_pilot_remove_outf(nov_pilot *p, nov_i16 outf_id, int n, nov_i32 *out_price);

/*
 * Build the outfitter list for a spob: tech/bit availability plus the
 * player's inventory, so the two sell-back rules can widen the list:
 * oütf Flags 0x0800 (sellable anywhere) and spöb Flags2 0x0400 (this
 * shop buys any nonpermanent outfit). Both only surface items the
 * player already owns.
 *
 * PE: FUN_0046a220 [BuildOutfitShopList] — close, PE prices in the dialog.
 */
int nov_port_build_outfits_for(nov_port_outfit_list *list,
                               const nov_store *store,
                               const nov_spob *spob,
                               int stats_only,
                               const nov_bits *bits,
                               float price_mult,
                               const nov_pilot *owned,
                               const nov_u32 *contrib);

/*
 * Build shipyard catalog (tech + optional Availability bits).
 * When bits != NULL, blank Availability is true; failed test omits hull
 * (Bible + Flags3 0x0100 spirit; matches outfit list policy).
 *
 * PE: FUN_00469e90 [BuildShipyardList] — close, PE prices in the dialog.
 */
int nov_port_build_ships(nov_port_ship_list *list,
                         const nov_store *store,
                         const nov_spob *spob,
                         const nov_bits *bits,
                         float price_mult,
                         const nov_u32 *contrib,
                         int hire);

/* Apply ModType effects onto ship class + vitals fields. Returns 1 if applied. */
int nov_port_apply_outf(nov_ship_class *cls, const nov_outf *item);

/*
 * Bible MaxGun / MaxTur: a hull only mounts so many fixed guns and turrets,
 * counted from the outfit's WeapFlag bits (NOV_OUTF_FLAG_GUN / _TURRET).
 * Counts what the pilot already owns, so the shop can refuse a purchase.
 * Returns 1 when one more of `item` fits.
 *
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — subset, its mount ceiling.
 */
int nov_pilot_count_weapon_mounts(const nov_pilot *p,
                                  const nov_store *store,
                                  int *out_guns,
                                  int *out_turrets);
int nov_port_weapon_mount_fits(const nov_ship_class *cls,
                               const nov_pilot *p,
                               const nov_store *store,
                               const nov_outf *item);

/*
 * Rounds the pilot holds for a weapon (Bible AmmoType 0..255 draws from
 * weapon id 128+n, whose ammo is carried as the matching outfit). Returns -1
 * for weapons that need no ammo.
 *
 * PE: FUN_00462ec0 [RebuildWeaponAmmo] — close, PE caches the count.
 */
int nov_pilot_ammo_for_weapon(const nov_pilot *p,
                              const nov_store *store,
                              const struct nov_weap *w);

/*
 * Why the outfitter refuses a purchase, in the order the PE's buy
 * predicate (FUN_00491950) tests them. NOV_BUY_OK means buyable.
 */
typedef enum nov_port_buy_verdict {
    NOV_BUY_OK = 0,
    NOV_BUY_BAD_ITEM,     /* no such outfit */
    NOV_BUY_TECH,         /* stellar's TechLevel/SpecialTech don't offer it */
    NOV_BUY_AT_MAX,       /* count ceiling (FUN_004656a0) */
    NOV_BUY_NO_MASS,      /* OutfitMass over the free space */
    NOV_BUY_BAY_FULL,     /* fighter-bay ammo at capacity */
    NOV_BUY_FIXED_HOLD,   /* cargo-reducing mod on a non-expandable hull */
    NOV_BUY_NO_HOLD,      /* cargo-reducing mod without that much free hold */
    NOV_BUY_MAP_DONE,     /* a map was already bought this visit */
    NOV_BUY_RECORD_DONE,  /* the record was already cleaned this visit */
    NOV_BUY_REQUIRE,      /* Require bits unmet where RequireGovt applies */
    NOV_BUY_AVAILABILITY, /* Availability control-bit test false */
    NOV_BUY_NO_CREDITS
} nov_port_buy_verdict;

/*
 * The player's Contribute mask: hull ∪ owned outfits ∪ active ranks.
 *
 * PE: FUN_0046cca0 [GetPlayerContribute] — subset: the PE also ORs the
 * Contribute pair of every ACTIVE CRÖN (+0x40/+0x44 of the 0x350-stride
 * crön runtime at DAT_005914c0); the app layer folds that in at its
 * call sites via nov_cron_contribute.
 */
void nov_port_player_contribute(const nov_store *store,
                                const nov_ship_class *cls,
                                const nov_pilot *pilot,
                                const nov_rank_table *ranks,
                                nov_u32 out[2]);

/*
 * Is the player at this outfit's count ceiling? Returns 1 when one more
 * cannot be carried; `limit_out` (nullable) receives the computed cap.
 *
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — match: ammo capped at the
 * launcher's MaxAmmo × installed launcher count; Max multiplied by the
 * summed count of owned ModType-27 raisers; gun/turret-flagged items
 * capped by hull mounts plus ModType 45/46 (each raiser type counted
 * once, the PE's own quirk).
 */
int nov_port_outfit_at_max(const nov_store *store,
                           const nov_ship_class *cls,
                           const nov_pilot *pilot,
                           const nov_outf *item,
                           int *limit_out);

/*
 * Do this outfit's Require bits apply at this stellar? (Bible
 * RequireGovt; the four govt-range encodings.)
 *
 * PE: FUN_00491950 [OutfitCanBuy] — match, its RequireGovt scoping,
 * including the quirk that only the 1128 ("this govt, allies and
 * independents") encoding exempts independent stellars.
 */
int nov_port_outfit_require_applies(const nov_outf *item,
                                    const nov_spob *spob,
                                    const nov_govt_table *govts);

/*
 * The whole buy predicate: may the player buy this outfit here, now?
 * `price` is the adjusted price the shop is asking. `bought_map_here` /
 * `cleaned_record_here` are the per-visit flags the purchase path sets
 * (PE statics DAT_007d4c08/09, reset when the outfitter opens).
 *
 * PE: FUN_00491950 [OutfitCanBuy] — close. Deviations: the PE's final
 * cash test prices the dialog's *selected* row (DAT_007d4b9e) rather
 * than the row asked about — we price the row asked about; the PE gates
 * the RequireGovt scoping on a global (DAT_007354a9, identity unread)
 * that is set through normal play; and the fighter-bay capacity count
 * adds the player's launched fighters, which the engine does not have
 * yet (FUN_004694a0's deployed-count term).
 */
nov_port_buy_verdict nov_port_outfit_can_buy(const nov_store *store,
                                             const nov_spob *spob,
                                             const nov_ship_class *cls,
                                             const nov_pilot *pilot,
                                             const nov_bits *bits,
                                             const nov_govt_table *govts,
                                             const nov_rank_table *ranks,
                                             const nov_outf *item,
                                             nov_i32 price,
                                             int bought_map_here,
                                             int cleaned_record_here);

/*
 * Why the outfitter refuses a sale, in the order the PE's sell handler
 * (0048ea70 item 4) tests them per unit sold.
 */
typedef enum nov_port_sell_verdict {
    NOV_SELL_OK = 0,
    NOV_SELL_NOT_OWNED,
    NOV_SELL_PERMANENT,     /* oütf Flags 0x0008 */
    NOV_SELL_NO_ROOM,       /* negative-mass item: free space would go < 0 */
    NOV_SELL_RAISED_IN_USE, /* a raise-max target would overflow its cap */
    NOV_SELL_AMMO_LOADED    /* the launcher's ammo would overflow its cap */
} nov_port_sell_verdict;

/*
 * May the player sell `qty` of this outfit? `dep_out` (nullable) gets
 * the id of the blocking dependent — the raised outfit or the loaded
 * ammo type — or −1 when the block has no outfit face (a bay's
 * launched fighters).
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — match, its per-unit sell
 * guards: a negative-mass item needs its granted space still free;
 * a ModType-27 raiser cannot come out while the raised item would
 * exceed (owned_raisers − qty) × Max; a weapon whose MaxAmmo is set
 * cannot come out while the remaining launchers cannot hold the ammo
 * aboard (bays count the player's launched fighters — engine subset,
 * none fly yet).
 */
nov_port_sell_verdict nov_port_outfit_can_sell(const nov_store *store,
                                               const nov_ship_class *cls,
                                               const nov_pilot *pilot,
                                               const nov_outf *item,
                                               int qty,
                                               nov_i16 *dep_out);

/*
 * Spend rounds from the pilot's ammo stack for weapon w (PE decrements
 * the owned ammo outfit as shots fire). Returns rounds actually spent.
 *
 * TODO(RE): the decrement site is not located — see nov_port.c.
 */
int nov_pilot_consume_ammo(nov_pilot *p,
                           const nov_store *store,
                           const struct nov_weap *w,
                           int rounds);

/*
 * Reload the base hull from the store and re-apply every owned outfit
 * (stats + weapon mounts). Fills *out_cls; updates pilot free_mass/cargo_cap.
 *
 * PE: FUN_0046d4b0 [RecomputePlayerOutfitState] — close, PE caches only
 * the flag-like modifiers and rescans for the numbers.
 */
int nov_port_rebuild_ship(nov_ship_class *out_cls,
                          const nov_store *store,
                          nov_i16 ship_id,
                          nov_pilot *pilot);

/* Hull only: round(cost * 0.25) — PE _DAT_005757f0. */
/*
 * Keep only the outfits that follow the player onto a new hull, and
 * drop the rest. Bible oütf Flags 0x0004 is ordinary persistence
 * (buying or capturing a ship); 0x0020 additionally survives a hull
 * swap forced by a mission's set expression, which is what by_mission
 * selects. Returns how many stacks were kept; the caller still has to
 * rebuild the ship stats.
 */
int nov_pilot_keep_persistent(nov_pilot *p,
                              const nov_store *store,
                              int by_mission);

int nov_port_trade_in_value(const nov_ship_class *current);

/*
 * Full trade-in: hull 25% + inventory 50% + stock weapons valued as outfits.
 *
 * PE: FUN_00469100 [TradeInValue] — close, PE re-prices each outfit.
 */
int nov_port_trade_in_full(const nov_ship_class *current,
                           const nov_pilot *pilot,
                           const nov_store *store);

/* Common sell refund: round(unit_price * 0.5) — PE DAT_00575940. */
int nov_port_sell_refund(nov_i32 unit_price);

/* Add stock weapons to pilot inv (for trade-in), valued via matching outf. */
void nov_pilot_seed_stock(nov_pilot *p,
                          const nov_store *store,
                          const nov_ship_class *cls);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PORT_H */
