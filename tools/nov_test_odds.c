/*
 * PE CalcAIOdds 004133f0 ratio + PE courage armor-flee — shipped nov_ai_* APIs.
 * Does not assert invented odds→FLEE thresholds (not PE-exported).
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

static void expect_near(float got, float want, float eps, const char *msg)
{
    if (fabsf(got - want) > eps) {
        printf("FAIL: %s (got %g want %g)\n", msg, (double)got, (double)want);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

int main(void)
{
    nov_npc n;
    float o;

    fails = 0;

    /* PE 004133f0: odds = hostile / max(self+ally, 1) */
    o = nov_ai_calc_odds(10.0f, 0.0f, 20.0f);
    expect_near(o, 2.0f, 1e-5f, "odds 20/10 = 2");

    o = nov_ai_calc_odds(0.0f, 0.0f, 5.0f);
    expect_near(o, 5.0f, 1e-5f, "denom clamps to 1 when self+ally=0");

    o = nov_ai_calc_odds(10.0f, 10.0f, 10.0f);
    expect_near(o, 0.5f, 1e-5f, "odds with allies 10/(10+10)");

    /* PE courage flee only — odds arg ignored until PE exports constants */
    expect(nov_ai_should_flee(10.0f, 100.0f, 0.35f, 0.0f) == 1,
           "armor/max < courage flees");
    expect(nov_ai_should_flee(10.0f, 100.0f, 0.35f, 99.0f) == 1,
           "low armor flees regardless of odds");
    expect(nov_ai_should_flee(100.0f, 100.0f, 0.35f, 99.0f) == 0,
           "full armor does not flee on odds alone");
    expect(nov_ai_should_flee(100.0f, 100.0f, 0.35f, 0.0f) == 0,
           "healthy no flee");

    memset(&n, 0, sizeof(n));
    n.alive = 1;
    n.fof = NOV_FOF_HOSTILE;
    n.armor = 20.0f;
    n.max_armor = 100.0f;
    n.courage = 0.35f;
    n.odds = 0.0f;
    n.aggro_range = 900.0f;
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 200.0f, 1, 0);
    expect(n.ai_state == NOV_AI_FLEE, "ai_think flees on low armor");

    n.armor = 100.0f;
    n.odds = 99.0f; /* high odds must not force FLEE without PE constant */
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 200.0f, 1, 0);
    expect(n.ai_state == NOV_AI_ENGAGE, "ai_think engages when armor ok");

    /* Odds field still writable via calc API (Match formula). */
    n.odds = nov_ai_calc_odds(5.0f, 0.0f, 15.0f);
    expect_near(n.odds, 3.0f, 1e-5f, "npc.odds stores PE ratio");

    printf("\nodds fails: %d\n", fails);
    return fails ? 1 : 0;
}
