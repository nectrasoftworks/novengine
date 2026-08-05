#ifndef NOV_SAVE_H
#define NOV_SAVE_H

#include "nov_bits.h"
#include "nov_escort.h"
#include "nov_misn.h"
struct nov_legal;
#include "nov_port.h"
#include "nov_pers.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Clean-room NOVP format (docs/SAVE-FORMAT.md). v1 = base pilot; v2 + missions/meta. */
enum { NOV_SAVE_VERSION = 17 };

/*
 * Active mission progress for multi-session play.
 * Full mïsn On* text is re-parsed from store by misn_id when available;
 * pay/name/can_abort/cargo modes are stored so tests work offline.
 */
typedef struct nov_save_misn {
    nov_i16 misn_id;
    char    name[64];
    nov_i16 accept_spob;
    nov_i16 travel_spob;
    nov_i16 return_spob;
    nov_i16 accept_syst;
    nov_i16 cargo_type;
    nov_i16 cargo_qty;
    nov_i16 pickup_mode;
    nov_i16 dropoff_mode;
    nov_i16 can_abort;
    nov_i16 ship_goal;
    nov_i16 ship_count;
    nov_i32 pay_val;
    int     visited_travel;
    int     cargo_picked;
    int     cargo_dropped;
    int     deadline_day;
    /*
     * Dead since the destroy goal was moved onto the mission's own
     * ships; kept so v10 and older pilot files still line up. Always
     * written as zero.
     */
    int     kills_at_accept;
    int     kills_needed;
    int     combat_goal_done;
    /*
     * Dead since the escort goal was moved onto the mission's own
     * ships; kept so v10 and older pilot files still line up. Always
     * written as zero.
     */
    int     escort_required;
    int     special_quota;
    int     special_prog;
    int     specials_spawned;
    /*
     * v11 tail. The ship name has to survive a save or the mission's
     * story ship is renamed on reload, and the two counters are what
     * the escort goal fails on.
     */
    char    ship_name[64];
    char    ship_subtitle[64];
    int     specials_destroyed;
    int     specials_disabled;
    int     date_post_inc;
    /*
     * v12 tail. Without these two a reload replays history: OnShipDone
     * fires a second time, and a chase mission forgets it ever saw the
     * ships it is chasing.
     */
    int     ship_done_fired;
    int     specials_seen;
} nov_save_misn;

typedef struct nov_save_blob {
    /*
     * v14: the people this pilot has finished with. A përs carrying
     * Flags 0x0100 is retired once its LinkMission is accepted, and
     * without this it came back on the next reload.
     */
    nov_u8      pers_retired[NOV_PERS_RETIRED_BYTES];
    /* v13: whether this pilot has already died. */
    int         dead;
    int         credits;
    nov_i16     ship_id;
    nov_i16     syst_id;
    int         fuel;
    int         day;
    int         cargo[6];
    nov_bits    bits;
    nov_inv_slot inv[NOV_PORT_INV_MAX];
    int         inv_count;
    nov_escort_fleet escorts;
    /* v2 pilot meta (AvailRecord / AvailRating gates). */
    int         legal;
    int         combat_rating;
    /*
     * Rating POINTS — the strength-weighted accumulator the PE keeps at
     * DAT_00735444, which gates AvailRating and planetary domination.
     * combat_rating beside it is the plain kill count. Not saving this
     * meant every reload reset the player's standing to nothing.
     */
    int         rating_points;
    int         dominated_any;
    nov_i16     dominated_spob;
    /* v2 active missions */
    nov_save_misn missions[NOV_MISN_ACTIVE_MAX];
    int         mission_count;
    /* v3 pilot identity (PE NewPilot dialog 0048a7e0). */
    char        pilot_name[64];
    char        ship_name[64];
    nov_i16     gender; /* 1 male, 0 female */
    nov_i16     strict; /* strict play */
    /*
     * v4: per-system legal records (PE DAT_00733bc8). Sparse — only systems
     * whose record differs from 0 are written.
     */
    nov_i16     legal_syst[128];
    nov_i16     legal_rec[128];
    /*
     * v5: the per-stellar visited and dominated bitmaps. Both were live
     * game state that a reload used to throw away — landing fees would be
     * charged twice and dominated worlds lost their free fuel.
     */
    unsigned char visited[(0x800 + 7) / 8];
    unsigned char dominated[(0x800 + 7) / 8];
    int         legal_count;
    /*
     * v6: escort standing orders (PE ship+0xbe sell / +0xbf upgrade,
     * settled by FUN_004229d0 on the next shipyard landing). Written as
     * one packed byte per escort slot in roster order, so an order set
     * in orbit survives a save between setting and settling.
     */
    /*
     * v7: active öops disasters — the record slot (öops id - 128), the
     * stricken spöb and the days left. Live market state a reload used
     * to throw away: a disaster price vanished at F9.
     */
    nov_i16     oops_slot[16];
    nov_i16     oops_spob[16];
    nov_i16     oops_days[16];
    int         oops_count;
    /*
     * v8: jünk holdings, sparse — only non-empty stacks are written
     * (record slot = id − 128, tons aboard). The PE persists the same
     * state from the runtime table's +0x22 column.
     */
    nov_i16     junk_slot[32];
    nov_i16     junk_tons[32];
    int         junk_count;
    /*
     * v9: thinned defense fleets, sparse — spöb slot (id − 128) and the
     * survivors left. The PE persists its +0x466 column the same way.
     */
    nov_i16     def_slot[64];
    nov_i16     def_ships[64];
    int         def_count;
    /*
     * v10: reinforcement regeneration countdowns, sparse — sÿst slot
     * (id − 128) and days left (Bible ReinfIntrval; PE sÿst +0xc4).
     */
    nov_i16     reinf_slot[64];
    nov_i16     reinf_left[64];
    int         reinf_count;
    /*
     * v16: galaxy-wide stellar life state, sparse — spöb slot (id-128)
     * and the pilot map's encoding (-2 alive-override, -1 dead forever,
     * >0 days to regeneration).
     */
    nov_i16     dead_slot[64];
    nov_i16     dead_state[64];
    int         dead_count;
    /*
     * v17: the three arrays the PE's pilot file carries that a reload
     * used to throw away wholesale.
     *
     * `explored` is the per-SYSTEM map knowledge (PE record +0x1a, one
     * i16 per sÿst restored straight into sÿst+0x90 by 004cb260). It is
     * not the per-stellar `visited` above: losing it blanked the whole
     * galaxy map on reload. One bit per sÿst id − 128; the "seen from a
     * neighbour" level is derived from these on load.
     */
    unsigned char explored[(0x800 + 7) / 8];
    /*
     * Active ränks, sparse (rank id − 128). PE record 2 +0x5dde, 0x80
     * slots, guarded on load by "warning: pilot file contains invalid
     * rank".
     */
    nov_i16     rank_slot[64];
    int         rank_count;
    /*
     * Running crön events, sparse — slot (id − 128), phase and days
     * left. The PE persists the same countdown pair per crön (record 2
     * +0x3088/+0x3288, restored only while the crön resource is
     * loaded); dropping it restarted every news event on reload.
     */
    nov_i16     cron_slot[64];
    nov_i16     cron_phase[64];
    nov_i16     cron_days[64];
    int         cron_count;
} nov_save_blob;

