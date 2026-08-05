#include "nov_misn.h"
#include "nov_bits.h"
#include "nov_govt.h"
#include "nov_notify.h"
#include "nov_scriptfx.h"
#include "nov_ship.h"

#include "nov_endian.h"
#include "nov_rmap.h"
#include "nov_spob.h"
#include "nov_legal.h"
#include "nov_rank.h"
#include "nov_rnd.h"
#include "nov_strl.h"
#include "nov_trade.h"
#include "nov_traffic.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * mïsn binary (CE r4 observed + Bible names):
 *  0 AvailStel, 2 AvailLoc, 4 AvailRecord, 6 AvailRating, 8 AvailRandom
 * 10 TravelStel, 12 ReturnStel
 * 14 (pad / related)
 * 16 CargoType, 18 CargoQty, 20 PickupMode, 22 DropOffMode  ← CE field align
 * 28 PayVal (i32), 32 ShipCount
 * 34 ShipSyst, 36 ShipDude, 38 ShipGoal, 40 ShipBehav, 42 ShipNameID, 44 ShipStart
 * 46 CompGovt, 48 CompReward, 50 ShipSubtitle
 * 52 BriefText … 64 ShipDoneText (desc IDs)
 * 66 CanAbort, 68 TimeLimit
 * 70 AuxShipCount, 72 AuxShipDude, 74 AuxShipSyst
 * 76+ Flags / string region
 *
 * CE control-bit strings (empirical scan of Nova Files misn blobs; Bible grammar):
 *  0x5c  AvailBits   test expr
 *  0x15b OnAccept    set  (six 255-byte slots in the Bible's order:
 *  0x25a OnRefuse    set   AvailBits, OnAccept, OnRefuse, OnSuccess,
 *  0x359 OnSuccess   set   OnFailure, OnAbort — see the parse site, which
 *  0x458 OnFailure   set   proves the accept/refuse pair against mïsn 129)
 *  0x557 OnAbort     set
 *  0x660 OnShipDone  set   (after the two Require dwords at 0x656/0x65a)
 *
 * Bible listed CargoType at 14; CE delivery missions match type/qty at 16/18.
 * CanAbort@66 is 0/1 across CE (350/441); TimeLimit@68 mostly -1/0 (ignored).
 */

/*
 * Copy a fixed-width resource string field, stopping at the first NUL.
 * Every mïsn control-bit slot is a 255-byte field of exactly this shape.
 *
 * PE: none — the PE reads its strings in place out of the runtime record.
 */
static void copy_c_string(char *dst, size_t dst_sz, const nov_u8 *src, size_t src_max)
{
    size_t i;
    if (dst == NULL || dst_sz == 0) {
        return;
    }
    dst[0] = '\0';
    if (src == NULL || src_max == 0) {
        return;
    }
    for (i = 0; i + 1 < dst_sz && i < src_max; i++) {
        if (src[i] == 0) {
            break;
        }
        dst[i] = (char)src[i];
    }
    dst[i] = '\0';
}

/*
 * PE: FUN_004cd4b0 [ApplyStartChar] — subset, the date the PE falls back
 * to when no chär supplies one.
 */
void nov_calendar_init(nov_calendar *cal)
{
    if (cal == NULL) {
        return;
    }
    memset(cal, 0, sizeof(*cal));
    /* PE FUN_004cd4b0's no-chär fallback date. */
    cal->mday = 1;
    cal->month = 1;
    cal->year = 2250;
}

/*
 * PE: FUN_00466c40 [AdvanceDate] — subset, the month-length table and the
 * plain year % 4 leap rule its day carry uses.
 */
int nov_calendar_month_days(int year, int month)
{
    switch (month) {
    case 2:
        /* PE tests (year & 3) with the sign fixup only — no 100/400 rule. */
        return (year % 4 == 0) ? 29 : 28;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    default:
        return 31;
    }
}

/*
 * Seed the displayed date from a chär template.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — subset, the date fields; cash, ship,
 * system, kills and legal record are applied in nov_char.c.
 */
void nov_calendar_set_start(nov_calendar *cal,
                            int mday,
                            int month,
                            int year,
                            const char *prefix,
                            const char *suffix)
{
    if (cal == NULL) {
        return;
    }
    memset(cal, 0, sizeof(*cal));
    cal->mday = mday;
    cal->month = month;
    cal->year = year;
    if (prefix != NULL) {
        snprintf(cal->prefix, sizeof(cal->prefix), "%s", prefix);
    }
    if (suffix != NULL) {
        snprintf(cal->suffix, sizeof(cal->suffix), "%s", suffix);
    }
}

/*
 * PE: FUN_00466c40 [AdvanceDate] — match.
 */
void nov_calendar_add_days(nov_calendar *cal, int n)
{
    int i;

    if (cal == NULL || n == 0) {
        return;
    }
    cal->day += n;
    if (cal->day < 0) {
        cal->day = 0;
    }
    /*
     * PE FUN_00466c40, one day at a time: bump the day, and when it passes
     * the month length reset to 1 and carry into month, then year.
     */
    for (i = 0; i < n; i++) {
        cal->mday++;
        if (cal->mday > nov_calendar_month_days(cal->year, cal->month)) {
            cal->mday = 1;
            cal->month++;
            if (cal->month > 12) {
                cal->month = 1;
                cal->year++;
            }
        }
    }
}

/*
 * PE: FUN_00468450 [FormatDate] — match.
 */
char *nov_calendar_format(const nov_calendar *cal,
                          const nov_store *store,
                          char *out,
                          size_t out_sz)
{
    /* STR# 137 entries 13..24; used when the scenario has no STR# 137. */
    static const char *k_months[12] = { "Jan.", "Feb.",  "Mar.", "Apr.",
                                        "May",  "June",  "July", "Aug.",
                                        "Sept.", "Oct.", "Nov.", "Dec." };
    char month[64];
    char ord[16];
    int m;
    int idx;

    if (out == NULL || out_sz == 0) {
        return out;
    }
    if (cal == NULL) {
        out[0] = '\0';
        return out;
    }
    m = cal->month;
    if (m < 1 || m > 12) {
        m = 1;
    }
    snprintf(month, sizeof(month), "%s", k_months[m - 1]);
    if (store != NULL) {
        (void)nov_strl_get_one(store, 137, 12 + m, month, sizeof(month));
    }

    /*
     * PE picks by last digit, then unconditionally overrides 11..13 to
     * "th" — so 11th/12th/13th, but 21st/22nd/23rd.
     */
    idx = 28;
    switch (cal->mday % 10) {
    case 1:
        idx = 25;
        break;
    case 2:
        idx = 26;
        break;
    case 3:
        idx = 27;
        break;
    default:
        break;
    }
    if (cal->mday > 10 && cal->mday < 14) {
        idx = 28;
    }
    snprintf(ord, sizeof(ord), "%s",
             idx == 25   ? "st"
             : idx == 26 ? "nd"
             : idx == 27 ? "rd"
                         : "th");
    if (store != NULL) {
        (void)nov_strl_get_one(store, 137, idx, ord, sizeof(ord));
    }

    snprintf(out, out_sz, "%s%s %d%s, %d%s", cal->prefix, month, cal->mday,
             ord, cal->year, cal->suffix);
    return out;
}

/*
 * PE: none — zeroes our own mission log; the PE's sixteen slots live in
 * DAT_005914b4 / DAT_005914b8 and are cleared by the pilot loader.
 */
void nov_misn_log_init(nov_misn_log *log)
{
    if (log == NULL) {
        return;
    }
    memset(log, 0, sizeof(*log));
}

/*
 * Parse one mïsn record.
 *
 * PE: FUN_0043bbb0 [MisnLoad] — subset, the fields the engine consumes;
 * the PE also validates every id it reads and warns about bad ones.
 */
int nov_misn_parse(nov_misn *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 36u) {
        return NOV_ERR_FORMAT;
    }
    out->id = id;
    /*
     * Disk +0x02 is padding, not a field. The PE loader FUN_0043bbb0 copies
     * disk +0x00 into its table and then jumps straight to disk +0x04,
     * never touching +0x02 — and across all 791 CE missions +0x02 is zero
     * while +0x04 spans exactly 0..6 (the Bible's seven AvailLoc values)
     * and +0x0a spans exactly 0..100 (AvailRandom as a percentage).
     *
     * We previously read this block two bytes early, so AvailLoc always
     * came back 0 and every mission looked like a computer mission.
     */
    out->avail_stel = nov_read_be16s(data + 0);
    out->avail_loc = nov_read_be16s(data + 4);
    out->avail_record = nov_read_be16s(data + 6);
    out->avail_rating = nov_read_be16s(data + 8);
    out->avail_random = nov_read_be16s(data + 10);
    out->travel_stel = nov_read_be16s(data + 12);
    out->return_stel = nov_read_be16s(data + 14);
    /* CE cargo block (see file header comment). */
    /* Bible ShipNameID @+42, ShipSubtitle @+50 (both STR# ids, -1 off). */
    out->ship_name_id = -1;
    out->ship_subtitle_id = -1;
    if (size >= 44u) {
        nov_i16 v = nov_read_be16s(data + 42);

        out->ship_name_id = v >= 128 ? v : (nov_i16)-1;
    }
    if (size >= 52u) {
        nov_i16 v = nov_read_be16s(data + 50);

        out->ship_subtitle_id = v >= 128 ? v : (nov_i16)-1;
    }
    /* Bible DatePostInc @0x65e (PE runtime +0x20). */
    out->date_post_inc = 0;
    if (size >= 0x660u) {
        out->date_post_inc = nov_read_be16s(data + 0x65e);
    }
    /*
     * AcceptButton, RefuseButton and DispWeight sit past the six
     * description strings, the last of which ends at 0x75f.
     */
    out->accept_button[0] = '\0';
    out->refuse_button[0] = '\0';
    out->disp_weight = 0;
    if (size >= 0x77fu) {
        copy_c_string(out->accept_button, sizeof(out->accept_button),
                      data + 0x75f, 32u);
    }
    if (size >= 0x79fu) {
        copy_c_string(out->refuse_button, sizeof(out->refuse_button),
                      data + 0x77f, 32u);
    }
    if (size >= 0x7a2u) {
        out->disp_weight = nov_read_be16s(data + 0x7a0);
    }
    /* Bible AvailShipType @0x5a (PE available-list +0x0e). */
    out->avail_ship_type = -1;
    if (size >= 0x5cu) {
        out->avail_ship_type = nov_read_be16s(data + 0x5a);
    }
    out->cargo_type = nov_read_be16s(data + 16);
    out->cargo_qty = nov_read_be16s(data + 18);
    out->pickup_mode = nov_read_be16s(data + 20);
    out->dropoff_mode = nov_read_be16s(data + 22);
    out->scan_mask = (nov_u16)nov_read_be16(data + 24);
    out->pay_val = nov_read_be32s(data + 28);
    out->ship_count = nov_read_be16s(data + 32);
    out->ship_syst = -1;
    out->ship_dude = -1;
    out->ship_goal = NOV_MISN_GOAL_NONE;
    out->ship_behav = -1;
    out->time_limit = 0;
    out->can_abort = 1;
    if (size >= 36u) {
        out->ship_syst = nov_read_be16s(data + 34);
    }
    if (size >= 38u) {
        out->ship_dude = nov_read_be16s(data + 36);
    }
    if (size >= 40u) {
        out->ship_goal = nov_read_be16s(data + 38);
    }
    if (size >= 42u) {
        out->ship_behav = nov_read_be16s(data + 40);
    }
    out->comp_govt = -1;
    if (size >= 0x32u) {
        nov_i16 cg = nov_read_be16s(data + 0x2e);

        out->comp_govt = (cg >= 128) ? cg : (nov_i16)-1;
        out->comp_reward = nov_read_be16s(data + 0x30);
    }
    /*
     * Bible BriefText @52 (0x34): the dësc shown in the dialog that comes
     * up when you accept. Separate from the offer text, which is
     * nov_misn_desc_id().
     */
    out->brief_text = -1;
    if (size >= 0x36u) {
        nov_i16 bt = nov_read_be16s(data + 0x34);

        out->brief_text = bt >= 128 ? bt : (nov_i16)-1;
    }
    /* Flags / Flags2 (PE loader 0043bbb0: disk +0x50 and +0x52). */
    out->flags = 0;
    out->flags2 = 0;
    if (size >= 0x54u) {
        out->flags = nov_read_be16(data + 0x50);
        out->flags2 = nov_read_be16(data + 0x52);
    }
    if (size >= 70u) {
        /*
         * TimeLimit is at disk +0x40, CanAbort at +0x42 — proven by
         * the walkthrough sweep (UnitedShipping/Gli-tech deadlines 70/
         * 50/40/25 all sit at +0x40; an earlier revision read +0x44,
         * which is -1 across CE, so every deadline parsed as none).
         */
        out->time_limit = nov_read_be16s(data + 0x40);
        /* Bible: -1 or 0 = no limit. */
        if (out->time_limit < 0) {
            out->time_limit = 0;
        }
        out->can_abort = nov_read_be16s(data + 0x42);
        /* Only 0/1 are meaningful; treat other values as abortable. */
        if (out->can_abort != 0 && out->can_abort != 1) {
            out->can_abort = 1;
        }
    }
    /*
     * Control-bit strings: six 255-byte slots from 0x5c, then the two
     * Require dwords at 0x656/0x65a, then OnShipDone at 0x660.
     *
     * Slot order proven by the walkthrough conformance sweep against
     * CE data (mïsn 129: 0x15b holds "b511", the underway bit that
     * OnFailure's "!b511" clears — an accept effect — while 0x25a
     * holds "S781 b4444", the documented refusal fork into Polaris).
     * An earlier revision had OnAccept and OnRefuse the other way
     * around, so every mission's accept effects ran on refusal and
     * vice versa.
     */
    if (size > 0x5cu) {
        size_t rem = size - 0x5cu;
        copy_c_string(out->avail_bits, sizeof(out->avail_bits), data + 0x5c,
                      rem < 255u ? rem : 255u);
    /* Bible mïsn Contribute / Require (disk +0x64e / +0x656). */
    if (size >= 0x65eu) {
        out->contribute[0] = nov_read_be32(data + 0x64e);
        out->contribute[1] = nov_read_be32(data + 0x652);
        out->require[0] = nov_read_be32(data + 0x656);
        out->require[1] = nov_read_be32(data + 0x65a);
    }
    }
    if (size > 0x15bu) {
        size_t rem = size - 0x15bu;
        copy_c_string(out->on_accept, sizeof(out->on_accept), data + 0x15b,
                      rem < 255u ? rem : 255u);
    }
    if (size > 0x25au) {
        size_t rem = size - 0x25au;
        copy_c_string(out->on_refuse, sizeof(out->on_refuse), data + 0x25a,
                      rem < 255u ? rem : 255u);
    }
    if (size > 0x359u) {
        size_t rem = size - 0x359u;
        copy_c_string(out->on_success, sizeof(out->on_success), data + 0x359,
                      rem < 255u ? rem : 255u);
    }
    if (size > 0x458u) {
        size_t rem = size - 0x458u;
        copy_c_string(out->on_failure, sizeof(out->on_failure), data + 0x458,
                      rem < 255u ? rem : 255u);
    }
    if (size > 0x557u) {
        size_t rem = size - 0x557u;
        copy_c_string(out->on_abort, sizeof(out->on_abort), data + 0x557,
                      rem < 255u ? rem : 255u);
    }
    if (size > 0x660u) {
        size_t rem = size - 0x660u;
        copy_c_string(out->on_ship_done, sizeof(out->on_ship_done),
                      data + 0x660, rem < 255u ? rem : 255u);
    }

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "mission %d", (int)id);
    }
    return NOV_OK;
}

