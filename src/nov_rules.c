/*
 * novengine game rules: the app-level rule helpers that sat between
 * main.c's globals — pilot files, landing clearance, bombs, fleets,
 * crons, tribute and domination — carved out of main.c. App layer.
 */
#include "nov_rules.h"

#include "nov_trade.h"

#include "nov_bits.h"
#include "nov_board.h"
#include "nov_desc.h"
#include "nov_dominate.h"
#include "nov_dude.h"
#include "nov_hail.h"
#include "nov_outf.h"
#include "nov_log.h"
#include "nov_rnd.h"
#include "nov_sound.h"
#include "nov_strl.h"

#include <time.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * List the pilot files under <root>/Pilots.
 *
 * PE: none — the PE puts up the host file dialog over the same folder.
 */
int scan_pilot_files(const char *root,
                            char names[][64],
                            int max_names)
{
    char dirpath[512];
    DIR *dir;
    struct dirent *ent;
    int n = 0;

    snprintf(dirpath, sizeof(dirpath), "%s/Pilots",
             root != NULL ? root : ".");
    dir = opendir(dirpath);
    if (dir == NULL) {
        return 0;
    }
    while ((ent = readdir(dir)) != NULL && n < max_names) {
        const char *dot = strrchr(ent->d_name, '.');
        /* Engine saves plus CE .plt pilots (docs/re/pilot-file-ce.md). */
        if (dot == NULL ||
            (strcmp(dot, ".npil") != 0 && strcmp(dot, ".plt") != 0)) {
            continue;
        }
        snprintf(names[n], 64, "%.63s", ent->d_name);
        n++;
    }
    closedir(dir);
    return n;
}

/*
 * Dump the hold overboard. Every standard commodity and jünk stack goes;
 * with `include_mission` the mission cargo goes too, and each mission it
 * belonged to is aborted. The tonnage leaves as pods — one per five
 * tons, at least one and at most twelve — dropped from the player and
 * from every escort carrying for you, each inheriting that ship's
 * position and velocity.
 *
 * Returns the tons dumped.
 *
 * PE: FUN_0041f330 [JettisonCargo] — close: the pod count
 * (clamp(tons/5, 1, 12)), the per-ship drop through 0041f800, the
 * mission-cargo arm and the hold clear are all matched. The PE scales
 * an escort's share by its hold against the player's; the engine's
 * escorts do not carry mission cargo yet, so every ship drops the same
 * count.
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
                   int *out_missions_lost)
{
    int tons = 0;
    int pods;
    int i;
    int lost = 0;

    if (out_missions_lost != NULL) {
        *out_missions_lost = 0;
    }
    if (pilot == NULL) {
        return 0;
    }
    for (i = 0; i < NOV_CARGO_TYPES; i++) {
        if (pilot->cargo[i] > 0) {
            tons += pilot->cargo[i];
            pilot->cargo[i] = 0;
        }
    }
    for (i = 0; i < NOV_JUNK_MAX; i++) {
        if (pilot->junk[i] > 0) {
            tons += pilot->junk[i];
            pilot->junk[i] = 0;
        }
    }
    if (include_mission && missions != NULL) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            nov_misn_active *a = &missions->active[i];

            if (!a->used || a->cargo_qty <= 0 || !a->cargo_picked ||
                a->cargo_dropped) {
                continue;
            }
            tons += a->cargo_qty;
            /*
             * The PE clears the carried flag and then fails the mission
             * (00440bf0) — you cannot deliver what you threw away.
             */
            a->cargo_picked = 0;
            pilot->misn_cargo = pilot->misn_cargo >= a->cargo_qty
                                    ? pilot->misn_cargo - a->cargo_qty
                                    : 0;
            (void)nov_misn_abort(missions, i, pilot, world);
            lost++;
        }
    }
    if (out_missions_lost != NULL) {
        *out_missions_lost = lost;
    }
    if (tons <= 0) {
        return 0;
    }
    /* One pod per five tons, TRUNCATED (PE 0x00575278 = 5.0), clamped
     * to [1, 12]; (tons+2)/5 rounded and ran one high at mod 3 or 4. */
    pods = tons / 5;
    if (pods < 1) {
        pods = 1;
    }
    if (pods > 12) {
        pods = 12;
    }
    if (traffic != NULL) {
        int per = tons / pods;
        int rem = tons - per * pods;
        int k;

        if (per < 1) {
            per = 1;
        }
        for (k = 0; k < pods; k++) {
            int load = per + (k < rem ? 1 : 0);

            (void)nov_traffic_spawn_pickup_v(traffic, px, py, pvx, pvy,
                                             pheading, load);
        }
    }
    return tons;
}

