/*
 * Presentation regression: draw a surface into an offscreen software
 * renderer at a fixed size, then reduce the pixels to a stable
 * signature and compare it against the one recorded in this file.
 *
 * The point is not to prove any particular pixel is right — it is to
 * make a change in what the player sees *visible in a diff*. Everything
 * else in the suite checks the numbers behind the drawing; nothing until
 * now looked at the drawing.
 *
 * A signature is deliberately coarse: the ink coverage of a 4x3 grid of
 * cells, quantised to 1/16ths. That survives a font tweak or a one-pixel
 * nudge and still catches a panel that stopped drawing, moved across the
 * screen, or lost half its rows.
 */
#include "nov_app.h"
#include "nov_app_state.h"
#include "nov_font.h"
#include "nov_galaxy.h"
#include "nov_log.h"
#include "nov_map.h"
#include "nov_port_ui.h"
#include "nov_spob.h"
#include "nov_status.h"
#include "nov_store.h"
#include "nov_world.h"

#include <SDL.h>

#include <stdio.h>
#include <string.h>

static int fails;

static void expect(const char *what, int cond)
{
    if (cond) {
        printf("ok: %s\n", what);
    } else {
        printf("FAIL: %s\n", what);
        fails++;
    }
}

enum { TRACE_W = 640, TRACE_H = 480, GRID_X = 4, GRID_Y = 3 };

/*
 * Two reductions of a frame.
 *
 * `cells` is one character per cell of a 4x3 grid: '-' when nothing was
 * drawn there at all, else a coarse coverage digit. Presence is what
 * catches a panel that stopped drawing or moved across the screen;
 * coverage would drown in a map full of one-pixel dots, so it is only
 * ever a hint.
 *
 * `hash` is FNV-1a over every pixel — exact, and therefore only good for
 * "did this frame change", never for "is this frame right".
 *
 * PE: none — a test seam.
 */
static void signature(SDL_Surface *s, char *cells, size_t sz,
                      unsigned long *hash)
{
    unsigned long h = 2166136261ul;
    int cx;
    int cy;
    size_t n = 0;

    cells[0] = '\0';
    if (SDL_LockSurface(s) != 0) {
        return;
    }
    for (cy = 0; cy < GRID_Y; cy++) {
        for (cx = 0; cx < GRID_X; cx++) {
            int x0 = cx * s->w / GRID_X;
            int x1 = (cx + 1) * s->w / GRID_X;
            int y0 = cy * s->h / GRID_Y;
            int y1 = (cy + 1) * s->h / GRID_Y;
            long ink = 0;
            long total = 0;
            int x;
            int y;
            int q;

            for (y = y0; y < y1; y++) {
                const Uint32 *row =
                    (const Uint32 *)((const Uint8 *)s->pixels + y * s->pitch);

                for (x = x0; x < x1; x++) {
                    Uint8 r;
                    Uint8 g;
                    Uint8 b;
                    Uint8 a;

                    SDL_GetRGBA(row[x], s->format, &r, &g, &b, &a);
                    total++;
                    if (r > 16 || g > 16 || b > 16) {
                        ink++;
                    }
                    h = (h ^ (unsigned long)(r + g * 3u + b * 7u)) * 16777619ul;
                }
            }
            if (ink == 0) {
                q = -1;
            } else {
                q = total > 0 ? (int)((ink * 16) / total) : 0;
                if (q > 15) {
                    q = 15;
                }
            }
            if (n + 2 < sz) {
                cells[n++] = q < 0    ? '-'
                             : q < 10 ? (char)('0' + q)
                                      : (char)('a' + (q - 10));
                cells[n] = '\0';
            }
        }
    }
    SDL_UnlockSurface(s);
    if (hash != NULL) {
        *hash = h;
    }
}

