#ifndef NOV_SCRIPTFX_H
#define NOV_SCRIPTFX_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The set-expression effects that reach outside the pilot.
 *
 * Most of what a control-bit set expression does — bits, outfits,
 * ranks, missions — is pilot state, and the mission layer applies it
 * directly. Five operators are not: changing the player's ship, moving
 * them between systems, renaming the ship, and destroying or
 * regenerating a stellar all need the live world, which core cannot
 * reach. The app installs these at start-up; with none installed the
 * operators do nothing, which is what the fixtures want.
 *
 * PE: none — the PE's VM (FUN_00449370) touches its globals directly,
 * because its rules and its world are one binary.
 */
typedef struct nov_scriptfx {
    /*
     * Cxxx / Exxx / Hxxx. `mode` is 'C', 'E' or 'H' and says what
     * becomes of the outfit rack; see nov_bits.h.
     */
    void (*change_ship)(nov_i16 hull_id, char mode);
    /* Mxxx / Nxxx. `mode` is 'M' (land on the first stellar) or 'N'. */
    void (*move_player)(nov_i16 syst_id, char mode);
    /* Txxx: rename the ship from a random line of STR# `str_id`. */
    void (*rename_ship)(nov_i16 str_id);
    /* Yxxx / Uxxx. */
    void (*destroy_spob)(nov_i16 spob_id);
    void (*regen_spob)(nov_i16 spob_id);
} nov_scriptfx;

void nov_scriptfx_set(const nov_scriptfx *fx);
const nov_scriptfx *nov_scriptfx_get(void);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SCRIPTFX_H */