/*
 * The pilot file the player last used: the most recently modified one
 * in Pilots/. Returns 0 when there is none.
 *
 * PE: FUN_004ca120 [AutoOpenLastPilot] — close, the PE remembers the
 * name in its preferences (a Str255 at DAT_00863f32 + the 0x82 prefs
 * record) rather than dating the directory; the effect — the last
 * pilot you played is the one open at startup — is the same, and it
 * survives the prefs file being lost.
 */
int newest_pilot_file(const char *root, char *out, size_t out_sz)
{
    char names[32][64];
    int n = scan_pilot_files(root, names, 32);
    int best = -1;
    time_t best_t = 0;
    int i;

    if (out == NULL || out_sz == 0) {
        return 0;
    }
    out[0] = '\0';
    for (i = 0; i < n; i++) {
        char path[600];
        struct stat st;

        snprintf(path, sizeof(path), "%s/Pilots/%s",
                 root != NULL ? root : ".", names[i]);
        if (stat(path, &st) != 0) {
            continue;
        }
        if (best < 0 || st.st_mtime > best_t) {
            best = i;
            best_t = st.st_mtime;
        }
    }
    if (best < 0) {
        return 0;
    }
    snprintf(out, out_sz, "%.63s", names[best]);
    return 1;
}

/*
 * Captain Hector's hull, from përs 1151's ShipType.
 *
 * PE: none — the PE reads it out of the loaded përs table; the engine
 * keeps no përs table, so this re-reads the resource.
 */
nov_i16 hector_ship_id(const nov_store *store, nov_i16 player_ship)
{
    nov_type t;
    const nov_res_ref *ref;
    const char *env = getenv("NOV_HECTOR_SHIP");
    if (nov_type_parse("pers", &t) == NOV_OK &&
        (ref = nov_store_find(store, &t, (nov_i16)1151)) != NULL) {
        nov_u32 len = 0;
        const nov_u8 *d = nov_store_data(store, ref, &len);
        if (d != NULL && len >= 12) {
            nov_i16 ship = (nov_i16)((d[10] << 8) | d[11]);
            if (ship >= 128) {
                return ship;
            }
        }
    }
    if (env != NULL && atoi(env) >= 128) {
        return (nov_i16)atoi(env);
    }
    return player_ship;
}

/*
 * PE saves pilots under the game dir; create Pilots/ on demand.
 *
 * PE: none — host filesystem plumbing.
 */
void ensure_pilots_dir(const char *root)
{
    char path[520];
    snprintf(path, sizeof(path), "%s/Pilots",
             (root != NULL && root[0] != '\0') ? root : "EV Nova");
    (void)mkdir(path, 0755);
}

/*
 * Sanitize a pilot-file display name into "<name>.npil". PE lets the
 * name-entry dialog (FUN_00497900) pass anything the OS allows; the
 * engine strips path separators only.
 *
 * PE: none — file naming; the PE hands the typed name straight to the host
 * save dialog.
 */
static void pilot_file_path(char *out,
                            size_t out_sz,
                            const char *root,
                            const char *fname)
{
    char clean[64];
    size_t i;
    size_t n = 0;
    for (i = 0; fname != NULL && fname[i] != '\0' && n + 1 < sizeof(clean);
         i++) {
        char c = fname[i];
        if (c == '/' || c == '\\') {
            c = '-';
        }
        clean[n++] = c;
    }
    clean[n] = '\0';
    if (clean[0] == '\0') {
        snprintf(clean, sizeof(clean), "pilot");
    }
    snprintf(out, out_sz, "%s/Pilots/%s.npil",
             (root != NULL && root[0] != '\0') ? root : "EV Nova", clean);
}

/*
 * As pilot_file_path, but never lands on an existing file: the New Pilot
 * dialog's default file name is rolled from only three STR# 128 entries,
 * so confirming the default has a 1-in-3 chance of colliding with an
 * earlier pilot — and the PE's save dialog would prompt before
 * replacing, which our dialog cannot. "<name> 2.npil" onward instead.
 *
 * PE: none — collision avoidance our own dialog needs; the PE's save
 * dialog prompts before it replaces a file.
 */
