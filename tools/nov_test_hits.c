/*
 * PE HandleShot-style ABS AABB hit + energy→shields mass→armor damage order.
 * Drives shipped nov_traffic_apply_hits / apply_hits_player.
 */
#include "nov_combat.h"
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

int main(void)
{
    nov_traffic t;
    nov_combat pc;
    nov_player_vitals vit;
    int hits;

    fails = 0;
    memset(&t, 0, sizeof(t));
    memset(&vit, 0, sizeof(vit));
    nov_combat_init(&pc);

    /* NPC at origin, radius 20 (AABB half-extent). */
    t.npcs[0].alive = 1;
    t.npcs[0].body.x = 0;
    t.npcs[0].body.y = 0;
    t.npcs[0].radius = 20.0f;
    t.npcs[0].shields = 50.0f;
    t.npcs[0].armor = 100.0f;
    t.npcs[0].max_armor = 100.0f;
    t.npcs[0].role = 0;
    snprintf(t.npcs[0].name, sizeof t.npcs[0].name, "target");

    /* Shot outside AABB corner: |dx|=25,|dy|=0 → miss (circle would hit if r=20? 25>20 miss both)
     * Corner: 15,15 max=15 <=20 hit AABB; circle r=20: dist=21.2 miss — distinguishes shapes.
     */
    pc.shots[0].alive = 1;
    pc.shots[0].team = NOV_TEAM_PLAYER;
    pc.shots[0].x = 15.0f;
    pc.shots[0].y = 15.0f;
    pc.shots[0].energy_damage = 10.0f;
    pc.shots[0].mass_damage = 5.0f;
    pc.shots[0].explode_type = -1;
    pc.shot_count = 1;

    hits = nov_traffic_apply_hits(&t, &pc, NULL);
    expect(hits == 1, "AABB corner (15,15) vs R=20 hits");
    expect(t.npcs[0].shields == 40.0f, "energy damages shields first");
    expect(t.npcs[0].armor == 95.0f, "mass damages armor");

    /* Reset and place shot outside AABB but inside circle: (19,19) max=19<=20 hit both.
     * (21,0): max=21 > 20 miss AABB; circle dist=21 > 20 miss.
     * (18,18): max=18 hit AABB; circle 25.5 > 20 miss circle — PE AABB hits, circle wouldn't.
     */
    t.npcs[0].shields = 50.0f;
    t.npcs[0].armor = 100.0f;
    t.npcs[0].alive = 1;
    pc.shots[0].alive = 1;
    pc.shots[0].x = 18.0f;
    pc.shots[0].y = 18.0f;
    pc.shots[0].energy_damage = 0.0f;
    pc.shots[0].mass_damage = 1.0f;
    hits = nov_traffic_apply_hits(&t, &pc, NULL);
    expect(hits == 1, "PE AABB hits at (18,18) R=20 (circle would miss)");
    expect(t.npcs[0].armor == 99.0f, "mass-only hit applied");

    /* Miss: (25,0) */
    t.npcs[0].armor = 100.0f;
    pc.shots[0].alive = 1;
    pc.shots[0].x = 25.0f;
    pc.shots[0].y = 0.0f;
    hits = nov_traffic_apply_hits(&t, &pc, NULL);
    expect(hits == 0, "outside AABB misses");
    expect(t.npcs[0].armor == 100.0f, "armor unchanged on miss");
    expect(pc.shots[0].alive == 1, "miss keeps shot alive");

    /* Player vitals hit path */
    vit.alive = 1;
    vit.radius = 20.0f;
    vit.shields = 30.0f;
    vit.armor = 80.0f;
    t.npcs[1].alive = 1;
    t.npcs[1].role = 0;
    nov_combat_init(&t.npcs[1].combat);
    t.npcs[1].combat.shots[0].alive = 1;
    t.npcs[1].combat.shots[0].team = NOV_TEAM_ENEMY;
    t.npcs[1].combat.shots[0].x = 10.0f;
    t.npcs[1].combat.shots[0].y = 10.0f;
    t.npcs[1].combat.shots[0].energy_damage = 5.0f;
    t.npcs[1].combat.shots[0].mass_damage = 2.0f;
    t.npcs[1].combat.shots[0].explode_type = -1;
    snprintf(t.npcs[1].name, sizeof t.npcs[1].name, "foe");

    (void)nov_traffic_apply_hits_player(&t, &vit, 0, 0, NULL, NULL, NULL);
    expect(vit.shields == 25.0f, "player energy→shields");
    expect(vit.armor == 78.0f, "player mass→armor");

    nov_combat_free(&pc);
    nov_combat_free(&t.npcs[1].combat);
    printf("\nhits fails: %d\n", fails);
    return fails ? 1 : 0;
}
