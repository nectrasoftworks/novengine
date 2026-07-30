/*
 * Spaceport services: refuelling price, the spöb flags that gate each
 * button, and the landing/outfitter/shipyard day ticks.
 * PE dialog 00491f30, hit-test 0049fe10, draw 004a0220, day tick 00466cb0.
 * See docs/re/spaceport.md.
 */
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_spob.h"
#include "nov_traffic.h"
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
    /* Refuelling is 1 credit per unit, with partial fills allowed. */
    {
        expect(nov_port_refuel_units(0, 400, 1000, 0) == 400,
               "a full tank costs 1 cr per unit");
        expect(nov_port_refuel_units(300, 400, 1000, 0) == 100,
               "only the deficit is bought");
        expect(nov_port_refuel_units(0, 400, 250, 0) == 250,
               "a short purse buys a partial fill, not nothing");
        expect(nov_port_refuel_units(400, 400, 1000, 0) == 0,
               "a full tank buys nothing");
        expect(nov_port_refuel_units(500, 400, 1000, 0) == 0,
               "an over-full tank does not go negative");
        expect(nov_port_refuel_units(0, 400, 0, 0) == 0,
               "no credits buys no fuel");
    }

    /* A dominated stellar fuels for free, regardless of the purse. */
    {
        expect(nov_port_refuel_units(0, 400, 0, 1) == 400,
               "a dominated stellar fills the tank for free");
        expect(nov_port_refuel_units(150, 400, 5, 1) == 250,
               "domination still only covers the deficit");
    }

    /*
     * Bible: 100 units is one hyperspace jump, so a jump's worth of fuel
     * costs 100 credits.
     */
    expect(nov_port_refuel_units(0, NOV_FUEL_PER_JUMP, 100000, 0) ==
               NOV_FUEL_PER_JUMP,
           "one jump's fuel costs 100 credits");

    /* Landing advances a day; the outfitter one more, the shipyard four. */
    {
        nov_calendar cal;

        nov_calendar_set_start(&cal, 23, 6, 1177, "", " NC");
        expect(cal.day == 0 && cal.mday == 23, "start date seeded");
        nov_calendar_add_days(&cal, 1);
        expect(cal.mday == 24 && cal.day == 1, "landing costs one day");
        nov_calendar_add_days(&cal, 4);
        expect(cal.mday == 28, "a shipyard visit costs four more");

        /* Month rollover uses the PE's lengths. */
        nov_calendar_set_start(&cal, 30, 6, 1177, "", " NC");
        nov_calendar_add_days(&cal, 1);
        expect(cal.mday == 1 && cal.month == 7, "June has 30 days");
        nov_calendar_set_start(&cal, 31, 12, 1177, "", " NC");
        nov_calendar_add_days(&cal, 1);
        expect(cal.mday == 1 && cal.month == 1 && cal.year == 1178,
               "New Year rolls the year over");
    }

    /*
     * PE FUN_00466c40 uses a plain year % 4 leap test with no 100/400
     * correction, so 1300 is a leap year here even though it is not in the
     * Gregorian calendar.
     */
    {
        expect(nov_calendar_month_days(1177, 2) == 28, "1177 is not a leap year");
        expect(nov_calendar_month_days(1176, 2) == 29, "1176 is a leap year");
        expect(nov_calendar_month_days(1300, 2) == 29,
               "the leap rule is year % 4, not Gregorian");
        expect(nov_calendar_month_days(1200, 2) == 29, "1200 is a leap year");
    }

    /* Date rendering follows FUN_00468450's ordinal rules. */
    {
        nov_calendar cal;
        char buf[96];

        nov_calendar_set_start(&cal, 23, 6, 1177, "", " NC");
        nov_calendar_format(&cal, NULL, buf, sizeof(buf));
        expect(strcmp(buf, "June 23rd, 1177 NC") == 0, "CE start date renders");

        nov_calendar_set_start(&cal, 11, 1, 1177, "", "");
        nov_calendar_format(&cal, NULL, buf, sizeof(buf));
        expect(strcmp(buf, "Jan. 11th, 1177") == 0, "11 is 'th', not 'st'");

        nov_calendar_set_start(&cal, 21, 1, 1177, "", "");
        nov_calendar_format(&cal, NULL, buf, sizeof(buf));
        expect(strcmp(buf, "Jan. 21st, 1177") == 0, "21 is 'st'");

        nov_calendar_set_start(&cal, 2, 3, 1177, "Y", "");
        nov_calendar_format(&cal, NULL, buf, sizeof(buf));
        expect(strcmp(buf, "YMar. 2nd, 1177") == 0, "prefix leads the date");
    }

    /* CustSndID is a real spöb field we were documenting but not parsing. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st2;
        nov_type t2;
        size_t i2;
        int with_snd = 0;
        int bad_snd = 0;

        memset(&st2, 0, sizeof(st2));
        if (nov_store_load_game_dir(&st2, "EV Nova") == NOV_OK) {
            nov_type_parse("spob", &t2);
            for (i2 = 0; i2 < st2.ref_count; i2++) {
                const nov_res_ref *r = &st2.refs[i2];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_spob sp;

                if (memcmp(r->type.bytes, t2.bytes, 4) != 0) {
                    continue;
                }
                d = nov_store_data(&st2, r, &len);
                if (d == NULL ||
                    nov_spob_parse(&sp, r->id, r->name, d, len) != NOV_OK) {
                    continue;
                }
                if (sp.cust_snd_id >= 128) {
                    with_snd++;
                    /* CE snd ids run 128..10034; anything else is a misread. */
                    if (sp.cust_snd_id > 10034) {
                        bad_snd++;
                    }
                }
            }
            expect(with_snd > 0, "CE stellars carry ambient sounds");
            expect(bad_snd == 0,
                   "every CustSndID is inside CE's snd id range");
        }
    }

    /* Real CE data: the flags that gate each spaceport button. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_type t;
        size_t i;
        int inhabited = 0;
        int uninhabited = 0;
        int bad = 0;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type_parse("spob", &t);
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_spob sp;

                if (memcmp(r->type.bytes, t.bytes, 4) != 0) {
                    continue;
                }
                d = nov_store_data(&st, r, &len);
                if (d == NULL ||
                    nov_spob_parse(&sp, r->id, r->name, d, len) != NOV_OK) {
                    continue;
                }
                if ((sp.flags1 & NOV_SPOB_UNINHABITED) != 0u) {
                    uninhabited++;
                    /*
                     * PE greys Recharge and the Mission BBS on uninhabited
                     * stellars; a shop flag there would be contradictory.
                     */
                    if (nov_spob_has_trade(&sp) || nov_spob_has_outfit(&sp) ||
                        nov_spob_has_shipyard(&sp) || nov_spob_has_bar(&sp)) {
                        bad++;
                    }
                } else {
                    inhabited++;
                }
            }
            expect(inhabited > 0 && uninhabited > 0,
                   "CE has both inhabited and uninhabited stellars");
            expect(bad == 0,
                   "no uninhabited CE stellar advertises a shop");
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