/*
 * PE: Bible mïsn Flags 0x0004 — match.
 */
int nov_misn_can_refuse(const nov_misn *m)
{
    if (m == NULL) {
        return 1;
    }
    /* Bible Flags 0x0004 "Can't refuse the mission". */
    return (m->flags & NOV_MISN_FLAG_CANT_REFUSE) == 0u;
}

/*
 * PE: Bible dësc mission-offer IDs — match.
 */
nov_i16 nov_misn_desc_id(nov_i16 misn_id)
{
    return (nov_i16)(4000 + ((int)misn_id - 128));
}

/*
 * Bible AvailRandom: the percent chance the mission shows up at all.
 *
 * PE: FUN_00441b40 [MisnAvail] — match, ours reads the per-mission roll
 * slot (nov_misn_rolls, the PE's DAT_00734c20 filled by
 * nov_misn_reroll_availability), so a board rebuilt the same day is
 * unchanged. The old "stable hash of the seed" description predated the
 * roll table and no longer applied.
 */
/*
 * PE: FUN_00441b40 — match, its `roll <= AvailRandom` test against the
 * per-mission table, with 100 short-circuiting to always.
 */
int nov_misn_roll_ok(const nov_misn *m, const nov_misn_rolls *r)
{
    int pct;

    if (m == NULL) {
        return 0;
    }
    pct = (int)m->avail_random;
    /*
     * Below 1 is never, not always. MisnAvail's second line returns
     * outright on `AvailRandom < 1`, and the roll arm agrees: the roll
     * is 1..100 and the test is `roll <= AvailRandom`, which zero can
     * never satisfy.
     *
     * CE relies on it. Ninety-six missions sit at zero and their names
     * say what they are — "Silent Mission;Vellos 31a", "Silent Mission
     * for Extra special ships" — internal missions started only by an
     * Sxxx and never offered to anybody. Reading zero as "always" put
     * every one of them in the bar, with a designer's placeholder where
     * the briefing should be.
     */
    if (pct < 1) {
        return 0;
    }
    if (pct >= 100) {
        return 1;
    }
    if (r == NULL || m->id < 0 || m->id >= NOV_MISN_ROLL_MAX) {
        return 1;
    }
    return (int)r->pct[m->id] <= pct;
}

/*
 * Re-roll every mission's availability. The rnd(100)+1 fill of
 * DAT_00734c20 sits at 00458800 inside TryLandOrDock, immediately
 * before the rebuild call — so landing DOES reroll it, every time.
 *
 * PE: the rnd(100) fill of DAT_00734c20 — match.
 */
void nov_misn_reroll_availability(nov_misn_rolls *r)
{
    int i;

    if (r == NULL) {
        return;
    }
    for (i = 0; i < NOV_MISN_ROLL_MAX; i++) {
        r->pct[i] = (nov_u8)(nov_rnd(100) + 1);
    }
}

/*
 * PE: FUN_00441b40 — match, its four AvailShipType bands. Anything
 * outside them is ignored, which is how CE's own 127 reads.
 */
int nov_misn_avail_ship_ok(const nov_misn *m, const nov_ship_class *hull)
{
    nov_i16 v;

    if (m == NULL) {
        return 0;
    }
    v = m->avail_ship_type;
    if (hull == NULL) {
        return 1;
    }
    if (v >= 128 && v <= 896) {
        return hull->id == v;
    }
    if (v >= 1128 && v <= 1896) {
        return hull->id != (nov_i16)(v - 1000);
    }
    if (v >= 2128 && v <= 2384) {
        nov_i16 g = (nov_i16)(v - 2128);

        return hull->inherent_govt == g || hull->inherent_combat_govt == g;
    }
    if (v >= 3128 && v <= 3384) {
        nov_i16 g = (nov_i16)(v - 3128);

        return hull->inherent_govt != g && hull->inherent_combat_govt != g;
    }
    return 1;
}

/*
 * The government an AvailStel band names.
 *
 * The bands count from a base in the PE's own government INDEX space,
 * where index 0 is the first gövt resource, id 128 — so AvailStel 10000
 * is the Federation and 10001 the Auroran Empire, not governments 0 and
 * 1, which do not exist. One below the base is the independent slot.
 *
 * Getting this wrong is not a rounding error: 340 of CE's missions sit
 * in these bands, 126 of them on 10000 alone, and comparing an index
 * against a stellar's raw gövt id means none of them ever matches.
 *
 * PE: FUN_00441b40 [MisnAvail] — match, its govt-band arithmetic against
 * a table its loader has already rebased.
 */
static nov_i16 avail_stel_govt(nov_i16 v, int base)
{
    int idx = (int)v - base;

    return idx < 0 ? (nov_i16)-1 : (nov_i16)(idx + NOV_GOVT_FIRST_ID);
}

/*
 * The Bible's whole AvailStel table:
 *
 *   -1           any inhabited stellar
 *   128-2175     this stellar
 *   5000-7047    a stellar in a system adjacent to system (v - 5000)
 *   9999-10255   a stellar of government index (v - 10000)
 *   15000-15255  a stellar of that government's ally
 *   20000-20255  a stellar of anybody but that government
 *   25000-25255  a stellar of that government's enemy
 *   30000-30255  that government or any of its classmates
 *   31000-31255  neither that government nor any of its classmates
 *
 * `where` carries what the bands need: the stellar's own government and
 * the current system's hyperlinks. A NULL field makes its bands fall
 * open, which is what the synthetic fixtures rely on.
 *
 * PE: FUN_00441b40 [MisnAvail] — match, its AvailStel chain, including
 * the 5000 band's walk of the sixteen hyperlink slots.
 */
int nov_misn_avail_stel_ok(const nov_misn *m, const nov_misn_place *where)
{
    nov_i16 v;
    nov_i16 govt;
    const nov_govt_table *gt;

    if (m == NULL) {
        return 0;
    }
    v = m->avail_stel;
    if (v == -1) {
        return 1;
    }
    if (v >= 128 && v <= 2175) {
        return where == NULL || v == where->spob_id;
    }
    if (where == NULL) {
        return 1;
    }
    govt = where->spob_govt;
    gt = where->govts;
    if (v >= 5000 && v <= 7047) {
        int i;

        if (where->links == NULL) {
            return 1;
        }
        for (i = 0; i < where->link_count; i++) {
            if (where->links[i] == (nov_i16)(v - 5000)) {
                return 1;
            }
        }
        return 0;
    }
    if (v >= 9999 && v <= 10255) {
        return govt == avail_stel_govt(v, 10000);
    }
    if (v >= 15000 && v <= 15255) {
        return gt != NULL &&
               nov_govt_allied(gt, avail_stel_govt(v, 15000), govt);
    }
    if (v >= 20000 && v <= 20255) {
        return govt != avail_stel_govt(v, 20000);
    }
    if (v >= 25000 && v <= 25255) {
        return gt != NULL &&
               nov_govt_enemy(gt, avail_stel_govt(v, 25000), govt);
    }
    if (v >= 30000 && v <= 30255) {
        return gt != NULL &&
               nov_govt_classmate(gt, avail_stel_govt(v, 30000), govt);
    }
    if (v >= 31000 && v <= 31255) {
        return gt == NULL ||
               !nov_govt_classmate(gt, avail_stel_govt(v, 31000), govt);
    }
    return 0;
}

/*
 * PE: FUN_00441b40 [MisnAvail] — subset, the AvailRecord half of the gate,
 * including the -32000 / -32001 dominate sentinels.
 */
int nov_misn_avail_record_ok(nov_i16 avail_record,
                             int legal,
                             int dominated_this_spob,
                             int dominated_any)
{
    if (avail_record == 0) {
        return 1; /* ignored */
    }
    if (avail_record == (nov_i16)-32000) {
        return dominated_this_spob ? 1 : 0;
    }
    if (avail_record == (nov_i16)-32001) {
        return dominated_any ? 1 : 0;
    }
    if (avail_record > 0) {
        return legal >= (int)avail_record ? 1 : 0;
    }
    /* Negative: record must be at least this low (more criminal). */
    return legal <= (int)avail_record ? 1 : 0;
}

/*
 * AvailRating is measured in RATING POINTS, not in kills. The PE compares
 * against DAT_00735444, the strength-weighted accumulator that also feeds
 * the eleven rating labels — one point for a kill under strength 5, the
 * ship's strength otherwise. Reading it as a kill count makes the 222
 * shipped missions that gate on it far harder than intended: twelve of
 * them ask for 10000 or more.
 *
 * PE: FUN_00441b40 @ 00441ec8 — match, its 32-bit compare.
 */
int nov_misn_avail_rating_ok(nov_i16 avail_rating, int rating_points)
{
    if (avail_rating < 1) {
        return 1; /* PE passes on <= 0, and the Bible's -1 with it */
    }
    return rating_points >= (int)avail_rating ? 1 : 0;
}

/*
 * Flags 0x0008 — the mission takes 100 units of fuel when it
 * auto-aborts, and the Bible will not offer it to a player who has not
 * got them.
 *
 * PE: FUN_00441b40 — match, its float compare of the player's fuel
 * against 100 under the flag test.
 */
int nov_misn_offer_wants_fuel(const nov_misn *m, int fuel)
{
    if (m == NULL || (m->flags & NOV_MISN_FLAG_TAKES_FUEL) == 0u) {
        return 1;
    }
    return fuel >= 100;
}

/*
 * Flags2 0x0001 — do not offer it if the hold cannot take the cargo,
 * even when the pickup comes later.
 *
 * PE: FUN_00441b40 — match, its free-space compare against CargoQty.
 */
int nov_misn_offer_fits_hold(const nov_misn *m, const nov_pilot *pilot)
{
    if (m == NULL || pilot == NULL ||
        (m->flags2 & NOV_MISN_FLAG2_NEED_HOLD) == 0u || m->cargo_qty <= 0) {
        return 1;
    }
    return nov_pilot_cargo_free(pilot) >= (int)m->cargo_qty;
}

/*
 * What the mission costs to take on. PayVal at -50000 and below is a
 * charge rather than a payment: -50001 is one credit.
 *
 * PE: FUN_0043f100 — match, its `credits -= -50000 - PayVal`.
 */
int nov_misn_offer_cost(const nov_misn *m)
{
    if (m == NULL || m->pay_val >= -50000) {
        return 0;
    }
    return -50000 - (int)m->pay_val;
}

/*
 * PE: FUN_00441b40 — match, its cash test against that cost.
 */
int nov_misn_offer_affordable(const nov_misn *m, const nov_pilot *pilot)
{
    if (pilot == NULL) {
        return 1;
    }
    return pilot->credits >= nov_misn_offer_cost(m);
}

/*
 * PE: FUN_00441b40 — match, its two InherentAI tests (`< 3` for the
 * cargo hulls, `> 2` for the warships) against the player's class.
 */
int nov_misn_offer_ship_ok(const nov_misn *m, nov_i16 inherent_ai)
{
    if (m == NULL) {
        return 1;
    }
    if ((m->flags & NOV_MISN_FLAG_NO_CARGO_SHIP) != 0u && inherent_ai < 3) {
        return 0;
    }
    if ((m->flags & NOV_MISN_FLAG_NO_WARSHIP) != 0u && inherent_ai > 2) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_00441b40 — close, its two destination-system tests. The PE
 * runs each system through FUN_0046b9b0 first, which swaps in the
 * sÿst's alias at +0xba when it has one; no CE system does, so the
 * identity we use agrees on the shipped data.
 */
int nov_misn_offer_dest_elsewhere(const nov_misn *m,
                                  const nov_i16 *spob_syst,
                                  nov_i16 syst_id)
{
    int k;
    nov_i16 stel[2];

    if (m == NULL || spob_syst == NULL || syst_id < 0) {
        return 1;
    }
    /* A mission pinned to one stellar is placed on purpose. */
    if (m->avail_stel >= 128 && m->avail_stel <= 2175) {
        return 1;
    }
    stel[0] = m->travel_stel;
    stel[1] = m->return_stel;
    for (k = 0; k < 2; k++) {
        nov_i16 sy;

        if (stel[k] < 128 || stel[k] > 2175) {
            continue; /* a band, not a stellar; resolved later */
        }
        /* Rebased: the map is indexed by `spöb id - 128`. */
        sy = spob_syst[stel[k] - 128];
        if (sy >= 0 && sy == syst_id) {
            return 0;
        }
    }
    return 1;
}

/*
 * Recompute the pilot's mission-cargo tonnage from the log. Everything
 * that loads or drops keeps it current as it goes; this is for the one
 * place that cannot — restoring a pilot file, where the slots arrive
 * already carrying.
 *
 * PE: none — the PE reads the mission table live in GetCargoUsed, so it
 * has nothing to keep in step.
 */
void nov_misn_sync_cargo(const nov_misn_log *log, nov_pilot *pilot)
{
    int i;
    int tons = 0;

    if (pilot == NULL) {
        return;
    }
    if (log != NULL) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            const nov_misn_active *a = &log->active[i];

            if (a->used && a->cargo_qty > 0 && a->cargo_picked &&
                !a->cargo_dropped) {
                tons += a->cargo_qty;
            }
        }
    }
    pilot->misn_cargo = tons;
}

/*
 * PE: FUN_00441b40 — match, the sixteen-slot walk that ends it.
 */
int nov_misn_is_running(const nov_misn_log *log, nov_i16 id)
{
    int i;

    if (log == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        if (log->active[i].used && log->active[i].def.id == id) {
            return 1;
        }
    }
    return 0;
}

/* Defined below, next to the accept path that first needed them. */
static nov_i16 resolve_stel(nov_i16 code,
                            nov_i16 accept_spob,
                            nov_i16 avoid2,
                            const nov_store *store,
                            unsigned seed,
                            const struct nov_govt_table *gt);
static int resolve_cargo_type(const nov_misn *def, unsigned seed);
static int resolve_cargo_qty(const nov_misn *def, unsigned seed);

/*
 * Every mission this port could offer right now.
 *
 * PE: FUN_0043cf00 [MisnRebuildAvailable] — close, the PE keeps one
 * priority-sorted available list for the whole galaxy and hands out a
 * single offer at a time (FUN_00448670); we filter a fresh list per port.
 */
