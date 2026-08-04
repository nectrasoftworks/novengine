#ifndef NOV_MISN_H
#define NOV_MISN_H

#include "nov_bits.h"
#include "nov_port.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct nov_traffic;

/* Where on a planet the mission is offered (Bible AvailLoc). */
enum {
    NOV_MISN_LOC_COMPUTER = 0,
    NOV_MISN_LOC_BAR = 1,
    NOV_MISN_LOC_SHIP = 2,
    NOV_MISN_LOC_SPACEPORT = 3,
    NOV_MISN_LOC_TRADE = 4,
    NOV_MISN_LOC_SHIPYARD = 5,
    NOV_MISN_LOC_OUTFIT = 6
};

/* Bible PickupMode / DropOffMode. */
enum {
    NOV_MISN_PICK_NONE = -1,
    NOV_MISN_PICK_START = 0,
    NOV_MISN_PICK_TRAVEL = 1,
    NOV_MISN_PICK_BOARD = 2
};

enum {
    NOV_MISN_DROP_NONE = -1,
    NOV_MISN_DROP_TRAVEL = 0,
    NOV_MISN_DROP_RETURN = 1
};

/* Bible ShipGoal (special ships). */
enum {
    NOV_MISN_GOAL_NONE = -1,
    NOV_MISN_GOAL_DESTROY = 0,
    NOV_MISN_GOAL_DISABLE = 1,
    NOV_MISN_GOAL_BOARD = 2,
    NOV_MISN_GOAL_ESCORT = 3,
    NOV_MISN_GOAL_OBSERVE = 4,
    NOV_MISN_GOAL_RESCUE = 5,
    NOV_MISN_GOAL_CHASE = 6
};

