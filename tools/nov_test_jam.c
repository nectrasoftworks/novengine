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

int main(void)
{
    /*
     * The PE's jam test (FUN_00431530): a shot carries one fixed draw
     * per type, rnd(JamVuln+1), and is jammed when 100 - draw <
     * strength. Additive against a threshold of 100 — not min().
     */
    {
        int d;
        int n = 0;

        expect(!nov_jam_hit(0, 100), "a zero draw never loses");
        expect(!nov_jam_hit(50, 50),
               "vuln 50 against strength 50 can never jam");
        expect(nov_jam_hit(51, 50), "but a draw of 51 loses to 50");
        expect(nov_jam_hit(100, 1), "a full draw loses to any jamming");
        expect(!nov_jam_hit(1, 99), "draw 1 survives strength 99");
        expect(nov_jam_hit(1, 100), "and loses only to 100");

        /* Vuln 30 / strength 90: draws 11..30 lose — 20 of 31, ~64%. */
        for (d = 0; d <= 30; d++) {
            n += nov_jam_hit(d, 90) ? 1 : 0;
        }
        expect(n == 20, "vuln 30 against strength 90 loses 20 draws of 31");
    }

    /* The Seeker outcomes: 0x0010 pairs with the jam, 0x8000 does not. */
    {
        int draws[4] = {100, 0, 0, 0};
        int jam[4] = {100, 100, 100, 100};

        expect(nov_jam_check(draws, 0, jam) == NOV_JAM_LOSE_LOCK,
               "with no Seeker flags a jammed shot just loses its lock");
        expect(nov_jam_check(draws, NOV_SEEK_TURN_AWAY_JAM, jam) ==
                   NOV_JAM_TURN_AWAY,
               "Seeker 0x0010 turns it away");
        /*
         * 0x8000 is NOT an alternative outcome — the retarget is an
         * independent 1-in-500 roll the caller makes on top, so the
         * check itself still reports the ordinary result.
         */
        expect(nov_jam_check(draws, NOV_SEEK_ATTACK_PARENT, jam) ==
                   NOV_JAM_LOSE_LOCK,
               "Seeker 0x8000 alone still loses the lock");
        jam[0] = 0;
        expect(nov_jam_check(draws, 0, jam) == NOV_JAM_NONE,
               "no strength, no jam");
        expect(nov_jam_check(NULL, 0, jam) == NOV_JAM_NONE, "NULL is safe");
    }

    /*
     * Strength (FUN_00464810): gövt InhJam plus the hull class's default
     * jamming outfits, halved on gövt Flags 0x0080 for EVERY non-player
     * ship — the Bible says freighters, the PE never asks the AiType.
     */
    {
        nov_govt g;
        int out[4];

        memset(&g, 0, sizeof(g));
        g.inh_jam[0] = 20;
        g.inh_jam[1] = 11;

        nov_jam_strength(&g, NULL, NULL, out);
        expect(out[0] == 20 && out[1] == 11,
               "InhJam seeds the strength");

        g.flags = NOV_GOVT_FREIGHTER_JAM;
        nov_jam_strength(&g, NULL, NULL, out);
        expect(out[0] == 10 && out[1] == 5,
               "gövt Flags 0x0080 halves it — warships included");

        g.flags = 0;
        g.inh_jam[2] = 120;
        nov_jam_strength(&g, NULL, NULL, out);
        expect(out[2] == 100, "the total clamps to 100");

        nov_jam_strength(NULL, NULL, NULL, out);
        expect(out[0] == 0, "no government means no jamming");
    }

    /* The class's default jamming outfits add in (synthetic store). */
    {
        /* One 0x1e-byte oütf: ModType 33 val 30 in slot 1, 34/50 in 2. */
        static const nov_u8 blob[0x1e] = {
            0,0, 0,0, 0,0, 0,33, 0,30, 0,1, 0,0, 0,0,0,0,
            0,34, 0,50, 0xff,0xff, 0,0, 0xff,0xff, 0,0};
        static nov_u32 offs[2] = {0, 0};
        static nov_u32 lens[2] = {0, 0x1e};
        static nov_store st;
        static struct nov_store_file sf;
        static nov_res_ref ref;
        nov_ship_class cls;
        nov_govt g;
        int out[4];
        int i;

        sf.data = (nov_u8 *)blob;
        sf.size = sizeof(blob);
        sf.offsets = offs;
        sf.lengths = lens;
        sf.max_index = 1;
        st.files = &sf;
        st.file_count = 1;
        (void)nov_type_parse("outf", &ref.type);
        ref.id = 900;
        ref.source = 0;
        ref.rez_index = 1;
        ref.length = 0x1e;
        st.refs = &ref;
        st.ref_count = 1;

        memset(&cls, 0, sizeof(cls));
        for (i = 0; i < 8; i++) {
            cls.default_outf_id[i] = -1;
        }
        cls.default_outf_id[0] = 900;
        cls.default_outf_count[0] = 3; /* count does not multiply */

        memset(&g, 0, sizeof(g));
        g.inh_jam[0] = 20;
        nov_jam_strength(&g, &cls, &st, out);
        expect(out[0] == 50 && out[1] == 50,
               "each jamming mod slot adds its ModVal once");

        g.flags = NOV_GOVT_FREIGHTER_JAM;
        nov_jam_strength(&g, &cls, &st, out);
        expect(out[0] == 25 && out[1] == 25,
               "and the halving comes after the outfits");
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
        /* Unless the call is FORCED (PE param_2, the hail path). */
        rq.force = 1;
        expect(nov_reinforce_can_call(&gt, &rq, &blocked),
               "a forced call skips the odds tolerance");
        rq.force = 0;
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
