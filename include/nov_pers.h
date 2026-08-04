#ifndef NOV_PERS_H
#define NOV_PERS_H

#include "nov_store.h"
#include "nov_types.h"

struct nov_govt_table;
struct nov_bits;
struct nov_ship_class;

#ifdef __cplusplus
extern "C" {
#endif

/*
 * përs (special ship) resource — clean-room port of the loader block
 * in FUN_004bd3c0 (PE table DAT_005912d4, stride 0x794).
 *
 * The disk record, in the Bible's own order and confirmed against all
 * 516 CE përs. Four weapon slots, not the eight the Bible lists, and
 * Credits is a long:
 *
 *   +0x00 LinkSyst   +0x02 Govt      +0x04 AIType   +0x06 Aggress
 *   +0x08 Coward     +0x0a ShipType  +0x0c WeapType x4
 *   +0x14 WeapCount x4               +0x1c AmmoLoad x4
 *   +0x24 Credits (long)             +0x28 ShieldMod
 *   +0x2a HailPict   +0x2c CommQuote +0x2e HailQuote
 *   +0x30 LinkMission (id, < 0x80 → none)            +0x32 Flags
 *   +0x34 ActiveOn (255-byte control-bit test)
 *
 * Two of these had been labelled from the PE's memory offsets rather
 * than the disk record and were wrong: +0x2a is HailPict, not the
 * government, and +0x28 is ShieldMod, not aggression. The data settles
 * it — every one of the 516 records has a legal government at +0x02
 * (−1 or 128..383) and only three do at +0x2a.
 *
 * ShipType is valid 0x80..0x37f (else cleared), rebased by −0x80 and
 * checked against the shïp table ("refers to nonexistent ship type").
 */

/*
 * The përs table the PE walks: 0x3ff entries from resource id 128, and
 * the draw in FUN_004235c0 is over all of them whether they exist or
 * not — which is exactly why a person is rare.
 */
enum { NOV_PERS_FIRST_ID = 128, NOV_PERS_TABLE = 0x3ff };

/* One bit per table slot, for the retired set the pilot file carries. */
#define NOV_PERS_RETIRED_BYTES ((NOV_PERS_TABLE + 7) / 8)


/* Has this pilot finished with this person? `set` may be NULL. */
int nov_pers_is_retired(const nov_u8 *set, nov_i16 id);
void nov_pers_retire(nov_u8 *set, nov_i16 id);

/* Bible/PE përs Flags (mem +0x14), verified at their use sites. */
#define NOV_PERS_FLAG_NO_HAIL_MISN 0x0200u /* skip the hail mission offer */
#define NOV_PERS_FLAG_DISABLE_AFTER 0x0100u /* clear the përs once used */
#define NOV_PERS_FLAG_HYPER_AFTER 0x0800u   /* it jumps out after talking */
#define NOV_PERS_FLAG_SHIP_SWAP 0x0040u     /* mission may swap its ship */

typedef struct nov_pers {
    nov_i16 id;
    char    name[256];
    /*
     * LinkSyst, disk +0x00: where this person can be met. -1 anywhere, a
     * system id 128..2175, or one of the government bands 10000 / 15000
     * / 20000 / 25000 — which name a government by INDEX, so the band
     * offset is the government id minus 128, exactly as flët's LinkSyst
     * does it.
     */
    nov_i16 link_syst;
    nov_i16 ship_type;    /* shïp id, or −1 */
    nov_i16 govt;         /* government id, or −1 */
    nov_i16 ai_type;      /* 1 wimpy trader, 2 brave, 3 warship, 4 interceptor */
    nov_i16 coward;       /* % shields at which they run */
    /*
     * The loadout deltas, disk +0x0c / +0x14 / +0x1c. These are ADDED to
     * whatever the hull already carries — the Bible is explicit that a
     * standard weapon can be taken away again by naming it here with the
     * negative of its standard count.
     */
    nov_i16 weap_type[4];
    nov_i16 weap_count[4];
    nov_i16 ammo_load[4];
    nov_i32 credits;      /* carried, ±25% */
    nov_i16 shield_mod;   /* % of stock; below zero is invincible */
    nov_i16 comm_quote;   /* index into STR# 7100 */
    nov_i16 hail_quote;   /* index into STR# 7101 */
    nov_i16 link_mission; /* mïsn id offered when hailed, or −1 */
    /* ActiveOn, disk +0x34: a control-bit test, blank when unused. */
    char    active_on[256];
    /*
     * Boarding loot (Bible), past ActiveOn at disk +0x134/+0x136/+0x138:
     * GrantClass names the ItemClass of outfit handed over (one at
     * random if several share it), GrantProb the percent chance of any
     * grant, GrantCount the maximum (the actual number is
     * GrantCount/2..GrantCount).
     */
    nov_i16 grant_class;
    nov_i16 grant_prob;
    nov_i16 grant_count;
    nov_u16 flags;
    nov_i16 aggression;
} nov_pers;

int nov_pers_parse(nov_pers *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Load përs by resource id. */
int nov_pers_load(nov_pers *out, const nov_store *store, nov_i16 id);
/*
 * Fold a person's loadout deltas into the hull they are flying.
 *
 * Each named weapon's count is added to the matching mount, a weapon the
 * hull does not carry takes a free mount, and a mount driven to zero or
 * below is emptied — which is how the Bible says a standard weapon is
 * removed. Ammunition is set rather than added, being a load rather than
 * a delta.
 *
 * PE: FUN_004235c0 — close, its two 256-slot adds over the class
 * defaults; ours works on the four disk slots directly because the
 * engine keeps no rebased-by-weapon-id array.
 */
void nov_pers_apply_weapons(struct nov_ship_class *cls, const nov_pers *p);


/*
 * May this person be met in this system?
 *
 * LinkSyst's bands name a government the same way flët's LinkSyst does:
 * by index, so the band offset plus 128 is the government id. Getting it
 * wrong here would mean the whole cast of the game turning up in the
 * wrong half of the galaxy, or nowhere.
 *
 * PE: Bible përs LinkSyst — match; the same four bands flët uses.
 */
int nov_pers_link_ok(const nov_pers *p,
                     nov_i16 syst_id,
                     nov_i16 syst_govt,
                     const struct nov_govt_table *govts);

/*
 * Choose somebody to meet in this system, or -1 for nobody.
 *
 * FUN_004235c0 builds a candidate flag per përs, strikes out anyone
 * whose kind is already flying here, and then — this is the part worth
 * knowing — picks a UNIFORM RANDOM INDEX OVER THE WHOLE TABLE and places
 * that person only if the index happens to be a candidate. It is a
 * rejection sample, not a choice among candidates, so the chance of
 * meeting anybody at all is (candidates / table size) per call and a
 * rare person stays rare no matter how few rivals they have.
 *
 * `present` lists the përs ids already flying here, so the same person —
 * and anyone sharing their kind — is not placed twice. `rnd` takes an
 * exclusive bound.
 *
 * PE: FUN_004235c0 — close, its eligibility chain and its rejection
 * sample; the PE's two extra enable bytes (+0x622, +0x623) and the
 * same-kind test on the memory record's +0x624 / +0x78a are not
 * reproduced, so the kind test here is by përs id alone.
 */
nov_i16 nov_pers_pick(const nov_store *store,
                      nov_i16 syst_id,
                      nov_i16 syst_govt,
                      const struct nov_govt_table *govts,
                      const struct nov_bits *bits,
                      const nov_u8 *retired,
                      const nov_i16 *present,
                      int present_count,
                      int (*rnd)(int));

/*
 * Does hailing this përs offer its mission? PE (00454910): the përs
 * must have a LinkMission and must NOT carry flag 0x0200.
 *
 * PE: FUN_00454910 — subset, the LinkMission + flag 0x0200 gate.
 */
int nov_pers_offers_mission(const nov_pers *p);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PERS_H */
