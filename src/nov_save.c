#include "nov_save.h"
#include "nov_oops.h"

#include "nov_cron.h"
#include "nov_galaxy.h"
#include "nov_legal.h"
#include "nov_log.h"
#include "nov_rank.h"

#include "nov_rmap.h"
#include "nov_store.h"
#include "nov_trade.h"

#include <stdio.h>
#include <string.h>

/*
 * The NOVP container is little-endian throughout, unlike every resource
 * the game reads.
 *
 * PE: none — clean-room save format; the CE pilot file is a fixed-size
 * big-endian struct written by the PE with no per-field helpers
 * (docs/re/pilot-file-ce.md).
 */
static void wr_u16(FILE *f, unsigned v)
{
    unsigned char b[2];
    b[0] = (unsigned char)(v & 0xff);
    b[1] = (unsigned char)((v >> 8) & 0xff);
    fwrite(b, 1, 2, f);
}

/* PE: none — NOVP container primitive, see wr_u16. */
static void wr_i32(FILE *f, int v)
{
    unsigned char b[4];
    unsigned u = (unsigned)v;
    b[0] = (unsigned char)(u & 0xff);
    b[1] = (unsigned char)((u >> 8) & 0xff);
    b[2] = (unsigned char)((u >> 16) & 0xff);
    b[3] = (unsigned char)((u >> 24) & 0xff);
    fwrite(b, 1, 4, f);
}

/* PE: none — NOVP container primitive, see wr_u16. */
static int rd_u16(FILE *f, unsigned *out)
{
    unsigned char b[2];
    if (fread(b, 1, 2, f) != 2) {
        return 0;
    }
    *out = (unsigned)b[0] | ((unsigned)b[1] << 8);
    return 1;
}

/* PE: none — NOVP container primitive, see wr_u16. */
static int rd_i32(FILE *f, int *out)
{
    unsigned char b[4];
    unsigned u;
    if (fread(b, 1, 4, f) != 4) {
        return 0;
    }
    u = (unsigned)b[0] | ((unsigned)b[1] << 8) | ((unsigned)b[2] << 16) |
        ((unsigned)b[3] << 24);
    *out = (int)u;
    return 1;
}

/*
 * Copy the pilot's identity and standing into the save blob.
 *
 * PE: none — marshalling step for the NOVP layout. The PE writes the
 * same state straight out of its globals into fixed offsets of the .plt
 * record (FUN_004cb260 is the reading half).
 */
void nov_save_pack_pilot_meta(nov_save_blob *blob, const nov_pilot *p)
{
    if (blob == NULL || p == NULL) {
        return;
    }
    blob->legal = p->legal;
    blob->combat_rating = p->combat_rating;
    blob->rating_points = p->rating_points;
    blob->dominated_any = p->dominated_any;
    blob->dominated_spob = p->dominated_spob;
    memcpy(blob->visited, p->visited, sizeof(blob->visited));
    memcpy(blob->dominated, p->dominated, sizeof(blob->dominated));
    snprintf(blob->pilot_name, sizeof(blob->pilot_name), "%s", p->name);
    snprintf(blob->ship_name, sizeof(blob->ship_name), "%s", p->ship_name);
    blob->gender = (nov_i16)p->gender;
    blob->strict = (nov_i16)p->strict;
    blob->dead = p->dead;
    memcpy(blob->pers_retired, p->pers_retired, sizeof(blob->pers_retired));
}

/* PE: none — marshalling step, see nov_save_pack_pilot_meta. */
void nov_save_unpack_pilot_meta(const nov_save_blob *blob, nov_pilot *p)
{
    if (blob == NULL || p == NULL) {
        return;
    }
    p->legal = blob->legal;
    p->combat_rating = blob->combat_rating;
    p->rating_points = blob->rating_points;
    p->dominated_any = blob->dominated_any;
    p->dominated_spob = blob->dominated_spob;
    memcpy(p->visited, blob->visited, sizeof(p->visited));
    memcpy(p->dominated, blob->dominated, sizeof(p->dominated));
    snprintf(p->name, sizeof(p->name), "%s", blob->pilot_name);
    snprintf(p->ship_name, sizeof(p->ship_name), "%s", blob->ship_name);
    p->gender = blob->gender != 0;
    p->strict = blob->strict != 0;
    p->dead = blob->dead != 0;
    memcpy(p->pers_retired, blob->pers_retired, sizeof(p->pers_retired));
}

/*
 * Flatten the active-mission table into the blob's fixed slot array,
 * preferring live per-instance values over the mission definition's.
 *
 * PE: FUN_004cb260 [PilotFileRead] — close, in reverse: the CE record
 * carries 16 mission slots as a 0x14-byte status block plus a full
 * 0x8e6-byte runtime image of the mïsn each, so the PE stores the whole
 * definition where this stores the id and re-parses on load.
 */
