#include "nov_cron.h"

#include "nov_govt.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * Copy a fixed-width resource string field, stopping at the first NUL.
 *
 * PE: none — the PE keeps its crön strings in place in the runtime record.
 */
static void copy_str(char *dst, size_t dst_sz, const nov_u8 *src, size_t n)
{
    size_t i;

    if (n >= dst_sz) {
        n = dst_sz - 1u;
    }
    for (i = 0; i < n && src[i] != 0; i++) {
        dst[i] = (char)src[i];
    }
    dst[i] = '\0';
}

/*
 * Parse one crön record. The PE reads the same fields in its crön loader
 * block into DAT_005914c0 (runtime stride 0x350).
 *
 * PE: FUN_004bd3c0 — subset, only the fields the engine consumes.
 */
int nov_cron_parse(nov_cron *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    if (size < (size_t)NOV_CRON_SIZE) {
        return NOV_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    }
    out->first_day = nov_read_be16s(data + 0x00);
    out->first_month = nov_read_be16s(data + 0x02);
    out->first_year = nov_read_be16s(data + 0x04);
    out->last_day = nov_read_be16s(data + 0x06);
    out->last_month = nov_read_be16s(data + 0x08);
    out->last_year = nov_read_be16s(data + 0x0a);
    out->random = nov_read_be16s(data + 0x0c);
    out->duration = nov_read_be16s(data + 0x0e);
    out->pre_holdoff = nov_read_be16s(data + 0x10);
    out->post_holdoff = nov_read_be16s(data + 0x12);
    /*
     * These two are the other way round from the Bible's field order.
     * The data is unambiguous: +0x14 holds 0, -1 or a value in the
     * 15007..15085 band, which is a news STR# id; +0x16 holds only 0, 1
     * or 2, which is exactly the documented Flags mask (0x0001
     * iterative start, 0x0002 iterative end).
     *
     * Read the other way, thirty-eight of CE's 125 crons had a flags
     * word of 0xffff or 0x3aXX — and 0xffff sets both iteration bits,
     * so thirteen crons re-evaluated their OnStart and OnEnd to a fixed
     * point every day when the designer asked for neither. The Bible's
     * own warning about that flag is "this can create infinite loops,
     * so be careful!".
     */
    out->ind_news_str = nov_read_be16s(data + 0x14);
    out->flags = nov_read_be16(data + 0x16);

    copy_str(out->enable_on, sizeof(out->enable_on), data + 0x018, 0xff);
    copy_str(out->on_start, sizeof(out->on_start), data + 0x117, 0xff);
    copy_str(out->on_end, sizeof(out->on_end), data + 0x216, 0xff);

    out->contribute_lo = nov_read_be32(data + 0x316);
    out->contribute_hi = nov_read_be32(data + 0x31a);
    out->require_lo = nov_read_be32(data + 0x31e);
    out->require_hi = nov_read_be32(data + 0x322);

    for (i = 0; i < 4; i++) {
        nov_i16 g = nov_read_be16s(data + 0x326 + (size_t)i * 2u);
        nov_i16 s = nov_read_be16s(data + 0x32e + (size_t)i * 2u);

        /*
         * PE: a NewsGovt below 0x80 disables the pair. Government ids stay
         * raw here as everywhere else in this engine.
         */
        if (g < 128) {
            out->news_govt[i] = -1;
            out->govt_news_str[i] = -1;
        } else {
            out->news_govt[i] = g;
            out->govt_news_str[i] = (s < -1) ? (nov_i16)-1 : s;
        }
    }

    /* Negative percentages never fire; above 100 always does. */
    if (out->random < 0) {
        out->random = 0;
    }
    if (out->duration < 0) {
        out->duration = 0;
    }
    if (out->pre_holdoff < 0) {
        out->pre_holdoff = 0;
    }
    if (out->post_holdoff < 0) {
        out->post_holdoff = 0;
    }
    return NOV_OK;
}

/*
 * Read every crön in the store and park each one idle.
 *
 * PE: FUN_004bd3c0 — subset, the crön block; the PE also clears the live
 * counters it keeps alongside each record.
 */
