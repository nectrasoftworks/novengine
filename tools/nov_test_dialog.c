/*
 * Custom modal widgets + prefs persistence (PE DLOG/DITL stand-ins).
 * Drives shipped nov_dialog / nov_prefs; no SDL.
 */
#include "nov_dialog.h"
#include "nov_prefs.h"
#include "nov_store.h"

#include <stdio.h>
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
    fails = 0;

    /* Checkbox + button hit-testing and toggling. */
    {
        nov_dialog d;
        int a = 0;
        int b = 1;
        int act;
        nov_dialog_init(&d, "Prefs", 340, 300);
        nov_dialog_add_label(&d, 10, 4, "Graphics");
        nov_dialog_add_check(&d, 10, 20, 160, 16, "Ship Animations", &a);
        nov_dialog_add_check(&d, 10, 40, 160, 16, "Engine Glows", &b);
        nov_dialog_add_button(&d, 250, 260, 70, 20, "OK", NOV_DLG_ACT_OK);

        expect(nov_dialog_hit(&d, 12, 6) < 0, "labels are not hit-testable");
        expect(nov_dialog_hit(&d, 20, 26) == 1, "hit first checkbox");
        act = nov_dialog_click(&d, 1, 20, 26, 0);
        expect(a == 1 && act == NOV_DLG_ACT_NONE, "check toggles on");
        (void)nov_dialog_click(&d, 1, 20, 26, 0);
        expect(a == 0, "check toggles off");
        (void)nov_dialog_click(&d, 2, 20, 46, 0);
        expect(b == 0, "second check independent");
        act = nov_dialog_click(&d, 3, 260, 266, 0);
        expect(act == NOV_DLG_ACT_OK, "OK button returns action");
        expect(nov_dialog_hit(&d, 400, 400) < 0, "miss outside all items");
    }

    /* Text field: focus, typing, backspace, capacity, filtering. */
    {
        nov_dialog d;
        char name[8];
        char ship[8];
        memset(name, 0, sizeof(name));
        memset(ship, 0, sizeof(ship));
        nov_dialog_init(&d, "New Pilot", 320, 200);
        nov_dialog_add_edit(&d, 90, 20, 200, 18, "Name:", name, sizeof(name));
        nov_dialog_add_edit(&d, 90, 50, 200, 18, "Ship:", ship, sizeof(ship));
        expect(d.focus == 0, "first edit field auto-focused (PE)");
        nov_dialog_text_input(&d, "Ann");
        expect(strcmp(name, "Ann") == 0, "typing goes to focused field");
        expect(ship[0] == '\0', "unfocused field untouched");
        nov_dialog_backspace(&d);
        expect(strcmp(name, "An") == 0, "backspace deletes last char");
        nov_dialog_text_input(&d, "\n\tx");
        expect(strcmp(name, "Anx") == 0, "control chars filtered out");
        nov_dialog_text_input(&d, "ABCDEFGHIJ");
        expect(strlen(name) == sizeof(name) - 1, "field respects capacity");
        (void)nov_dialog_click(&d, 1, 100, 56, 0);
        expect(d.focus == 1, "clicking a field moves focus");
        nov_dialog_text_input(&d, "Kes");
        expect(strcmp(ship, "Kes") == 0, "typing follows new focus");
    }

    /* Radio group (New Pilot gender) — PE default male. */
    {
        nov_dialog d;
        int gender = 1;
        nov_dialog_init(&d, "New Pilot", 320, 200);
        nov_dialog_add_radio(&d, 90, 80, 70, 16, "Male", &gender, 0, 1);
        nov_dialog_add_radio(&d, 170, 80, 70, 16, "Female", &gender, 0, 0);
        (void)nov_dialog_click(&d, 1, 175, 86, 0);
        expect(gender == 0, "radio sets its value");
        (void)nov_dialog_click(&d, 0, 95, 86, 0);
        expect(gender == 1, "other radio flips back");
    }

    /* Stepper: right half increments, left decrements, clamped. */
    {
        nov_dialog d;
        int vol = 4;
        nov_dialog_init(&d, "Prefs", 340, 300);
        nov_dialog_add_stepper(&d, 100, 200, 40, 18, "Sound Volume:", &vol, 0,
                               NOV_PREFS_VOLUME_MAX);
        (void)nov_dialog_click(&d, 0, 135, 206, 0); /* right half */
        expect(vol == 5, "stepper right half +1");
        (void)nov_dialog_click(&d, 0, 105, 206, 0); /* left half */
        expect(vol == 4, "stepper left half -1");
        vol = NOV_PREFS_VOLUME_MAX;
        (void)nov_dialog_click(&d, 0, 135, 206, 0);
        expect(vol == NOV_PREFS_VOLUME_MAX, "stepper clamps at max");
        vol = 0;
        (void)nov_dialog_click(&d, 0, 105, 206, 0);
        expect(vol == 0, "stepper clamps at min");
    }

    /* List (Open Pilot): click row, keyboard move, scroll window. */
    {
        nov_dialog d;
        int sel = 0;
        nov_dialog_init(&d, "Open Pilot", 320, 220);
        nov_dialog_add_list(&d, 20, 30, 280, 60, &sel, 8); /* 4 rows @15px */
        (void)nov_dialog_click(&d, 0, 30, 30 + 2 * 15 + 3, 15);
        expect(sel == 2, "click selects the row under the cursor");
        nov_dialog_list_move(&d, 1, 8, 4);
        expect(sel == 3, "arrow moves selection");
        nov_dialog_list_move(&d, 1, 8, 4);
        expect(sel == 4 && d.list_top == 1, "selection scrolls the window");
        nov_dialog_list_move(&d, 99, 8, 4);
        expect(sel == 7, "selection clamps at last row");
        nov_dialog_list_move(&d, -99, 8, 4);
        expect(sel == 0 && d.list_top == 0, "selection clamps at first row");
    }

    /* Prefs defaults + round-trip through disk. */
    {
        nov_prefs p;
        nov_prefs p2;
        char path[512];
        const char *root = "/tmp/novaslop-prefs-test";
        char pilots[560];

        nov_prefs_init(&p);
        expect(p.ship_anims == 1 && p.engine_glows == 1,
               "defaults enable graphics options");
        /*
         * FUN_004b4320 sets every prefs global: DAT_005914e2 = 5 for
         * volume and DAT_005914e4 = 3 for brightness. The 4 and the
         * maximum this used to assert were guesses made when the note
         * above nov_prefs_init said no initialiser had been located.
         */
        expect(p.volume == 5, "default volume is the PE's 5, not 4");
        expect(p.brightness == 3, "and brightness is 3, not the maximum");

        snprintf(pilots, sizeof(pilots), "%s/Pilots", root);
        (void)mkdir(root, 0755);
        (void)mkdir(pilots, 0755);
        nov_prefs_path(path, sizeof(path), root);
        (void)unlink(path);
        expect(nov_prefs_load(&p2, root) == NOV_ERR_NOTFOUND,
               "missing prefs file → defaults");
        expect(p2.volume == 5, "load failure still initializes");

        p.engine_glows = 0;
        p.volume = 7;
        p.brightness = 2;
        p.windowed = 0;
        expect(nov_prefs_save(&p, root) == NOV_OK, "prefs save writes file");
        expect(nov_prefs_load(&p2, root) == NOV_OK, "prefs load reads file");
        expect(p2.engine_glows == 0, "checkbox persisted");
        expect(p2.volume == 7 && p2.brightness == 2, "sliders persisted");
        expect(p2.windowed == 0, "windowed persisted");
        expect(p2.ship_anims == 1, "untouched pref keeps default");
        (void)unlink(path);
        (void)rmdir(pilots);
        (void)rmdir(root);
    }

    /* Row table matches the PE DITL 4003 item numbers. */
    {
        int n = 0;
        const nov_prefs_row *rows = nov_prefs_rows(&n);
        int i;
        int seen_glows = 0;
        int seen_window = 0;
        expect(rows != NULL && n == 13, "13 checkbox rows from DITL 4003");
        for (i = 0; i < n; i++) {
            if (rows[i].ditl_item == 13 &&
                strcmp(rows[i].fallback, "Engine Glows") == 0) {
                seen_glows = 1;
            }
            if (rows[i].ditl_item == 11 &&
                strcmp(rows[i].fallback, "Run in a window") == 0) {
                seen_window = 1;
            }
        }
        expect(seen_glows, "DITL item 13 = Engine Glows");
        expect(seen_window, "DITL item 11 = Run in a window");
    }

    /* Volume labels come from STR# 136 when data is present. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            char buf[96];
            nov_prefs_volume_label(&store, 4, buf, sizeof(buf));
            expect(strcmp(buf, "Normal") == 0, "STR# 136 idx 5 = Normal");
            nov_prefs_volume_label(&store, 0, buf, sizeof(buf));
            expect(strcmp(buf, "No Bloody Noise") == 0,
                   "STR# 136 idx 1 = No Bloody Noise");
            nov_store_free(&store);
        }
    } else {
        char buf[96];
        nov_prefs_volume_label(NULL, 3, buf, sizeof(buf));
        expect(strcmp(buf, "Level 3") == 0, "volume label falls back");
    }

    printf("\n%s: %s\n", "nov_test_dialog",
           fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
