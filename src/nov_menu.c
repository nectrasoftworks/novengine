#include "nov_menu.h"

#include "nov_endian.h"
#include "nov_rle.h"
#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * The 12-byte spïn record.
 *
 * PE: Bible "The spïn resource" — match: SpritesID, MasksID, xSize, ySize,
 * xTiles, yTiles, six big-endian i16.
 */
int nov_menu_spin_parse(nov_menu_spin *out, const nov_u8 *data, size_t size)
{
    if (out == NULL || data == NULL || size < 12u) {
        return NOV_ERR_ARG;
    }
    out->sprites_id = nov_read_be16s(data + 0);
    out->masks_id = nov_read_be16s(data + 2);
    out->x_size = nov_read_be16s(data + 4);
    out->y_size = nov_read_be16s(data + 6);
    out->x_tiles = nov_read_be16s(data + 8);
    out->y_tiles = nov_read_be16s(data + 10);
    return NOV_OK;
}

/*
 * Fetch and parse one spïn.
 *
 * PE: FUN_004ad960 [LoadUISprites] — subset, the header read only; the PE
 * goes on to build sprite objects from the rlëD or PICT it names.
 */
int nov_menu_spin_load(nov_menu_spin *out, const nov_store *store, nov_i16 spin_id)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (nov_type_parse("spin", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    ref = nov_store_find(store, &t, spin_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    return nov_menu_spin_parse(out, blob, (size_t)len);
}

/*
 * cölr 128: where the main screen's buttons, logo and slides sit, plus the
 * pilot panel's two text colours.
 *
 * PE: 004c6750 [cölr 128 reader, no Ghidra function symbol] — subset, we
 * read the fields the main screen needs; the record also carries the
 * dialog and port-screen colours (docs/re/main-menu.md).
 */
int nov_menu_colr_load(nov_menu_colr_layout *out, const nov_store *store)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    int i;

    if (out == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (nov_type_parse("colr", &t) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    ref = nov_store_find(store, &t, (nov_i16)NOV_MENU_COLR_ID);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    /* Need through +0xf2 inclusive (logo/slide offsets). */
    if (blob == NULL || len < 0xf4u) {
        return NOV_ERR_FORMAT;
    }
    /*
     * PE 004c6750: BE i16 pairs at +0x72 (6 button xy),
     * logo at +0xe0/+0xe2, logo2 +0xe4/+0xe6, slides +0xe8..+0xf2.
     */
    for (i = 0; i < 6; i++) {
        out->btn_x[i] = nov_read_be16s(blob + 0x72 + (size_t)i * 4u);
        out->btn_y[i] = nov_read_be16s(blob + 0x74 + (size_t)i * 4u);
    }
    out->logo_x = nov_read_be16s(blob + 0xe0);
    out->logo_y = nov_read_be16s(blob + 0xe2);
    out->logo2_x = nov_read_be16s(blob + 0xe4);
    out->logo2_y = nov_read_be16s(blob + 0xe6);
    for (i = 0; i < 3; i++) {
        out->slide_x[i] = nov_read_be16s(blob + 0xe8 + (size_t)i * 4u);
        out->slide_y[i] = nov_read_be16s(blob + 0xea + (size_t)i * 4u);
    }
    /*
     * Colours are 0x00RRGGBB quads. The block after the font name and size
     * holds the pilot panel's pair: the value colour then the label colour
     * one step down from it. CE sets them to full and half red.
     */
    out->text_bright = nov_read_be32(blob + 0x4e) & 0x00ffffffu;
    out->text_dim = nov_read_be32(blob + 0x52) & 0x00ffffffu;
    out->loaded = 1;
    return NOV_OK;
}

/*
 * Main-screen hotkey -> action.
 *
 * PE: FUN_004872a0 [MainScreenHotkeys] — close, `c` is ours (a Continue
 * alias for Open) and the PE also has the `x` debug control-bit prompt.
 */
int nov_menu_hotkey_to_action(int ch)
{
    if (ch >= 'A' && ch <= 'Z') {
        ch = ch - 'A' + 'a';
    }
    if (ch == 'n') {
        return NOV_MENU_NEW;
    }
    if (ch == 'o' || ch == 'c') {
        /*
         * PE: o = open pilot; c = clean-room Continue alias. The PE's
         * 'o' arm is additionally suppressed while scancode 0x1f or
         * 0x26 is physically down — a modifier this ch-only mapping has
         * no access to, recorded for its adopter.
         */
        return NOV_MENU_OPEN;
    }
    if (ch == 'q') {
        return NOV_MENU_QUIT;
    }
    if (ch == 'e') {
        return NOV_MENU_RESUME;
    }
    if (ch == 'p') {
        return NOV_MENU_PREFS;
    }
    if (ch == 'a') {
        return NOV_MENU_ABOUT;
    }
    return -1;
}

/*
 * Wrap a keyboard selection index.
 *
 * PE: none — an engine keyboard aid. The PE's main screen has hotkeys and
 * the mouse only; nothing on it is arrow-navigable.
 */
int nov_menu_nav(int selected, int delta, int n_items)
{
    int s;
    if (n_items <= 0) {
        return 0;
    }
    s = selected % n_items;
    if (s < 0) {
        s += n_items;
    }
    if (delta == 0) {
        return s;
    }
    if (delta > 0) {
        return (s + 1) % n_items;
    }
    return (s + n_items - 1) % n_items;
}

/*
 * What each main-screen action does, given the current pilot state. Pure:
 * no I/O, no SDL, so the branches can be tested.
 *
 * PE: FUN_00486ed0 [MainScreenAction] — subset, the decision half. The PE
 * runs the dialogs, sounds and universe setup inline in the same switch.
 */
void nov_menu_decide(int action,
                     int pilot_loaded,
                     int save_exists,
                     int confirm_new,
                     nov_menu_decision *out)
{
    if (out == NULL) {
        return;
    }
    memset(out, 0, sizeof(*out));

    if (action == NOV_MENU_QUIT) {
        /* PE FUN_00486ed0 param 2: DAT_00596d39 = 1 (leave main screen). */
        out->quit = 1;
        return;
    }

    if (action == NOV_MENU_NEW) {
        /*
         * PE param 0: if pilot already loaded (DAT_00596d28), confirm via
         * STR# 0x8c index 8; only then FUN_00489d70 new pilot + enter.
         * If no pilot loaded, start immediately.
         */
        if (pilot_loaded && !confirm_new) {
            out->wait_confirm_new = 1;
            return;
        }
        /*
         * PE stays on the main screen after FUN_00489d70 (pilot panel +
         * rollover appear); Enter Ship is a separate action.
         */
        out->start_new = 1;
        return;
    }

    if (action == NOV_MENU_OPEN) {
        /*
         * PE param 1 calls the system file dialog (004c9e90)
         * unconditionally — an empty Pilots/ still opens a picker the user
         * can cancel. open_failed_no_save is reported alongside so callers
         * can note the empty list. On success PE prepares the universe but
         * STAYS on the main screen; Enter Ship (e) then enters space.
         */
        out->open_save = 1;
        if (!save_exists) {
            out->open_failed_no_save = 1;
        }
        return;
    }

    if (action == NOV_MENU_RESUME) {
        /*
         * PE param 3 / hotkey e: if no pilot or pilot dead → beep+redraw;
         * else FUN_00489210 enter game with in-memory pilot.
         */
        if (!pilot_loaded) {
            out->resume_blocked = 1;
            return;
        }
        out->resume = 1;
        out->enter_space = 1;
        return;
    }

    if (action == NOV_MENU_PREFS) {
        /* PE param 4: FUN_00488650 prefs dialog DLOG 0xfa3. */
        out->open_prefs = 1;
        return;
    }

    if (action == NOV_MENU_ABOUT) {
        /* PE param 5–6: FUN_00486120 about/calendar path. */
        out->open_about = 1;
        return;
    }
}

/*
 * PE: none — the PE names pilot files through GetOpenFileNameA /
 * GetSaveFileNameA (FUN_004c9e90); this default slot is ours.
 */
void nov_menu_save_path(char *out, size_t out_sz, const char *game_root)
{
    const char *root = (game_root && game_root[0]) ? game_root : "EV Nova";
    if (out == NULL || out_sz == 0) {
        return;
    }
    snprintf(out, out_sz, "%s/Pilots/%s", root, NOV_MENU_SAVE_SLOT);
}

/*
 * PE: none — the PE never probes for a pilot file: Open opens the system
 * file dialog unconditionally, empty folder or not.
 */
int nov_menu_save_exists(const char *game_root)
{
    char path[512];
    FILE *f;
    nov_menu_save_path(path, sizeof(path), game_root);
    f = fopen(path, "rb");
    if (f == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}

/*
 * PE: none — the PE never scales the title art; it centres the 1024x768
 * PICT and nudges positions by +/-60 px on small windows (FUN_00488380).
 * We stretch instead so the buttons stay on the art at any window size.
 */
static void scale_pe_xy(int view_w, int view_h, int pe_x, int pe_y, int *ox, int *oy)
{
    /*
     * PE design rect is 1024×768 (title PICT 8000). cölr offsets are relative
     * to title origin (center−512, center−384) which is (0,0) on that rect.
     */
    if (ox) {
        *ox = (int)((long)pe_x * (long)view_w / 1024L);
    }
    if (oy) {
        *oy = (int)((long)pe_y * (long)view_h / 768L);
    }
}

/*
 * Where the six main-screen buttons land, from cölr 128 when it loaded and
 * from a two-column grid when it did not.
 *
 * PE: FUN_004873b0 [MainScreenCompose] — close, positions and the button
 * order are the PE's; the scaling and the no-cölr fallback are ours.
 */
void nov_menu_layout_buttons6(int view_w,
                              int view_h,
                              const nov_menu_colr_layout *colr,
                              const int (*sizes)[2],
                              nov_menu_btn_rect out_rects[6])
{
    static const int k_def[6][2] = {
        {120, 61}, {99, 60}, {100, 60}, {120, 60}, {99, 61}, {98, 60}};
    int i;
    int w[6];
    int h[6];

    if (out_rects == NULL) {
        return;
    }
    if (view_w < 160) {
        view_w = 160;
    }
    if (view_h < 160) {
        view_h = 160;
    }
    for (i = 0; i < 6; i++) {
        w[i] = (sizes && sizes[i][0] > 20) ? sizes[i][0] : k_def[i][0];
        h[i] = (sizes && sizes[i][1] > 12) ? sizes[i][1] : k_def[i][1];
        /* Scale button art with view if using PE design coords. */
        if (colr != NULL && colr->loaded) {
            w[i] = (int)((long)w[i] * (long)view_w / 1024L);
            h[i] = (int)((long)h[i] * (long)view_h / 768L);
            if (w[i] < 40) {
                w[i] = 40;
            }
            if (h[i] < 20) {
                h[i] = 20;
            }
        }
    }

    if (colr != NULL && colr->loaded) {
        for (i = 0; i < 6; i++) {
            int x;
            int y;
            scale_pe_xy(view_w, view_h, colr->btn_x[i], colr->btn_y[i], &x, &y);
            out_rects[i].x = x;
            out_rects[i].y = y;
            out_rects[i].w = w[i];
            out_rects[i].h = h[i];
        }
        return;
    }

    /* Fallback: two columns under mid-title (left 0–2, right 3–5). */
    {
        int gap = 10;
        int y0 = view_h / 2 + 36;
        int total_h = h[0] + h[1] + h[2] + 2 * gap;
        int left_max = w[0];
        int right_max = w[3];
        int col_gap = 40;
        int block_w;
        int x_left;
        int x_right;
        int y;

        if (w[1] > left_max) {
            left_max = w[1];
        }
        if (w[2] > left_max) {
            left_max = w[2];
        }
        if (w[4] > right_max) {
            right_max = w[4];
        }
        if (w[5] > right_max) {
            right_max = w[5];
        }
        block_w = left_max + col_gap + right_max;
        if (y0 + total_h > view_h - 20) {
            y0 = view_h - 20 - total_h;
        }
        if (y0 < 20) {
            y0 = 20;
        }
        x_left = (view_w - block_w) / 2;
        x_right = x_left + left_max + col_gap;
        y = y0;
        for (i = 0; i < 3; i++) {
            out_rects[i].x = x_left + (left_max - w[i]) / 2;
            out_rects[i].y = y;
            out_rects[i].w = w[i];
            out_rects[i].h = h[i];
            out_rects[i + 3].x = x_right + (right_max - w[i + 3]) / 2;
            out_rects[i + 3].y = y;
            out_rects[i + 3].w = w[i + 3];
            out_rects[i + 3].h = h[i + 3];
            y += h[i] + gap;
        }
    }
}

/*
 * PE: FUN_00475e20 [SpritePtInMask] — match: the hit is the button
 * art's pixel mask, so the gaps between the shaped buttons are misses;
 * a button with no art falls back to its rectangle.
 */
int nov_menu_hit_button6(int mx,
                         int my,
                         const nov_menu_btn_rect rects[6],
                         const struct nov_sprite *sprites)
{
    int i;
    if (rects == NULL) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        const nov_sprite *sp;
        const nov_u8 *fr;
        int sx;
        int sy;
        int x1 = rects[i].x;
        int y1 = rects[i].y;
        /* The PE's bounds test (FUN_00475e20) is INCLUSIVE at both
         * ends, so the right and bottom edge pixel is inside. */
        int x2 = x1 + rects[i].w;
        int y2 = y1 + rects[i].h;

        if (!(mx >= x1 && mx <= x2 && my >= y1 && my <= y2)) {
            continue;
        }
        sp = sprites != NULL ? &sprites[i] : NULL;
        if (sp == NULL || sp->pixels == NULL || sp->width <= 0 ||
            sp->height <= 0 || (fr = nov_sprite_frame(sp, 0)) == NULL) {
            return i; /* no mask available — rect hit */
        }
        sx = (mx - x1) * sp->width / rects[i].w;
        sy = (my - y1) * sp->height / rects[i].h;
        if (sx >= 0 && sx < sp->width && sy >= 0 && sy < sp->height &&
            fr[((size_t)sy * (size_t)sp->width + (size_t)sx) * 4u + 3u] !=
                0) {
            return i;
        }
    }
    return -1;
}

/*
 * Stagger the three slide strips so they start one after another.
 *
 * PE: FUN_0048bc90 [MainScreenLoadAnims] — match, including the x87
 * half-even rint that turns CE's 11/10/11 frame counts into -1, -6, -11.
 */
void nov_menu_anim_init(nov_menu_anim *a,
                        const int slide_max[3],
                        int logo_max)
{
    int i;
    if (a == NULL) {
        return;
    }
    memset(a, 0, sizeof(*a));
    for (i = 0; i < 3; i++) {
        a->slide_max[i] = (slide_max && slide_max[i] > 0) ? slide_max[i] : 1;
    }
    a->logo_max = logo_max > 0 ? logo_max : 1;
    /*
     * PE MainScreenLoadAnims stagger: slide0 = -1;
     * slide[i] = rint(slide[i-1] − slide_max[i-1] * 0.5) — x87 half-even
     * (CE counts 11/10/11 → −1, −6, −11).
     */
    a->slide_frame[0] = -1;
    for (i = 1; i < 3; i++) {
        double prev = (double)a->slide_frame[i - 1];
        double step = (double)a->slide_max[i - 1] * 0.5;
        a->slide_frame[i] = (int)rint(prev - step);
    }
    a->logo_frame = 0;
    a->slide_done = 0;
    a->last_slide_ms = 0;
    a->last_logo_ms = 0;
}

/* Mac tick (1/60 s) in ms: PE MainScreenAnimTick advances on tick edges. */
#define NOV_MENU_TICK_MS 17u
/* Logo reroll period: 5 ticks (MainScreenAnimTick DAT_007d2550 + 5). */
#define NOV_MENU_LOGO_MS 83u

/*
 * Advance the slides one frame per Mac tick and reroll the logo every
 * five, reporting the slide edges the sound cues hang off.
 *
 * PE: FUN_0048bfb0 [MainScreenAnimTick] — close, the rates and the
 * do-while reroll are the PE's; we run off a millisecond clock rather than
 * TickCount, and `skip_anim` stands in for the PE's 32000 "done" sentinel.
 */
void nov_menu_anim_tick_ev(nov_menu_anim *a,
                           unsigned now_ms,
                           int skip_anim,
                           nov_menu_anim_ev *ev)
{
    int i;
    int all_done;
    if (ev != NULL) {
        memset(ev, 0, sizeof(*ev));
    }
    if (a == NULL) {
        return;
    }
    if (skip_anim) {
        /* PE click snap: positions → 32000-style done, no sounds. */
        for (i = 0; i < 3; i++) {
            a->slide_frame[i] = a->slide_max[i];
        }
        a->slide_done = 1;
        return;
    }
    /* Logo: every 5 ticks pick a random frame ≠ previous (do-while). */
    if (a->last_logo_ms == 0) {
        a->last_logo_ms = now_ms;
    }
    if (now_ms >= a->last_logo_ms + NOV_MENU_LOGO_MS && a->logo_max > 1) {
        int prev = a->logo_frame;
        a->last_logo_ms = now_ms;
        do {
            a->logo_frame = rand() % a->logo_max;
        } while (a->logo_frame == prev);
    }
    /* Slides: +1 frame per 1/60 s tick, all three in the same tick. */
    if (a->last_slide_ms == 0) {
        a->last_slide_ms = now_ms;
    }
    while (!a->slide_done && now_ms >= a->last_slide_ms + NOV_MENU_TICK_MS) {
        a->last_slide_ms += NOV_MENU_TICK_MS;
        all_done = 1;
        for (i = 0; i < 3; i++) {
            if (a->slide_frame[i] < a->slide_max[i]) {
                /* The PE tests frame == 0 BEFORE incrementing, so the
                 * start cue fires a tick earlier than an after-test. */
                if (ev != NULL && a->slide_frame[i] == 0) {
                    ev->slide_started[i] = 1; /* PE snd 602 vol 50 */
                }
                a->slide_frame[i]++;
                if (ev != NULL && a->slide_frame[i] == a->slide_max[i]) {
                    ev->slide_finished[i] = 1; /* PE snd 603 vol 50 */
                }
            }
            if (a->slide_frame[i] < a->slide_max[i]) {
                all_done = 0;
            }
        }
        if (all_done) {
            a->slide_done = 1;
            break;
        }
        /* Cap catch-up if the clock jumped (e.g. debug pause). */
        if (now_ms > a->last_slide_ms + 500u) {
            a->last_slide_ms = now_ms;
        }
    }
}

/* PE: none — back-compat wrapper for callers that want no events. */
void nov_menu_anim_tick(nov_menu_anim *a, unsigned now_ms, int skip_anim)
{
    nov_menu_anim_tick_ev(a, now_ms, skip_anim, NULL);
}

/*
 * Start the rollover panel on the neutral frame, or fully lit when the
 * main screen is entered with the animation already skipped.
 *
 * PE: FUN_0048c210 [MainScreenHoverTick] — subset, the boot-with-pilot
 * pre-set of level 32.
 */
void nov_menu_hover_init(nov_menu_hover *h, int neutral_frame, int lit)
{
    if (h == NULL) {
        return;
    }
    h->cur = neutral_frame;
    h->level = lit ? NOV_MENU_HOVER_MAX : 0;
    h->last_ms = 0;
}

/*
 * One rollover evaluation: fade in on the current target, fade out before
 * switching, switch at zero. Full fade-in is about eight ticks.
 *
 * PE: FUN_0048c210 [MainScreenHoverTick] — close, the +/-4 steps and the
 * one-step-per-tick rate are the PE's; the PE only takes the fade-out path
 * in 16-bit colour, and it does the pixel-mask hit test itself.
 */
void nov_menu_hover_tick(nov_menu_hover *h,
                         unsigned now_ms,
                         int hit,
                         int neutral_frame,
                         int slides_done)
{
    int target;
    if (h == NULL) {
        return;
    }
    /*
     * The rollover stays dark until every slide has landed (PE's
     * three-way slide_frame < slide_max test): no glow while the
     * screen is still assembling itself.
     */
    if (!slides_done) {
        h->level = 0;
        return;
    }
    /* PE MainScreenHoverTick: at most one step per tick. */
    if (h->last_ms != 0 && now_ms < h->last_ms + NOV_MENU_TICK_MS) {
        return;
    }
    h->last_ms = now_ms;
    target = hit >= 0 ? hit : neutral_frame;
    if (target == h->cur) {
        if (h->level < NOV_MENU_HOVER_MAX) {
            h->level += NOV_MENU_HOVER_STEP;
        }
    } else if (h->level > 0) {
        /* Fade out on the old target before switching (16-bit path). */
        h->level -= NOV_MENU_HOVER_STEP;
    } else {
        h->cur = target;
    }
    if (h->level < 0) {
        h->level = 0;
    }
}

/*
 * One uniform cover transform for the title art and every position taken
 * from cölr 128, so nothing drifts off the art.
 *
 * PE: none — the PE draws the 1024x768 title unscaled at window centre
 * minus (512, 384) (FUN_00488380).
 */
void nov_menu_xform_cover(int view_w, int view_h, nov_menu_xform *out)
{
    float sx;
    float sy;
    if (out == NULL) {
        return;
    }
    if (view_w < 1) {
        view_w = 1;
    }
    if (view_h < 1) {
        view_h = 1;
    }
    sx = (float)view_w / 1024.0f;
    sy = (float)view_h / 768.0f;
    out->scale = sx > sy ? sx : sy;
    /* PE: origin = window center − (512, 384); engine scales uniformly. */
    out->ox = (float)view_w / 2.0f - 512.0f * out->scale;
    out->oy = (float)view_h / 2.0f - 384.0f * out->scale;
}

/* PE: none — applies the cover transform above. */
void nov_menu_xform_apply(const nov_menu_xform *x,
                          int pe_x,
                          int pe_y,
                          int *out_x,
                          int *out_y)
{
    if (x == NULL) {
        return;
    }
    if (out_x != NULL) {
        *out_x = (int)(x->ox + (float)pe_x * x->scale + 0.5f);
    }
    if (out_y != NULL) {
        *out_y = (int)(x->oy + (float)pe_y * x->scale + 0.5f);
    }
}

/*
 * A button appears only once its own slide has finished.
 *
 * PE: FUN_004873b0 [MainScreenCompose] — match.
 */
int nov_menu_anim_btn_visible(const nov_menu_anim *a, int btn_index)
{
    int group;
    if (a == NULL || btn_index < 0 || btn_index >= 6) {
        return 0;
    }
    /* PE FUN_004873b0: buttons 0&3 ← slide0, 1&4 ← slide1, 2&5 ← slide2. */
    group = btn_index % 3;
    return a->slide_frame[group] >= a->slide_max[group];
}

/*
 * PE: FUN_0048c3c0 [MainScreenDrawAnims] — subset, the range clamp; the
 * frame itself is picked by the tick.
 */
int nov_menu_anim_logo_frame(const nov_menu_anim *a)
{
    if (a == NULL || a->logo_max <= 0) {
        return 0;
    }
    if (a->logo_frame < 0) {
        return 0;
    }
    if (a->logo_frame >= a->logo_max) {
        return a->logo_max - 1;
    }
    return a->logo_frame;
}

/*
 * PE: FUN_0048c3c0 [MainScreenDrawAnims] — match, a slide is drawn while
 * 0 <= frame < max and hidden once the tick parks it past the end.
 */
int nov_menu_anim_slide_draw_frame(const nov_menu_anim *a, int slide_index)
{
    int f;
    if (a == NULL || slide_index < 0 || slide_index >= 3) {
        return -1;
    }
    f = a->slide_frame[slide_index];
    /* PE FUN_0048c3c0: draw while 0 <= frame < max; hide after done (32000). */
    if (f < 0 || f >= a->slide_max[slide_index]) {
        return -1;
    }
    return f;
}
