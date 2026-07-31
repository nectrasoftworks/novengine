#ifndef NOV_KEYS_H
#define NOV_KEYS_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Rebindable controls.
 *
 * The prefs dialog's "Key Settings" button (DITL 4003 item 16) opens the
 * PE's key dialog, DITL 4002 "new key prefs" — three columns of key
 * slots plus OK, Cancel and Set Default. CE supplies a default binding
 * per slot in STR# 129 "Keys" (39 entries: C, V, "", B, Q, W, E, R, A,
 * S, D, F, H, G, Z, X, =, 9, 7, -, 8, 0, ], O, Y, T, 1..6, K, ;,
 * Backslash, comma, /, N, M).
 *
 * What is NOT recoverable from the material available here is which
 * action each of those slots drives: the labels are in neither the
 * Bible, CE's STR# resources, nor the executable's strings, and the
 * address our source had recorded for the dialog (FUN_004c7820) turns
 * out to be the prefs writer. So the slot order below is this engine's
 * own, and the defaults are the keys it already used, rather than a
 * guessed reading of CE's table. Loading CE's defaults becomes a one
 * line change the moment that mapping is established.
 */

/*
 * The engine's actual controls. The first seven are read as held keys
 * each frame; the rest are one-shot presses handled in the event switch.
 * Nothing is listed here that the engine does not implement.
 */
typedef enum nov_key_action {
    NOV_KEY_THRUST = 0, /* held */
    NOV_KEY_REVERSE,    /* held */
    NOV_KEY_LEFT,       /* held */
    NOV_KEY_RIGHT,      /* held */
    NOV_KEY_FIRE,       /* held */
    NOV_KEY_SECONDARY,  /* held */
    NOV_KEY_AFTERBURNER,/* held */
    NOV_KEY_LAND,
    NOV_KEY_HYPER,
    NOV_KEY_JUMP,
    NOV_KEY_MAP,
    NOV_KEY_HAIL,
    NOV_KEY_BOARD,
    NOV_KEY_COUNT
} nov_key_action;

/* Held actions come first; this is where the one-shot presses start. */
#define NOV_KEY_FIRST_PRESS NOV_KEY_LAND

/* One binding per action; values are SDL keycodes. */
typedef struct nov_keymap {
    int key[NOV_KEY_COUNT];
} nov_keymap;

/* Restore the engine's built-in defaults. */
void nov_keys_defaults(nov_keymap *m);

/* The action bound to `keycode`, or NOV_KEY_COUNT when none is. */
nov_key_action nov_keys_action(const nov_keymap *m, int keycode);

/* Bind `action` to `keycode`, clearing any other action that held it. */
void nov_keys_bind(nov_keymap *m, nov_key_action action, int keycode);

/*
 * Translate a pressed key into the default key for whatever action it is
 * bound to, so input handling can keep switching on the built-in keys
 * while still honouring a remap. Keys bound to nothing pass through, and
 * a key that is *itself* a default for some other action still resolves
 * to its own binding first.
 */
int nov_keys_canonical(const nov_keymap *m, int keycode);

/* The engine's built-in key for an action, whatever it is bound to now. */
int nov_keys_default_for(nov_key_action a);

/* Stable short name for an action, for the dialog and for saving. */
const char *nov_keys_action_name(nov_key_action a);

/*
 * Printable name of a keycode ("A", "Space", "Left"), into `buf`.
 * Returns buf.
 */
const char *nov_keys_key_name(int keycode, char *buf, size_t n);

/*
 * CE's default key for slot `index` of STR# 129, or 0 when the slot is
 * empty or the resource is missing. Exposed so the mapping work above
 * can be finished against real data rather than from memory.
 */
int nov_keys_ce_default(const nov_store *store, int index);

#ifdef __cplusplus
}
#endif

#endif /* NOV_KEYS_H */
