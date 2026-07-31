/*
 * Corpus test: parse EVERY shipping resource of every type we support and
 * assert Bible-documented invariants on the result.
 *
 * Sampling a few records proves an offset is plausible; this proves it
 * across the whole dataset. The bugs this session that survived unit tests
 * — mïsn AvailLoc read two bytes early, government ids rebased on one side
 * of a comparison only — were both invisible to spot checks and obvious
 * against the full corpus.
 */
#include "nov_asteroid.h"
#include "nov_char.h"
#include "nov_govt.h"
#include "nov_misn.h"
#include "nov_outf.h"
#include "nov_rank.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_store.h"
#include "nov_syst.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

static nov_store st;

/* Iterate every resource of `tyname`, calling `fn(id, name, data, len)`. */
typedef void (*corpus_fn)(nov_i16, const char *, const nov_u8 *, size_t);

static int for_each(const char *tyname, corpus_fn fn)
{
    nov_type t;
    size_t i;
    int n = 0;

    if (nov_type_parse(tyname, &t) != NOV_OK) {
        return 0;
    }
    for (i = 0; i < st.ref_count; i++) {
        const nov_res_ref *r = &st.refs[i];
        const nov_u8 *d;
        nov_u32 len = 0;

        if (!nov_type_eq(&r->type, &t)) {
            continue;
        }
        d = nov_store_data(&st, r, &len);
        if (d == NULL) {
            continue;
        }
        fn(r->id, r->name, d, (size_t)len);
        n++;
    }
    return n;
}

/* Per-type tallies, checked after each sweep. */
static int bad_parse, bad_range, count;

