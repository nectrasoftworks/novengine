/*
 * PICT decoding, against the real scenario art.
 *
 * The decoder had no test, and packType 4 — the planar component form —
 * was being read as though it were interleaved pixels. Every ship's
 * targeting display decoded to colour noise, which nothing noticed because
 * nothing looked.
 */
#include "nov_pict.h"
#include "nov_store.h"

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

static int decode_pict(nov_store *st, int id, nov_image *out)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    (void)nov_type_parse("PICT", &t);
    ref = nov_store_find(st, &t, (nov_i16)id);
    if (ref == NULL) {
        return 0;
    }
    blob = nov_store_data(st, ref, &len);
    if (blob == NULL) {
        return 0;
    }
    return nov_pict_decode(out, blob, (size_t)len) == NOV_OK;
}

/* How many distinct colours are in the lit part of the image. */
static int distinct_colours(const nov_image *img)
{
    static unsigned seen[1 << 15];
    int n = 0;
    int x;
    int y;

    memset(seen, 0, sizeof(seen));
    for (y = 0; y < img->height; y++) {
        for (x = 0; x < img->width; x++) {
            const nov_u8 *p =
                img->pixels +
                ((size_t)y * (size_t)img->width + (size_t)x) * 4u;
            unsigned key;
            if ((int)p[0] + (int)p[1] + (int)p[2] <= 24) {
                continue; /* background */
            }
            key = (unsigned)((p[0] >> 3) << 10 | (p[1] >> 3) << 5 |
                             (p[2] >> 3));
            if (!seen[key]) {
                seen[key] = 1;
                n++;
            }
        }
    }
    return n;
}

int main(void)
{
    static nov_store st;
    nov_image img;

    fails = 0;
    nov_store_init(&st);
    if (nov_store_load_game_dir(&st, "EV Nova") != NOV_OK) {
        printf("skip: no CE data\n");
        return 0;
    }

    /*
     * PICT 3000, the Shuttle's targeting display: packType 4, three colour
     * planes, 128x64 with the ship in the left third.
     */
    if (!decode_pict(&st, 3000, &img)) {
        expect(0, "the Shuttle targeting picture decodes");
    } else {
        int lit = 0;
        int red = 0;
        int x;
        int y;

        expect(img.width == 128 && img.height == 64,
               "the targeting picture is 128x64");

        for (y = 0; y < img.height; y++) {
            for (x = 0; x < img.width; x++) {
                const nov_u8 *p =
                    img.pixels +
                    ((size_t)y * (size_t)img.width + (size_t)x) * 4u;
                if ((int)p[0] + (int)p[1] + (int)p[2] <= 24) {
                    continue;
                }
                lit++;
                if (p[0] > p[1] + 40 && p[0] > p[2] + 40) {
                    red++;
                }
            }
        }
        expect(lit > 200, "and has a ship in it");
        /*
         * Read as interleaved pixels the planes come out as colour noise:
         * every hue at once, and hundreds of distinct values in a region
         * that should be one red ramp. Both assertions below fail on the
         * unfixed decoder — 522 colours, and barely any of them red.
         */
        expect(distinct_colours(&img) < 80,
               "decoded as one colour ramp, not noise");
        expect(red * 4 > lit * 3,
               "and that ramp is the targeting display's red");

        nov_image_free(&img);
    }

    /* The interleaved forms still work: PICT 8000 is the title, packType 3. */
    if (!decode_pict(&st, 8000, &img)) {
        expect(0, "the title picture decodes");
    } else {
        expect(img.width > 100 && img.height > 100,
               "packType 3 still decodes at its own size");
        nov_image_free(&img);
    }

    nov_store_free(&st);

    if (fails == 0) {
        printf("nov_test_pict: ALL PASS\n");
        return 0;
    }
    printf("nov_test_pict: %d FAILED\n", fails);
    return 1;
}