/* Defined below; the pool and the per-surface list share it. */
static int build_offer_list(nov_misn_offer *out,
                            int max_out,
                            const nov_store *store,
                            nov_i16 spob_id,
                            int avail_loc,
                            const nov_misn_avail *who);

/*
 * PE: FUN_0043cf00 — subset, the clear at the head of its rebuild.
 */
void nov_misn_pool_init(nov_misn_pool *p)
{
    if (p == NULL) {
        return;
    }
    p->count = 0;
    p->spob_id = -1;
}

/*
 * Read the entries for one AvailLoc back out of the pool.
 *
 * The anchor is wrong and this is the corrected one: FUN_0043cf00 never
 * reads its lists — it only builds them. The exact-AvailLoc filter is in
 * FUN_00448670, whose offer walk compares
 * `param_1 == (&DAT_0077f62e)[slot * 0x96]`. The behaviour here matches
 * that; only the anchor was misattributed, and FUN_0043cf00 already
 * carries the rebuild's own claim below.
 *
 * PE: FUN_00448670 — subset, its exact-AvailLoc filter.
 */
int nov_misn_pool_select(const nov_misn_pool *p,
                         int avail_loc,
                         nov_misn_offer *out,
                         int max_out)
{
    int i;
    int n = 0;

    if (p == NULL || out == NULL || max_out <= 0) {
        return 0;
    }
    for (i = 0; i < p->count && n < max_out; i++) {
        if (p->entry[i].def.avail_loc != (nov_i16)avail_loc) {
            continue;
        }
        out[n++] = p->entry[i];
    }
    return n;
}

/*
 * PE: FUN_0043cf00 — match, its sweep over every mission id, the
 * per-entry resolve (FUN_0043d240) and the DispWeight sort. The PE
 * splits the result into two lists by AvailLoc; we keep one and filter
 * on read, which is the same set either way.
 */
void nov_misn_pool_rebuild(nov_misn_pool *p,
                           const nov_store *store,
                           nov_i16 spob_id,
                           const nov_misn_avail *who)
{
    if (p == NULL) {
        return;
    }
    p->count = build_offer_list(p->entry, NOV_MISN_POOL_MAX, store, spob_id,
                                -1, who);
    p->spob_id = spob_id;
}

/*
 * PE: FUN_00448670 — match; see nov_misn.h.
 */
void nov_misn_offer_state_init(nov_misn_offer_state *s)
{
    if (s == NULL) {
        return;
    }
    memset(s->refused, 0, sizeof(s->refused));
    s->last_loc = -1;
}

/*
 * PE: FUN_00448670 — match, its head.
 */
void nov_misn_offer_enter(nov_misn_offer_state *s, int avail_loc)
{
    if (s == NULL) {
        return;
    }
    if (avail_loc != s->last_loc) {
        /*
         * The spaceport is the exception: arriving there keeps the map,
         * so a job turned down in the bar is not handed straight back
         * by the main port screen.
         */
        if (avail_loc != NOV_MISN_OFFER_LOC_KEEPS) {
            memset(s->refused, 0, sizeof(s->refused));
        }
        s->last_loc = avail_loc;
    }
}

/*
 * Everything MisnAvail asks about the *player*, re-asked. The location,
 * the stellar and the availability roll were settled when the list was
 * built and do not change while you stand there; a control bit does,
 * and that is exactly what the PE's re-test is for.
 *
 * PE: FUN_00441b40 called with param_2 = 1 — match, the arm that
 * refreshes the cached AvailBits byte before the gate runs again.
 */
int nov_misn_offer_still_ok(const nov_misn *m, const nov_misn_avail *who)
{
    const nov_pilot *pilot;

    if (m == NULL) {
        return 0;
    }
    if (who == NULL) {
        return 1;
    }
    pilot = who->pilot;
    if (who->bits != NULL && m->avail_bits[0] != '\0' &&
        !nov_bits_eval(who->bits, m->avail_bits)) {
        return 0;
    }
    if (who->contrib != NULL && (m->require[0] != 0u || m->require[1] != 0u) &&
        ((m->require[0] & who->contrib[0]) != m->require[0] ||
         (m->require[1] & who->contrib[1]) != m->require[1])) {
        return 0;
    }
    if (pilot != NULL) {
        if (!nov_misn_avail_record_ok(m->avail_record, pilot->legal,
                                      nov_pilot_spob_dominated(pilot,
                                                               who->spob_id),
                                      nov_pilot_dominates_any(pilot))) {
            return 0;
        }
        if (!nov_misn_avail_rating_ok(m->avail_rating, pilot->rating_points)) {
            return 0;
        }
        if (!nov_misn_offer_fits_hold(m, pilot) ||
            !nov_misn_offer_affordable(m, pilot)) {
            return 0;
        }
    }
    if (!nov_misn_offer_wants_fuel(m, who->fuel) ||
        !nov_misn_offer_ship_ok(m, who->hull_ai)) {
        return 0;
    }
    if (who->hull != NULL && !nov_misn_avail_ship_ok(m, who->hull)) {
        return 0;
    }
    return !nov_misn_is_running(who->log, m->id);
}

/*
 * The same gate as nov_misn_offer_still_ok, in the PE's ship-offer mode
 * (DAT_00773eea set). Three of MisnAvail's tests change there:
 *
 *   - only AvailLoc 2 is reachable at all;
 *   - AvailStel is ignored, since you are in space rather than at any
 *     stellar;
 *   - AvailRecord's -32000 / -32001 dominate sentinels FAIL: their arm
 *     of the ladder is gated on the ship-mode flag being clear, so out
 *     here they fall through to the numeric record test.
 *
 * The hold is checked either way, and in ship mode without the Flags2
 * 0x0001 opt-in: the only exemption is a mission with no cargo.
 *
 * PE: FUN_00441b40 — match, its DAT_00773eea arms.
 */
int nov_misn_offer_from_ship_ok(const nov_misn *m, const nov_misn_avail *who)
{
    if (m == NULL || m->avail_loc != NOV_MISN_LOC_SHIP) {
        return 0;
    }
    if (who == NULL) {
        return 1;
    }
    if (who->bits != NULL && m->avail_bits[0] != '\0' &&
        !nov_bits_eval(who->bits, m->avail_bits)) {
        return 0;
    }
    if (who->contrib != NULL && (m->require[0] != 0u || m->require[1] != 0u) &&
        ((m->require[0] & who->contrib[0]) != m->require[0] ||
         (m->require[1] & who->contrib[1]) != m->require[1])) {
        return 0;
    }
    if (who->pilot != NULL) {
        /*
         * The dominate sentinels have NO ship-mode arm: the PE's
         * else-if ladder gates its sentinel case on the ship-mode flag
         * being CLEAR, so out here -32000/-32001 fall through to the
         * plain numeric test and demand a legal record that low —
         * effectively never. Reading the ladder as an exemption offered
         * dominate-gated përs missions to a player who dominates
         * nothing.
         */
        if (m->avail_record < (nov_i16)-31999) {
            if (who->pilot->legal > (int)m->avail_record) {
                return 0;
            }
        } else if (!nov_misn_avail_record_ok(m->avail_record,
                                             who->pilot->legal, 0, 0)) {
            return 0;
        }
        if (!nov_misn_avail_rating_ok(m->avail_rating,
                                      who->pilot->rating_points)) {
            return 0;
        }
        /* Always, not only under Flags2 0x0001. */
        if (m->cargo_qty > 0 &&
            nov_pilot_cargo_free(who->pilot) < m->cargo_qty) {
            return 0;
        }
        if (!nov_misn_offer_affordable(m, who->pilot)) {
            return 0;
        }
    }
    if (!nov_misn_offer_wants_fuel(m, who->fuel) ||
        !nov_misn_offer_ship_ok(m, who->hull_ai)) {
        return 0;
    }
    if (who->hull != NULL && !nov_misn_avail_ship_ok(m, who->hull)) {
        return 0;
    }
    return !nov_misn_is_running(who->log, m->id);
}

/*
 * The destination probe at the end of MisnAvail (FUN_00441b40): after
 * the ten availability flags pass, the PE resolves both destinations
 * and kills the offer if either cannot be placed. The probe runs for
 * any band that promises a place — -2, -3 or any positive code; the
 * PE's resolver has no arm at all for 1..127, 2176..9998 or >= 32000,
 * so those always reject. Negative sentinels other than -2/-3 promise
 * nothing and pass untested.
 *
 * PE: FUN_00441b40 [MisnAvail] — subset, its destination probe.
 */