void pilot_file_path_new(char *out,
                                size_t out_sz,
                                const char *root,
                                const char *fname)
{
    int k;

    pilot_file_path(out, out_sz, root, fname);
    for (k = 2; k < 100; k++) {
        FILE *fp = fopen(out, "rb");
        char numbered[80];

        if (fp == NULL) {
            return; /* free slot */
        }
        fclose(fp);
        snprintf(numbered, sizeof(numbered), "%.64s %d", fname, k);
        pilot_file_path(out, out_sz, root, numbered);
    }
}

/*
 * PE: none — menu plumbing.
 */
int pilot_save_exists(const char *root)
{
    char names[1][64];
    /* Any *.npil under Pilots counts (PE: file dialog opens unconditionally). */
    return scan_pilot_files(root, names, 1) > 0;
}

/*
 * Duration in seconds of snd `id`, or 0 when the resource is missing.
 *
 * PE: none — SDL audio; the PE asks the Sound Manager for the length.
 */
float snd_duration(const nov_store *store, nov_i16 id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (store == NULL || id < 128) {
        return 0.0f;
    }
    memcpy(t.bytes, "snd ", 4);
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return 0.0f;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return 0.0f;
    }
    return nov_sound_duration(blob, (unsigned long)len);
}

/*
 * PE: Bible oütf escape pod — subset, the message only; the respawn is
 * the caller's.
 */
int player_escape_pod(const nov_pilot *pil, const nov_store *store)
{
    nov_desc d;

    if (pil == NULL || !pil->has_escape_pod) {
        return 0;
    }
    if (nov_desc_load(&d, store, 13999) == NOV_OK && d.text[0] != '\0') {
        nov_log("%s\n", d.text);
    } else {
        nov_log("You eject in your escape pod.\n");
    }
    return 1;
}

/*
 * The player has been destroyed. There is no respawn in Nova: the
 * manual says a strict pilot who dies "is truly dead", and an ordinary
 * one reopens the file and resumes from the last save. Either way the
 * run is over, so this only marks the pilot and reports which it was.
 *
 * Returns 1 when the pilot is strict and the mark is permanent.
 *
 * PE: none — the PE's death handling is its own modal chain; this is
 * the state change under it.
 */
int player_died(nov_pilot *pilot, const nov_store *store)
{
    nov_desc d;

    if (pilot == NULL) {
        return 0;
    }
    pilot->dead = 1;
    if (nov_desc_load(&d, store, 13998) == NOV_OK && d.text[0] != '\0') {
        nov_log("%s\n", d.text);
    }
    nov_log(pilot->strict ? "Your pilot is dead.\n"
                          : "Your ship has been destroyed. Reopen the pilot "
                            "to resume from your last save.\n");
    return pilot->strict ? 1 : 0;
}

/*
 * Eject. The hull stays where it was, disabled, carrying the shields
 * and armour it had left — you can go back and board your own ship —
 * and you fly away in ship 895, which CE calls "Escape Pod".
 *
 * The PE leaves the owned-outfit table alone: it lives on the pilot,
 * not the hull, so ejecting does not itself take your outfits. It also
 * has a carrier arm (FUN_00464520/00464590, "captains of carrier class
 * ships can use one of their on board fighters as an escape pod") which
 * needs bay contents we do not track.
 *
 * PE: FUN_004510b9 — close, its derelict spawn and the `+0x76 = 0x2ff`
 * hull swap; the carrier arm is the subset left out.
 */
int player_eject(nov_pilot *pilot,
                 nov_traffic *traffic,
                 const nov_store *store,
                 float px,
                 float py,
                 float pvx,
                 float pvy,
                 float pheading,
                 nov_i16 hull_id,
                 float shields,
                 float armour,
                 nov_i16 *out_new_hull)
{
    int slot;

    if (out_new_hull != NULL) {
        *out_new_hull = -1;
    }
    if (pilot == NULL || !pilot->has_escape_pod) {
        return 0;
    }
    if (traffic != NULL && store != NULL && hull_id >= 128) {
        slot = nov_traffic_spawn_ship(traffic, store, hull_id, px, py,
                                      pheading);
        if (slot >= 0) {
            nov_npc *n = &traffic->npcs[slot];

            n->body.vx = pvx;
            n->body.vy = pvy;
            n->shields = shields;
            n->armor = armour;
            n->disabled = 1;
            n->fof = NOV_FOF_NEUTRAL;
        }
    }
    (void)player_escape_pod(pilot, store);
    if (out_new_hull != NULL) {
        *out_new_hull = NOV_SHIP_ESCAPE_POD;
    }
    return 1;
}

