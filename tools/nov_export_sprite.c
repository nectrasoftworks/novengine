#include "nov_rle.h"
#include "nov_rmap.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Write a single frame as an uncompressed binary PPM (RGB). */
static int write_ppm(const char *path, int w, int h, const nov_u8 *rgba)
{
    FILE *fp;
    int x, y;

    fp = fopen(path, "wb");
    if (fp == NULL) {
        return NOV_ERR_IO;
    }
    fprintf(fp, "P6\n%d %d\n255\n", w, h);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const nov_u8 *p = rgba + ((size_t)y * (size_t)w + (size_t)x) * 4u;
            unsigned char rgb[3];
            if (p[3] == 0) {
                rgb[0] = 32;
                rgb[1] = 32;
                rgb[2] = 40; /* dark bg for transparent */
            } else {
                rgb[0] = p[0];
                rgb[1] = p[1];
                rgb[2] = p[2];
            }
            fwrite(rgb, 1, 3, fp);
        }
    }
    fclose(fp);
    return NOV_OK;
}

static void usage(const char *a0)
{
    fprintf(stderr,
            "Usage: %s <game-dir> --id ID [--frame N] [--out file.ppm]\n"
            "  Decode rleD/rle8 resource ID and write frame 0 (or N) as PPM.\n",
            a0);
}

int main(int argc, char **argv)
{
    const char *root = NULL;
    const char *out_path = "sprite.ppm";
    int id = -1;
    int frame = 0;
    int i;
    nov_store store;
    nov_type rled;
    nov_type rle8;
    const nov_res_ref *ref = NULL;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_sprite sp;
    const nov_u8 *px;
    int rc;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--id") == 0 && i + 1 < argc) {
            id = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--frame") == 0 && i + 1 < argc) {
            frame = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc) {
            out_path = argv[++i];
        } else if (argv[i][0] != '-' && root == NULL) {
            root = argv[i];
        } else {
            usage(argv[0]);
            return 1;
        }
    }
    if (root == NULL || id < 0) {
        usage(argv[0]);
        return 1;
    }

    nov_store_init(&store);
    if (nov_store_load_game_dir(&store, root) != NOV_OK) {
        fprintf(stderr, "Failed to load %s\n", root);
        return 1;
    }

    (void)nov_type_parse("rled", &rled);
    (void)nov_type_parse("rle8", &rle8);
    ref = nov_store_find(&store, &rled, (nov_i16)id);
    if (ref == NULL) {
        ref = nov_store_find(&store, &rle8, (nov_i16)id);
    }
    if (ref == NULL) {
        fprintf(stderr, "No rleD/rle8 with id %d\n", id);
        nov_store_free(&store);
        return 1;
    }

    blob = nov_store_data(&store, ref, &len);
    if (blob == NULL) {
        fprintf(stderr, "Missing blob\n");
        nov_store_free(&store);
        return 1;
    }

    memset(&sp, 0, sizeof(sp));
    rc = nov_rle_decode(&sp, blob, (size_t)len);
    if (rc != NOV_OK) {
        fprintf(stderr, "Decode failed (%d)\n", rc);
        nov_store_free(&store);
        return 1;
    }

    printf("rle id=%d  %dx%d  bpp=%d  frames=%d\n",
           id, sp.width, sp.height, sp.bpp, sp.frame_count);

    px = nov_sprite_frame(&sp, frame);
    if (px == NULL) {
        fprintf(stderr, "Frame %d out of range\n", frame);
        nov_sprite_free(&sp);
        nov_store_free(&store);
        return 1;
    }

    if (write_ppm(out_path, sp.width, sp.height, px) != NOV_OK) {
        fprintf(stderr, "Write failed: %s\n", out_path);
        nov_sprite_free(&sp);
        nov_store_free(&store);
        return 1;
    }
    printf("Wrote %s (frame %d)\n", out_path, frame);

    nov_sprite_free(&sp);
    nov_store_free(&store);
    return 0;
}