void nov_save_pack_missions(nov_save_blob *blob, const nov_misn_log *log)
{
    int i;
    int n = 0;
    if (blob == NULL) {
        return;
    }
    memset(blob->missions, 0, sizeof(blob->missions));
    blob->mission_count = 0;
    if (log == NULL) {
        return;
    }
    for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
        const nov_misn_active *a = &log->active[i];
        nov_save_misn *m;
        if (!a->used) {
            continue;
        }
        if (n >= NOV_MISN_ACTIVE_MAX) {
            break;
        }
        m = &blob->missions[n++];
        m->misn_id = a->def.id;
        snprintf(m->name, sizeof(m->name), "%s", a->def.name);
        m->accept_spob = a->accept_spob;
        m->travel_spob = a->travel_spob;
        m->return_spob = a->return_spob;
        m->accept_syst = a->accept_syst;
        m->cargo_type = a->cargo_type >= 0 ? (nov_i16)a->cargo_type
                                           : a->def.cargo_type;
        m->cargo_qty = a->cargo_qty > 0 ? (nov_i16)a->cargo_qty
                                        : a->def.cargo_qty;
        m->pickup_mode = a->def.pickup_mode;
        m->dropoff_mode = a->def.dropoff_mode;
        m->can_abort = a->def.can_abort;
        m->ship_goal = a->def.ship_goal;
        m->ship_count = a->def.ship_count;
        m->pay_val = a->def.pay_val;
        m->visited_travel = a->visited_travel;
        m->cargo_picked = a->cargo_picked;
        m->cargo_dropped = a->cargo_dropped;
        m->deadline_day = a->deadline_day;
        m->kills_at_accept = 0; /* v10 and older wire slot, now unused */
        m->kills_needed = 0; /* v10 and older wire slot, now unused */
        m->combat_goal_done = a->combat_goal_done;
        m->escort_required = 0; /* v10 and older wire slot, now unused */
        snprintf(m->ship_name, sizeof(m->ship_name), "%.63s", a->ship_name);
        snprintf(m->ship_subtitle, sizeof(m->ship_subtitle), "%.63s",
                 a->ship_subtitle);
        m->specials_destroyed = a->specials_destroyed;
        m->specials_disabled = a->specials_disabled;
        m->date_post_inc = a->date_post_inc;
        m->ship_done_fired = a->ship_done_fired;
        m->specials_seen = a->specials_seen;
        m->special_quota = a->special_quota;
        m->special_prog = a->special_prog;
        m->specials_spawned = a->specials_spawned;
    }
    blob->mission_count = n;
}

/*
 * Rebuild the active-mission table. The definition is re-parsed from the
 * store when the id still resolves, so a plug-in's edited On* strings
 * take effect on load; the saved copy is the fallback.
 *
 * PE: FUN_004cb260 [PilotFileRead] — subset. Two things the anchor's
 * per-slot tail does and we do not: it re-fetches both mission quote
 * strings and RE-ROLLS each of the sixteen slots' ship-name timer
 * (+0x69 = rnd(0x46) + 0x46, +0x67 = 0) — sixteen RNG draws every load,
 * so our stream sits sixteen draws ahead of the original's. The
 * warn-and-zero id validation belongs to the stellar/system/ship/outfit
 * fields of this function, NOT to missions, which fall back to the saved
 * copy. Modelling the re-roll waits on a mission ship-name timer field.
 */
void nov_save_unpack_missions(const nov_save_blob *blob,
                              nov_misn_log *log,
                              const nov_store *store)
{
    int i;
    if (log == NULL) {
        return;
    }
    nov_misn_log_init(log);
    if (blob == NULL || blob->mission_count <= 0) {
        return;
    }
    for (i = 0; i < blob->mission_count && i < NOV_MISN_ACTIVE_MAX; i++) {
        const nov_save_misn *m = &blob->missions[i];
        nov_misn_active *a = &log->active[i];
        nov_misn parsed;
        int have_parse = 0;

        memset(a, 0, sizeof(*a));
        a->used = 1;
        if (store != NULL && m->misn_id >= 128) {
            nov_type t_misn;
            const nov_res_ref *ref;
            const nov_u8 *data;
            nov_u32 len = 0;
            (void)nov_type_parse("misn", &t_misn);
            ref = nov_store_find(store, &t_misn, m->misn_id);
            if (ref != NULL) {
                data = nov_store_data(store, ref, &len);
                if (data != NULL &&
                    nov_misn_parse(&parsed, m->misn_id, ref->name, data,
                                   (size_t)len) == NOV_OK) {
                    a->def = parsed;
                    have_parse = 1;
                }
            }
        }
        if (!have_parse) {
            memset(&a->def, 0, sizeof(a->def));
            a->def.id = m->misn_id;
            snprintf(a->def.name, sizeof(a->def.name), "%s", m->name);
            a->def.pay_val = m->pay_val;
            a->def.can_abort = m->can_abort;
            a->def.cargo_type = m->cargo_type;
            a->def.cargo_qty = m->cargo_qty;
            a->def.pickup_mode = m->pickup_mode;
            a->def.dropoff_mode = m->dropoff_mode;
            a->def.ship_goal = m->ship_goal;
            a->def.ship_count = m->ship_count;
            a->def.travel_stel = m->travel_spob;
            a->def.return_stel = m->return_spob;
        }
        a->accept_spob = m->accept_spob;
        a->travel_spob = m->travel_spob;
        a->return_spob = m->return_spob;
        a->accept_syst = m->accept_syst;
        /*
         * A pilot file is untrusted input and cargo_type indexes a
         * six-slot array, so clamp it here rather than trusting whatever
         * the file claims.
         */
        a->cargo_type =
            (m->cargo_type >= 0 && m->cargo_type < NOV_CARGO_TYPES)
                ? m->cargo_type
                : -1;
        a->cargo_qty = m->cargo_qty;
        a->visited_travel = m->visited_travel;
        a->cargo_picked = m->cargo_picked;
        a->cargo_dropped = m->cargo_dropped;
        a->deadline_day = m->deadline_day;
        a->combat_goal_done = m->combat_goal_done;
        snprintf(a->ship_name, sizeof(a->ship_name), "%.63s", m->ship_name);
        snprintf(a->ship_subtitle, sizeof(a->ship_subtitle), "%.63s",
                 m->ship_subtitle);
        a->specials_destroyed = m->specials_destroyed;
        a->specials_disabled = m->specials_disabled;
        a->date_post_inc = m->date_post_inc;
        a->ship_done_fired = m->ship_done_fired;
        a->specials_seen = m->specials_seen;
        a->special_quota = m->special_quota;
        a->special_prog = m->special_prog;
        a->specials_spawned = m->specials_spawned;
        log->active_count++;
    }
}