static void chk_syst(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_syst s;

    if (nov_syst_parse(&s, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    /* Bible: Asteroids 0..16, Interference 0..100, Murk 0..100 (or <0). */
    if (s.asteroids < 0 || s.asteroids > 16) bad_range++;
    if (s.interference < 0 || s.interference > 100) bad_range++;
    if (s.murk > 100) bad_range++;
    if (s.bkgnd_color > 0x00ffffffu) bad_range++;
    /* Govt is -1 or a real 128-based id. */
    if (s.government != -1 && (s.government < 128 || s.government > 383)) bad_range++;
}

static void chk_spob(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_spob s;

    if (nov_spob_parse(&s, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    if (s.government != -1 && (s.government < 128 || s.government > 383)) bad_range++;
    if (s.tech_level < -1 || s.tech_level > 10000) bad_range++;
    /* Strength 0/-1 = invincible, else a positive hit-point total. */
    if (s.strength < -1) bad_range++;
    if (s.explod_type < -1) bad_range++;
    /* HyperLinks are -1 or real spöb ids. */
    {
        int k;
        for (k = 0; k < 8; k++) {
            if (s.hyper_links[k] != -1 && s.hyper_links[k] < 128) bad_range++;
        }
    }
    /*
     * Fields the PE loader normalises. Each of these was silently absent
     * or wrong until the corpus sweep put every shipping record through
     * the parser, so they are asserted over the whole set, not a sample.
     */
    if (s.defense_dude != -1 &&
        (s.defense_dude < 128 || s.defense_dude > 767)) bad_range++;
    if (s.weapon != -1 && (s.weapon < 128 || s.weapon > 383)) bad_range++;
    if (s.dead_type < 0 || s.dead_type > 255) bad_range++;
    if (s.anim_delay < 0) bad_range++;
    if (s.tech_level < 0) bad_range++;
    /*
     * A fleet size of 0 or less means "no defence" — five CE stellars
     * author DefCount as -1 — and the PE's launch test is `< 1`, so it
     * never normalises the value. Only a real fleet has to be coherent.
     */
    if (nov_spob_def_fleet(&s) > 0 &&
        (nov_spob_def_wave(&s) < 1 ||
         nov_spob_def_wave(&s) > nov_spob_def_fleet(&s))) bad_range++;
}

static void chk_misn(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_misn m;

    if (nov_misn_parse(&m, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    /* Bible: AvailLoc names seven places; AvailRandom is a percentage. */
    if (m.avail_loc < 0 || m.avail_loc > 6) bad_range++;
    if (m.avail_random < 0 || m.avail_random > 100) bad_range++;
    if (m.comp_govt != -1 && (m.comp_govt < 128 || m.comp_govt > 383)) bad_range++;
    if (m.can_abort < 0 || m.can_abort > 1) bad_range++;
}

static void chk_ship(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_ship_class c;

    if (nov_ship_parse(&c, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    if (c.shields < 0 || c.armor < 0) bad_range++;
    if (c.speed < 0 || c.accel < 0 || c.turn < 0) bad_range++;
    if (c.max_gun < 0 || c.max_tur < 0) bad_range++;
}

static void chk_govt(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_govt g;

    if (nov_govt_parse(&g, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    if (g.color > 0x00ffffffu || g.ship_color > 0x00ffffffu) bad_range++;
    /* A government's own class list must be -1 or a small class number. */
    {
        int k;
        for (k = 0; k < 4; k++) {
            if (g.class_id[k] < -1 || g.class_id[k] > 4096) bad_range++;
        }
    }
}

static void chk_rank(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_rank r;

    if (nov_rank_parse(&r, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    /* PriceMod is forced to >= 1 by the loader; 100 means unchanged. */
    if (r.price_mod < 1) bad_range++;
    if (r.govt != -1 && (r.govt < 128 || r.govt > 383)) bad_range++;
    if (r.salary < -1000000 || r.salary > 1000000) bad_range++;
}

static void chk_outf(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_outf o;

    if (nov_outf_parse(&o, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    if (o.tech_level < -1) bad_range++;
    if (o.mod_type < -1 || o.mod_type > 200) bad_range++;
}

static void chk_roid(nov_i16 id, const char *nm, const nov_u8 *d, size_t n)
{
    nov_roid r;

    if (nov_roid_parse(&r, id, nm, d, n) != NOV_OK) {
        bad_parse++;
        return;
    }
    count++;
    if (r.strength <= 0) bad_range++;
    if (r.spin_rate < 0) bad_range++;
    /*
     * YieldType is 0-6 (commodity) or 1000-1127 (jünk), or -1 when the
     * type yields nothing at all — CE's four Dust types are the latter.
     * The parser normalises everything else to -1/0 as a pair.
     */
    if (!((r.yield_type >= 0 && r.yield_type <= 6) ||
          (r.yield_type >= 1000 && r.yield_type <= 1127) ||
          r.yield_type == -1)) bad_range++;
    if (r.yield_type == -1 && r.yield_qty != 0) bad_range++;
    if (r.frag_type[0] > 15 || r.frag_type[1] > 15) bad_range++;
    if (r.frag_type[0] < -1 || r.frag_type[1] < -1) bad_range++;
    if (r.frag_count < 0 || r.part_count < 0) bad_range++;
    if (r.part_color > 0x00ffffffu) bad_range++;
    if (r.explode_type < -1) bad_range++;
}

static void sweep(const char *ty, corpus_fn fn, int expect_min,
                  const char *label)
{
    char msg[160];
    int n;

    bad_parse = bad_range = count = 0;
    n = for_each(ty, fn);
    snprintf(msg, sizeof(msg), "%s: %d records found", label, n);
    expect(n >= expect_min, msg);
    snprintf(msg, sizeof(msg), "%s: every record parses (%d failures)",
             label, bad_parse);
    expect(bad_parse == 0, msg);
    snprintf(msg, sizeof(msg), "%s: every field in range (%d violations)",
             label, bad_range);
    expect(bad_range == 0, msg);
}

int main(void)
{
    if (access("EV Nova/Nova Files", R_OK) != 0) {
        printf("skip: no EV Nova data\n");
        return 0;
    }
    memset(&st, 0, sizeof(st));
    if (nov_store_load_game_dir(&st, "EV Nova") != NOV_OK) {
        printf("FAIL: cannot load game data\n");
        return 1;
    }

    sweep("syst", chk_syst, 500, "sÿst");
    sweep("spob", chk_spob, 380, "spöb");
    sweep("misn", chk_misn, 780, "mïsn");
    sweep("ship", chk_ship, 280, "shïp");
    sweep("govt", chk_govt, 60, "gövt");
    sweep("rank", chk_rank, 30, "ränk");
    sweep("outf", chk_outf, 230, "oütf");
    sweep("roid", chk_roid, 4, "röid");

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
