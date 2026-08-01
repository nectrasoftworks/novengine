/*
 * cicn decoding, against the real scenario art.
 *
 * The PE decodes cicn for exactly two things: the map decorations (15000+)
 * and the targeting brackets (10000-10023). We had no decoder at all, so
 * nov_mapui.c carried a note that it could not draw the mission markers
 * and the brackets did not exist.
 *
 * The trap this test exists to hold is the pixelSize offset. Reading it
 * from PixMap+0x2c — where a modern reading of the struct puts it — yields
 * 0 for every shipped icon and rejects all 29; the field the PE's own
 * icons carry is at +0x20.
 */
#include "nov_cicn.h"
#include "nov_store.h"

#include <stdlib.h>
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

/* How many pixels the mask marks opaque. */
static int opaque_count(const nov_image *img)
{
    int n = 0;
    int i;

    for (i = 0; i < img->width * img->height; i++) {
        if (img->pixels[i * 4 + 3] != 0) {
            n++;
        }
    }
    return n;
}

/* Mean colour over the opaque pixels only. */
static void mean_colour(const nov_image *img, int *r, int *g, int *b)
{
    long sr = 0;
    long sg = 0;
    long sb = 0;
    int n = 0;
    int i;

    for (i = 0; i < img->width * img->height; i++) {
        if (img->pixels[i * 4 + 3] == 0) {
            continue;
        }
        sr += img->pixels[i * 4 + 0];
        sg += img->pixels[i * 4 + 1];
        sb += img->pixels[i * 4 + 2];
        n++;
    }
    if (n == 0) {
        n = 1;
    }
    *r = (int)(sr / n);
    *g = (int)(sg / n);
    *b = (int)(sb / n);
}

int main(void)
{
    static nov_store st;
    nov_image img;
    nov_type t;
    size_t i;
    int decoded = 0;
    int failed = 0;

    nov_store_init(&st);
    if (nov_store_load_game_dir(&st, "EV Nova") != NOV_OK) {
        printf("nov_test_cicn: SKIP (no EV Nova data)\n");
        return 0;
    }

    /* Every shipped cicn decodes — 29 of them, none rejected. */
    (void)nov_type_parse("cicn", &t);
    for (i = 0; i < st.ref_count; i++) {
        const nov_res_ref *ref = &st.refs[i];
        const nov_u8 *blob;
        nov_u32 len = 0;

        if (memcmp(ref->type.bytes, t.bytes, 4) != 0) {
            continue;
        }
        blob = nov_store_data(&st, ref, &len);
        if (blob != NULL && nov_cicn_decode(&img, blob, (size_t)len) == NOV_OK) {
            decoded++;
            nov_image_free(&img);
        } else {
            printf("  cicn %d failed to decode\n", (int)ref->id);
            failed++;
        }
    }
    expect(decoded == 29 && failed == 0,
           "all 29 shipped cicn resources decode");

    /* A bracket corner: 16x16, partly transparent, mostly red. */
    if (nov_cicn_load(&img, &st, 10008) != NOV_OK) {
        expect(0, "the hostile bracket corner loads");
    } else {
        int r;
        int g;
        int b;
        int opq = opaque_count(&img);

        expect(img.width == 16 && img.height == 16,
               "a bracket corner is 16x16");
        /*
         * The mask is the point: a corner is an L of pixels, so most of
         * its 256 must be transparent. Without the mask this reads 256.
         */
        expect(opq > 0 && opq < 200,
               "and the mask leaves most of the square transparent");
        mean_colour(&img, &r, &g, &b);
        expect(r > g + 40 && r > b + 40,
               "the hostile corner is red");
        nov_image_free(&img);
    }

    /*
     * The four colour bands, measured rather than assumed. 0042ede0
     * picks a band by state and the art fixes the hue:
     *
     *   10008-10011  red     attacking you
     *   10012-10015  yellow  everything else
     *   10016-10019  green   your own escorts and their fighters
     *   10020-10023  grey    disabled
     *
     * The manual calls the second band "blue for friendly or neutral";
     * the shipped art is olive-yellow, so the manual is describing the
     * Mac build's icons or is simply wrong. The art wins.
     */
    {
        struct {
            int         id;
            const char *what;
        } band[3] = { { 10012, "the neutral corner is yellow, not blue" },
                      { 10016, "the escort corner is green" },
                      { 10020, "the disabled corner is grey" } };
        int k;

        for (k = 0; k < 3; k++) {
            int r;
            int g;
            int b;
            int ok;

            if (nov_cicn_load(&img, &st, (nov_i16)band[k].id) != NOV_OK) {
                expect(0, band[k].what);
                continue;
            }
            mean_colour(&img, &r, &g, &b);
            if (band[k].id == 10012) {
                ok = r > b + 40 && g > b + 40; /* red+green, no blue */
            } else if (band[k].id == 10016) {
                ok = g > r + 40 && g > b + 40;
            } else {
                ok = abs(r - g) < 16 && abs(g - b) < 16 && r < 128;
            }
            expect(ok, band[k].what);
            nov_image_free(&img);
        }
    }

    /*
     * The stellar brackets are a separate pair of bands at 10000 (blue)
     * and 10004 (green) — a different sprite from the ship brackets, and
     * visibly wider (104 opaque pixels against 52).
     */
    if (nov_cicn_load(&img, &st, 10000) == NOV_OK) {
        int r;
        int g;
        int b;

        mean_colour(&img, &r, &g, &b);
        expect(b > r + 40 && b > g + 40, "the stellar bracket is blue");
        nov_image_free(&img);
    } else {
        expect(0, "the stellar bracket corner loads");
    }

    /* A malformed blob is rejected, not decoded into a wild allocation. */
    {
        nov_u8 junk[16];

        memset(junk, 0, sizeof(junk));
        expect(nov_cicn_decode(&img, junk, sizeof(junk)) != NOV_OK,
               "a short blob is refused");
        expect(nov_cicn_decode(&img, NULL, 0) != NOV_OK,
               "and so is a NULL one");
    }

    nov_store_free(&st);

    if (fails == 0) {
        printf("nov_test_cicn: ALL PASS\n");
        return 0;
    }
    printf("nov_test_cicn: %d FAILED\n", fails);
    return 1;
}