/* PE: none — NOVP mission record, see nov_save_pack_missions. */
static void wr_misn(FILE *f, const nov_save_misn *m)
{
    wr_u16(f, (unsigned)m->misn_id);
    fwrite(m->name, 1, 64, f);
    wr_u16(f, (unsigned)m->accept_spob);
    wr_u16(f, (unsigned)m->travel_spob);
    wr_u16(f, (unsigned)m->return_spob);
    wr_u16(f, (unsigned)m->accept_syst);
    wr_u16(f, (unsigned)m->cargo_type);
    wr_u16(f, (unsigned)m->cargo_qty);
    wr_u16(f, (unsigned)m->pickup_mode);
    wr_u16(f, (unsigned)m->dropoff_mode);
    wr_u16(f, (unsigned)m->can_abort);
    wr_u16(f, (unsigned)m->ship_goal);
    wr_u16(f, (unsigned)m->ship_count);
    wr_i32(f, m->pay_val);
    wr_i32(f, m->visited_travel);
    wr_i32(f, m->cargo_picked);
    wr_i32(f, m->cargo_dropped);
    wr_i32(f, m->deadline_day);
    wr_i32(f, m->kills_at_accept);
    wr_i32(f, m->kills_needed);
    wr_i32(f, m->combat_goal_done);
    wr_i32(f, m->escort_required);
    wr_i32(f, m->special_quota);
    wr_i32(f, m->special_prog);
    wr_i32(f, m->specials_spawned);
}

/*
 * Smaller of the two, for counts that must not outrun their array.
 *
 * PE: none — NOVP plumbing.
 */
static int clampi(int n, int cap)
{
    if (n < 0) {
        return 0;
    }
    return n > cap ? cap : n;
}

/* PE: none — NOVP mission record, see nov_save_pack_missions. */
static int rd_misn(FILE *f, nov_save_misn *m)
{
    unsigned u;
    memset(m, 0, sizeof(*m));
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->misn_id = (nov_i16)u;
    if (fread(m->name, 1, 64, f) != 64) {
        return 0;
    }
    m->name[63] = '\0';
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->accept_spob = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->travel_spob = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->return_spob = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->accept_syst = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->cargo_type = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->cargo_qty = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->pickup_mode = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->dropoff_mode = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->can_abort = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->ship_goal = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        return 0;
    }
    m->ship_count = (nov_i16)u;
    if (!rd_i32(f, &m->pay_val) || !rd_i32(f, &m->visited_travel) ||
        !rd_i32(f, &m->cargo_picked) || !rd_i32(f, &m->cargo_dropped) ||
        !rd_i32(f, &m->deadline_day) || !rd_i32(f, &m->kills_at_accept) ||
        !rd_i32(f, &m->kills_needed) || !rd_i32(f, &m->combat_goal_done) ||
        !rd_i32(f, &m->escort_required) || !rd_i32(f, &m->special_quota) ||
        !rd_i32(f, &m->special_prog) || !rd_i32(f, &m->specials_spawned)) {
        return 0;
    }
    return 1;
}

/*
 * Store the per-system legal records sparsely — most systems are zero.
 *
 * PE: FUN_004cb260 [PilotFileRead] — close, the CE record holds the
 * same thing as a dense **0x800**-entry i16 array at **+0x141a**; this
 * drops the zeroes and caps at 128 entries.
 *
 * The offset this note used to give, +0xe6ce, is the 64-slot escort
 * ship-type roster — 004cb260 reads it with a `% 1000` and an "invalid
 * escort ship type" warning. Sizing this block from that would have
 * truncated 2048 systems' records to 64 and landed them on the escort
 * list. DAT_00733bc8 is confirmed as the legal array by ApplyStartChar,
 * which walks all 0x800 system slots at stride 0x1fc writing the chär's
 * per-government starting status into it.
 */
void nov_save_pack_legal(nov_save_blob *blob, const struct nov_legal *l)
{
    int i;
    if (blob == NULL || l == NULL) {
        return;
    }
    blob->legal_count = 0;
    for (i = 0; i < NOV_LEGAL_MAX_SYST && blob->legal_count < 128; i++) {
        if (l->rec[i] == 0) {
            continue;
        }
        blob->legal_syst[blob->legal_count] = (nov_i16)i;
        blob->legal_rec[blob->legal_count] = l->rec[i];
        blob->legal_count++;
    }
}

/* PE: none — the reverse of nov_save_pack_legal's sparse encoding. */
void nov_save_unpack_legal(const nov_save_blob *blob, struct nov_legal *l)
{
    int i;
    if (blob == NULL || l == NULL) {
        return;
    }
    for (i = 0; i < blob->legal_count && i < 128; i++) {
        nov_i16 sid = blob->legal_syst[i];
        if (sid >= 0 && sid < NOV_LEGAL_MAX_SYST) {
            l->rec[sid] = blob->legal_rec[i];
        }
    }
}

/*
 * PE: none — NOVP tail plumbing; the PE persists the resident sÿst
 * table's +0xc4 column inside the .plt record.
 */
void nov_save_pack_reinf(nov_save_blob *blob, const nov_pilot *pilot)
{
    int i;

    blob->reinf_count = 0;
    if (pilot == NULL) {
        return;
    }
    for (i = 0; i < 0x800 && blob->reinf_count < 64; i++) {
        if (pilot->reinf_days[i] > 0) {
            blob->reinf_slot[blob->reinf_count] = (nov_i16)i;
            blob->reinf_left[blob->reinf_count] = pilot->reinf_days[i];
            blob->reinf_count++;
        }
    }
}

/*
 * PE: none — NOVP tail plumbing (see nov_save_pack_reinf).
 */
