/*
 * Jamming — gövt InhJam1-4, wëap JamVuln1-4, oütf ModTypes 33-36, and
 * the Bible's Seeker outcomes for a jammed guided weapon.
 */
#include "nov_jam.h"
#include "nov_store.h"
#include "nov_traffic.h"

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

static int roll_always(void) { return 0; }  /* every roll lands under */
static int roll_never(void) { return 99; }

/*
 * Real gövt records use -1 in unused class/ally/enemy slots; a zeroed
 * table would make every government allied with every other.
 */
static void fixture_govt(nov_govt_table *gt, nov_i16 a, nov_i16 b, int allied)
{
    int i;
    int k;

    memset(gt, 0, sizeof(*gt));
    for (i = 0; i < NOV_GOVT_MAX; i++) {
        for (k = 0; k < 4; k++) {
            gt->g[i].class_id[k] = -1;
            gt->g[i].ally[k] = -1;
            gt->g[i].enemy[k] = -1;
        }
    }
    gt->g[a].loaded = 1;
    gt->g[a].class_id[0] = a;
    gt->g[b].loaded = 1;
    gt->g[b].class_id[0] = b;
    if (allied) {
        gt->g[a].ally[0] = b;
    } else {
        gt->g[a].enemy[0] = b;
    }
}

static void guided(nov_weap *w, int v0, int v1, int v2, int v3)
{
    memset(w, 0, sizeof(*w));
    w->guidance = 1;
    w->jam_vuln[0] = (nov_i16)v0;
    w->jam_vuln[1] = (nov_i16)v1;
    w->jam_vuln[2] = (nov_i16)v2;
    w->jam_vuln[3] = (nov_i16)v3;
}

