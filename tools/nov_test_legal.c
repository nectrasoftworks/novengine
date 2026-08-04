/*
 * Per-system legal record + crime propagation
 * (PE FUN_00467140 / FUN_00466fc0). Drives shipped nov_legal.
 */
#include "nov_legal.h"
#include "nov_strl.h"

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

/* Two rival governments plus an unrelated one and neutral space. */
static void build_world(nov_govt_table *gt, nov_legal_map *map)
{
    int i;
    nov_govt_table_init(gt);

    /* 128 Fed: class 1, allied to class 2, enemy of class 3. */
    gt->g[128].loaded = 1;
    gt->g[128].id = 128;
    gt->g[128].class_id[0] = 1;
    gt->g[128].class_id[1] = gt->g[128].class_id[2] = gt->g[128].class_id[3] = -1;
    gt->g[128].ally[0] = 2;
    gt->g[128].ally[1] = gt->g[128].ally[2] = gt->g[128].ally[3] = -1;
    gt->g[128].enemy[0] = 3;
    gt->g[128].enemy[1] = gt->g[128].enemy[2] = gt->g[128].enemy[3] = -1;
    gt->g[128].kill_penalty = 100;
    gt->g[128].disab_penalty = 40;
    gt->g[128].board_penalty = 60;
    gt->g[128].smug_penalty = 10;
    gt->g[128].shoot_penalty = 5;
    gt->g[128].initial_rec = 0;

    /* 129 Ally: class 2. */
    gt->g[129].loaded = 1;
    gt->g[129].id = 129;
    gt->g[129].class_id[0] = 2;
    gt->g[129].class_id[1] = gt->g[129].class_id[2] = gt->g[129].class_id[3] = -1;
    gt->g[129].ally[0] = gt->g[129].ally[1] = gt->g[129].ally[2] =
        gt->g[129].ally[3] = -1;
    gt->g[129].enemy[0] = gt->g[129].enemy[1] = gt->g[129].enemy[2] =
        gt->g[129].enemy[3] = -1;
    gt->g[129].kill_penalty = 80;
    gt->g[129].initial_rec = 5;

    /* 130 Rival: class 3 (enemy of Fed). */
    gt->g[130].loaded = 1;
    gt->g[130].id = 130;
    gt->g[130].class_id[0] = 3;
    gt->g[130].class_id[1] = gt->g[130].class_id[2] = gt->g[130].class_id[3] = -1;
    gt->g[130].ally[0] = gt->g[130].ally[1] = gt->g[130].ally[2] =
        gt->g[130].ally[3] = -1;
    gt->g[130].enemy[0] = gt->g[130].enemy[1] = gt->g[130].enemy[2] =
        gt->g[130].enemy[3] = -1;
    gt->g[130].kill_penalty = 70;
    gt->g[130].initial_rec = -3;

    /* 131 Unrelated: class 8, no relations. */
    gt->g[131].loaded = 1;
    gt->g[131].id = 131;
    gt->g[131].class_id[0] = 8;
    gt->g[131].class_id[1] = gt->g[131].class_id[2] = gt->g[131].class_id[3] = -1;
    gt->g[131].ally[0] = gt->g[131].ally[1] = gt->g[131].ally[2] =
        gt->g[131].ally[3] = -1;
    gt->g[131].enemy[0] = gt->g[131].enemy[1] = gt->g[131].enemy[2] =
        gt->g[131].enemy[3] = -1;
    gt->g[131].kill_penalty = 50;

    /*
     * Systems: 200 Fed ── 201 Ally ── 202 Rival, 203 unrelated (linked to
     * 200), 204 independent (linked to 200).
     */
    nov_legal_map_init(map);
    for (i = 200; i <= 204; i++) {
        map->syst[i].inhabited = 1;
        map->count++;
    }
    map->syst[200].govt = 128;
    map->syst[200].links[0] = 201;
    map->syst[200].links[1] = 203;
    map->syst[200].links[2] = 204;
    map->syst[201].govt = 129;
    map->syst[201].links[0] = 200;
    map->syst[201].links[1] = 202;
    map->syst[202].govt = 130;
    map->syst[202].links[0] = 201;
    map->syst[203].govt = 131;
    map->syst[203].links[0] = 200;
    map->syst[204].govt = -1; /* independent space */
    map->syst[204].links[0] = 200;
}

