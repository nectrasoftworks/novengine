#include "nov_font.h"

#include <SDL.h>

#include <stdio.h>
#include <string.h>

#if NOV_HAVE_TTF
#include <SDL_ttf.h>
#endif

/*
 * The point size the shipped faces are opened at, per unit of `scale`.
 *
 * Nine is Geneva's design size and the size the original's UI text is
 * set in. It is chosen here to sit inside the existing metrics rather
 * than to replace them: at 9px the ascent fills the 7px box the built-in
 * glyphs occupied, so every caller that steps by NOV_FONT_CELL_H or
 * measures with nov_font_text_w keeps working unchanged and no screen
 * reflows. Geneva's natural line spacing is nearer eleven pixels than
 * eight; matching that means laying the port dialogs out from their DITL
 * rects the way the PE does, which is a separate job.
 */
enum { NOV_FONT_PT_PER_SCALE = 9 };

/* Measure through a real face; 0 if there is none. Defined below. PE: none. */
static int measure_real(const char *text, int scale, int *out_w);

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
    int w = 0;

    if (text == NULL || scale < 1) {
        return 0;
    }
    if (measure_real(text, scale, &w)) {
        return w;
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

/*
 * ---------------------------------------------------------------------
 * The real faces.
 *
 * A string is rendered once and kept, because the UI redraws the same
 * words every frame — the status bar, the readouts, the port lists. The
 * cache is keyed on face, scale and the text itself; entries are drawn
 * white and tinted with the renderer's current colour, so a caller that
 * changes colour between frames does not force a re-render. That also
 * keeps the old contract that the caller sets the colour.
 * ---------------------------------------------------------------------
 */

enum { NOV_FONT_FACES = 2, NOV_FONT_MAX_SCALE = 8, NOV_FONT_CACHE = 192 };

typedef struct font_entry {
    SDL_Texture *tex;
    int          w;
    int          h;
    int          face;
    int          scale;
    unsigned     stamp;
    char         text[64];
} font_entry;

static struct {
    int  ready;      /* TTF_Init succeeded and at least one face opened */
    int  cur_face;
    char dir[512];
#if NOV_HAVE_TTF
    TTF_Font *font[NOV_FONT_FACES][NOV_FONT_MAX_SCALE + 1];
    int       ascent[NOV_FONT_FACES][NOV_FONT_MAX_SCALE + 1];
#endif
    font_entry cache[NOV_FONT_CACHE];
    unsigned   clock;
} g_font;

/* The file each face lives in, in the order FUN_0050f09f would try. PE: none. */
static const char *const k_face_files[NOV_FONT_FACES][3] = {
    { "Geneva.ttf", "Arial.ttf", NULL },      /* SANS-SERIF */
    { "Charcoal.ttf", "Geneva.ttf", NULL }    /* SYSTEM */
};

#if NOV_HAVE_TTF
/*
 * Open one face at one size, or NULL.
 *
 * PE: none — SDL_ttf stands in for the host font lookup FUN_0050f09f
 * does with EnumFontFamiliesA.
 */
static TTF_Font *face_open(int face, int scale)
{
    int i;

    for (i = 0; i < 3 && k_face_files[face][i] != NULL; i++) {
        char      path[640];
        TTF_Font *f;

        (void)snprintf(path, sizeof(path), "%s/%s", g_font.dir,
                       k_face_files[face][i]);
        f = TTF_OpenFont(path, NOV_FONT_PT_PER_SCALE * scale);
        if (f != NULL) {
            return f;
        }
    }
    return NULL;
}

/*
 * The face for this size, opening it on first use.
 *
 * PE: none — SDL_ttf.
 */
static TTF_Font *face_get(int face, int scale)
{
    if (!g_font.ready || face < 0 || face >= NOV_FONT_FACES || scale < 1 ||
        scale > NOV_FONT_MAX_SCALE) {
        return NULL;
    }
    if (g_font.font[face][scale] == NULL) {
        g_font.font[face][scale] = face_open(face, scale);
        if (g_font.font[face][scale] != NULL) {
            g_font.ascent[face][scale] =
                TTF_FontAscent(g_font.font[face][scale]);
        }
    }
    return g_font.font[face][scale];
}
#endif /* NOV_HAVE_TTF */

/* PE: none — cache lookup and eviction. */
static font_entry *cache_find(int face, int scale, const char *text)
{
    int i;
    int victim = 0;

    for (i = 0; i < NOV_FONT_CACHE; i++) {
        font_entry *e = &g_font.cache[i];

        if (e->tex != NULL && e->face == face && e->scale == scale &&
            strcmp(e->text, text) == 0) {
            e->stamp = ++g_font.clock;
            return e;
        }
        if (e->tex == NULL) {
            victim = i;
        } else if (g_font.cache[victim].tex != NULL &&
                   e->stamp < g_font.cache[victim].stamp) {
            victim = i;
        }
    }
    return &g_font.cache[victim]; /* free or least recently used */
}

/*
 * The rendered texture for this string, or NULL to fall back.
 *
 * Strings longer than the entry buffer are not cached and not rendered
 * here; the wrapped drawer breaks text into lines well below that, and
 * the fallback handles anything that slips past.
 *
 * PE: none.
 */
static font_entry *text_entry(SDL_Renderer *ren,
                              int           face,
                              int           scale,
                              const char   *text)
{
#if NOV_HAVE_TTF
    TTF_Font    *f;
    font_entry  *e;
    SDL_Surface *surf;
    SDL_Color    white = { 255, 255, 255, 255 };

    if (text[0] == '\0' || strlen(text) >= sizeof(e->text)) {
        return NULL;
    }
    f = face_get(face, scale);
    if (f == NULL) {
        return NULL;
    }
    e = cache_find(face, scale, text);
    if (e->tex != NULL && e->face == face && e->scale == scale &&
        strcmp(e->text, text) == 0) {
        return e;
    }
    surf = TTF_RenderUTF8_Blended(f, text, white);
    if (surf == NULL) {
        return NULL;
    }
    if (e->tex != NULL) {
        SDL_DestroyTexture(e->tex);
        e->tex = NULL;
    }
    e->tex = SDL_CreateTextureFromSurface(ren, surf);
    e->w = surf->w;
    e->h = surf->h;
    SDL_FreeSurface(surf);
    if (e->tex == NULL) {
        return NULL;
    }
    SDL_SetTextureBlendMode(e->tex, SDL_BLENDMODE_BLEND);
    e->face = face;
    e->scale = scale;
    e->stamp = ++g_font.clock;
    (void)snprintf(e->text, sizeof(e->text), "%s", text);
    return e;
#else
    (void)ren;
    (void)face;
    (void)scale;
    (void)text;
    return NULL;
#endif
}

/* PE: none — see the forward declaration. */
static int measure_real(const char *text, int scale, int *out_w)
{
#if NOV_HAVE_TTF
    TTF_Font *f;
    int       w = 0;
    int       h = 0;

    f = face_get(g_font.cur_face, scale);
    if (f == NULL) {
        return 0;
    }
    if (text[0] == '\0') {
        *out_w = 0;
        return 1;
    }
    if (TTF_SizeUTF8(f, text, &w, &h) != 0) {
        return 0;
    }
    *out_w = w;
    return 1;
#else
    (void)text;
    (void)scale;
    (void)out_w;
    return 0;
#endif
}

/*
 * Draw one line through a real face. Returns 0 if it could not, so the
 * caller drops to the built-in glyphs.
 *
 * `y` stays the top of the box: the glyphs are placed so the face's
 * ascent lands where the 5x7 cap row used to, which is what keeps every
 * existing layout in place.
 *
 * PE: none.
 */
static int draw_real(SDL_Renderer *ren,
                     int           x,
                     int           y,
                     const char   *text,
                     int           scale,
                     int           clip_x,
                     int           clip_y,
                     int           clip_w,
                     int           clip_h)
{
#if NOV_HAVE_TTF
    font_entry *e = text_entry(ren, g_font.cur_face, scale, text);
    SDL_Rect    dst;
    SDL_Rect    prev;
    SDL_Rect    clip;
    SDL_bool    had_clip;
    Uint8       r;
    Uint8       g;
    Uint8       b;
    Uint8       a;
    int         top;

    if (e == NULL) {
        return 0;
    }
    SDL_GetRenderDrawColor(ren, &r, &g, &b, &a);
    SDL_SetTextureColorMod(e->tex, r, g, b);
    SDL_SetTextureAlphaMod(e->tex, a);

    /*
     * Sit the ascent where the bitmap glyphs' top row was. The 5x7 cell
     * put cap height at y, so shifting by (ascent - 7*scale) keeps
     * baselines where callers expect them.
     */
    top = y - (g_font.ascent[g_font.cur_face][scale] - NOV_FONT_GLYPH_H * scale);
    dst.x = x;
    dst.y = top;
    dst.w = e->w;
    dst.h = e->h;

    had_clip = SDL_RenderIsClipEnabled(ren);
    SDL_RenderGetClipRect(ren, &prev);
    if (clip_w > 0 && clip_h > 0) {
        clip.x = clip_x;
        clip.y = clip_y;
        clip.w = clip_w;
        clip.h = clip_h;
        SDL_RenderSetClipRect(ren, &clip);
    }
    SDL_RenderCopy(ren, e->tex, NULL, &dst);
    if (clip_w > 0 && clip_h > 0) {
        SDL_RenderSetClipRect(ren, had_clip ? &prev : NULL);
    }
    return 1;
#else
    (void)ren;
    (void)x;
    (void)y;
    (void)text;
    (void)scale;
    (void)clip_x;
    (void)clip_y;
    (void)clip_w;
    (void)clip_h;
    return 0;
#endif
}

/* PE: none — see nov_font.h. */
int nov_font_init(const char *game_dir)
{
    if (game_dir == NULL || game_dir[0] == '\0') {
        return g_font.ready;
    }
    (void)snprintf(g_font.dir, sizeof(g_font.dir), "%s", game_dir);
#if NOV_HAVE_TTF
    if (!g_font.ready) {
        if (TTF_WasInit() == 0 && TTF_Init() != 0) {
            return 0;
        }
        g_font.ready = 1;
        /*
         * Prove a face actually opens rather than trusting the directory.
         * If Geneva is not there we are on the fallback and should say so
         * once, not discover it silently at the first draw.
         */
        if (face_get(NOV_FONT_SANS, 1) == NULL) {
            g_font.ready = 0;
        }
    }
#endif
    return g_font.ready;
}

/* PE: none. */
void nov_font_quit(void)
{
    int i;

    for (i = 0; i < NOV_FONT_CACHE; i++) {
        if (g_font.cache[i].tex != NULL) {
            SDL_DestroyTexture(g_font.cache[i].tex);
            g_font.cache[i].tex = NULL;
        }
    }
#if NOV_HAVE_TTF
    {
        int f;
        int s2;

        for (f = 0; f < NOV_FONT_FACES; f++) {
            for (s2 = 0; s2 <= NOV_FONT_MAX_SCALE; s2++) {
                if (g_font.font[f][s2] != NULL) {
                    TTF_CloseFont(g_font.font[f][s2]);
                    g_font.font[f][s2] = NULL;
                }
            }
        }
    }
    if (g_font.ready) {
        TTF_Quit();
    }
#endif
    g_font.ready = 0;
}

/* PE: none. */
nov_font_face nov_font_set_face(nov_font_face face)
{
    nov_font_face was = (nov_font_face)g_font.cur_face;

    if ((int)face >= 0 && (int)face < NOV_FONT_FACES) {
        g_font.cur_face = (int)face;
    }
    return was;
}

/* PE: none. */
int nov_font_is_real(void)
{
    return g_font.ready;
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
    /*
     * With a real face a line is one texture, so newlines are split here
     * and each piece drawn whole. Anything the face cannot take — an
     * over-long string, a size that failed to open — falls through to the
     * glyphs below, per line, so a single awkward string does not lose
     * the rest of the text.
     */
    if (nov_font_is_real()) {
        const char *p = text;
        int         line_y = y;
        int         all = 1;

        while (*p != '\0') {
            char        line[64];
            const char *nl = strchr(p, '\n');
            size_t      n = (nl != NULL) ? (size_t)(nl - p) : strlen(p);

            if (n < sizeof(line)) {
                memcpy(line, p, n);
                line[n] = '\0';
                if (n == 0 ||
                    draw_real(ren, x, line_y, line, scale, clip_x, clip_y,
                              clip_w, clip_h)) {
                    line_y += NOV_FONT_CELL_H * scale;
                    if (nl == NULL) {
                        return;
                    }
                    p = nl + 1;
                    continue;
                }
            }
            all = 0;
            break;
        }
        if (all) {
            return;
        }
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

/*
 * Height nov_font_draw_wrapped would use, without a renderer and without
 * a height limit. Mirrors the wrap loop above glyph for glyph (the box
 * wrap always runs on the fixed-cell metrics, real face or not), so a
 * caller can size a panel to its text before drawing anything.
 *
 * PE: FUN_004bcc70-adjacent — the PE asks the TE record for its text
 * height to size the offer/briefing panel; this is our equivalent
 * measurement for the same sizing step.
 */
int nov_font_wrap_h(int max_w, const char *text, int scale)
{
    int cell;
    int line_h;
    int cx;
    int cy;
    const char *p;

    if (text == NULL || scale < 1 || max_w < NOV_FONT_CELL_W) {
        return 0;
    }
    cell = NOV_FONT_CELL_W * scale;
    line_h = NOV_FONT_CELL_H * scale;
    cx = 0;
    cy = 0;
    p = text;
    while (*p) {
        if (*p == '\n') {
            cx = 0;
            cy += line_h;
            p++;
            continue;
        }
        if (*p == ' ') {
            if (cx == 0) {
                p++;
                continue;
            }
            {
                const char *w = p + 1;
                int ww = cell;
                while (*w && *w != ' ' && *w != '\n') {
                    ww += cell;
                    w++;
                }
                if (cx + ww > max_w && cx > 0) {
                    cx = 0;
                    cy += line_h;
                    p++;
                    continue;
                }
            }
            cx += cell;
            p++;
            continue;
        }
        {
            const char *w = p;
            int ww = 0;
            while (*w && *w != ' ' && *w != '\n') {
                ww += cell;
                w++;
            }
            if (cx + ww > max_w && cx > 0) {
                cx = 0;
                cy += line_h;
            }
            while (p < w) {
                if (cx + cell > max_w) {
                    cx = 0;
                    cy += line_h;
                }
                cx += cell;
                p++;
            }
        }
    }
    if (cx > 0) {
        cy += line_h;
    }
    return cy;
}
