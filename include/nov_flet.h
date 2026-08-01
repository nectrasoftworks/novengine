#ifndef NOV_FLET_H
#define NOV_FLET_H

#include "nov_bits.h"
#include "nov_govt.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * flët — Bible: "a flet resource defines the parameters for a fleet, which
 * is a collection of ships that can be made to appear randomly throughout
 * the galaxy."
 *
 * Disk layout (record 0x132 bytes) from the PE loader's flët block inside
 * FUN_004bd3c0, confirmed against all 128 CE resources:
 *
 *   0x000 i16  LeadShipType    rebased; below 0x80 the PE uses index 0
 *   0x002 i16  EscortType1-4   (0x002/4/6/8) rebased; below 0x80 disables
 *                              the slot and zeroes its Min and Max
 *   0x00a i16  Min1-4          (0x00a/c/e/010)
 *   0x012 i16  Max1-4          (0x012/4/6/8)
 *   0x01a i16  Govt            rebased; below 0x80 = none
 *   0x01c i16  LinkSyst        see nov_flet_link below
 *   0x01e str  AppearOn        256-byte control-bit test
 *   0x11e i16  Quote           STR# shown on hyperspace entry, or 0/-1
 *   0x120 u16  Flags
 *
 * Ship and government ids stay raw 128-based here, as everywhere in this
 * engine; only the PE's "below 0x80 means unset" half of the test applies.
 */

#define NOV_FLET_SIZE 0x132

/* Bible Flags: freighters (InherentAI <= 2) carry random cargo. */
#define NOV_FLET_RANDOM_CARGO 0x0001u

enum { NOV_FLET_MAX = 512, NOV_FLET_ESCORTS = 4 };

typedef struct nov_flet {
    nov_i16 id;
    char    name[64];
    nov_i16 lead_ship; /* raw shïp id */
    nov_i16 escort[NOV_FLET_ESCORTS];
    nov_i16 min[NOV_FLET_ESCORTS];
    nov_i16 max[NOV_FLET_ESCORTS];
    nov_i16 govt;      /* raw 128-based government id, or -1 */
    nov_i16 link_syst;
    char    appear_on[256];
    nov_i16 quote; /* STR# id, or -1 */
    nov_u16 flags;
} nov_flet;

typedef struct nov_flet_table {
    nov_flet f[NOV_FLET_MAX];
    int      loaded[NOV_FLET_MAX];
    int      count;
} nov_flet_table;

int nov_flet_parse(nov_flet *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

int nov_flet_load(nov_flet_table *t, const nov_store *store);

/*
 * Whether LinkSyst lets this fleet appear in a system with id `syst_id`
 * owned by `syst_govt`. Bible:
 *   -1           any system
 *   128-2175     that specific system
 *   10000-10255  any system of government (value - 10000 + 128)
 *   15000-15255  any system of an ally of that government
 *   20000-20255  any system NOT of that government
 *   25000-25255  any system of an enemy of that government
 *
 * PE: FUN_00425280 — subset, the LinkSyst band test.
 */
int nov_flet_link(const nov_flet *f,
                  nov_i16 syst_id,
                  nov_i16 syst_govt,
                  const nov_govt_table *govts);

/* LinkSyst plus the AppearOn control-bit test. */
int nov_flet_can_appear(const nov_flet *f,
                        nov_i16 syst_id,
                        nov_i16 syst_govt,
                        const nov_govt_table *govts,
                        const nov_bits *bits);

/*
 * Roll one fleet's roster into `out` (raw shïp ids), flagship first, then
 * rand(Min..Max) of each escort type. Returns how many ships were placed,
 * never more than `max_out`. `rnd` takes an exclusive upper bound.
 *
 * PE: FUN_004259b0 — subset, the roster; the PE also places the ships.
 */
int nov_flet_roster(const nov_flet *f,
                    nov_i16 *out,
                    int max_out,
                    int (*rnd)(int));

/*
 * Pick a fleet that may appear in this system, or NULL. Chosen uniformly
 * among the eligible ones using `rnd`.
 *
 * PE: FUN_00425280 — close, the PE rolls one slot out of 256 and gives up
 * when it is not eligible.
 */
const nov_flet *nov_flet_pick(const nov_flet_table *t,
                              nov_i16 syst_id,
                              nov_i16 syst_govt,
                              const nov_govt_table *govts,
                              const nov_bits *bits,
                              int (*rnd)(int));

/*
 * Bible Quote: "any occurrences of the character '#' in this string will
 * be replaced with a random digit (0-9)." Rewrites in place.
 *
 * PE: Bible flët Quote — match.
 */
void nov_flet_quote_digits(char *s, int (*rnd)(int));

#ifdef __cplusplus
}
#endif

#endif /* NOV_FLET_H */
