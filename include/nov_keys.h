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
 * PE's key dialog, DITL 4002 "new key prefs" — three columns of 12/11/11
 * key slots plus OK, Cancel and Set Default.
 *
 * The PE's 34 slots and their factory bindings are now recovered; see
 * docs/re/keys.md for the table, the addresses and the evidence. Two
 * corrections to what this comment used to say: the keycodes are PC
 * set-1 scancodes, not Mac virtual keycodes, and STR# 129 is the *Mac*
 * build's keycode->name table (entry i names Mac keycode i+7), so it
 * never carried the slot mapping and nov_keys_ce_default cannot recover
 * one.
 *
 * The defaults below ARE the PE's: arrows to steer, space/ctrl to fire,
 * Z for the afterburner, and the rest letter-for-letter from
 * FUN_004b4400. Where the PE hangs two meanings on one key with a
 * modifier, so do we — plain N clears the jump destination and alt-N
 * the target, exactly as at 0044ddb5 / 0044b824.
 */

/*
 * The engine's controls, in action order. The first seven are read as
 * held keys each frame; the rest are one-shot presses handled in the
 * event switch. Nothing is listed here that the engine does not
 * implement — the PE has 34 actions and we cover a subset.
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
    /*
     * Target selection. The PE keeps the selected ship in the player
     * record and drives it from these four; cycling counts down instead
     * of up when shift is held, and includes the player's own escorts
     * only while ctrl is.
     */
    NOV_KEY_TARGET_NEXT,   /* PE: ` — cycle */
    NOV_KEY_TARGET_NEAREST,/* PE: R — nearest, alt to include disabled */
    NOV_KEY_TARGET_CLEAR,  /* PE: alt-N; plain N clears the destination */
    NOV_KEY_DEST_CYCLE,    /* PE: \ — cycle the hyperspace destination */
    NOV_KEY_TURN_TO,       /* PE: A — face the target, else the stellar */
    /*
     * PE: W — cycle which mounted weapon the secondary trigger fires.
     * The PE reads this at 0044eab4 through the flight key gate
     * (FUN_00469ca0), so it is suppressed while a menu is up like every
     * other flight key.
     */
    NOV_KEY_SECOND_NEXT,
    /*
     * PE: K — jettison cargo (slot 26, DAT_00591504, read at 00451907
     * through the flight gate). Alt held dumps mission cargo too, which
     * aborts those missions.
     */
    NOV_KEY_JETTISON,
    /*
     * PE slot 27 (DAT_00591508, 004510b9): eject in the escape pod.
     * You leave the hull behind, disabled, exactly where it was, and
     * fly away in ship 895 — the one CE calls "Escape Pod".
     */
    NOV_KEY_EJECT,
    /*
     * Toggle the cloaking device. HandleShip 00434260 runs the level up
     * and down and charges the two ModVal nibbles for it; the fire
     * predicate FUN_00468990 then refuses every weapon that is not
     * marked Flags2 0x4000 while it is up.
     */
    NOV_KEY_CLOAK,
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

/*
 * Is `keycode` already bound to some action other than `except`?
 * Returns that action, or NOV_KEY_COUNT when the binding is free.
 *
 * The Key Settings dialog refuses to close while any row conflicts and
 * selects the offending row instead — two actions cannot share a key.
 *
 * PE: FUN_00466c10 [KeyConflict] — match, its scan over the 34 binding
 * globals skipping the row being asked about.
 */
nov_key_action nov_keys_conflict(const nov_keymap *m,
                                 int keycode,
                                 nov_key_action except);

/*
 * The first action whose binding collides with another's, or
 * NOV_KEY_COUNT when the whole map is clean.
 *
 * PE: FUN_0048b280 [KeySettingsDialog] — match, its OK-button sweep.
 */
nov_key_action nov_keys_first_conflict(const nov_keymap *m);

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
 *
 * PE: none — the PE dispatches on the live binding global at each site.
 */
int nov_keys_canonical(const nov_keymap *m, int keycode);

/* The engine's built-in key for an action, whatever it is bound to now. */
int nov_keys_default_for(nov_key_action a);

/* Stable short name for an action, for the dialog and for saving. */
const char *nov_keys_action_name(nov_key_action a);

/*
 * Printable name of a keycode ("A", "Space", "Left"), into `buf`.
 * Returns buf.
 *
 * PE: none — SDL keycodes have no PE counterpart; the names match the
 * PE's own table at 0x005776dc.
 */
const char *nov_keys_key_name(int keycode, char *buf, size_t n);

/*
 * The name of the key the PE binds `a` to out of the box ("`", "R",
 * "Space"), or NULL for an action the PE has no slot for. Recovered
 * from FUN_004b4400; see docs/re/keys.md.
 *
 * PE: FUN_004b4400 — subset, 18 of the PE's 34 rebindable actions.
 */
const char *nov_keys_pe_default(nov_key_action a);

/*
 * CE's default key for slot `index` of STR# 129, or 0 when the slot is
 * empty or the resource is missing.
 *
 * Kept for the prefs UI only. STR# 129 turned out to be the Mac build's
 * keycode->name table rather than a per-slot default list, so this does
 * NOT yield a binding for an action; use nov_keys_pe_default for that.
 *
 * PE: none — the CE engine takes its defaults from FUN_004b4400.
 */
int nov_keys_ce_default(const nov_store *store, int index);

/*
 * The PE reads the keyboard through three wrappers over the same platform
 * test (FUN_004f1900), and which one a call site uses decides what still
 * works while something is on screen. See docs/re/keys.md.
 *
 *   NOV_KEYGATE_FLIGHT   FUN_00469ca0 — the flight test. Honours the
 *                        keys-disabled flag, and while a menu is up also
 *                        swallows exactly the five escort-group keys 1-5.
 *                        That narrow blacklist is the whole reason the
 *                        wrapper exists.
 *   NOV_KEYGATE_PLAIN    FUN_00469cf0 — honours the keys-disabled flag
 *                        and nothing else.
 *   NOV_KEYGATE_PUMP     FUN_00469d10 — pumps the event queue first and
 *                        honours NOTHING. It is the only one of the three
 *                        that still answers while keys are disabled, which
 *                        is what lets a modal read a key the flight loop
 *                        cannot see.
 *
 * `scancode` is a PC set-1 code. `disabled` is the PE's DAT_00596d3c and
 * `menu_depth` its DAT_007354b4; pass 0 for both in ordinary flight.
 * Returns whether the caller should see the key at all — the actual key
 * state is the caller's to supply.
 *
 * PE: FUN_00469ca0 / FUN_00469cf0 / FUN_00469d10 — match, the gate each
 * applies; the platform read underneath is SDL's.
 */
typedef enum nov_keygate {
    NOV_KEYGATE_FLIGHT = 0,
    NOV_KEYGATE_PLAIN,
    NOV_KEYGATE_PUMP
} nov_keygate;

/* The five escort-group scancodes 1-5 that a menu swallows: 0x02..0x06. */
#define NOV_KEY_GROUP_FIRST_SCAN 0x02
#define NOV_KEY_GROUP_COUNT 5

int nov_keys_gate_allows(nov_keygate gate,
                         int scancode,
                         int disabled,
                         int menu_depth);

#ifdef __cplusplus
}
#endif

#endif /* NOV_KEYS_H */