void nov_save_unpack_reinf(const nov_save_blob *blob, nov_pilot *pilot)
{
    int i;

    if (pilot == NULL) {
        return;
    }
    memset(pilot->reinf_days, 0, sizeof(pilot->reinf_days));
    for (i = 0; i < blob->reinf_count && i < 64; i++) {
        int slot = blob->reinf_slot[i];

        if (slot >= 0 && slot < 0x800 && blob->reinf_left[i] > 0) {
            pilot->reinf_days[slot] = blob->reinf_left[i];
        }
    }
}

/*
 * PE: none — NOVP tail plumbing; the PE persists its resident spöb
 * table's +0x466 column inside the .plt record.
 */
void nov_save_pack_defense(nov_save_blob *blob, const nov_pilot *pilot)
{
    int i;

    blob->def_count = 0;
    if (pilot == NULL) {
        return;
    }
    for (i = 0; i < 0x800 && blob->def_count < 64; i++) {
        if (pilot->def_left[i] >= 0) {
            blob->def_slot[blob->def_count] = (nov_i16)i;
            blob->def_ships[blob->def_count] = pilot->def_left[i];
            blob->def_count++;
        }
    }
}

/*
 * PE: none — v16 tail plumbing: the stellar life map the PE keeps as
 * live armour/countdown columns of its resident spöb table.
 */
void nov_save_pack_dead(nov_save_blob *blob, const nov_pilot *pilot)
{
    int i;

    blob->dead_count = 0;
    if (pilot == NULL) {
        return;
    }
    for (i = 0; i < 0x800 && blob->dead_count < 64; i++) {
        if (pilot->spob_dead[i] != 0) {
            blob->dead_slot[blob->dead_count] = (nov_i16)i;
            blob->dead_state[blob->dead_count] = pilot->spob_dead[i];
            blob->dead_count++;
        }
    }
}

/* PE: none — restores the packed destroyed-spöb list into the pilot. */
void nov_save_unpack_dead(const nov_save_blob *blob, nov_pilot *pilot)
{
    int i;

    if (pilot == NULL) {
        return;
    }
    for (i = 0; i < 0x800; i++) {
        pilot->spob_dead[i] = 0;
    }
    for (i = 0; i < blob->dead_count && i < 64; i++) {
        int slot = blob->dead_slot[i];

        if (slot >= 0 && slot < 0x800) {
            pilot->spob_dead[slot] = blob->dead_state[i];
        }
    }
}

/*
 * PE: none — NOVP tail plumbing (see nov_save_pack_defense).
 */
void nov_save_unpack_defense(const nov_save_blob *blob, nov_pilot *pilot)
{
    int i;

    if (pilot == NULL) {
        return;
    }
    for (i = 0; i < 0x800; i++) {
        pilot->def_left[i] = -1;
    }
    for (i = 0; i < blob->def_count && i < 64; i++) {
        int slot = blob->def_slot[i];

        if (slot >= 0 && slot < 0x800 && blob->def_ships[i] >= 0) {
            pilot->def_left[slot] = blob->def_ships[i];
        }
    }
}

/*
 * PE: none — NOVP tail plumbing; the PE keeps the same column in the
 * .plt record (jünk holdings, FUN_004cb260's +0x22 reads).
 */
void nov_save_pack_junk(nov_save_blob *blob, const nov_pilot *pilot)
{
    int i;

    blob->junk_count = 0;
    if (pilot == NULL) {
        return;
    }
    for (i = 0; i < NOV_JUNK_MAX && blob->junk_count < 32; i++) {
        if (pilot->junk[i] > 0) {
            blob->junk_slot[blob->junk_count] = (nov_i16)i;
            blob->junk_tons[blob->junk_count] = pilot->junk[i];
            blob->junk_count++;
        }
    }
}

/*
 * PE: none — NOVP tail plumbing (see nov_save_pack_junk).
 */
void nov_save_unpack_junk(const nov_save_blob *blob, nov_pilot *pilot)
{
    int i;

    if (pilot == NULL) {
        return;
    }
    memset(pilot->junk, 0, sizeof(pilot->junk));
    for (i = 0; i < blob->junk_count && i < 32; i++) {
        int slot = blob->junk_slot[i];

        if (slot >= 0 && slot < NOV_JUNK_MAX && blob->junk_tons[i] > 0) {
            pilot->junk[slot] = blob->junk_tons[i];
        }
    }
}

/*
 * PE: none — NOVP tail plumbing; the PE persists the same state inside
 * the .plt record's öops region (read back by FUN_004cb260).
 */
void nov_save_pack_oops(nov_save_blob *blob, const struct nov_oops_table *t)
{
    int i;

    blob->oops_count = 0;
    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_OOPS_MAX && blob->oops_count < 16; i++) {
        if (t->loaded[i] && t->st[i].days_left > 0 &&
            t->st[i].active_spob >= 128) {
            blob->oops_slot[blob->oops_count] = (nov_i16)i;
            blob->oops_spob[blob->oops_count] = t->st[i].active_spob;
            blob->oops_days[blob->oops_count] = t->st[i].days_left;
            blob->oops_count++;
        }
    }
}

/*
 * PE: none — NOVP tail plumbing (see nov_save_pack_oops).
 */
void nov_save_unpack_oops(const nov_save_blob *blob,
                          struct nov_oops_table *t)
{
    int i;

    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_OOPS_MAX; i++) {
        t->st[i].active_spob = -1;
        t->st[i].days_left = -1;
    }
    for (i = 0; i < blob->oops_count && i < 16; i++) {
        int slot = blob->oops_slot[i];

        if (slot >= 0 && slot < NOV_OOPS_MAX && t->loaded[slot]) {
            t->st[slot].active_spob = blob->oops_spob[i];
            t->st[slot].days_left = blob->oops_days[i];
        }
    }
}

