#ifndef NOV_CRON_H
#define NOV_CRON_H

#include "nov_bits.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * crön — timed universe events. Bible: "cron resources are used to define
 * time-dependent events that occur in a manner that is invisible to the
 * player but can cause interesting things to happen in the universe, via
 * the manipulation of control bits."
 *
 * Disk layout (record 0x336 bytes) from the PE loader's crön block inside
 * FUN_004bd3c0, checked against all 125 CE resources:
 *
 *   0x000 i16  FirstDay        0 or -1 = wildcard
 *   0x002 i16  FirstMonth
 *   0x004 i16  FirstYear
 *   0x006 i16  LastDay
 *   0x008 i16  LastMonth
 *   0x00a i16  LastYear
 *   0x00c i16  Random          percent chance per eligible day
 *   0x00e i16  Duration        days the event stays active; 0 = same day
 *   0x010 i16  PreHoldoff      days between activation and OnStart
 *   0x012 i16  PostHoldoff     days after OnEnd before it can fire again
 *   0x014 u16  Flags
 *   0x016 i16  IndNewsStr      STR# of independent news, -1 for none
 *   0x018 str  EnableOn        255-byte control-bit test
 *   0x117 str  OnStart         255-byte control-bit set
 *   0x216 str  OnEnd           255-byte control-bit set
 *   0x316 u32  Contribute lo / 0x31a hi
 *   0x31e u32  Require lo     / 0x322 hi
 *   0x326 i16  NewsGovt1-4     (0x326/8/a/c); PE rebases, we keep raw
 *   0x32e i16  GovtNewsStr1-4  (0x32e/30/32/34)
 */

#define NOV_CRON_SIZE 0x336

/* Bible Flags: keep re-evaluating OnStart / OnEnd while still eligible. */
#define NOV_CRON_ITER_START 0x0001u
#define NOV_CRON_ITER_END   0x0002u

enum { NOV_CRON_MAX = 512 };

typedef struct nov_cron {
    nov_i16 id;
    char    name[64];
    nov_i16 first_day;
    nov_i16 first_month;
    nov_i16 first_year;
    nov_i16 last_day;
    nov_i16 last_month;
    nov_i16 last_year;
    nov_i16 random;
    nov_i16 duration;
    nov_i16 pre_holdoff;
    nov_i16 post_holdoff;
    nov_u16 flags;
    nov_i16 ind_news_str;
    char    enable_on[256];
    char    on_start[256];
    char    on_end[256];
    nov_u32 contribute_lo;
    nov_u32 contribute_hi;
    nov_u32 require_lo;
    nov_u32 require_hi;
    nov_i16 news_govt[4];     /* raw 128-based government ids, or -1 */
    nov_i16 govt_news_str[4]; /* STR# ids, or -1 */
} nov_cron;

/* Where one cron is in its cycle. */
typedef enum nov_cron_phase {
    NOV_CRON_IDLE = 0, /* waiting to be activated */
    NOV_CRON_PRE,      /* activated, counting down PreHoldoff */
    NOV_CRON_ACTIVE,   /* OnStart has run; counting down Duration */
    NOV_CRON_POST      /* OnEnd has run; counting down PostHoldoff */
} nov_cron_phase;

typedef struct nov_cron_state {
    nov_cron_phase phase;
    int            days_left;
} nov_cron_state;

typedef struct nov_cron_table {
    nov_cron       def[NOV_CRON_MAX];
    nov_cron_state st[NOV_CRON_MAX];
    int            loaded[NOV_CRON_MAX];
    int            count;
} nov_cron_table;

int nov_cron_parse(nov_cron *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Load every crön resource; returns how many were read. */
int nov_cron_load(nov_cron_table *t, const nov_store *store);

/*
 * 1 when (day, month, year) falls inside the cron's window. Each date
 * field set to 0 or -1 is a wildcard that matches anything (Bible note 1).
 *
 * PE: FUN_0046c800 — close, the PE folds month and year into one
 * comparison when both are set.
 */
int nov_cron_date_ok(const nov_cron *c, int day, int month, int year);

/*
 * Advance every cron by one day. Runs OnStart / OnEnd through `bits` as
 * events fire, and returns how many bit strings were evaluated.
 *
 * `rnd100` must return a value in [0,100); pass the game RNG. `contrib_lo`
 * and `contrib_hi` are the player's combined Contribute flags, tested
 * against each cron's Require fields.
 *
 * PE: FUN_00439500 [CronDayTick] — close, the PE's iterate flags run
 * OnStart / OnEnd to a fixed point where ours apply once a day.
 */
int nov_cron_day_tick(nov_cron_table *t,
                      int day,
                      int month,
                      int year,
                      nov_bits *bits,
                      nov_u32 contrib_lo,
                      nov_u32 contrib_hi,
                      int (*rnd100)(void));

/* Contribute flags of every currently active cron, OR'd together. */
void nov_cron_contribute(const nov_cron_table *t,
                         nov_u32 *out_lo,
                         nov_u32 *out_hi);

/*
 * The STR# to draw a news line from for a stellar owned by `govt`, or -1.
 * Bible: "local news always takes precedence over independent news, even
 * if there is no corresponding news string to display (the STR# ID must
 * still be greater than zero to not be ignored)". Only active crons count.
 *
 * The PE matches a NewsGovt when the stellar's government is that govt
 * OR ALLIED with it (0046bc90); pass `govts` for the allied arm, NULL
 * for exact-match only.
 *
 * PE: FUN_0047d600 — match, the STR# choice.
 */
struct nov_govt_table;
nov_i16 nov_cron_news_str(const nov_cron_table *t,
                          nov_i16 govt,
                          const struct nov_govt_table *govts);

#ifdef __cplusplus
}
#endif

#endif /* NOV_CRON_H */
