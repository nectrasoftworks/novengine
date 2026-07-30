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
    /* Bible AmmoType -1: unlimited (hand-built pool, so state it). */
    t.npcs[0].combat.weapons[0].def.ammo_type = -1;
    t.npcs[0].combat.weapons[0].ammo = -1;
    t.npcs[0].combat.weapons[0].def.mass_damage = 15;
    t.npcs[0].combat.weapons[0].def.energy_damage = 0;
    t.npcs[0].combat.weapons[0].cooldown = 0;
    t.npcs[0].cls.weapons[0].weap_id = 300;
    t.npcs[0].cls.weapons[0].count = 1;
    t.npcs[0].cls.weapon_count = 1;
    /* hostile close enough that muzzle spawn at escort (0,0) is inside radius */
    t.npcs[1].alive = 1;
    t.npcs[1].role = 0;
    t.npcs[1].fof = NOV_FOF_HOSTILE;
    t.npcs[1].body.x = 12.0f;
    t.npcs[1].body.y = 0.0f;
    t.npcs[1].armor = 50.0f;
    t.npcs[1].max_armor = 50.0f;
    t.npcs[1].shields = 0.0f;
    t.npcs[1].radius = 20.0f;

    hi = nov_traffic_nearest_hostile(&t, 0, &d);
    expect(hi == 1, "nearest hostile is index 1");
    expect(d > 10.0f && d < 15.0f, "hostile dist ~12");

    nov_npc_ai_think(&t.npcs[0], d, 1, 1);
    expect(t.npcs[0].ai_state == NOV_AI_ENGAGE, "escort AI ENGAGE on hostile");

    /*
     * Real fight path: escort combat pool fires NOV_TEAM_PLAYER; apply_hits
     * must include escort pools so hostile armor drops (campaign-playable #4).
     * Fire via shipped nov_combat_fire at escort muzzle (near hostile at x=12).
     */
    {
        int si;
        int player_team_shots = 0;
        int hits;
        int nfire;
        float armor_before;
        nov_combat empty_player;

        nov_combat_init(&empty_player);
        armor_before = t.npcs[1].armor;
        /* Keep hostile parked for hit test (no cruise wrap). */
        t.npcs[1].body.x = 12.0f;
        t.npcs[1].body.y = 0.0f;
        t.npcs[1].body.vx = 0.0f;
        t.npcs[1].body.vy = 0.0f;
        t.npcs[1].ai_state = NOV_AI_HOLD;

        nfire = nov_combat_fire(&t.npcs[0].combat, &t.npcs[0].cls, NULL,
                                0, t.npcs[0].body.x, t.npcs[0].body.y,
                                t.npcs[0].body.heading_deg, 0.0f, 0.0f,
                                NOV_TEAM_PLAYER);
        expect(nfire > 0, "escort combat_fire spawned shot");
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (t.npcs[0].combat.shots[si].alive &&
                t.npcs[0].combat.shots[si].team == NOV_TEAM_PLAYER) {
                player_team_shots++;
                /* Place on hostile for AABB hit (muzzle may be offset). */
                t.npcs[0].combat.shots[si].x = t.npcs[1].body.x;
                t.npcs[0].combat.shots[si].y = t.npcs[1].body.y;
            }
        }
        expect(player_team_shots > 0, "escort fired player-team shot at hostile");

        hits = nov_traffic_apply_hits(&t, &empty_player, NULL);
        expect(hits > 0, "apply_hits registers escort shot on hostile");
        expect(t.npcs[1].alive == 1 || t.npcs[1].armor < armor_before,
               "hostile took damage or died from escort");
        if (t.npcs[1].alive) {
            expect(t.npcs[1].armor < armor_before,
                   "hostile armor dropped after escort hit");
            expect(t.npcs[1].armor <= armor_before - 14.0f,
                   "hostile lost ~mass_damage 15");
        }
        nov_combat_free(&empty_player);
    }

    if (fails == 0) {
        printf("nov_test_ai: ALL PASS\n");
        return 0;
    }
    printf("nov_test_ai: %d FAILED\n", fails);
    return 1;
}