/* Subset of mïsn fields for delivery-style missions. */
typedef struct nov_misn {
    nov_i16 id;
    char    name[256];
    nov_i16 avail_stel;
    nov_i16 avail_loc;
    nov_i16 avail_record;
    nov_i16 avail_rating;
    nov_i16 avail_random; /* 1–100; 100 = always */
    nov_i16 travel_stel;
    nov_i16 return_stel;
    /*
     * Bible ShipNameID / ShipSubtitle (disk +42 / +50): STR# ids the
     * special ships take their name and subtitle from, -1 for the
     * ordinary hull name. The target display prefers them over the përs
     * name and the hull class (PE 0045f530 reads the mïsn runtime's
     * +0x6d and +0xad, which the accept path fills from these).
     * Verified in CE: mïsn 639 names its ships "Desperation" from STR#
     * 25015 and subtitles them "Prison Ship" from 25016.
     */
    nov_i16 ship_name_id;
    nov_i16 ship_subtitle_id;
    /*
     * Bible DatePostInc (disk 0x65e, sitting just ahead of the sixth
     * description string): days the game date advances once the mission
     * completes or auto-aborts. Zero or less means no jump. Five CE
     * missions set it — the Auroran training mission burns 185 days.
     */
    nov_i16 date_post_inc;
    /*
     * Bible AcceptButton / RefuseButton (disk 0x75f and 0x77f, 32 bytes
     * each) and DispWeight (0x7a0). Empty buttons fall back to STR# 150
     * — "Yes"/"Okay" and "No" — and the offer list is presented highest
     * DispWeight first, which is how the seven tutorial missions (all
     * weight 100) reach the top of a new pilot's bar.
     */
    char    accept_button[32];
    char    refuse_button[32];
    nov_i16 disp_weight;
    /*
     * Bible AvailShipType (disk 0x5a): what you must be flying.
     *   128-896    this hull
     *   1128-1896  anything but this hull (id is v - 1000)
     *   2128-2384  a hull of this inherent government (v - 2128)
     *   3128-3384  a hull of any other government
     *   anything else, including CE's own 127, is ignored
     * 86 CE missions use it — the whole Vell-os storyline wants a Dart,
     * Arrow or Javelin, and four pirate jobs want an Unrelenting.
     */
    nov_i16 avail_ship_type;
    nov_i16 cargo_type;  /* -1 none; 0–5 commodity; 1000 random std */
    nov_i16 cargo_qty;   /* -1 none; >0 tons; ≤-2 → abs +/- 50% */
    nov_i16 pickup_mode;
    nov_i16 dropoff_mode;
    /* Bible: matched bit-for-bit against a gövt ScanMask; any overlap
     * makes that government treat this mission's cargo as illegal.
     * Disk +24 (PE mission loader → def +0x1a, read by 00401800). */
    nov_u16 scan_mask;
    nov_i32 pay_val; /* credits if > 0 */
    nov_i16 ship_count;
    nov_i16 ship_syst;  /* Bible ShipSyst @34: -1 accept, -6 follow, 128+ id */
    nov_i16 ship_dude;  /* Bible ShipDude @36: dëde class for specials */
    nov_i16 ship_goal;  /* NOV_MISN_GOAL_*; -1 none (disk @38) */
    nov_i16 ship_behav; /* Bible ShipBehav @40: 0 attack, 1 protect, -1 none */
    /*
     * CompGovt / CompReward (disk +0x2e / +0x30). PE MissionFail 00440930:
     * on failure, every system owned by CompGovt has the player's legal
     * record reduced by (CompReward + 1) / 2 — half the reward, rounded.
     * CompGovt is a raw 128-based id like every other government field
     * here; -1 means the failure carries no legal consequence.
     */
    nov_i16 comp_govt;
    nov_i16 comp_reward;
    /*
     * Bible BriefText @disk 52: "the desc to show in the dialog that
     * comes up when you accept a mission". A dësc id, or -1 for none —
     * distinct from nov_misn_desc_id(), which is the offer text.
     */
    nov_i16 brief_text;
    /*
     * Bible Flags @disk +0x50 / Flags2 @+0x52 (PE loader 0043bbb0 →
     * mission table +0x18/+0x1a). Verified bits used by the offer
     * dialog and the auto-abort rules.
     */
    nov_u16 flags;
    nov_u16 flags2;
    nov_i16 time_limit; /* days; ≤0 = none (disk @0x40; walkthrough-proven) */
    nov_i16 can_abort;  /* 0/1 (disk @0x42) */
    /* CE string fields (docs/re/control-bits.md); empty = no gate / no-op. */
    /*
     * Six 255-byte set-expression slots from 0x5c; OnShipDone follows
     * the Require dwords at 0x660. Order proven against the walkthrough
     * corpus (nov-test-walkthrough).
     */
    char avail_bits[256];  /* test @0x5c  */
    /*
     * The two Contribute and two Require u32 halves (disk +0x64e/+0x652
     * and +0x656/+0x65a → the parse table's +0x108 pair that MisnAvail
     * 00441b40 hands to TestRequire 0046cd80). Eighteen CE missions —
     * the Sigma bulk-delivery chains — carry Require bits; none
     * contribute. An accepted mission's Contribute joins the player's
     * mask (GetPlayerContribute 0046cca0).
     */
    nov_u32 contribute[2];
    nov_u32 require[2];
    char on_accept[256];   /* set  @0x15b */
    char on_refuse[256];   /* set  @0x25a */
    char on_success[256];  /* set  @0x359 */
    char on_failure[256];  /* set  @0x458 */
    char on_abort[256];    /* set  @0x557 */
    char on_ship_done[256];/* set  @0x660 */
} nov_misn;

/*
 * Sixteen active missions, as the PE has: its goal tick makes sixteen
 * calls to FUN_00443c60 (frame slot 10) and the pilot file reserves
 * sixteen 0x8e6-byte mission images at +0x295e. We held eight, so a
 * player deep in a storyline would be refused a mission Nova accepts.
 */
enum { NOV_MISN_OFFER_MAX = 32, NOV_MISN_ACTIVE_MAX = 16 };

typedef struct nov_misn_offer {
    nov_misn def;
    int      active_slot; /* -1 if not accepted */
    /*
     * Where this offer actually sends you, resolved when the list was
     * built rather than when it is accepted. The PE does the same
     * (FUN_0043d240 fills a per-mission slot at DAT_00776b04 and the
     * accept path reads it back), and the reason is visible: the
     * briefing has to name the planet you will be sent to, not the band
     * code that will choose one later.
     */
    nov_i16  travel_spob;
    nov_i16  return_spob;
    nov_i16  cargo_type; /* 0-5, or -1 */
    nov_i16  cargo_qty;
} nov_misn_offer;

