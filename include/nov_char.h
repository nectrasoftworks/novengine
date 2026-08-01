#ifndef NOV_CHAR_H
#define NOV_CHAR_H

#include "nov_govt.h"
#include "nov_legal.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * chär (starting character template) — clean-room port.
 *
 * Resource type 'chär' (0x63688a72), record size 0x16a, verified at the
 * PE resource-fetch site FUN_004cd290 (which passes 0x63688a72 and
 * releases with size 0x16a) and at the two consumers:
 *
 *   FUN_004cd4b0(name, phase)  applies the template
 *   FUN_004cd3b0(name, ...)    reads the intro picture sequence
 *
 * Verified disk layout (big-endian, from those two functions plus a
 * decode of the shipping chär 128 ".Trader"):
 *
 *   0x000 i32  Cash            clamped to >= 0
 *   0x004 i16  ShipType        < 0x80 -> index 0, else index = v - 0x80
 *   0x006 i16  System1..4      (0x006/8/a/c) same 0x80 rebase; one of the
 *                              valid entries is chosen at random
 *   0x00e i16  Govt1..4        (0x00e/10/12/14) same 0x80 rebase
 *   0x016 i16  Status1..4      (0x016/18/1a/1c) legal record to apply
 *   0x01e i16  Kills           starting combat rating
 *   0x020 i16  IntroPict1..4   (0x020/22/24/26) < 0x80 -> unused
 *   0x028 i16  PictDelay1..4   (0x028/2a/2c/2e) seconds, clamped 0..300
 *   0x030 i16  IntroTextID     dësc resource, or -1
 *   0x032 str  OnStart         256-byte control-bit set string
 *   0x132 u16  Flags           bit 0 = this is the default template
 *   0x134 i16  StartDay
 *   0x136 i16  StartMonth
 *   0x138 i16  StartYear
 *   0x13a str  DatePrefix      16 bytes
 *   0x14a str  DateSuffix      16 bytes
 *   0x15a      16 bytes unused
 *
 * The Bible ("The chär resource") documents every field above except
 * StartDay/StartMonth, which the PE reads at 0x134/0x136 alongside the
 * documented StartYear at 0x138; it does document DateSuffix.
 */

#define NOV_CHAR_SIZE 0x16a

/* Flags bit 0: default template, auto-selected in the popup (Bible). */
#define NOV_CHAR_FLAG_DEFAULT 0x0001u

/* PE FUN_004cd3b0 clamps each intro picture delay to this many seconds. */
#define NOV_CHAR_MAX_PICT_DELAY 300

/*
 * PE FUN_004cd4b0 fallbacks when no chär resource resolves. These are the
 * engine's own defaults, not scenario data.
 */
#define NOV_CHAR_DEF_CASH 10000
#define NOV_CHAR_DEF_DAY 1
#define NOV_CHAR_DEF_MONTH 1
#define NOV_CHAR_DEF_YEAR 0x8ca /* 2250 */

typedef struct nov_char {
    nov_i16 id;
    char    name[256];

    nov_i32 cash;
    nov_i16 ship_index;    /* already rebased; 0 when the field was unset */
    nov_i16 systems[4];    /* rebased, or -1 */
    nov_i16 govts[4];      /* RAW 128-based ids, or -1 (see nov_char.c) */
    nov_i16 status[4];
    nov_i16 kills;
    nov_i16 intro_pict[4]; /* PICT ids, or -1 */
    nov_i16 pict_delay[4]; /* seconds, clamped; 0 when the pict is unused */
    nov_i16 intro_text;    /* dësc id, or -1 */
    char    on_start[256];
    nov_u16 flags;
    nov_i16 start_day;
    nov_i16 start_month;
    nov_i16 start_year;
    char    date_prefix[17];
    char    date_suffix[17];
} nov_char;

int nov_char_parse(nov_char *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Load one chär by resource id. */
int nov_char_load(nov_char *out, const nov_store *store, nov_i16 id);

/*
 * Pick the template a new pilot starts from: the lowest-numbered chär with
 * NOV_CHAR_FLAG_DEFAULT, else the lowest-numbered chär at all. Returns
 * NOV_OK, or non-zero when the scenario has no chär resources — in which
 * case *out is filled with the PE's built-in fallbacks.
 *
 * PE: FUN_00489d70 [NewPilot] — subset, PE offers the whole list.
 */
int nov_char_default(nov_char *out, const nov_store *store);

/* Fill *out with the PE FUN_004cd4b0 no-resource fallbacks. */
void nov_char_fallback(nov_char *out);

/*
 * Choose the starting system index. PE FUN_004cd4b0 counts the entries
 * that were >= 0x80 on disk and, if there is at least one, redraws
 * GameRandom(4) until it lands on a valid slot; with none it yields 0.
 * `rnd4` must return a value in [0,4) — pass the engine's game RNG.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — match.
 */
nov_i16 nov_char_pick_system(const nov_char *c, int (*rnd4)(void));

/*
 * Seed the legal record from the template's Govt/Status pairs (PE
 * FUN_004cd4b0): every system owned by a government allied with Govt[i]
 * gets +Status[i], every system owned by an enemy gets -Status[i], and
 * anything unrelated keeps whatever nov_legal_init gave it.
 *
 * Split out of the caller so the EFFECT is testable, not just the parse.
 * The two are independent: a parser that reads Govt correctly can still
 * seed nothing if the id conventions on the two sides disagree, which is
 * exactly the bug this function's test exists to catch.
 *
 * Returns the number of systems whose record was set.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — match.
 */
int nov_char_apply_legal(const nov_char *c,
                         nov_legal *legal,
                         const nov_legal_map *map,
                         const nov_govt_table *govts);

#ifdef __cplusplus
}
#endif

#endif /* NOV_CHAR_H */
