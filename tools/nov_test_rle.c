/*
 * rleD/rle8 decoder, driven with hand-built blobs. Sprite data is
 * attacker-controlled — it arrives in plug-ins — so the interesting cases
 * here are malformed ones.
 */
#include "nov_rle.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

static void put16(nov_u8 *b, size_t off, int v)
{
    b[off] = (nov_u8)(((unsigned)v >> 8) & 0xffu);
    b[off + 1] = (nov_u8)((unsigned)v & 0xffu);
}

static void put32(nov_u8 *b, size_t off, unsigned v)
{
    b[off] = (nov_u8)((v >> 24) & 0xffu);
    b[off + 1] = (nov_u8)((v >> 16) & 0xffu);
    b[off + 2] = (nov_u8)((v >> 8) & 0xffu);
    b[off + 3] = (nov_u8)(v & 0xffu);
}

/* Header: w, h, bpp at 0/2/4, frame count at 8, payload from 16. */
static void header(nov_u8 *b, int w, int h, int bpp, int frames)
{
    memset(b, 0, 16);
    put16(b, 0, w);
    put16(b, 2, h);
    put16(b, 4, bpp);
    put16(b, 8, frames);
}

int main(void)
{
    enum {
        RLE_ENDOFFRAME = 0x00u,
        RLE_LINESTART = 0x01u,
        RLE_TRANSPARENT = 0x03u,
        RLE_PIXELRUN = 0x04u
    };

    fails = 0;

    /* A well-formed 4x1 8bpp frame decodes to the pixels it names. */
    {
        nov_u8 blob[32];
        nov_sprite sp;

        header(blob, 4, 1, 8, 1);
        put32(blob, 16, (RLE_LINESTART << 24) | 0u);
        put32(blob, 20, (RLE_PIXELRUN << 24) | 4u);
        put32(blob, 24, 0x11223344u);
        put32(blob, 28, (RLE_ENDOFFRAME << 24) | 0u);

        expect(nov_rle_decode(&sp, blob, sizeof(blob)) == NOV_OK,
               "a well-formed sprite decodes");
        expect(sp.width == 4 && sp.height == 1 && sp.frame_count == 1,
               "and reports its own dimensions");
        if (sp.pixels != NULL) {
            expect(sp.pixels[0] == 0x11 && sp.pixels[4] == 0x22,
                   "the run lands in the row");
        }
        nov_sprite_free(&sp);
    }

    /*
     * A PIXELRUN count is a 24-bit field with no relation to the sprite
     * width, so one token can claim 16 million pixels for an 8-pixel row.
     * The writes were always clamped, but the loop was not: 20k such
     * tokens ran for minutes with nothing to show for it, and decoding
     * happens synchronously on entering a system or spawning traffic, so
     * one plug-in sprite could wedge the game.
     */
    {
        const int tokens = 20000;
        size_t sz = 16u + 4u + (size_t)tokens * 8u + 4u;
        nov_u8 *blob = (nov_u8 *)malloc(sz);
        nov_sprite sp;
        clock_t t0;
        double secs;
        int i;

        if (blob == NULL) {
            printf("skip: allocation for the run-length case\n");
        } else {
            header(blob, 8, 1, 8, 1);
            put32(blob, 16, (RLE_LINESTART << 24) | 0u);
            for (i = 0; i < tokens; i++) {
                size_t o = 20u + (size_t)i * 8u;
                put32(blob, o, (RLE_PIXELRUN << 24) | 0x00FFFFFFu);
                put32(blob, o + 4, 0xAABBCCDDu);
            }
            put32(blob, sz - 4u, (RLE_ENDOFFRAME << 24) | 0u);

            t0 = clock();
            (void)nov_rle_decode(&sp, blob, sz);
            secs = (double)(clock() - t0) / (double)CLOCKS_PER_SEC;
            nov_sprite_free(&sp);
            free(blob);

            printf("20k oversized runs decoded in %.3fs\n", secs);
            expect(secs < 2.0,
                   "oversized pixel runs do not stall the decoder");
        }
    }

    /*
     * TRANSPARENT skips are 24-bit too, and cur_x is a plain int, so a
     * kilobyte of them used to overflow it. The write guard happened to
     * reject the wrapped value, but signed overflow is undefined and the
     * guard should not depend on it.
     */
    {
        const int tokens = 256;
        size_t sz = 16u + 4u + (size_t)tokens * 4u + 4u;
        nov_u8 *blob = (nov_u8 *)malloc(sz);
        nov_sprite sp;
        int i;

        if (blob == NULL) {
            printf("skip: allocation for the transparent-skip case\n");
        } else {
            header(blob, 8, 1, 8, 1);
            put32(blob, 16, (RLE_LINESTART << 24) | 0u);
            for (i = 0; i < tokens; i++) {
                put32(blob, 20u + (size_t)i * 4u,
                      (RLE_TRANSPARENT << 24) | 0x00FFFFFFu);
            }
            put32(blob, sz - 4u, (RLE_ENDOFFRAME << 24) | 0u);

            expect(nov_rle_decode(&sp, blob, sz) == NOV_OK,
                   "a wall of transparent skips decodes without overflow");
            nov_sprite_free(&sp);
            free(blob);
        }
    }

    /* Headers that describe nothing usable are rejected, not decoded. */
    {
        nov_u8 blob[32];
        nov_sprite sp;

        header(blob, 0, 1, 8, 1);
        expect(nov_rle_decode(&sp, blob, sizeof(blob)) == NOV_ERR_FORMAT,
               "zero width is rejected");
        header(blob, 4, 1, 7, 1);
        expect(nov_rle_decode(&sp, blob, sizeof(blob)) == NOV_ERR_FORMAT,
               "a bpp that is neither 8 nor 16 is rejected");
        header(blob, 99999, 1, 8, 1);
        expect(nov_rle_decode(&sp, blob, sizeof(blob)) == NOV_ERR_FORMAT,
               "an absurd width is rejected");
        expect(nov_rle_decode(&sp, blob, 8) == NOV_ERR_FORMAT,
               "a blob too short to hold a header is rejected");
    }

    /* Sprite extents and the PE's 32 fallback (FUN_004623d0 / 00462390). */
    {
        nov_sprite sp;
        nov_u8 px[4];

        memset(&sp, 0, sizeof(sp));
        expect(nov_sprite_pe_height(NULL, 0) == NOV_PE_SPRITE_FALLBACK,
               "no sprite at all measures 32, not 0");
        expect(nov_sprite_pe_width(NULL, 0) == NOV_PE_SPRITE_FALLBACK,
               "and so does its width");
        expect(nov_sprite_pe_height(&sp, 0) == NOV_PE_SPRITE_FALLBACK,
               "a sprite with no image measures 32");

        sp.pixels = px;
        sp.width = 7;
        sp.height = 5;
        sp.frame_count = 3;
        expect(nov_sprite_pe_height(&sp, 0) == 5, "a real frame measures");
        expect(nov_sprite_pe_width(&sp, 2) == 7, "at either end of the sheet");
        /*
         * Out of range falls back rather than clamping — a caller sizing
         * something from a bad frame gets a placeholder, not a zero.
         */
        expect(nov_sprite_pe_height(&sp, 3) == NOV_PE_SPRITE_FALLBACK,
               "one past the last frame falls back");
        expect(nov_sprite_pe_height(&sp, -1) == NOV_PE_SPRITE_FALLBACK,
               "and so does a negative frame");
        sp.pixels = NULL; /* not ours to free */
    }

    if (fails == 0) {
        printf("nov_test_rle: ALL PASS\n");
        return 0;
    }
    printf("nov_test_rle: %d FAILED\n", fails);
    return 1;
}