typedef struct nov_misn_active {
    int     used;
    nov_misn def;
    nov_i16 accept_spob;   /* where accepted */
    nov_i16 travel_spob;   /* resolved target, or -1 */
    nov_i16 return_spob;   /* resolved return, or -1 */
    int     visited_travel; /* 1 after landing on travel if needed */
    int     cargo_type;     /* resolved 0–5 or -1 */
    int     cargo_qty;      /* resolved tons, or 0 */
    int     cargo_picked;   /* 1 after pickup */
    int     cargo_dropped;  /* 1 after dropoff */
    int     deadline_day;   /* absolute game day; -1 none */
    int     combat_goal_done; /* 1 when kill/disable/board quota met */
    int     ship_done_fired;  /* OnShipDone applied (once, at goal met) */
    int     special_quota;   /* ShipCount for DISABLE/BOARD goals; 0 none */
    int     special_prog;    /* boarded specials (BOARD/RESCUE); DISABLE scans traffic */
    int     specials_spawned; /* 1 after special ships placed this system visit */
    int     specials_seen;   /* CHASE: a live special was in-system this visit */
    /*
     * Running totals over this mission's own specials, the PE's mission
     * record +0x2a and +0x26. Destroyed is drained from the traffic
     * ledger each tick; disabled is counted live.
     */
    int     specials_destroyed;
    int     specials_disabled;
    nov_i16 accept_syst;      /* system where accepted (ShipSyst -1) */
    /*
     * The mission ship's name and subtitle, rolled once here as the PE
     * does (runtime +0x6d and +0xad, filled by the accept path from
     * ShipNameID and ShipSubtitle). Every special the mission spawns
     * wears them, and they survive leaving and re-entering the system —
     * rolling per spawn would rename the ship each visit.
     */
    char    ship_name[64];
    char    ship_subtitle[64];
    /*
     * DatePostInc (disk 0x65e, PE runtime +0x20): days the calendar
     * jumps once the mission completes or auto-aborts. Five CE missions
     * use it, the longest being the 185-day Auroran training.
     */
    int     date_post_inc;
} nov_misn_active;

typedef struct nov_misn_log {
    nov_misn_active active[NOV_MISN_ACTIVE_MAX];
    int             active_count;
} nov_misn_log;

/*
 * Game calendar. `day` stays the 0-based elapsed-day counter that mission
 * deadlines are expressed in; year/month/mday are the displayed date, which
 * starts from the chär template and rolls over exactly as PE FUN_00466c40
 * does (one day per FUN_00466cb0 tick).
 */
typedef struct nov_calendar {
    int day; /* 0-based elapsed day index; display as day+1 */
    int year;
    int month; /* 1..12 */
    int mday;  /* 1..month length */
    char prefix[17];
    char suffix[17];
} nov_calendar;

void nov_calendar_init(nov_calendar *cal);
void nov_calendar_add_days(nov_calendar *cal, int n);

/*
 * Days in `month` (1-based) of `year`. PE FUN_00466c40 uses a plain
 * year % 4 leap rule with no 100/400 correction, so this is deliberately
 * not the Gregorian calendar.
 *
 * PE: FUN_00466c40 [AdvanceDate] — subset, the leap rule.
 */
int nov_calendar_month_days(int year, int month);

/* Seed the displayed date (elapsed `day` is reset to 0). */
void nov_calendar_set_start(nov_calendar *cal,
                            int mday,
                            int month,
                            int year,
                            const char *prefix,
                            const char *suffix);

/*
 * Render the date the way PE FUN_00468450 does:
 *   <prefix><MonthName> <day><ordinal>, <year><suffix>
 * MonthName is STR# 137 entry 12 + month (the abbreviated set) and the
 * ordinal is entry 25/26/27 for a final digit of 1/2/3, else 28 ("th"),
 * with 11..13 forced to "th". Falls back to built-in names when the store
 * has no STR# 137. Returns `out`.
 *
 * PE: FUN_00468450 [FormatDate] — match.
 */
char *nov_calendar_format(const nov_calendar *cal,
                          const nov_store *store,
                          char *out,
                          size_t out_sz);

void nov_misn_log_init(nov_misn_log *log);

