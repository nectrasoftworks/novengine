#include "nov_keys.h"

#include "nov_strl.h"

#include <stdio.h>
#include <string.h>

/*
 * Keycodes are SDL keycodes, but this file stays free of SDL so novcore
 * keeps building and testing without it. Printable keys are their ASCII
 * value; the handful of named keys we default to are spelled out here
 * with their SDL values.
 */
#define NOV_K_TAB 9
#define NOV_K_SPACE 32
#define NOV_K_LCTRL 1073742048
#define NOV_K_LSHIFT 1073742049
/* SDL arrow keycodes: scancode | 0x40000000. */
#define NOV_K_RIGHT 1073741903
#define NOV_K_LEFT 1073741904
#define NOV_K_DOWN 1073741905
#define NOV_K_UP 1073741906

/*
 * The PE's factory bindings (FUN_004b4400), translated from set-1
 * scancodes to SDL keycodes. See docs/re/keys.md for the recovery.
 */
static const int k_defaults[NOV_KEY_COUNT] = {
    NOV_K_UP,     /* thrust */
    NOV_K_DOWN,   /* reverse */
    NOV_K_LEFT,   /* left */
    NOV_K_RIGHT,  /* right */
    NOV_K_SPACE,  /* fire */
    NOV_K_LCTRL,  /* secondary */
    'z',          /* afterburner */
    'l',          /* land */
    'h',          /* hyper — PE H arms the hyperspace nav */
    'j',          /* jump */
    'm',          /* map */
    'y',          /* hail */
    'b',          /* board */
    '`',          /* target next */
    'r',          /* target nearest */
    'n',          /* target clear (alt); plain n clears the destination */
    '\\',         /* cycle hyperspace destination */
    'a',          /* turn toward the target */
    'w',          /* next secondary weapon (PE slot 14, DAT_005914e6) */
    'k',          /* jettison cargo (PE slot 26, DAT_00591504) */
    'x',          /* eject in the escape pod (PE slot 27, DAT_00591508) */
    /*
     * Left as C, but the evidence is not settled. The cloak toggle at
     * 00451db0 reads DAT_00591538, which FUN_004b4400 seeds with
     * scancode 0x16, and DAT_0059154c — the C binding this slot cites —
     * has no read xref anywhere in the binary. Against that, the
     * shipped STR# 129 resolves this slot's default to "C", and
     * nov_test_keys checks every default against that resource. Two
     * sources disagree; changing it on the weaker one would be a guess.
     */
    'c'           /* cloaking device */
};

static const char *const k_names[NOV_KEY_COUNT] = {
    "thrust", "reverse", "left",   "right",   "fire",   "second",
    "burner", "land",    "hyper",  "jump",    "map",    "hail",
    "board",  "tgtnext", "tgtnear", "tgtclear", "destcycle", "turnto",
    "secondnext", "jettison", "eject", "cloak"
};

/*
 * The same bindings as key names, for the dialog (decoded through the
 * PE's own keycode->name table at 0x005776dc).
 */
static const char *const k_pe_defaults[NOV_KEY_COUNT] = {
    "Up",    "Down", "Left", "Right", "Space", "LCtrl",
    "Z",     "L",    "H",    "J",     "M",     "Y",
    "B",     "`",    "R",    "N",     "\\",    "A",
    "W",     "K",    "X",    "C"
};

/*
 * PE: FUN_004b4400 — subset. That function writes the factory bindings
 * into the PE's 54 live key globals; this installs the 21 of the PE's 34
 * rebindable actions the engine currently routes (W at slot 14, K
 * jettison at slot 26 and X eject at slot 27 among them), translated
 * from set-1 scancodes to SDL keycodes (docs/re/keys.md).
 */
void nov_keys_defaults(nov_keymap *m)
{
    int i;

    if (m == NULL) {
        return;
    }
    for (i = 0; i < NOV_KEY_COUNT; i++) {
        m->key[i] = k_defaults[i];
    }
}

/*
 * PE: FUN_00466c10 [KeyConflict] — match.
 */
