#include "nov_font.h"

#include <SDL.h>

#include <string.h>

/*
 * 5×7 glyphs for ASCII 32–126. Each glyph is 5 columns packed in a byte
 * (bit 0 = top row). Space is blank.
 */
static const unsigned char k_glyphs[95][5] = {
    /* 32 space */ {0, 0, 0, 0, 0},
    /* 33 ! */ {0, 0, 0x5F, 0, 0},
    /* 34 " */ {0, 0x07, 0, 0x07, 0},
    /* 35 # */ {0x14, 0x7F, 0x14, 0x7F, 0x14},
    /* 36 $ */ {0x24, 0x2A, 0x7F, 0x2A, 0x12},
    /* 37 % */ {0x23, 0x13, 0x08, 0x64, 0x62},
    /* 38 & */ {0x36, 0x49, 0x55, 0x22, 0x50},
    /* 39 ' */ {0, 0x05, 0x03, 0, 0},
    /* 40 ( */ {0, 0x1C, 0x22, 0x41, 0},
    /* 41 ) */ {0, 0x41, 0x22, 0x1C, 0},
    /* 42 * */ {0x14, 0x08, 0x3E, 0x08, 0x14},
    /* 43 + */ {0x08, 0x08, 0x3E, 0x08, 0x08},
    /* 44 , */ {0, 0x50, 0x30, 0, 0},
    /* 45 - */ {0x08, 0x08, 0x08, 0x08, 0x08},
    /* 46 . */ {0, 0x60, 0x60, 0, 0},
    /* 47 / */ {0x20, 0x10, 0x08, 0x04, 0x02},
    /* 48 0 */ {0x3E, 0x51, 0x49, 0x45, 0x3E},
    /* 49 1 */ {0, 0x42, 0x7F, 0x40, 0},
    /* 50 2 */ {0x42, 0x61, 0x51, 0x49, 0x46},
    /* 51 3 */ {0x21, 0x41, 0x45, 0x4B, 0x31},
    /* 52 4 */ {0x18, 0x14, 0x12, 0x7F, 0x10},
    /* 53 5 */ {0x27, 0x45, 0x45, 0x45, 0x39},
    /* 54 6 */ {0x3C, 0x4A, 0x49, 0x49, 0x30},
    /* 55 7 */ {0x01, 0x71, 0x09, 0x05, 0x03},
    /* 56 8 */ {0x36, 0x49, 0x49, 0x49, 0x36},
    /* 57 9 */ {0x06, 0x49, 0x49, 0x29, 0x1E},
    /* 58 : */ {0, 0x36, 0x36, 0, 0},
    /* 59 ; */ {0, 0x56, 0x36, 0, 0},
    /* 60 < */ {0x08, 0x14, 0x22, 0x41, 0},
    /* 61 = */ {0x14, 0x14, 0x14, 0x14, 0x14},
    /* 62 > */ {0, 0x41, 0x22, 0x14, 0x08},
    /* 63 ? */ {0x02, 0x01, 0x51, 0x09, 0x06},
    /* 64 @ */ {0x32, 0x49, 0x79, 0x41, 0x3E},
    /* 65 A */ {0x7E, 0x11, 0x11, 0x11, 0x7E},
    /* 66 B */ {0x7F, 0x49, 0x49, 0x49, 0x36},
    /* 67 C */ {0x3E, 0x41, 0x41, 0x41, 0x22},
    /* 68 D */ {0x7F, 0x41, 0x41, 0x22, 0x1C},
    /* 69 E */ {0x7F, 0x49, 0x49, 0x49, 0x41},
    /* 70 F */ {0x7F, 0x09, 0x09, 0x09, 0x01},
    /* 71 G */ {0x3E, 0x41, 0x49, 0x49, 0x7A},
    /* 72 H */ {0x7F, 0x08, 0x08, 0x08, 0x7F},
    /* 73 I */ {0, 0x41, 0x7F, 0x41, 0},
    /* 74 J */ {0x20, 0x40, 0x41, 0x3F, 0x01},
    /* 75 K */ {0x7F, 0x08, 0x14, 0x22, 0x41},
    /* 76 L */ {0x7F, 0x40, 0x40, 0x40, 0x40},
    /* 77 M */ {0x7F, 0x02, 0x0C, 0x02, 0x7F},
    /* 78 N */ {0x7F, 0x04, 0x08, 0x10, 0x7F},
    /* 79 O */ {0x3E, 0x41, 0x41, 0x41, 0x3E},
    /* 80 P */ {0x7F, 0x09, 0x09, 0x09, 0x06},
    /* 81 Q */ {0x3E, 0x41, 0x51, 0x21, 0x5E},
    /* 82 R */ {0x7F, 0x09, 0x19, 0x29, 0x46},
    /* 83 S */ {0x46, 0x49, 0x49, 0x49, 0x31},
    /* 84 T */ {0x01, 0x01, 0x7F, 0x01, 0x01},
    /* 85 U */ {0x3F, 0x40, 0x40, 0x40, 0x3F},
    /* 86 V */ {0x1F, 0x20, 0x40, 0x20, 0x1F},
    /* 87 W */ {0x3F, 0x40, 0x38, 0x40, 0x3F},
    /* 88 X */ {0x63, 0x14, 0x08, 0x14, 0x63},
    /* 89 Y */ {0x07, 0x08, 0x70, 0x08, 0x07},
    /* 90 Z */ {0x61, 0x51, 0x49, 0x45, 0x43},
    /* 91 [ */ {0, 0x7F, 0x41, 0x41, 0},
    /* 92 \ */ {0x02, 0x04, 0x08, 0x10, 0x20},
    /* 93 ] */ {0, 0x41, 0x41, 0x7F, 0},
    /* 94 ^ */ {0x04, 0x02, 0x01, 0x02, 0x04},
    /* 95 _ */ {0x40, 0x40, 0x40, 0x40, 0x40},
    /* 96 ` */ {0, 0x01, 0x02, 0x04, 0},
    /* 97 a */ {0x20, 0x54, 0x54, 0x54, 0x78},
    /* 98 b */ {0x7F, 0x48, 0x44, 0x44, 0x38},
    /* 99 c */ {0x38, 0x44, 0x44, 0x44, 0x20},
    /* 100 d */ {0x38, 0x44, 0x44, 0x48, 0x7F},
    /* 101 e */ {0x38, 0x54, 0x54, 0x54, 0x18},
    /* 102 f */ {0x08, 0x7E, 0x09, 0x01, 0x02},
    /* 103 g */ {0x0C, 0x52, 0x52, 0x52, 0x3E},
    /* 104 h */ {0x7F, 0x08, 0x04, 0x04, 0x78},
    /* 105 i */ {0, 0x44, 0x7D, 0x40, 0},
    /* 106 j */ {0x20, 0x40, 0x44, 0x3D, 0},
    /* 107 k */ {0x7F, 0x10, 0x28, 0x44, 0},
    /* 108 l */ {0, 0x41, 0x7F, 0x40, 0},
    /* 109 m */ {0x7C, 0x04, 0x18, 0x04, 0x78},
    /* 110 n */ {0x7C, 0x08, 0x04, 0x04, 0x78},
    /* 111 o */ {0x38, 0x44, 0x44, 0x44, 0x38},
    /* 112 p */ {0x7C, 0x14, 0x14, 0x14, 0x08},
    /* 113 q */ {0x08, 0x14, 0x14, 0x18, 0x7C},
    /* 114 r */ {0x7C, 0x08, 0x04, 0x04, 0x08},
    /* 115 s */ {0x48, 0x54, 0x54, 0x54, 0x24},
    /* 116 t */ {0x04, 0x3F, 0x44, 0x40, 0x20},
    /* 117 u */ {0x3C, 0x40, 0x40, 0x20, 0x7C},
    /* 118 v */ {0x1C, 0x20, 0x40, 0x20, 0x1C},
    /* 119 w */ {0x3C, 0x40, 0x30, 0x40, 0x3C},
    /* 120 x */ {0x44, 0x28, 0x10, 0x28, 0x44},
    /* 121 y */ {0x0C, 0x50, 0x50, 0x50, 0x3C},
    /* 122 z */ {0x44, 0x64, 0x54, 0x4C, 0x44},
    /* 123 { */ {0, 0x08, 0x36, 0x41, 0},
    /* 124 | */ {0, 0, 0x7F, 0, 0},
    /* 125 } */ {0, 0x41, 0x36, 0x08, 0},
    /* 126 ~ */ {0x10, 0x08, 0x08, 0x10, 0x08},
};