static int misn_dest_placed(const nov_misn *m,
                            nov_i16 travel_spob,
                            nov_i16 return_spob)
{
    if ((m->travel_stel == -2 || m->travel_stel == -3 ||
         m->travel_stel > 0) &&
        travel_spob == -1) {
        return 0;
    }
    if ((m->return_stel == -2 || m->return_stel == -3 ||
         m->return_stel > 0) &&
        return_spob == -1) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_00448670 — match, its scan, including the MisnAvail re-test
 * on every candidate.
 */
int nov_misn_offer_next(const nov_misn_pool *pool,
                        const nov_misn_offer_state *s,
                        int avail_loc,
                        const nov_misn_avail *who)
{
    int i;

    if (pool == NULL) {
        return -1;
    }
    for (i = 0; i < pool->count; i++) {
        int id = (int)pool->entry[i].def.id - 128;

        if (pool->entry[i].def.avail_loc != (nov_i16)avail_loc) {
            continue;
        }
        if (s != NULL && id >= 0 && id < NOV_MISN_POOL_MAX &&
            s->refused[id]) {
            continue;
        }
        if (!nov_misn_offer_still_ok(&pool->entry[i].def, who)) {
            continue;
        }
        /* The PE's re-test is all of MisnAvail, destination probe included. */
        if (!misn_dest_placed(&pool->entry[i].def, pool->entry[i].travel_spob,
                              pool->entry[i].return_spob)) {
            continue;
        }
        return i;
    }
    return -1;
}

/*
 * PE: FUN_00448670 — match, its DAT_00773eed write.
 */
void nov_misn_offer_mark_refused(nov_misn_offer_state *s, nov_i16 misn_id)
{
    int id = (int)misn_id - 128;

    if (s == NULL || id < 0 || id >= NOV_MISN_POOL_MAX) {
        return;
    }
    s->refused[id] = 1;
}

/*
 * PE: FUN_00448670 — match, the tail shift that closes the gap.
 */
void nov_misn_pool_remove(nov_misn_pool *p, nov_i16 misn_id)
{
    int i;

    if (p == NULL) {
        return;
    }
    for (i = 0; i < p->count; i++) {
        if (p->entry[i].def.id != misn_id) {
            continue;
        }
        for (; i + 1 < p->count; i++) {
            p->entry[i] = p->entry[i + 1];
        }
        p->count--;
        return;
    }
}

/*
 * One port surface's slice of the list. Kept as the old entry point for
 * the fixtures and for any caller that wants a single AvailLoc without
 * standing up a pool.
 *
 * PE: FUN_0043cf00 — subset, a rebuild followed by one list's read.
 */
int nov_misn_build_offers(nov_misn_offer *out,
                          int max_out,
                          const nov_store *store,
                          nov_i16 spob_id,
                          int avail_loc,
                          const nov_misn_avail *who)
{
    return build_offer_list(out, max_out, store, spob_id, avail_loc, who);
}

/*
 * Walk every mission id, keep the ones MisnAvail allows here, resolve
 * each one's destinations and cargo, and order the result by DispWeight.
 * `avail_loc` of -1 keeps every location, which is what the pool wants.
 *
 * PE: FUN_00441b40 [MisnAvail] + FUN_0043d240 + the DispWeight sort at
 * the end of FUN_0043cf00.
 */
static int build_offer_list(nov_misn_offer *out,
                            int max_out,
                            const nov_store *store,
                            nov_i16 spob_id,
                            int avail_loc,
                            const nov_misn_avail *who)
{
    nov_type t;
    int id;
    int n = 0;
    int legal = 0;
    int rating = 0;
    int dom_any = 0;
    int dom_this = 0;
    const nov_bits *bits = who != NULL ? who->bits : NULL;
    const nov_pilot *pilot = who != NULL ? who->pilot : NULL;
    const nov_u32 *contrib = who != NULL ? who->contrib : NULL;
    const nov_misn_log *log = who != NULL ? who->log : NULL;
    int fuel = who != NULL ? who->fuel : 0;
    nov_i16 hull_ai = who != NULL ? who->hull_ai : 0;

    if (out == NULL || store == NULL || max_out <= 0) {
        return 0;
    }
    if (pilot != NULL) {
        legal = pilot->legal;
        rating = pilot->rating_points;
        dom_any = nov_pilot_dominates_any(pilot);
        if (nov_pilot_spob_dominated(pilot, spob_id)) {
            dom_this = 1;
        }
    }
    (void)nov_type_parse("misn", &t);

    for (id = 128; id < 1128 && n < max_out; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_misn m;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_misn_parse(&m, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (avail_loc >= 0 && m.avail_loc != (nov_i16)avail_loc) {
            continue;
        }
        if (!nov_misn_avail_stel_ok(
                &m, who != NULL ? &(nov_misn_place){
                                      .spob_id = spob_id,
                                      .spob_govt = who->spob_govt,
                                      .govts = who->govts,
                                      .links = who->syst_links,
                                      .link_count = who->syst_link_count}
                                : NULL)) {
            continue;
        }
        if (!nov_misn_roll_ok(&m, who != NULL ? who->rolls : NULL)) {
            continue;
        }
        /* PE AvailBits test expression (Bible); empty → true. */
        if (bits != NULL && m.avail_bits[0] != '\0' &&
            !nov_bits_eval(bits, m.avail_bits)) {
            continue;
        }
        /*
         * Bible Require vs the player's Contribute mask — the Sigma
         * bulk-delivery chains gate on hull bits (PE MisnAvail 00441b40
         * hands the pair to TestRequire 0046cd80).
         */
        if (contrib != NULL &&
            (m.require[0] != 0u || m.require[1] != 0u) &&
            ((m.require[0] & contrib[0]) != m.require[0] ||
             (m.require[1] & contrib[1]) != m.require[1])) {
            continue;
        }
        /* Bible AvailRecord / AvailRating (when pilot provided). */
        if (pilot != NULL) {
            if (!nov_misn_avail_record_ok(m.avail_record, legal, dom_this,
                                          dom_any)) {
                continue;
            }
            if (!nov_misn_avail_rating_ok(m.avail_rating, rating)) {
                continue;
            }
        }
        if (who != NULL && !nov_misn_offer_wants_fuel(&m, fuel)) {
            continue;
        }
        if (pilot != NULL && (!nov_misn_offer_fits_hold(&m, pilot) ||
                              !nov_misn_offer_affordable(&m, pilot))) {
            continue;
        }
        if (who != NULL && (!nov_misn_offer_ship_ok(&m, hull_ai) ||
                            !nov_misn_avail_ship_ok(&m, who->hull))) {
            continue;
        }
        if (who != NULL &&
            !nov_misn_offer_dest_elsewhere(&m, who->spob_syst, who->syst_id)) {
            continue;
        }
        if (nov_misn_is_running(log, m.id)) {
            continue;
        }
        out[n].def = m;
        out[n].active_slot = -1;
        /*
         * Resolve where it sends you now, not at accept. The PE's
         * FUN_0043d240 does this for every id that survives the filter,
         * and the briefing reads the answer — a mission whose TravelStel
         * is a band code has to name a real planet in its text.
         */
        {
            unsigned seed = (unsigned)m.id * 31u + (unsigned)spob_id * 17u;

            out[n].travel_spob =
                resolve_stel(m.travel_stel, spob_id, (nov_i16)-1, store, seed,
                             who != NULL ? who->govts : NULL);
            out[n].return_spob =
                resolve_stel(m.return_stel, spob_id, out[n].travel_spob,
                             store, seed + 99u,
                             who != NULL ? who->govts : NULL);
            /*
             * A destination that could not be placed kills the offer
             * (misn_dest_placed) — it used to be listed anyway, with a
             * travel spöb of -1 and a briefing that could not say where
             * you were going.
             */
            if (!misn_dest_placed(&m, out[n].travel_spob,
                                  out[n].return_spob)) {
                continue;
            }
            out[n].cargo_type = (nov_i16)resolve_cargo_type(&m, seed);
            out[n].cargo_qty = (nov_i16)resolve_cargo_qty(&m, seed + 3u);
        }
        n++;
    }
    /*
     * Highest DispWeight first (PE FUN_0043cf00's repeated
     * highest-weight sweep over its two lists). The sweep emits every
     * entry at the current threshold in list order before lowering it,
     * so ties keep resource order — a STABLE descending sort. The
     * swap-selection loop this replaces was not: on weights [2,3,2,4]
     * it put the second 2 ahead of the first. This is how the seven
     * tutorial missions, all at weight 100, reach the top of a new
     * pilot's bar in resource order.
     */
    {
        int a;
        int b;

        for (a = 1; a < n; a++) {
            nov_misn_offer tmp = out[a];

            for (b = a;
                 b > 0 && out[b - 1].def.disp_weight < tmp.def.disp_weight;
                 b--) {
                out[b] = out[b - 1];
            }
            out[b] = tmp;
        }
    }
    return n;
}

/*
 * PE: FUN_0043d510 — subset, the "any inhabited stellar" arm of the PE's
 * stellar resolver.
 */
/* What a destination band asks of a candidate stellar's government. */
typedef enum stel_govt_test {
    STEL_ANY = 0,
    STEL_IS,       /* of this government */
    STEL_ALLY,     /* of one of its allies */
    STEL_NOT,      /* of anybody but it */
    STEL_ENEMY,    /* of one of its enemies */
    STEL_CLASS,    /* of it or one of its classmates */
    STEL_NOT_CLASS /* of neither */
} stel_govt_test;

/*
 * A random stellar that can be landed on (or, for the -3 band, one that
 * cannot), filtered by what the band asks of its government.
 *
 * PE: FUN_0043d510 — subset, the candidate sweep. The PE walks its
 * resident spöb table; we re-read the resources and cap the shortlist.
 * Still unmodelled are the per-candidate live/destroyed byte (spob+0x44),
 * the destination system's visibility byte (syst+0x1eb), the flags1
 * 0x20/0x10 gates, and the same-or-adjacent-system rejection
 * (FUN_00468b50) — all of which need per-spob runtime state or the
 * system graph this sweep does not carry.
 */
static nov_i16 pick_random_stel(const nov_store *store,
                                nov_i16 avoid_spob,
                                nov_i16 avoid_spob2,
                                unsigned seed,
                                int want_landable,
                                stel_govt_test test,
                                nov_i16 govt,
                                const nov_govt_table *gt)
{
    nov_type t;
    int id;
    nov_i16 found[128];
    int n = 0;

    (void)nov_type_parse("spob", &t);
    for (id = 128; id < 2176 && n < 128; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;
        int ok;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_spob_parse(&sp, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (nov_spob_can_land(&sp) != (want_landable ? 1 : 0)) {
            continue;
        }
        /* The two ends of a mission can never coincide. */
        if (sp.id == avoid_spob || sp.id == avoid_spob2) {
            continue;
        }
        /*
         * The PE excludes transit bodies (is-a-port = landable AND not
         * Flags2 0x3000) — you cannot be sent to a hypergate.
         */
        if ((sp.flags2 & 0x3000u) != 0u) {
            continue;
        }
        /*
         * The ally/enemy/class bands are gated on the stellar naming a
         * real government that is NOT the reference one — the PE's
         * (sVar1 != -1) && (iVar7 != sVar1). Without it the relation
         * tests answer true on identity, sending an "ally world" run to
         * the government's own capital or an unaffiliated rock.
         */
        switch (test) {
        case STEL_IS:
            ok = sp.government == govt;
            break;
        case STEL_NOT:
            ok = sp.government != govt;
            break;
        case STEL_ALLY:
            ok = gt != NULL && sp.government >= 0 && sp.government != govt &&
                 nov_govt_allied(gt, govt, sp.government);
            break;
        case STEL_ENEMY:
            ok = gt != NULL && sp.government >= 0 && sp.government != govt &&
                 nov_govt_enemy(gt, govt, sp.government);
            break;
        case STEL_CLASS:
            ok = gt != NULL && sp.government >= 0 && sp.government != govt &&
                 nov_govt_classmate(gt, govt, sp.government);
            break;
        case STEL_NOT_CLASS:
            ok = gt == NULL || !nov_govt_classmate(gt, govt, sp.government);
            break;
        default:
            ok = 1;
            break;
        }
        if (!ok) {
            continue;
        }
        found[n++] = sp.id;
    }
    if (n <= 0) {
        return -1;
    }
    return found[(seed * 7u + 13u) % (unsigned)n];
}

/*
 * Resolve a TravelStel / ReturnStel code to a concrete spöb id.
 *
 * PE: FUN_0043d510 — subset, the codes the engine uses; the PE resolves
 * the whole Bible band set and warns when it finds nothing.
 */
static nov_i16 resolve_stel(nov_i16 code,
                            nov_i16 accept_spob,
                            nov_i16 avoid2,
                            const nov_store *store,
                            unsigned seed,
                            const nov_govt_table *gt)
{
    unsigned s2 = seed + (unsigned)(int)code;

    if (code == -1) {
        return -1;
    }
    if (code == -4) {
        return accept_spob;
    }
    if (code == -2) {
        return pick_random_stel(store, accept_spob, avoid2, seed, 1,
                                STEL_ANY, -1, gt);
    }
    if (code == -3) {
        /* The Bible's -3 is a random *uninhabited* planet. */
        return pick_random_stel(store, accept_spob, avoid2, seed, 0,
                                STEL_ANY, -1, gt);
    }
    if (code >= 128 && code <= 2175) {
        return code;
    }
    /*
     * The government bands. Each names a government and asks for a
     * random stellar standing in some relation to it; we used to send
     * the player to any inhabited world at all, so a run for the
     * Federation could land you on an Auroran one.
     *
     * The government is named by INDEX here exactly as it is in
     * AvailStel, so avail_stel_govt does the rebase — pick_random_stel
     * compares against the stellar's raw gövt id.
     */
    if (code >= 9999 && code <= 10255) {
        return pick_random_stel(store, accept_spob, avoid2, s2, 1, STEL_IS,
                                avail_stel_govt(code, 10000), gt);
    }
    if (code >= 15000 && code <= 15255) {
        return pick_random_stel(store, accept_spob, avoid2, s2, 1, STEL_ALLY,
                                avail_stel_govt(code, 15000), gt);
    }
    if (code >= 20000 && code <= 20255) {
        return pick_random_stel(store, accept_spob, avoid2, s2, 1, STEL_NOT,
                                avail_stel_govt(code, 20000), gt);
    }
    if (code >= 25000 && code <= 25255) {
        return pick_random_stel(store, accept_spob, avoid2, s2, 1, STEL_ENEMY,
                                avail_stel_govt(code, 25000), gt);
    }
    if (code >= 30000 && code <= 30255) {
        return pick_random_stel(store, accept_spob, avoid2, s2, 1, STEL_CLASS,
                                avail_stel_govt(code, 30000), gt);
    }
    if (code >= 31000 && code <= 31255) {
        return pick_random_stel(store, accept_spob, avoid2, s2, 1, STEL_NOT_CLASS,
                                avail_stel_govt(code, 31000), gt);
    }
    return -1;
}

/*
 * Resolve cargo type 0–5 or -1 (none).
 *
 * Resolve cargo type 0–5 or -1 (none).
 *
 * PE: FUN_0043d490 — close, the PE takes 0..999 literally, 1000 as
 * random(6) and everything else as none; ours also accepts 10000 and
 * folds ids above 5 back into range.
 */
static int resolve_cargo_type(const nov_misn *def, unsigned seed)
{
    int t;
    if (def == NULL) {
        return -1;
    }
    t = (int)def->cargo_type;
    /*
     * Bible CargoType: "-1 no special cargo for this mission". It is the
     * type that decides, not the quantity — a quantity alongside -1 is
     * malformed, and no CE mission does it.
     */
    if (t == -1) {
        return -1;
    }
    if (t >= 0 && t < NOV_CARGO_TYPES) {
        return t;
    }
    /* Bible 1000 = random standard; CE also uses 10000 in some plugins. */
    if (t == 1000 || t == 10000) {
        return (int)((seed * 3u + (unsigned)def->id) % (unsigned)NOV_CARGO_TYPES);
    }
    if (t > 5 && t < 256) {
        return t % NOV_CARGO_TYPES;
    }
    return -1;
}

/*
 * A negative CargoQty means "somewhere around this much".
 *
 * The PE computes `rnd(n) + n / 2` with the halving TRUNCATED —
 * 0043d4c0's `CMP ECX,0x80000000 / SBB ECX,-0x1 / SAR ECX,0x1` is the
 * signed divide-by-two idiom, and Ghidra renders it as `((n + 1) -
 * (n < 0x80000000)) >> 1`, which reads like `(n + 1) / 2` and is not.
 * The same rendering hid an identical off-by-one in fail_mission.
 *
 * So the span runs [n/2, n/2 + n - 1] — n outcomes, not the symmetric
 * 2*spread+1 this used to draw from.
 *
 * PE: FUN_0043d4c0 — match.
 */
static int resolve_cargo_qty(const nov_misn *def, unsigned seed)
{
    int q;
    int base;
    int spread;
    if (def == NULL) {
        return 0;
    }
    q = (int)def->cargo_qty;
    if (q == -1 || q == 0) {
        return 0;
    }
    if (q > 0) {
        return q;
    }
    /* <= -2: rnd(n) + n/2, the halving truncated. */
    base = -q;
    if (base < 1) {
        base = 1;
    }
    spread = base / 2;
    return spread + (int)((seed + (unsigned)def->id) % (unsigned)base);
}

/*
 * PE: none — a bounds check over our own cargo array.
 */
static int mission_needs_cargo(const nov_misn_active *a)
{
    /*
     * cargo_type indexes nov_pilot.cargo[NOV_CARGO_TYPES] and can arrive
     * from a pilot file or a plug-in mïsn, so the upper bound matters as
     * much as the lower one. drop_mission_cargo checks both; this must
     * agree with it or the two disagree about the same slot.
     */
    return a != NULL && a->cargo_qty > 0 && a->cargo_type >= 0 &&
           a->cargo_type < NOV_CARGO_TYPES;
}

/*
 * PE: FUN_004438d0 — subset, the pickup half ("doing mission cargo
 * pickup"); the PE also puts up the hold-full dialog.
 */
static int try_add_mission_cargo(nov_misn_active *a, nov_pilot *pilot)
{
    int free_c;
    if (a == NULL || pilot == NULL || !mission_needs_cargo(a)) {
        return 1;
    }
    if (a->cargo_picked) {
        return 1;
    }
    free_c = nov_pilot_cargo_free(pilot);
    if (free_c < a->cargo_qty) {
        printf("Mission \"%s\": need %d t cargo free (have %d).\n", a->def.name,
               a->cargo_qty, free_c);
        return 0;
    }
    /*
     * The tonnage stays the mission's own (PE mïsn runtime +0x14). It
     * never enters the six commodity holds, so the trade centre cannot
     * sell it and a second mission carrying the same commodity keeps a
     * separate pile.
     */
    a->cargo_picked = 1;
    pilot->misn_cargo += a->cargo_qty;
    printf("Mission \"%s\": loaded %d t %s.\n", a->def.name, a->cargo_qty,
           nov_trade_name(a->cargo_type));
    nov_notify("Loaded %d tons of %s.", a->cargo_qty,
               nov_trade_name(a->cargo_type));
    return 1;
}

/*
 * PE: FUN_004438d0 — subset, the dropoff half ("doing mission cargo
 * dropoff").
 */
static void drop_mission_cargo(nov_misn_active *a, nov_pilot *pilot)
{
    int have;
    if (a == NULL || pilot == NULL || !a->cargo_picked || a->cargo_dropped) {
        return;
    }
    if (a->cargo_type < 0 || a->cargo_type >= NOV_CARGO_TYPES) {
        a->cargo_dropped = 1;
        a->cargo_picked = 0;
        return;
    }
    have = pilot->misn_cargo;
    pilot->misn_cargo = have >= a->cargo_qty ? have - a->cargo_qty : 0;
    a->cargo_dropped = 1;
    /* Keep cargo_picked=1 so goal check still sees pickup history. */
    printf("Mission \"%s\": unloaded cargo.\n", a->def.name);
    nov_notify("Cargo delivered.");
}

/*
 * PE: none — frees one of our own log slots; the PE clears its slot flag
 * inline at each exit path.
 */
static void clear_active_slot(nov_misn_log *log, int i)
{
    if (log == NULL || i < 0 || i >= NOV_MISN_ACTIVE_MAX) {
        return;
    }
    if (log->active[i].used) {
        log->active[i].used = 0;
        if (log->active_count > 0) {
            log->active_count--;
        }
    }
}

/* Depth guard for On* side-effects that start/abort other missions. */
static int s_set_fx_depth;

/*
 * PE: none — the PE keeps all 1000 mïsn records resident and indexes them;
 * we re-read the resource.
 */
static int load_misn_def(const nov_store *store, nov_i16 id, nov_misn *out)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (store == NULL || out == NULL || id < 128) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("misn", &t);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    return nov_misn_parse(out, id, ref->name, blob, (size_t)len);
}

static void fail_mission(nov_misn_log *log,
                         int i,
                         nov_pilot *pilot,
                         const char *why,
                         const nov_misn_world *world);

/*
 * Apply Bible set-expression side-effects from ctx after nov_bits_apply_ctx.
 * G/D: outfit inventory. A/F: abort/fail active mission by def.id.
 * S: load mïsn id from world->store and nov_misn_accept.
 * skip_slot: active slot being completed/failed (not targeted by A/F).
 * do_starts: process Sxxx (after freeing the completed slot when possible).
 *
 * PE: FUN_00449370 — subset, only the operators that reach outside the bit
 * array (G/D/S/A/F/K/L); the PE performs each one inline as it walks the
 * set expression.
 */
static void process_set_fx(nov_misn_log *log,
                           nov_pilot *pilot,
                           const nov_misn_world *world,
                           nov_bits_ctx *ctx,
                           int skip_slot,
                           int do_starts)
{
    int i;
    int j;
    const nov_store *store = world != NULL ? world->store : NULL;

    if (ctx == NULL || s_set_fx_depth > 6) {
        return;
    }
    s_set_fx_depth++;

    /*
     * The operators that reach past the pilot into the live world. The
     * PE runs them inline; we hand them to whatever the app installed,
     * and do nothing when that is nothing.
     */
    {
        const nov_scriptfx *fx = nov_scriptfx_get();

        if (fx != NULL) {
            if (ctx->ship_change >= 0 && fx->change_ship != NULL) {
                fx->change_ship((nov_i16)ctx->ship_change,
                                ctx->ship_change_mode);
            }
            if (ctx->rename_str >= 0 && fx->rename_ship != NULL) {
                fx->rename_ship((nov_i16)ctx->rename_str);
            }
            for (i = 0; i < ctx->n_destroy_spob; i++) {
                if (fx->destroy_spob != NULL) {
                    fx->destroy_spob((nov_i16)ctx->destroy_spob[i]);
                }
            }
            for (i = 0; i < ctx->n_regen_spob; i++) {
                if (fx->regen_spob != NULL) {
                    fx->regen_spob((nov_i16)ctx->regen_spob[i]);
                }
            }
            /*
             * The move goes last: it rebuilds system state, and the
             * others want the system they were written against.
             */
            if (ctx->move_syst >= 0 && fx->move_player != NULL) {
                fx->move_player((nov_i16)ctx->move_syst, ctx->move_syst_mode);
            }
        }
    }

    if (pilot != NULL) {
        for (i = 0; i < ctx->n_grant_outf; i++) {
            (void)nov_pilot_add_outf(pilot, (nov_i16)ctx->grant_outf[i], 1, 0);
        }
        for (i = 0; i < ctx->n_delete_outf; i++) {
            (void)nov_pilot_remove_outf(pilot, (nov_i16)ctx->delete_outf[i], 1,
                                        NULL);
        }
    }

    if (log != NULL) {
        for (i = 0; i < ctx->n_abort_misn; i++) {
            nov_i16 mid = (nov_i16)ctx->abort_misn[i];
            for (j = 0; j < NOV_MISN_ACTIVE_MAX; j++) {
                if (j == skip_slot) {
                    continue;
                }
                if (log->active[j].used && log->active[j].def.id == mid) {
                    /* Force abort even if can_abort==0 for Axxx script ops. */
                    nov_misn_active *a = &log->active[j];
                    char on_ab[256];
                    if (a->cargo_picked && !a->cargo_dropped) {
                        drop_mission_cargo(a, pilot);
                    }
                    printf("Mission aborted by script: \"%s\" (A%d)\n",
                           a->def.name, (int)mid);
                    on_ab[0] = '\0';
                    if (a->def.on_abort[0] != '\0') {
                        snprintf(on_ab, sizeof(on_ab), "%s", a->def.on_abort);
                    }
                    clear_active_slot(log, j);
                    if (pilot != NULL && on_ab[0] != '\0' && s_set_fx_depth < 6) {
                        nov_bits_ctx sub;
                        nov_bits_ctx_init(&sub);
                        (void)nov_bits_apply_ctx(&pilot->bits, on_ab, &sub);
                        process_set_fx(log, pilot, world, &sub, -1, 0);
                    }
                }
            }
        }
        for (i = 0; i < ctx->n_fail_misn; i++) {
            nov_i16 mid = (nov_i16)ctx->fail_misn[i];
            for (j = 0; j < NOV_MISN_ACTIVE_MAX; j++) {
                if (j == skip_slot) {
                    continue;
                }
                if (log->active[j].used && log->active[j].def.id == mid) {
                    fail_mission(log, j, pilot, "script F", world);
                }
            }
        }
    }

    if (do_starts && log != NULL) {
        for (i = 0; i < ctx->n_start_misn; i++) {
            nov_misn def;
            int slot;
            nov_i16 mid = (nov_i16)ctx->start_misn[i];
            if (store == NULL) {
                printf("  S%d: skipped (no store in world ctx)\n", (int)mid);
                continue;
            }
            if (load_misn_def(store, mid, &def) != NOV_OK) {
                printf("  S%d: mission not found in store\n", (int)mid);
                continue;
            }
            slot = nov_misn_accept(log, &def, pilot, world);
            if (slot >= 0) {
                printf("  S%d: auto-started \"%s\" (slot %d)\n", (int)mid,
                       def.name, slot);
            } else {
                printf("  S%d: auto-start failed (roster full or cargo)\n",
                       (int)mid);
            }
        }
    }

    /*
     * Kxxx / Lxxx (PE 00449d1d / 00449d64). Granting a rank runs its
     * 0x0001 / 0x0010 sweeps over the other ranks of the same government;
     * revoking runs 0x0002 / 0x0020. See docs/re/ranks.md.
     */
    for (i = 0; i < ctx->n_rank_on; i++) {
        if (world != NULL && world->ranks != NULL) {
            nov_rank_activate(world->ranks, (nov_i16)ctx->rank_on[i]);
        }
        printf("  K%d: rank activated\n", ctx->rank_on[i]);
    }
    for (i = 0; i < ctx->n_rank_off; i++) {
        if (world != NULL && world->ranks != NULL) {
            nov_rank_deactivate(world->ranks, (nov_i16)ctx->rank_off[i]);
        }
        printf("  L%d: rank revoked\n", ctx->rank_off[i]);
    }

    s_set_fx_depth--;
}

/*
 * PE: none — a context struct the port needs because our modules do not
 * share the PE's globals.
 */
void nov_misn_world_init(nov_misn_world *w,
                         const nov_store *store,
                         nov_i16 syst_id,
                         nov_i16 spob_id,
                         nov_calendar *cal)
{
    if (w == NULL) {
        return;
    }
    w->store = store;
    w->syst_id = syst_id;
    w->spob_id = spob_id;
    w->cal = cal;
    w->ranks = NULL; /* callers that care set it after init */
    w->legal = NULL;
    w->legal_map = NULL;
}

/*
 * PE: Bible mïsn PickupMode / DropOffMode — match.
 */
static int cargo_goal_satisfied(const nov_misn_active *a)
{
    if (a == NULL) {
        return 0;
    }
    if (!mission_needs_cargo(a)) {
        return 1; /* no cargo requirement */
    }
    /* Pickup must be done (START/TRAVEL/BOARD); then dropoff if required. */
    if (mission_needs_cargo(a) && a->def.pickup_mode != NOV_MISN_PICK_NONE) {
        if (!a->cargo_picked) {
            return 0;
        }
        if (a->def.dropoff_mode == NOV_MISN_DROP_TRAVEL) {
            return a->cargo_dropped;
        }
        if (a->def.dropoff_mode == NOV_MISN_DROP_RETURN) {
            /*
             * Specific ReturnStel: cargo must be dropped there first.
             * return_spob < 0 (ReturnStel -1 / unresolved): drop deferred to
             * complete-on-any-land (CE PICK_BOARD chains 350/155/394…).
             */
            if (a->return_spob > 0) {
                return a->cargo_dropped;
            }
            return 1;
        }
        /* No dropoff mode: carrying is enough if picked */
        return a->cargo_picked;
    }
    return 1;
}

/*
 * Roll the mission ship's name and subtitle, once, at accept.
 *
 * FUN_0043f8c0 is the ~200-line install-into-slot routine and four of
 * our functions anchor it, so at most one can claim `match`. This part
 * was verified line for line — the byteswapped STR# count, rnd(count)+1,
 * the 63-byte copy into +0x6d/+0xad and the chosen index cached at
 * +0x49/+0x51 — but it is two arms of that routine, not the whole of it.
 *
 * PE: FUN_0043f8c0 — subset, its two ShipNameID/ShipSubtitle arms: read
 * the STR#'s own string count from the resource header, pick
 * rnd(count) + 1, and copy that line into the runtime record (+0x6d and
 * +0xad). Rolling here rather than at spawn is what makes the name
 * stick: the PE keeps the chosen index at +0x49/+0x51 and the ships
 * re-spawn with the same name every time the player re-enters.
 */
static void roll_ship_strings(nov_misn_active *a, const nov_store *store)
{
    a->ship_name[0] = '\0';
    a->ship_subtitle[0] = '\0';
    if (store == NULL) {
        return;
    }
    if (a->def.ship_name_id >= 128) {
        nov_strl l;

        if (nov_strl_load(&l, store, a->def.ship_name_id) == NOV_OK &&
            l.count > 0) {
            snprintf(a->ship_name, sizeof(a->ship_name), "%.63s",
                     nov_strl_get(&l, nov_rnd(l.count) + 1));
        }
    }
    if (a->def.ship_subtitle_id >= 128) {
        nov_strl l;

        if (nov_strl_load(&l, store, a->def.ship_subtitle_id) == NOV_OK &&
            l.count > 0) {
            snprintf(a->ship_subtitle, sizeof(a->ship_subtitle), "%.63s",
                     nov_strl_get(&l, nov_rnd(l.count) + 1));
        }
    }
}

/*
 * Take a mission: claim a slot, resolve its stellars and cargo, set the
 * deadline and run OnAccept.
 *
 * PE: FUN_0043f100 [MisnBegin] — close, the "beginning mission" path; the
 * PE also suppresses the offer, prints the briefing and starts the
 * mission's special ships from the same call.
 */
/*
 * PE: FUN_0043f8c0 — subset, its reads of the offer slot at DAT_00776b04
 * that FUN_0043d240 filled when the list was built. The rest of that
 * routine — the field rebase and clamp pass, the auto-abort timer rolls,
 * the six-arm ShipSyst resolution and the six description copies — is
 * elsewhere or absent; see #101.
 */
int nov_misn_accept_offer(nov_misn_log *log,
                          const nov_misn_offer *offer,
                          nov_pilot *pilot,
                          const nov_misn_world *world)
{
    int slot;

    if (offer == NULL) {
        return -1;
    }
    slot = nov_misn_accept(log, &offer->def, pilot, world);
    if (slot < 0) {
        return slot;
    }
    /*
     * Overwrite what accept re-rolled with what the offer list already
     * decided, so the mission goes where the briefing said. The cargo
     * has to be re-taken: accept loaded it against the old quantity.
     */
    {
        nov_misn_active *a = &log->active[slot];
        int had = a->cargo_picked && !a->cargo_dropped;

        if (had && pilot != NULL) {
            pilot->misn_cargo = pilot->misn_cargo >= a->cargo_qty
                                    ? pilot->misn_cargo - a->cargo_qty
                                    : 0;
        }
        a->travel_spob = offer->travel_spob;
        a->return_spob = offer->return_spob;
        a->cargo_type = offer->cargo_type;
        a->cargo_qty = offer->cargo_qty;
        if (a->travel_spob < 0 || a->def.travel_stel == -1) {
            a->visited_travel = 1;
        }
        if (had && pilot != NULL) {
            pilot->misn_cargo += a->cargo_qty;
        }
    }
    return slot;
}

/*
 * Take a mission: claim a slot, resolve its stellars and cargo, set the
 * deadline and run OnAccept. Callers holding an offer should use
 * nov_misn_accept_offer, which keeps the destinations the briefing
 * quoted; this one re-resolves, which is right for a hand-built def.
 *
 * PE: FUN_0043f100 [MisnBegin] — close, the "beginning mission" path; the
 * PE also suppresses the offer, prints the briefing and starts the
 * mission's special ships from the same call.
 */
int nov_misn_accept(nov_misn_log *log,
                    const nov_misn *def,
                    nov_pilot *pilot,
                    const nov_misn_world *world)
{
    int i;
    nov_misn_active *a;
    unsigned seed;
    nov_i16 accept_spob = world != NULL ? world->spob_id : 0;
    nov_i16 current_syst_id = world != NULL ? world->syst_id : 0;
    const nov_store *store = world != NULL ? world->store : NULL;
    const nov_calendar *cal = world != NULL ? world->cal : NULL;
    const nov_govt_table *world_govts = world != NULL ? world->govts : NULL;

    if (log == NULL || def == NULL) {
        return -1;
    }
    if (log->active_count >= NOV_MISN_ACTIVE_MAX) {
        return -1;
    }
    /*
     * One mission id can only be running once. The offer list is not the
     * only caller, and a UI that forgets to retire an accepted offer would
     * otherwise stack duplicate copies — each with its own cargo, its own
     * special ships and its own payout.
     */
    if (def->id >= 128) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            if (log->active[i].used && log->active[i].def.id == def->id) {
                return -1;
            }
        }
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        if (!log->active[i].used) {
            break;
        }
    }
    if (i >= NOV_MISN_ACTIVE_MAX) {
        return -1;
    }
    a = &log->active[i];
    memset(a, 0, sizeof(*a));
    a->used = 1;
    a->def = *def;
    a->accept_spob = accept_spob;
    seed = (unsigned)def->id * 31u + (unsigned)accept_spob * 17u +
           (unsigned)current_syst_id;
    a->travel_spob = resolve_stel(def->travel_stel, accept_spob,
                                  (nov_i16)-1, store, seed, world_govts);
    a->return_spob = resolve_stel(def->return_stel, accept_spob,
                                  a->travel_spob, store, seed + 99u,
                                  world_govts);
    if (a->travel_spob < 0 || def->travel_stel == -1) {
        a->visited_travel = 1;
    } else {
        a->visited_travel = 0;
    }

    a->cargo_type = resolve_cargo_type(def, seed);
    a->cargo_qty = resolve_cargo_qty(def, seed + 3u);
    a->cargo_picked = 0;
    a->cargo_dropped = 0;
    a->deadline_day = -1;
    a->combat_goal_done = 0;
    a->special_quota = 0;
    a->special_prog = 0;
    a->specials_spawned = 0;
    a->specials_seen = 0;
    a->accept_syst = current_syst_id;
    a->date_post_inc = (int)def->date_post_inc;
    roll_ship_strings(a, store);
    /*
     * Special-ship goals (Bible ShipGoal @38):
     *  0 Destroy → kill quota = ShipCount
     *  1 Disable → special_quota (role=2 disabled)
     *  2 Board   → special_quota (successful board of role=2)
     *  3 Escort  → keep hired wingman alive until return
     *  4 Observe → be in-system with the living specials (no cloak
     *              modeled, so presence stands in for "onscreen")
     *  5 Rescue  → specials start disabled; board one
     *  6 Chase   → all specials destroyed or driven to jump out
     * All of them are decided in nov_misn_update_special_goals against
     * the mission's own ships, never the player's kill total or hired
     * escorts.
     */
    /*
     * A mission with no ShipGoal asks nothing of its ships — 243 of the
     * CE missions that spawn ships are goal -1 ambushes, decoys and
     * escorts-that-turn, and the PE lets every one of them be handed in
     * whether you fought or ran. We used to invent a "destroy them all"
     * quota for those, so a third of the campaign could not be finished
     * without a fight it never asked for.
     */
    if (def->ship_goal == NOV_MISN_GOAL_DESTROY ||
        def->ship_goal == NOV_MISN_GOAL_DISABLE ||
        def->ship_goal == NOV_MISN_GOAL_BOARD ||
        def->ship_goal == NOV_MISN_GOAL_OBSERVE ||
        def->ship_goal == NOV_MISN_GOAL_RESCUE ||
        def->ship_goal == NOV_MISN_GOAL_CHASE) {
        /*
         * ShipCount as written. The PE compares it with `<=` against
         * the count it has reached, so a goal with ShipCount 0 is met
         * the moment it is looked at — no floor of one.
         */
        a->special_quota = (int)def->ship_count;
        if (a->special_quota > 20) {
            a->special_quota = 20; /* our pool, not the PE's */
        }
        if (a->special_quota < 0) {
            a->special_quota = 0;
        }
        /*
         * However many specials spawn, an observation is met by having
         * them in the system with you.
         */
        if (def->ship_goal == NOV_MISN_GOAL_OBSERVE && a->special_quota > 0) {
            a->special_quota = 1;
        }
    }
    if (cal != NULL && def->time_limit > 0) {
        a->deadline_day = cal->day + (int)def->time_limit;
    }

    /*
     * Pickup at start: Bible mode 0, or cargo present with mode not
     * TRAVEL/BOARD/NONE (CE sometimes uses nonstandard codes).
     */
    if (mission_needs_cargo(a)) {
        int pick_now = 0;
        if (def->pickup_mode == NOV_MISN_PICK_START) {
            pick_now = 1;
        } else if (def->pickup_mode != NOV_MISN_PICK_TRAVEL &&
                   def->pickup_mode != NOV_MISN_PICK_BOARD &&
                   def->pickup_mode != NOV_MISN_PICK_NONE) {
            pick_now = 1;
        }
        if (pick_now && !try_add_mission_cargo(a, pilot)) {
            memset(a, 0, sizeof(*a));
            return -1;
        }
    }

    log->active_count++;

    /*
     * PayVal at -50000 and below is money the mission costs you, taken
     * the moment you accept: -50001 is one credit, and the purse floors
     * at zero (PE 0043f100). MisnAvail already refused to offer it if
     * you could not pay.
     */
    if (pilot != NULL && a->def.pay_val < -50000) {
        pilot->credits -= -50000 - (int)a->def.pay_val;
        if (pilot->credits < 0) {
            pilot->credits = 0;
        }
    }

    /* OnAccept set expr: bits + G/D/A/F/S (Bible). S needs world->store. */
    if (pilot != NULL && a->def.on_accept[0] != '\0') {
        nov_bits_ctx ctx;
        nov_bits_ctx_init(&ctx);
        (void)nov_bits_apply_ctx(&pilot->bits, a->def.on_accept, &ctx);
        process_set_fx(log, pilot, world, &ctx, i, 1);
    }

    return i;
}

