/*
 * dëde parse + weighted ship selection (Nova Bible "dude").
 * Verified against CE data when the game dir is present.
 */
#include "nov_dude.h"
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

static void put16(nov_u8 *b, size_t off, int v)
{
    b[off] = (nov_u8)(((unsigned)v >> 8) & 0xffu);
    b[off + 1] = (nov_u8)((unsigned)v & 0xffu);
}

int main(void)
{
    fails = 0;

    /* Field order: ships at +0x08, probabilities at +0x28 (CE-verified). */
    {
        nov_u8 blob[0x4a];
        nov_dude d;
        memset(blob, 0, sizeof(blob));
        put16(blob, 0x00, 3);       /* AIType warship */
        put16(blob, 0x02, 129);     /* Govt */
        /*
         * Booty and Flags are the same word. The Bible lists them
         * separately but its Flags table is the booty bits verbatim
         * plus 0x0100, and the record has no second flags field.
         */
        put16(blob, 0x04, 0x0141);  /* food + money, and no player hits */
        put16(blob, 0x06, -32768);  /* InfoTypes 0x8000 */
        put16(blob, 0x08, 200);     /* ShipType[0] */
        put16(blob, 0x0a, 201);     /* ShipType[1] */
        put16(blob, 0x0c, -1);      /* unused */
        put16(blob, 0x28, 30);      /* Probability[0] */
        put16(blob, 0x2a, 70);      /* Probability[1] */

        expect(nov_dude_parse(&d, 150, "Testers", blob, sizeof(blob)) == NOV_OK,
               "parse synthetic dude");
        expect(d.ai_type == 3, "AIType");
        expect(d.govt == 129, "Govt");
        expect(d.booty == 0x0141u, "Booty flags");
        expect(d.info_types == 0x8000u, "InfoTypes");
        expect(d.flags == d.booty, "Flags is the same word as Booty");
        expect(d.ship_count == 2, "two usable ship types");
        expect((d.booty & NOV_DUDE_BOOTY_MONEY) != 0u, "money booty bit");
        expect((d.flags & NOV_DUDE_FLAG_NO_PLAYER_HIT) != 0u,
               "player-immunity flag");
        {
            /* Separate struct: a rejected parse zeroes its output. */
            nov_dude bad;
            expect(nov_dude_parse(&bad, 150, "x", blob, 16) == NOV_ERR_FORMAT,
                   "short dude blob rejected");
            expect(bad.loaded == 0, "rejected dude is not marked loaded");
        }

        /* Weighted pick: rolls 0..29 → ship 200, 30..99 → ship 201. */
        expect(nov_dude_pick_ship(&d, 0) == 200, "roll 0 picks first ship");
        expect(nov_dude_pick_ship(&d, 29) == 200, "roll 29 still first ship");
        expect(nov_dude_pick_ship(&d, 30) == 201, "roll 30 crosses to second");
        expect(nov_dude_pick_ship(&d, 99) == 201, "roll 99 picks second");
        /* Rolls beyond the weight total wrap (callers pass raw randoms). */
        expect(nov_dude_pick_ship(&d, 100) == 200, "roll wraps modulo total");
        expect(nov_dude_pick_ship(&d, 130) == 201, "wrapped roll still weights");
        {
            /* Distribution sanity: ~30/70 split over the full cycle. */
            int first = 0;
            unsigned r;
            for (r = 0; r < 100u; r++) {
                if (nov_dude_pick_ship(&d, r) == 200) {
                    first++;
                }
            }
            expect(first == 30, "weights hold across a full cycle");
        }
    }

    /*
     * An all-zero Probability column spawns NOTHING (PE requires a
     * positive total and a non-zero chosen weight), where we used to
     * return the first listed hull forever.
     */
    {
        nov_u8 blob[0x4a];
        nov_dude d;
        memset(blob, 0, sizeof(blob));
        put16(blob, 0x08, -1);
        put16(blob, 0x0a, 205); /* a hull, but Probability 0 */
        expect(nov_dude_parse(&d, 151, "Sparse", blob, sizeof(blob)) == NOV_OK,
               "parse dude without weights");
        expect(nov_dude_pick_ship(&d, 7) == -1,
               "an all-zero-weight dude spawns nothing");
    }

    /* Empty dude yields nothing. */
    {
        nov_u8 blob[0x4a];
        nov_dude d;
        int i;
        memset(blob, 0, sizeof(blob));
        for (i = 0; i < 16; i++) {
            put16(blob, 0x08 + (size_t)i * 2u, -1);
        }
        expect(nov_dude_parse(&d, 152, "Empty", blob, sizeof(blob)) == NOV_OK,
               "parse empty dude");
        expect(d.ship_count == 0, "no ships counted");
        expect(nov_dude_pick_ship(&d, 3) == -1, "empty dude picks nothing");
        expect(nov_dude_pick_ship(NULL, 0) == -1, "NULL dude is safe");
    }

    /* CE data: dude 128 is the Federation interceptor pool. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            nov_dude d;
            expect(nov_dude_load(&d, &store, 128) == NOV_OK, "load dude 128");
            expect(d.govt == 128, "dude 128 is Federation govt");
            expect(d.ai_type == 4, "dude 128 uses interceptor AI");
            expect(d.ship_count > 5, "dude 128 lists many hulls");
            {
                nov_i16 s1 = nov_dude_pick_ship(&d, 0);
                nov_i16 s2 = nov_dude_pick_ship(&d, 500);
                expect(s1 >= 128, "picked a real hull");
                expect(s2 >= 128, "second roll picked a real hull");
            }
            nov_store_free(&store);
        }
    } else {
        printf("(skip CE data checks: EV Nova/Nova Files absent)\n");
    }

    /*
     * And against the shipped data: no CE düde is untouchable. The bit
     * is for AuxShip mission escorts and no CE mission has aux ships.
     * Reading a separate Flags word at +0x48 used to pick up an
     * unrelated quad and mark fourteen classes immune, the Lone
     * Federation Ship and five small interceptors among them — ships
     * the player could neither shoot nor be shot by.
     */
    {
        static nov_store ds;

        if (nov_store_load_game_dir(&ds, "EV Nova") == NOV_OK) {
            nov_type dt;
            int immune = 0;
            int seen = 0;
            int id;

            if (nov_type_parse("dude", &dt) == NOV_OK) {
                for (id = 128; id < 640; id++) {
                    const nov_res_ref *ref = nov_store_find(&ds, &dt,
                                                            (nov_i16)id);
                    const nov_u8 *blob;
                    nov_u32 len = 0;
                    nov_dude cd;

                    if (ref == NULL) {
                        continue;
                    }
                    blob = nov_store_data(&ds, ref, &len);
                    if (blob == NULL ||
                        nov_dude_parse(&cd, (nov_i16)id, ref->name, blob,
                                       (size_t)len) != NOV_OK) {
                        continue;
                    }
                    seen++;
                    if ((cd.flags & NOV_DUDE_FLAG_NO_PLAYER_HIT) != 0u) {
                        immune++;
                    }
                }
            }
            expect(seen > 100, "CE's düde classes load");
            expect(immune == 0, "and not one of them is untouchable");
            nov_store_free(&ds);
        } else {
            printf("(skip CE düde immunity check: EV Nova absent)\n");
        }
    }

    printf("\nnov_test_dude: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
