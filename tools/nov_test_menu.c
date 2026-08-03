/*
 * PE main-screen action helpers (shipped nov_menu_*).
 * Anchors: FUN_00486ed0 / 004872a0 / 0048bc90 / cölr 128 / title PICT 8000.
 */
#include "nov_menu.h"
#include "nov_rmap.h"
#include "nov_save.h"
#include "nov_store.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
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

int main(void)
{
    nov_menu_decision d;
    char path[512];
    fails = 0;

    /* PE hotkeys n/o/q/e/p/a (and c Continue alias). */
    expect(nov_menu_hotkey_to_action('n') == NOV_MENU_NEW, "hotkey n → NEW");
    expect(nov_menu_hotkey_to_action('N') == NOV_MENU_NEW, "hotkey N → NEW");
    expect(nov_menu_hotkey_to_action('o') == NOV_MENU_OPEN, "hotkey o → OPEN");
    expect(nov_menu_hotkey_to_action('c') == NOV_MENU_OPEN, "hotkey c → OPEN");
    expect(nov_menu_hotkey_to_action('q') == NOV_MENU_QUIT, "hotkey q → QUIT");
    expect(nov_menu_hotkey_to_action('e') == NOV_MENU_RESUME, "hotkey e → RESUME");
    expect(nov_menu_hotkey_to_action('p') == NOV_MENU_PREFS, "hotkey p → PREFS");
    expect(nov_menu_hotkey_to_action('a') == NOV_MENU_ABOUT, "hotkey a → ABOUT");
    expect(nov_menu_hotkey_to_action('x') < 0, "hotkey x ignored");

    expect(nov_menu_nav(0, 1, 6) == 1, "nav down 6");
    expect(nov_menu_nav(5, 1, 6) == 0, "nav wrap down 6");
    expect(nov_menu_nav(0, -1, 6) == 5, "nav wrap up 6");

    /* PE constants exported (must match RE / main path). */
    expect(NOV_MENU_PICT_TITLE == 8000, "title PICT 8000");
    expect(NOV_MENU_PICT_SPLASH == 131, "splash PICT 131");
    expect(NOV_MENU_SPIN_BTN0 == 600, "spin btn0 = 600");
    expect(NOV_MENU_SPIN_BTN_COUNT == 6, "six buttons");
    expect(NOV_MENU_SPIN_LOGO == 606, "logo spin 606");
    expect(NOV_MENU_SPIN_SLIDE0 == 608, "slide0 spin 608");
    expect(NOV_MENU_COLR_ID == 128, "colr 128");

    /* Layout + hit-test: PE cölr positions or fallback 6-button. */
    {
        nov_menu_btn_rect r[6];
        const int sizes[6][2] = {
            {120, 61}, {99, 60}, {100, 60}, {120, 60}, {99, 61}, {98, 60}};
        int hi;
        nov_menu_layout_buttons6(1024, 768, NULL, sizes, r);
        expect(r[0].w == 120 && r[0].h == 61, "btn0 PE spin 600 size");
        expect(r[1].w == 99 && r[1].h == 60, "btn1 PE spin 601 size");
        expect(r[3].y == r[0].y, "btn3 same row as btn0 (2-col fallback)");
        hi = nov_menu_hit_button6(r[0].x + r[0].w / 2, r[0].y + r[0].h / 2, r, NULL);
        expect(hi == NOV_MENU_NEW, "hit New");
        hi = nov_menu_hit_button6(r[5].x + 2, r[5].y + 2, r, NULL);
        expect(hi == NOV_MENU_ABOUT, "hit About");
        hi = nov_menu_hit_button6(0, 0, r, NULL);
        expect(hi < 0, "miss outside");
    }

    /* Animation: stagger + visibility + tick to done. */
    {
        nov_menu_anim a;
        int smax[3] = {11, 10, 11};
        nov_menu_anim_init(&a, smax, 7);
        expect(a.slide_frame[0] == -1, "slide0 starts -1");
        /* PE rint stagger: −1 − 11·0.5 = −6.5 → −6; −6 − 10·0.5 = −11. */
        expect(a.slide_frame[1] == -6, "slide1 starts -6 (x87 half-even)");
        expect(a.slide_frame[2] == -11, "slide2 starts -11");
        expect(!nov_menu_anim_btn_visible(&a, 0), "btn0 hidden during slide");
        expect(!nov_menu_anim_btn_visible(&a, 3), "btn3 hidden during slide");
        nov_menu_anim_tick(&a, 1000u, 1); /* skip to done */
        expect(a.slide_done == 1, "skip finishes slides");
        expect(nov_menu_anim_btn_visible(&a, 0), "btn0 after slides");
        expect(nov_menu_anim_btn_visible(&a, 5), "btn5 after slides");
        expect(nov_menu_anim_slide_draw_frame(&a, 0) < 0,
               "slide not drawn when done");
    }

    /* PE tick rate: slides advance at 60 fps, not per ms. */
    {
        nov_menu_anim a;
        nov_menu_anim_ev ev;
        int smax[3] = {11, 10, 11};
        int started0 = 0;
        int finished_all = 0;
        unsigned ms;
        nov_menu_anim_init(&a, smax, 7);
        nov_menu_anim_tick_ev(&a, 1u, 0, &ev); /* arm clock base */
        expect(a.slide_frame[0] == -1, "no advance on first call");
        for (ms = 1u; ms <= 1u + 17u * 30u; ms += 17u) {
            nov_menu_anim_tick_ev(&a, ms, 0, &ev);
            if (ev.slide_started[0]) {
                started0 = 1;
            }
            if (ev.slide_finished[2]) {
                finished_all = 1;
            }
        }
        /* 30 ticks: slide0 (−1, 11 frames) done by tick 12; slide2 by ~22. */
        expect(started0 == 1, "slide0 start event fired (snd 602)");
        expect(finished_all == 1, "slide2 finish event fired (snd 603)");
        expect(a.slide_done == 1, "all slides done within 30 ticks");
        /* Sanity: after 5 ticks slide0 is at frame 4, still sliding. */
        nov_menu_anim_init(&a, smax, 7);
        nov_menu_anim_tick_ev(&a, 1u, 0, NULL);
        nov_menu_anim_tick_ev(&a, 1u + 17u * 5u, 0, NULL);
        expect(a.slide_frame[0] == 4, "slide0 frame 4 after 5 ticks");
        expect(a.slide_done == 0, "still sliding after 5 ticks");
    }

    /* Rollover hover fade (MainScreenHoverTick): ±4 per tick, 0..32. */
    {
        nov_menu_hover h;
        unsigned ms = 1000u;
        int i;
        nov_menu_hover_init(&h, 6, 0);
        expect(h.cur == 6 && h.level == 0, "hover starts neutral dark");
        /* Hover button 2: needs one tick to switch (level 0), 8 to full. */
/* The rollover stays dark while the slides are still moving. */
        nov_menu_hover_tick(&h, ms, 2, 6, 0);
        expect(h.level == 0, "no rollover glow until the slides finish");
                nov_menu_hover_tick(&h, ms, 2, 6, 1);
        expect(h.cur == 2 && h.level == 0, "switch to target at level 0");
        for (i = 0; i < 8; i++) {
            ms += 17u;
            nov_menu_hover_tick(&h, ms, 2, 6, 1);
        }
        expect(h.cur == 2 && h.level == 32, "fade-in full after 8 ticks");
        /* Rate limit: same-tick call must not step twice. */
        nov_menu_hover_tick(&h, ms, 2, 6, 1);
        expect(h.level == 32, "capped at 32");
        /* Move to button 5: fades out on 2 first, then switches. */
        ms += 17u;
        nov_menu_hover_tick(&h, ms, 5, 6, 1);
        expect(h.cur == 2 && h.level == 28, "fade-out keeps old target");
        for (i = 0; i < 7; i++) {
            ms += 17u;
            nov_menu_hover_tick(&h, ms, 5, 6, 1);
        }
        expect(h.cur == 2 && h.level == 0, "fully faded out on old");
        ms += 17u;
        nov_menu_hover_tick(&h, ms, 5, 6, 1);
        expect(h.cur == 5, "switched after fade-out");
        /* Leave all buttons: target becomes neutral frame. */
        for (i = 0; i < 20; i++) {
            ms += 17u;
            nov_menu_hover_tick(&h, ms, -1, 6, 1);
        }
        expect(h.cur == 6, "returns to neutral frame");
    }

    /* Uniform art transform: art and cölr positions share scale+origin. */
    {
        nov_menu_xform xf;
        int x;
        int y;
        nov_menu_xform_cover(1024, 768, &xf);
        expect(xf.scale > 0.999f && xf.scale < 1.001f, "1024x768 scale 1");
        nov_menu_xform_apply(&xf, 349, 400, &x, &y);
        expect(x == 349 && y == 400, "identity at native size");
        nov_menu_xform_cover(2048, 1536, &xf);
        nov_menu_xform_apply(&xf, 349, 400, &x, &y);
        expect(x == 698 && y == 800, "2x view doubles positions");
        /* Wide window: uniform cover scale, x offset centers the art. */
        nov_menu_xform_cover(1920, 768, &xf);
        expect(xf.scale > 1.874f && xf.scale < 1.876f, "cover uses max ratio");
        nov_menu_xform_apply(&xf, 512, 384, &x, &y);
        expect(x == 960, "art center lands on view center x");
    }

    /* Structural: CE data has PE main-menu spins + title/splash/colr. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        nov_type t;
        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            const nov_res_ref *ref;
            nov_menu_spin spn;
            nov_menu_colr_layout colr;
            nov_menu_btn_rect r[6];
            (void)nov_type_parse("pict", &t);
            ref = nov_store_find(&store, &t, (nov_i16)NOV_MENU_PICT_TITLE);
            expect(ref != NULL, "data has title PICT 8000");
            ref = nov_store_find(&store, &t, (nov_i16)NOV_MENU_PICT_SPLASH);
            expect(ref != NULL, "data has splash PICT 131");
            expect(nov_menu_spin_load(&spn, &store, 600) == NOV_OK,
                   "load spin 600");
            expect(spn.sprites_id == 8050, "spin 600 → rle 8050");
            expect(spn.x_size == 120 && spn.y_size == 61, "spin 600 cell 120x61");
            expect(spn.y_tiles == 2, "spin 600 two frames (idle/sel)");
            expect(nov_menu_spin_load(&spn, &store, 603) == NOV_OK,
                   "load spin 603");
            expect(spn.sprites_id == 8053, "spin 603 → rle 8053");
            expect(nov_menu_spin_load(&spn, &store, 605) == NOV_OK,
                   "load spin 605");
            expect(nov_menu_spin_load(&spn, &store, 606) == NOV_OK,
                   "load spin 606 logo");
            expect(spn.sprites_id == 8010, "logo → PICT 8010");
            expect(spn.y_tiles == 7, "logo 7 frames");
            expect(nov_menu_spin_load(&spn, &store, 608) == NOV_OK,
                   "load spin 608 slide");
            expect(spn.sprites_id == 8030, "slide0 → PICT 8030");
            expect(nov_menu_colr_load(&colr, &store) == NOV_OK, "load colr 128");
            expect(colr.btn_x[0] == 349 && colr.btn_y[0] == 400,
                   "colr btn0 (349,400)");
            expect(colr.btn_x[5] == 580 && colr.btn_y[5] == 528,
                   "colr btn5 (580,528)");
            expect(colr.logo_x == 191 && colr.logo_y == 162,
                   "colr logo (191,162)");
            expect(colr.slide_x[0] == 343 && colr.slide_y[0] == 399,
                   "colr slide0 (343,399)");
            nov_menu_layout_buttons6(1024, 768, &colr, NULL, r);
            expect(r[0].x == 349 && r[0].y == 400, "layout uses colr at 1024x768");
            expect(r[3].x == 555, "layout btn3 x from colr");
            nov_store_free(&store);
        }
    }

    /* Quit never enters space. */
    nov_menu_decide(NOV_MENU_QUIT, 0, 0, 0, &d);
    expect(d.quit == 1 && d.enter_space == 0 && d.start_new == 0,
           "Quit sets quit only");

    /* New without pilot → start fresh + enter (PE DAT_00596d28==0). */
    nov_menu_decide(NOV_MENU_NEW, 0, 0, 0, &d);
    expect(d.start_new == 1 && d.enter_space == 0 && d.wait_confirm_new == 0,
           "New no pilot → start_new, stays on menu (PE 00486ed0)");

    /* New with pilot loaded, no confirm → wait (PE confirm dialog). */
    nov_menu_decide(NOV_MENU_NEW, 1, 1, 0, &d);
    expect(d.wait_confirm_new == 1 && d.enter_space == 0 && d.start_new == 0,
           "New with pilot needs confirm");

    /* New with pilot + confirm yes → start. */
    nov_menu_decide(NOV_MENU_NEW, 1, 1, 1, &d);
    expect(d.start_new == 1 && d.enter_space == 0,
           "New confirmed → start, stays on menu");

    /* Open without save → stay on menu. */
    /* PE always opens the file dialog; empty Pilots/ is flagged alongside. */
    nov_menu_decide(NOV_MENU_OPEN, 0, 0, 0, &d);
    expect(d.open_failed_no_save == 1 && d.enter_space == 0 && d.open_save == 1,
           "Open no save stays menu");

    /* Open with save → open+enter. */
    nov_menu_decide(NOV_MENU_OPEN, 0, 1, 0, &d);
    expect(d.open_save == 1 && d.enter_space == 0,
           "Open with save → load, stays on menu (PE flow)");

    /* Resume with pilot → enter. */
    nov_menu_decide(NOV_MENU_RESUME, 1, 0, 0, &d);
    expect(d.resume == 1 && d.enter_space == 1, "Resume with pilot → enter");

    /* Resume without pilot → blocked. */
    nov_menu_decide(NOV_MENU_RESUME, 0, 0, 0, &d);
    expect(d.resume_blocked == 1 && d.enter_space == 0, "Resume no pilot blocked");

    /* Prefs / About never enter space. */
    nov_menu_decide(NOV_MENU_PREFS, 0, 0, 0, &d);
    expect(d.open_prefs == 1 && d.enter_space == 0, "Prefs opens overlay");
    nov_menu_decide(NOV_MENU_ABOUT, 0, 0, 0, &d);
    expect(d.open_about == 1 && d.enter_space == 0, "About opens overlay");

    /* Selection index maps to same actions (Enter on item). */
    nov_menu_decide(0, 0, 0, 0, &d);
    expect(d.start_new && !d.enter_space, "sel0 New stays on menu");
    nov_menu_decide(2, 0, 0, 0, &d);
    expect(d.quit && !d.enter_space, "sel2 Quit");
    nov_menu_decide(4, 0, 0, 0, &d);
    expect(d.open_prefs, "sel4 Prefs");

    /* save path + exists API (real path helpers). */
    nov_menu_save_path(path, sizeof(path), "EV Nova");
    expect(strstr(path, "Pilots/") != NULL, "path has Pilots/");
    expect(strstr(path, NOV_MENU_SAVE_SLOT) != NULL, "path has slot name");

    /* Round-trip: write NOVP, open decision sees exists, then remove. */
    {
        nov_save_blob blob;
        const char *root = "/tmp/grok-goal-fc434e740964/implementer/menu_pilot_root";
        char pilots[320];
        char spath[360];

        memset(&blob, 0, sizeof(blob));
        blob.credits = 12345;
        blob.ship_id = 133;
        blob.syst_id = 130;
        blob.fuel = 100;
        snprintf(pilots, sizeof(pilots), "%s/Pilots", root);
        (void)mkdir(root, 0755);
        (void)mkdir(pilots, 0755);
        nov_menu_save_path(spath, sizeof(spath), root);
        unlink(spath); /* ensure absent */
        expect(nov_menu_save_exists(root) == 0, "no save yet");
        if (nov_save_write(spath, &blob) == NOV_OK) {
            expect(nov_menu_save_exists(root) == 1, "save exists after write");
            nov_menu_decide(NOV_MENU_OPEN, 0, nov_menu_save_exists(root), 0, &d);
            expect(d.open_save && !d.enter_space,
                   "Open real save → load, stays on menu");
            {
                nov_save_blob got;
                expect(nov_save_read(spath, &got) == NOV_OK, "read save");
                expect(got.credits == 12345, "credits from save");
                expect(got.ship_id == 133, "ship from save");
            }
            unlink(spath);
        } else {
            printf("skip: could not write save fixture\n");
        }
        rmdir(pilots);
        rmdir(root);
    }

    if (fails) {
        fprintf(stderr, "nov_test_menu: %d fail(s)\n", fails);
        return 1;
    }
    printf("nov_test_menu: ALL PASS\n");
    return 0;
}
