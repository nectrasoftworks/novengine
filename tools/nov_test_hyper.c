/*
 * Hyperspace jump: jump speed, the stretch ramp, departure length and
 * arrival placement. All of it lives in PE FUN_0044aa70; see
 * docs/re/hyperspace.md for the address-level derivation.
 */
#include "nov_hyper.h"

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

static int close_to(float a, float b, float tol)
{
    return fabsf(a - b) <= tol;
}

int main(void)
{
    /* Jump speed is the flag base times 1.3 — 70/100/130/160 %, not the
     * Bible's 75/125/150 %. */
    {
        expect(close_to(nov_hyper_jump_speed(0), 1.30f, 0.001f),
               "default jump speed 1.30");
        expect(close_to(nov_hyper_jump_speed(NOV_SHIP_FLAG_JUMP_SLOW), 0.91f,
                        0.001f),
               "slow jump speed 0.91");
        expect(close_to(nov_hyper_jump_speed(NOV_SHIP_FLAG_JUMP_SEMI), 1.69f,
                        0.001f),
               "semi-fast jump speed 1.69");
        expect(close_to(nov_hyper_jump_speed(NOV_SHIP_FLAG_JUMP_FAST), 2.08f,
                        0.001f),
               "fast jump speed 2.08");
    }

    /* Fast jumping comes from either the hull flag or the outfit. */
    {
        expect(nov_hyper_has_fast_jump(NOV_SHIP_FLAG2_FAST_JUMP, 0) == 1,
               "shïp Flags2 0x0020 gives fast jumping");
        expect(nov_hyper_has_fast_jump(0, 1) == 1,
               "the fast-jump outfit gives fast jumping");
        expect(nov_hyper_has_fast_jump(0, 0) == 0, "otherwise it does not");
    }

    /* No-jump zone: 1000 px from the system centre, plus outfit bonus. */
    {
        expect(nov_hyper_clear_of_center(1200.0f, 0.0f, 0.0f, 1) == 1,
               "1200 px out is clear of the 1000 px zone");
        expect(nov_hyper_clear_of_center(900.0f, 0.0f, 0.0f, 1) == 0,
               "900 px out is still inside it");
        expect(nov_hyper_clear_of_center(1200.0f, 0.0f, 500.0f, 1) == 0,
               "a ModType 23 outfit widens the zone");
        expect(nov_hyper_clear_of_center(0.0f, 0.0f, 0.0f, 0) == 1,
               "a system of only gates and wormholes has no zone");
    }

    /*
     * The no-jump zone is measured to the SYSTEM CENTRE, not to the
     * individual planets, even though the PE walks the stellar list to
     * decide whether the rule applies at all.
     */
    {
        /* 1000 px is the standard radius, so 1000 exactly is still inside. */
        expect(nov_hyper_clear_of_center(1000.0f, 0.0f, 0.0f, 1) == 0,
               "exactly at the radius is not yet clear");
        expect(nov_hyper_clear_of_center(1001.0f, 0.0f, 0.0f, 1) == 1,
               "one pixel past it is");
        /* Diagonal distance counts, not per-axis. */
        expect(nov_hyper_clear_of_center(800.0f, 800.0f, 0.0f, 1) == 1,
               "the zone is a circle, not a box");
        expect(nov_hyper_clear_of_center(700.0f, 700.0f, 0.0f, 1) == 0,
               "and 990 px diagonal is still inside it");
        /* A ModType 23 outfit can shrink the zone as well as widen it. */
        expect(nov_hyper_clear_of_center(600.0f, 0.0f, -500.0f, 1) == 1,
               "a negative ModType 23 shrinks the no-jump zone");
        expect(nov_hyper_clear_of_center(10.0f, 0.0f, -5000.0f, 1) == 1,
               "a radius driven below zero is floored, not wrapped");
    }

    /*
     * The stretch ramp: zero until the onset, then linear, saturating at
     * 50 px/frame. Default ship + snd 128 starts near tick 75 and saturates
     * near tick 215.
     */
    {
        float s = nov_hyper_jump_speed(0);

        expect(nov_hyper_advance(0.0f, s, 0) == 0.0f,
               "nothing moves at the instant the jump starts");
        expect(nov_hyper_advance(60.0f, s, 0) == 0.0f,
               "still nothing at 60 ticks");
        expect(nov_hyper_advance(80.0f, s, 0) > 0.0f,
               "the ramp has begun by 80 ticks");
        expect(close_to(nov_hyper_advance(215.0f, s, 0),
                        NOV_HYPER_MAX_ADVANCE, 1.0f),
               "saturated near 215 ticks");
        expect(nov_hyper_advance(1000.0f, s, 0) == NOV_HYPER_MAX_ADVANCE,
               "the advance never exceeds 50 px/frame");

        /* Onset: T crosses zero at 0.35 * X * L / s^2. */
        {
            float onset = 0.35f * 1.0f * NOV_HYPER_SND_UP_TICKS / (s * s);
            expect(close_to(onset, 72.5f, 2.0f),
                   "default-ship onset is about 72 ticks");
            expect(nov_hyper_advance(onset - 2.0f, s, 0) == 0.0f &&
                       nov_hyper_advance(onset + 2.0f, s, 0) > 0.0f,
                   "the ramp crosses zero at the computed onset");
        }
    }

    /*
     * Departure length is the cached warp-up length over the jump rate.
     * The cached length is 350 for BOTH entries: FUN_004b0740 seeds them
     * with 0x15e and only overwrites an entry when FUN_004fc570 parses
     * the sound, and that parser takes RIFF/AIFF/VOC/Ogg while every
     * shipped `snd ` is a Mac format-1 or -2 resource. So the numbers
     * once measured out of the sound data — 364 and 252 — answer a
     * question the original never asks.
     */
    {
        expect(close_to(nov_hyper_departure_ticks(nov_hyper_jump_speed(0), 0),
                        269.0f, 1.0f),
               "a default ship departs in about 269 ticks (4.5 s)");
        expect(close_to(nov_hyper_departure_ticks(
                            nov_hyper_jump_speed(NOV_SHIP_FLAG_JUMP_SLOW), 0),
                        384.6f, 1.0f),
               "a slow ship takes about 385 ticks (6.4 s)");
        expect(close_to(nov_hyper_departure_ticks(
                            nov_hyper_jump_speed(NOV_SHIP_FLAG_JUMP_FAST), 0),
                        168.3f, 1.0f),
               "a fast ship takes about 168 ticks (2.8 s)");
        expect(nov_hyper_departure_ticks(nov_hyper_jump_speed(0), 1) ==
                   nov_hyper_departure_ticks(nov_hyper_jump_speed(0), 0),
               "and the x2 warp-up is the same length, both entries being 350");
    }

    /*
     * The departure flash level (PE 004505e0): the raw line T * 0.3 - 15
     * over the UNCLAMPED advance, stored only once the advance is
     * positive. It crosses zero exactly where the visible stretch
     * saturates (T = 50) and peaks at 15 - 10.5 * X / s when the
     * watchdog ends the departure.
     */
    {
        float s = nov_hyper_jump_speed(0); /* 1.3 */
        float lvl = 123.0f;

        /* Before the onset (T <= 0) nothing is stored — PE 0044cf2e. */
        expect(nov_hyper_flash_level(0.0f, s, 0, &lvl) == 0 && lvl == 123.0f,
               "no flash level is stored at the instant the jump starts");
        expect(nov_hyper_flash_level(60.0f, s, 0, &lvl) == 0,
               "nor during the lead-in");

        /* Once T > 0 the raw line is stored, negative at first. */
        expect(nov_hyper_flash_level(100.0f, s, 0, &lvl) == 1 && lvl < 0.0f,
               "the stored level starts negative (clamped to 0 by the "
               "per-frame fold)");

        /*
         * The zero crossing sits at T = 50 = NOV_HYPER_FLASH_BIAS /
         * NOV_HYPER_FLASH_SCALE: ticks = (50 + 35/s) * L/100 / s ≈ 207
         * for a stock hull — the moment the advance saturates.
         */
        {
            float cross = (NOV_HYPER_FLASH_BIAS / NOV_HYPER_FLASH_SCALE +
                           NOV_HYPER_ONSET / s) *
                          (NOV_HYPER_SND_UP_TICKS * 0.01f) / s;

            expect(close_to(cross, 207.1f, 1.0f),
                   "default-ship level crosses zero near tick 207");
            expect(nov_hyper_flash_level(cross, s, 0, &lvl) == 1 &&
                       close_to(lvl, 0.0f, 0.05f),
                   "the level is zero at the crossing");
            expect(close_to(nov_hyper_advance(cross, s, 0),
                            NOV_HYPER_MAX_ADVANCE, 0.05f),
                   "which is exactly where the advance saturates at 50");
        }

        /* Peak at the watchdog: 15 - 10.5 / s. */
        expect(nov_hyper_flash_level(nov_hyper_departure_ticks(s, 0), s, 0,
                                     &lvl) == 1 &&
                   close_to(lvl, 15.0f - 10.5f / s, 0.05f),
               "a stock hull departs at level ~6.9");
        {
            float sf = nov_hyper_jump_speed(NOV_SHIP_FLAG_JUMP_FAST);

            expect(nov_hyper_flash_level(nov_hyper_departure_ticks(sf, 0),
                                         sf, 0, &lvl) == 1 &&
                       close_to(lvl, 15.0f - 10.5f / sf, 0.05f),
                   "a fast hull departs at level ~10");
        }

        /* The x2 warp-up pushes the onset out by 1.5x, lowering the level. */
        {
            float a = 0.0f;
            float b = 0.0f;

            expect(nov_hyper_flash_level(220.0f, s, 0, &a) == 1 &&
                       nov_hyper_flash_level(220.0f, s, 1, &b) == 1 && b < a,
                   "the x2 selector lowers the level at the same tick");
        }

        /* Guards. */
        expect(nov_hyper_flash_level(300.0f, s, 0, NULL) == 0,
               "a NULL out pointer stores nothing");
    }

    /* A moving ship brakes first; a stopped or fast-jumping one does not. */
    {
        nov_hyper h;

        nov_hyper_init(&h);
        nov_hyper_begin(&h, 130, 0, 1);
        expect(h.phase == 1.0f, "a moving ship enters the brake phase");

        nov_hyper_begin(&h, 130, 0, 0);
        expect(h.phase == 2.0f, "a stopped ship jumps straight away");

        nov_hyper_begin(&h, 130, 1, 1);
        expect(h.phase == 2.0f, "fast jumping skips the brake phase");
    }

    /*
     * A full departure with realistic Shuttle-class numbers: max speed
     * 90 px/s, accel 27 px/s^2, turn 90 deg/s. The ship steers itself to
     * the destination heading once braking is done — the PE writes that
     * target every phase 2 frame and turns under override, with player
     * input locked out.
     */
    {
        nov_hyper h;
        nov_body b;
        float dt = 1.0f / 30.0f;
        int frames;
        int saw_align = 0;
        int saw_jump = 0;
        nov_hyper_status st = NOV_HYPER_IDLE;
        float dest_head = 0.0f;

        memset(&b, 0, sizeof(b));
        b.vx = 90.0f;
        b.heading_deg = 0.0f;
        nov_hyper_init(&h);
        nov_hyper_begin(&h, 130, 0, 1);
        for (frames = 0; frames < 2000; frames++) {
            st = nov_hyper_step(&h, &b, dt, dest_head, nov_hyper_jump_speed(0),
                                90.0f, 27.0f, 90.0f, 0);
            if (st == NOV_HYPER_ALIGNING) {
                saw_align = 1;
            }
            if (st == NOV_HYPER_JUMPING) {
                saw_jump = 1;
            }
            if (st == NOV_HYPER_ARRIVED) {
                break;
            }
        }
        expect(saw_align && saw_jump, "the jump passes through both phases");
        expect(st == NOV_HYPER_ARRIVED, "the jump completes");
        expect(frames > 140 && frames < 600,
               "a default-ship departure runs a few seconds, not instantly");
        /*
         * dest_head 0 is straight up, so the stretch drives -y. The doc's
         * figure for a default ship is about 3400 px.
         */
        expect(b.y < -2500.0f && b.y > -4500.0f,
               "the stretch covers roughly 3400 px");
    }

    /* Braking alone does not move the ship: the stretch is position-driven. */
    {
        nov_hyper h;
        nov_body b;
        float dt = 1.0f / 30.0f;
        int i;

        memset(&b, 0, sizeof(b));
        b.vx = 90.0f;
        nov_hyper_init(&h);
        nov_hyper_begin(&h, 130, 0, 1);
        for (i = 0; i < 10; i++) {
            (void)nov_hyper_step(&h, &b, dt, 0.0f, nov_hyper_jump_speed(0),
                                 90.0f, 27.0f, 90.0f, 0);
        }
        expect(b.x == 0.0f && b.y == 0.0f,
               "the module never integrates velocity; that is the caller's job");
        expect(fabsf(b.vx) < 90.0f, "braking is bleeding off speed");
    }

    /* A ship pointing the wrong way turns itself around before stretching. */
    {
        nov_hyper h;
        nov_body b;
        float dt = 1.0f / 30.0f;
        int i;
        int moved_early = 0;

        memset(&b, 0, sizeof(b));
        b.heading_deg = 180.0f; /* dead astern of the destination */
        nov_hyper_init(&h);
        nov_hyper_begin(&h, 130, 1, 0);
        /* 3 deg/frame, so a 180 degree flip needs about 60 frames. */
        for (i = 0; i < 45; i++) {
            (void)nov_hyper_step(&h, &b, dt, 0.0f, nov_hyper_jump_speed(0),
                                 90.0f, 27.0f, 90.0f, 1);
            if (b.x != 0.0f || b.y != 0.0f) {
                moved_early = 1;
            }
        }
        for (i = 0; i < 40; i++) {
            (void)nov_hyper_step(&h, &b, dt, 0.0f, nov_hyper_jump_speed(0),
                                 90.0f, 27.0f, 90.0f, 1);
        }
        expect(!moved_early,
               "no stretch while the nose is outside the 30 degree slack");
        expect(fabsf(b.heading_deg - 0.0f) < 5.0f ||
                   fabsf(b.heading_deg - 360.0f) < 5.0f,
               "the ship turns itself onto the destination heading");
        expect(h.x2 == 0, "and the x2 warp-up clears once it is aligned");
    }

    /*
     * The x2 selector drives more than the sound: PE doubles the star
     * scroll delta while it is set (GameLoop 00417aa3, _DAT_005751f8 = 2).
     */
    {
        nov_hyper h;
        nov_body b;
        float dt = 1.0f / 30.0f;
        int i;

        memset(&b, 0, sizeof(b));
        b.heading_deg = 180.0f;
        nov_hyper_init(&h);
        nov_hyper_begin(&h, 130, 1, 0);
        (void)nov_hyper_step(&h, &b, dt, 0.0f, nov_hyper_jump_speed(0), 90.0f,
                             27.0f, 90.0f, 1);
        expect(h.x2 == 1,
               "a departure still swinging round selects the x2 warp");
        for (i = 0; i < 80; i++) {
            (void)nov_hyper_step(&h, &b, dt, 0.0f, nov_hyper_jump_speed(0),
                                 90.0f, 27.0f, 90.0f, 1);
        }
        expect(h.x2 == 0, "and clears it once aligned");
    }

    /* Arrival geometry. */
    {
        nov_body b;

        memset(&b, 0, sizeof(b));
        b.heading_deg = 90.0f;
        /* Destination is due east on the map, so A = 90 and H = 270:
         * the player appears 1350 px WEST of centre, facing east. */
        nov_hyper_arrive(&b, 0.0f, 0.0f, 10.0f, 0.0f, 300.0f, 0.0f, 0.0f);
        expect(close_to(b.x, -NOV_HYPER_ARRIVE_DIST, 1.0f) &&
                   close_to(b.y, 0.0f, 1.0f),
               "arrival is 1350 px on the near side of the destination");
        expect(b.heading_deg == 90.0f, "arrival leaves the heading alone");
        expect(close_to(sqrtf(b.vx * b.vx + b.vy * b.vy), 300.0f, 1.0f),
               "arrival velocity is exactly max speed");
        expect(b.vx > 0.0f,
               "and it points along the heading, into the system");

        /* Same again from the other direction. */
        memset(&b, 0, sizeof(b));
        b.heading_deg = 0.0f;
        nov_hyper_arrive(&b, 0.0f, 10.0f, 0.0f, 0.0f, 100.0f, 500.0f, 500.0f);
        expect(close_to(b.x, 500.0f, 1.0f) &&
                   close_to(b.y, 500.0f + NOV_HYPER_ARRIVE_DIST, 1.0f),
               "arrival is measured from the system origin");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
