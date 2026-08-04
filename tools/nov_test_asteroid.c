/*
 * Asteroids (PE spawn FUN_00421830, update FUN_00436910, table
 * DAT_005912d8). Gated on the system's Asteroids count and AstTypes mask.
 */
#include "nov_asteroid.h"
#include "nov_ship.h"
#include "nov_traffic.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

static int g_seq;
static int seq_rnd(int n)
{
    if (n <= 0) {
        return 0;
    }
    return (g_seq++) % n;
}

/*
 * A midpoint RNG cannot drive the type pick: PE rejection-samples
 * rand(16) against AstTypes, so a constant draw that misses the mask never
 * terminates. Cycle instead, which is what a real RNG does.
 */
/* Always the low end of a range, so a floor and a ceiling differ. */
static int zero_rnd(int n)
{
    (void)n;
    return 0;
}

static int mid_rnd(int n)
{
    if (n <= 0) {
        return 0;
    }
    if (n == NOV_ROID_MAX) {
        return (g_seq++) % n;
    }
    return n / 2;
}

static int live(const nov_asteroid_field *f)
{
    int i;
    int n = 0;

    for (i = 0; i < NOV_ROID_MAX; i++) {
        if (f->rock[i].active) {
            n++;
        }
    }
    return n;
}

/* A field with one usable type (bit 0) of the given strength and yield. */
static void setup(nov_asteroid_field *f, int want, int strength, int qty)
{
    nov_asteroid_field_init(f);
    f->want = want;
    f->ast_types = 0x0001u;
    f->have_type[0] = 1;
    f->types[0].strength = (nov_i16)strength;
    f->types[0].spin_rate = 100;
    f->types[0].yield_type = 4;
    f->types[0].yield_qty = (nov_i16)qty;
}

