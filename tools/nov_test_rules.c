/*
 * Game rules above the resource modules (src/nov_rules.c). These lived in
 * the app layer where no harness could reach them, so none of them had ever
 * been tested — including land_status_ok, which is the engine's only
 * landing-clearance gate and a feature the README lists as done.
 */
#include "nov_rules.h"

#include <stdio.h>
#include <string.h>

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

/* A stellar demanding `min_status`, with no government. */
static void make_spob(nov_spob *sp, nov_i16 id, int min_status)
{
    memset(sp, 0, sizeof(*sp));
    sp->id = id;
    sp->min_status = (nov_i16)min_status;
    sp->government = -1;
}

int main(void)
{
    fails = 0;

    /* Bible MinStatus: the legal record must reach the stellar's demand. */
    {
        nov_spob sp;
        nov_misn_log log;
        nov_rank_table rt;
        nov_govt_table gt;

        nov_misn_log_init(&log);
        nov_rank_table_init(&rt);
        nov_govt_table_init(&gt);

        make_spob(&sp, 128, 100);
        expect(land_status_ok(&sp, &log, &rt, &gt, 100, 0) == 1,
               "a record exactly at MinStatus lands");
        expect(land_status_ok(&sp, &log, &rt, &gt, 500, 0) == 1,
               "a better record lands");
        expect(land_status_ok(&sp, &log, &rt, &gt, 99, 0) == 0,
               "one point short is refused");
        expect(land_status_ok(&sp, &log, &rt, &gt, -400, 0) == 0,
               "a criminal is refused");
        expect(land_status_ok(&sp, &log, &rt, &gt, -400, 1) == 1,
               "but a criminal who has dominated the world lands anyway");

        /*
         * MinStatus 0 is not "no requirement" — it demands a record that
         * is not negative, so it is exactly the gate that keeps criminals
         * off ordinary worlds.
         */
        make_spob(&sp, 128, 0);
        expect(land_status_ok(&sp, &log, &rt, &gt, 0, 0) == 1,
               "MinStatus 0 admits a clean record");
        expect(land_status_ok(&sp, &log, &rt, &gt, -1, 0) == 0,
               "and turns away the barely criminal");
    }

    /* The two sentinels: 32767 never, -32767 always. */
    {
        nov_spob sp;
        nov_misn_log log;
        nov_rank_table rt;
        nov_govt_table gt;

        nov_misn_log_init(&log);
        nov_rank_table_init(&rt);
        nov_govt_table_init(&gt);

        make_spob(&sp, 128, -32767);
        expect(land_status_ok(&sp, &log, &rt, &gt, -30000, 0) == 1,
               "MinStatus -32767 always admits");

        make_spob(&sp, 128, 32767);
        expect(land_status_ok(&sp, &log, &rt, &gt, 30000, 0) == 0,
               "MinStatus 32767 refuses even a saint");
    }

    /*
     * A mission overrides the requirement, but only for the stellar it
     * sends you to. This is what lets a story mission route the player
     * somewhere their record would never open.
     */
    {
        nov_spob sp;
        nov_misn_log log;
        nov_rank_table rt;
        nov_govt_table gt;

        nov_rank_table_init(&rt);
        nov_govt_table_init(&gt);
        make_spob(&sp, 200, 32767); /* sealed to everyone */

        nov_misn_log_init(&log);
        log.active[0].used = 1;
        log.active[0].travel_spob = 200;
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 1,
               "a mission travel stellar overrides MinStatus");

        nov_misn_log_init(&log);
        log.active[0].used = 1;
        log.active[0].return_spob = 200;
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 1,
               "so does a mission return stellar");

        nov_misn_log_init(&log);
        log.active[0].used = 1;
        log.active[0].travel_spob = 201; /* a different world */
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 0,
               "a mission elsewhere opens no doors here");

        /* An unused slot naming this stellar must not count. */
        nov_misn_log_init(&log);
        log.active[0].used = 0;
        log.active[0].travel_spob = 200;
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 0,
               "a finished mission does not keep the door open");
    }

    /*
     * Rank flag 0x0200 (IGNORE_MINSTATUS): a title with the government
     * that owns the stellar gets you in regardless.
     */
    {
        nov_spob sp;
        nov_misn_log log;
        nov_rank_table rt;
        nov_govt_table gt;

        nov_misn_log_init(&log);
        nov_govt_table_init(&gt);
        nov_rank_table_init(&rt);

        make_spob(&sp, 128, 32767);
        sp.government = 128;

        rt.loaded[0] = 1;
        rt.active[0] = 1;
        rt.rank[0].id = 128;
        rt.rank[0].govt = 128;
        rt.rank[0].flags = NOV_RANK_F_IGNORE_MINSTATUS;
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 1,
               "a rank that ignores MinStatus opens a sealed world");

        /* The same rank, not actually held, must not help. */
        rt.active[0] = 0;
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 0,
               "a rank you have not earned does not");

        /* Held, but for a different government. */
        rt.active[0] = 1;
        rt.rank[0].govt = 129;
        expect(land_status_ok(&sp, &log, &rt, &gt, -5000, 0) == 0,
               "nor one from another government");
    }

    /* An escape pod is what turns a death into a rescue. */
    {
        nov_pilot pil;
        nov_ship_class cls;

        memset(&cls, 0, sizeof(cls));
        nov_pilot_init(&pil, &cls, 1000);
        expect(player_escape_pod(&pil, NULL) == 0,
               "no escape pod without the outfit");
    }

    /* Sanity on the small helpers now that they are reachable at all. */
    {
        expect(jam_roll() >= 0 && jam_roll() <= 100,
               "jam_roll stays in range");
        expect(flet_rnd(1) == 0, "flet_rnd(1) is always 0");
        expect(flet_rnd(0) == 0, "flet_rnd(0) does not divide by zero");
        expect(snd_duration(NULL, 200) == 0.0f,
               "snd_duration with no store is 0");
        expect(hector_ship_id(NULL, 128) != 0,
               "hector_ship_id falls back without a store");
    }

    if (fails == 0) {
        printf("nov_test_rules: ALL PASS\n");
        return 0;
    }
    printf("nov_test_rules: %d FAILED\n", fails);
    return 1;
}
