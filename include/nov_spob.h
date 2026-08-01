#ifndef NOV_SPOB_H
#define NOV_SPOB_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* flags1 (Bible / PE land path): */
#define NOV_SPOB_CAN_LAND      0x00000001u
#define NOV_SPOB_COMMODITY     0x00000002u
#define NOV_SPOB_OUTFIT        0x00000004u
#define NOV_SPOB_SHIPYARD      0x00000008u
#define NOV_SPOB_STATION       0x00000010u
#define NOV_SPOB_UNINHABITED   0x00000020u
#define NOV_SPOB_BAR           0x00000040u
/* "Can only land here if stellar is destroyed first". */
#define NOV_SPOB_LAND_IF_DEAD  0x00000080u

/* spöb Flags2 (Bible), in the order the Bible lists them: */
#define NOV_SPOB2_FRAME0_BETWEEN 0x0001u /* show frame 0 between frames */
#define NOV_SPOB2_RANDOM_FRAME   0x0002u /* pick the next frame at random */
#define NOV_SPOB2_LOOP_SOUND     0x0010u /* loop the ambient sound */
#define NOV_SPOB2_ALWAYS_DOM     0x0020u /* always dominated */
#define NOV_SPOB2_START_DEAD     0x0040u /* starts the game destroyed */
/*
 * "The stellar's graphic is animated after it's been destroyed and static
 * when it is not destroyed. The normal behavior is the opposite of this."
 */
#define NOV_SPOB2_ANIM_DEAD      0x0080u
#define NOV_SPOB2_DEADLY         0x0100u /* touching it destroys the ship */
#define NOV_SPOB2_WEAP_PROVOKED  0x0200u /* weapon fires only when provoked */
#define NOV_SPOB2_BUYS_ANY       0x0400u /* outfitter buys any nonpermanent */
#define NOV_SPOB2_HYPERGATE      0x1000u
#define NOV_SPOB2_WORMHOLE       0x2000u

/*
 * PE TryLandOrDock 00457580 landing-hail rules (R22): the landing
 * request IS a hail. flags1 0x10 (STATION) picks "docking" over
 * "landing" phrasing for fees/denials; flags1 0x20 (UNINHABITED) means
 * nobody answers — PE arms the 0x2ee response timer, prints STR# 2002
 * idx 0x35 "No response." and lets you land unattended.
 */

/* Bible: "SpecialTech (x8)". Slots 4-8 live at disk 0x444, past OnRegen. */
enum { NOV_SPOB_MAX_SPECIAL_TECH = 8 };

typedef struct nov_spob {
    nov_i16  id;
    char     name[256];
    nov_i16  x_pos;     /* system-local coords; (0,0) = center */
    nov_i16  y_pos;
    nov_i16  graphics;  /* type / spin graphic index 0–255 */
    nov_u32  flags1;
    nov_u16  flags2;
    nov_i16  tribute;
    nov_i16  tech_level;
    nov_i16  special_tech[NOV_SPOB_MAX_SPECIAL_TECH];
    nov_i16  government;
    nov_i16  min_status;
    nov_i16  cust_pic_id; /* landscape PICT, or <128 for none */
    /*
     * Ambient spaceport sound (Bible CustSndID). Below 128 means none.
     * Flags2 0x0010 loops it; otherwise the PE replays it on a timer of
     * 480 + random(480) ticks, i.e. 8-16 s at 60 Hz, and immediately when
     * the landscape is clicked.
     */
    nov_i16  cust_snd_id;
    /*
     * Planetary defence. Bible: DefenseDude is "the ID of the düde
     * resource to use to determine the defense ships' characteristics",
     * -1 for none; DefCount is a plain count below 1001, and above that
     * encodes waves — see nov_spob_def_fleet / nov_spob_def_wave.
     */
    nov_i16  defense_dude; /* raw 128-based düde id, or -1 */
    nov_i16  def_count;    /* raw DefCount as authored */
    /* Animation pacing: ticks per frame, and a multiplier for frame 0. */
    nov_i16  anim_delay;
    nov_i16  frame0_bias;
    /*
     * Bible Gravity: "0 for none, positive for stellars that pull,
     * negative for stellars that push."
     */
    nov_i16  gravity;
    /* Stellar weapon: raw 128-based wëap id, or -1. */
    nov_i16  weapon;
    /*
     * Bible HyperLink1-8: "IDs of the spöb resources of up to eight other
     * hypergates or wormholes to which this hypergate (or wormhole) is
     * connected." Disk +38; -1 for unused. CE leaves these empty on every
     * shipping gate except spöb 514 "Link", which points at wormhole 468 —
     * that lone entry is what pins the offset.
     */
    nov_i16  hyper_links[8];
    /*
     * Destructible-stellar block. Disk offsets come from the PE loader's
     * spöb copy (FUN_004bd3c0 at 004bd6xx), which maps disk +0x23c ->
     * runtime +0x40 and so on; the values check out across all 390 CE
     * stellars (Strength 0..10000, OnDestroy strings present).
     *
     * Bible: Strength is "the amount of combined mass and energy damage
     * this stellar can take from planetary-type weapons before it is
     * destroyed. Set this to 0 or -1 for an invincible stellar."
     */
    nov_i32  strength;    /* disk +0x23c; <= 0 means invincible */
    /*
     * Graphic to show while destroyed. Already resolved at parse time: a
     * DeadType outside 0..255 (which includes the Bible's "-1, don't
     * display a different graphic") becomes `graphics`, so this field is
     * always the type to draw when destroyed.
     */
    nov_i16  dead_type;
    nov_i16  dead_time;   /* disk +0x242; 0 = regen at end of day, -1 never */
    nov_i16  explod_type; /* disk +0x244; -1 none */
    char     on_destroy[256]; /* disk +0x246 */
    char     on_regen[256];   /* disk +0x345 */
    char     on_dominate[256]; /* disk +0x036 */
    char     on_release[256];  /* disk +0x135 */
    /*
     * Landing/docking fee (disk +0x234 → PE mem +0x38): charged once,
     * on landing, and skipped for stellars you have already visited
     * (TryLandOrDock 00457580). Denial strings STR# 2002 0x3d + 0x3e
     * hypergate / 0x3f docking / 0x40 landing.
     */
    nov_i32  land_fee;
} nov_spob;