int main(void)
{
    /* The effective chance is min(JamVuln, jamming). */
    {
        nov_weap w;
        int jam[4];

        guided(&w, 100, 0, 0, 0);
        jam[0] = 30; jam[1] = 90; jam[2] = 90; jam[3] = 90;
        expect(nov_jam_chance(&w, jam, 0) == 30,
               "weak jamming caps a fully vulnerable weapon");
        expect(nov_jam_chance(&w, jam, 1) == 0,
               "and strong jamming of a type it ignores does nothing");

        jam[0] = 100;
        guided(&w, 40, 0, 0, 0);
        expect(nov_jam_chance(&w, jam, 0) == 40,
               "a partly vulnerable weapon caps the chance instead");
    }

    /* Unguided weapons ignore jamming entirely (Bible). */
    {
        nov_weap w;
        int jam[4];
        int i;

        guided(&w, 100, 100, 100, 100);
        w.guidance = 0; /* a beam */
        for (i = 0; i < 4; i++) {
            jam[i] = 100;
        }
        expect(nov_jam_chance(&w, jam, 0) == 0,
               "JamVuln is ignored for an unguided weapon");
        expect(nov_jam_check(&w, jam, roll_always) == NOV_JAM_NONE,
               "so it is never jammed");
    }

    /* The three Seeker outcomes. */
    {
        nov_weap w;
        int jam[4];
        int i;

        for (i = 0; i < 4; i++) {
            jam[i] = 100;
        }
        guided(&w, 100, 0, 0, 0);
        expect(nov_jam_check(&w, jam, roll_always) == NOV_JAM_LOSE_LOCK,
               "with no Seeker flags a jammed shot just loses its lock");
        /*
         * A roll only fails when the chance is under 100 — at 100% there
         * is nothing to roll for, which is why the jam values matter.
         */
        jam[0] = 50;
        expect(nov_jam_check(&w, jam, roll_never) == NOV_JAM_NONE,
               "a failed roll leaves it tracking");
        expect(nov_jam_check(&w, jam, roll_always) == NOV_JAM_LOSE_LOCK,
               "and a successful one still stops it");
        jam[0] = 100;

        w.seeker = NOV_SEEK_TURN_AWAY_JAM;
        expect(nov_jam_check(&w, jam, roll_always) == NOV_JAM_TURN_AWAY,
               "Seeker 0x0010 turns it away");

        w.seeker = NOV_SEEK_ATTACK_PARENT;
        expect(nov_jam_check(&w, jam, roll_always) == NOV_JAM_ATTACK_PARENT,
               "Seeker 0x8000 sends it after whoever fired it");

        w.seeker = NOV_SEEK_TURN_AWAY_JAM | NOV_SEEK_ATTACK_PARENT;
        expect(nov_jam_check(&w, jam, roll_always) == NOV_JAM_ATTACK_PARENT,
               "with both set, attacking the parent wins");
    }

    /* Freighters get half their government's jamming (gövt Flags 0x0080). */
    {
        nov_govt g;
        int out[4];

        memset(&g, 0, sizeof(g));
        g.inh_jam[0] = 20;
        g.inh_jam[1] = 11;

        nov_jam_from_govt(&g, 3, out);
        expect(out[0] == 20 && out[1] == 11,
               "a warship gets the full InhJam");

        nov_jam_from_govt(&g, 1, out);
        expect(out[0] == 20, "and so does a freighter without the flag");

        g.flags = NOV_GOVT_FREIGHTER_JAM;
        nov_jam_from_govt(&g, 3, out);
        expect(out[0] == 20, "the flag leaves warships alone");
        nov_jam_from_govt(&g, 1, out);
        expect(out[0] == 10 && out[1] == 5,
               "but halves it for AiType 1 freighters");
        nov_jam_from_govt(&g, 2, out);
        expect(out[0] == 10, "and for AiType 2");

        nov_jam_from_govt(NULL, 3, out);
        expect(out[0] == 0, "no government means no jamming");
    }


    /* ModType 44 — the reinforcement inhibitor's gate. */
    {
        static nov_govt_table gt;

        fixture_govt(&gt, 150, 160, 1);
        gt.g[150].class_id[1] = 77;

        expect(nov_reinforce_allowed(&gt, 150, NOV_REINF_NO_INHIBITOR),
               "without the outfit everyone may call for help");
        expect(!nov_reinforce_allowed(&gt, 150, -1),
               "a value of -1 inhibits every government");
        expect(!nov_reinforce_allowed(&gt, 160, -1),
               "including ones with no matching class");
        expect(!nov_reinforce_allowed(&gt, 150, 77),
               "a class value silences the governments that carry it");
        expect(nov_reinforce_allowed(&gt, 160, 77),
               "and leaves the others free to call");
    }


    /* The reinforcement call itself (PE CanCallReinforcements 00413610). */
    {
        static nov_govt_table gt;
        nov_reinforce_req rq;
        int blocked;

        fixture_govt(&gt, 150, 160, 1); /* 150 and 160 are allies */

        memset(&rq, 0, sizeof(rq));
        rq.npc_gov = 150;
        rq.fleet_id = 200;
        rq.fleet_gov = 150;
        rq.odds = 2.0f;
        rq.odds_threshold = 1.0f;
        rq.inhibit_class = NOV_REINF_NO_INHIBITOR;

        expect(nov_reinforce_can_call(&gt, &rq, &blocked),
               "a losing ship calls its own government's fleet");

        rq.fleet_gov = 160;
        expect(nov_reinforce_can_call(&gt, &rq, &blocked),
               "an allied fleet answers too");

        rq.fleet_gov = 999;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "an unrelated fleet does not");
        rq.fleet_gov = 150;

        rq.odds = 0.5f;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "a ship that is winning does not call for help");
        rq.odds = 2.0f;

        rq.cooldown_left = 5.0f;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "nor while the system is still on cooldown");
        rq.cooldown_left = 0.0f;

        rq.already_blocked = 1;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "nor once a call here has already been inhibited");
        rq.already_blocked = 0;

        rq.fleet_id = -1;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "a system with no fleet has nobody to call");
        rq.fleet_id = 200;

        rq.npc_gov = -1;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "and an independent ship has no one to call on");
        rq.npc_gov = 150;

        /* ModType 44 silences it, and the PE records that. */
        rq.inhibit_class = -1;
        blocked = 0;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked),
               "the inhibitor stops the call");
        expect(blocked, "and reports that it was the inhibitor");

        rq.inhibit_class = 150;
        blocked = 0;
        expect(!nov_reinforce_can_call(&gt, &rq, &blocked) && blocked,
               "a class value matching the caller silences it too");

        rq.inhibit_class = 42;
        expect(nov_reinforce_can_call(&gt, &rq, &blocked),
               "an unrelated class value lets the call through");
    }

    /* Real CE data: the four types map onto the four missiles. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type tw;
        nov_type tg;
        size_t i;
        int ir = -1, radar = -1, grav = -1, ew = -1;
        int polaris_jam = 0;
        int guided_count = 0;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK &&
            nov_type_parse("weap", &tw) == NOV_OK &&
            nov_type_parse("govt", &tg) == NOV_OK) {
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d = nov_store_data(&st, r, &len);

                if (d == NULL) {
                    continue;
                }
                if (nov_type_eq(&r->type, &tw)) {
                    nov_weap w;

                    if (nov_weap_parse(&w, r->id, r->name, d, (size_t)len) !=
                        NOV_OK) {
                        continue;
                    }
                    if (nov_weap_is_guided(&w)) {
                        guided_count++;
                    }
                    if (strcmp(r->name, "IR Missile") == 0) {
                        ir = w.jam_vuln[0];
                    } else if (strcmp(r->name, "Radar Missile") == 0) {
                        radar = w.jam_vuln[1];
                    } else if (strcmp(r->name, "Grav. Missile") == 0) {
                        grav = w.jam_vuln[2];
                    } else if (strcmp(r->name, "EW. Missile") == 0) {
                        ew = w.jam_vuln[3];
                    }
                } else if (nov_type_eq(&r->type, &tg)) {
                    nov_govt g;

                    if (nov_govt_parse(&g, r->id, r->name, d, (size_t)len) ==
                            NOV_OK &&
                        strcmp(r->name, "Polaris") == 0) {
                        polaris_jam = g.inh_jam[0];
                    }
                }
            }
            printf("CE: %d guided weapons\n", guided_count);
            expect(ir == 100, "the IR Missile is fully vulnerable to type 1");
            expect(radar == 100, "the Radar Missile to type 2");
            expect(grav == 100, "the Grav. Missile to type 3");
            expect(ew == 100, "the EW. Missile to type 4");
            expect(polaris_jam == 20, "the Polaris jam infrared at 20%");
            /*
            * Guidance 1 only — the count was 36 while is_guided wrongly
            * included the turret and rocket forms.
            */
            expect(guided_count >= 8,
                   "CE ships a real set of homing weapons");
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
