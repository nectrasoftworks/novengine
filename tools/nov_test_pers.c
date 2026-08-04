/*
 * përs (special ship) parsing + hail mission-offer rule.
 * PE loader block in FUN_004bd3c0; hail gate 00454910.
 */
#include "nov_bits.h"
#include "nov_govt.h"
#include "nov_pers.h"
#include "nov_rnd.h"
#include "nov_ship.h"
#include "nov_store.h"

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

int main(void)
{
    /*
     * A synthetic record in the Bible's own field order, which is what
     * the 516 CE përs actually use. Govt was being read from +0x2a,
     * which is HailPict — only three of the 516 have anything there
     * that could pass for a government, and all 516 have a legal one at
     * +0x02.
     */
    {
        nov_u8 blob[0x40];
        nov_pers p;
        memset(blob, 0, sizeof(blob));
        blob[0x00] = 0x27; blob[0x01] = 0x10; /* LinkSyst 10000 */
        blob[0x02] = 0x00; blob[0x03] = 0x81; /* Govt 129 */
        blob[0x04] = 0x00; blob[0x05] = 0x03; /* AIType 3 */
        blob[0x06] = 0x00; blob[0x07] = 0x02; /* Aggress 2 */
        blob[0x08] = 0x00; blob[0x09] = 0x19; /* Coward 25 */
        blob[0x0a] = 0x00; blob[0x0b] = 0x90; /* ShipType 144 */
        blob[0x27] = 0x64;                    /* Credits 100 (long) */
        blob[0x28] = 0x00; blob[0x29] = 0x82; /* ShieldMod 130 */
        blob[0x30] = 0x00; blob[0x31] = 0x90; /* LinkMission 144 */
        blob[0x32] = 0x01; blob[0x33] = 0x40; /* Flags 0x0140 */
        expect(nov_pers_parse(&p, 200, "Test", blob, sizeof(blob)) == NOV_OK,
               "përs record parses");
        expect(p.ship_type == 144, "ShipType from disk +0x0a");
        expect(p.govt == 129, "Govt from disk +0x02");
        expect(p.link_syst == 10000, "LinkSyst from disk +0x00");
        expect(p.ai_type == 3, "AIType from disk +0x04");
        expect(p.aggression == 2, "Aggress from disk +0x06");
        expect(p.coward == 25, "Coward from disk +0x08");
        expect(p.credits == 100, "Credits is a long at +0x24");
        expect(p.shield_mod == 130, "ShieldMod from disk +0x28");
        expect(p.link_mission == 144, "LinkMission from disk +0x30");
        expect(p.flags == 0x0140u, "Flags from disk +0x32");
        expect(nov_pers_offers_mission(&p) == 1,
               "a përs with a mission and no 0x0200 offers on hail");
        /* PE: values below 0x80 mean "unset". */
        blob[0x30] = 0; blob[0x31] = 0x10;
        (void)nov_pers_parse(&p, 200, "Test", blob, sizeof(blob));
        expect(p.link_mission == -1, "ids below 0x80 read as unset");
        expect(nov_pers_offers_mission(&p) == 0,
               "no mission link → nothing to offer");
        /* Flag 0x0200 suppresses the offer. */
        blob[0x30] = 0x00; blob[0x31] = 0x90;
        blob[0x32] = 0x02; blob[0x33] = 0x00;
        (void)nov_pers_parse(&p, 200, "Test", blob, sizeof(blob));
        expect(nov_pers_offers_mission(&p) == 0,
               "përs flag 0x0200 suppresses the hail offer");
        /* Short blob is rejected, not half-parsed. */
        expect(nov_pers_parse(&p, 200, "x", blob, 8) == NOV_ERR_FORMAT,
               "short përs blob rejected");
    }

    /* Real CE data. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type t;
        size_t i;
        int n = 0;
        int with_misn = 0;
        int offers = 0;
        int ships_ok = 1;
        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type_parse("pers", &t);
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_pers p;
                if (memcmp(r->type.bytes, t.bytes, 4) != 0) {
                    continue;
                }
                d = nov_store_data(&st, r, &len);
                if (d == NULL ||
                    nov_pers_parse(&p, r->id, r->name, d, len) != NOV_OK) {
                    continue;
                }
                n++;
                if (p.link_mission >= 128) {
                    with_misn++;
                    if (nov_pers_offers_mission(&p)) {
                        offers++;
                    }
                }
                if (p.ship_type != -1 &&
                    (p.ship_type < 128 || p.ship_type > 0x37f)) {
                    ships_ok = 0;
                }
            }
            expect(n > 400, "CE përs resources load");
            expect(with_misn > 100, "many CE përs carry a LinkMission");
            expect(offers > 100 && offers <= with_misn,
                   "most mission përs offer on hail");
            expect(ships_ok, "every parsed ShipType is in PE's 0x80..0x37f");
            nov_store_free(&st);
        }
    }

    /*
     * LinkSyst decides where a person can be met, and its bands name a
     * government by index — band offset plus 128 — exactly as flët's
     * LinkSyst does. Read raw, the whole cast of the game turns up in
     * the wrong half of the galaxy or nowhere at all.
     */
    {
        nov_pers lp;

        memset(&lp, 0, sizeof lp);
        lp.link_syst = -1;
        expect(nov_pers_link_ok(&lp, 130, 128, NULL) == 1,
               "-1 is anywhere");

        lp.link_syst = 130;
        expect(nov_pers_link_ok(&lp, 130, 128, NULL) == 1,
               "a system id is that system");
        expect(nov_pers_link_ok(&lp, 131, 128, NULL) == 0, "and not another");
        /*
         * The PE also matches LinkSyst against the 0-based system INDEX
         * (id - 128), so LinkSyst 130 is met in system 258 too — the
         * two-system reach 29 shipped përs have.
         */
        expect(nov_pers_link_ok(&lp, 258, 128, NULL) == 1,
               "and in the system whose index equals LinkSyst");

        lp.link_syst = 10000; /* the Federation, gövt 128 */
        expect(nov_pers_link_ok(&lp, 130, 128, NULL) == 1,
               "band 10000 is government 128, the Federation");
        expect(nov_pers_link_ok(&lp, 130, 129, NULL) == 0,
               "and not government 129");
        expect(nov_pers_link_ok(&lp, 130, 0, NULL) == 0,
               "and certainly not government zero, which does not exist");

        lp.link_syst = 20000; /* anybody but the Federation */
        expect(nov_pers_link_ok(&lp, 130, 129, NULL) == 1,
               "band 20000 is anybody but that government");
        expect(nov_pers_link_ok(&lp, 130, 128, NULL) == 0, "and not them");
    }

    /*
     * Choosing somebody to meet. FUN_004235c0 does not pick among the
     * candidates — it draws one uniform index over the whole 0x3ff-entry
     * table and places that person only if the draw happened to land on
     * a candidate. So a rare person stays rare however few rivals they
     * have, and most draws come back with nobody.
     */
    {
        static nov_store ps;

        if (nov_store_load_game_dir(&ps, "EV Nova") == NOV_OK) {
            static nov_govt_table pgt;
            nov_bits pb;
            int hits = 0;
            int k2;
            nov_i16 seen = -1;

            (void)nov_govt_table_load(&pgt, &ps);
            nov_bits_clear_all(&pb);

            for (k2 = 0; k2 < 400; k2++) {
                nov_i16 who = nov_pers_pick(&ps, 128, 128, &pgt, &pb, NULL, NULL,
                                            0, nov_rnd);
                if (who >= 128) {
                    hits++;
                    seen = who;
                }
            }
            expect(hits > 0,
                   "four hundred draws in Kania meet somebody at least once");
            expect(hits < 400,
                   "and most of them meet nobody, which is the point");

            if (seen >= 128) {
                nov_pers sp;

                expect(nov_pers_load(&sp, &ps, seen) == NOV_OK &&
                           sp.ship_type >= 128,
                       "whoever turned up has a hull to fly");
            }

            /*
             * Somebody already out there is not placed again. Feeding
             * every id back as present must silence it completely.
             */
            {
                static nov_i16 all[NOV_PERS_TABLE];
                int n2;

                for (n2 = 0; n2 < NOV_PERS_TABLE; n2++) {
                    all[n2] = (nov_i16)(NOV_PERS_FIRST_ID + n2);
                }
                hits = 0;
                for (k2 = 0; k2 < 200; k2++) {
                    if (nov_pers_pick(&ps, 128, 128, &pgt, &pb, NULL, all,
                                      NOV_PERS_TABLE, nov_rnd) >= 128) {
                        hits++;
                    }
                }
                expect(hits == 0,
                       "and nobody already in the sky is placed twice");
            }
            nov_store_free(&ps);
        } else {
            printf("(skip përs draw checks: EV Nova absent)\n");
        }
    }

    /*
     * Retirement outlives the session. A përs carrying Flags 0x0100
     * retires once its LinkMission is accepted, and without a mark in
     * the pilot file it was back the next time you loaded.
     */
    {
        static nov_u8 set[NOV_PERS_RETIRED_BYTES];

        memset(set, 0, sizeof set);
        expect(nov_pers_is_retired(set, 200) == 0, "nobody starts retired");
        nov_pers_retire(set, 200);
        expect(nov_pers_is_retired(set, 200) == 1, "and one can be");
        expect(nov_pers_is_retired(set, 201) == 0,
               "without taking the next one with them");
        expect(nov_pers_is_retired(NULL, 200) == 0, "a NULL set retires no one");

        /* Out of range is ignored rather than scribbling on the set. */
        nov_pers_retire(set, 127);
        nov_pers_retire(set, 9999);
        expect(nov_pers_is_retired(set, 127) == 0 &&
                   nov_pers_is_retired(set, 9999) == 0,
               "and ids outside the table are refused at both ends");

        /* The draw never lands on someone already retired. */
        {
            static nov_store rs;

            if (nov_store_load_game_dir(&rs, "EV Nova") == NOV_OK) {
                static nov_govt_table rgt;
                nov_bits rb;
                int k3;
                int hits = 0;

                (void)nov_govt_table_load(&rgt, &rs);
                nov_bits_clear_all(&rb);
                memset(set, 0xff, sizeof set); /* everyone is finished with */
                for (k3 = 0; k3 < 200; k3++) {
                    if (nov_pers_pick(&rs, 128, 128, &rgt, &rb, set, NULL, 0,
                                      nov_rnd) >= 128) {
                        hits++;
                    }
                }
                expect(hits == 0, "and a retired person is never drawn again");
                nov_store_free(&rs);
            }
        }
    }

    /*
     * A person's loadout is a set of deltas on the hull they fly, not a
     * replacement for it. The Bible is explicit that a standard weapon
     * is removed by naming it with the negative of its standard count,
     * which is the only reason the arithmetic has to be signed.
     */
    {
        nov_ship_class wc;
        nov_pers wp;

        memset(&wc, 0, sizeof wc);
        memset(&wp, 0, sizeof wp);
        wc.weapons[0].weap_id = 128;
        wc.weapons[0].count = 2;
        wc.weapons[1].weap_id = 140;
        wc.weapons[1].count = 1;
        wc.weapon_count = 2;

        /* Add to something already carried. */
        wp.weap_type[0] = 128;
        wp.weap_count[0] = 3;
        wp.ammo_load[0] = 50;
        /* Mount something new. */
        wp.weap_type[1] = 200;
        wp.weap_count[1] = 1;
        /* And take a standard mount away entirely. */
        wp.weap_type[2] = 140;
        wp.weap_count[2] = -1;

        nov_pers_apply_weapons(&wc, &wp);

        expect(wc.weapons[0].weap_id == 128 && wc.weapons[0].count == 5,
               "a weapon they already carry gets more of it");
        expect(wc.weapons[0].ammo == 50, "with the ammunition they bring");
        expect(wc.weapons[1].weap_id == -1 && wc.weapons[1].count == 0,
               "a negative count strips a standard mount");
        {
            int i;
            int found = 0;

            for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
                if (wc.weapons[i].weap_id == 200 &&
                    wc.weapons[i].count == 1) {
                    found = 1;
                }
            }
            expect(found, "and a weapon the hull lacks takes a free mount");
        }
        expect(wc.weapon_count == 2, "the mount count is recounted after");

        /* Nothing named, nothing changed. */
        memset(&wp, 0, sizeof wp);
        wp.weap_type[0] = -1;
        nov_pers_apply_weapons(&wc, &wp);
        expect(wc.weapons[0].count == 5, "an empty slot changes nothing");
        nov_pers_apply_weapons(NULL, &wp);
        nov_pers_apply_weapons(&wc, NULL);
        expect(1, "and NULL either way is safe");
    }

    if (fails == 0) {
        printf("nov_test_pers: ALL PASS\n");
        return 0;
    }
    printf("nov_test_pers: %d FAILED\n", fails);
    return 1;
}