/*
 * Pixel width of a string: every cell is the same width here.
 *
 * PE: none — the PE measures with QuickDraw StringWidth in the ïntf face,
 * which is proportional.
 */
int nov_font_text_w(const char *text, int scale)
{
    int n = 0;
    if (text == NULL || scale < 1) {
        return 0;
    }
    while (*text) {
        n++;
        text++;
    }
    return n * NOV_FONT_CELL_W * scale;
}

/*
 * Lit glyph pixels used to go out one SDL_RenderFillRect at a time. At
 * roughly fifteen per glyph, the status bar alone — redrawn every frame in
 * both flight and the chart — was issuing a couple of thousand draw calls
 * per frame before any dialog or port screen. The rects are collected and
 * submitted together instead, which is the same pixels in one call rather
 * than hundreds. Batching rather than a glyph atlas keeps the clipping
 * pixel-exact, which the port UI relies on.
 */
enum { FONT_RECT_BATCH = 1024 };

typedef struct {
    SDL_Renderer *ren;
    SDL_Rect      r[FONT_RECT_BATCH];
    int           n;
} glyph_batch;

/* PE: none — SDL draw-call batching. */
static void batch_flush(glyph_batch *b)
{
    if (b->n > 0) {
        SDL_RenderFillRects(b->ren, b->r, b->n);
        b->n = 0;
    }
}

