/*
 * Game rules that sit above the individual resource modules: pilot files,
 * landing clearance, bombs, fleets, tribute and domination.
 *
 * These were app-layer helpers carved out of main.c. They take everything
 * as arguments and touch no engine state of their own, so they belong in
 * novcore where the harnesses can reach them — landing clearance in
 * particular is a rule the campaign depends on and nothing else enforces.
 */
#ifndef NOV_RULES_H
#define NOV_RULES_H

#include "nov_cron.h"
#include "nov_flet.h"
#include "nov_govt.h"
#include "nov_legal.h"
#include "nov_misn.h"
#include "nov_oops.h"
#include "nov_port.h"
#include "nov_rank.h"
#include "nov_spob.h"
#include "nov_store.h"
#include "nov_traffic.h"
#include "nov_types.h"
#include "nov_world.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Dump the hold overboard (the K key; alt includes mission cargo, which
 * aborts those missions). The five floats describe the ship the pods
 * fall from. Returns the tons jettisoned and, through
 * `out_missions_lost`, how many missions it cost.
 *
 * PE: FUN_0041f330 [JettisonCargo] — close; see nov_rules.c.
 */
int jettison_cargo(nov_pilot *pilot,
                   nov_traffic *traffic,
                   nov_misn_log *missions,
                   const nov_misn_world *world,
                   float px,
                   float py,
                   float pvx,
                   float pvy,
                   float pheading,
                   int include_mission,
                   int *out_missions_lost);

/* Pilot files under <root>/Pilots. */
int scan_pilot_files(const char *root, char names[][64], int max_names);

/*
 * The most recently modified pilot file in Pilots/, or 0 when there is
 * none — what the engine opens at startup.
 *
 * PE: FUN_004ca120 [AutoOpenLastPilot] — close; see nov_rules.c.
 */
int newest_pilot_file(const char *root, char *out, size_t out_sz);
void ensure_pilots_dir(const char *root);
void pilot_file_path_new(char *out, size_t out_sz, const char *root,
                         const char *fname);
int pilot_save_exists(const char *root);

/* Captain Hector's hull (PE përs 0x3ff ShipType, with fallbacks). */
nov_i16 hector_ship_id(const nov_store *store, nov_i16 player_ship);

/* Duration in seconds of a `snd ` resource, or 0. */
float snd_duration(const nov_store *store, nov_i16 id);

/* Bible: an escape pod outfit saves the pilot instead of ending the game. */
int player_escape_pod(const nov_pilot *pil, const nov_store *store);

/*
 * Mark the pilot dead. There is no respawn in Nova — a strict pilot is
 * gone for good, an ordinary one reloads their last save — so this only
 * records it. Returns 1 when the pilot was strict.
 */
int player_died(nov_pilot *pilot, const nov_store *store);

/*
 * Eject: the hull stays where it was, disabled and carrying whatever
 * shields and armour it had left, and the player flies off in ship 895
 * — the one CE calls "Escape Pod". Returns 0 when there is no pod
 * aboard; *out_new_hull is the ship id the player should now fly.
 *
 * The owned outfits are deliberately untouched: the PE keeps them on
 * the pilot rather than the hull, and its eject path never looks at
 * them.
 */
int player_eject(nov_pilot *pilot,
                 struct nov_traffic *traffic,
                 const nov_store *store,
                 float px,
                 float py,
                 float pvx,
                 float pvy,
                 float pheading,
                 nov_i16 hull_id,
                 float shields,
                 float armour,
                 nov_i16 *out_new_hull);

/*
 * Bible MinStatus (PE TryLandOrDock 00457580): may the player land here?
 * A mission's travel or return stellar overrides the requirement, as does
 * a rank carrying NOV_RANK_F_IGNORE_MINSTATUS. 32767 means never, -32767
 * means always.
 *
 * PE: FUN_00457580 [TryLandOrDock] — subset, the MinStatus clearance.
 */
int land_status_ok(const nov_spob *sp,
                   const nov_misn_log *missions,
                   const nov_rank_table *rt,
                   const nov_govt_table *gt,
                   int legal_record,
                   int is_dominated);
void land_status_deny(const nov_store *store, const nov_spob *sp);

/* Bible bomb outfits: tick the fuse, then detonate. */
int check_bombs(nov_pilot *pil,
                const nov_store *store,
                nov_traffic *tr,
                nov_player_vitals *vit,
                float px,
                float py,
                float *fuse,
                float dt);

int flet_rnd(int n);
int jam_roll(void);

/* Bible flët: a scheduled fleet arrives in the system. */
void spawn_fleet(nov_traffic *tr,
                 const nov_store *store,
                 const nov_world *w,
                 const nov_govt_table *gt,
                 const nov_flet_table *ft,
                 const nov_rank_table *rt,
                 const nov_bits *bits,
                 int player_legal,
                 float px,
                 float py);

/* Bible crön: run a day's timed events. Mutates the table — firing records. */
void run_cron_day(nov_cron_table *ct,
                  nov_oops_table *ot,
                  nov_world *world,
                  const nov_store *store,
                  const nov_calendar *cal,
                  nov_pilot *pilot,
                  nov_u32 base_lo,
                  nov_u32 base_hi);

/* Tribute from stellars the player has dominated. */
nov_i32 pay_daily_tribute(const nov_store *store, nov_pilot *pilot);

/*
 * Demand tribute from a stellar. On success the stellar's system id is
 * written to *out_dominated_syst so the caller can refresh its map.
 *
 * PE: FUN_00480030 — close, the demand-tribute branch of the stellar comm
 * dialog.
 */
void demand_tribute(nov_stellar *ws,
                    nov_traffic *tr,
                    const nov_store *store,
                    nov_pilot *pil,
                    nov_legal *lg,
                    const nov_legal_map *lmap,
                    const nov_govt_table *gt,
                    nov_i16 syst_id,
                    nov_i16 *out_dominated_syst);

#ifdef __cplusplus
}
#endif

#endif /* NOV_RULES_H */