/* Copy non-zero per-system records into / out of the blob. */
void nov_save_pack_legal(nov_save_blob *blob, const struct nov_legal *l);

/* Copy the running öops disasters into / out of the blob (v7 tail). */
struct nov_oops_table;
void nov_save_pack_oops(nov_save_blob *blob, const struct nov_oops_table *t);
void nov_save_unpack_oops(const nov_save_blob *blob, struct nov_oops_table *t);

/* Copy the jünk holdings into / out of the blob (v8 tail). */
void nov_save_pack_junk(nov_save_blob *blob, const nov_pilot *pilot);
void nov_save_unpack_junk(const nov_save_blob *blob, nov_pilot *pilot);

/* Copy the thinned defense fleets into / out of the blob (v9 tail). */
void nov_save_pack_defense(nov_save_blob *blob, const nov_pilot *pilot);
/* Copy the galaxy-wide stellar life map into / out of the blob (v16). */
void nov_save_pack_dead(nov_save_blob *blob, const struct nov_pilot *pilot);
void nov_save_unpack_dead(const nov_save_blob *blob, struct nov_pilot *pilot);
void nov_save_unpack_defense(const nov_save_blob *blob, nov_pilot *pilot);

/* Copy the reinforcement countdowns into / out of the blob (v10 tail). */
void nov_save_pack_reinf(nov_save_blob *blob, const nov_pilot *pilot);
void nov_save_unpack_reinf(const nov_save_blob *blob, nov_pilot *pilot);
void nov_save_unpack_legal(const nov_save_blob *blob, struct nov_legal *l);

/* Copy the per-system map knowledge into / out of the blob (v17 tail). */
struct nov_galaxy;
void nov_save_pack_explored(nov_save_blob *blob, const struct nov_galaxy *g);
void nov_save_unpack_explored(const nov_save_blob *blob,
                              struct nov_galaxy *g);

/* Copy the active ränks into / out of the blob (v17 tail). */
struct nov_rank_table;
void nov_save_pack_ranks(nov_save_blob *blob, const struct nov_rank_table *t);
void nov_save_unpack_ranks(const nov_save_blob *blob,
                           struct nov_rank_table *t);

/* Copy the running crön events into / out of the blob (v17 tail). */
struct nov_cron_table;
void nov_save_pack_crons(nov_save_blob *blob, const struct nov_cron_table *t);
void nov_save_unpack_crons(const nov_save_blob *blob,
                           struct nov_cron_table *t);

int nov_save_write(const char *path, const nov_save_blob *s);
int nov_save_read(const char *path, nov_save_blob *s);

/* Pack / unpack active mission log into the save blob (shipped path). */
void nov_save_pack_missions(nov_save_blob *blob, const nov_misn_log *log);
/*
 * Restore mission log from blob. If store is non-NULL, re-parse full mïsn
 * defs (On* strings, avail bits) by id; progress always comes from the blob.
 */
void nov_save_unpack_missions(const nov_save_blob *blob,
                              nov_misn_log *log,
                              const nov_store *store);

/* Copy pilot meta fields into / out of blob. */
void nov_save_pack_pilot_meta(nov_save_blob *blob, const nov_pilot *p);
void nov_save_unpack_pilot_meta(const nov_save_blob *blob, nov_pilot *p);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SAVE_H */