int nov_spob_parse(nov_spob *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Normal port dock: CanLand, not uninhabited, not hypergate/wormhole. */
int nov_spob_can_land(const nov_spob *s);

/*
 * The same test, plus an equality against Flags1 0x00000080, "can only
 * land here if stellar is destroyed first". Callers that know the
 * stellar's runtime state should use this one.
 *
 * Note it is an equality and not a one-way veto — the flag says which
 * state lands, so an ordinary stellar you have destroyed is as
 * unlandable as an intact land-if-dead one.
 *
 * PE: FUN_0046e3f0 — match.
 */
int nov_spob_can_land_state(const nov_spob *s, int destroyed);

/*
 * The above, and not a hypergate or wormhole. This is what the star
 * map's legal-status panel counts domination with, so holding a gate
 * does not make you a Military Governor.
 *
 * PE: FUN_0046e440 — match.
 */
int nov_spob_is_port_state(const nov_spob *s, int destroyed);

/* Hypergate (flags2) — transit, not outfit port. */
int nov_spob_is_hypergate(const nov_spob *s);
/* Wormhole (flags2) — transit. */
int nov_spob_is_wormhole(const nov_spob *s);
/* Either transit type. */
int nov_spob_is_transit(const nov_spob *s);

/* 1 if item/ship tech is sold here (base tech or exact special-tech match). */
int nov_spob_offers_tech(const nov_spob *s, nov_i16 tech_level);

/*
 * Defence-fleet size. Bible: "If you set this number to be above 1000,
 * ships will be launched in waves. The last number in this field is the
 * number of ships in each wave, and the first 3-4 numbers (minus 1 from
 * the first digit) are the total number of ships in the planet's fleet.
 * For example, a value of 1082 would be four waves of two ships for a
 * total of eight. A value of 2005 would create waves of five ships each,
 * with 100 ships total."
 *
 * The PE loader implements that as:
 *   DefCount < 1001   -> total = DefCount              (one wave, all of it)
 *   DefCount < 10001  -> total = DefCount/10 - 100
 *   otherwise         -> total = DefCount/10 - 1000
 * which is why 1082 gives 108-100 = 8 and 2005 gives 200-100 = 100.
 *
 * Returns 0 or less when the stellar has no defence fleet; the PE tests
 * the remaining count with `< 1` rather than normalising, and five CE
 * stellars do author DefCount as -1.
 *
 * PE: FUN_004bd3c0 — subset, the DefCount decode the loader applies.
 */
nov_i16 nov_spob_def_fleet(const nov_spob *s);

/*
 * Ships launched per wave: the whole remaining fleet when DefCount is a
 * plain count, else its last digit (PE: `DefCount % 10`).
 *
 * PE: Bible spöb DefCount — match.
 */
nov_i16 nov_spob_def_wave(const nov_spob *s);

/* Has a commodity exchange (flags1 0x02); defined in nov_trade.c. */
int nov_spob_has_trade(const nov_spob *s);
int nov_spob_has_outfit(const nov_spob *s);
int nov_spob_has_shipyard(const nov_spob *s);
int nov_spob_has_bar(const nov_spob *s);

/*
 * dësc IDs (Nova Bible + PE FUN_004bd3c0 validation):
 *   landing: spob id (128–2175)
 *   bar:     10000 + (spob_id - 128)  when HasBar
 *
 * PE: Bible dësc landing / bar IDs — match.
 */
nov_i16 nov_spob_landing_desc_id(nov_i16 spob_id);
nov_i16 nov_spob_bar_desc_id(nov_i16 spob_id);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SPOB_H */