/* PE: none — SDL draw-call batching. */
static void batch_add(glyph_batch *b, int x, int y, int w, int h)
{
    if (b->n >= FONT_RECT_BATCH) {
        batch_flush(b);
    }
    b->r[b->n].x = x;
    b->r[b->n].y = y;
    b->r[b->n].w = w;
    b->r[b->n].h = h;
    b->n++;
}

/*
 * One 5x7 glyph as `scale`-sized squares, optionally clipped.
 *
 * PE: none — the engine's own bitmap font.
 */
static void draw_glyph(glyph_batch *batch,
                       int x,
                       int y,
                       unsigned char ch,
                       int scale,
                       int clip_x,
                       int clip_y,
                       int clip_w,
                       int clip_h,
                       int use_clip)
{
    const unsigned char *cols;
    int col;
    int row;
    int px;
    int py;

    if (ch < 32 || ch > 126) {
        ch = '?';
    }
    cols = k_glyphs[ch - 32];
    for (col = 0; col < NOV_FONT_GLYPH_W; col++) {
        unsigned char bits = cols[col];
        for (row = 0; row < NOV_FONT_GLYPH_H; row++) {
            if ((bits & (1u << row)) == 0) {
                continue;
            }
            px = x + col * scale;
            py = y + row * scale;
            if (use_clip) {
                if (px + scale <= clip_x || py + scale <= clip_y ||
                    px >= clip_x + clip_w || py >= clip_y + clip_h) {
                    continue;
                }
            }
            batch_add(batch, px, py, scale, scale);
        }
    }
}

/* PE: none — the engine's own bitmap font. */
void nov_font_draw(void *sdl_renderer, int x, int y, const char *text, int scale)
{
    nov_font_draw_clip(sdl_renderer, x, y, text, scale, 0, 0, 0, 0);
}