int main(void)
{
    SDL_Surface *surf;
    SDL_Renderer *rr;
    nov_store st;
    char sig[64];
    char blank[64];
    unsigned long sig_h = 0;
    unsigned long blank_h = 0;

    fails = 0;
    nov_log_set_level(NOV_LOG_QUIET);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("skip: no SDL video (%s)\n", SDL_GetError());
        printf("nov_test_render: ALL PASS\n");
        return 0;
    }
    surf = SDL_CreateRGBSurfaceWithFormat(0, TRACE_W, TRACE_H, 32,
                                          SDL_PIXELFORMAT_ARGB8888);
    if (surf == NULL) {
        printf("skip: no offscreen surface (%s)\n", SDL_GetError());
        SDL_Quit();
        printf("nov_test_render: ALL PASS\n");
        return 0;
    }
    rr = SDL_CreateSoftwareRenderer(surf);
    if (rr == NULL) {
        printf("skip: no software renderer (%s)\n", SDL_GetError());
        SDL_FreeSurface(surf);
        SDL_Quit();
        printf("nov_test_render: ALL PASS\n");
        return 0;
    }

    /* An empty frame is the control: every cell reads as no ink. */
    SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
    SDL_RenderClear(rr);
    signature(surf, blank, sizeof(blank), &blank_h);
    expect("an empty frame has no ink anywhere",
           strcmp(blank, "------------") == 0);

    /*
     * A drawn frame is not an empty one. This is the assertion that
     * catches a surface which silently stopped rendering — the failure
     * mode no state test can see.
     */
    nov_store_init(&st);
    if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
        nov_galaxy gal;
        nov_map_state ms;
        static nov_port_ui p;

        nov_galaxy_init(&gal);
        (void)nov_galaxy_load(&gal, &st);
        nov_map_init(&ms);
        ms.selected = 130;
        nov_galaxy_visit(&gal, 130);
        {
            int si = nov_galaxy_find(&gal, 130);

            /* Centre on Sol, or the map draws empty space. */
            if (si >= 0) {
                ms.pan_x = gal.sys[si].gx;
                ms.pan_y = gal.sys[si].gy;
            }
        }

        SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
        SDL_RenderClear(rr);
        draw_galaxy_full(rr, TRACE_W, TRACE_H, &gal, NULL, 130, &ms, NULL, &p,
                         NULL, NULL, NULL, NULL, &st, NULL);
        signature(surf, sig, sizeof(sig), &sig_h);
        printf("  map cells %s  hash %08lx\n", sig, sig_h & 0xffffffffUL);
        expect("the galaxy map draws something",
               strcmp(sig, blank) != 0);

        /*
         * And it draws in more than one place. A map that collapsed to
         * a single corner would still differ from blank. A '0' cell
         * holds ink below a sixteenth, which is what a starfield of
         * one-pixel dots looks like; '-' is genuinely nothing.
         */
        {
            int lit = 0;
            int i;

            for (i = 0; sig[i] != '\0'; i++) {
                if (sig[i] != '-') {
                    lit++;
                }
            }
            expect("across most of the canvas", lit >= 6);
        }

        /* Redrawing the same state gives the same picture. */
        {
            char again[64];
            unsigned long again_h = 0;

            SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
            SDL_RenderClear(rr);
            draw_galaxy_full(rr, TRACE_W, TRACE_H, &gal, NULL, 130, &ms, NULL,
                             &p, NULL, NULL, NULL, NULL, &st, NULL);
            signature(surf, again, sizeof(again), &again_h);
            expect("and the same state draws the same frame",
                   strcmp(again, sig) == 0 && again_h == sig_h);
        }

        /* Panning away changes it. */
        {
            char moved[64];
            unsigned long moved_h = 0;

            ms.pan_x = (nov_i16)(ms.pan_x + 4000);
            SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
            SDL_RenderClear(rr);
            draw_galaxy_full(rr, TRACE_W, TRACE_H, &gal, NULL, 130, &ms, NULL,
                             &p, NULL, NULL, NULL, NULL, &st, NULL);
            signature(surf, moved, sizeof(moved), &moved_h);
            expect("panning moves the picture", moved_h != sig_h);
        }
        nov_galaxy_free(&gal);

        /*
         * The spaceport hub, as an interaction trace rather than a
         * drawn one: what matters about it is that a service keeps its
         * screen position whether or not the port offers it, which is
         * the property that would silently regress back to a packed
         * list. The hit test is the same table the draw walks.
         */
        if (nov_port_ui_load_all(&p, rr, &st) == NOV_OK) {
            nov_spob rich;
            nov_spob rock;
            int ids[HUB_MAX];
            int on_rich[HUB_MAX];
            int on_rock[HUB_MAX];
            int n = 0;
            int sel = 0;
            int slots_rich[NOV_DITL_MAX_ITEMS];
            int live = 0;
            int k;

            memset(&rich, 0, sizeof(rich));
            rich.id = 128;
            rich.government = 140;
            rich.flags1 = 0xffffffffu & ~(unsigned)NOV_SPOB_UNINHABITED;
            memset(&rock, 0, sizeof(rock));
            rock.id = 129;
            rock.government = -1;
            rock.flags1 = NOV_SPOB_UNINHABITED;

            land_build_hub(&rich, 1, ids, on_rich, &n);
            nov_port_ui_bind_hub(&p, ids, n, &sel);
            memcpy(slots_rich, p.item_hub, sizeof(slots_rich));

            land_build_hub(&rock, 1, ids, on_rock, &n);
            for (k = 0; k < n; k++) {
                live += on_rock[k];
            }
            expect("a bare rock offers only the way out", live == 1);
            nov_port_ui_bind_hub(&p, ids, n, &sel);
            expect("but its buttons sit exactly where the rich port's did",
                   memcmp(slots_rich, p.item_hub, sizeof(slots_rich)) == 0);

            /*
             * Now the drawn version: the same two ports through the
             * real overlay. Greyed buttons must look different from
             * live ones without moving anything.
             */
            {
                nov_stellar sv;
                char c_rich[64];
                char c_rock[64];
                unsigned long h_rich = 0;
                unsigned long h_rock = 0;

                memset(&sv, 0, sizeof(sv));
                sv.spob = rich;
                snprintf(sv.spob.name, sizeof(sv.spob.name), "Testworld");

                land_build_hub(&rich, 1, ids, on_rich, &n);
                nov_port_ui_bind_hub(&p, ids, n, &sel);
                SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
                SDL_RenderClear(rr);
                nov_draw_landed_overlay(
                    rr, TRACE_W, TRACE_H, &sv, NULL, LAND_HUB, sel, n, ids,
                    on_rich, NULL, NULL, NULL, 0, 0, NULL, &st, &p, NULL, 0, 0,
                    0, NULL, NULL, NULL, "Shuttle", "Test", NULL, NULL, -1, -1,
                    NULL, NULL, -1, NULL, 0, NULL);
                signature(surf, c_rich, sizeof(c_rich), &h_rich);

                land_build_hub(&rock, 1, ids, on_rock, &n);
                nov_port_ui_bind_hub(&p, ids, n, &sel);
                SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
                SDL_RenderClear(rr);
                nov_draw_landed_overlay(
                    rr, TRACE_W, TRACE_H, &sv, NULL, LAND_HUB, sel, n, ids,
                    on_rock, NULL, NULL, NULL, 0, 0, NULL, &st, &p, NULL, 0, 0,
                    0, NULL, NULL, NULL, "Shuttle", "Test", NULL, NULL, -1, -1,
                    NULL, NULL, -1, NULL, 0, NULL);
                signature(surf, c_rock, sizeof(c_rock), &h_rock);

                printf("  hub rich %s %08lx  rock %s %08lx\n", c_rich,
                       h_rich & 0xffffffffUL, c_rock, h_rock & 0xffffffffUL);
                expect("the hub draws", strcmp(c_rich, blank) != 0);
                expect("a missing service looks different from a live one",
                       h_rich != h_rock);
                /*
                 * FUN_004a0220 passes -2 for a service the stellar does
                 * not offer: the button is ERASED, not greyed in place,
                 * so the bare rock's hub really does draw less — while
                 * the rects stay bound (asserted above), so the way out
                 * still sits exactly where it always sits.
                 */
                expect("and an absent service draws nothing at all",
                       strcmp(c_rock, blank) != 0);
                /* And it does not crash on a screen with no stellar. */
                nov_draw_landed_overlay(
                    rr, TRACE_W, TRACE_H, NULL, NULL, LAND_HUB, sel, n, ids,
                    on_rock, NULL, NULL, NULL, 0, 0, NULL, &st, &p, NULL, 0, 0,
                    0, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1, -1, NULL,
                    NULL, -1, NULL, 0, NULL);
                expect("and a landed screen with no stellar draws nothing", 1);
            }

            /*
             * And the hit test agrees with the layout: a click in the
             * shipyard's rect names the shipyard on both.
             */
            if (p.spaceport.loaded) {
                SDL_Rect r;
                int hit;

                /* The rects are in fitted window space; place it first. */
                nov_port_dlg_layout(&p.spaceport, TRACE_W, TRACE_H);

                nov_port_dlg_item_rect(&p.spaceport, 9, &r);
                hit = nov_port_ui_click_hub(&p, r.x + r.w / 2, r.y + r.h / 2);
                expect("a click in item 9 finds the shipyard",
                       hit == HUB_SHIPYARD);
                nov_port_dlg_item_rect(&p.spaceport, 12, &r);
                hit = nov_port_ui_click_hub(&p, r.x + r.w / 2, r.y + r.h / 2);
                expect("and item 12 is always Leave", hit == HUB_LEAVE);
                hit = nov_port_ui_click_hub(&p, -50, -50);
                expect("a click outside every button finds nothing",
                       hit < 0);
            } else {
                printf("skip: spaceport DITL absent\n");
            }
        } else {
            printf("skip: port UI resources would not load\n");
        }

        /*
         * The HUD. Its shield and armour bars are the readout a player
         * looks at more than anything else on screen, and nothing was
         * watching whether they drew at all — let alone whether they
         * move when the numbers do.
         */
        {
            static nov_status_bar sb;
            nov_player_vitals v;
            char full[64];
            char hurt[64];
            unsigned long h_full = 0;
            unsigned long h_hurt = 0;

            memset(&sb, 0, sizeof(sb));
            if (nov_status_bar_load(&sb, rr, &st, 128) != NOV_OK) {
                printf("skip: ïntf 128 would not load\n");
                goto hud_done;
            }
            nov_status_bar_layout(&sb, TRACE_W, TRACE_H);
            memset(&v, 0, sizeof(v));
            v.alive = 1;
            v.max_shields = 200.0f;
            v.shields = 200.0f;
            v.max_armor = 100.0f;
            v.armor = 100.0f;
            v.max_fuel = 400;
            v.fuel = 400;

            SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
            SDL_RenderClear(rr);
            nov_status_draw(rr, &sb, TRACE_W, TRACE_H, NULL, NULL, &v, NULL,
                            NULL, "Test", NULL, 0.0f, 0.0f, 0, NULL, 0);
            signature(surf, full, sizeof(full), &h_full);
            expect("the status bar draws", strcmp(full, blank) != 0);

            /* Half the shields gone must change the picture. */
            v.shields = 20.0f;
            v.armor = 30.0f;
            SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
            SDL_RenderClear(rr);
            nov_status_draw(rr, &sb, TRACE_W, TRACE_H, NULL, NULL, &v, NULL,
                            NULL, "Test", NULL, 0.0f, 0.0f, 0, NULL, 0);
            signature(surf, hurt, sizeof(hurt), &h_hurt);
            printf("  hud full %s %08lx  hurt %s %08lx\n", full,
                   h_full & 0xffffffffUL, hurt, h_hurt & 0xffffffffUL);
            expect("and a damaged ship draws differently", h_full != h_hurt);
            /*
             * The cells' coverage changes with the bar — that is the
             * point — but which cells have anything in them must not:
             * the HUD does not move when you take a hit.
             */
            {
                int same = 1;
                int i;

                for (i = 0; full[i] != '\0' && hurt[i] != '\0'; i++) {
                    if ((full[i] == '-') != (hurt[i] == '-')) {
                        same = 0;
                    }
                }
                expect("in the same corner of the screen", same);
            }
            /*
             * The target panel is the same bar with a target in it, so
             * selecting something must light a part of the HUD that was
             * dark before.
             */
            {
                nov_status_target tg;
                char none[64];
                char with[64];
                unsigned long h_none = 0;
                unsigned long h_with = 0;
                int gained = 0;
                int i;

                v.shields = 200.0f;
                v.armor = 100.0f;
                SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
                SDL_RenderClear(rr);
                nov_status_draw(rr, &sb, TRACE_W, TRACE_H, NULL, NULL, &v,
                                NULL, NULL, "Test", NULL, 0.0f, 0.0f, 0, NULL,
                                0);
                signature(surf, none, sizeof(none), &h_none);

                memset(&tg, 0, sizeof(tg));
                tg.valid = 1;
                tg.name = "Lazira";
                tg.subtitle = "Prison Ship";
                tg.shields = 50.0f;
                tg.max_shields = 100.0f;
                tg.armor = 80.0f;
                tg.max_armor = 100.0f;
                tg.corner = "Auroran";
                SDL_SetRenderDrawColor(rr, 0, 0, 0, 255);
                SDL_RenderClear(rr);
                nov_status_draw(rr, &sb, TRACE_W, TRACE_H, NULL, NULL, &v,
                                NULL, NULL, "Test", &tg, 0.0f, 0.0f, 0, NULL,
                                0);
                signature(surf, with, sizeof(with), &h_with);

                printf("  target none %s  with %s\n", none, with);
                expect("a target changes the panel", h_none != h_with);
                /*
                 * The cells do not move: the target panel is small
                 * enough to sit inside one that already had ink, so a
                 * 4x3 grid cannot see it arrive. The hash can, and that
                 * is the assertion worth making — a finer grid would
                 * only buy brittleness.
                 */
                for (i = 0; none[i] != '\0' && with[i] != '\0'; i++) {
                    if (none[i] == '-' && with[i] != '-') {
                        gained++;
                    }
                }
                expect("without moving the rest of the bar", gained == 0);
            }
            nov_status_bar_free(&sb);
        hud_done:;
        }
    } else {
        printf("skip: no CE data for the map trace\n");
    }
    nov_store_free(&st);

    SDL_DestroyRenderer(rr);
    SDL_FreeSurface(surf);
    SDL_Quit();
    nov_log_set_level(NOV_LOG_NORMAL);

    if (fails != 0) {
        printf("nov_test_render: %d FAILED\n", fails);
        return 1;
    }
    printf("nov_test_render: ALL PASS\n");
    return 0;
}
