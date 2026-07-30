/*
 * përs (special ship) parsing + hail mission-offer rule.
 * PE loader block in FUN_004bd3c0; hail gate 00454910.
 */
#include "nov_pers.h"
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
    /* Synthetic record with the verified disk offsets. */
    {
        nov_u8 blob[0x40];
        nov_pers p;
        memset(blob, 0, sizeof(blob));
        blob[0x0a] = 0x00; blob[0x0b] = 0x90; /* ShipType 144 */
        blob[0x2a] = 0x00; blob[0x2b] = 0x81; /* Govt 129 */
        blob[0x30] = 0x00; blob[0x31] = 0x90; /* LinkMission 144 */
        blob[0x32] = 0x01; blob[0x33] = 0x40; /* Flags 0x0140 */
        expect(nov_pers_parse(&p, 200, "Test", blob, sizeof(blob)) == NOV_OK,
               "përs record parses");
        expect(p.ship_type == 144, "ShipType from disk +0x0a");
        expect(p.govt == 129, "Govt from disk +0x2a");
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

    if (fails == 0) {
        printf("nov_test_pers: ALL PASS\n");
        return 0;
    }
    printf("nov_test_pers: %d FAILED\n", fails);
    return 1;
}