/*
 * Draw a string, clipping each glyph pixel to a rect. Newlines break.
 *
 * PE: none — the engine's own bitmap font; the PE clips with the port's
 * clip region instead.
 */
void nov_font_draw_clip(void *sdl_renderer,
                        int x,
                        int y,
                        const char *text,
                        int scale,
                        int clip_x,
                        int clip_y,
                        int clip_w,
                        int clip_h)
{
    SDL_Renderer *ren = (SDL_Renderer *)sdl_renderer;
    int use_clip = (clip_w > 0 && clip_h > 0);
    int cx = x;
    glyph_batch batch;

    if (ren == NULL || text == NULL || scale < 1) {
        return;
    }
    batch.ren = ren;
    batch.n = 0;
    while (*text) {
        if (*text == '\n') {
            cx = x;
            y += NOV_FONT_CELL_H * scale;
            text++;
            continue;
        }
        draw_glyph(&batch, cx, y, (unsigned char)*text, scale, clip_x, clip_y,
                   clip_w, clip_h, use_clip);
        cx += NOV_FONT_CELL_W * scale;
        text++;
    }
    batch_flush(&batch);
}

/*
 * Word-wrap into a box, breaking over-long words. Returns height used.
 *
 * PE: none — the PE wraps its dësc and panel text through the toolbox
 * text drawing, which measures proportionally.
 */
int nov_font_draw_wrapped(void *sdl_renderer,
                          int x,
                          int y,
                          int max_w,
                          int max_h,
                          const char *text,
                          int scale)
{
    SDL_Renderer *ren = (SDL_Renderer *)sdl_renderer;
    int cell;
    int line_h;
    int cx;
    int cy;
    int start_y;
    const char *p;
    glyph_batch batch;

    if (ren == NULL || text == NULL || scale < 1 || max_w < NOV_FONT_CELL_W ||
        max_h < NOV_FONT_CELL_H) {
        return 0;
    }
    batch.ren = ren;
    batch.n = 0;
    cell = NOV_FONT_CELL_W * scale;
    line_h = NOV_FONT_CELL_H * scale;
    cx = x;
    cy = y;
    start_y = y;
    p = text;

    while (*p && (cy + line_h) <= (y + max_h)) {
        if (*p == '\n') {
            cx = x;
            cy += line_h;
            p++;
            continue;
        }
        if (*p == ' ') {
            /* Skip leading spaces on a new line. */
            if (cx == x) {
                p++;
                continue;
            }
            /* Soft space: measure next word. */
            {
                const char *w = p + 1;
                int ww = cell; /* the space itself */
                while (*w && *w != ' ' && *w != '\n') {
                    ww += cell;
                    w++;
                }
                if (cx + ww > x + max_w && cx > x) {
                    cx = x;
                    cy += line_h;
                    p++; /* consume space as newline */
                    continue;
                }
            }
            draw_glyph(&batch, cx, cy, ' ', scale, x, y, max_w, max_h, 1);
            cx += cell;
            p++;
            continue;
        }
        /* Word: fit or break. */
        {
            const char *w = p;
            int ww = 0;
            while (*w && *w != ' ' && *w != '\n') {
                ww += cell;
                w++;
            }
            if (cx + ww > x + max_w && cx > x) {
                cx = x;
                cy += line_h;
                if ((cy + line_h) > (y + max_h)) {
                    break;
                }
            }
            while (p < w && (cy + line_h) <= (y + max_h)) {
                if (cx + cell > x + max_w) {
                    cx = x;
                    cy += line_h;
                    if ((cy + line_h) > (y + max_h)) {
                        break;
                    }
                }
                draw_glyph(&batch, cx, cy, (unsigned char)*p, scale, x, y, max_w,
                           max_h, 1);
                cx += cell;
                p++;
            }
        }
    }
    if (cx > x) {
        cy += line_h;
    }
    batch_flush(&batch);
    return cy - start_y;
}