/*
 * Bitmap of visited systems by sÿst id − 128.
 *
 * PE: FUN_004c7dd0 [PilotFileWrite] — close, the record's first array:
 * one i16 exploration level per sÿst (+0x1a, from sÿst+0x90). We keep
 * only the "been there" bit; 004cb260's derived "seen from a neighbour"
 * level is recomputed from the links on load (nov_galaxy).
 */
void nov_save_pack_explored(nov_save_blob *blob, const struct nov_galaxy *g)
{
    int i;

    memset(blob->explored, 0, sizeof(blob->explored));
    if (g == NULL) {
        return;
    }
    for (i = 0; i < g->count; i++) {
        int slot = g->sys[i].id - 128;

        if (g->sys[i].visited && slot >= 0 && slot < 0x800) {
            blob->explored[slot >> 3] |= (unsigned char)(1u << (slot & 7));
        }
    }
}

/* PE: FUN_004cb260 [PilotFileRead] — close, the reverse of the above. */
void nov_save_unpack_explored(const nov_save_blob *blob, struct nov_galaxy *g)
{
    int i;

    if (g == NULL) {
        return;
    }
    for (i = 0; i < g->count; i++) {
        int slot = g->sys[i].id - 128;

        g->sys[i].visited =
            (slot >= 0 && slot < 0x800 &&
             (blob->explored[slot >> 3] & (1u << (slot & 7))) != 0)
                ? 1
                : 0;
    }
}

/*
 * Active ränks, sparse by rank id − 128.
 *
 * PE: FUN_004c7dd0 [PilotFileWrite] — close; the PE writes a dense 0x80
 * i16 flag array (record 2 +0x5dde) where this keeps only the set slots.
 */
void nov_save_pack_ranks(nov_save_blob *blob, const struct nov_rank_table *t)
{
    int i;

    blob->rank_count = 0;
    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_RANK_MAX && blob->rank_count < 64; i++) {
        if (t->loaded[i] && t->active[i]) {
            blob->rank_slot[blob->rank_count] = (nov_i16)i;
            blob->rank_count++;
        }
    }
}

/*
 * PE: FUN_004cb260 [PilotFileRead] — close: an active flag whose rank
 * resource is gone is dropped with a warning, exactly the anchor's
 * "warning: pilot file contains invalid rank" branch.
 */
void nov_save_unpack_ranks(const nov_save_blob *blob, struct nov_rank_table *t)
{
    int i;

    if (t == NULL) {
        return;
    }
    memset(t->active, 0, sizeof(t->active));
    for (i = 0; i < blob->rank_count && i < 64; i++) {
        int slot = blob->rank_slot[i];

        if (slot < 0 || slot >= NOV_RANK_MAX || !t->loaded[slot]) {
            nov_log("warning: pilot file contains invalid rank\n");
            continue;
        }
        t->active[slot] = 1;
    }
}

/*
 * Running crön events, sparse by crön id − 128.
 *
 * PE: FUN_004c7dd0 [PilotFileWrite] — close; the PE writes each crön's
 * countdown pair dense (record 2 +0x3088 duration, +0x3288 on-day) where
 * this stores slot, phase and days for the non-idle ones only.
 */
void nov_save_pack_crons(nov_save_blob *blob, const struct nov_cron_table *t)
{
    int i;

    blob->cron_count = 0;
    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_CRON_MAX && blob->cron_count < 64; i++) {
        if (!t->loaded[i]) {
            continue;
        }
        if (t->st[i].phase == NOV_CRON_IDLE && t->st[i].days_left <= 0) {
            continue;
        }
        blob->cron_slot[blob->cron_count] = (nov_i16)i;
        blob->cron_phase[blob->cron_count] = (nov_i16)t->st[i].phase;
        blob->cron_days[blob->cron_count] = (nov_i16)t->st[i].days_left;
        blob->cron_count++;
    }
}

/*
 * PE: FUN_004cb260 [PilotFileRead] — close: the anchor restores the
 * pair only while the crön resource is still loaded, and so does this.
 */
void nov_save_unpack_crons(const nov_save_blob *blob, struct nov_cron_table *t)
{
    int i;

    if (t == NULL) {
        return;
    }
    for (i = 0; i < NOV_CRON_MAX; i++) {
        t->st[i].phase = NOV_CRON_IDLE;
        t->st[i].days_left = 0;
    }
    for (i = 0; i < blob->cron_count && i < 64; i++) {
        int slot = blob->cron_slot[i];
        int phase = blob->cron_phase[i];

        if (slot < 0 || slot >= NOV_CRON_MAX || !t->loaded[slot]) {
            continue;
        }
        if (phase < NOV_CRON_IDLE || phase > NOV_CRON_POST) {
            continue;
        }
        t->st[slot].phase = (nov_cron_phase)phase;
        t->st[slot].days_left =
            blob->cron_days[i] > 0 ? blob->cron_days[i] : 0;
    }
}

/*
 * Write a NOVP pilot file. Each version appended a tail rather than
 * changing what came before, so old files still load (nov_save_read).
 *
 * PE: none — clean-room format. The PE writes the fixed ~0xE952-byte
 * big-endian .plt record instead; nov_plt reads that one directly.
 */