int nov_misn_parse(nov_misn *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/*
 * Bible misn Flags (disk +0x50):
 *   0x0001 the mission auto-aborts when the player jumps out
 *   0x0002 no red destination arrows on the map
 *   0x0004 **can't refuse the mission** (the offer dialog hides Cancel)
 *   0x0008 takes 100 units of fuel ON AUTO-ABORT — the charge lives in
 *          the PE's auto-abort function (FUN_00447d90 subtracts
 *          _DAT_00575510 = 100.0 from ship+0x38 there), not in the
 *          accept path; this header used to say "on acceptance", which
 *          was wrong
 * Flags2 (disk +0x52):
 *   0x0002 apply mission Pay on auto-abort (FUN_00447d90's second gate)
 *   0x0004 mission fails if the player is disabled or destroyed
 */
#define NOV_MISN_FLAG_AUTO_ABORT 0x0001u
#define NOV_MISN_FLAG_NO_ARROWS 0x0002u
#define NOV_MISN_FLAG_CANT_REFUSE 0x0004u
#define NOV_MISN_FLAG_TAKES_FUEL 0x0008u
/*
 * Fail this mission if the cargo is scanned. Without it, FUN_00401800
 * confiscates and fines and the mission survives — only 75 of the 791
 * shipped missions set it (disk +0x50), so failing every scanned
 * mission destroys 716 that the original merely taxes.
 */
#define NOV_MISN_FLAG_FAIL_IF_SCANNED 0x0020u
/*
 * Bible: "Mission is invisible and won't appear in the mission info
 * dialog. (be careful with this!)" — 88 CE missions set it, including
 * ones a player really does accept, like Derelict Decoy and Refuel
 * Trader. They run; they are just not listed.
 */
#define NOV_MISN_FLAG_INVISIBLE 0x0400u
#define NOV_MISN_FLAG_NO_CARGO_SHIP 0x2000u
#define NOV_MISN_FLAG_NO_WARSHIP 0x4000u
#define NOV_MISN_FLAG2_NEED_HOLD 0x0001u
#define NOV_MISN_FLAG2_PAY_ON_ABORT 0x0002u
#define NOV_MISN_FLAG2_FAIL_IF_DISABLED 0x0004u

/* Can the player decline this offer? (Bible Flags 0x0004 inverted.) */
int nov_misn_can_refuse(const nov_misn *m);

/* desc ID for mission briefing: 4000 + (id - 128). */
nov_i16 nov_misn_desc_id(nov_i16 misn_id);

/*
 * Bible AvailRecord gate (legal record in current system).
 * 0 ignore; +N need legal >= N; -N need legal <= -N;
 * -32000 dominated this spob; -32001 dominated any stellar.
 *
 * PE: FUN_00441b40 [MisnAvail] — subset, the AvailRecord half.
 */
int nov_misn_avail_record_ok(nov_i16 avail_record,
                             int legal,
                             int dominated_this_spob,
                             int dominated_any);

/* Bible AvailRating: -1 ignore; 0+ need combat_rating >= value. */
int nov_misn_avail_rating_ok(nov_i16 avail_rating, int combat_rating);

/*
 * AvailRandom's rolls. The Bible: "Mission randomizing values are
 * recalculated each time you warp into a system", so the PE keeps one
 * roll per mission id in a table and re-rolls the lot on arrival rather
 * than deriving anything from where you landed. A mission is offered
 * when its roll is at or below its AvailRandom; 100 is always.
 *
 * PE: DAT_00734c20, read by FUN_00441b40.
 */
enum { NOV_MISN_ROLL_MAX = 1128 };

typedef struct nov_misn_rolls {
    nov_u8 pct[NOV_MISN_ROLL_MAX]; /* 1-100 per mission id */
} nov_misn_rolls;

void nov_misn_reroll_availability(nov_misn_rolls *r);
int nov_misn_roll_ok(const nov_misn *m, const nov_misn_rolls *r);

/*
 * Everything MisnAvail asks about the player. Every field is optional:
 * a NULL or zero simply skips that gate, which is what the synthetic
 * fixtures rely on.
 */
typedef struct nov_misn_avail {
    const nov_bits     *bits;    /* AvailBits expression */
    const nov_pilot    *pilot;   /* AvailRecord, AvailRating, cash, hold */
    const nov_u32      *contrib; /* Require vs the player's Contribute */
    const nov_misn_log *log;     /* missions already running */
    int                 fuel;    /* jump fuel, for Flags 0x0008 */
    nov_i16             hull_ai; /* the player hull's InherentAI, 0 = unknown */
    /*
     * spöb id -> containing system, 0x800 entries (nov_galaxy's own
     * map). With it the offer list can apply the PE's rule that a
     * mission's destination must not be the system you are standing in.
     */
    const nov_i16      *spob_syst;
    nov_i16             syst_id; /* the system you are standing in */
    /* What AvailStel's government and adjacency bands need. */
    const struct nov_ship_class *hull; /* what the player is flying */
    nov_i16                      spob_govt;
    /* The stellar itself, for the -32000 dominated-here sentinel. */
    nov_i16                      spob_id;
    const struct nov_govt_table *govts;
    const nov_i16               *syst_links;
    int                          syst_link_count;
    /* AvailRandom's per-mission rolls; NULL leaves every roll passing. */
    const nov_misn_rolls        *rolls;
} nov_misn_avail;

/*
 * Where the player is standing, as far as AvailStel is concerned.
 */
typedef struct nov_misn_place {
    nov_i16                     spob_id;
    nov_i16                     spob_govt;   /* -1 independent */
    const struct nov_govt_table *govts;      /* ally/enemy/classmate */
    const nov_i16              *links;       /* the system's hyperlinks */
    int                         link_count;
} nov_misn_place;

int nov_misn_avail_stel_ok(const nov_misn *m, const nov_misn_place *where);

/*
 * AvailShipType against the hull the player is flying. `hull` may be
 * NULL, which passes everything.
 */
int nov_misn_avail_ship_ok(const nov_misn *m, const struct nov_ship_class *hull);


/* Flags 0x0008: not offered below 100 units of fuel. 1 = offer it. */
int nov_misn_offer_wants_fuel(const nov_misn *m, int fuel);

/* Flags2 0x0001: not offered when the hold cannot take CargoQty. */
int nov_misn_offer_fits_hold(const nov_misn *m, const nov_pilot *pilot);

/*
 * What accepting costs. PayVal at -50000 and below is a charge, not a
 * payment: -50001 is one credit, -50500 is five hundred.
 */
int nov_misn_offer_cost(const nov_misn *m);
int nov_misn_offer_affordable(const nov_misn *m, const nov_pilot *pilot);

/*
 * Flags 0x2000 and 0x4000 gate on the hull's InherentAI: 0x2000 hides
 * the mission from a cargo ship (AI 1 or 2), 0x4000 from a warship
 * (3 or 4). 1 = offer it.
 */
int nov_misn_offer_ship_ok(const nov_misn *m, nov_i16 inherent_ai);

/*
 * 1 when the mission's TravelStel and ReturnStel are both somewhere
 * other than `syst_id`. A mission whose AvailStel names a concrete
 * stellar is exempt — that one is placed deliberately.
 *
 * spob_syst is nov_galaxy's spöb -> system map (0x800 entries); NULL
 * skips the rule.
 */
int nov_misn_offer_dest_elsewhere(const nov_misn *m,
                                  const nov_i16 *spob_syst,
                                  nov_i16 syst_id);

/*
 * Recompute pilot->misn_cargo from the log. Only the pilot-file loader
 * needs it; everything else keeps the total current as it loads and
 * drops.
 */
void nov_misn_sync_cargo(const nov_misn_log *log, nov_pilot *pilot);

/* 1 when this mission id already occupies a slot. */
int nov_misn_is_running(const nov_misn_log *log, nov_i16 id);

/*
 * Build the offer list for a port. avail_loc is a NOV_MISN_LOC_*
 * filter; the availability roll comes from `who->rolls`.
 *
 * PE: FUN_0043cf00 [MisnRebuildAvailable] — close, the PE keeps one
 * galaxy-wide list and offers from it one at a time.
 */
/*
 * The available-mission list. The PE keeps exactly one, rebuilt by
 * MisnRebuildAvailable at two moments — landing or docking
 * (TryLandOrDock, 00458822) and the tail of the mission arrival handler
 * (FUN_00443780, 004438c0) — and every port surface reads from it,
 * filtering by its own AvailLoc. It is not rebuilt per screen: rebuild
 * timing is what decides whether a mission that became available while
 * you were standing in the bar shows up before you leave.
 *
 * The PE holds two ordered id lists of 1000, split by AvailLoc 0
 * (mission computer) against everything else; the split is an artefact
 * of its DAT_00774308 flag and the contents are the same either way, so
 * this holds one list and filters on read.
 *
 * PE: FUN_0043cf00 [MisnRebuildAvailable] — match.
 */
enum { NOV_MISN_POOL_MAX = 1000 };

typedef struct nov_misn_pool {
    nov_misn_offer entry[NOV_MISN_POOL_MAX];
    int            count;
    nov_i16        spob_id; /* the stellar it was built for, or -1 */
} nov_misn_pool;

void nov_misn_pool_init(nov_misn_pool *p);

/* Rebuild the whole list for one stellar. */
void nov_misn_pool_rebuild(nov_misn_pool *p,
                           const nov_store *store,
                           nov_i16 spob_id,
                           const nov_misn_avail *who);

/*
 * Copy the entries whose AvailLoc matches, in the list's own order.
 * Returns how many were written.
 */
int nov_misn_pool_select(const nov_misn_pool *p,
                         int avail_loc,
                         nov_misn_offer *out,
                         int max_out);

/*
 * The bar and the shop screens do not show a list of jobs to browse.
 * The PE offers **one** mission at a time, on a timer, and remembers
 * what you turned down:
 *
 *   - entering a location arms a deadline at `now + 15` ticks;
 *   - each idle pass past the deadline offers the first eligible
 *     mission at that location, highest DispWeight first;
 *   - refusing marks its id so it is not offered again here;
 *   - accepting removes it from the list outright;
 *   - either way the deadline re-arms to `rnd(30) + now + 30`.
 *
 * The refusal map is cleared on arriving at a different AvailLoc —
 * except the spaceport (3), where the PE skips the clear, so a job
 * turned down in the bar is still turned down when the main port
 * screen comes to offer it.
 *
 * PE: FUN_00448670 [MisnOfferOne] and the bar dialog's filter proc at
 * 0047cdb0 — match.
 */
enum {
    NOV_MISN_OFFER_FIRST_TICKS = 15, /* after entering a location */
    NOV_MISN_OFFER_GAP_TICKS = 30,   /* plus rnd(30), between offers */
    NOV_MISN_OFFER_LOC_KEEPS = 3     /* the spaceport keeps the map */
};

typedef struct nov_misn_offer_state {
    unsigned char refused[NOV_MISN_POOL_MAX]; /* by mission id - 128 */
    int           last_loc;                   /* the map's AvailLoc, or -1 */
} nov_misn_offer_state;

void nov_misn_offer_state_init(nov_misn_offer_state *s);

/*
 * Arrive at a location. Clears the refusal map when the location has
 * changed, unless the new one is the spaceport.
 *
 * PE: FUN_00448670 — match, its head.
 */
void nov_misn_offer_enter(nov_misn_offer_state *s, int avail_loc);

/*
 * The pool index of the next mission to offer here, or -1 when there is
 * nothing left. Highest DispWeight first, since that is the list's own
 * order.
 *
 * PE: FUN_00448670 — match, its scan.
 */
int nov_misn_offer_next(const nov_misn_pool *pool,
                        const nov_misn_offer_state *s,
                        int avail_loc,
                        const nov_misn_avail *who);

/*
 * Does this mission still pass everything MisnAvail asks about the
 * player? The location, stellar and roll were settled at list-build;
 * a control bit set since then has not been.
 *
 * PE: FUN_00441b40 with param_2 = 1 — match.
 */
int nov_misn_offer_still_ok(const nov_misn *m, const nov_misn_avail *who);

/*
 * The same question for a mission offered by a hailed ship. Only
 * AvailLoc 2 qualifies; AvailStel and the dominate sentinels do not
 * apply out in space, and the hold is checked whether or not the
 * mission asked for it to be.
 *
 * PE: FUN_00441b40 in ship-offer mode (DAT_00773eea) — match.
 */
int nov_misn_offer_from_ship_ok(const nov_misn *m, const nov_misn_avail *who);

/* Refused here: do not offer it again until the location changes. */
void nov_misn_offer_mark_refused(nov_misn_offer_state *s, nov_i16 misn_id);

/* Accepted: take it out of the list. */
void nov_misn_pool_remove(nov_misn_pool *p, nov_i16 misn_id);

int nov_misn_build_offers(nov_misn_offer *out,
                          int max_out,
                          const nov_store *store,
                          nov_i16 spob_id,
                          int avail_loc,
                          const nov_misn_avail *who /* optional */);

/*
 * World context for every On* set-expression path (Accept/Success/Abort/Failure).
 * store + cal required for Bible Sxxx auto-start; syst_id seeds accept_syst /
 * specials; spob_id is land/accept stellar.
 */
typedef struct nov_misn_world {
    const nov_store *store;
    nov_i16          syst_id;
    nov_i16          spob_id;
    nov_calendar    *cal; /* non-const: day-pass mutates */
    /*
     * Rank table, so a set string's Kxxx / Lxxx operators can grant and
     * revoke ranks. Optional; NULL simply skips them.
     */
    struct nov_rank_table *ranks;
    /*
     * Legal state, so a failed mission can apply its CompGovt penalty
     * (PE MissionFail 00440930). Optional; NULL skips it.
     */
    struct nov_legal          *legal;
    const struct nov_legal_map *legal_map;
    /*
     * Government relations, for the TravelStel / ReturnStel bands that
     * ask for a random stellar of some government's ally, enemy or
     * classmates. NULL leaves those bands unfiltered.
     */
    const struct nov_govt_table *govts;
} nov_misn_world;

void nov_misn_world_init(nov_misn_world *w,
                         const nov_store *store,
                         nov_i16 syst_id,
                         nov_i16 spob_id,
                         nov_calendar *cal);

/*
 * Accept into log; returns slot index or -1.
 * If pickup at start, reserves cargo on pilot (fails if no space).
 * Sets deadline from cal when time_limit > 0. Runs OnAccept via world.
 *
 * PE: FUN_0043f100 [MisnBegin] — subset, the PE also prints the briefing
 * and, at 0043f5a5, zeroes the accepted mission's availability-roll slot
 * (DAT_00734c20). The claim that it starts the special ships here is
 * wrong — FUN_0046a870, the only candidate, is a screen redraw; the
 * ships are spawned elsewhere. The roll-slot zero waits on the rolls
 * table being threaded through accept.
 */
/*
 * Accept an offer, using the destinations and cargo the offer list
 * already resolved. Equivalent to nov_misn_accept on the def, except
 * that the mission goes where the briefing said it would.
 *
 * PE: FUN_0043f8c0 — match, its reads of the offer slot at DAT_00776b04.
 */
int nov_misn_accept_offer(nov_misn_log *log,
                          const nov_misn_offer *offer,
                          nov_pilot *pilot,
                          const nov_misn_world *world);

int nov_misn_accept(nov_misn_log *log,
                    const nov_misn *def,
                    nov_pilot *pilot,
                    const nov_misn_world *world);

/*
 * Refuse an offered mission (not yet active): runs Bible OnRefuse set
 * expr via process_set_fx (bits G/D/S/A/F…). Does not touch the mission
 * log. Returns 0 when the mission carries Flags 0x0004 and cannot be
 * refused — the caller has to accept it instead.
 *
 * PE: FUN_00442510 — subset, the refuse arm of the offer dialog.
 */
int nov_misn_refuse(nov_misn_log *log,
                    const nov_misn *def,
                    nov_pilot *pilot,
                    const nov_misn_world *world);

/* Abort active slot; runs OnAbort (incl. Sxxx when world->store set). */
int nov_misn_abort(nov_misn_log *log,
                   int slot,
                   nov_pilot *pilot,
                   const nov_misn_world *world);

/* Abort first abortable active mission. Returns slot or -1. */
int nov_misn_abort_first(nov_misn_log *log,
                         nov_pilot *pilot,
                         const nov_misn_world *world);

/*
 * Auto-abort one active mission — what the PE runs when the player jumps
 * out with a Flags 0x0001 mission live. It is NOT the manual abort with
 * extra steps; it has its own function and its own effects, in this
 * order:
 *
 *   1. run OnAbort with the mission slot in scope, so Qnnn messages
 *      expand their tags (FUN_00448050);
 *   2. advance the calendar by DatePostInc days, one day at a time
 *      (FUN_00466cb0 per day) — the runtime field at +0x20; its disk
 *      offset is not yet located, so it parses as 0 for now;
 *   3. Flags 0x0008: take 100 units of fuel, floored at zero;
 *   4. Flags2 0x0002: pay the mission's Pay anyway;
 *   5. clear the slot (FUN_00440aa0).
 *
 * `io_fuel` is the ship's fuel store, may be NULL. Returns 1 if the slot
 * was live and aborted.
 *
 * PE: FUN_00447d90 — match, with DatePostInc pending its disk offset.
 */
/*
 * The mission pay resolver (PE FUN_00440750): positive pays credits;
 * -(10000/20000/30000+G) raise negative records in systems of
 * government G / its allies / its classmates; -40001..-40099 take that
 * many percent minus 40000 of the player's credits, truncated. `world`
 * (its legal, legal_map and govts) may be NULL, skipping the record
 * bands.
 */
void nov_misn_award_pay(nov_i32 pay,
                        nov_pilot *pilot,
                        const nov_misn_world *world);

int nov_misn_auto_abort(nov_misn_log *log,
                        int slot,
                        nov_pilot *pilot,
                        const nov_misn_world *world,
                        int *io_fuel,
                        nov_calendar *cal);

/*
 * Auto-abort every live Flags 0x0001 mission; the PE walks all sixteen
 * slots on jump-out. Returns how many aborted.
 *
 * PE: FUN_00447d90 — subset, the per-slot body; the walk is its caller's.
 */
int nov_misn_auto_abort_all(nov_misn_log *log,
                            nov_pilot *pilot,
                            const nov_misn_world *world,
                            int *io_fuel,
                            nov_calendar *cal);

/*
 * Call on successful port land. Pickup/dropoff cargo, complete missions, pay.
 * world.spob_id = landed stellar; world.store required for OnSuccess Sxxx.
 * Returns credits earned this land (>=0).
 *
 * PE: FUN_00440410 [MissionSuccess] — close, the PE splits arrival from
 * completion.
 */
int nov_misn_on_land(nov_misn_log *log,
                     nov_pilot *pilot,
                     const nov_misn_world *world,
                     int *out_completed);

/*
 * Which active mission carries cargo a government with this ScanMask
 * considers illegal (PE 00401800). -1 when the hold is clean.
 *
 * PE: FUN_00401800 — subset, the ScanMask match.
 */
int nov_misn_contraband_slot(const nov_misn_log *log, nov_u16 govt_scan_mask);

/* Confiscate + fail after a police scan caught that slot's cargo. */
int nov_misn_fail_scanned(nov_misn_log *log,
                           int slot,
                           nov_pilot *pilot,
                           const nov_misn_world *world);


/*
 * Per-frame special-ship goal progress over the live traffic:
 * - DISABLE (1): living role=2 specials with armor below the PE disable
 *   threshold; combat_goal_done when count >= special_quota.
 * - BOARD (2): quota met via nov_misn_note_boarded.
 * - OBSERVE (4): done once a living special shares the system (cloak is
 *   not modeled, so presence stands in for "onscreen").
 * - CHASE (6): done when the specials seen alive this system visit are
 *   all destroyed or have hypered out.
 *
 * PE: FUN_00443c60 — close, the PE checks on state change, not per frame.
 */
void nov_misn_update_special_goals(nov_misn_log *log,
                                   struct nov_traffic *traffic,
                                   nov_pilot *pilot,
                                   const nov_misn_world *world);

/*
 * After successful board (capture or plunder):
 * - ShipGoal BOARD (2) / RESCUE (5): role==2 advances special_prog toward
 *   quota (rescue targets spawn disabled and need one board)
 * - PickupMode BOARD (2): try_add mission cargo once (PICK_BOARD storyline path)
 * pilot may be NULL only if no cargo pickup is needed.
 *
 * PE: FUN_00443c60 — subset, the board and rescue arms.
 */
void nov_misn_note_boarded(nov_misn_log *log,
                           nov_pilot *pilot,
                           int npc_role,
                           int npc_misn_slot,
                           int npc_misn_ordinal,
                           const nov_misn_world *world);

/* Advance calendar and fail timed-out missions (e.g. after hyper). */
int nov_misn_on_day_pass(nov_misn_log *log,
                         int days,
                         nov_pilot *pilot,
                         const nov_misn_world *world,
                         int *out_failed);

/*
 * Spawn mission special ships for active slots that match current_syst
 * (Bible ShipSyst/ShipDude/ShipCount/ShipGoal/ShipBehav).
 * Call after hyper / leave land / accept-in-space. Returns total spawned.
 *
 * `spob_syst` is nov_galaxy's stellar-to-system map, INDEXED BY
 * `spöb id - 128`. With it, ShipSyst -3 and -4 put the ships in the
 * mission's travel and return systems, which is where a hundred and four
 * CE missions want them; without it those two fall back to the player's
 * own system, which is where they used to go regardless.
 *
 * PE: FUN_0043f8c0 — subset, placement and friend-or-foe; ShipSyst -5
 * (a system adjacent to the one you accepted in) and the government
 * bands still fall back to the player's system.
 */
int nov_misn_spawn_specials(nov_misn_log *log,
                            struct nov_traffic *traffic,
                            const nov_store *store,
                            nov_i16 current_syst_id,
                            const nov_i16 *spob_syst,
                            float player_x,
                            float player_y);

/* Clear specials_spawned on all actives (call when leaving system). */
void nov_misn_clear_specials_flags(nov_misn_log *log);

#ifdef __cplusplus
}
#endif

#endif /* NOV_MISN_H */
