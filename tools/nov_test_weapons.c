/*
 * Weapon guidance modes and ammo semantics (Nova Bible wëap Guidance /
 * AmmoType, PE HandleShot dispatch). Drives shipped nov_weap.
 */
#include "nov_combat.h"
#include "nov_ship.h"
#include "nov_store.h"
#include "nov_rnd.h"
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

static void expect_near(float a, float b, float tol, const char *msg)
{
    float d = a - b;
    if (d < 0.0f) {
        d = -d;
    }
    if (d > tol) {
        printf("FAIL: %s (got %.2f want %.2f)\n", msg, (double)a, (double)b);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

static void mk(nov_weap *w, int guidance, int ammo)
{
    memset(w, 0, sizeof(*w));
    w->guidance = (nov_i16)guidance;
    w->ammo_type = (nov_i16)ammo;
    w->speed = 500;
    w->lifetime = 60;
}

static int rnd_zero(int n)
{
    (void)n;
    return 0;
}

/* Pinned engine RNG: every draw lands on its maximum. */
static int rnd_max(int n)
{
    return n > 0 ? n - 1 : 0;
}

static int r100_lo(void) { return 0; }
static int r100_hi(void) { return 99; }

int main(void)
{
    nov_weap w;
    fails = 0;

    /* Classification per Bible guidance table. */
    mk(&w, NOV_GUIDE_UNGUIDED, -1);
    expect(!nov_weap_is_beam(&w) && !nov_weap_is_turret(&w), "plain gun");
    expect(nov_weap_is_projectile(&w), "plain gun is a projectile");
    mk(&w, NOV_GUIDE_BEAM, -1);
    expect(nov_weap_is_beam(&w), "mode 0 is a beam");
    expect(!nov_weap_is_projectile(&w), "beams are not projectiles");
    mk(&w, NOV_GUIDE_TURRET_BEAM, -1);
    expect(nov_weap_is_beam(&w) && nov_weap_is_turret(&w),
           "mode 3 is a turreted beam");
    mk(&w, NOV_GUIDE_TURRET, -1);
    expect(nov_weap_is_turret(&w) && !nov_weap_is_beam(&w),
           "mode 4 is a projectile turret");
    mk(&w, NOV_GUIDE_HOMING, -1);
    expect(!nov_weap_is_turret(&w), "homing missiles are not turrets");
    mk(&w, NOV_GUIDE_PD_TURRET, -1);
    expect(nov_weap_is_point_defense(&w) && nov_weap_is_turret(&w),
           "mode 9 is point defence");
    mk(&w, NOV_GUIDE_PD_BEAM, -1);
    expect(nov_weap_is_point_defense(&w) && nov_weap_is_beam(&w),
           "mode 10 is a point-defence beam");
    mk(&w, NOV_GUIDE_FIGHTER_BAY, 140);
    expect(nov_weap_is_fighter_bay(&w), "mode 99 is a fighter bay");
    expect(!nov_weap_is_projectile(&w), "fighter bays are not projectiles");

    /* Full turrets bear on the target regardless of hull facing. */
    mk(&w, NOV_GUIDE_TURRET, -1);
    expect_near(nov_weap_aim_deg(&w, 0.0f, 90.0f, 1), 90.0f, 0.01f,
                "turret tracks a target abeam");
    expect_near(nov_weap_aim_deg(&w, 0.0f, 200.0f, 1), 200.0f, 0.01f,
                "turret tracks a target astern");
    expect_near(nov_weap_aim_deg(&w, 33.0f, 0.0f, 0), 33.0f, 0.01f,
                "turret with no target follows the hull");

    /* Front quadrant clamps to ±45° of the nose. */
    mk(&w, NOV_GUIDE_FRONT_TURRET, -1);
    expect_near(nov_weap_aim_deg(&w, 0.0f, 30.0f, 1), 30.0f, 0.01f,
                "front turret tracks inside its arc");
    expect_near(nov_weap_aim_deg(&w, 0.0f, 90.0f, 1), 45.0f, 0.01f,
                "front turret clamps to +45");
    expect_near(nov_weap_aim_deg(&w, 0.0f, 270.0f, 1), 315.0f, 0.01f,
                "front turret clamps to -45");
    expect_near(nov_weap_aim_deg(&w, 10.0f, 0.0f, 0), 10.0f, 0.01f,
                "front turret with no target fires ahead");

    /* Rear quadrant works off the tail. */
    mk(&w, NOV_GUIDE_REAR_TURRET, -1);
    expect_near(nov_weap_aim_deg(&w, 0.0f, 180.0f, 1), 180.0f, 0.01f,
                "rear turret tracks dead astern");
    expect_near(nov_weap_aim_deg(&w, 0.0f, 90.0f, 1), 135.0f, 0.01f,
                "rear turret clamps to 45 off the tail");
    expect_near(nov_weap_aim_deg(&w, 0.0f, 0.0f, 0), 180.0f, 0.01f,
                "rear turret with no target points astern");

    /* Non-turret modes ignore the target bearing. */
    mk(&w, NOV_GUIDE_ROCKET, -1);
    expect_near(nov_weap_aim_deg(&w, 77.0f, 200.0f, 1), 77.0f, 0.01f,
                "rockets fly straight ahead");
    mk(&w, NOV_GUIDE_BOMB, -1);
    expect_near(nov_weap_aim_deg(&w, 12.0f, 200.0f, 1), 12.0f, 0.01f,
                "bombs launch along the hull");
    expect(NOV_WEAP_BOMB_VEL_FRAC == 0.8f,
           "bombs inherit 80% of ship velocity");

    /* Ammo kinds (Bible AmmoType). */
    mk(&w, NOV_GUIDE_UNGUIDED, -1);
    expect(nov_weap_ammo_kind_of(&w) == NOV_AMMO_UNLIMITED,
           "AmmoType -1 is unlimited");
    expect(nov_weap_ammo_source(&w) == -1, "unlimited has no source weapon");
    mk(&w, NOV_GUIDE_HOMING, 3);
    expect(nov_weap_ammo_kind_of(&w) == NOV_AMMO_FROM_WEAPON,
           "AmmoType 3 draws from a weapon");
    expect(nov_weap_ammo_source(&w) == 131,
           "AmmoType 3 means weapon id 131 (Bible example)");
    mk(&w, NOV_GUIDE_HOMING, 255);
    expect(nov_weap_ammo_source(&w) == 383, "AmmoType 255 maps to id 383");
    mk(&w, NOV_GUIDE_UNGUIDED, -999);
    expect(nov_weap_ammo_kind_of(&w) == NOV_AMMO_SUICIDE,
           "AmmoType -999 destroys the ship");
    expect(nov_weap_ammo_fuel_tenths(&w) == 0, "suicide weapons burn no fuel");
    mk(&w, NOV_GUIDE_UNGUIDED, -1005);
    expect(nov_weap_ammo_kind_of(&w) == NOV_AMMO_FUEL,
           "AmmoType -1005 burns fuel");
    expect(nov_weap_ammo_fuel_tenths(&w) == 5,
           "-1005 is half a fuel unit per shot");
    mk(&w, NOV_GUIDE_UNGUIDED, -1010);
    expect(nov_weap_ammo_fuel_tenths(&w) == 10, "-1010 is one fuel unit");
    mk(&w, NOV_GUIDE_UNGUIDED, -1000);
    expect(nov_weap_ammo_kind_of(&w) == NOV_AMMO_FUEL,
           "-1000 is the start of the fuel range");
    expect(nov_weap_ammo_fuel_tenths(&w) == 0, "-1000 costs no fuel");

    /* NULL safety. */
    expect(nov_weap_ammo_kind_of(NULL) == NOV_AMMO_UNLIMITED,
           "NULL weapon is unlimited");
    expect(nov_weap_is_turret(NULL) == 0, "NULL is not a turret");
    expect_near(nov_weap_aim_deg(NULL, 5.0f, 90.0f, 1), 5.0f, 0.01f,
                "NULL weapon aims along the hull");

    /* Ammo enforcement in the combat pool. */
    {
        nov_combat c;
        nov_ship_class hull;
        nov_combat_init(&c);
        memset(&hull, 0, sizeof(hull));
        hull.weapons[0].weap_id = 200;
        hull.weapons[0].count = 1;
        c.weapons[0].loaded = 1;
        mk(&c.weapons[0].def, NOV_GUIDE_UNGUIDED, 5); /* draws from a weapon */
        c.weapons[0].ammo = -1;

        expect(nov_combat_get_ammo(&c, 0) == -1, "init leaves ammo unlimited");
        expect(nov_combat_slot_ready(&c, 0) == 1, "unlimited slot is ready");

        nov_combat_set_ammo(&c, 0, 2);
        expect(nov_combat_get_ammo(&c, 0) == 2, "stores can be set");
        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "armed slot fires");
        expect(nov_combat_get_ammo(&c, 0) == 1, "a volley spends one round");
        c.weapons[0].cooldown = 0.0f;
        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "second shot fires");
        expect(nov_combat_get_ammo(&c, 0) == 0, "stores now empty");
        c.weapons[0].cooldown = 0.0f;
        expect(nov_combat_slot_ready(&c, 0) == 0, "empty slot is not ready");
        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) == 0,
               "empty slot refuses to fire");

        /* Fuel-burning weapons report their cost instead of holding rounds. */
        mk(&c.weapons[0].def, NOV_GUIDE_UNGUIDED, -1005);
        c.weapons[0].ammo = -1;
        c.weapons[0].cooldown = 0.0f;
        expect(nov_combat_fuel_cost_tenths(&c, 0) == 5,
               "fuel weapon costs five tenths per shot");
        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "fuel weapon still fires");
        expect(nov_combat_get_ammo(&c, 0) == -1,
               "fuel weapons keep unlimited rounds");
        nov_combat_free(&c);
    }

    /*
     * Sensor interference (PE FUN_0041fd30): confusion is decided by
     * ONE roll per shot against the system's Interference — not
     * re-rolled every frame — and a confused shot swerves through the
     * sky rather than flying straight.
     */
    {
        nov_combat c;
        nov_ship_class hull;
        nov_shot *sh = NULL;
        int si;
        float h0;

        nov_rnd_set(rnd_max);
        nov_combat_init(&c);
        memset(&hull, 0, sizeof(hull));
        hull.weapons[0].weap_id = 210;
        hull.weapons[0].count = 1;
        c.weapons[0].loaded = 1;
        mk(&c.weapons[0].def, NOV_GUIDE_HOMING, -1);
        c.weapons[0].def.seeker = NOV_SEEK_CONFUSED_INTERF;
        c.weapons[0].def.turn_rate = 20; /* x 0.1 = 2 degrees a frame */
        c.weapons[0].ammo = -1;

        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "the seeker fires into the static");
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (c.shots[si].alive) {
                sh = &c.shots[si];
                break;
            }
        }
        expect(sh != NULL && sh->turn_deg == 2.0f,
               "the shot carries its weapon's turn rate");
        expect(nov_combat_apply_interference(&c, 50, r100_hi) == 0,
               "a roll of 99 shrugs off interference 50");
        expect(nov_combat_apply_interference(&c, 100, r100_lo) == 0 &&
                   sh != NULL && sh->seeking,
               "and the roll is taken once — static cannot re-ask");

        nov_combat_clear_shots(&c);
        c.weapons[0].cooldown = 0.0f;
        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "a second seeker follows");
        sh = NULL;
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (c.shots[si].alive) {
                sh = &c.shots[si];
                break;
            }
        }
        expect(nov_combat_apply_interference(&c, 50, r100_lo) == 1 &&
                   sh != NULL && sh->confused && !sh->seeking,
               "a roll under the interference confuses this one");

        /* The confused shot swerves: 2 degrees a frame, phase-flipped. */
        h0 = sh != NULL ? sh->heading_deg : 0.0f;
        nov_combat_step(&c, 1.0f / 30.0f);
        expect(sh != NULL &&
                   fabsf(sh->heading_deg - (h0 - 2.0f + 360.0f)) < 0.01f,
               "a confused seeker swerves rather than flying straight");
        nov_rnd_set(NULL);
        nov_combat_free(&c);
    }

    /*
     * Spawn stamps (PE FUN_0041fd30): one fixed jam draw per type,
     * rnd(JamVuln+1), and a random starting frame of 36 unless wëap
     * Flags 0x0004 pins it. Pinned RNG: rnd(n) answers n - 1.
     */
    {
        nov_combat c;
        nov_ship_class hull;
        int si;
        const nov_shot *shot = NULL;

        nov_rnd_set(rnd_max);
        nov_combat_init(&c);
        memset(&hull, 0, sizeof(hull));
        hull.weapons[0].weap_id = 200;
        hull.weapons[0].count = 1;
        c.weapons[0].loaded = 1;
        mk(&c.weapons[0].def, NOV_GUIDE_HOMING, -1);
        c.weapons[0].def.jam_vuln[0] = 60;
        c.weapons[0].def.jam_vuln[1] = 0;
        c.weapons[0].ammo = -1;

        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "the stamped shot fires");
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (c.shots[si].alive) {
                shot = &c.shots[si];
                break;
            }
        }
        expect(shot != NULL && shot->jam_draw[0] == 60,
               "the draw is rnd(JamVuln+1), here pinned to its max");
        expect(shot != NULL && shot->jam_draw[1] == 0,
               "an invulnerable type draws 0 without rolling");
        expect(shot != NULL && shot->frame == 35,
               "the sprite starts on a random frame of 36");

        nov_combat_clear_shots(&c);
        c.weapons[0].cooldown = 0.0f;
        c.weapons[0].def.flags |= NOV_WEAP_FLAG_ANIM_FIRST;
        expect(nov_combat_fire(&c, &hull, NULL, 0, 0, 0, 0, 0, 0,
                               NOV_TEAM_PLAYER) > 0,
               "and again with Flags 0x0004");
        shot = NULL;
        for (si = 0; si < NOV_MAX_SHOTS; si++) {
            if (c.shots[si].alive) {
                shot = &c.shots[si];
                break;
            }
        }
        expect(shot != NULL && shot->frame == 0,
               "Flags 0x0004 pins the start to frame 0");

        /*
         * The stamped draw is what jamming tests, every frame, with the
         * 0x8000 retarget rolled on top (PE FUN_00431530). Draw 60 v
         * strength 50: 100 - 60 < 50, jammed. rnd_max never rolls 0, so
         * the parent is safe; the lock is simply lost.
         */
        if (shot != NULL) {
            int jam[4] = {50, 0, 0, 0};
            nov_shot *ms = &c.shots[0];

            ms->seeker_flags = NOV_SEEK_ATTACK_PARENT;
            expect(nov_combat_apply_jamming(&c, jam, nov_rnd) == 1,
                   "draw 60 loses to strength 50");
            expect(!ms->seeking && ms->team == NOV_TEAM_PLAYER,
                   "it loses its lock; the 1-in-500 retarget missed");
        }
        nov_rnd_set(NULL);
        nov_combat_free(&c);
    }

    /* Bible ExitType (disk +0x58 → PE weap mem+0x6c, spawner 0041fd30). */
    {
        static nov_store st;
        nov_type tw;
        size_t i;
        int range_ok = 1;
        int seen_turret = 0;
        int classes[5];
        int distinct = 0;
        int k;
        memset(classes, 0, sizeof(classes));
        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type_parse("weap", &tw);
            for (i = 0; i < st.ref_count; i++) {
                const nov_res_ref *r = &st.refs[i];
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_weap scan_w;
                if (memcmp(r->type.bytes, tw.bytes, 4) != 0) {
                    continue;
                }
                d = nov_store_data(&st, r, &len);
                if (d == NULL ||
                    nov_weap_parse(&scan_w, r->id, r->name, d, len) != NOV_OK) {
                    continue;
                }
                if (scan_w.exit_type < -1 || scan_w.exit_type > 3) {
                    range_ok = 0;
                } else {
                    classes[scan_w.exit_type + 1]++;
                }
                if (strstr(scan_w.name, "Turret") != NULL) {
                    seen_turret++;
                }
            }
            for (k = 0; k < 5; k++) {
                if (classes[k] > 0) {
                    distinct++;
                }
            }
            expect(seen_turret > 0, "CE has turret weapons to check");
            expect(range_ok, "every CE ExitType is within -1..3");
            /*
             * Bible: the Gun/Turret/Guided/Beam names "are for
             * convenience only" — CE really does spread weapons across
             * all five values, so assert the spread, not a mapping.
             */
            expect(distinct == 5,
                   "CE uses all five ExitType values (-1..3)");
            nov_store_free(&st);
        }
    }

    /*
     * Which child inherits the parent's velocity: FUN_00420d30 compares
     * the child's guidance against 6 — the rockets — not 5, the bombs.
     * Synthetic store: parent 920 splits into rocket 921, parent 923
     * into bomb 922.
     */
    {
        static nov_u8 wb[4][0x46];
        static nov_u32 offs[5];
        static nov_u32 lens[5];
        static nov_store st;
        static struct nov_store_file sf;
        static nov_res_ref refs[4];
        static const nov_i16 ids[4] = {920, 921, 922, 923};
        nov_combat sc;
        nov_shot parent;
        nov_type t;
        int i2;
        const nov_shot *ch;

        memset(wb, 0, sizeof(wb));
        for (i2 = 0; i2 < 4; i2++) {
            wb[i2][3] = 30;                       /* lifetime */
            wb[i2][11] = 100;                     /* speed */
            wb[i2][0x41] = 0xff;                  /* sub_type -1... */
            wb[i2][0x40] = 0xff;
        }
        wb[0][9] = 0xff; wb[0][8] = 0xff;         /* 920 guidance -1 */
        wb[0][0x3f] = 1;                          /* one child */
        wb[0][0x40] = 0x03; wb[0][0x41] = 0x99;   /* -> 921 */
        wb[1][9] = 6;                             /* 921: rocket */
        wb[1][10] = 0x01; wb[1][11] = 0xf4;       /* speed 500 */
        wb[2][9] = 5;                             /* 922: bomb */
        wb[2][10] = 0x01; wb[2][11] = 0xf4;
        wb[3][9] = 0xff; wb[3][8] = 0xff;         /* 923 guidance -1 */
        wb[3][0x3f] = 1;
        wb[3][0x40] = 0x03; wb[3][0x41] = 0x9a;   /* -> 922 */

        sf.data = (nov_u8 *)wb;
        sf.size = sizeof(wb);
        sf.offsets = offs;
        sf.lengths = lens;
        sf.max_index = 4;
        st.files = &sf;
        st.file_count = 1;
        (void)nov_type_parse("weap", &t);
        for (i2 = 0; i2 < 4; i2++) {
            offs[i2 + 1] = (nov_u32)(i2 * 0x46);
            lens[i2 + 1] = 0x46;
            refs[i2].type = t;
            refs[i2].id = ids[i2];
            refs[i2].source = 0;
            refs[i2].rez_index = (nov_u32)(i2 + 1);
            refs[i2].length = 0x46;
        }
        st.refs = refs;
        st.ref_count = 4;

        nov_combat_init(&sc);
        memset(&parent, 0, sizeof(parent));
        parent.weap_id = 920;
        parent.vx = 10.0f;
        parent.vy = -20.0f;
        expect(nov_combat_split_shot(&sc, &st, &parent, 0) == 1,
               "the rocket child spawns");
        ch = &sc.shots[0];
        expect(ch->vx == 10.0f && ch->vy == -20.0f,
               "a Guidance-6 child inherits the parent's velocity");

        nov_combat_clear_shots(&sc);
        parent.weap_id = 923;
        expect(nov_combat_split_shot(&sc, &st, &parent, 0) == 1,
               "the bomb child spawns");
        ch = &sc.shots[0];
        expect(ch->vx != 10.0f || ch->vy != -20.0f,
               "a Guidance-5 child does NOT inherit — it flies its fan");
        nov_combat_free(&sc);
    }

    /*
     * Splitting, for real, against CE data. The heading maths below has
     * been right for a while; nothing ever called it, so no shot in the
     * game had ever split. The Polaron Multi-Torp. is the check: five
     * children at a 45-degree random spread, each of them wëap 148, the
     * Polaron Torpedo — which carries no submunitions of its own, so the
     * chain stops there.
     */
    {
        static nov_store st;

        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            static nov_combat sc;
            nov_shot parent;
            int made;
            int i;
            int alive = 0;

            nov_combat_init(&sc);
            memset(&parent, 0, sizeof parent);
            parent.weap_id = 182; /* Polaron Multi-Torp. */
            parent.team = NOV_TEAM_PLAYER;
            parent.x = 100.0f;
            parent.y = 200.0f;
            parent.heading_deg = 90.0f;

            made = nov_combat_split_shot(&sc, &st, &parent, 1);
            expect(made == 5, "a Multi-Torp. throws five children");
            for (i = 0; i < NOV_MAX_SHOTS; i++) {
                if (!sc.shots[i].alive) {
                    continue;
                }
                alive++;
                expect(sc.shots[i].weap_id == 148,
                       "and each is a Polaron Torpedo");
                expect(sc.shots[i].sub_depth == 1,
                       "one generation down from the parent");
                expect(sc.shots[i].x == 100.0f && sc.shots[i].y == 200.0f,
                       "starting where the parent died");
                expect(sc.shots[i].team == NOV_TEAM_PLAYER,
                       "on the side that fired it");
            }
            expect(alive == 5, "and they are all in the pool");

            /* And the chain stops: a Polaron Torpedo has no children. */
            {
                nov_shot child = sc.shots[0];
                static nov_combat c2;
                nov_combat_init(&c2);
                expect(nov_combat_split_shot(&c2, &st, &child, 1) == 0,
                       "and the torpedoes themselves do not split further");
                nov_combat_free(&c2);
            }

            /*
             * Nanites are the other shape: one child, SubTheta 0 so it
             * carries straight on, and SubLimit 0 — no ceiling at all,
             * which is what a designer means by a weapon that persists.
             */
            {
                nov_shot nano;
                static nov_combat c4;
                memset(&nano, 0, sizeof nano);
                nano.weap_id = 163;
                nano.heading_deg = 33.0f;
                nano.sub_depth = 99; /* deep, and still allowed */
                nov_combat_init(&c4);
                expect(nov_combat_split_shot(&c4, &st, &nano, 1) == 1,
                       "Nanites throw a single child");
                expect(c4.shots[0].heading_deg == 33.0f,
                       "straight on, because SubTheta is zero");
                expect(c4.shots[0].sub_depth == 100,
                       "and SubLimit 0 sets no ceiling on the chain");
                nov_combat_free(&c4);
            }

            /* An unarmed weapon has nothing to throw. */
            {
                nov_shot plain;
                static nov_combat c3;
                memset(&plain, 0, sizeof plain);
                plain.weap_id = 128; /* Light Blaster */
                nov_combat_init(&c3);
                expect(nov_combat_split_shot(&c3, &st, &plain, 1) == 0,
                       "a Light Blaster has no submunitions");
                nov_combat_free(&c3);
            }
            nov_combat_free(&sc);
            nov_store_free(&st);
        } else {
            printf("(skip CE split checks: EV Nova absent)\n");
        }
    }

    /*
     * Seeker is its own word at disk +0x1e, and Decay lives at +0x22.
     * They used to be neither read nor separated: the jam paths were
     * handed the wëap Flags word and tested Seeker bits against it. The
     * costs of that are named below.
     */
    {
        static nov_store st;

        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type wt;
            const nov_res_ref *ref;
            static nov_weap cw;
            const nov_u8 *blob;
            nov_u32 len = 0;

            (void)nov_type_parse("weap", &wt);

            /*
             * Radar Missile: Seeker 0x000a, Flags 0x8002. Reading Flags
             * as the seeker word set 0x8000 — "may attack parent ship if
             * jammed" — on a weapon whose real Seeker says nothing of the
             * kind. Every stock missile carries Flags 0x8000 (detonate at
             * end of lifespan), so every stock missile turned on the ship
             * that fired it the moment it was jammed.
             */
            ref = nov_store_find(&st, &wt, 135);
            if (ref != NULL &&
                (blob = nov_store_data(&st, ref, &len)) != NULL &&
                nov_weap_parse(&cw, 135, ref->name, blob, (size_t)len) ==
                    NOV_OK) {
                expect(cw.seeker == 0x000au,
                       "the Radar Missile's Seeker word is 0x000a");
                expect(cw.flags == 0x8002u,
                       "and its Flags word is a different number entirely");
                expect((cw.seeker & NOV_SEEK_ATTACK_PARENT) == 0u,
                       "a jammed Radar Missile does not come home for us");
                expect((cw.seeker & NOV_SEEK_CONFUSED_INTERF) != 0u,
                       "it is confused by sensor interference, though");
                expect(cw.decay == 0, "and it does not decay");
            }

            /*
             * Polaron Torpedo: Decay 30, so a point off both damage
             * figures every second of flight, over a 250-frame life.
             */
            ref = nov_store_find(&st, &wt, 148);
            if (ref != NULL &&
                (blob = nov_store_data(&st, ref, &len)) != NULL &&
                nov_weap_parse(&cw, 148, ref->name, blob, (size_t)len) ==
                    NOV_OK) {
                expect(cw.decay == 30, "the Polaron Torpedo decays at 30");
                expect(cw.seeker == 0x0001u,
                       "and passes over asteroids rather than being "
                       "decoyed by them");
            }

            /*
             * The loader's travel field (PE weap+0x5c) follows the
             * SubType chain: the Multi-Torp flies 20 x 13 = 260 px
             * itself, and its Polaron Torpedoes fly 250 x 13 = 3250 px
             * more, so anything ranging off this weapon sees 3510.
             */
            ref = nov_store_find(&st, &wt, 182);
            if (ref != NULL &&
                (blob = nov_store_data(&st, ref, &len)) != NULL &&
                nov_weap_parse(&cw, 182, ref->name, blob, (size_t)len) ==
                    NOV_OK) {
                expect(cw.travel_px == 260.0f,
                       "parsed alone, the Multi-Torp travels 260 px");
                expect(nov_weap_travel_px(&st, &cw) == 3510.0f,
                       "with the store, the whole chain is 3510 px");
            }
            /*
             * Durability, against the shipped data. It was read from disk
             * +0x5a, which is BurstCount: the two columns are disjoint
             * across all 81 CE weapons, +0x68 carrying it for the eight
             * guided munitions point defence shoots at and +0x5a for the
             * rapid-fire guns. Read the wrong one and every missile in
             * the game dies to the first PD hit while the chainguns are
             * the durable ones.
             */
            {
                struct {
                    nov_i16 id;
                    nov_i16 dur;
                    const char *what;
                } expect_dur[] = {
                    { 134, 4, "the IR Missile takes four PD hits" },
                    { 135, 8, "the Radar Missile takes eight" },
                    { 138, 55, "the Raven Rocket takes fifty-five" },
                    { 160, 25, "the EMP Torpedo takes twenty-five" },
                    { 141, 0, "the Polaron Cannon has none at all" },
                    { 155, 0, "and neither has the Hail Chaingun" }
                };
                size_t k;

                for (k = 0; k < sizeof(expect_dur) / sizeof(expect_dur[0]);
                     k++) {
                    ref = nov_store_find(&st, &wt, expect_dur[k].id);
                    if (ref == NULL ||
                        (blob = nov_store_data(&st, ref, &len)) == NULL ||
                        nov_weap_parse(&cw, expect_dur[k].id, ref->name, blob,
                                       (size_t)len) != NOV_OK) {
                        continue;
                    }
                    expect(cw.durability == expect_dur[k].dur,
                           expect_dur[k].what);
                }
            }
            nov_store_free(&st);
        } else {
            printf("(skip CE Seeker/Decay checks: EV Nova absent)\n");
        }
    }

    /*
     * What a shot takes off an asteroid. Two PE paths disagree about
     * which damage figure and both are the PE: a projectile subtracts
     * EnergyDamage (FUN_00436ff0's weapon record +4), a beam subtracts
     * MassDamage (FUN_0042f270's +2). Flags2 0x8000 multiplies whichever
     * applies by ten — the Bible calls it "x10 mass damage to
     * asteroids", which is the intent but not, on the projectile path,
     * the code. Eight CE weapons set it.
     */
    {
        expect(nov_weap_asteroid_damage(7, 3, 0u, 0) == 3,
               "a projectile takes its energy damage off the rock");
        expect(nov_weap_asteroid_damage(7, 3, 0u, 1) == 7,
               "a beam takes its mass damage");
        expect(nov_weap_asteroid_damage(7, 3, NOV_WEAP2_ASTEROID_X10, 0) ==
                   30,
               "and the flag is ten times whichever one applied");
        expect(nov_weap_asteroid_damage(7, 3, NOV_WEAP2_ASTEROID_X10, 1) ==
                   70,
               "on the beam path too");
        expect(nov_weap_asteroid_damage(-5, -5, 0u, 0) == 0,
               "negative damage does not repair asteroids");
    }

    /*
     * Decay, in flight. HandleShot 00435830 accumulates the frame delta
     * and fires when the accumulator is strictly greater than Decay, so
     * a period is Decay + 1 frames — 31 for the railguns' 30, not 30.
     */
    {
        expect(nov_weap_decay_loss(0, 10.0f) == 0, "Decay 0 is ignored");
        expect(nov_weap_decay_loss(-1, 10.0f) == 0, "and so is -1");
        expect(nov_weap_decay_loss(30, 0.0f) == 0,
               "nothing is lost at the muzzle");
        /* 30 frames is one second at the sim's 30 Hz; the period is 31. */
        expect(nov_weap_decay_loss(30, 1.0f) == 0,
               "and not at thirty frames, because the period is thirty-one");
        expect(nov_weap_decay_loss(30, 31.0f / 30.0f) == 1,
               "one point at thirty-one");
        expect(nov_weap_decay_loss(30, 62.0f / 30.0f) == 2,
               "two at sixty-two — periods, not fractions");
        expect(nov_weap_decay_loss(1, 1.0f) == 15,
               "a Decay of 1 sheds a point every other frame");
    }

    /*
     * Blast ionization falloff (PE FUN_0046f3f0). Radius 100, r2 = 10000.
     * Only ionization falls off — the mass and energy damage a blast
     * deals is flat inside the square box FUN_00437780 tests.
     */
    {
        expect(nov_weap_blast_ion(100, 0.0f, 100) == 100,
               "the centre of the blast takes all the charge");
        /* Half the radius is a QUARTER of the squared ratio, not half. */
        expect(nov_weap_blast_ion(100, 50.0f * 50.0f, 100) == 75,
               "half the radius still takes three quarters");
        expect(nov_weap_blast_ion(100, 70.0f * 70.0f, 100) == 51,
               "and seven tenths of it takes about half");
        /*
         * TRUNCATED, not rounded (PE 0046f467): 71/100 of the radius
         * scales to 49.59, and the PE awards 49, never 50.
         */
        expect(nov_weap_blast_ion(100, 71.0f * 71.0f, 100) == 49,
               "the fraction is dropped, not rounded up");
        expect(nov_weap_blast_ion(100, 100.0f * 100.0f, 100) == 0,
               "the rim takes nothing — the circle is open");
        expect(nov_weap_blast_ion(100, 101.0f * 101.0f, 100) == 0,
               "and beyond it, nothing");

        /*
         * The test is circular. A target at (90, 90) sits inside the
         * bounding box of a radius-100 blast but well outside the circle,
         * and used to take full damage from our box test.
         */
        expect(nov_weap_blast_ion(100, 90.0f * 90.0f + 90.0f * 90.0f,
                                  100) == 0,
               "a diagonal corner of the bounding box is outside the circle");

        expect(nov_weap_blast_ion(100, 10.0f, 0) == 0,
               "a weapon with no blast radius has no blast");
        expect(nov_weap_blast_ion(0, 0.0f, 100) == 0,
               "and no ionization stays no ionization");
    }

    /* Submunition heading math (PE FUN_00420d30). */
    {
        /*
         * Negative theta: an evenly spaced fan. -45 with five shots backs
         * up (45*4)/2 = 90 and steps 45, so from heading 100 the fan is
         * 10, 55, 100, 145, 190 — centred on the parent.
         */
        expect(nov_weap_sub_heading(100.0f, -45, 0, 5, NULL) == 10.0f,
               "the fan's first arm sits half the spread back");
        expect(nov_weap_sub_heading(100.0f, -45, 2, 5, NULL) == 100.0f,
               "the middle arm is the parent's own heading");
        expect(nov_weap_sub_heading(100.0f, -45, 4, 5, NULL) == 190.0f,
               "and the last sits half the spread forward");
        /*
         * An even count has no middle: the integer halving in
         * (spread*(count-1))/2 skews the fan one half-step clockwise,
         * exactly as the PE's arithmetic does.
         */
        expect(nov_weap_sub_heading(100.0f, -45, 0, 4, NULL) == 33.0f,
               "an even fan is off-centre by the integer halving");

        /* Positive theta: heading + theta - rnd(2*theta+1). */
        expect(nov_weap_sub_heading(100.0f, 45, 0, 5, rnd_zero) == 145.0f,
               "a roll of zero lands at +theta");
        expect(nov_weap_sub_heading(0.0f, 0, 3, 5, NULL) == 0.0f,
               "theta zero passes the heading through");
        /* The wrap is one add and one subtract, not fmod. */
        expect(nov_weap_sub_heading(350.0f, -45, 4, 5, NULL) == 80.0f,
               "the fan wraps past 360");
        expect(nov_weap_sub_heading(5.0f, -45, 0, 5, NULL) == 275.0f,
               "and below zero");
    }

    /* Submunition guards, and the fields against the shipped data. */
    {
        nov_weap sw;

        memset(&sw, 0, sizeof(sw));
        sw.sub_type = -1;
        expect(!nov_weap_sub_allowed(&sw, 0), "no SubType means no split");
        sw.sub_type = 148;
        sw.sub_count = 0;
        expect(!nov_weap_sub_allowed(&sw, 0), "no SubCount means no split");
        sw.sub_count = 5;
        expect(nov_weap_sub_allowed(&sw, 0), "count and type allow it");
        sw.sub_limit = 2;
        expect(nov_weap_sub_allowed(&sw, 1), "below the limit still splits");
        expect(!nov_weap_sub_allowed(&sw, 2), "at the limit it stops");
        sw.sub_limit = 0;
        expect(nov_weap_sub_allowed(&sw, 1000),
               "no limit never stops — which is how Nanites persist");
    }
    {
        static nov_store st;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type t;
            const nov_res_ref *r;
            const nov_u8 *d;
            nov_u32 len = 0;
            nov_weap mw;

            (void)nov_type_parse("weap", &t);
            /* The weapon the offsets were located from. */
            r = nov_store_find(&st, &t, 182);
            expect(r != NULL, "CE ships the Polaron Multi-Torp.");
            if (r != NULL) {
                d = nov_store_data(&st, r, &len);
                expect(d != NULL &&
                           nov_weap_parse(&mw, r->id, r->name, d,
                                          (size_t)len) == NOV_OK,
                       "and it parses");
                expect(mw.sub_count == 5 && mw.sub_type == 148,
                       "it splits into five Polaron Torpedoes");
                expect(mw.sub_theta == 45 && mw.sub_limit == 0,
                       "with a 45-degree random spread, uncapped");
                expect(nov_store_find(&st, &t, mw.sub_type) != NULL,
                       "and the submunition weapon exists");
            }
            nov_store_free(&st);
        } else {
            printf("(skip CE submunition checks: EV Nova absent)\n");
        }
    }

    /*
     * Turret blind spots (PE FUN_0046b360). The circle is cut into three
     * by the absolute angle between the hull's heading and the bearing
     * to the target: front under 46 degrees, sides under 136, rear at
     * 136 and beyond. Each sector has its own bit, and the weapon's
     * Flags and the hull's shïp Flags are ORed — either one blinds the
     * turret there.
     */
    {
        /* Nose up, target dead ahead. */
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_FRONT, 0u, 0.0f,
                                     0.0f) == 1,
               "a front-blind turret will not shoot straight ahead");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_FRONT, 0u, 0.0f,
                                     90.0f) == 0,
               "but it will shoot abeam");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_SIDES, 0u, 0.0f,
                                     90.0f) == 1,
               "and a side-blind one will not");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_REAR, 0u, 0.0f,
                                     180.0f) == 1,
               "a rear-blind turret will not shoot astern");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_REAR, 0u, 0.0f,
                                     -180.0f) == 1,
               "from either side of dead astern");

        /* The boundaries, which the PE puts at 46 and 136. */
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_FRONT, 0u, 0.0f,
                                     45.0f) == 1,
               "forty-five degrees is still the front sector");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_FRONT, 0u, 0.0f,
                                     46.0f) == 0,
               "and forty-six is not");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_SIDES, 0u, 0.0f,
                                     135.0f) == 1,
               "a hundred and thirty-five is still the side sector");
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_SIDES, 0u, 0.0f,
                                     136.0f) == 0,
               "and a hundred and thirty-six is the rear");

        /* The hull blinds the turret just as the weapon does. */
        expect(nov_weap_turret_blind(0u, NOV_SHIP_FLAG_BLIND_REAR, 0.0f,
                                     170.0f) == 1,
               "the hull's own blind spot refuses the shot too");
        expect(nov_weap_turret_blind(0u, 0u, 0.0f, 170.0f) == 0,
               "and with neither, nothing is refused");

        /* Bearings are relative to the hull, not to the world. */
        expect(nov_weap_turret_blind(NOV_WEAP_FLAG_BLIND_REAR, 0u, 90.0f,
                                     270.0f) == 1,
               "a turret pointing east is blind to the west");
    }

    /*
     * How much of a bank goes off on one pull, and what it costs.
     * FUN_0046f2c0 answers the first: without Flags 0x0040 exactly one
     * gun fires, with it the whole bank. FUN_00414550 answers the
     * second: a simultaneous bank waits the whole Reload, anything else
     * waits `fired * Reload / mounts`. The two together mean a stream
     * and a volley put out the same fire, arranged differently — and we
     * were firing the volley for everybody.
     */
    {
        nov_combat fc;
        nov_ship_class fs;
        float reload;

        memset(&fs, 0, sizeof fs);
        fs.weapons[0].weap_id = 1;
        fs.weapons[0].count = 3;
        fs.weapon_count = 1;

        nov_combat_init(&fc);
        fc.weapons[0].loaded = 1;
        fc.weapons[0].ammo = -1;
        fc.weapons[0].def.id = 1;
        fc.weapons[0].def.reload = 30; /* one second at 30 Hz */
        fc.weapons[0].def.lifetime = 30;
        fc.weapons[0].def.speed = 100;
        fc.weapons[0].def.guidance = -1;
        fc.weapons[0].def.exit_type = -1;
        reload = nov_weap_reload_s(&fc.weapons[0].def);

        expect(nov_combat_fire_aimed(&fc, &fs, NULL, 0, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, NOV_TEAM_PLAYER, 0.0f,
                                     0) == 1,
               "a bank of three fires one gun at a time");
        expect(fabsf(fc.weapons[0].cooldown - reload / 3.0f) < 0.0001f,
               "and reloads in a third of the time for it");

        /* Wound the clock forward and the next gun in the bank comes up. */
        nov_combat_step(&fc, 1.0f);
        expect(fc.weapons[0].mount_turn == 1,
               "the bank walks round its mounts");

        nov_combat_clear_shots(&fc);
        fc.weapons[0].cooldown = 0.0f;
        fc.weapons[0].def.flags = NOV_WEAP_FLAG_SIMULTANEOUS;
        expect(nov_combat_fire_aimed(&fc, &fs, NULL, 0, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, NOV_TEAM_PLAYER, 0.0f,
                                     0) == 3,
               "with Flags 0x0040 the whole bank goes at once");
        expect(fabsf(fc.weapons[0].cooldown - reload) < 0.0001f,
               "and pays the full reload for it");

        nov_combat_free(&fc);
    }

    /*
     * Next secondary weapon (PE 0044eab4). The W key cycles among the
     * weapons that sit on the second trigger — Flags 0x0002 — and only
     * those. The manual: "if you can't find it with the W key, then it's
     * safe to assume it's a primary weapon".
     */
    {
        nov_combat nc;
        int i;

        nov_combat_init(&nc);
        for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
            nc.weapons[i].loaded = 0;
            nc.weapons[i].def.flags = 0u;
        }
        nc.primary = 0;
        nc.secondary = -1;

        /* A gun. Nothing on the second trigger yet. */
        nc.weapons[0].loaded = 1;
        expect(nov_combat_next_secondary(&nc) == -1,
               "a ship carrying only guns has no secondary");

        /* Another gun changes nothing — slot order is not the rule. */
        nc.weapons[1].loaded = 1;
        expect(nov_combat_next_secondary(&nc) == -1,
               "and a second gun is still not a secondary weapon");

        /* A launcher is. */
        nc.weapons[2].loaded = 1;
        nc.weapons[2].def.flags = NOV_WEAP_FLAG_SECOND_TRIG;
        expect(nov_combat_next_secondary(&nc) == 2,
               "the one second-trigger weapon becomes the secondary");
        expect(nov_combat_next_secondary(&nc) == 2,
               "with only one, cycling reports the same slot");

        /* Two launchers rotate between themselves. */
        nc.weapons[3].loaded = 1;
        nc.weapons[3].def.flags = NOV_WEAP_FLAG_SECOND_TRIG;
        expect(nov_combat_next_secondary(&nc) == 3, "cycles on to the next");
        expect(nov_combat_next_secondary(&nc) == 2, "and wraps back");
        expect(nc.primary == 0, "the guns are never offered");

        /*
         * PE 0044ebea: Guidance must be below 9 — or exactly 99 — so
         * point defence never lands on the W key even with the
         * secondary bit set.
         */
        nc.weapons[4].loaded = 1;
        nc.weapons[4].def.flags = NOV_WEAP_FLAG_SECOND_TRIG;
        nc.weapons[4].def.guidance = NOV_GUIDE_PD_TURRET;
        expect(nov_combat_next_secondary(&nc) == 3 &&
                   nov_combat_next_secondary(&nc) == 2,
               "a PD turret with the secondary bit is never offered");
        nc.weapons[4].def.guidance = NOV_GUIDE_PD_BEAM;
        expect(nov_combat_next_secondary(&nc) == 3 &&
                   nov_combat_next_secondary(&nc) == 2,
               "nor is a PD beam");
        nc.weapons[4].def.guidance = NOV_GUIDE_FIGHTER_BAY;
        nc.secondary = 3;
        expect(nov_combat_next_secondary(&nc) == 4,
               "guidance 99, the fighter bays, is the one exception");

        /*
         * PE 0044ec2b: a Flags2 0x0800 weapon is offered only while the
         * fire predicate would let it shoot.
         */
        nc.weapons[5].loaded = 1;
        nc.weapons[5].def.flags = NOV_WEAP_FLAG_SECOND_TRIG;
        nc.weapons[5].def.flags2 = NOV_WEAP2_SELECT_FIREABLE;
        nc.weapons[5].ammo = 0;
        nc.secondary = 4;
        expect(nov_combat_next_secondary(&nc) == 2,
               "an empty launcher so flagged drops off the W key");
        nc.weapons[5].ammo = 3;
        nc.secondary = 4;
        expect(nov_combat_next_secondary(&nc) == 5,
               "and comes back once it has rounds again");
        nc.cloaked = 1;
        nc.secondary = 4;
        expect(nov_combat_next_secondary(&nc) == 2,
               "cloaked, the same weapon cannot fire and is skipped");
        nc.weapons[5].def.flags2 |= NOV_WEAP2_FIRE_CLOAKED;
        nc.secondary = 4;
        expect(nov_combat_next_secondary(&nc) == 5,
               "unless it is marked fireable while cloaked");
        nc.cloaked = 0;

        expect(nov_combat_next_secondary(NULL) == -1, "NULL is safe");
        nov_combat_free(&nc);
    }

    printf("\nnov_test_weapons: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