/*
 * PE TryLandOrDock (00457580) landing permission: the player may land
 * when the current system's legal record reaches the spöb's MinStatus,
 * with -32767 meaning "always" and +32767 "never". A spöb that is the
 * travel or return stop of an active mission always clears you, as
 * does rank flag 0x0200 for the spöb's government (or an ally). The
 * PE also consults the Require/Contribute gate here; the engine does
 * not model Contribute bits yet.
 *
 * PE: FUN_00457580 [TryLandOrDock] — subset, the MinStatus clearance.
 */
int land_status_ok(const nov_spob *sp,
                          const nov_misn_log *missions,
                          const nov_rank_table *rt,
                          const nov_govt_table *gt,
                          int legal_record,
                          int is_dominated)
{
    int i;

    /*
     * A dominated stellar clears you outright (TryLandOrDock 0045929d
     * reads spöb +0x46 and grants landing on it): conquering a planet
     * is exactly what buys you landing rights when your record would
     * otherwise refuse you.
     */
    if (is_dominated) {
        return 1;
    }
    if (sp->min_status == 32767) {
        /* fall through to the overrides */
    } else if (sp->min_status == -32767 ||
               (int)sp->min_status <= legal_record) {
        return 1;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        const nov_misn_active *a = &missions->active[i];

        if (a->used && (a->travel_spob == sp->id ||
                        a->return_spob == sp->id)) {
            return 1;
        }
    }
    if (sp->government >= 0 &&
        nov_rank_grants(rt, gt, sp->government,
                        NOV_RANK_F_IGNORE_MINSTATUS)) {
        return 1;
    }
    return 0;
}

/*
 * PE TryLandOrDock denial: STR# 2002 line 81 for a hypergate, 82 for a
 * station dock, 83 for a landing.
 *
 * PE: FUN_00457580 [TryLandOrDock] — subset, the denial strings.
 */
void land_status_deny(const nov_store *store, const nov_spob *sp)
{
    char dl[128];
    int didx = nov_spob_is_hypergate(sp)               ? 81
               : (sp->flags1 & NOV_SPOB_STATION) != 0u ? 82
                                                       : 83;

    if (nov_strl_get_one(store, 2002, didx, dl, sizeof(dl)) == NOV_OK) {
        nov_log("%s: %s\n", sp->name, dl);
    } else {
        nov_log("%s refuses your landing request.\n", sp->name);
    }
}

/*
 * Bombs — PE FUN_0046d4b0 (arming) and FUN_0044b120 (the fuse).
 *
 * A ModType 47 outfit with ModVal above zero arms a lethal bomb; a
 * ModType 50 arms the nonlethal kind, and a lethal one already aboard
 * takes precedence. The fuse is NOV_BOMB_FUSE_S of accumulated frame
 * time SEEDED at rnd(100) (0044da75), so the countdown is 201-300 s, and
 * it restarts at every stats rebuild — which is exactly why a plot bomb
 * can be carried between refits without ending the run.
 *
 * At the end of it the PE plays a warning sound and then branches on the
 * kind: the lethal bomb sets the player's vitals to -1 and shows the
 * dësc named by its ModVal (STR# 2002 idx 38, "A bomb has exploded
 * onboard your ship!"), while the nonlethal one composes "Your <outfit>
 * has exploded!" from STR# 2002 idx 39 + the name + idx 40 (singular) or
 * 41 (plural), removes itself, and damages the player without killing.
 *
 * Returns 1 when the lethal bomb went off.
 */
#define NOV_BOMB_FUSE_S 300.0f

/*
 * PE: FUN_0044b120 — close, the fuse and both detonations; the arming half
 * lives in FUN_0046d4b0 and we rebuild the bomb kind on every stats
 * rebuild rather than keeping a runtime flag.
 */
