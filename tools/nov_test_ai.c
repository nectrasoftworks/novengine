/*
 * Unit tests for nov_npc_ai_think (S2) — no SDL, no window.
 */
#include "nov_traffic.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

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

static void setup_npc(nov_npc *n, int fof, float armor, float max_a, float courage)
{
    memset(n, 0, sizeof(*n));
    n->alive = 1;
    n->fof = fof;
    n->armor = armor;
    n->max_armor = max_a;
    n->courage = courage;
    n->aggro_range = 900.0f;
    n->ai_state = NOV_AI_CRUISE;
}

int main(void)
{
    nov_npc n;

    fails = 0;

    /* Hostile in range → ENGAGE */
    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    nov_npc_ai_think(&n, 400.0f, 1);
    expect(n.ai_state == NOV_AI_ENGAGE, "hostile near player engages");

    /* Friendly never engages */
    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    nov_npc_ai_think(&n, 100.0f, 1);
    expect(n.ai_state == NOV_AI_CRUISE, "friendly stays cruise");

    /* Low armor → FLEE */
    setup_npc(&n, NOV_FOF_HOSTILE, 20.0f, 100.0f, 0.35f);
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 200.0f, 1);
    expect(n.ai_state == NOV_AI_FLEE, "low armor flees");

    /* Out of aggro → cruise from engage */
    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 2000.0f, 1);
    expect(n.ai_state == NOV_AI_CRUISE, "leaves aggro to cruise");

    /* PE-style heading: atan2(dx,-dy); target +x needs heading ~90° */
    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    n.body.x = 0;
    n.body.y = 0;
    n.body.heading_deg = 90.0f;
    {
        float e = nov_npc_heading_err(&n, 100.0f, 0.0f);
        expect(fabsf(e) < 1.0f, "heading err ~0 when facing +x target at 90deg");
    }

    if (fails == 0) {
        printf("nov_test_ai: ALL PASS\n");
        return 0;
    }
    printf("nov_test_ai: %d FAILED\n", fails);
    return 1;
}