int main(void)
{
    /* röid record layout. */
    {
        nov_u8 b[8];
        nov_roid r;

        memset(b, 0, sizeof(b));
        b[0] = 0; b[1] = 175;   /* Strength */
        b[2] = 0; b[3] = 50;    /* SpinRate */
        b[4] = 0; b[5] = 4;     /* YieldType: commodity 4 */
        b[6] = 0; b[7] = 12;    /* YieldQty */
        expect(nov_roid_parse(&r, 130, "Metal Big", b, sizeof(b)) == NOV_OK,
               "röid record parses");
        expect(r.strength == 175 && r.spin_rate == 50, "strength and spin");
        expect(r.yield_type == 4 && r.yield_qty == 12, "yield type and qty");
        expect(nov_roid_parse(&r, 130, "x", b, 4) == NOV_ERR_FORMAT,
               "short röid blob rejected");
    }

    /* Spawning is gated on the count and the type mask. */
    {
        nov_asteroid_field f;

        setup(&f, 0, 100, 4);
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        expect(live(&f) == 0, "a system wanting none spawns none");

        setup(&f, 4, 100, 4);
        f.ast_types = 0;
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        expect(live(&f) == 0, "no AstTypes means no asteroids");

        /* Fills up to the system's count and stops. */
        setup(&f, 3, 100, 4);
        {
            int i;

            for (i = 0; i < 20; i++) {
                nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
            }
        }
        expect(live(&f) == 3, "the field fills to the system's count");
    }

    /* A type whose bit is set but whose röid is missing is never chosen. */
    {
        nov_asteroid_field f;

        setup(&f, 4, 100, 4);
        f.ast_types = 0x0002u; /* asks for type 1, which we did not load */
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        expect(live(&f) == 0, "a mask bit with no röid resource is skipped");
    }

    /* Seeding lands in a screen-sized box around the player. */
    {
        nov_asteroid_field f;

        setup(&f, 1, 100, 4);
        nov_asteroid_spawn(&f, 1000.0f, 2000.0f, 800, 600, mid_rnd, 0);
        expect(f.rock[0].active, "spawned");
        /* Box is (view_w + 128) wide, centred on the player. */
        expect(f.rock[0].x >= 1000.0f - 464.0f &&
                   f.rock[0].x <= 1000.0f + 464.0f,
               "x inside the widened box");
        expect(f.rock[0].y >= 2000.0f - 300.0f &&
                   f.rock[0].y <= 2000.0f + 300.0f,
               "y inside the box");
        expect(f.rock[0].strength == 100, "strength comes from the röid");
    }

    /* Motion and spin integrate; spin sign varies. */
    {
        nov_asteroid_field f;
        float x0;

        setup(&f, 1, 100, 4);
        g_seq = 0;
        nov_asteroid_spawn(&f, 0, 0, 800, 600, seq_rnd, 0);
        f.rock[0].vx = 10.0f;
        f.rock[0].vy = -4.0f;
        f.rock[0].spin = 2.0f;
        x0 = f.rock[0].x;
        nov_asteroid_step(&f, 0.5f);
        /*
         * Velocity and spin are in the PE's per-frame units, so half a
         * second of travel is vx * 0.5 * 30. This assertion previously
         * expected vx * 0.5 and so enshrined the bug that left asteroids
         * drifting at 0.03 px/s — visibly nailed to the sky.
         */
        expect(f.rock[0].x == x0 + 10.0f * 0.5f * NOV_TICK_HZ,
               "position integrates in per-frame units");
        expect(f.rock[0].frame == 2.0f * 0.5f * NOV_TICK_HZ,
               "and so does the sprite frame");
    }

    /* Damage, destruction and yield. */
    {
        nov_asteroid_field f;
        nov_roid_debris d;

        setup(&f, 1, 100, 4);
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        expect(nov_asteroid_hit(&f, 0, 40, &d, mid_rnd) == -1,
               "a glancing hit does not destroy");
        expect(f.rock[0].active && f.rock[0].strength == 60,
               "and takes strength off");
        expect(nov_asteroid_hit(&f, 0, 60, &d, mid_rnd) == 0,
               "the killing hit destroys");
        expect(!f.rock[0].active, "and clears the slot");
        expect(d.yield_type == 4, "yield type comes from the röid");
        expect(d.yield_qty >= 2 && d.yield_qty <= 6,
               "yield quantity is the average +/- 50%");
        expect(d.box_size == 1,
               "box size is (type index >> 2) + 1, i.e. spïn 501 for type 0");

        /* An asteroid with no yield ejects nothing. */
        setup(&f, 1, 100, 0);
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        (void)nov_asteroid_hit(&f, 0, 500, &d, mid_rnd);
        expect(d.yield_qty == 0 && d.yield_type == -1,
               "YieldQty 0 ejects nothing");

        expect(nov_asteroid_hit(&f, 0, 10, &d, mid_rnd) == -1,
               "hitting an empty slot is safe");
        expect(nov_asteroid_hit(&f, 99, 10, &d, mid_rnd) == -1,
               "an out-of-range slot is safe");
    }

    /*
     * Fragmentation (PE AsteroidDestroy 00462550 step 4). The count is
     * rand(FragCount) + (FragCount+1)/2, so a zero RNG still yields the
     * lower half rather than nothing.
     */
    {
        nov_asteroid_field f;
        nov_roid_debris d;
        int alive;
        int i;

        setup(&f, 1, 100, 0);
        /* Type 0 breaks into type 1; make type 1 a real, loadable type. */
        f.have_type[1] = 1;
        f.types[1].strength = 40;
        f.types[1].spin_rate = 50;
        f.types[0].frag_type[0] = 1;
        f.types[0].frag_type[1] = -1;
        f.types[0].frag_count = 4;
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        f.rock[0].x = 500.0f;
        f.rock[0].y = -250.0f;

        expect(nov_asteroid_hit(&f, 0, 500, &d, mid_rnd) == 0,
               "the parent asteroid is destroyed");
        expect(d.frag_count >= 2 && d.frag_count <= 6,
               "fragment count is FragCount +/- 50%");
        /*
         * The halve FLOORS. FUN_00462550's addend is Ghidra's rendering
         * of the signed halve, `(n + 1 - (n < 0x80000000)) >> 1`, which
         * for a positive count is n >> 1 — so FragCount 5 adds 2, not 3.
         * An even count cannot tell the two apart, which is why 4 alone
         * never caught this.
         */
        {
            nov_roid_debris od;
            nov_asteroid_field of;
            int lo;

            memset(&of, 0, sizeof(of));
            of.types[0].strength = 100;
            of.types[0].spin_rate = 50;
            of.types[1].strength = 40;
            of.types[1].spin_rate = 50;
            of.types[0].frag_type[0] = 1;
            of.types[0].frag_type[1] = -1;
            of.types[0].frag_count = 5;
            nov_asteroid_spawn(&of, 0, 0, 800, 600, mid_rnd, 0);
            /* Pin the type: the spawn's type roll is not ours to predict. */
            of.rock[0].active = 1;
            of.rock[0].type = 0;
            of.rock[0].strength = 100;
            (void)nov_asteroid_hit(&of, 0, 500, &od, zero_rnd);
            lo = od.frag_count;
            expect(lo == 2, "FragCount 5 with a zero roll gives 2, not 3");
        }
        alive = 0;
        for (i = 0; i < NOV_ROID_MAX; i++) {
            if (f.rock[i].active) {
                alive++;
                expect(f.rock[i].type == 1,
                       "each fragment is of the FragType");
                expect(f.rock[i].strength == 40,
                       "and starts at that type's strength");
                expect(f.rock[i].x == 500.0f && f.rock[i].y == -250.0f,
                       "spawned on the parent's position");
                break;
            }
        }
        expect(alive > 0, "fragments actually occupy slots");

        /* With both FragTypes unset nothing breaks off. */
        setup(&f, 1, 100, 0);
        f.types[0].frag_type[0] = -1;
        f.types[0].frag_type[1] = -1;
        f.types[0].frag_count = 4;
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        (void)nov_asteroid_hit(&f, 0, 500, &d, mid_rnd);
        alive = 0;
        for (i = 0; i < NOV_ROID_MAX; i++) {
            alive += f.rock[i].active ? 1 : 0;
        }
        expect(alive == 0 && d.frag_count == 0,
               "no FragType means no sub-asteroids");
    }

    /* Proximity lookup. */
    {
        nov_asteroid_field f;

        setup(&f, 2, 100, 4);
        nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
        f.rock[0].x = 100.0f;
        f.rock[0].y = 0.0f;
        expect(nov_asteroid_find(&f, 105.0f, 0.0f, 20.0f) == 0,
               "a nearby asteroid is found");
        expect(nov_asteroid_find(&f, 400.0f, 0.0f, 20.0f) == -1,
               "and a distant one is not");
    }

    /* Real CE data. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_asteroid_field f;
            nov_syst sy;
            nov_type t;
            const nov_res_ref *r;
            nov_u32 len = 0;
            const nov_u8 *d;

            nov_type_parse("syst", &t);
            r = nov_store_find(&st, &t, 128);
            d = r ? nov_store_data(&st, r, &len) : NULL;
            expect(d != NULL &&
                       nov_syst_parse(&sy, 128, r->name, d, len) == NOV_OK,
                   "CE system 128 parses");
            expect(sy.asteroids > 0, "Kania has asteroids");
            expect(sy.ast_types != 0, "and names asteroid types");

            /*
             * ast_types sits at +148 and ends at 150, but the guard around
             * it only asked for 148. Parse a truncated copy out of an
             * exactly-sized heap block so a sanitizer build catches the
             * overread; a resource laid out last in its file puts those two
             * bytes past the end of the mapping.
             */
            if (d != NULL && len >= 148u) {
                nov_syst tight_sy;
                nov_u8 *tight = (nov_u8 *)malloc(148);
                if (tight != NULL) {
                    memcpy(tight, d, 148);
                    expect(nov_syst_parse(&tight_sy, 128, "tight", tight,
                                          148) == NOV_OK,
                           "a 148-byte syst parses without reading 149");
                    expect(tight_sy.ast_types == 0,
                           "and leaves ast_types unset rather than guessing");
                    free(tight);
                }
            }

            nov_asteroid_field_enter(&f, &st, &sy);
            expect(f.have_type[0] && f.types[0].strength == 100,
                   "CE röid 128 Metal Small has strength 100");
            expect(f.types[0].yield_type == 4,
                   "and yields commodity 4 (metal)");
            {
                int i;

                for (i = 0; i < 40; i++) {
                    nov_asteroid_spawn(&f, 0, 0, 800, 600, mid_rnd, 0);
                }
                expect(live(&f) == sy.asteroids,
                       "the CE field fills to the system's count");
            }
        }
    }

    /*
     * Mined ore has to carry its röid's commodity and the from_asteroid
     * flag that makes a scoop necessary — for every box, not just the one
     * that happens to land in slot 0. spawn_ore used to treat the slot
     * index it got back as an error code and return before tagging.
     */
    {
        nov_traffic t;
        int k;
        int tagged = 0;

        nov_traffic_init(&t);
        for (k = 0; k < 4; k++) {
            expect(nov_traffic_spawn_ore(&t, (float)(k * 10), 0.0f, 3, 60.0f,
                                         4) == NOV_OK,
                   "each ore box spawns");
        }
        for (k = 0; k < NOV_MAX_PICKUPS; k++) {
            if (t.pickups[k].alive) {
                tagged++;
                expect(t.pickups[k].from_asteroid == 1,
                       "the box needs a mining scoop");
                expect(t.pickups[k].commodity == 4,
                       "and carries the röid's own commodity");
            }
        }
        expect(tagged == 4, "all four boxes are in the pool");
        nov_traffic_free(&t);
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