/*
 * PE: FUN_00442510 — subset, the "refusing mission" arm of the PE's offer
 * dialog. Returns 0 when the mission carries Flags 0x0004 and cannot be
 * refused at all: the PE's dialog has no Refuse button in that case, so
 * every way of reaching one has to fall through to accepting it.
 * Not carried from that arm: before running OnRefuse the PE reads a
 * dësc id off the raw mïsn resource at +0x58 and, when it is not -1,
 * shows it through the generic text dialog (FUN_004982a0) — a
 * refuse-text our parser does not yet lift.
 */
int nov_misn_refuse(nov_misn_log *log,
                    const nov_misn *def,
                    nov_pilot *pilot,
                    const nov_misn_world *world)
{
    char expr[256];
    if (def == NULL || pilot == NULL) {
        return 0;
    }
    if (!nov_misn_can_refuse(def)) {
        return 0;
    }
    if (def->on_refuse[0] == '\0') {
        return 1;
    }
    snprintf(expr, sizeof(expr), "%s", def->on_refuse);
    printf("Mission refused: \"%s\"\n", def->name);
    {
        nov_bits_ctx ctx;
        nov_bits_ctx_init(&ctx);
        (void)nov_bits_apply_ctx(&pilot->bits, expr, &ctx);
        process_set_fx(log, pilot, world, &ctx, -1, 1);
    }
    return 1;
}