int check_bombs(nov_pilot *pil,
                       const nov_store *store,
                       nov_traffic *tr,
                       nov_player_vitals *vit,
                       float px,
                       float py,
                       float *fuse,
                       float dt)
{
    char line[220];

    if (pil == NULL || vit == NULL || pil->bomb_kind == 0) {
        if (fuse != NULL) {
            *fuse = 0.0f;
        }
        return 0;
    }
    /*
     * The PE seeds the fuse counter at rnd(100) and counts UP to 300,
     * so the real countdown is 201-300 seconds — not a flat 300. A
     * fresh fuse is exactly 0; seed it on that first tick.
     */
    if (*fuse == 0.0f) {
        *fuse = (float)nov_rnd(100);
    }
    *fuse += dt;
    if (*fuse < NOV_BOMB_FUSE_S) {
        return 0;
    }
    *fuse = 0.0f;

    if (pil->bomb_kind == 1) {
        nov_desc d;

        (void)d;
        /*
         * The PE composes "Your <outfit> has exploded!" (idx 39 + name +
         * 40/41) and falls back to idx 38 only when the outfit has no
         * name — it loads NO dësc here, which we used to.
         */
        if (nov_strl_get_one(store, 2002, 38, line, sizeof(line)) == NOV_OK) {
            nov_log("%s\n", line);
        }
        /*
         * The bomb's boom is the expiry default, bööm 128 — type 0
         * here, since a negative now (rightly) spawns nothing.
         */
        (void)nov_traffic_spawn_explosion(tr, store, px, py, 0, 0);
        vit->shields = 0.0f;
        vit->armor = 0.0f;
        vit->fuel = 0;
        vit->alive = 0;
        vit->deaths++;
        return 1;
    }

    /* Nonlethal: "Your <outfit> has exploded!" */
    {
        char head[80];
        char tail[80];
        const char *name = "cargo";
        nov_outf o;

        if (pil->bomb_outf >= 128) {
            nov_type ot;
            const nov_res_ref *oref;

            if (nov_type_parse("outf", &ot) == NOV_OK &&
                (oref = nov_store_find(store, &ot, pil->bomb_outf)) != NULL) {
                nov_u32 olen = 0;
                const nov_u8 *ob = nov_store_data(store, oref, &olen);

                if (ob != NULL &&
                    nov_outf_parse(&o, pil->bomb_outf, oref->name, ob,
                                   (size_t)olen) == NOV_OK) {
                    name = o.name;
                }
            }
        }
        head[0] = '\0';
        tail[0] = '\0';
        (void)nov_strl_get_one(store, 2002, 39, head, sizeof(head));
        (void)nov_strl_get_one(store, 2002, 40, tail, sizeof(tail));
        nov_log("%s %s %s\n", head[0] ? head : "Your", name,
               tail[0] ? tail : "has exploded!");
    }
    (void)nov_traffic_spawn_explosion(tr, store, px, py,
                                      pil->nonlethal_boom, 0);
    vit->armor *= 0.5f;
    if (vit->armor < 1.0f) {
        vit->armor = 1.0f;
    }
    /* It "randomly destroys itself", so the outfit goes with it. */
    if (pil->bomb_outf >= 128) {
        nov_i32 unit = 0;

        (void)nov_pilot_remove_outf(pil, pil->bomb_outf, 1, &unit);
    }
    pil->bomb_kind = 0;
    return 0;
}

/*
 * PE: none — an adapter so nov_flet_* can reach the engine RNG.
 */
int flet_rnd(int n)
{
    return nov_rnd(n);
}

/*
 * Bring a flët in from hyperspace. Bible: a fleet is "a collection of
 * ships that can be made to appear randomly throughout the galaxy" — the
 * flagship and its rolled escorts arrive together, all under the fleet's
 * government, and the fleet's Quote (with '#' replaced by a random digit)
 * is announced as they come through.
 *
 * PE: FUN_004259b0 — close, the roster, government and Quote; the PE's
 * arrival geometry and its freighter cargo roll are not modelled.
 */
void spawn_fleet(nov_traffic *tr,
                 const nov_store *store,
                 const nov_world *w,
                 const nov_govt_table *gt,
                 const nov_flet_table *ft,
                 const nov_rank_table *rt,
                 const nov_bits *bits,
                 int player_legal,
                 float px,
                 float py)
{
    const nov_flet *f;
    nov_i16 ships[32];
    int n;
    int i;
    int placed = 0;

    f = nov_flet_pick(ft, w->syst.id, w->syst.government, gt, bits,
                      flet_rnd);
    if (f == NULL) {
        return;
    }
    n = nov_flet_roster(f, ships, (int)(sizeof(ships) / sizeof(ships[0])),
                        flet_rnd);
    for (i = 0; i < n; i++) {
        /* Fleets arrive in loose company, not stacked on one point. */
        float ax = px + (float)(nov_rnd(600) - 300);
        float ay = py + (float)(nov_rnd(600) - 300);
        int slot = nov_traffic_spawn_special(tr, store, ships[i], ax, ay,
                                             (float)nov_rnd(360),
                                             NOV_FOF_NEUTRAL, 0);

        if (slot < 0) {
            break;
        }
        tr->npcs[slot].gov = f->govt;
        placed++;
    }
    if (placed < 1) {
        return;
    }
    nov_traffic_refresh_fof(tr, gt, rt, (nov_i16)-1, player_legal);
    if (f->quote >= 128) {
        char line[220];

        if (nov_strl_get_one(store, f->quote, nov_rnd(8), line,
                             sizeof(line)) == NOV_OK &&
            line[0] != '\0') {
            nov_flet_quote_digits(line, flet_rnd);
            nov_log("%s\n", line);
        }
    }
    nov_log("%s jumps in (%d ships).\n", f->name, placed);
}

