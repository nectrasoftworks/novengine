/*
 * Rebindable controls — the table behind the prefs dialog's "Key
 * Settings" button (DITL 4003 item 16 → DITL 4002).
 */
#include "nov_keys.h"
#include "nov_prefs.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>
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
    /* Defaults are the keys the engine has always used. */
    {
        nov_keymap m;

        nov_keys_defaults(&m);
        expect(m.key[NOV_KEY_THRUST] == 'w', "thrust defaults to W");
        expect(m.key[NOV_KEY_LAND] == 'l', "land to L");
        expect(m.key[NOV_KEY_JUMP] == 'j', "jump to J");
        expect(m.key[NOV_KEY_FIRE] == 32, "fire to Space");
        expect(m.key[NOV_KEY_REVERSE] == 's', "reverse to S, as the engine reads it");
        expect(nov_keys_action(&m, 'm') == NOV_KEY_MAP,
               "and M resolves to the map action");
        expect(nov_keys_action(&m, 'q') == NOV_KEY_COUNT,
               "an unbound key resolves to nothing");
    }

    /* Rebinding, and the exclusivity that goes with it. */
    {
        nov_keymap m;

        nov_keys_defaults(&m);
        nov_keys_bind(&m, NOV_KEY_LAND, 'k');
        expect(m.key[NOV_KEY_LAND] == 'k', "land rebinds to K");
        expect(nov_keys_action(&m, 'k') == NOV_KEY_LAND, "and K lands");
        expect(nov_keys_action(&m, 'l') == NOV_KEY_COUNT,
               "the old key stops doing anything");

        /* Taking a key that another action holds frees it from that one. */
        nov_keys_bind(&m, NOV_KEY_BOARD, 'w');
        expect(nov_keys_action(&m, 'w') == NOV_KEY_BOARD,
               "W now boards");
        expect(m.key[NOV_KEY_THRUST] == 0,
               "and thrust is left unbound rather than sharing the key");
    }

    /*
     * Canonicalisation is what lets the input switch keep reading the
     * built-in keys while honouring a remap.
     */
    {
        nov_keymap m;

        nov_keys_defaults(&m);
        expect(nov_keys_canonical(&m, 'm') == 'm',
               "an unremapped key canonicalises to itself");
        expect(nov_keys_canonical(&m, '5') == '5',
               "and so does a key bound to nothing");

        nov_keys_bind(&m, NOV_KEY_MAP, 'p');
        expect(nov_keys_canonical(&m, 'p') == 'm',
               "a remapped key arrives as the action's built-in key");
        expect(nov_keys_canonical(&m, 'm') == 'm',
               "and the freed key no longer maps to the action");
        expect(nov_keys_default_for(NOV_KEY_MAP) == 'm',
               "the built-in key is still reported for the dialog");
    }

    /* Names, for the dialog rows. */
    {
        char b[32];

        expect(strcmp(nov_keys_key_name('a', b, sizeof(b)), "A") == 0,
               "letters name as capitals");
        expect(strcmp(nov_keys_key_name(32, b, sizeof(b)), "Space") == 0,
               "space names itself");
        expect(strcmp(nov_keys_key_name(0, b, sizeof(b)), "unset") == 0,
               "and an unbound slot reads as unset");
        expect(strcmp(nov_keys_action_name(NOV_KEY_HAIL), "hail") == 0,
               "actions have stable names for the prefs file");
    }

    /* Bindings survive a save/load round trip. */
    {
        nov_prefs p;
        nov_prefs q;

        nov_prefs_init(&p);
        expect(p.keys.key[NOV_KEY_THRUST] == 'w',
               "fresh prefs carry the default bindings");
        nov_keys_bind(&p.keys, NOV_KEY_THRUST, 'z');
        if (nov_prefs_save(&p, ".") == NOV_OK) {
            nov_prefs_init(&q);
            if (nov_prefs_load(&q, ".") == NOV_OK) {
                expect(q.keys.key[NOV_KEY_THRUST] == 'z',
                       "a remap survives save and load");
            }
            (void)remove("./Pilots/prefs.txt");
        }
    }

    /* CE's own default key table, for the mapping work still open. */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store st;

        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            int found = 0;
            int i;

            for (i = 1; i < 40; i++) {
                if (nov_keys_ce_default(&st, i) != 0) {
                    found++;
                }
            }
            printf("CE STR# 129 supplies %d default keys\n", found);
            expect(found >= 30, "CE ships a full default key table");
            expect(nov_keys_ce_default(&st, 1) == 'c',
                   "slot 1 is C");
            expect(nov_keys_ce_default(&st, 35) == '\\',
                   "and slot 35 spells Backslash out");
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
