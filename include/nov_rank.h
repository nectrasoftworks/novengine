#ifndef NOV_RANK_H
#define NOV_RANK_H

#include "nov_govt.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * ränk (rank / honour) resource — clean-room port. See docs/re/ranks.md.
 *
 * The Bible's field ORDER is wrong: it lists Contribute, Salary, SalaryCap,
 * Flags, PriceMod, but the PE loader reads PriceMod at +0x04 and Contribute
 * at +0x0e. The layout below is the loader's, cross-checked against all 31
 * shipped resources (each exactly 152 bytes) — ränk 144 only decodes to a
 * sane Salary 350 / SalaryCap 350000 under this order.
 */

#define NOV_RANK_SIZE 0x98 /* 152; PE releases the handle with this size */

/* Runtime table: 128 slots for ids 128..255. */
#define NOV_RANK_MAX 128
#define NOV_RANK_FIRST_ID 128

/* Flags, every one located at its single read site in the PE. 0x0080 is
 * never read by the binary. */
#define NOV_RANK_F_DEACT_SAME_ON 0x0001u    /* on activate, clear same-govt */
#define NOV_RANK_F_DEACT_SAME_OFF 0x0002u   /* on deactivate, same again */
#define NOV_RANK_F_REVOKE_AFFIL 0x0004u     /* lost if you disable/destroy */
#define NOV_RANK_F_PERMANENT 0x0008u        /* exempt from implicit clears */
#define NOV_RANK_F_DEACT_LOWER_ON 0x0010u   /* ... only lower Weight */
#define NOV_RANK_F_DEACT_LOWER_OFF 0x0020u  /* ... only lower Weight */
#define NOV_RANK_F_REVOKE_ANY_CRIME 0x0040u /* lost on any crime */
#define NOV_RANK_F_NO_AUTO_ATTACK 0x0100u   /* govt will not attack you */
#define NOV_RANK_F_IGNORE_MINSTATUS 0x0200u /* land regardless of MinStatus */
#define NOV_RANK_F_ALWAYS_ASSIST 0x0400u    /* free assistance + reinforcements */
#define NOV_RANK_F_FREE_REPAIR 0x0800u      /* allied ships help for free */

typedef struct nov_rank {
    nov_i16 id;
    char    name[256];      /* resource name, ';' comment stripped */
    nov_i16 weight;
    nov_i16 govt;           /* AffilGovt, RAW 128-based; -1 if unset */
    nov_i16 price_mod;      /* percent; PE forces < 1 up to 100 */
    nov_i32 salary;         /* may be negative */
    nov_i32 salary_cap;     /* < 1 means uncapped */
    nov_u32 contribute_lo;
    nov_u32 contribute_hi;
    nov_u16 flags;
    char    conv_name[65];  /* <PRKnnn> */
    char    short_name[65]; /* <SRKnnn> */
} nov_rank;

typedef struct nov_rank_table {
    nov_rank rank[NOV_RANK_MAX];
    nov_u8   loaded[NOV_RANK_MAX];
    nov_u8   active[NOV_RANK_MAX];
    int      count;
} nov_rank_table;

int nov_rank_parse(nov_rank *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

void nov_rank_table_init(nov_rank_table *t);

/* Load every ränk in the store. Returns how many were found. */
int nov_rank_table_load(nov_rank_table *t, const nov_store *store);

int nov_rank_is_active(const nov_rank_table *t, nov_i16 id);

/*
 * Grant (control-bit Kxxx) or revoke (Lxxx) a rank. Granting applies the
 * 0x0001 / 0x0010 sweeps over same-government ranks, revoking applies
 * 0x0002 / 0x0020; a rank with 0x0008 (permanent) is exempt from every
 * implicit clear, though an explicit Lxxx still works on it.
 *
 * PE: FUN_00427df0 / FUN_00427f40 [ActivateRank / DeactivateRank] — close,
 * PE also tracks the most-recently-activated index that <RRK> reads.
 */
void nov_rank_activate(nov_rank_table *t, nov_i16 id);
void nov_rank_deactivate(nov_rank_table *t, nov_i16 id);

/*
 * Crime handling. PE 00466fc0 only revokes when the crime is not attached
 * to a mission, and never when the victim government has the "no legal
 * record" flag. `crime` is a nov_legal_crime; 1 = disable, 3 = destroy.
 *
 * PE: FUN_00466fc0 [CrimeHandler] — subset, its rank half.
 */
void nov_rank_on_crime(nov_rank_table *t,
                       int crime,
                       int from_mission,
                       int victim_no_record);

/*
 * Combined price multiplier at a stellar owned by `spob_govt`: the product
 * of PriceMod/100 over every active rank whose government is allied with
 * it. Ranks stack multiplicatively.
 *
 * PE: FUN_00491f30 [SpaceportDialog] — close, PE builds this once on entry
 * and lets it go stale.
 */
float nov_rank_price_mult(const nov_rank_table *t,
                          const nov_govt_table *govts,
                          nov_i16 spob_govt);

/*
 * PE AdjustPrice 0049d640: an item cheaper at higher tech, then the rank
 * multiplier, then quantisation. Returns the shelf price.
 *
 * PE: FUN_0049d640 [AdjustPrice] — match.
 */
nov_i32 nov_rank_adjust_price(nov_i32 base,
                              float mult,
                              int item_tech,
                              int spob_tech);

/* Total salary credited per game day, honouring each rank's cap. */
nov_i32 nov_rank_daily_salary(const nov_rank_table *t, nov_i32 credits);

/*
 * The player-info screen's "Your ranks and honors:" list.
 *
 * Every active, loaded rank with a non-empty full name, in DESCENDING
 * Weight order (ties in slot order), then any extra honor names the
 * caller supplies — the PE appends every owned outfit whose oütf flags
 * carry 0x2000. Items join with ", " and "and" goes before the final
 * entry even for two items, so the PE really does produce "A, and B".
 * Empty list: an empty string, and the caller shows no header (the PE
 * only emits STR# 2002 274 "Your ranks and honors:" when there is
 * something under it).
 *
 * PE: FUN_0049c050 [PlayerInfoBuildText] — subset, the honors list;
 * the surrounding info panel is the rest of the function.
 */
int nov_rank_honors_text(const nov_rank_table *t,
                         const char *const *extra,
                         int n_extra,
                         char *out,
                         size_t out_sz);

/* Does any active rank grant this flag for `govt` (or an ally of it)? */
int nov_rank_grants(const nov_rank_table *t,
                    const nov_govt_table *govts,
                    nov_i16 govt,
                    nov_u16 flag);

#ifdef __cplusplus
}
#endif

#endif /* NOV_RANK_H */