int nov_save_write(const char *path, const nov_save_blob *s)
{
    FILE *f;
    int i;
    if (path == NULL || s == NULL) {
        return NOV_ERR_ARG;
    }
    f = fopen(path, "wb");
    if (f == NULL) {
        return NOV_ERR_IO;
    }
    fwrite("NOVP", 1, 4, f);
    wr_u16(f, (unsigned)NOV_SAVE_VERSION);
    wr_i32(f, s->credits);
    wr_u16(f, (unsigned)s->ship_id);
    wr_u16(f, (unsigned)s->syst_id);
    wr_i32(f, s->fuel);
    wr_i32(f, s->day);
    for (i = 0; i < 6; i++) {
        wr_i32(f, s->cargo[i]);
    }
    fwrite(s->bits.bytes, 1, sizeof(s->bits.bytes), f);
    /*
     * Every count written here is the number of records that actually
     * follow it. Writing a larger one and then truncating the loop puts
     * a lie in the stream, and the reader has no way to recover: it
     * would consume the wrong number of bytes and every later field —
     * including the version tails — would be read from the middle of
     * something else.
     */
    wr_u16(f, (unsigned)clampi(s->inv_count, NOV_PORT_INV_MAX));
    for (i = 0; i < s->inv_count && i < NOV_PORT_INV_MAX; i++) {
        wr_u16(f, (unsigned)s->inv[i].id);
        wr_u16(f, (unsigned)s->inv[i].count);
        wr_i32(f, (int)s->inv[i].unit_price);
    }
    {
        int used = 0;

        for (i = 0; i < NOV_ESCORT_MAX; i++) {
            if (s->escorts.slots[i].used) {
                used++;
            }
        }
        wr_u16(f, (unsigned)used); /* what follows, not what was claimed */
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        if (!s->escorts.slots[i].used) {
            continue;
        }
        wr_u16(f, (unsigned)s->escorts.slots[i].ship_id);
        wr_i32(f, s->escorts.slots[i].hire_cost);
        fwrite(s->escorts.slots[i].name, 1, 32, f);
    }
    /* v2 tail */
    wr_i32(f, s->legal);
    wr_i32(f, s->combat_rating);
    wr_i32(f, s->dominated_any);
    wr_u16(f, (unsigned)s->dominated_spob);
    wr_u16(f, (unsigned)clampi(s->mission_count, NOV_MISN_ACTIVE_MAX));
    for (i = 0; i < s->mission_count && i < NOV_MISN_ACTIVE_MAX; i++) {
        wr_misn(f, &s->missions[i]);
    }
    /* v3 tail: pilot identity */
    fwrite(s->pilot_name, 1, sizeof(s->pilot_name), f);
    fwrite(s->ship_name, 1, sizeof(s->ship_name), f);
    wr_u16(f, (unsigned)s->gender);
    wr_u16(f, (unsigned)s->strict);
    /* v4 tail: sparse per-system legal records */
    wr_u16(f, (unsigned)s->legal_count);
    for (i = 0; i < s->legal_count && i < 128; i++) {
        wr_u16(f, (unsigned)s->legal_syst[i]);
        wr_u16(f, (unsigned)s->legal_rec[i]);
    }
    /* v5 tail: per-stellar visited and dominated bitmaps. */
    (void)fwrite(s->visited, 1, sizeof(s->visited), f);
    (void)fwrite(s->dominated, 1, sizeof(s->dominated), f);
    /*
     * v6 tail: escort standing orders, one byte per used slot in the
     * same roster order the slots were written above — bit 0 sell,
     * bit 1 upgrade.
     */
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        if (!s->escorts.slots[i].used) {
            continue;
        }
        (void)fputc((s->escorts.slots[i].sell_off ? 1 : 0) |
                        (s->escorts.slots[i].upgrade ? 2 : 0),
                    f);
    }
    /* v7 tail: active öops disasters. */
    wr_u16(f, (unsigned)s->oops_count);
    for (i = 0; i < s->oops_count && i < 16; i++) {
        wr_u16(f, (unsigned)s->oops_slot[i]);
        wr_u16(f, (unsigned)s->oops_spob[i]);
        wr_u16(f, (unsigned)s->oops_days[i]);
    }
    /* v8 tail: jünk holdings. */
    wr_u16(f, (unsigned)s->junk_count);
    for (i = 0; i < s->junk_count && i < 32; i++) {
        wr_u16(f, (unsigned)s->junk_slot[i]);
        wr_u16(f, (unsigned)s->junk_tons[i]);
    }
    /* v9 tail: thinned defense fleets. */
    wr_u16(f, (unsigned)s->def_count);
    for (i = 0; i < s->def_count && i < 64; i++) {
        wr_u16(f, (unsigned)s->def_slot[i]);
        wr_u16(f, (unsigned)s->def_ships[i]);
    }
    /* v10 tail: reinforcement regeneration countdowns. */
    wr_u16(f, (unsigned)s->reinf_count);
    for (i = 0; i < s->reinf_count && i < 64; i++) {
        wr_u16(f, (unsigned)s->reinf_slot[i]);
        wr_u16(f, (unsigned)s->reinf_left[i]);
    }
    /* v11 tail: mission ship names and the specials each mission has lost. */
    for (i = 0; i < s->mission_count && i < NOV_MISN_ACTIVE_MAX; i++) {
        const nov_save_misn *m = &s->missions[i];

        fwrite(m->ship_name, 1, 64, f);
        fwrite(m->ship_subtitle, 1, 64, f);
        wr_i32(f, m->specials_destroyed);
        wr_i32(f, m->specials_disabled);
        wr_i32(f, m->date_post_inc);
    }
    /* v12 tail: the two flags a reload must not replay. */
    for (i = 0; i < s->mission_count && i < NOV_MISN_ACTIVE_MAX; i++) {
        wr_i32(f, s->missions[i].ship_done_fired);
        wr_i32(f, s->missions[i].specials_seen);
    }
    /* v13 tail: the death mark. */
    wr_i32(f, s->dead);
    /* v14 tail: the people this pilot has finished with. */
    fwrite(s->pers_retired, 1, sizeof(s->pers_retired), f);
    /* v15 tail: rating points, which are not the kill count. */
    wr_i32(f, s->rating_points);
    /* v16 tail: galaxy-wide stellar life state, sparse. */
    wr_u16(f, (unsigned)s->dead_count);
    for (i = 0; i < s->dead_count && i < 64; i++) {
        wr_u16(f, (unsigned)s->dead_slot[i]);
        wr_u16(f, (unsigned)s->dead_state[i]);
    }
    /* v17 tail: map knowledge, active ränks, running crön events. */
    (void)fwrite(s->explored, 1, sizeof(s->explored), f);
    wr_u16(f, (unsigned)clampi(s->rank_count, 64));
    for (i = 0; i < s->rank_count && i < 64; i++) {
        wr_u16(f, (unsigned)s->rank_slot[i]);
    }
    wr_u16(f, (unsigned)clampi(s->cron_count, 64));
    for (i = 0; i < s->cron_count && i < 64; i++) {
        wr_u16(f, (unsigned)s->cron_slot[i]);
        wr_u16(f, (unsigned)s->cron_phase[i]);
        wr_u16(f, (unsigned)s->cron_days[i]);
    }
    fclose(f);
    return NOV_OK;
}

