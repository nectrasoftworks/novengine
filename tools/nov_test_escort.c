#include "nov_ditl.h"
#include "nov_escort.h"
#include "nov_store.h"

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

    if (fails == 0) {
        printf("nov_test_escort: ALL PASS\n");
        return 0;
    }
    printf("nov_test_escort: %d FAILED\n", fails);
    return 1;
}