/*
 * PE: FUN_00440aa0 — subset, "aborting mission". The Flags2 0x0002
 * pay-on-abort and the date increment are NOT here — they live in
 * FUN_00447d90, the auto-abort (see nov_misn_auto_abort); the old note
 * contradicted its neighbour. What this anchor holds and we do not is a
 * 64-slot mission-ship teardown: clearing +0xc8d2 where it matches,
 * restoring +0x88 from the ship class, FUN_00410670, and an outright
 * despawn when DAT_007d2b78 is set — recorded for its adopter.
 */
int nov_misn_abort(nov_misn_log *log,
                   int slot,
                   nov_pilot *pilot,
                   const nov_misn_world *world)
{
    nov_misn_active *a;
    if (log == NULL || slot < 0 || slot >= NOV_MISN_ACTIVE_MAX) {
        return 0;
    }
    a = &log->active[slot];
    if (!a->used) {
        return 0;
    }
    if (a->def.can_abort == 0) {
        printf("Mission \"%s\" cannot be aborted.\n", a->def.name);
        return 0;
    }
    if (a->cargo_picked && !a->cargo_dropped) {
        drop_mission_cargo(a, pilot);
    }
    printf("Mission aborted: \"%s\"\n", a->def.name);
    {
        char expr[256];
        nov_misn_world wlocal;
        const nov_misn_world *w = world;
        expr[0] = '\0';
        if (a->def.on_abort[0] != '\0') {
            snprintf(expr, sizeof(expr), "%s", a->def.on_abort);
        }
        /* Prefer world spob; fall back to accept_spob for S seed. */
        if (w == NULL) {
            nov_misn_world_init(&wlocal, NULL, 0, a->accept_spob, NULL);
            w = &wlocal;
        } else if (w->spob_id <= 0 && a->accept_spob > 0) {
            wlocal = *w;
            wlocal.spob_id = a->accept_spob;
            w = &wlocal;
        }
        clear_active_slot(log, slot);
        if (pilot != NULL && expr[0] != '\0') {
            nov_bits_ctx ctx;
            nov_bits_ctx_init(&ctx);
            (void)nov_bits_apply_ctx(&pilot->bits, expr, &ctx);
            process_set_fx(log, pilot, w, &ctx, -1, 1);
        }
    }
    return 1;
}

/*
 * The mission pay resolver. A positive PayVal is credits. The negative
 * bands do something else entirely:
 *
 *   -(10000+G)  raise every negative record in systems of government G
 *   -(20000+G)  … in systems of G's allies
 *   -(30000+G)  … in systems of G's classmates
 *   -40001..-40099  the player LOSES |PayVal|-40000 percent of their
 *                   credits, the remainder truncated
 *
 * Anything else — zero, unhandled negatives — pays nothing. The record
 * bands only ever raise records that are below zero, and need the
 * world's legal state and government table; without them they quietly
 * do nothing.
 *
 * PE: FUN_00440750 — match.
 */
void nov_misn_award_pay(nov_i32 pay,
                        nov_pilot *pilot,
                        const nov_misn_world *world)
{
    if (pilot == NULL) {
        return;
    }
    if (pay > 0) {
        pilot->credits += pay;
        return;
    }
    if (pay <= -40001 && pay >= -40099) {
        int pct = -pay - 40000;

        pilot->credits = (nov_i32)((double)pilot->credits -
                                   (double)pilot->credits * (double)pct *
                                       0.01);
        return;
    }
    if (pay > -10000 || pay < -39999 || world == NULL ||
        world->legal == NULL || world->legal_map == NULL) {
        return;
    }
    {
        nov_i16 g;
        int band = 0;
        int si;

        if (pay >= -19999) {
            g = (nov_i16)(-pay - 10000);
            band = 1; /* that government's own systems */
        } else if (pay >= -29999) {
            g = (nov_i16)(-pay - 20000);
            band = 2; /* its allies */
        } else {
            g = (nov_i16)(-pay - 30000);
            band = 3; /* its classmates */
        }
        for (si = 0; si < NOV_LEGAL_MAX_SYST; si++) {
            nov_i16 sg = world->legal_map->syst[si].govt;
            int match;

            if (sg < -1) {
                continue; /* absent system */
            }
            switch (band) {
            case 1:
                match = sg == g;
                break;
            case 2:
                match = nov_govt_allied(world->govts, sg, g);
                break;
            default:
                match = nov_govt_classmate(world->govts, sg, g);
                break;
            }
            if (match && nov_legal_get(world->legal, (nov_i16)si) < 0) {
                nov_legal_set(world->legal, (nov_i16)si, 0);
            }
        }
    }
}

/*
 * PE: FUN_00447d90 — match, with DatePostInc pending its disk offset.
 *
 * Distinct from nov_misn_abort above: the PE's manual abort and its
 * auto-abort are different functions with different effects. Auto-abort
 * ignores CanAbort — the flag chose this fate at authoring time — and is
 * the ONLY place the Flags 0x0008 fuel charge and the Flags2 0x0002
 * consolation pay exist.
 */
int nov_misn_auto_abort(nov_misn_log *log,
                        int slot,
                        nov_pilot *pilot,
                        const nov_misn_world *world,
                        int *io_fuel,
                        nov_calendar *cal)
{
    nov_misn_active *a;
    char expr[256];
    nov_u16 flags;
    nov_u16 flags2;
    nov_i32 pay;

    if (log == NULL || slot < 0 || slot >= NOV_MISN_ACTIVE_MAX) {
        return 0;
    }
    a = &log->active[slot];
    if (!a->used) {
        return 0;
    }
    printf("auto-aborting mission \"%s\"\n", a->def.name);
    nov_notify("Mission aborted: %s", a->def.name);

    flags = a->def.flags;
    flags2 = a->def.flags2;
    pay = a->def.pay_val;
    expr[0] = '\0';
    if (a->def.on_abort[0] != '\0') {
        snprintf(expr, sizeof(expr), "%s", a->def.on_abort);
    }
    if (a->cargo_picked && !a->cargo_dropped) {
        drop_mission_cargo(a, pilot);
    }

    /*
     * OnAbort runs with the mission slot in scope — FUN_00448050, not
     * the slotless FUN_00448020 — so a Qnnn in it resolves its tags.
     */
    if (pilot != NULL && expr[0] != '\0') {
        nov_bits_ctx ctx;

        nov_bits_ctx_init(&ctx);
        ctx.misn_slot = slot;
        (void)nov_bits_apply_ctx(&pilot->bits, expr, &ctx);
        process_set_fx(log, pilot, world, &ctx, -1, 1);
    }

    /*
     * DatePostInc, one FUN_00466cb0 call per day in the PE (runtime
     * +0x20, disk 0x65e).
     */
    if (cal != NULL && a->date_post_inc > 0) {
        nov_calendar_add_days(cal, a->date_post_inc);
    }

    /* The PE's charge is a bare `fuel -= 100.0f`; nothing floors it. */
    if ((flags & NOV_MISN_FLAG_TAKES_FUEL) != 0u && io_fuel != NULL) {
        *io_fuel -= 100;
    }
    /*
     * The consolation pay goes through the PayVal resolver with no sign
     * test — a negative PayVal is a record-clearing or a
     * percentage-of-credits band, not a no-op.
     */
    if ((flags2 & NOV_MISN_FLAG2_PAY_ON_ABORT) != 0u && pilot != NULL) {
        nov_misn_award_pay(pay, pilot, world);
    }

    clear_active_slot(log, slot);
    return 1;
}

/*
 * PE: FUN_00447d90 — subset; the sixteen-slot walk is its caller's.
 */
int nov_misn_auto_abort_all(nov_misn_log *log,
                            nov_pilot *pilot,
                            const nov_misn_world *world,
                            int *io_fuel,
                            nov_calendar *cal)
{
    int i;
    int n = 0;

    if (log == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        if (log->active[i].used &&
            (log->active[i].def.flags & NOV_MISN_FLAG_AUTO_ABORT) != 0u) {
            n += nov_misn_auto_abort(log, i, pilot, world, io_fuel, cal);
        }
    }
    return n;
}

/*
 * PE: none — the PE always aborts a named mission from a dialog; nothing
 * there picks "the first abortable one".
 */
int nov_misn_abort_first(nov_misn_log *log,
                         nov_pilot *pilot,
                         const nov_misn_world *world)
{
    int i;
    if (log == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        if (log->active[i].used && log->active[i].def.can_abort != 0) {
            if (nov_misn_abort(log, i, pilot, world)) {
                return i;
            }
        }
    }
    return -1;
}

/*
 * PE: FUN_00440930 [MissionFail] — close, the CompGovt record penalty and
 * OnFailure; the PE's message classes and its quick-fail entry
 * (FUN_00440bf0) are not modelled.
 */
