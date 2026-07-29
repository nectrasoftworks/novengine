#include "nov_traffic.h"

#include <stdio.h>
#include <string.h>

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
    nov_traffic t;
    fails = 0;
    nov_traffic_init(&t);
    memset(&t.npcs[0], 0, sizeof(t.npcs[0]));
    t.npcs[0].alive = 1;
    t.npcs[0].body.x = 50;
    t.npcs[0].body.y = 0;
    t.npcs[0].armor = 5;
    t.npcs[0].max_armor = 100;
    t.npcs[0].role = 0;
    expect(nov_traffic_find_boardable(&t, 0, 0, 200) == 0, "find crippled");
    t.npcs[0].armor = 50;
    expect(nov_traffic_find_boardable(&t, 0, 0, 200) < 0, "healthy not boardable");
    t.npcs[0].armor = 5;
    nov_traffic_despawn(&t, 0);
    expect(t.npcs[0].alive == 0, "despawned");
    if (fails == 0) {
        printf("nov_test_board: ALL PASS\n");
        return 0;
    }
    return 1;
}
