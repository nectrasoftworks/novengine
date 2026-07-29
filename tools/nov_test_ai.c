/*
 * Unit tests for nov_npc_ai_think — hostile traffic + escort wingman fight.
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
    n->fire_range = 650.0f;
    n->ai_state = NOV_AI_CRUISE;
    n->role = 0;
}

int main(void)
{
    nov_npc n;
    nov_traffic t;
    float d = 0.0f;
    int hi;

    fails = 0;

    /* Hostile vs player */
    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    nov_npc_ai_think(&n, 400.0f, 1, 0);
    expect(n.ai_state == NOV_AI_ENGAGE, "hostile near player engages");

    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    nov_npc_ai_think(&n, 100.0f, 1, 0);
    expect(n.ai_state == NOV_AI_CRUISE, "friendly traffic stays cruise vs player");

    /* Wingman (escort) engages hostiles — campaign-playable #4 */
    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    n.role = 1;
    nov_npc_ai_think(&n, 300.0f, 1, 1);
    expect(n.ai_state == NOV_AI_ENGAGE, "escort engages nearby hostile");

    setup_npc(&n, NOV_FOF_FRIENDLY, 100.0f, 100.0f, 0.35f);
    n.role = 1;
    nov_npc_ai_think(&n, 300.0f, 0, 1);
    expect(n.ai_state == NOV_AI_CRUISE, "escort cruises with no hostile");

    setup_npc(&n, NOV_FOF_HOSTILE, 20.0f, 100.0f, 0.35f);
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 200.0f, 1, 0);
    expect(n.ai_state == NOV_AI_FLEE, "low armor flees");

    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    n.ai_state = NOV_AI_ENGAGE;
    nov_npc_ai_think(&n, 2000.0f, 1, 0);
    expect(n.ai_state == NOV_AI_CRUISE, "leaves aggro to cruise");

    setup_npc(&n, NOV_FOF_HOSTILE, 100.0f, 100.0f, 0.35f);
    n.body.x = 0;
    n.body.y = 0;
    n.body.heading_deg = 90.0f;
    {
        float e = nov_npc_heading_err(&n, 100.0f, 0.0f);
        expect(fabsf(e) < 1.0f, "heading err ~0 when facing +x target at 90deg");
    }

    /* nearest hostile + step fires player-team shot from escort */
    nov_traffic_init(&t);
    memset(&t.npcs[0], 0, sizeof(t.npcs[0]));
    memset(&t.npcs[1], 0, sizeof(t.npcs[1]));
    /* escort */
    t.npcs[0].alive = 1;
    t.npcs[0].role = 1;
    t.npcs[0].fof = NOV_FOF_FRIENDLY;
    t.npcs[0].body.x = 0;
    t.npcs[0].body.y = 0;
    t.npcs[0].body.heading_deg = 90.0f;
    t.npcs[0].aggro_range = 900.0f;
    t.npcs[0].fire_range = 650.0f;
    t.npcs[0].armor = 100.0f;
    t.npcs[0].max_armor = 100.0f;
    t.npcs[0].courage = 0.2f;
    t.npcs[0].combat.primary = 0;
    t.npcs[0].combat.weapons[0].loaded = 1;
    t.npcs[0].combat.weapons[0].def.id = 300;
    t.npcs[0].combat.weapons[0].def.speed = 400; /* 4 px/frame *100 */
    t.npcs[0].combat.weapons[0].def.reload = 5;
    t.npcs[0].combat.weapons[0].def.lifetime = 30;
    t.npcs[0].combat.weapons[0].def.guidance = -1; /* unguided projectile */
    t.npcs[0].combat.weapons[0].cooldown = 0;
    t.npcs[0].cls.weapons[0].weap_id = 300;
    t.npcs[0].cls.weapons[0].count = 1;
    t.npcs[0].cls.weapon_count = 1;
    /* hostile */
    t.npcs[1].alive = 1;
    t.npcs[1].role = 0;
    t.npcs[1].fof = NOV_FOF_HOSTILE;
    t.npcs[1].body.x = 100.0f;
    t.npcs[1].body.y = 0.0f;
    t.npcs[1].armor = 50.0f;
    t.npcs[1].max_armor = 50.0f;
    t.npcs[1].radius = 20.0f;

    hi = nov_traffic_nearest_hostile(&t, 0, &d);
    expect(hi == 1, "nearest hostile is index 1");
    expect(d > 90.0f && d < 110.0f, "hostile dist ~100");

    nov_npc_ai_think(&t.npcs[0], d, 1, 1);
    expect(t.npcs[0].ai_state == NOV_AI_ENGAGE, "escort AI ENGAGE on hostile");

    /* step once — escort should fire as player team at hostile */
    {
        int si;
        int player_team_shots = 0;
        nov_traffic_step(&t, 1.0f / 30.0f, 8000.0f, 8000.0f, -50.0f, 0.0f);
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (t.npcs[0].combat.shots[si].alive &&
                t.npcs[0].combat.shots[si].team == NOV_TEAM_PLAYER) {
                player_team_shots++;
            }
        }
        expect(t.npcs[0].ai_state == NOV_AI_ENGAGE, "still ENGAGE after step");
        expect(player_team_shots > 0, "escort fired player-team shot at hostile");
    }

    if (fails == 0) {
        printf("nov_test_ai: ALL PASS\n");
        return 0;
    }
    printf("nov_test_ai: %d FAILED\n", fails);
    return 1;
}