static void fail_mission(nov_misn_log *log,
                         int i,
                         nov_pilot *pilot,
                         const char *why,
                         const nov_misn_world *world)
{
    nov_misn_active *a;
    char on_fail[256];
    nov_misn_world wlocal;
    const nov_misn_world *w = world;

    if (log == NULL || i < 0 || i >= NOV_MISN_ACTIVE_MAX) {
        return;
    }
    a = &log->active[i];
    if (!a->used) {
        return;
    }
    /*
     * The PE's own wording. FUN_00443c60 shows STR# 2002 [285] when the
     * clock runs out; the scan path uses [286] and everything else
     * [284]. It suppresses the line entirely when the ship slot carries
     * flag 0x400.
     */
    {
        const char *reason = why ? why : "failed";
        char line[128];
        int idx = 284;

        if (strcmp(reason, "time limit") == 0) {
            idx = 285;
        } else if (strcmp(reason, "cargo scanned") == 0) {
            idx = 286;
        }
        line[0] = '\0';
        if (world != NULL && world->store != NULL) {
            (void)nov_strl_get_one(world->store, 2002, idx, line,
                                   sizeof(line));
        }
        if (line[0] == '\0') {
            snprintf(line, sizeof(line), "%s",
                     idx == 285 ? "Time limit exceeded - mission failed."
                     : idx == 286
                         ? "Your ship has been scanned - mission failed."
                         : "Mission failed.");
        }
        printf("%s  (\"%s\")\n", line, a->def.name);
        nov_notify("%s", line);
    }
    /*
     * PE MissionFail 00440930: with a CompGovt set, every system that
     * government owns loses CompReward / 2 from the player's record —
     * half the reward the mission would have paid, TRUNCATED.
     *
     * 00440a7b is `CMP EAX,0x80000000 / SBB EAX,-0x1 / SAR EAX,0x1`, the
     * signed halve. This used to round up, which Ghidra's rendering of
     * that idiom invites. Of the 453 shipped missions with a CompGovt,
     * 205 have an odd CompReward — including 64 at CompReward 1, where
     * rounding up invents a one-point penalty the original never applies.
     */
    if (a->def.comp_govt >= 0 && world != NULL && world->legal != NULL &&
        world->legal_map != NULL) {
        int drop = (int)a->def.comp_reward / 2;
        int si;

        if (drop != 0) {
            for (si = 0; si < NOV_LEGAL_MAX_SYST; si++) {
                if (world->legal_map->syst[si].govt != a->def.comp_govt) {
                    continue;
                }
                nov_legal_set(world->legal, (nov_i16)si,
                              nov_legal_get(world->legal, (nov_i16)si) - drop);
            }
            printf("  Reputation with government %d fell by %d.\n",
                   (int)a->def.comp_govt, drop);
        }
    }
    on_fail[0] = '\0';
    if (a->def.on_failure[0] != '\0') {
        snprintf(on_fail, sizeof(on_fail), "%s", a->def.on_failure);
    }
    if (w == NULL) {
        nov_misn_world_init(&wlocal, NULL, 0, a->accept_spob, NULL);
        w = &wlocal;
    } else if (w->spob_id <= 0 && a->accept_spob > 0) {
        wlocal = *w;
        wlocal.spob_id = a->accept_spob;
        w = &wlocal;
    }
    if (a->cargo_picked && !a->cargo_dropped) {
        drop_mission_cargo(a, pilot);
    }
    clear_active_slot(log, i);
    if (pilot != NULL && on_fail[0] != '\0') {
        nov_bits_ctx ctx;
        nov_bits_ctx_init(&ctx);
        (void)nov_bits_apply_ctx(&pilot->bits, on_fail, &ctx);
        process_set_fx(log, pilot, w, &ctx, -1, 1);
    }
}

/*
 * Which active mission is carrying cargo this government considers
 * illegal: any overlap between the gövt and mïsn ScanMasks with the
 * cargo actually aboard (PE 00401800's mission loop). Returns the
 * slot, or -1 when the hold is clean.
 *
 * PE: FUN_00401800 — subset, the ScanMask match; the confiscation, the
 * fine and the turn hostile are the caller's.
 */
int nov_misn_contraband_slot(const nov_misn_log *log, nov_u16 govt_scan_mask)
{
    int i;

    if (log == NULL || govt_scan_mask == 0u) {
        return -1;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        const nov_misn_active *a = &log->active[i];

        if (!a->used || (a->def.scan_mask & govt_scan_mask) == 0u) {
            continue;
        }
        if (a->cargo_type < 0 || !a->cargo_picked || a->cargo_dropped) {
            continue;
        }
        return i;
    }
    return -1;
}

/*
 * The ShipGoal was just met: run OnShipDone once (disk 0x660; distinct
 * from OnSuccess, which still waits for the return landing).
 *
 * PE: FUN_00443c60 — subset, the OnShipDone string of the PE's "mission
 * ship goal complete".
 */
static void apply_ship_done(nov_misn_log *log,
                            int i,
                            nov_pilot *pilot,
                            const nov_misn_world *world)
{
    nov_misn_active *a = &log->active[i];

    if (a->ship_done_fired) {
        return;
    }
    a->ship_done_fired = 1;
    if (pilot == NULL || a->def.on_ship_done[0] == '\0') {
        return;
    }
    {
        nov_bits_ctx ctx;

        nov_bits_ctx_init(&ctx);
        (void)nov_bits_apply_ctx(&pilot->bits, a->def.on_ship_done, &ctx);
        process_set_fx(log, pilot, world, &ctx, i, 1);
    }
}

/*
 * A police scan caught this mission's cargo.
 *
 * Only a mission carrying Flags 0x0020 actually fails. FUN_00401800's
 * two arms are `if (((misn.flags & 0x20) == 0) || (log[+3] != 0))` —
 * confiscate, fine, keep the mission — versus the else, which marks the
 * mission failed and calls FUN_00440bf0. Seventy-five of the 791 shipped
 * missions set the bit, so failing every scanned mission destroyed 716
 * that the original merely taxes.
 *
 * Returns 1 if the mission was failed.
 *
 * PE: FUN_00401800 — subset, the mission-failure arm of the police scan.
 */
int nov_misn_fail_scanned(nov_misn_log *log,
                          int slot,
                          nov_pilot *pilot,
                          const nov_misn_world *world)
{
    if (log == NULL || slot < 0 || slot >= NOV_MISN_ACTIVE_MAX ||
        !log->active[slot].used) {
        return 0;
    }
    if ((log->active[slot].def.flags & NOV_MISN_FLAG_FAIL_IF_SCANNED) == 0u) {
        return 0; /* confiscated and fined, but the mission stands */
    }
    fail_mission(log, slot, pilot, "cargo scanned", world);
    return 1;
}



/*
 * PE: FUN_00443c60 — close, the disable, board, observe and chase goals;
 * the PE checks them as each ship changes state rather than per frame.
 */
void nov_misn_update_special_goals(nov_misn_log *log,
                                   nov_traffic *traffic,
                                   nov_pilot *pilot,
                                   const nov_misn_world *world)
{
    int i;
    int ni;
    int disabled_n;
    int alive_n;

    if (log == NULL || traffic == NULL) {
        return;
    }
    /*
     * Drain the combat path's ledger of dead specials into their own
     * missions first (PE record +0x2a). Draining before the goal walk
     * means a ship that dies this frame counts this frame.
     */
    for (i = 0; i < NOV_MISN_SLOTS && i < NOV_MISN_ACTIVE_MAX; i++) {
        if (traffic->misn_kills[i] > 0) {
            if (log->active[i].used) {
                log->active[i].specials_destroyed += traffic->misn_kills[i];
            }
            traffic->misn_kills[i] = 0;
        }
    }
    /*
     * Release the specials of any mission that has ended. The PE's
     * terminal paths hand them back to ordinary traffic; leaving them
     * tagged would let a mission that inherits the freed slot claim
     * ships it never spawned, which is why the tag carries the mission
     * id and not only the slot number. A ship with no id tag is one a
     * test built by hand; it keeps its slot.
     */
    for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
        nov_npc *n = &traffic->npcs[ni];
        int owner = n->misn_slot;

        if (n->role != 2 || owner < 0 || owner >= NOV_MISN_ACTIVE_MAX) {
            continue;
        }
        if (!log->active[owner].used ||
            (n->misn_id > 0 && log->active[owner].def.id != n->misn_id)) {
            n->misn_slot = -1;
            n->misn_id = -1;
            n->misn_ordinal = 0;
            n->role = 0;
        }
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        nov_misn_active *a = &log->active[i];
        if (!a->used) {
            continue;
        }
        /*
         * Only this mission's own specials count. The PE compares each
         * ship's owning slot (+0xc8d2) against the slot being tested
         * before it counts anything, so two simultaneous disable
         * missions never satisfy each other.
         */
        disabled_n = 0;
        alive_n = 0;
        for (ni = 0; ni < NOV_MAX_NPCS; ni++) {
            const nov_npc *n = &traffic->npcs[ni];
            if (n->alive && n->role == 2 && n->misn_slot == i) {
                alive_n++;
                if (nov_npc_is_disabled(n)) {
                    disabled_n++;
                }
            }
        }
        if (disabled_n > a->specials_disabled) {
            a->specials_disabled = disabled_n;
        }
        /*
         * ShipGoal 3, escort the mission's own ships: the PE fails the
         * mission the moment one of them is disabled or destroyed, and
         * otherwise holds the goal met while at least one is still
         * flying. It never looks at the player's hired escorts — we
         * used to, and to the mission's *name* when the goal was
         * missing, so half these missions were decided by a substring.
         */
        if (a->def.ship_goal == NOV_MISN_GOAL_ESCORT) {
            if (a->specials_destroyed > 0 || a->specials_disabled > 0) {
                fail_mission(log, i, pilot, "escort lost", world);
                continue;
            }
            if (a->specials_spawned && alive_n > 0) {
                a->combat_goal_done = 1;
                apply_ship_done(log, i, pilot, world);
            }
            continue;
        }
        if (a->combat_goal_done) {
            continue;
        }
        /*
         * ShipGoal 0: the mission's own ships, all of them. The PE
         * tests its destroyed count against ShipCount and never looks
         * at the player's kill total, so shooting passing traffic does
         * nothing for a bounty.
         */
        /*
         * The PE wraps every goal arm in an arrival gate (misn+0x2c <
         * quota → not done): a ShipBehav-1 mission whose ships trickle
         * in cannot complete before they all arrive. Our per-arm counts
         * encode that implicitly — a destroy needs quota kills, a
         * disable quota disabled ships present — except the DISABLE arm,
         * which could otherwise satisfy on a partial wave that has since
         * flown off; gate it on the full quota ever having arrived.
         */
        if (a->def.ship_goal == NOV_MISN_GOAL_DESTROY && a->special_quota > 0) {
            if (a->specials_destroyed >= a->special_quota) {
                a->combat_goal_done = 1;
                a->special_prog = a->specials_destroyed;
                printf("Mission \"%s\": destroy goal met (%d/%d)\n",
                       a->def.name, a->specials_destroyed, a->special_quota);
                apply_ship_done(log, i, pilot, world);
            }
        } else if (a->def.ship_goal == NOV_MISN_GOAL_DISABLE &&
                   a->special_quota > 0) {
            /*
             * Disable means disable. The PE fails the mission outright
             * once its destroyed count goes above zero — you were told
             * not to kill them.
             */
            if (a->specials_destroyed > 0) {
                fail_mission(log, i, pilot, "special destroyed", world);
                continue;
            }
            /*
             * A disable goal needs the whole quota disabled AT ONCE and
             * present — disabled_n counts only currently-alive disabled
             * specials, so a wave that arrived, was disabled, and left
             * cannot satisfy it prematurely.
             */
            if (disabled_n >= a->special_quota && a->specials_spawned) {
                a->combat_goal_done = 1;
                a->special_prog = disabled_n;
                printf("Mission \"%s\": disable goal met (%d)\n", a->def.name,
                       disabled_n);
                apply_ship_done(log, i, pilot, world);
            }
        } else if (a->def.ship_goal == NOV_MISN_GOAL_BOARD &&
                   a->special_quota > 0) {
            if (a->special_prog >= a->special_quota) {
                a->combat_goal_done = 1;
                apply_ship_done(log, i, pilot, world);
            }
        } else if (a->def.ship_goal == NOV_MISN_GOAL_OBSERVE &&
                   a->special_quota > 0) {
            /*
             * Bible ShipGoal 4: observe the ships. Cloak is not
             * modeled, so sharing the system with a living special
             * counts as having them onscreen.
             */
            if (a->specials_spawned && alive_n > 0) {
                a->combat_goal_done = 1;
                a->special_prog = a->special_quota;
                printf("Mission \"%s\": observation complete\n", a->def.name);
                apply_ship_done(log, i, pilot, world);
            }
        } else if (a->def.ship_goal == NOV_MISN_GOAL_CHASE &&
                   a->special_quota > 0) {
            /*
             * Bible ShipGoal 6: the specials must all be destroyed or
             * driven to hyper out. The PE adds its destroyed and
             * jumped-out counts and compares the sum to ShipCount; we
             * have the first and stand in for the second with "none of
             * them is here any more". specials_seen keeps a system
             * entry where the spawn failed (pool pressure) from
             * counting as an empty battlefield.
             */
            if (a->specials_destroyed >= a->special_quota) {
                a->combat_goal_done = 1;
                a->special_prog = a->specials_destroyed;
                printf("Mission \"%s\": chase complete\n", a->def.name);
                apply_ship_done(log, i, pilot, world);
            } else if (alive_n > 0) {
                a->specials_seen = 1;
            } else if (a->specials_spawned && a->specials_seen) {
                a->combat_goal_done = 1;
                a->special_prog = a->special_quota;
                printf("Mission \"%s\": chase complete\n", a->def.name);
                apply_ship_done(log, i, pilot, world);
            }
        }
    }
}

/*
 * PE: FUN_00443c60 — subset, the board and rescue arms of the goal check;
 * the PickupMode BOARD pickup belongs to FUN_004438d0.
 */
void nov_misn_note_boarded(nov_misn_log *log,
                           nov_pilot *pilot,
                           int npc_role,
                           int npc_misn_slot,
                           int npc_misn_ordinal,
                           const nov_misn_world *world)
{
    int i;
    if (log == NULL) {
        return;
    }
    /* ShipGoal BOARD / RESCUE: mission specials only (role==2). */
    if (npc_role == 2) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            nov_misn_active *a = &log->active[i];
            if (!a->used || a->combat_goal_done) {
                continue;
            }
            /*
             * Only the mission that spawned this ship gets the credit
             * (PE ship record +0xc8d2). A slot of -1 is a ship from
             * before the binding existed, or a hand-built test: it
             * still counts, so the old callers keep working.
             */
            if (npc_misn_slot >= 0 && npc_misn_slot != i) {
                continue;
            }
            if ((a->def.ship_goal != NOV_MISN_GOAL_BOARD &&
                 a->def.ship_goal != NOV_MISN_GOAL_RESCUE) ||
                a->special_quota <= 0) {
                continue;
            }
            a->special_prog++;
            printf("Mission \"%s\" [%d]: boarded special %d (%d/%d)\n",
                   a->def.name, (int)a->def.id, npc_misn_ordinal,
                   a->special_prog, a->special_quota);
            if (a->special_prog >= a->special_quota) {
                a->combat_goal_done = 1;
                apply_ship_done(log, i, pilot, world);
            }
        }
    }
    /*
     * PickupMode BOARD: any successful board loads mission cargo once
     * (CE storyline e.g. Capture Commander Krane, Free Eiric).
     */
    if (pilot != NULL) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            nov_misn_active *a = &log->active[i];
            if (!a->used) {
                continue;
            }
            if (a->def.pickup_mode != NOV_MISN_PICK_BOARD) {
                continue;
            }
            if (!mission_needs_cargo(a) || a->cargo_picked) {
                continue;
            }
            (void)try_add_mission_cargo(a, pilot);
        }
    }
}

/*
 * PE: FUN_00466cb0 [AdvanceOneDay] — subset, the calendar step and the
 * mission time-limit countdown; the PE also accrues tribute, ages stellars
 * and pays salaries on the same tick.
 */
