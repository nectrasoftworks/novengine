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
    /* Defaults are the PE's factory bindings (docs/re/keys.md). */
    {
        nov_keymap m;
        char b[32];

        nov_keys_defaults(&m);
        expect(strcmp(nov_keys_key_name(m.key[NOV_KEY_THRUST], b,
                                        sizeof(b)), "Up") == 0,
               "thrust defaults to the up arrow");
        expect(strcmp(nov_keys_key_name(m.key[NOV_KEY_REVERSE], b,
                                        sizeof(b)), "Down") == 0,
               "reverse to the down arrow");
        expect(strcmp(nov_keys_key_name(m.key[NOV_KEY_SECONDARY], b,
                                        sizeof(b)), "LCtrl") == 0,
               "the secondary trigger to ctrl");
        expect(m.key[NOV_KEY_AFTERBURNER] == 'z', "the afterburner to Z");
        expect(m.key[NOV_KEY_LAND] == 'l', "land to L");
        expect(m.key[NOV_KEY_JUMP] == 'j', "jump to J");
        expect(m.key[NOV_KEY_FIRE] == 32, "fire to Space");
        expect(m.key[NOV_KEY_TARGET_NEXT] == '`', "target-next to backquote");
        expect(m.key[NOV_KEY_DEST_CYCLE] == '\\', "destination-cycle to backslash");
        expect(nov_keys_action(&m, 'm') == NOV_KEY_MAP,
               "and M resolves to the map action");
        expect(nov_keys_action(&m, 'q') == NOV_KEY_COUNT,
               "an unbound key resolves to nothing");

        /* Every action agrees with the PE table it was read from. */
        {
            int a;
            int agree = 1;

            for (a = 0; a < NOV_KEY_COUNT; a++) {
                const char *pe = nov_keys_pe_default((nov_key_action)a);
                const char *ours =
                    nov_keys_key_name(m.key[a], b, sizeof(b));

                if (pe == NULL || strcmp(pe, ours) != 0) {
                    printf("  mismatch: %s ours=%s pe=%s\n",
                           nov_keys_action_name((nov_key_action)a), ours,
                           pe ? pe : "(none)");
                    agree = 0;
                }
            }
            expect(agree, "every default matches the PE's name for it");
        }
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

        /*
         * The PE's commit has no de-duplication: binding a key another
         * action holds leaves BOTH bound to it (each dispatches on its
         * own slot), which is what the original does.
         */
        nov_keys_bind(&m, NOV_KEY_BOARD, nov_keys_default_for(NOV_KEY_THRUST));
        expect(m.key[NOV_KEY_BOARD] == nov_keys_default_for(NOV_KEY_THRUST),
               "board takes the thrust key");
        expect(m.key[NOV_KEY_THRUST] == nov_keys_default_for(NOV_KEY_THRUST),
               "and thrust keeps it too — sharing is allowed");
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
        expect(p.keys.key[NOV_KEY_THRUST] ==
                   nov_keys_default_for(NOV_KEY_THRUST),
               "fresh prefs carry the default bindings");
        nov_keys_bind(&p.keys, NOV_KEY_THRUST, 'x');
        if (nov_prefs_save(&p, ".") == NOV_OK) {
            nov_prefs_init(&q);
            if (nov_prefs_load(&q, ".") == NOV_OK) {
                expect(q.keys.key[NOV_KEY_THRUST] == 'x',
                       "a remap survives save and load");
            }
            (void)remove("./Pilots/prefs.txt");
        }
    }

    /*
     * STR# 129 — the Mac build's keycode->name table (entry i names Mac
     * keycode i+7). Not a binding source (docs/re/keys.md); the reader
     * survives for the prefs UI.
     */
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

    /* The three key gates (PE FUN_00469ca0 / 00469cf0 / 00469d10). */
    {
        const int group = NOV_KEY_GROUP_FIRST_SCAN + 2; /* the "3" key */
        const int other = 0x10;                         /* Q */

        /* Nothing in the way: every gate lets everything through. */
        expect(nov_keys_gate_allows(NOV_KEYGATE_FLIGHT, group, 0, 0) == 1,
               "flight gate passes a group key with no menu up");
        expect(nov_keys_gate_allows(NOV_KEYGATE_PLAIN, group, 0, 0) == 1,
               "plain gate likewise");

        /* A menu swallows the five group keys, and only those. */
        expect(nov_keys_gate_allows(NOV_KEYGATE_FLIGHT, group, 0, 1) == 0,
               "a menu swallows the group keys");
        expect(nov_keys_gate_allows(NOV_KEYGATE_FLIGHT, other, 0, 1) == 1,
               "…and nothing else");
        expect(nov_keys_gate_allows(NOV_KEYGATE_PLAIN, group, 0, 1) == 1,
               "the plain gate does not know about menus");

        /* All five, and neither neighbour. */
        {
            int i;
            int swallowed = 0;

            for (i = 0; i < NOV_KEY_GROUP_COUNT; i++) {
                if (!nov_keys_gate_allows(NOV_KEYGATE_FLIGHT,
                                          NOV_KEY_GROUP_FIRST_SCAN + i, 0, 1)) {
                    swallowed++;
                }
            }
            expect(swallowed == NOV_KEY_GROUP_COUNT,
                   "exactly five group keys are swallowed");
            expect(nov_keys_gate_allows(NOV_KEYGATE_FLIGHT,
                                        NOV_KEY_GROUP_FIRST_SCAN - 1, 0, 1) == 1,
                   "the key below the group is not");
            expect(nov_keys_gate_allows(
                       NOV_KEYGATE_FLIGHT,
                       NOV_KEY_GROUP_FIRST_SCAN + NOV_KEY_GROUP_COUNT, 0, 1) == 1,
                   "nor the key above it");
        }

        /* Disabled beats everything — except the gate that pumps. */
        expect(nov_keys_gate_allows(NOV_KEYGATE_FLIGHT, other, 1, 0) == 0,
               "disabled keys swallow ordinary keys too");
        expect(nov_keys_gate_allows(NOV_KEYGATE_PLAIN, other, 1, 0) == 0,
               "…on the plain gate as well");
        expect(nov_keys_gate_allows(NOV_KEYGATE_PUMP, other, 1, 1) == 1,
               "the pumping gate ignores both, which is the point of it");
        expect(nov_keys_gate_allows(NOV_KEYGATE_PUMP, group, 1, 1) == 1,
               "including for the group keys");
    }

    /*
     * Two actions may not share a key (PE 0048b280's OK sweep through
     * FUN_00466c10): the dialog refuses to close and points at the row.
     */
    {
        nov_keymap km;

        nov_keys_defaults(&km);
        expect(nov_keys_first_conflict(&km) == NOV_KEY_COUNT,
               "the factory bindings have no conflict");
        expect(nov_keys_conflict(&km, km.key[NOV_KEY_LAND],
                                 NOV_KEY_LAND) == NOV_KEY_COUNT,
               "a row never conflicts with itself");

        km.key[NOV_KEY_JETTISON] = km.key[NOV_KEY_LAND];
        expect(nov_keys_conflict(&km, km.key[NOV_KEY_LAND], NOV_KEY_LAND) ==
                   NOV_KEY_JETTISON,
               "a duplicate is found by keycode");
        {
            nov_key_action bad = nov_keys_first_conflict(&km);

            expect(bad == NOV_KEY_LAND || bad == NOV_KEY_JETTISON,
                   "and the sweep reports one of the two rows");
        }
        nov_keys_defaults(&km);
        expect(nov_keys_first_conflict(&km) == NOV_KEY_COUNT,
               "restoring the defaults clears it");
        expect(nov_keys_conflict(&km, 0, NOV_KEY_LAND) == NOV_KEY_COUNT,
               "an unbound row conflicts with nothing");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