nov_key_action nov_keys_conflict(const nov_keymap *m,
                                 int keycode,
                                 nov_key_action except)
{
    int i;

    if (m == NULL || keycode == 0) {
        return NOV_KEY_COUNT;
    }
    for (i = 0; i < NOV_KEY_COUNT; i++) {
        if (i == (int)except) {
            continue;
        }
        if (m->key[i] == keycode) {
            return (nov_key_action)i;
        }
    }
    return NOV_KEY_COUNT;
}

/*
 * PE: FUN_0048b280 [KeySettingsDialog] — match, its OK sweep: the first
 * row that collides is the one the dialog selects and beeps at.
 */
nov_key_action nov_keys_first_conflict(const nov_keymap *m)
{
    int i;

    if (m == NULL) {
        return NOV_KEY_COUNT;
    }
    for (i = 0; i < NOV_KEY_COUNT; i++) {
        if (nov_keys_conflict(m, m->key[i], (nov_key_action)i) !=
            NOV_KEY_COUNT) {
            return (nov_key_action)i;
        }
    }
    return NOV_KEY_COUNT;
}

/*
 * Reverse lookup: which action, if any, this keycode drives.
 *
 * PE: none — the PE never asks the question. Each site tests its own
 * binding against the pressed-key array (FUN_004f1900) where it needs
 * it, so there is nothing to invert.
 */
nov_key_action nov_keys_action(const nov_keymap *m, int keycode)
{
    int i;

    if (m == NULL || keycode == 0) {
        return NOV_KEY_COUNT;
    }
    for (i = 0; i < NOV_KEY_COUNT; i++) {
        if (m->key[i] == keycode) {
            return (nov_key_action)i;
        }
    }
    return NOV_KEY_COUNT;
}

/*
 * Bind one action, taking the key away from whatever else held it — a
 * key drives exactly one action here, because nov_keys_action inverts
 * the map.
 *
 * PE: FUN_00466a30 — close, the PE commits the whole 34-slot dialog
 * array to the live globals at once (FUN_00466850 is the copy the other
 * way, live to dialog); this binds a single action.
 */
void nov_keys_bind(nov_keymap *m, nov_key_action action, int keycode)
{
    if (m == NULL || (int)action < 0 || (int)action >= NOV_KEY_COUNT) {
        return;
    }
    /*
     * Just write the one slot. The PE's binding commit (FUN_00466a30) is
     * 34 straight copies with NO de-duplication — two actions can share
     * a key, and each dispatches on its own binding — so clearing the
     * key from whatever else held it, as we used to, is something the
     * original cannot do.
     */
    m->key[action] = keycode;
}

/* PE: FUN_004b4400 — subset, one action's factory binding. */
int nov_keys_default_for(nov_key_action a)
{
    if ((int)a < 0 || (int)a >= NOV_KEY_COUNT) {
        return 0;
    }
    return k_defaults[a];
}

/*
 * Map a pressed key back to the default key for whatever action it now
 * drives, so code written against the stock bindings keeps working under
 * a remap.
 *
 * PE: none — engine plumbing. The PE dispatches on the live binding
 * global at each site, so it has nothing to canonicalise.
 */
int nov_keys_canonical(const nov_keymap *m, int keycode)
{
    nov_key_action a = nov_keys_action(m, keycode);

    if (a == NOV_KEY_COUNT) {
        return keycode; /* not bound to anything we route */
    }
    return k_defaults[a];
}

/*
 * PE: none — these names exist to key the prefs text file. The PE
 * identifies an action by the address of its binding global.
 */
const char *nov_keys_action_name(nov_key_action a)
{
    if ((int)a < 0 || (int)a >= NOV_KEY_COUNT) {
        return "?";
    }
    return k_names[a];
}

/*
 * Spell a keycode for display.
 *
 * PE: none — SDL keycodes have no PE counterpart. The names chosen here
 * are the ones the PE's own table at 0x005776dc uses (a NULL-terminated
 * list of {char *name, u32 code} pairs over set-1 scancodes), so the two
 * builds read alike.
 */
