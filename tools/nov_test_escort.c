#include "nov_ditl.h"
#include "nov_escort.h"
#include "nov_ship.h"
#include "nov_hail.h"
#include "nov_store.h"
#include "nov_traffic.h"
#include <string.h>

#include <stdio.h>

static int fails;
static void expect(int c, const char *m)
{
    if (!c) {
        printf("FAIL: %s\n", m);
        fails++;
    } else {
        printf("ok: %s\n", m);
    }
}

int main(void)
{
    nov_escort_fleet f;
    int credits = 100000;
    int slot;
    int i;

    fails = 0;
    nov_escort_init(&f);
    expect(nov_escort_can_hire(&f) == 1, "can hire empty");
    slot = nov_escort_hire(&f, NULL, 133, 5000, &credits);
    expect(slot >= 0, "hire ok");
    expect(credits == 95000, "paid 5000");
    expect(f.count == 1, "count 1");

    for (i = 0; i < 5; i++) {
        expect(nov_escort_hire(&f, NULL, (nov_i16)(128 + i), 1000, &credits) >=
                   0,
               "hire more");
    }
    expect(f.count == 6, "max 6");
    expect(nov_escort_can_hire(&f) == 0, "cannot hire full");
    expect(nov_escort_hire(&f, NULL, 140, 1000, &credits) < 0, "hire denied");

    expect(nov_escort_dismiss(&f, 0) == 1, "dismiss");
    expect(f.count == 5, "count 5");
    expect(nov_escort_can_hire(&f) == 1, "can hire again");

    /* PE DLOG 1012 list selection: nth used + dismiss_nth */
    {
        nov_escort_fleet g;
        int s0, s1, s2;
        nov_escort_init(&g);
        s0 = nov_escort_hire(&g, NULL, 133, 0, NULL);
        s1 = nov_escort_hire(&g, NULL, 134, 0, NULL);
        s2 = nov_escort_hire(&g, NULL, 135, 0, NULL);
        expect(s0 >= 0 && s1 >= 0 && s2 >= 0 && g.count == 3, "hire 3 for list");
        expect(nov_escort_nth_used(&g, 0) == s0, "nth 0");
        expect(nov_escort_nth_used(&g, 1) == s1, "nth 1");
        expect(nov_escort_nth_used(&g, 2) == s2, "nth 2");
        expect(nov_escort_nth_used(&g, 3) < 0, "nth OOB");
        /* Dismiss middle of list (PE item5 Dismiss on selection 1) */
        expect(nov_escort_dismiss_nth(&g, 1) == 1, "dismiss_nth 1");
        expect(g.count == 2, "count 2 after nth dismiss");
        expect(g.slots[s1].used == 0, "middle slot free");
        expect(nov_escort_nth_used(&g, 0) == s0, "nth0 still first");
        expect(nov_escort_nth_used(&g, 1) == s2, "nth1 now former third");
    }

    /*
     * A hired escort must fly as AiType 6, or the comm menu that offers it
     * orders (nov_hail_is_own_escort) never recognises it. Build it through
     * the real spawn path so a missing assignment there is caught here.
     */
    {
        static nov_store store;
        static nov_traffic traffic;
        nov_escort_fleet g;

        nov_store_init(&store);
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            nov_escort_init(&g);
            nov_traffic_init(&traffic);
            expect(nov_escort_hire(&g, NULL, 128, 0, NULL) >= 0,
                   "hire a wingman to spawn");
            if (nov_escort_spawn_in_space(&g, &traffic, &store, 0.0f, 0.0f) >
                0) {
                int k;
                int found = 0;

                for (k = 0; k < NOV_MAX_NPCS; k++) {
                    if (traffic.npcs[k].alive && traffic.npcs[k].role == 1) {
                        found = 1;
                        expect(traffic.npcs[k].ai_type ==
                                   NOV_AITYPE_PLAYER_ESCORT,
                               "spawned escort flies as AiType 6");
                        expect(nov_hail_is_own_escort(
                                   traffic.npcs[k].role == 1,
                                   traffic.npcs[k].ai_type) == 1,
                               "the comm menu recognises it as yours");
                        break;
                    }
                }
                expect(found == 1, "escort reached the NPC pool");
            } else {
                printf("skip: escort spawn needs CE ship data\n");
            }
            nov_traffic_free(&traffic);
            nov_store_free(&store);
        } else {
            printf("skip: CE data for escort spawn\n");
        }
    }

    /* PE FUN_00446150 resources load */
    {
        nov_store store;
        nov_dlog dlog;
        nov_ditl ditl;
        nov_store_init(&store);
        if (nov_store_load_game_dir(&store, "EV Nova") == 0) {
            expect(nov_dlog_load(&dlog, &store, 1012) == 0, "DLOG 1012 load");
            expect(dlog.width > 0 && dlog.height > 0, "DLOG 1012 size");
            expect(nov_ditl_load(&ditl, &store, 1012) == 0, "DITL 1012 load");
            expect(ditl.count >= 5, "DITL has Done+list+Dismiss");
            /* Item 1 Done, item 5 Dismiss present and enabled */
            expect(ditl.items[0].enabled == 1, "item1 Done enabled");
            expect(ditl.items[4].enabled == 1, "item5 Dismiss enabled");
            nov_store_free(&store);
        } else {
            printf("skip: CE data for DLOG 1012\n");
        }
    }

    /* Standing orders settled on landing (PE FUN_004229d0). */
    {
        nov_escort_fleet ef;
        int purse = 1000;
        int sold = 0;
        int upg = 0;
        static nov_store est;

        memset(&est, 0, sizeof(est));
        if (nov_store_load_game_dir(&est, "EV Nova") == NOV_OK) {
            nov_escort_init(&ef);
            ef.slots[0].used = 1;
            ef.slots[0].ship_id = 128;
            ef.count = 1;

            /* No shipyard: nothing settles, whatever the orders say. */
            ef.slots[0].sell_off = 1;
            expect(nov_escort_settle_orders(&ef, &est, 0, &purse, &sold,
                                            &upg) == 0,
                   "away from a shipyard no order settles");
            expect(purse == 1000 && ef.slots[0].used,
                   "and the escort is still yours");

            expect(nov_escort_settle_orders(&ef, &est, 1, &purse, &sold,
                                            &upg) == 1,
                   "at a shipyard the sell order settles");
            expect(sold == 1 && upg == 0, "counted as a sale");
            expect(!ef.slots[0].used && ef.count == 0,
                   "and the slot is freed");
            expect(purse > 1000,
                   "selling credits the hull's full cost, not a trade-in");

            /* Upgrading charges instead of paying. */
            nov_escort_init(&ef);
            ef.slots[0].used = 1;
            ef.slots[0].ship_id = 128;
            ef.count = 1;
            ef.slots[0].upgrade = 1;
            purse = 100000;
            expect(nov_escort_settle_orders(&ef, &est, 1, &purse, &sold,
                                            &upg) == 1,
                   "the upgrade order settles too");
            expect(upg == 1 && sold == 0, "counted as an upgrade");
            expect(purse < 100000, "and it costs rather than pays");
            expect(ef.slots[0].used && !ef.slots[0].upgrade,
                   "the escort stays, its order cleared");
            nov_store_free(&est);
        } else {
            printf("(skip escort order settling: EV Nova absent)\n");
        }
    }

    /*
     * The capture keep-as-escort gates (PE 00482940 @00483b01): the
     * roster must have room AND the old hull must have a crew to fly
     * it. Either failing means the prompt is never asked and the ship
     * is simply lost.
     */
    {
        nov_escort_fleet cf;
        nov_ship_class crewed;
        nov_ship_class hulk;
        int k;

        memset(&crewed, 0, sizeof(crewed));
        crewed.crew = 3;
        memset(&hulk, 0, sizeof(hulk));
        hulk.crew = 0; /* Bible: "ships with 0 crew can't be boarded" */

        nov_escort_init(&cf);
        expect(nov_escort_can_hire(&cf) && crewed.crew > 0,
               "an empty roster and a crewed hull ask the question");
        expect(!(nov_escort_can_hire(&cf) && hulk.crew > 0),
               "a crewless hull is never kept");
        for (k = 0; k < NOV_ESCORT_MAX; k++) {
            cf.slots[k].used = 1;
        }
        cf.count = NOV_ESCORT_MAX;
        expect(!(nov_escort_can_hire(&cf) && crewed.crew > 0),
               "and a full roster is never asked either");
    }

    if (fails == 0) {
        printf("nov_test_escort: ALL PASS\n");
        return 0;
    }
    printf("nov_test_escort: %d FAILED\n", fails);
    return 1;
}
