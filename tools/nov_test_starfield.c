/*
 * Starfield: seed / scroll / wrap / murk, ported from PE FUN_0046ebf0,
 * FUN_0046ede0, FUN_0046ee50 and FUN_0042e590. See docs/re/starfield.md.
 */
#include "nov_starfield.h"
#include "nov_store.h"

#include <stdio.h>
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

/* Deterministic stand-in for GameRandom: cycles 0, 1, 2, ... mod n. */
static int g_tick;
static int seq_rnd(int n)
{
    if (n <= 0) {
        return 0;
    }
    return (g_tick++) % n;
}

/* Always returns the midpoint, so seeded positions are predictable. */
static int mid_rnd(int n)
{
    return n / 2;
}

int main(void)
{
    /* Slot count scales with view height and saturates at 20. */
    {
        nov_starfield sf;

        nov_starfield_init(&sf);
        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 1, mid_rnd);
        expect(sf.count == 20, "a 600px view fills all 20 slots");

        nov_starfield_seed(&sf, 800, 300, 0, 0, 0, 1, mid_rnd);
        expect(sf.count == 10, "a 300px view uses 10 slots");

        nov_starfield_seed(&sf, 800, 1200, 0, 0, 0, 1, mid_rnd);
        expect(sf.count == 20, "the slot count is capped at 20");
    }

    /* Murk < 0 hides the field; 0 and above seed it. */
    {
        nov_starfield sf;

        nov_starfield_init(&sf);
        nov_starfield_seed(&sf, 800, 600, 0, 0, -1, 1, mid_rnd);
        expect(sf.stars[0].active == 0 && sf.stars[19].active == 0,
               "negative murk hides every star");
        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 1, mid_rnd);
        expect(sf.stars[0].active == 1, "zero murk shows the field");
    }

    /* PE quirk: slots past `count` stay active with their old contents. */
    {
        nov_starfield sf;

        nov_starfield_init(&sf);
        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 1, mid_rnd);
        sf.stars[19].x = 1234.0f;
        nov_starfield_seed(&sf, 800, 300, 0, 0, 0, 1, mid_rnd);
        expect(sf.stars[19].active == 1,
               "slots past the count are still marked active");
        expect(sf.stars[19].x == 1234.0f,
               "slots past the count keep their old position");
    }

    /* Seeding is uniform over a view-sized box centred on the camera. */
    {
        nov_starfield sf;

        nov_starfield_init(&sf);
        nov_starfield_seed(&sf, 800, 600, 1000.0f, 2000.0f, 0, 1, mid_rnd);
        expect(sf.stars[0].x == 1000.0f && sf.stars[0].y == 2000.0f,
               "a midpoint draw seeds a star at the camera");
    }

    /* Depth is continuous in [0, 0.34], and zero when parallax is off. */
    {
        nov_starfield sf;
        int i;
        int distinct = 0;
        float seen[NOV_STARFIELD_MAX];

        nov_starfield_init(&sf);
        g_tick = 0;
        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 1, seq_rnd);
        for (i = 0; i < 20; i++) {
            int j;
            int dup = 0;
            expect(sf.stars[i].depth >= 0.0f && sf.stars[i].depth <= 0.35f,
                   "depth within [0, 0.34]");
            for (j = 0; j < distinct; j++) {
                if (seen[j] == sf.stars[i].depth) {
                    dup = 1;
                }
            }
            if (!dup) {
                seen[distinct++] = sf.stars[i].depth;
            }
        }
        expect(distinct > 2,
               "depth is continuous, not two or three fixed layers");

        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 0, seq_rnd);
        for (i = 0; i < 20; i++) {
            if (sf.stars[i].depth != 0.0f) {
                break;
            }
        }
        expect(i == 20, "parallax off gives every star depth 0");
    }

    /*
     * Scroll moves a star WITH the camera by `depth`, so its apparent
     * screen motion is (1 - depth) — between 0.66x and 1.00x, never slower.
     */
    {
        nov_starfield sf;
        float before;
        float after;

        nov_starfield_init(&sf);
        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 1, mid_rnd);
        sf.stars[0].depth = 0.25f;
        sf.stars[0].x = 0.0f;
        /* Camera moved +100 in x, so dx = prev - cur = -100. */
        before = sf.stars[0].x - 0.0f;
        nov_starfield_scroll(&sf, -100.0f, 0.0f);
        after = sf.stars[0].x - 100.0f;
        expect(sf.stars[0].x == 25.0f, "a depth-0.25 star follows 25% of the pan");
        expect((before - after) == 75.0f,
               "apparent screen motion is (1 - depth) of the camera");

        sf.stars[1].depth = 0.0f;
        sf.stars[1].x = 7.0f;
        nov_starfield_scroll(&sf, -100.0f, 0.0f);
        expect(sf.stars[1].x == 7.0f,
               "depth-0 stars are world-locked and never moved");
    }

    /* Wrap uses a band grown by two sprite widths and re-rolls the other axis. */
    {
        nov_starfield sf;
        float y_before;

        nov_starfield_init(&sf);
        nov_starfield_seed(&sf, 800, 600, 0, 0, 0, 1, mid_rnd);
        sf.sprite_w = 5;
        sf.sprite_h = 5;

        /* Just inside the right edge of the grown band: no wrap. */
        sf.stars[0].x = (float)(800 / 2 + 2 * 5 - 3);
        y_before = sf.stars[0].y;
        nov_starfield_wrap(&sf, 800, 600, 0, 0, mid_rnd);
        expect(sf.stars[0].x == (float)(800 / 2 + 2 * 5 - 3),
               "a star inside the grown band is left alone");
        expect(sf.stars[0].y == y_before, "no wrap means no re-roll");

        /*
         * Past it: shifted by viewW + 2w, and y re-randomised. Keep y in
         * band, or the y-wrap would fire in the same pass and re-roll x
         * over the result (which is what the PE does too).
         */
        sf.stars[0].x = (float)(800 / 2 + 2 * 5 + 20);
        sf.stars[0].y = 123.0f;
        nov_starfield_wrap(&sf, 800, 600, 0, 0, mid_rnd);
        expect(sf.stars[0].x < 0.0f, "a star past the band wraps to the far side");
        expect(sf.stars[0].y != 123.0f, "wrapping in x re-randomises y");

        /* And the reverse: a y-wrap re-rolls x. */
        sf.stars[1].x = 55.0f;
        sf.stars[1].y = (float)(600 / 2 + 2 * 5 + 20);
        nov_starfield_wrap(&sf, 800, 600, 0, 0, mid_rnd);
        expect(sf.stars[1].y < 0.0f, "a star below the band wraps to the top");
        expect(sf.stars[1].x != 55.0f, "wrapping in y re-randomises x");
    }

    /* Murk -> brightness out of 32. */
    {
        expect(nov_starfield_brightness(0) == 32, "murk 0 is full brightness");
        expect(nov_starfield_brightness(1) == 2, "murk 1 clamps up to 2");
        expect(nov_starfield_brightness(50) == 45 - 16,
               "murk 50 -> round(45) clamped to 29");
        expect(nov_starfield_brightness(100) == 29, "murk 100 clamps to 29");
        expect(nov_starfield_brightness(10) == 9, "murk 10 -> 9");
    }

    /* Real CE data: spïn 700 must be a 5x5, 16-frame sprite. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;
        nov_starfield sf;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_starfield_init(&sf);
            expect(nov_starfield_load(&sf, &st) == NOV_OK,
                   "CE ships spïn 700 for the starfield");
            expect(sf.sprite_w == 5 && sf.sprite_h == 5,
                   "CE star sprite is 5x5");
            expect(sf.sprite.frame_count == 16,
                   "CE star sprite has 16 frames (4x4 tiles)");
            nov_starfield_free(&sf);
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