int nov_cron_load(nov_cron_table *t, const nov_store *store)
{
    nov_type ty;
    size_t i;

    if (t == NULL || store == NULL) {
        return 0;
    }
    memset(t, 0, sizeof(*t));
    if (nov_type_parse("cron", &ty) != NOV_OK) {
        return 0;
    }
    for (i = 0; i < store->ref_count; i++) {
        const nov_res_ref *ref = &store->refs[i];
        const nov_u8 *blob;
        nov_u32 len = 0;
        int slot;

        if (!nov_type_eq(&ref->type, &ty)) {
            continue;
        }
        slot = (int)ref->id - 128;
        if (slot < 0 || slot >= NOV_CRON_MAX) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_cron_parse(&t->def[slot], ref->id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        t->loaded[slot] = 1;
        t->st[slot].phase = NOV_CRON_IDLE;
        t->st[slot].days_left = 0;
        t->count++;
    }
    return t->count;
}

/*
 * One date component: 0 or -1 matches anything (Bible note 1).
 *
 * PE: FUN_0046c800 — subset, one component of the PE's window test.
 */
static int part_ok(int field, int now, int is_first)
{
    if (field <= 0) {
        return 1;
    }
    return is_first ? (now >= field) : (now <= field);
}

/*
 * Is today inside the crön's window?
 *
 * The year is a plain independent bound, but month and day are NOT — when
 * both are set the PE folds them into `month * 32 + day` and compares the
 * pair as one ordered value (0046c800). Testing them independently is
 * what it looks like, and it is wrong at the ends: crön 156, the Auroran
 * Drop Bear Mating Season, runs (1, 9) to (30, 12), and the PE's end test
 * is `12*32 + 30 = 414 < month*32 + day`, so the 31st of October passes
 * and only the 31st of December fails. Testing the day alone rejected the
 * 31st of every month and switched the season off six weeks early.
 *
 * The single-component arms keep their own shapes: a month of zero with a
 * day set tests the day alone, and a month set with a day of zero tests
 * the month alone. Note the closing day-only arm is `<=`, not `<`.
 *
 * PE: FUN_0046c800 — match.
 */
static int month_day_after(int lim_month, int lim_day, int month, int day)
{
    /* True when (month, day) is strictly past the (lim_month, lim_day) start. */
    if (lim_month == 0 && lim_day > 0) {
        return day >= lim_day;
    }
    if (lim_month >= 1 && lim_day == 0) {
        return month >= lim_month;
    }
    if (lim_month > 0 && lim_day > 0) {
        return month * 32 + day >= lim_month * 32 + lim_day;
    }
    return 1; /* both unset: no lower bound */
}

/* PE: FUN_0046c800 — match, its closing month/day pair. */
static int month_day_before(int lim_month, int lim_day, int month, int day)
{
    if (lim_month == 0 && lim_day > 0) {
        return day <= lim_day;
    }
    if (lim_month >= 1 && lim_day == 0) {
        return month <= lim_month;
    }
    if (lim_month > 0 && lim_day > 0) {
        return lim_month * 32 + lim_day >= month * 32 + day;
    }
    return 1;
}

/*
 * PE: FUN_0046c800 — match.
 */
int nov_cron_date_ok(const nov_cron *c, int day, int month, int year)
{
    if (c == NULL) {
        return 0;
    }
    if (!part_ok(c->first_year, year, 1) || !part_ok(c->last_year, year, 0)) {
        return 0;
    }
    return month_day_after(c->first_month, c->first_day, month, day) &&
           month_day_before(c->last_month, c->last_day, month, day);
}

/*
 * Bible: unless every Require bit is matched by a Contribute bit, no fire.
 *
 * PE: FUN_0046cd80 — match.
 */
static int require_ok(const nov_cron *c, nov_u32 lo, nov_u32 hi)
{
    return (c->require_lo & ~lo) == 0u && (c->require_hi & ~hi) == 0u;
}

/*
 * Date window, Require bits and the EnableOn expression — the three gates
 * the PE tests before it will activate a cron.
 *
 * PE: FUN_00439500 [CronDayTick] — subset, the eligibility half.
 */
static int eligible(const nov_cron *c,
                    int day,
                    int month,
                    int year,
                    const nov_bits *bits,
                    nov_u32 lo,
                    nov_u32 hi)
{
    if (!nov_cron_date_ok(c, day, month, year)) {
        return 0;
    }
    if (!require_ok(c, lo, hi)) {
        return 0;
    }
    if (c->enable_on[0] != '\0' && !nov_bits_eval(bits, c->enable_on)) {
        return 0;
    }
    return 1;
}

/*
 * Advance every cron by one day.
 *
 * PE: FUN_00439500 [CronDayTick] — close, the same four-phase machine over
 * the same counters; the PE's activation and termination bodies
 * (FUN_00439750 / FUN_004398b0) re-run OnStart / OnEnd to a fixed point
 * when Flags 0x0001 / 0x0002 are set, where ours applies them once a day.
 */
int nov_cron_day_tick(nov_cron_table *t,
                      int day,
                      int month,
                      int year,
                      nov_bits *bits,
                      nov_u32 contrib_lo,
                      nov_u32 contrib_hi,
                      int (*rnd100)(void))
{
    int i;
    int ran = 0;

    if (t == NULL || bits == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_CRON_MAX; i++) {
        const nov_cron *c = &t->def[i];
        nov_cron_state *s = &t->st[i];

        if (!t->loaded[i]) {
            continue;
        }
        switch (s->phase) {
        case NOV_CRON_IDLE:
            if (!eligible(c, day, month, year, bits, contrib_lo,
                          contrib_hi)) {
                break;
            }
            /* Bible Random: "the percent chance ... set to 100 for the
             * event to be activated as soon as it can be". */
            if (c->random < 100) {
                int roll = (rnd100 != NULL) ? rnd100() : 0;

                if (roll >= c->random) {
                    break;
                }
            }
            if (c->pre_holdoff > 0) {
                s->phase = NOV_CRON_PRE;
                s->days_left = c->pre_holdoff;
                break;
            }
            s->phase = NOV_CRON_ACTIVE;
            s->days_left = c->duration;
            if (c->on_start[0] != '\0') {
                (void)nov_bits_apply(bits, c->on_start);
                ran++;
            }
            break;

        case NOV_CRON_PRE:
            if (s->days_left > 0) {
                s->days_left--;
            }
            if (s->days_left > 0) {
                break;
            }
            s->phase = NOV_CRON_ACTIVE;
            s->days_left = c->duration;
            if (c->on_start[0] != '\0') {
                (void)nov_bits_apply(bits, c->on_start);
                ran++;
            }
            break;

        case NOV_CRON_ACTIVE:
            /*
             * Flags 0x0001: "keep evaluating the cron's OnStart field
             * until the EnableOn expression is no longer true or the
             * constraints of the Require fields are no longer met".
             */
            if ((c->flags & NOV_CRON_ITER_START) != 0u &&
                c->on_start[0] != '\0' &&
                eligible(c, day, month, year, bits, contrib_lo, contrib_hi)) {
                (void)nov_bits_apply(bits, c->on_start);
                ran++;
            }
            if (s->days_left > 0) {
                s->days_left--;
                break;
            }
            /* Duration 0 runs OnStart and OnEnd on the same day. */
            if (c->on_end[0] != '\0') {
                (void)nov_bits_apply(bits, c->on_end);
                ran++;
                if ((c->flags & NOV_CRON_ITER_END) != 0u &&
                    eligible(c, day, month, year, bits, contrib_lo,
                             contrib_hi)) {
                    (void)nov_bits_apply(bits, c->on_end);
                    ran++;
                }
            }
            if (c->post_holdoff > 0) {
                s->phase = NOV_CRON_POST;
                s->days_left = c->post_holdoff;
            } else {
                s->phase = NOV_CRON_IDLE;
                s->days_left = 0;
            }
            break;

        case NOV_CRON_POST:
            if (s->days_left > 0) {
                s->days_left--;
            }
            if (s->days_left <= 0) {
                s->phase = NOV_CRON_IDLE;
            }
            break;
        }
    }
    return ran;
}

/*
 * PE: FUN_0046cca0 — subset, the crön half; the PE also ORs the player's
 * shipclass, ränk and oütf Contribute fields into the same pair.
 */
/*
 * The crön half of GetPlayerContribute: OR every active crön's
 * Contribute into the pair. The PE's FUN_0046cca0 also ORs the
 * player's shipclass, ränk and oütf Contribute — those are added by the
 * caller (run_cron_day now ORs nov_port_player_contribute in), so the
 * crön day-tick's Require tests see the same full mask mission
 * availability does.
 *
 * PE: FUN_0046cca0 — subset, the crön arm.
 */
void nov_cron_contribute(const nov_cron_table *t,
                         nov_u32 *out_lo,
                         nov_u32 *out_hi)
{
    nov_u32 lo = 0;
    nov_u32 hi = 0;
    int i;

    if (t != NULL) {
        for (i = 0; i < NOV_CRON_MAX; i++) {
            if (t->loaded[i] && t->st[i].phase == NOV_CRON_ACTIVE) {
                lo |= t->def[i].contribute_lo;
                hi |= t->def[i].contribute_hi;
            }
        }
    }
    if (out_lo != NULL) {
        *out_lo = lo;
    }
    if (out_hi != NULL) {
        *out_hi = hi;
    }
}

/*
 * PE: FUN_0047d600 — subset, the STR# choice; the PE picks at random among
 * all matching crons and builds the rest of the news screen.
 */
nov_i16 nov_cron_news_str(const nov_cron_table *t,
                          nov_i16 govt,
                          const struct nov_govt_table *govts)
{
    int i;
    int k;
    nov_i16 independent = -1;

    if (t == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_CRON_MAX; i++) {
        const nov_cron *c = &t->def[i];

        if (!t->loaded[i] || t->st[i].phase != NOV_CRON_ACTIVE) {
            continue;
        }
        for (k = 0; k < 4; k++) {
            if (c->news_govt[k] >= 128 &&
                (c->news_govt[k] == govt ||
                 (govts != NULL &&
                  nov_govt_allied(govts, govt, c->news_govt[k])))) {
                /*
                 * A local entry with no STR# contributes NOTHING — it
                 * does not silence anything. FUN_0047d600 only records a
                 * candidate on `0 < GovtNewsStr`, and its picker loops
                 * `while (sVar3 < 1)`, so a blank entry is skipped and
                 * the remaining cröns are still scanned. Returning -1
                 * here let one crön with a blank headline suppress every
                 * other active crön's news, which the original cannot do.
                 */
                if (c->govt_news_str[k] > 0) {
                    return c->govt_news_str[k];
                }
                break; /* this crön has nothing to say to us; try the next */
            }
        }
        if (independent < 0 && c->ind_news_str > 0) {
            independent = c->ind_news_str;
        }
    }
    return independent;
}
