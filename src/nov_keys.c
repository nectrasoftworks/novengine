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
    'a'           /* turn toward the target */
};

static const char *const k_names[NOV_KEY_COUNT] = {
    "thrust", "reverse", "left",   "right",   "fire",   "second",
    "burner", "land",    "hyper",  "jump",    "map",    "hail",
    "board",  "tgtnext", "tgtnear", "tgtclear", "destcycle", "turnto"
};

/*
 * The same bindings as key names, for the dialog (decoded through the
 * PE's own keycode->name table at 0x005776dc).
 */
static const char *const k_pe_defaults[NOV_KEY_COUNT] = {
    "Up",    "Down", "Left", "Right", "Space", "LCtrl",
    "Z",     "L",    "H",    "J",     "M",     "Y",
    "B",     "`",    "R",    "N",     "\\",    "A"
};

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

void nov_keys_bind(nov_keymap *m, nov_key_action action, int keycode)
{
    int i;

    if (m == NULL || (int)action < 0 || (int)action >= NOV_KEY_COUNT) {
        return;
    }
    /* A key drives one action, so taking it frees it from the other. */
    for (i = 0; i < NOV_KEY_COUNT; i++) {
        if (i != (int)action && m->key[i] == keycode) {
            m->key[i] = 0;
        }
    }
    m->key[action] = keycode;
}

int nov_keys_default_for(nov_key_action a)
{
    if ((int)a < 0 || (int)a >= NOV_KEY_COUNT) {
        return 0;
    }
    return k_defaults[a];
}

int nov_keys_canonical(const nov_keymap *m, int keycode)
{
    nov_key_action a = nov_keys_action(m, keycode);

    if (a == NOV_KEY_COUNT) {
        return keycode; /* not bound to anything we route */
    }
    return k_defaults[a];
}

const char *nov_keys_action_name(nov_key_action a)
{
    if ((int)a < 0 || (int)a >= NOV_KEY_COUNT) {
        return "?";
    }
    return k_names[a];
}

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

const char *nov_keys_pe_default(nov_key_action a)
{
    if ((int)a < 0 || (int)a >= NOV_KEY_COUNT) {
        return NULL;
    }
    return k_pe_defaults[a];
}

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