/*
 * PE: none — an adapter over the engine RNG.
 */
int jam_roll(void)
{
    return nov_rnd(100);
}

/*
 * PE: none — an adapter over the engine RNG (the PE rolls FUN_004683b0).
 */
static int cron_rnd100(void)
{
    return nov_rnd(100);
}

/*
 * One game day of crön evaluation. The Contribute flags an active cron
 * publishes feed the next day's Require tests, which is how a chain of
 * events gates itself.
 *
 * PE: FUN_00439500 [CronDayTick] — subset, the day driver; the PE gathers
 * Contribute from the player's ship, ranks and outfits too (FUN_0046cca0).
 */
void run_cron_day(nov_cron_table *ct,
                  nov_oops_table *ot,
                  nov_world *world,
                  const nov_store *store,
                  const nov_calendar *cal,
                  nov_pilot *pilot,
                  nov_u32 base_lo,
                  nov_u32 base_hi)
{
    nov_u32 lo = 0;
    nov_u32 hi = 0;

    if (cal == NULL || pilot == NULL) {
        return;
    }
    /*
     * The stellars' armour arm of the same PE day tick: living ones heal,
     * destroyed ones count DeadTime down in days and come back.
     */
    if (world != NULL) {
        int regen[8];
        int nr = nov_world_day_tick(world, &pilot->bits, regen, 8);
        int i;

        for (i = 0; i < nr; i++) {
            nov_log("%s has regenerated.\n",
                    world->stellars[regen[i]].spob.name);
        }
        /* Loaded stellars write their state back to the life map. */
        for (i = 0; i < world->stellar_count; i++) {
            const nov_stellar *st = &world->stellars[i];

            if (!st->valid) {
                continue;
            }
            nov_pilot_set_spob_dead(
                pilot, st->spob.id,
                !st->destroyed
                    ? (nov_i16)-2
                    : (st->spob.dead_time < 0
                           ? (nov_i16)-1
                           : (nov_i16)(st->regen_days + 1)));
        }
    }
    /*
     * The PE's day tick walks the GLOBAL spöb table: a world destroyed
     * in another system counts its DeadTime down too, and comes back
     * without the player watching. Its OnRegen string is skipped out of
     * sight — the loaded-system pass above runs it when present.
     */
    {
        int i;

        for (i = 0; i < 0x800; i++) {
            int in_world = 0;
            int k;

            if (pilot->spob_dead[i] <= 0) {
                continue;
            }
            if (world != NULL) {
                for (k = 0; k < world->stellar_count; k++) {
                    if (world->stellars[k].valid &&
                        world->stellars[k].spob.id == (nov_i16)(i + 128)) {
                        in_world = 1;
                        break;
                    }
                }
            }
            if (in_world) {
                continue; /* the loaded pass already ticked it */
            }
            pilot->spob_dead[i]--;
            if (pilot->spob_dead[i] == 0) {
                pilot->spob_dead[i] = -2; /* regenerated, off-screen */
            }
        }
    }
    if (ct != NULL && ct->count != 0) {
        nov_cron_contribute(ct, &lo, &hi);
        /*
         * GetPlayerContribute (0046cca0) ORs the player's shipclass,
         * ränk and oütf Contribute into the same pair the crön half
         * fills, so a crön Require test sees the WHOLE mask — the same
         * one mission availability sees. Passing only the crön half made
         * a Require on a ship/rank/outfit bit read differently here.
         */
        lo |= base_lo;
        hi |= base_hi;
        (void)nov_cron_day_tick(ct, cal->day, cal->month, cal->year,
                                &pilot->bits, lo, hi, cron_rnd100);
    }
    /*
     * The öops roll runs on the same day boundary (PE FUN_00466cb0
     * calls FUN_00424f90 beside the crön tick). No Stellar -1 picker:
     * no stock record uses it, and one stays idle without one.
     */
    if (ot != NULL) {
        nov_oops_day(ot, &pilot->bits, NULL, NULL);
    }
    /* The shops' stock rolls turn over with the calendar (00466cb0). */
    nov_port_day_rolls();
    /*
     * Reinforcement fleets regenerate: every positive per-system day
     * counter loses one (00466cb0's sÿst +0xc4 loop).
     */
    {
        int i;

        for (i = 0; i < 0x800; i++) {
            if (pilot->reinf_days[i] > 0) {
                pilot->reinf_days[i]--;
            }
        }
    }
    /*
     * Dominated stellars regrow their thinned defense fleets at 1/450
     * per day (00466cb0's +0x466 arm, gated on the dominated byte
     * +0x46), up to the authored fleet. The PE compares against
     * DefCount % 1000 for wave-encoded counts — an oddity that can
     * exceed the decoded fleet; the decoded total caps it here.
     */
    if (store != NULL) {
        nov_type ty;
        int i;

        if (nov_type_parse("spob", &ty) == NOV_OK) {
            for (i = 0; i < 0x800; i++) {
                nov_i16 id = (nov_i16)(128 + i);
                const nov_res_ref *ref;
                const nov_u8 *blob;
                nov_u32 len = 0;
                nov_spob sp;
                nov_i16 total;

                if (pilot->def_left[i] < 0 ||
                    !nov_pilot_spob_dominated(pilot, id)) {
                    continue;
                }
                if (nov_rnd(450) != 0) {
                    continue;
                }
                ref = nov_store_find(store, &ty, id);
                if (ref == NULL) {
                    continue;
                }
                blob = nov_store_data(store, ref, &len);
                if (blob == NULL ||
                    nov_spob_parse(&sp, id, ref->name, blob, (size_t)len) !=
                        NOV_OK) {
                    continue;
                }
                total = nov_spob_def_fleet(&sp);
                if (pilot->def_left[i] < total) {
                    pilot->def_left[i]++;
                    if (pilot->def_left[i] >= total) {
                        pilot->def_left[i] = -1; /* fully regrown */
                    }
                }
            }
        }
    }
}

