/*
 * PE HandleShot-style ABS AABB hit + energy→shields mass→armor damage order.
 * Drives shipped nov_traffic_apply_hits / apply_hits_player.
 */
#include "nov_combat.h"
#include "nov_traffic.h"
#include "nov_weap.h"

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

    hits = nov_traffic_apply_hits(&t, &pc, NULL, NULL, 0.0f, 0.0f);
    expect(hits == 1, "AABB corner (15,15) vs R=20 hits");
    expect(t.npcs[0].shields == 40.0f, "energy damages shields first");
    /* PE 004192d0: mass damage blocked until shields <= 0. */
    expect(t.npcs[0].armor == 100.0f, "mass blocked while shields up");

    /* Reset and place shot outside AABB but inside circle: (19,19) max=19<=20 hit both.
     * (21,0): max=21 > 20 miss AABB; circle dist=21 > 20 miss.
     * (18,18): max=18 hit AABB; circle 25.5 > 20 miss circle — PE AABB hits, circle wouldn't.
     */
    t.npcs[0].shields = 0.0f; /* down: mass reaches armor (PE) */
    t.npcs[0].max_shields = 50.0f;
    t.npcs[0].armor = 100.0f;
    t.npcs[0].alive = 1;
    pc.shots[0].alive = 1;
    pc.shots[0].x = 18.0f;
    pc.shots[0].y = 18.0f;
    pc.shots[0].energy_damage = 0.0f;
    pc.shots[0].mass_damage = 1.0f;
    hits = nov_traffic_apply_hits(&t, &pc, NULL, NULL, 0.0f, 0.0f);
    expect(hits == 1, "PE AABB hits at (18,18) R=20 (circle would miss)");
    expect(t.npcs[0].armor == 99.0f, "mass hits armor once shields down");

    /* PE shield floor: -max_shields * 0.1; and pass-through flag 0x20. */
    t.npcs[0].shields = 3.0f;
    t.npcs[0].armor = 99.0f;
    t.npcs[0].alive = 1;
    pc.shots[0].alive = 1;
    pc.shots[0].x = 0.0f;
    pc.shots[0].y = 0.0f;
    pc.shots[0].energy_damage = 40.0f;
    pc.shots[0].mass_damage = 0.0f;
    hits = nov_traffic_apply_hits(&t, &pc, NULL, NULL, 0.0f, 0.0f);
    expect(hits == 1, "overkill energy hit lands");
    expect(t.npcs[0].shields == -5.0f,
           "shields floor at -max*0.1 (PE _DAT_00575208)");
    expect(t.npcs[0].armor == 99.0f, "energy never damages armor (PE)");

    t.npcs[0].shields = 50.0f;
    t.npcs[0].armor = 99.0f;
    t.npcs[0].alive = 1;
    pc.shots[0].alive = 1;
    pc.shots[0].x = 0.0f;
    pc.shots[0].y = 0.0f;
    pc.shots[0].energy_damage = 10.0f;
    pc.shots[0].mass_damage = 4.0f;
    pc.shots[0].shield_pierce = 1; /* weap flag 0x20 */
    hits = nov_traffic_apply_hits(&t, &pc, NULL, NULL, 0.0f, 0.0f);
    expect(hits == 1, "pierce hit lands");
    expect(t.npcs[0].armor == 95.0f, "flag 0x20 mass passes through shields");
    expect(t.npcs[0].shields == 50.0f, "flag 0x20 skips shields entirely");
    pc.shots[0].shield_pierce = 0;

    /* Miss: (25,0) */
    t.npcs[0].armor = 100.0f;
    pc.shots[0].alive = 1;
    pc.shots[0].x = 25.0f;
    pc.shots[0].y = 0.0f;
    hits = nov_traffic_apply_hits(&t, &pc, NULL, NULL, 0.0f, 0.0f);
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

    (void)nov_traffic_apply_hits_player(&t, &vit, 0, 0, NULL, NULL, 20.0f,
                                        0.0f, NULL);
    /* PE 004192d0: energy only hits shields; mass needs shields <= 0. */
    expect(vit.shields == 25.0f, "player energy→shields");
    expect(vit.armor == 80.0f, "mass blocked while shields up (PE)");

    /* PE knockback: Δv = Impact/Mass, then |v| clamped to the passed cap. */
    {
        float pvx = 0.0f;
        float pvy = 0.0f;
        float spd;
        t.npcs[1].combat.shots[0].alive = 1;
        t.npcs[1].combat.shots[0].x = 10.0f;
        t.npcs[1].combat.shots[0].y = 0.0f;
        t.npcs[1].combat.shots[0].impact = 400.0f; /* Δv = 400/20×30 = 600 */
        (void)nov_traffic_apply_hits_player(&t, &vit, 0, 0, &pvx, &pvy,
                                            20.0f, 50.0f, NULL);
        spd = (float)sqrt((double)(pvx * pvx + pvy * pvy));
        expect(spd > 49.9f && spd < 50.1f,
               "impact overshoot clamped to player cap (PE 004192d0)");
        expect(pvx < 0.0f, "impulse points shot→ship");
    }

    /* PE param_9: a boarding-intent shooter never kills — armor floors
     * at 1.0 (ApplyShotDamage capture clamp). */
    {
        vit.alive = 1;
        vit.shields = 0.0f;
        vit.armor = 5.0f;
        t.npcs[1].booty = 0x0001u; /* pirate: shoots to disable */
        t.npcs[1].combat.shots[0].alive = 1;
        t.npcs[1].combat.shots[0].x = 10.0f;
        t.npcs[1].combat.shots[0].y = 10.0f;
        t.npcs[1].combat.shots[0].impact = 0;
        t.npcs[1].combat.shots[0].energy_damage = 0;
        t.npcs[1].combat.shots[0].mass_damage = 50;
        (void)nov_traffic_apply_hits_player(&t, &vit, 0, 0, NULL, NULL,
                                            20.0f, 0.0f, NULL);
        expect(vit.armor == 1.0f,
               "boarder's killing blow floors armor at 1.0 (PE param_9)");
        expect(vit.alive == 1, "player survives the capture attempt");
        t.npcs[1].booty = 0u;
        vit.armor = 80.0f;
        vit.shields = 30.0f;
    }

    /* Tractor (Impact < 0, CE weap 171): pulls; dead inside 50 px/axis. */
    {
        float pvx = 0.0f;
        float pvy = 0.0f;
        t.npcs[1].combat.shots[0].alive = 1;
        t.npcs[1].combat.shots[0].x = 60.0f;
        t.npcs[1].combat.shots[0].y = 60.0f;
        t.npcs[1].combat.shots[0].impact = -100.0f;
        vit.radius = 200.0f; /* let the distant shot connect */
        (void)nov_traffic_apply_hits_player(&t, &vit, 0, 0, &pvx, &pvy,
                                            20.0f, 0.0f, NULL);
        expect(pvx > 0.0f && pvy > 0.0f,
               "tractor pulls the ship toward the shot");
        pvx = 0.0f;
        pvy = 0.0f;
        t.npcs[1].combat.shots[0].alive = 1;
        t.npcs[1].combat.shots[0].x = 30.0f; /* inside 50 px dead zone */
        t.npcs[1].combat.shots[0].y = 90.0f;
        (void)nov_traffic_apply_hits_player(&t, &vit, 0, 0, &pvx, &pvy,
                                            20.0f, 0.0f, NULL);
        expect(pvx == 0.0f && pvy == 0.0f,
               "tractor dead zone (50 px per axis) leaves velocity alone");
        vit.radius = 20.0f;
    }

    nov_combat_free(&pc);
    nov_combat_free(&t.npcs[1].combat);
    /*
     * PE ApplyShotDamage 004192d0, verified line by line against the
     * decompile: energy hits shields only, armour waits for shields to
     * reach zero, shields sink to -max*0.1 (_DAT_00575208), the boarding
     * "no kill" flag floors armour at 1, and shield-pierce skips shields.
     */
    {
        float sh;
        float ar;

        sh = 100.0f; ar = 100.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 40, 40, 0, 0);
        expect(sh == 60.0f, "energy comes off the shields");
        expect(ar == 100.0f,
               "and armour is untouched while any shield remains");

        /* Exactly zero shields is already "depleted": armour takes it. */
        sh = 40.0f; ar = 100.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 40, 30, 0, 0);
        expect(sh == 0.0f && ar == 70.0f,
               "armour takes damage the moment shields reach zero");

        /* Shields sink below zero, floored at -max * 0.1. */
        sh = 0.0f; ar = 100.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 500, 0, 0, 0);
        expect(sh == -10.0f, "shields bottom out at -max * 0.1");

        /* A no-kill shooter leaves the target alive on 1 armour. */
        sh = 0.0f; ar = 20.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 0, 50, 0, 1);
        expect(ar == 1.0f, "a boarding shooter floors armour at 1");
        sh = 0.0f; ar = 20.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 0, 50, 0, 0);
        expect(ar <= 0.0f, "an ordinary shooter kills");

        /* no-kill does not resurrect something already dead. */
        sh = 0.0f; ar = 0.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 0, 50, 0, 1);
        expect(ar <= 0.0f, "no-kill does not revive a dead hull");

        /* Shield-pierce ignores shields entirely. */
        sh = 100.0f; ar = 100.0f;
        nov_damage_apply(&sh, &ar, 100.0f, 40, 30, 1, 0);
        expect(sh == 100.0f && ar == 70.0f,
               "a shield-piercing weapon bypasses shields");
    }

    /*
     * A blast catches more than the ship the shot landed on, and those
     * victims have to be able to die of it. Only the directly-hit NPC used
     * to get a death check, so anything killed by splash alone was clamped
     * to zero armour and stayed alive as an indestructible hulk that still
     * paid out boarding loot.
     */
    {
        nov_traffic bt;
        nov_combat bc;
        int i;

        memset(&bt, 0, sizeof(bt));
        nov_combat_init(&bc);

        for (i = 0; i < 2; i++) {
            bt.npcs[i].alive = 1;
            bt.npcs[i].body.x = (float)(i * 30);
            bt.npcs[i].body.y = 0.0f;
            bt.npcs[i].radius = 20.0f;
            bt.npcs[i].shields = 0.0f;
            bt.npcs[i].max_shields = 0.0f;
            bt.npcs[i].armor = 10.0f;
            bt.npcs[i].max_armor = 100.0f;
            bt.npcs[i].role = 0;
            bt.npcs[i].cls.strength = 5;
            snprintf(bt.npcs[i].name, sizeof bt.npcs[i].name, "blast%d", i);
        }

        /* Land on NPC 0; NPC 1 is 30 away, inside the 60-unit blast. */
        bc.shots[0].alive = 1;
        bc.shots[0].team = NOV_TEAM_PLAYER;
        bc.shots[0].x = 0.0f;
        bc.shots[0].y = 0.0f;
        bc.shots[0].energy_damage = 0.0f;
        bc.shots[0].mass_damage = 50.0f;
        bc.shots[0].blast_radius = 60;
        bc.shots[0].explode_type = -1;
        bc.shot_count = 1;

        (void)nov_traffic_apply_hits(&bt, &bc, NULL, NULL, 0.0f, 0.0f);
        expect(!bt.npcs[0].alive, "the ship the shot landed on dies");
        expect(!bt.npcs[1].alive, "and so does the one caught in the blast");
        expect(bt.kill_count == 2, "both count as kills");
        expect(bt.rating_points == 10, "and both add their Strength");

        /*
         * An escort is an ordinary entry in the PE's ship array
         * (FUN_00437780 skips only the victim, the dead, the
         * out-of-range and the flagged owner) — a wingman in the
         * radius takes the blast like anyone else.
         */
        memset(&bt, 0, sizeof(bt));
        bt.npcs[0].alive = 1;
        bt.npcs[0].armor = 10.0f;
        bt.npcs[0].max_armor = 100.0f;
        bt.npcs[0].radius = 20.0f;
        bt.npcs[0].cls.strength = 5;
        bt.npcs[1].alive = 1;
        bt.npcs[1].body.x = 30.0f;
        bt.npcs[1].armor = 100.0f;
        bt.npcs[1].max_armor = 100.0f;
        bt.npcs[1].radius = 5.0f;
        bt.npcs[1].role = 1; /* the player's wingman */
        nov_combat_init(&bc);
        bc.shots[0].alive = 1;
        bc.shots[0].team = NOV_TEAM_PLAYER;
        bc.shots[0].mass_damage = 40.0f;
        bc.shots[0].blast_radius = 60;
        bc.shots[0].explode_type = -1;
        bc.shot_count = 1;
        (void)nov_traffic_apply_hits(&bt, &bc, NULL, NULL, 0.0f, 0.0f);
        expect(bt.npcs[1].armor < 100.0f,
               "an escort in the radius takes the blast too");

        nov_combat_free(&bc);
        nov_traffic_free(&bt);
    }

    /*
     * A blast reaches back at the player, and only at the player. PE
     * FUN_00437780 skips the ship that fired unless that ship is entry 0
     * — the pilot — and the weapon lacks Flags 0x0100 "blast doesn't hurt
     * the player". Fifteen stock weapons lack it, every stock missile
     * among them, so hugging a target while firing an IR Missile costs
     * you armor.
     */
    {
        nov_traffic bt;
        nov_combat bc;
        nov_player_vitals pv;
        nov_ship_class bship;

        nov_traffic_init(&bt);
        nov_combat_init(&bc);
        memset(&bship, 0, sizeof bship);
        memset(&pv, 0, sizeof pv);
        pv.alive = 1;
        pv.shields = 0.0f;
        pv.max_shields = 50.0f;
        pv.armor = 100.0f;
        pv.max_armor = 100.0f;
        pv.ionize_max = 100;

        /* One bystander to take the direct hit, 200 away from us. */
        bt.npcs[0].alive = 1;
        bt.npcs[0].cls = bship;
        bt.npcs[0].body.x = 0.0f;
        bt.npcs[0].body.y = 0.0f;
        bt.npcs[0].radius = 20.0f;
        bt.npcs[0].armor = 1000.0f;
        bt.npcs[0].max_armor = 1000.0f;

        bc.shots[0].alive = 1;
        bc.shots[0].team = NOV_TEAM_PLAYER;
        bc.shots[0].x = 0.0f;
        bc.shots[0].y = 0.0f;
        bc.shots[0].mass_damage = 20.0f;
        bc.shots[0].blast_radius = 60;
        bc.shots[0].explode_type = -1;
        bc.shots[0].weap_flags = 0u;
        bc.shot_count = 1;

        /* 40 away on each axis: inside the square box the PE tests. */
        (void)nov_traffic_apply_hits(&bt, &bc, NULL, &pv, 40.0f, 40.0f);
        expect(pv.armor == 80.0f,
               "our own blast takes our armor when 0x0100 is clear");

        /* The same shot with the bit set leaves us alone. */
        pv.armor = 100.0f;
        bt.npcs[0].alive = 1;
        bc.shots[0].alive = 1;
        bc.shots[0].weap_flags = NOV_WEAP_FLAG_BLAST_SPARES_PLAYER;
        (void)nov_traffic_apply_hits(&bt, &bc, NULL, &pv, 40.0f, 40.0f);
        expect(pv.armor == 100.0f,
               "and spares us when the weapon carries it");

        /*
         * The damage inside the box is flat — no falloff. At 59 out on
         * one axis we are a hair inside a 60 blast and still take all of
         * it, which a radius-scaled curve would not give us.
         */
        pv.armor = 100.0f;
        bt.npcs[0].alive = 1;
        bc.shots[0].alive = 1;
        bc.shots[0].weap_flags = 0u;
        (void)nov_traffic_apply_hits(&bt, &bc, NULL, &pv, 59.0f, 0.0f);
        expect(pv.armor == 80.0f, "blast damage does not fall off");

        /* Past the box edge on one axis and it misses entirely. */
        pv.armor = 100.0f;
        bt.npcs[0].alive = 1;
        bc.shots[0].alive = 1;
        (void)nov_traffic_apply_hits(&bt, &bc, NULL, &pv, 61.0f, 0.0f);
        expect(pv.armor == 100.0f, "and stops dead at the edge of the box");

        nov_combat_free(&bc);
        nov_traffic_free(&bt);
    }

    /*
     * Bible wëap Flags2 0x1000, "weapon can disable but not destroy".
     * The PE marks the shot at spawn and hands the mark to
     * ApplyShotDamage as the same argument a boarding party's fire uses,
     * which floors the victim's armor at one. Four CE weapons carry it:
     * both Ion Cannons, a Fusion Pulse Turret and a Radar Missile. Every
     * one of them could kill.
     */
    {
        nov_traffic dt;
        nov_combat dc;
        nov_ship_class dship;

        nov_traffic_init(&dt);
        nov_combat_init(&dc);
        memset(&dship, 0, sizeof dship);

        dt.npcs[0].alive = 1;
        dt.npcs[0].cls = dship;
        dt.npcs[0].body.x = 0.0f;
        dt.npcs[0].body.y = 0.0f;
        dt.npcs[0].radius = 20.0f;
        dt.npcs[0].shields = 0.0f;
        dt.npcs[0].max_shields = 10.0f;
        dt.npcs[0].armor = 5.0f;
        dt.npcs[0].max_armor = 100.0f;

        dc.shots[0].alive = 1;
        dc.shots[0].team = NOV_TEAM_PLAYER;
        dc.shots[0].x = 0.0f;
        dc.shots[0].y = 0.0f;
        dc.shots[0].mass_damage = 500.0f;
        dc.shots[0].explode_type = -1;
        dc.shots[0].disable_only = 1;
        dc.shot_count = 1;

        (void)nov_traffic_apply_hits(&dt, &dc, NULL, NULL, 0.0f, 0.0f);
        expect(dt.npcs[0].armor == 1.0f,
               "an overkill hit from a disabling weapon stops at one armor");
        expect(dt.npcs[0].alive, "and leaves a hulk, not a wreck");

        /* The same shot without the mark goes straight through. */
        dt.npcs[0].alive = 1;
        dt.npcs[0].armor = 5.0f;
        dc.shots[0].alive = 1;
        dc.shots[0].disable_only = 0;
        (void)nov_traffic_apply_hits(&dt, &dc, NULL, NULL, 0.0f, 0.0f);
        expect(!dt.npcs[0].alive, "and without it, the same hit kills");

        nov_combat_free(&dc);
        nov_traffic_free(&dt);
    }

    /*
     * Flak. Bible wëap Flags 0x8000, "shot detonates at the end of its
     * lifespan": HandleShot 00435830 puts up the explosion and runs the
     * whole blast sweep where the shot died. Without the bit the shot
     * simply stops existing, however large its BlastRadius.
     */
    {
        nov_traffic bt;
        nov_combat bc;
        nov_ship_class bship;

        nov_traffic_init(&bt);
        nov_combat_init(&bc);
        memset(&bship, 0, sizeof bship);

        bt.npcs[0].alive = 1;
        bt.npcs[0].cls = bship;
        bt.npcs[0].body.x = 40.0f;
        bt.npcs[0].body.y = 0.0f;
        bt.npcs[0].radius = 5.0f;
        bt.npcs[0].armor = 100.0f;
        bt.npcs[0].max_armor = 100.0f;

        /* A shot that has just run out, sitting 40 away from the NPC. */
        bc.shots[0].alive = 1;
        bc.shots[0].team = NOV_TEAM_PLAYER;
        bc.shots[0].x = 0.0f;
        bc.shots[0].y = 0.0f;
        bc.shots[0].mass_damage = 25.0f;
        bc.shots[0].blast_radius = 60;
        bc.shots[0].explode_type = -1;
        bc.shots[0].expired = 1;
        bc.shot_count = 1;

        (void)nov_traffic_apply_hits(&bt, &bc, NULL, NULL, 0.0f, 0.0f);
        expect(bt.npcs[0].armor == 75.0f,
               "a flak burst catches what stands near where it died");
        expect(!bc.shots[0].alive, "and the shot is spent");

        /*
         * And the shot only reaches that state through the flag: a
         * plain shot with the same blast radius is cleared by the step
         * with nothing to show for it.
         */
        {
            nov_combat fpc;
            nov_combat_init(&fpc);
            fpc.shots[0].alive = 1;
            fpc.shots[0].team = NOV_TEAM_PLAYER;
            fpc.shots[0].blast_radius = 60;
            fpc.shots[0].life_left = 0.01f;
            fpc.shots[0].weap_flags = 0u;
            fpc.shot_count = 1;
            nov_combat_step(&fpc, 0.05f);
            expect(!fpc.shots[0].alive && !fpc.shots[0].expired,
                   "an ordinary shot just stops at the end of its life");

            fpc.shots[0].alive = 1;
            fpc.shots[0].life_left = 0.01f;
            fpc.shots[0].weap_flags = NOV_WEAP_FLAG_DETONATE_END;
            nov_combat_step(&fpc, 0.05f);
            expect(fpc.shots[0].alive && fpc.shots[0].expired,
                   "a flak shot is held over to be set off");

            /* And it is collected next step even if nobody used it. */
            nov_combat_step(&fpc, 0.05f);
            expect(!fpc.shots[0].alive,
                   "an unclaimed flak burst does not linger in the pool");
            nov_combat_free(&fpc);
        }

        nov_combat_free(&bc);
        nov_traffic_free(&bt);
    }

    /*
     * Negative Impact is a tractor (CE wëap 171, "Flower of Spring"). The
     * pull is exercised above; what was broken is upstream of it — the
     * fire path clamped Impact at zero, so no weapon could ever produce a
     * tractor shot and all of that handling was unreachable.
     */
    {
        nov_combat tc;
        nov_ship_class tship;
        int si;
        int found = 0;

        nov_combat_init(&tc);
        memset(&tship, 0, sizeof(tship));
        tship.weapon_count = 1;
        tship.weapons[0].weap_id = 171;
        tship.weapons[0].count = 1;

        tc.weapons[0].loaded = 1;
        tc.weapons[0].def.id = 171;
        tc.weapons[0].def.speed = 400;
        tc.weapons[0].def.reload = 5;
        tc.weapons[0].def.lifetime = 30;
        tc.weapons[0].def.guidance = -1;
        tc.weapons[0].def.ammo_type = -1;
        tc.weapons[0].ammo = -1;
        tc.weapons[0].def.impact = -100; /* the tractor */
        tc.weapons[0].cooldown = 0;

        (void)nov_combat_fire(&tc, &tship, NULL, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                              0.0f, NOV_TEAM_PLAYER);
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (tc.shots[si].alive) {
                found = 1;
                expect(tc.shots[si].impact < 0.0f,
                       "a fired tractor keeps its negative Impact");
                break;
            }
        }
        expect(found, "the tractor actually fired");

        nov_combat_free(&tc);
    }

    /*
     * ExplodeType decode (PE FUN_004211d0): a negative spawns NOTHING,
     * and the 1000 band is the base type plus a blast-radius-scaled
     * scatter — radius x 0.04 delayed type-1 booms and radius x 0.16
     * delayed type-0 booms around the main one.
     */
    {
        nov_traffic et;
        int i2;
        int live;

        memset(&et, 0, sizeof(et));
        (void)nov_traffic_spawn_explosion(&et, NULL, 0.0f, 0.0f, -1, 100);
        live = 0;
        for (i2 = 0; i2 < NOV_MAX_FX; i2++) {
            live += et.fx[i2].alive ? 1 : 0;
        }
        expect(live == 0, "a negative ExplodeType spawns nothing at all");

        (void)nov_traffic_spawn_explosion(&et, NULL, 0.0f, 0.0f, 500, 100);
        live = 0;
        for (i2 = 0; i2 < NOV_MAX_FX; i2++) {
            live += et.fx[i2].alive ? 1 : 0;
        }
        expect(live == 0, "and so does the dead band between 64 and 999");

        /* 1005 with radius 100: 4 + 16 scattered plus the main boom. */
        (void)nov_traffic_spawn_explosion(&et, NULL, 3.0f, 4.0f, 1005, 100);
        live = 0;
        for (i2 = 0; i2 < NOV_MAX_FX; i2++) {
            live += et.fx[i2].alive ? 1 : 0;
        }
        expect(live == 21, "type 1005 at radius 100 is 21 explosions");
        nov_traffic_free(&et);
    }

    printf("\nhits fails: %d\n", fails);
    return fails ? 1 : 0;
}