/*
 * Read a NOVP pilot file of any version this build knows, defaulting the
 * tails a file predates. Everything read is treated as untrusted: counts
 * are clamped to the arrays they index before the loop that fills them.
 *
 * PE: FUN_004c7dd0 [PilotFileWrite] — none of its format: clean-room
 * container, see nov_save_write. The PE's reader is
 * FUN_004cb260 over the .plt record.
 */
int nov_save_read(const char *path, nov_save_blob *s)
{
    FILE *f;
    char magic[4];
    unsigned ver = 0;
    unsigned u;
    int i;
    int nesc;
    int ninv;
    int nmisn;
    if (path == NULL || s == NULL) {
        return NOV_ERR_ARG;
    }
    memset(s, 0, sizeof(*s));
    f = fopen(path, "rb");
    if (f == NULL) {
        return NOV_ERR_IO;
    }
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "NOVP", 4) != 0) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_u16(f, &ver) || ver < 1 || ver > (unsigned)NOV_SAVE_VERSION) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_i32(f, &s->credits)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    s->ship_id = (nov_i16)u;
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    s->syst_id = (nov_i16)u;
    if (!rd_i32(f, &s->fuel) || !rd_i32(f, &s->day)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    for (i = 0; i < 6; i++) {
        if (!rd_i32(f, &s->cargo[i])) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
    }
    if (fread(s->bits.bytes, 1, sizeof(s->bits.bytes), f) !=
        sizeof(s->bits.bytes)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    /*
     * A count past our capacity is read to the end and the surplus
     * dropped, not skipped over: leaving those bytes in the stream
     * would misalign every field after them.
     */
    ninv = (int)u;
    s->inv_count = ninv > NOV_PORT_INV_MAX ? NOV_PORT_INV_MAX : ninv;
    for (i = 0; i < ninv; i++) {
        nov_inv_slot spill;
        nov_inv_slot *dst = i < NOV_PORT_INV_MAX ? &s->inv[i] : &spill;
        int pr = 0;

        if (!rd_u16(f, &u)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        dst->id = (nov_i16)u;
        if (!rd_u16(f, &u)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        dst->count = (nov_i16)u;
        if (!rd_i32(f, &pr)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        dst->unit_price = pr;
    }
    if (!rd_u16(f, &u)) {
        fclose(f);
        return NOV_ERR_FORMAT;
    }
    nesc = (int)u;
    nov_escort_init(&s->escorts);
    for (i = 0; i < nesc; i++) {
        nov_escort_slot spill;
        nov_escort_slot *dst =
            i < NOV_ESCORT_MAX ? &s->escorts.slots[i] : &spill;
        int cost = 0;

        if (!rd_u16(f, &u) || !rd_i32(f, &cost)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        dst->used = 1;
        dst->ship_id = (nov_i16)u;
        dst->hire_cost = cost;
        if (fread(dst->name, 1, 32, f) != 32) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        dst->name[31] = '\0';
        if (i < NOV_ESCORT_MAX) {
            s->escorts.count++;
        }
    }
    if (ver >= 2) {
        if (!rd_i32(f, &s->legal) || !rd_i32(f, &s->combat_rating) ||
            !rd_i32(f, &s->dominated_any)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        if (!rd_u16(f, &u)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->dominated_spob = (nov_i16)u;
        if (!rd_u16(f, &u)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        nmisn = (int)u;
        s->mission_count =
            nmisn > NOV_MISN_ACTIVE_MAX ? NOV_MISN_ACTIVE_MAX : nmisn;
        for (i = 0; i < nmisn; i++) {
            nov_save_misn spill;
            nov_save_misn *dst =
                i < NOV_MISN_ACTIVE_MAX ? &s->missions[i] : &spill;

            if (!rd_misn(f, dst)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
        }
    }
    /* v3 tail: pilot identity; older saves get defaults. */
    s->gender = 1;
    s->strict = 0;
    if (ver >= 3) {
        unsigned g = 1;
        unsigned st = 0;
        if (fread(s->pilot_name, 1, sizeof(s->pilot_name), f) !=
                sizeof(s->pilot_name) ||
            fread(s->ship_name, 1, sizeof(s->ship_name), f) !=
                sizeof(s->ship_name) ||
            !rd_u16(f, &g) || !rd_u16(f, &st)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->pilot_name[sizeof(s->pilot_name) - 1] = '\0';
        s->ship_name[sizeof(s->ship_name) - 1] = '\0';
        s->gender = (nov_i16)g;
        s->strict = (nov_i16)st;
    }
    if (ver >= 4) {
        unsigned n = 0;
        if (!rd_u16(f, &n)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->legal_count = (int)n;
        if (s->legal_count > 128) {
            s->legal_count = 128;
        }
        for (i = 0; i < s->legal_count; i++) {
            unsigned sid = 0;
            unsigned rec = 0;
            if (!rd_u16(f, &sid) || !rd_u16(f, &rec)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->legal_syst[i] = (nov_i16)sid;
            s->legal_rec[i] = (nov_i16)rec;
        }
    }
    if (ver >= 5) {
        if (fread(s->visited, 1, sizeof(s->visited), f) !=
                sizeof(s->visited) ||
            fread(s->dominated, 1, sizeof(s->dominated), f) !=
                sizeof(s->dominated)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
    }
    if (ver >= 6) {
        for (i = 0; i < NOV_ESCORT_MAX; i++) {
            int b;

            if (!s->escorts.slots[i].used) {
                continue;
            }
            b = fgetc(f);
            if (b == EOF) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->escorts.slots[i].sell_off = (b & 1) ? 1 : 0;
            s->escorts.slots[i].upgrade = (b & 2) ? 1 : 0;
        }
    }
    if (ver >= 7) {
        unsigned n = 0;

        if (!rd_u16(f, &n) || n > 16u) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->oops_count = (int)n;
        for (i = 0; i < s->oops_count; i++) {
            unsigned slot = 0;
            unsigned spb = 0;
            unsigned days = 0;

            if (!rd_u16(f, &slot) || !rd_u16(f, &spb) || !rd_u16(f, &days)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->oops_slot[i] = (nov_i16)slot;
            s->oops_spob[i] = (nov_i16)spb;
            s->oops_days[i] = (nov_i16)days;
        }
    }
    if (ver >= 8) {
        unsigned n = 0;

        if (!rd_u16(f, &n) || n > 32u) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->junk_count = (int)n;
        for (i = 0; i < s->junk_count; i++) {
            unsigned slot = 0;
            unsigned tons = 0;

            if (!rd_u16(f, &slot) || !rd_u16(f, &tons)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->junk_slot[i] = (nov_i16)slot;
            s->junk_tons[i] = (nov_i16)tons;
        }
    }
    if (ver >= 9) {
        unsigned n = 0;

        if (!rd_u16(f, &n) || n > 64u) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->def_count = (int)n;
        for (i = 0; i < s->def_count; i++) {
            unsigned slot = 0;
            unsigned ships = 0;

            if (!rd_u16(f, &slot) || !rd_u16(f, &ships)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->def_slot[i] = (nov_i16)slot;
            s->def_ships[i] = (nov_i16)ships;
        }
    }
    if (ver >= 10) {
        unsigned n = 0;

        if (!rd_u16(f, &n) || n > 64u) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->reinf_count = (int)n;
        for (i = 0; i < s->reinf_count; i++) {
            unsigned slot = 0;
            unsigned left = 0;

            if (!rd_u16(f, &slot) || !rd_u16(f, &left)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->reinf_slot[i] = (nov_i16)slot;
            s->reinf_left[i] = (nov_i16)left;
        }
    }
    if (ver >= 11) {
        for (i = 0; i < s->mission_count && i < NOV_MISN_ACTIVE_MAX; i++) {
            nov_save_misn *m = &s->missions[i];

            if (fread(m->ship_name, 1, 64, f) != 64 ||
                fread(m->ship_subtitle, 1, 64, f) != 64 ||
                !rd_i32(f, &m->specials_destroyed) ||
                !rd_i32(f, &m->specials_disabled) ||
                !rd_i32(f, &m->date_post_inc)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            m->ship_name[63] = '\0';
            m->ship_subtitle[63] = '\0';
        }
    }
    if (ver >= 12) {
        for (i = 0; i < s->mission_count && i < NOV_MISN_ACTIVE_MAX; i++) {
            nov_save_misn *m = &s->missions[i];

            if (!rd_i32(f, &m->ship_done_fired) ||
                !rd_i32(f, &m->specials_seen)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
        }
    }
    if (ver >= 13) {
        if (!rd_i32(f, &s->dead)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
    }
    if (ver >= 14) {
        if (fread(s->pers_retired, 1, sizeof(s->pers_retired), f) !=
            sizeof(s->pers_retired)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
    }
    if (ver >= 15) {
        if (!rd_i32(f, &s->rating_points)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
    }
    if (ver >= 16) {
        unsigned dn = 0;

        if (!rd_u16(f, &dn)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->dead_count = (int)dn > 64 ? 64 : (int)dn;
        for (i = 0; i < s->dead_count; i++) {
            unsigned a = 0;
            unsigned b = 0;

            if (!rd_u16(f, &a) || !rd_u16(f, &b)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->dead_slot[i] = (nov_i16)a;
            s->dead_state[i] = (nov_i16)b;
        }
    }
    if (ver >= 17) {
        unsigned n = 0;

        if (fread(s->explored, 1, sizeof(s->explored), f) !=
            sizeof(s->explored)) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        if (!rd_u16(f, &n) || n > 64u) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->rank_count = (int)n;
        for (i = 0; i < s->rank_count; i++) {
            unsigned slot = 0;

            if (!rd_u16(f, &slot)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->rank_slot[i] = (nov_i16)slot;
        }
        if (!rd_u16(f, &n) || n > 64u) {
            fclose(f);
            return NOV_ERR_FORMAT;
        }
        s->cron_count = (int)n;
        for (i = 0; i < s->cron_count; i++) {
            unsigned slot = 0;
            unsigned phase = 0;
            unsigned days = 0;

            if (!rd_u16(f, &slot) || !rd_u16(f, &phase) ||
                !rd_u16(f, &days)) {
                fclose(f);
                return NOV_ERR_FORMAT;
            }
            s->cron_slot[i] = (nov_i16)slot;
            s->cron_phase[i] = (nov_i16)phase;
            s->cron_days[i] = (nov_i16)days;
        }
    }
    fclose(f);
    return NOV_OK;
}