/*
 * Tribute for one day. Every stellar the player holds pays its Tribute
 * (Bible: "the stellar's tribute payout when dominated"; the 1000 x
 * TechLevel default is already expanded by the spöb parser). Returns the
 * credits added.
 *
 * PE: FUN_00423540 — close, the same per-dominated-stellar payout; ours
 * re-reads each spöb from the store and floors the tribute at zero.
 */
nov_i32 pay_daily_tribute(const nov_store *store, nov_pilot *pilot)
{
    nov_type t;
    nov_i32 total = 0;
    int id;

    if (store == NULL || pilot == NULL || !nov_pilot_dominates_any(pilot)) {
        return 0;
    }
    if (nov_type_parse("spob", &t) != NOV_OK) {
        return 0;
    }
    for (id = 128; id < 128 + 0x800; id++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;

        if (!nov_pilot_spob_dominated(pilot, (nov_i16)id)) {
            continue;
        }
        ref = nov_store_find(store, &t, (nov_i16)id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_spob_parse(&sp, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        total += nov_dom_tribute(&sp);
    }
    if (total > 0) {
        pilot->credits += total;
        nov_log("  Tribute: %d cr (credits %d)\n", (int)total,
               pilot->credits);
    }
    return total;
}

/*
 * Demand tribute from a stellar — PE stellar comm dialog 00480030,
 * option 3. Every demand lowers your standing whatever the outcome; the
 * stellar then either laughs, scrambles a wave of its defence fleet, or
 * surrenders once that fleet is spent and none are left flying.
 *
 * STR# 3002 lines, with the station wording one index above the planet
 * wording throughout: 0x1a/0x1b surrender, 0x24/0x25 release, and index 2
 * for the refusal.
 *
 * PE: FUN_00480030 — close, the demand-tribute branch of the stellar comm
 * dialog; the dialog chrome and the defender launch (FUN_00421fd0) differ.
 */
void demand_tribute(nov_stellar *ws,
                    nov_traffic *tr,
                    const nov_store *store,
                    nov_pilot *pil,
                    nov_legal *lg,
                    const nov_legal_map *lmap,
                    const nov_govt_table *gt,
                    nov_i16 syst_id,
                    nov_i16 *out_dominated_syst)
{
    const nov_spob *sp = &ws->spob;
    int station = (sp->flags1 & NOV_SPOB_STATION) != 0u;
    int wave_out = nov_traffic_defenders_alive(tr, sp->id);
    int launch = 0;
    nov_dom_result r;
    char line[220];
    int new_legal = 0;
    int ci;

    /*
     * Rating POINTS, not kills. 00480fa3 reads DAT_00735444 — the
     * strength-weighted accumulator — which is the same global the
     * AvailRating gate at 00441ec8 reads. Passing the kill count made
     * domination need 12800 kills instead of 12800 rating points, which
     * is unreachable in practice.
     */
    r = nov_dom_demand(&ws->dom, sp, pil->rating_points, wave_out, &launch);

    /*
     * The DEMAND is a crime, but a RELEASE is not — the PE's release arm
     * contains no crime call at all. Charging one here blackened your
     * record for voluntarily letting a world go. A world already yours
     * (NONE) is not a fresh crime either.
     */
    if (r != NOV_DOM_RELEASED && r != NOV_DOM_NONE) {
        if (nov_dom_status_penalty(sp, (int)nov_legal_get(lg, syst_id),
                                   &new_legal)) {
            nov_legal_set(lg, syst_id, new_legal);
        }
        (void)nov_legal_apply(lg, lmap, gt, syst_id, sp->government,
                              NOV_CRIME_KILL);
    }
    /*
     * The thinned (or, on release, restored) fleet count is persistent —
     * PE spöb +0x466 lives on the resident table and in the pilot file.
     */
    nov_pilot_set_def_left(pil, sp->id, ws->dom.fleet_left);

    switch (r) {
    case NOV_DOM_NONE:
        nov_log("%s is already yours.\n", sp->name);
        break;
    case NOV_DOM_TOO_WEAK:
        /* PE shows message class 1 — they do not take you seriously. */
        if (nov_hail_message(store, 1, nov_rnd(5), line, sizeof(line)) ==
                NOV_OK &&
            line[0] != '\0') {
            nov_log("%s: %s\n", sp->name, line);
        } else {
            nov_log("%s does not take your demand seriously.\n", sp->name);
        }
        break;
    case NOV_DOM_WAVE_OUT:
    case NOV_DOM_DEFIANT:
        if (nov_hail_message(store, 2, nov_rnd(5), line, sizeof(line)) ==
                NOV_OK &&
            line[0] != '\0') {
            nov_log("%s: %s\n", sp->name, line);
        }
        if (r == NOV_DOM_DEFIANT) {
            int k;
            int up = 0;

            /* PE charges the crime five more times when a wave goes up. */
            for (ci = 0; ci < 5; ci++) {
                (void)nov_legal_apply(lg, lmap, gt, syst_id, sp->government,
                                      NOV_CRIME_KILL);
            }
            for (k = 0; k < launch; k++) {
                if (nov_traffic_launch_defender(tr, store, sp->defense_dude,
                                                sp->id, sp->government,
                                                ws->wx, ws->wy,
                                                nov_rnd(360)) >= 0) {
                    up++;
                }
            }
            nov_log("%s launches %d defender%s.\n", sp->name, up,
                   up == 1 ? "" : "s");
        }
        break;
    case NOV_DOM_SURRENDER:
        for (ci = 0; ci < 5; ci++) {
            (void)nov_legal_apply(lg, lmap, gt, syst_id, sp->government,
                                  NOV_CRIME_KILL);
        }
        if (nov_strl_get_one(store, 3002, station ? 0x1b : 0x1a, line,
                             sizeof(line)) == NOV_OK &&
            line[0] != '\0') {
            nov_log("%s: %s\n", sp->name, line);
        }
        nov_log("%s submits to your rule.\n", sp->name);
        nov_pilot_spob_set_dominated(pil, sp->id, 1);
        pil->dominated_any = 1;
        pil->dominated_spob = sp->id;
        if (out_dominated_syst != NULL) {
            *out_dominated_syst = syst_id;
        }
        if (sp->on_dominate[0] != '\0') {
            (void)nov_bits_apply(&pil->bits, sp->on_dominate);
        }
        break;
    case NOV_DOM_RELEASED:
        if (nov_strl_get_one(store, 3002, station ? 0x25 : 0x24, line,
                             sizeof(line)) == NOV_OK &&
            line[0] != '\0') {
            nov_log("%s: %s\n", sp->name, line);
        }
        nov_log("%s is released.\n", sp->name);
        nov_pilot_spob_set_dominated(pil, sp->id, 0);
        pil->dominated_any = nov_pilot_dominates_any(pil);
        if (!pil->dominated_any) {
            pil->dominated_spob = 0;
            if (out_dominated_syst != NULL) {
                *out_dominated_syst = -1;
            }
        }
        if (sp->on_release[0] != '\0') {
            (void)nov_bits_apply(&pil->bits, sp->on_release);
        }
        break;
    }
    pil->legal = nov_legal_get(lg, syst_id);
}