int nov_misn_on_day_pass(nov_misn_log *log,
                         int days,
                         nov_pilot *pilot,
                         const nov_misn_world *world,
                         int *out_failed)
{
    int i;
    int failed = 0;
    nov_calendar *cal = world != NULL ? world->cal : NULL;

    if (out_failed) {
        *out_failed = 0;
    }
    if (cal == NULL || days <= 0) {
        return 0;
    }
    nov_calendar_add_days(cal, days);
    if (log == NULL) {
        return cal->day;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        nov_misn_active *a = &log->active[i];
        if (!a->used || a->deadline_day < 0) {
            continue;
        }
        /*
         * The PE keeps days-remaining at +0x45 and fails the mission
         * when it drops below one, so the day the limit is reached is
         * the last one — not the day after. We were handing out a free
         * extra day on every timed mission.
         */
        if (cal->day >= a->deadline_day) {
            fail_mission(log, i, pilot, "time limit", world);
            failed++;
        }
    }
    if (out_failed) {
        *out_failed = failed;
    }
    return cal->day;
}

/*
 * PE: FUN_00440410 [MissionSuccess] — close, arrival, cargo, pay and
 * OnSuccess in one landing sweep; the PE splits arrival (FUN_004438d0)
 * from completion and adds its own date increment.
 */
int nov_misn_on_land(nov_misn_log *log,
                     nov_pilot *pilot,
                     const nov_misn_world *world,
                     int *out_completed)
{
    int i;
    int pay = 0;
    int done = 0;
    nov_i16 spob_id = world != NULL ? world->spob_id : 0;
    const nov_calendar *cal = world != NULL ? world->cal : NULL;

    if (out_completed) {
        *out_completed = 0;
    }
    if (log == NULL) {
        return 0;
    }

    /* Timeouts first. */
    if (cal != NULL) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            nov_misn_active *a = &log->active[i];
            if (a->used && a->deadline_day >= 0 &&
                cal->day >= a->deadline_day) {
                fail_mission(log, i, pilot, "time limit", world);
            }
        }
    }

    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        nov_misn_active *a = &log->active[i];
        if (!a->used) {
            continue;
        }

        if (a->travel_spob > 0 && spob_id == a->travel_spob) {
            int pickup_here = mission_needs_cargo(a) &&
                              a->def.pickup_mode == NOV_MISN_PICK_TRAVEL &&
                              !a->cargo_picked;

            /*
             * The PE sets the travel-reached byte INSIDE the cargo-add
             * success branch (FUN_004438d0). A pickup that fails because
             * the hold is full does NOT reach the travel goal — arriving
             * with a full hold must block it, not silently complete it.
             */
            if (pickup_here && !try_add_mission_cargo(a, pilot)) {
                printf("Mission \"%s\": no room in the hold for the "
                       "cargo.\n", a->def.name);
            } else {
                a->visited_travel = 1;
                printf("Mission \"%s\": reached travel goal.\n",
                       a->def.name);
            }
            /* Dropoff at TravelStel */
            if (mission_needs_cargo(a) && a->cargo_picked && !a->cargo_dropped &&
                a->def.dropoff_mode == NOV_MISN_DROP_TRAVEL) {
                drop_mission_cargo(a, pilot);
            }
        }

        /* Dropoff at ReturnStel before complete check */
        if (a->return_spob > 0 && spob_id == a->return_spob &&
            mission_needs_cargo(a) && a->cargo_picked && !a->cargo_dropped &&
            a->def.dropoff_mode == NOV_MISN_DROP_RETURN) {
            drop_mission_cargo(a, pilot);
        }
        /*
         * DROP_RETURN with no resolved return (ReturnStel -1): drop cargo on
         * any land after pickup so CE board-cargo chains can complete.
         */
        if (a->def.dropoff_mode == NOV_MISN_DROP_RETURN && a->return_spob < 0 &&
            mission_needs_cargo(a) && a->cargo_picked && !a->cargo_dropped) {
            drop_mission_cargo(a, pilot);
        }

        if (!a->visited_travel) {
            continue;
        }
        if (!cargo_goal_satisfied(a)) {
            continue;
        }
        if (a->special_quota > 0 && !a->combat_goal_done) {
            continue; /* DISABLE/BOARD/OBSERVE/RESCUE/CHASE not yet met */
        }
        /* Complete on return (or travel if no return). */
        if (a->return_spob > 0 && spob_id != a->return_spob) {
            continue;
        }
        if (a->return_spob < 0 && a->travel_spob > 0 &&
            spob_id != a->travel_spob) {
            if (spob_id != a->travel_spob) {
                continue;
            }
        }

        /*
         * The reward goes through the PayVal band resolver (PE
         * FUN_00440750): positive pays credits, but a negative band is
         * a legal-record pardon or a percentage-of-cash trap — fifty
         * shipped missions pay nothing but a wiped record, and three
         * cost the player money.
         */
        {
            int before = pilot != NULL ? pilot->credits : 0;

            nov_misn_award_pay((nov_i32)a->def.pay_val, pilot, world);
            if (pilot != NULL) {
                pay += pilot->credits - before;
            }
        }
        /*
         * The CompGovt reward loop (PE FUN_00440410): completing moves
         * the player's standing with the hiring government up by
         * CompReward, its enemies down by half, its allies up by half —
         * the mirror of the fail penalty, and the only reward fifty
         * pardon missions carry. Halved values truncate.
         */
        if (a->def.comp_govt >= 0 && world != NULL &&
            world->legal != NULL && world->legal_map != NULL) {
            int full = (int)a->def.comp_reward;
            int half = full / 2;
            int si;

            for (si = 0; si < NOV_LEGAL_MAX_SYST; si++) {
                nov_i16 sg = world->legal_map->syst[si].govt;
                int delta = 0;

                if (sg < 0) {
                    continue;
                }
                if (sg == a->def.comp_govt) {
                    delta = full;
                } else if (nov_govt_enemy(world->govts, sg,
                                          a->def.comp_govt)) {
                    delta = -half; /* FUN_0046bdf0 */
                } else if (nov_govt_classmate(world->govts, sg,
                                              a->def.comp_govt)) {
                    delta = half; /* FUN_0046bc90 */
                }
                if (delta != 0) {
                    nov_legal_set(world->legal, (nov_i16)si,
                                  nov_legal_get(world->legal, (nov_i16)si) +
                                      delta);
                }
            }
        }
        printf("Mission complete: \"%s\"  +%d cr\n", a->def.name,
               a->def.pay_val > 0 ? (int)a->def.pay_val : 0);
        nov_notify("Mission complete: %s%s", a->def.name,
                   a->def.pay_val > 0 ? "." : "");
        {
            char on_ok[256];
            on_ok[0] = '\0';
            if (a->def.on_success[0] != '\0') {
                snprintf(on_ok, sizeof(on_ok), "%s", a->def.on_success);
            }
            /* Ensure cargo gone on complete */
            if (a->cargo_picked && !a->cargo_dropped) {
                drop_mission_cargo(a, pilot);
            }
            /*
             * DatePostInc: the Bible advances the date on successful
             * completion as well as on auto-abort, so the 185 days the
             * Auroran training takes are actually spent.
             */
            if (world != NULL && world->cal != NULL && a->date_post_inc > 0) {
                nov_calendar_add_days(world->cal, a->date_post_inc);
            }
            /* Free slot before Sxxx so auto-start can use it. */
            clear_active_slot(log, i);
            if (pilot != NULL && on_ok[0] != '\0') {
                nov_bits_ctx ctx;
                nov_bits_ctx_init(&ctx);
                (void)nov_bits_apply_ctx(&pilot->bits, on_ok, &ctx);
                process_set_fx(log, pilot, world, &ctx, -1, 1);
            }
        }
        done++;
    }
    if (out_completed) {
        *out_completed = done;
    }
    return pay;
}

/*
 * PE: none — bookkeeping for our once-per-visit spawn; the PE's special
 * ships stay in the ship table across a jump.
 */
void nov_misn_clear_specials_flags(nov_misn_log *log)
{
    int i;
    if (log == NULL) {
        return;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        if (log->active[i].used) {
            log->active[i].specials_spawned = 0;
            log->active[i].specials_seen = 0;
        }
    }
}

/*
 * Bible ShipSyst: -1 accept system, -6 player system (follow), 128+ fixed id.
 * -2/-3/-4/-5 (random / travel / return / adjacent) → treat as -6 MVP if
 * specials not yet placed (so destroy/escort specials still appear).
 *
 * PE: FUN_0043f8c0 — subset, the ShipSyst codes we resolve; the PE
 * resolves -2..-5 properly and warns "failed to find a suitable system
 * for special ships".
 */
static int specials_match_syst(const nov_misn_active *a,
                               nov_i16 current_syst,
                               const nov_i16 *spob_syst)
{
    nov_i16 ss;
    nov_i16 spob;
    if (a == NULL || a->def.ship_count <= 0 || a->def.ship_dude < 128) {
        return 0;
    }
    ss = a->def.ship_syst;
    if (ss == -6) {
        return 1; /* follow player */
    }
    if (ss == -1) {
        return current_syst == a->accept_syst || a->accept_syst <= 0;
    }
    /*
     * -3 and -4 put the ships where the mission sends you: the travel
     * stellar's system and the return stellar's. A hundred and four CE
     * missions ask for one or the other, and until the stellar-to-system
     * map could be trusted they all spawned in whatever system the
     * player happened to be in — so the ships you were sent to destroy
     * at the far end followed you around instead of waiting there.
     */
    if (ss == -3 || ss == -4) {
        spob = (ss == -3) ? a->travel_spob : a->return_spob;
        if (spob_syst != NULL && spob >= 128 && spob <= 2175) {
            nov_i16 want = spob_syst[spob - 128];

            if (want >= 0) {
                return current_syst == want;
            }
        }
        return 1; /* nothing to resolve it with: the old behaviour */
    }
    if (ss >= 128 && ss <= 2175) {
        return current_syst == ss;
    }
    /* -2 random, -5 adjacent, and the govt bands: the player's system. */
    if (ss < 0 || ss > 2175) {
        return 1;
    }
    return 0;
}

/*
 * PE: Bible mïsn ShipBehav / ShipGoal — match.
 */
static int special_fof(const nov_misn *def)
{
    if (def == NULL) {
        return NOV_FOF_HOSTILE;
    }
    if (def->ship_behav == 1) {
        return NOV_FOF_FRIENDLY; /* protect player */
    }
    if (def->ship_goal == NOV_MISN_GOAL_ESCORT) {
        return NOV_FOF_FRIENDLY;
    }
    if (def->ship_behav == 0 || def->ship_goal == NOV_MISN_GOAL_DESTROY ||
        def->ship_goal == NOV_MISN_GOAL_CHASE) {
        return NOV_FOF_HOSTILE;
    }
    if (def->ship_goal == NOV_MISN_GOAL_OBSERVE ||
        def->ship_goal == NOV_MISN_GOAL_RESCUE ||
        def->ship_goal == NOV_MISN_GOAL_BOARD ||
        def->ship_goal == NOV_MISN_GOAL_DISABLE) {
        return NOV_FOF_NEUTRAL;
    }
    return NOV_FOF_HOSTILE;
}

/*
 * PE: FUN_0043f8c0 — subset, placement and friend-or-foe; the PE picks the
 * system per ShipSyst and creates each ship through FUN_0041cf40.
 */
int nov_misn_spawn_specials(nov_misn_log *log,
                            nov_traffic *traffic,
                            const nov_store *store,
                            nov_i16 current_syst_id,
                            const nov_i16 *spob_syst,
                            float player_x,
                            float player_y)
{
    int i;
    int total = 0;

    if (log == NULL || traffic == NULL || store == NULL) {
        return 0;
    }

    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        nov_misn_active *a = &log->active[i];
        nov_i16 ship_id;
        int n;
        int k;
        int fof;
        int count;

        if (!a->used || a->specials_spawned) {
            continue;
        }
        if (!specials_match_syst(a, current_syst_id, spob_syst)) {
            continue;
        }
        count = (int)a->def.ship_count;
        if (count <= 0) {
            continue;
        }
        if (count > 8) {
            count = 8; /* pool pressure cap */
        }
        ship_id = nov_dude_first_ship(store, a->def.ship_dude);
        if (ship_id < 128) {
            printf("  special ships: dude %d has no hull\n",
                   (int)a->def.ship_dude);
            a->specials_spawned = 1;
            continue;
        }
        fof = special_fof(&a->def);
        n = 0;
        for (k = 0; k < count; k++) {
            float ang = (float)k * (6.2831853f / (float)count);
            float dist = 350.0f + (float)(k * 40);
            float sx = player_x + cosf(ang) * dist;
            float sy = player_y + sinf(ang) * dist;
            int slot = nov_traffic_spawn_special(traffic, store, ship_id, sx, sy,
                                                 ang * (180.0f / 3.14159265f),
                                                 fof, 2 /* mission role */);
            if (slot >= 0) {
                /*
                 * The ship belongs to this mission slot — PE ship record
                 * +0xc8d2, which every goal check in FUN_00443c60
                 * compares against its own slot before counting a ship.
                 */
                traffic->npcs[slot].misn_slot = i;
                traffic->npcs[slot].misn_id = a->def.id;
                traffic->npcs[slot].misn_ordinal = (nov_i16)(k + 1);
                /*
                 * The name and subtitle the accept path rolled. The
                 * target display shows them ahead of the përs name and
                 * the hull class (PE 0045f530's chain over the mïsn
                 * runtime's +0x6d and +0xad).
                 */
                if (a->ship_name[0] != '\0') {
                    snprintf(traffic->npcs[slot].name,
                             sizeof(traffic->npcs[slot].name), "%.63s",
                             a->ship_name);
                }
                if (a->ship_subtitle[0] != '\0') {
                    snprintf(traffic->npcs[slot].subtitle,
                             sizeof(traffic->npcs[slot].subtitle), "%.63s",
                             a->ship_subtitle);
                }
                /*
                 * Bible ShipGoal 5: rescue targets start out disabled.
                 * `disabled` is derived from armour every tick, so setting
                 * the flag alone lasted exactly one frame — take the armour
                 * below the threshold instead and let the recompute agree.
                 */
                if (a->def.ship_goal == NOV_MISN_GOAL_RESCUE) {
                    nov_npc *rn = &traffic->npcs[slot];
                    float thr = nov_ship_disable_armor_frac(&rn->cls);
                    if (rn->max_armor > 0.0f) {
                        rn->armor = rn->max_armor * thr * 0.5f;
                    }
                    rn->shields = 0.0f;
                    rn->disabled = 1;
                }
                n++;
            }
        }
        a->specials_spawned = 1;
        total += n;
        if (n > 0) {
            printf("  mission \"%s\": spawned %d special ship(s) (dude %d goal %d)\n",
                   a->def.name, n, (int)a->def.ship_dude, (int)a->def.ship_goal);
        }
    }
    return total;
}
