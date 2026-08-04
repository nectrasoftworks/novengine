/*
 * Ionization — wëap Ionization, shïp Deionize / IonizeMax, and oütf
 * ModTypes 39 (dissipator) and 40 (extra capacity).
 */
#include "nov_ion.h"
#include "nov_ship.h"
#include "nov_store.h"
#include "nov_weap.h"

#include <math.h>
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
    /* Bible: "100 equals 1 point of ion energy per 1/30th of a second." */
    {
        float r = nov_ion_decay_rate(100);

        expect(fabsf(r - 30.0f) < 0.001f,
               "Deionize 100 sheds 30 points a second");
        expect(fabsf(nov_ion_decay_rate(200) - 60.0f) < 0.001f,
               "and 200 sheds twice as fast");
        /* An unset Deionize decays at the default 1.0/frame (~30/s),
         * not zero — the PE floors it (#51). */
        expect(fabsf(nov_ion_decay_rate(0) - 30.0f) < 0.001f,
               "a zero Deionize sheds at the default rate, not nothing");
    }

    /*
     * Charge accumulates WITHOUT a cap: neither writer of ship +0x5c
     * reads IonizeMax, so sustained fire builds an arbitrarily large
     * charge and the target stays suppressed until it bleeds off.
     */
    {
        float c = 0.0f;

        c = nov_ion_add(c, 30, 100);
        expect(c == 30.0f, "a hit adds its Ionization");
        c = nov_ion_add(c, 50, 100);
        expect(c == 80.0f, "hits accumulate");
        c = nov_ion_add(c, 999, 100);
        expect(c == 1079.0f, "the charge is NOT capped at IonizeMax");
        expect(nov_ion_full(c, 100), "and well past it is fully ionized");

        /* Even a hull with no capacity carries the charge itself. */
        expect(nov_ion_add(0.0f, 500, 0) == 500.0f,
               "IonizeMax 0 does not wipe an incoming charge");
        expect(!nov_ion_full(500.0f, 0),
               "though it never reads as fully ionized");
    }

    /* Decay is bounded below by zero. */
    {
        float c = 100.0f;

        c = nov_ion_decay(c, 100, 1.0f);
        expect(fabsf(c - 70.0f) < 0.001f, "one second sheds 30 points");
        c = nov_ion_decay(c, 100, 10.0f);
        expect(c == 0.0f, "and it never goes negative");
    }

    /*
     * "Nearly immobilized" — nearly, so a fully ionized ship still limps.
     * The factor scales linearly so an ion weapon degrades a target
     * progressively rather than all at once.
     */
    {
        expect(nov_ion_mobility(0.0f, 100) == 1.0f,
               "an unionized ship moves normally");
        expect(nov_ion_mobility(100.0f, 100) == NOV_ION_MIN_MOBILITY,
               "a fully ionized one is nearly immobilized");
        expect(nov_ion_mobility(200.0f, 100) == NOV_ION_MIN_MOBILITY,
               "and no worse than that beyond full");
        {
            float half = nov_ion_mobility(50.0f, 100);

            expect(half < 1.0f && half > NOV_ION_MIN_MOBILITY,
                   "half charge is partway between");
        }
        expect(nov_ion_mobility(50.0f, 0) == 1.0f,
               "a hull with no capacity is never slowed");
    }

    /* Real CE data pins the disk offsets. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type ts;
        nov_type tw;
        size_t i;
        int ships = 0;
        int bad = 0;
        int ion_weapons = 0;
        int shuttle_ok = 0;
        int emp_ok = 0;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK &&
            nov_type_parse("ship", &ts) == NOV_OK &&
            nov_type_parse("weap", &tw) == NOV_OK) {
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d = nov_store_data(&st, r, &len);

                if (d == NULL) {
                    continue;
                }
                if (nov_type_eq(&r->type, &ts)) {
                    nov_ship_class c;

                    if (nov_ship_parse(&c, r->id, r->name, d, (size_t)len) !=
                        NOV_OK) {
                        continue;
                    }
                    ships++;
                    if (c.deionize <= 0 || c.ionize_max < 0) {
                        bad++;
                    }
                    if (strcmp(r->name, "Shuttle") == 0 && c.deionize == 1 &&
                        c.ionize_max == 5) {
                        shuttle_ok = 1;
                    }
                } else if (nov_type_eq(&r->type, &tw)) {
                    nov_weap w;

                    if (nov_weap_parse(&w, r->id, r->name, d, (size_t)len) !=
                        NOV_OK) {
                        continue;
                    }
                    if (w.ionization > 0) {
                        ion_weapons++;
                    }
                    if (strcmp(r->name, "EMP Torp.") == 0 &&
                        w.ionization == 100) {
                        emp_ok = 1;
                    }
                }
            }
            printf("CE: %d ships, %d ion weapons\n", ships, ion_weapons);
            expect(ships > 280, "every CE ship parses");
            expect(bad == 0, "and every one has a usable Deionize");
            expect(shuttle_ok,
                   "the Shuttle reads Deionize 1 / IonizeMax 5");
            expect(emp_ok, "the EMP Torp. reads Ionization 100");
            expect(ion_weapons >= 10, "CE ships a range of ion weapons");

            /*
             * An EMP Torp. against a Shuttle: one hit saturates a hull
             * that small, and it stays crippled for a good while.
             */
            {
                float c = nov_ion_add(0.0f, 100, 5);

                expect(nov_ion_full(c, 5),
                       "one EMP torpedo fully ionizes a Shuttle");
                expect(nov_ion_mobility(c, 5) == NOV_ION_MIN_MOBILITY,
                       "leaving it barely able to move");
                /*
                 * The WHOLE 100-point charge has to bleed off at
                 * Deionize 1 — 0.3/s, over five minutes — because
                 * nothing caps it at IonizeMax 5. That is the point of
                 * an EMP torpedo against a small hull.
                 */
                c = nov_ion_decay(c, 1, 100.0f);
                expect(c > 0.0f,
                       "and it is STILL ionized a hundred seconds on");
                c = nov_ion_decay(c, 1, 300.0f);
                expect(c == 0.0f, "recovering only past five minutes");
            }
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