const char *nov_keys_key_name(int keycode, char *buf, size_t n)
{
    if (buf == NULL || n == 0) {
        return buf;
    }
    if (keycode == 0) {
        snprintf(buf, n, "%s", "unset");
    } else if (keycode == NOV_K_SPACE) {
        snprintf(buf, n, "%s", "Space");
    } else if (keycode == NOV_K_TAB) {
        snprintf(buf, n, "%s", "Tab");
    } else if (keycode == NOV_K_LSHIFT) {
        /* Named as the PE's own table at 0x005776dc names them. */
        snprintf(buf, n, "%s", "LShift");
    } else if (keycode == NOV_K_LCTRL) {
        snprintf(buf, n, "%s", "LCtrl");
    } else if (keycode == NOV_K_UP) {
        snprintf(buf, n, "%s", "Up");
    } else if (keycode == NOV_K_DOWN) {
        snprintf(buf, n, "%s", "Down");
    } else if (keycode == NOV_K_LEFT) {
        snprintf(buf, n, "%s", "Left");
    } else if (keycode == NOV_K_RIGHT) {
        snprintf(buf, n, "%s", "Right");
    } else if (keycode >= 33 && keycode < 127) {
        char c = (char)keycode;

        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        snprintf(buf, n, "%c", c);
    } else {
        snprintf(buf, n, "key %d", keycode);
    }
    return buf;
}

/*
 * PE: FUN_004b4400 — subset, the same factory bindings as key names, for
 * showing what the original engine would have bound.
 */
const char *nov_keys_pe_default(nov_key_action a)
{
    if ((int)a < 0 || (int)a >= NOV_KEY_COUNT) {
        return NULL;
    }
    return k_pe_defaults[a];
}

/*
 * Read a default out of STR# 129 "Keys".
 *
 * PE: none — and deliberately so: docs/re/keys.md shows STR# 129 is the
 * *Mac* build's keycode-name table, whose entry i names Mac keycode
 * i+7. The CE engine takes its defaults from FUN_004b4400 instead, so
 * this is only good for showing what the shipped data claims.
 */
int nov_keys_ce_default(const nov_store *store, int index)
{
    char s[64];

    if (store == NULL || index < 0) {
        return 0;
    }
    if (nov_strl_get_one(store, 129, index, s, sizeof(s)) != NOV_OK ||
        s[0] == '\0') {
        return 0;
    }
    /* CE spells one key out; every other slot is a single character. */
    if (strcmp(s, "Backslash") == 0) {
        return '\\';
    }
    if (s[1] != '\0') {
        return 0;
    }
    if (s[0] >= 'A' && s[0] <= 'Z') {
        return s[0] - 'A' + 'a';
    }
    return (int)(unsigned char)s[0];
}

/*
 * PE: FUN_00469ca0 / FUN_00469cf0 / FUN_00469d10 — match.
 *
 * The order of the two tests in FUN_00469ca0 matters and is preserved: the
 * keys-disabled flag is checked first and unconditionally, so a disabled
 * keyboard swallows everything, not merely the group keys. The menu
 * blacklist only ever narrows things further.
 *
 * FUN_00469d10 applies neither test. It pumps the event queue and reads,
 * which is how a modal dialog keeps working while the flight loop's keys
 * are switched off — the disabled flag is what switched them off in the
 * first place.
 */
int nov_keys_gate_allows(nov_keygate gate,
                         int scancode,
                         int disabled,
                         int menu_depth)
{
    if (gate == NOV_KEYGATE_PUMP) {
        return 1;
    }
    if (disabled) {
        return 0;
    }
    if (gate == NOV_KEYGATE_FLIGHT && menu_depth > 0 &&
        scancode >= NOV_KEY_GROUP_FIRST_SCAN &&
        scancode < NOV_KEY_GROUP_FIRST_SCAN + NOV_KEY_GROUP_COUNT) {
        return 0;
    }
    return 1;
}