int main(void)
{
    static nov_govt_table gt;
    static nov_legal_map map;
    static nov_legal l;
    fails = 0;

    build_world(&gt, &map);

    /* InitialRec seeds each system from its government (Bible). */
    nov_legal_init(&l, &map, &gt);
    expect(nov_legal_get(&l, 200) == 0, "Fed space starts neutral");
    expect(nov_legal_get(&l, 201) == 5, "allied space starts friendly");
    expect(nov_legal_get(&l, 202) == -3, "rival space starts hostile");

    /* Penalty lookup maps crimes to the Bible fields. */
    expect(nov_legal_penalty(&gt, 128, NOV_CRIME_KILL) == 100, "KillPenalty");
    expect(nov_legal_penalty(&gt, 128, NOV_CRIME_DISABLE) == 40,
           "DisabPenalty");
    expect(nov_legal_penalty(&gt, 128, NOV_CRIME_BOARD) == 60, "BoardPenalty");
    expect(nov_legal_penalty(&gt, 128, NOV_CRIME_SMUGGLE) == 10,
           "SmugPenalty");
    expect(nov_legal_penalty(&gt, 128, NOV_CRIME_SHOOT) == 5, "ShootPenalty");
    expect(nov_legal_penalty(&gt, 200, NOV_CRIME_KILL) == 0,
           "unknown govt has no penalty");

    /* Signed deltas: victim's own space full, ally half, enemy negative. */
    expect(nov_legal_delta(&gt, 128, 128, NOV_CRIME_KILL, 1.0) == 100.0,
           "victim govt reacts at full strength");
    expect(nov_legal_delta(&gt, 129, 128, NOV_CRIME_KILL, 1.0) == 100.0,
           "ally records the victim's full penalty");
    expect(nov_legal_delta(&gt, 130, 128, NOV_CRIME_KILL, 1.0) == -35.0,
           "the victim's enemy approves (half its own penalty)");
    expect(nov_legal_delta(&gt, 131, 128, NOV_CRIME_KILL, 1.0) == -25.0,
           "a non-allied govt also approves (PE has no neutral case)");
    expect(nov_legal_delta(&gt, -1, 128, NOV_CRIME_KILL, 1.0) == 25.0,
           "independent space reacts at a quarter");

    /* Killing a Fed ship in Fed space. */
    nov_legal_init(&l, &map, &gt);
    {
        int changed = nov_legal_apply(&l, &map, &gt, 200, 128, NOV_CRIME_KILL);
        expect(changed > 0, "the crime is recorded somewhere");
        expect(nov_legal_get(&l, 200) == -100,
               "Fed space records the full kill penalty");
        /* Ally at one hop: victim penalty 100 × 0.65 = 65 */
        expect(nov_legal_get(&l, 201) == 5 - 65,
               "allied neighbour objects, decayed one hop");
        /* Rival at two hops improves the record. */
        expect(nov_legal_get(&l, 202) > -3,
               "the victim's enemy likes the player more");
        expect(nov_legal_get(&l, 203) > 0,
               "non-allied neighbour approves of the attack");
        expect(nov_legal_get(&l, 204) < 0,
               "independent neighbour disapproves a little");
        expect(nov_legal_get(&l, 204) > -25,
               "independent reaction is decayed by the hop");
    }

    /* Repeat offences accumulate. */
    {
        nov_i16 before = nov_legal_get(&l, 200);
        (void)nov_legal_apply(&l, &map, &gt, 200, 128, NOV_CRIME_DISABLE);
        expect(nov_legal_get(&l, 200) == before - 40,
               "a second crime stacks on the record");
    }

    /* Attacking the rival improves standing with the Federation. */
    nov_legal_init(&l, &map, &gt);
    (void)nov_legal_apply(&l, &map, &gt, 202, 130, NOV_CRIME_KILL);
    expect(nov_legal_get(&l, 202) == -3 - 70,
           "rival space records its own kill penalty");
    expect(nov_legal_get(&l, 200) > 0,
           "Fed space rewards hitting their enemy");

    /* Clamps hold at the PE bounds. */
    nov_legal_set(&l, 200, 999999);
    expect(nov_legal_get(&l, 200) == NOV_LEGAL_MAX, "record clamps high");
    nov_legal_set(&l, 200, -999999);
    expect(nov_legal_get(&l, 200) == NOV_LEGAL_MIN, "record clamps low");
    {
        int i;
        nov_legal_set(&l, 200, NOV_LEGAL_MIN);
        for (i = 0; i < 50; i++) {
            (void)nov_legal_apply(&l, &map, &gt, 200, 128, NOV_CRIME_KILL);
        }
        expect(nov_legal_get(&l, 200) == NOV_LEGAL_MIN,
               "repeated crimes cannot pass the clamp");
    }

    /* Exempt governments (PE flag 0x0800) record nothing. */
    nov_legal_init(&l, &map, &gt);
    gt.g[128].flags |= 0x0800u;
    expect(nov_legal_apply(&l, &map, &gt, 200, 128, NOV_CRIME_KILL) == 0,
           "exempt govt records no crime");
    expect(nov_legal_get(&l, 200) == 0, "record untouched for exempt govt");
    gt.g[128].flags &= (nov_u16)~0x0800u;

    /* Out-of-range ids are safe. */
    expect(nov_legal_get(&l, -5) == 0, "negative system id is safe");
    expect(nov_legal_apply(&l, &map, &gt, 5000, 128, NOV_CRIME_KILL) == 0,
           "out-of-range system id is safe");
    expect(nov_legal_apply(NULL, &map, &gt, 200, 128, NOV_CRIME_KILL) == 0,
           "NULL state is safe");

    /*
     * The status ladder itself (PE FUN_00468d90). CrimeTol 5 throughout,
     * so the rungs sit at 5, 20, 80, 320, 1280, 5120 either side of zero.
     */
    {
        const int t = 5;

        expect(nov_legal_status_index(0, t, 0, 0, 0) == 1,
               "an untouched record is No Record");
        expect(nov_legal_status_index(-1, t, 0, 0, 0) == 2,
               "one point down is No Convictions, not an offence");
        expect(nov_legal_status_index(-6, t, 0, 0, 0) == 3,
               "past CrimeTol is Minor Offender");
        expect(nov_legal_status_index(-21, t, 0, 0, 0) == 4,
               "past 4x CrimeTol is Offender");
        expect(nov_legal_status_index(-100000, t, 0, 0, 0) == 9,
               "far enough down is Public Enemy and stays there");

        expect(nov_legal_status_index(1, t, 0, 0, 0) == 10,
               "one point up is already Citizen");
        expect(nov_legal_status_index(20, t, 0, 0, 0) == 10,
               "and 4x CrimeTol exactly is still Citizen");
        expect(nov_legal_status_index(21, t, 0, 0, 0) == 11,
               "one past it is Good Citizen");
        expect(nov_legal_status_index(100000, t, 0, 0, 0) == 15,
               "far enough up saturates at Virtuous Citizen");

        /*
         * The ladder is asymmetric on purpose: the criminal side gets a
         * rung at -CrimeTol that the citizen side has no mirror for, so
         * a single offence is named and a single good deed is not.
         */
        expect(nov_legal_status_index(-6, t, 0, 0, 0) !=
                   nov_legal_status_index(6, t, 0, 0, 0) - 8,
               "the two sides do not mirror each other");

        /* Domination outranks the record; xenophobia outranks domination. */
        expect(nov_legal_status_index(-100000, t, 1, 1, 0) == 16,
               "holding some of the system beats any record");
        expect(nov_legal_status_index(-100000, t, 1, 0, 0) == 17,
               "holding all of it reads differently again");
        expect(nov_legal_status_index(500, t, 1, 0, 1) == 0,
               "a xenophobic government overrides both");

        /* CrimeTol 0 collapses every rung onto zero. */
        expect(nov_legal_status_index(-1, 0, 0, 0, 0) == 9,
               "CrimeTol 0 makes one point down Public Enemy");
        expect(nov_legal_status_index(1, 0, 0, 0, 0) == 15,
               "and one point up Virtuous Citizen");
    }

    /* Real CE data: the map loads and Sol belongs to a government. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            static nov_legal_map real;
            static nov_govt_table rgt;
            static nov_legal rl;
            int n = nov_legal_map_load(&real, &store);
            expect(n > 100, "CE data has many systems");
            expect(nov_govt_table_load(&rgt, &store) == NOV_OK,
                   "CE govts load");
            nov_legal_init(&rl, &real, &rgt);
            /* Sol is system 130 in the Nova scenario. */
            expect(real.syst[130].govt >= 0, "Sol has a government");
            {
                int changed =
                    nov_legal_apply(&rl, &real, &rgt, 130,
                                    real.syst[130].govt, NOV_CRIME_KILL);
                expect(changed > 1,
                       "a kill in Sol propagates across the galaxy");
                expect(nov_legal_get(&rl, 130) < 0,
                       "the player is now wanted in Sol");
            }
            /*
             * The status ladder against the shipped wording. This is
             * what fixes the off-by-one: PE index i names STR# 134
             * entry i+1, and reading the strings back is the only way
             * to know that without guessing. Under the other alignment
             * "record just above zero" would come out "Public Enemy".
             */
            {
                static const struct {
                    int idx;
                    const char *want;
                } k_status[] = {
                    { 1, "No Record" },
                    { 2, "No Convictions" },
                    { 3, "Minor Offender" },
                    { 9, "Public Enemy" },
                    { 10, "Citizen" },
                    { 15, "Virtuous Citizen" },
                    { 16, "Military Dictator" },
                    { 17, "Military Governor" }
                };
                size_t k;
                char s[256];

                for (k = 0; k < sizeof(k_status) / sizeof(k_status[0]);
                     k++) {
                    int ok = nov_strl_get_one(&store, 134,
                                              k_status[k].idx + 1, s,
                                              sizeof(s)) == NOV_OK &&
                             strcmp(s, k_status[k].want) == 0;

                    expect(ok, k_status[k].want);
                }
            }
    /*
     * STR# text is MacRoman and the PE copies it whole and unexamined.
     * Both readers here used to replace anything outside [32,127) with a
     * space, damaging 2486 shipped strings — curly apostrophes, quotes,
     * bullets, a degree sign and 37 embedded carriage returns. STR# 7100
     * is the përs comm-quote pool, so "you've been tampering" rendered as
     * "you ve been tampering". The text layer takes UTF-8, so the bytes
     * are translated rather than discarded.
     */
    {
        char line[256];

        if (nov_strl_get_one(&store, 2002, 258, line, sizeof(line)) == NOV_OK) {
            expect(strcmp(line, "\xc2\xb0/sec") == 0,
                   "MacRoman 0xa1 becomes U+00B0 DEGREE SIGN, not a space");
        }
        if (nov_strl_get_one(&store, 129, 48, line, sizeof(line)) == NOV_OK) {
            expect(strcmp(line, "\xe2\x80\x99") == 0,
                   "and 0xd5 becomes U+2019 RIGHT SINGLE QUOTE");
        }
    }

            nov_store_free(&store);
        }
    } else {
        printf("(skip CE data checks: EV Nova/Nova Files absent)\n");
    }

    /*
     * The duplicate-position chain, the whole-point gate and the
     * truncation (PE FUN_00467140).
     */
    {
        static nov_govt_table dg;
        static nov_legal_map dm;
        nov_legal dl;

        nov_govt_table_init(&dg);
        dg.g[128].loaded = 1;
        dg.g[128].id = 128;
        dg.g[128].class_id[0] = dg.g[128].class_id[1] =
            dg.g[128].class_id[2] = dg.g[128].class_id[3] = -1;
        dg.g[128].ally[0] = dg.g[128].ally[1] = dg.g[128].ally[2] =
            dg.g[128].ally[3] = -1;
        dg.g[128].enemy[0] = dg.g[128].enemy[1] = dg.g[128].enemy[2] =
            dg.g[128].enemy[3] = -1;
        dg.g[128].kill_penalty = 90;
        dg.g[128].shoot_penalty = 1;

        nov_legal_map_init(&dm);
        /* 300 and 301 share a galaxy position; 302 hangs off 300. */
        dm.syst[300].govt = 128;
        dm.syst[300].inhabited = 1;
        dm.syst[300].links[0] = 302;
        dm.syst[300].dup_head = 300;
        dm.syst[300].dup_next = 301;
        dm.syst[301].govt = 128;
        dm.syst[301].inhabited = 1;
        dm.syst[301].dup_head = 300;
        dm.syst[302].govt = 128;
        dm.syst[302].inhabited = 1;
        dm.syst[302].links[0] = 300;
        dm.syst[302].links[1] = 303;
        dm.syst[303].govt = 128;
        dm.syst[303].inhabited = 1;
        dm.syst[303].links[0] = 302;
        dm.count = 4;

        nov_legal_init(&dl, &dm, &dg);
        (void)nov_legal_apply(&dl, &dm, &dg, 300, 128, NOV_CRIME_KILL);
        expect(nov_legal_get(&dl, 300) == -90,
               "the crime lands where it happened");
        expect(nov_legal_get(&dl, 301) == -90,
               "and on every system sharing that galaxy position");
        /*
         * One hop out: 90 x 0.65 = 58.5, TRUNCATED — the PE's FIST
         * idiom — so -58, where rounding away from zero said -59.
         */
        expect(nov_legal_get(&dl, 302) == -58,
               "the hop delta truncates toward zero");

        /*
         * A shot (penalty 1) applies at the scene, but its hop delta
         * of 0.65 is under a whole point: nothing moves at 302, and
         * because nothing moved the spread ends there — 303 never
         * hears of it even though 0.65 x 0.65 is still above 0.01.
         */
        nov_legal_init(&dl, &dm, &dg);
        (void)nov_legal_apply(&dl, &dm, &dg, 300, 128, NOV_CRIME_SHOOT);
        expect(nov_legal_get(&dl, 300) == -1, "a shot is one point here");
        expect(nov_legal_get(&dl, 302) == 0,
               "a fraction of a point moves nobody");
        expect(nov_legal_get(&dl, 303) == 0,
               "and a stop that moved nobody ends the spread");
    }

    /* Stock data really does carry duplicate-position groups. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            static nov_legal_map lm;
            int i2;
            int grouped = 0;

            (void)nov_legal_map_load(&lm, &st);
            for (i2 = 0; i2 < NOV_LEGAL_MAX_SYST; i2++) {
                if (lm.syst[i2].dup_head >= 0) {
                    grouped++;
                }
            }
            printf("  %d system(s) in duplicate-position groups\n", grouped);
            expect(grouped >= 2,
                   "map_load chains the galaxy's duplicate positions");
            nov_store_free(&st);
        }
    }

    printf("\nnov_test_legal: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
