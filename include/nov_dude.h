#ifndef NOV_DUDE_H
#define NOV_DUDE_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * dëde resource (Nova Bible "dude"): a pool of ship classes that share an AI
 * type, government and boarding booty. Disk layout verified against CE data
 * (dude 128 "Lone Federation Ship": AIType 4, Govt 128, InfoTypes 0x8000,
 * 13 ship ids from +0x08, probabilities from +0x28 summing to 100):
 *
 *   +0x00 AIType (0 = use each ship's own inherent type)
 *   +0x02 Govt (-1 independent)
 *   +0x04 Booty / Flags — ONE WORD, see below
 *   +0x06 InfoTypes
 *   +0x08 ShipType  × 16
 *   +0x28 Probability × 16
 *
 * The Bible lists "Booty" and "Flags" as separate fields, but its Flags
 * table is the booty bits verbatim — 0x0001 food through 0x0040 money —
 * with one extra, 0x0100 "ships of this dude type can't be hit by the
 * player and their shots can't hit the player". They are the same word
 * at +0x04, and the record has no second flags field.
 *
 * Reading one at +0x48 instead — which is where a separate Flags field
 * would have gone had it existed — picked up an unrelated quad that is
 * -1 in eleven CE records and 0x532..0x534 in three more. Every one of
 * those has bit 0x0100 set, so fourteen düde classes came out
 * untouchable: the Lone Federation Ship, five small interceptors, the
 * Krypt, the Hyperioid and Michaleen's Honourguard among them. You could
 * not shoot them and they could not shoot you.
 *
 * No CE düde sets 0x0100, which fits what the Bible says it is for —
 * AuxShip mission escorts — given that no CE mission has aux ships.
 */
enum { NOV_DUDE_SHIPS = 16 };

typedef struct nov_dude {
    nov_i16 id;
    char    name[64];
    nov_i16 ai_type;
    nov_i16 govt;
    /*
     * Booty and Flags are the same word; `flags` is kept as a name for
     * the bits above 0x00ff so the two uses read clearly at their call
     * sites, but both come from disk +0x04.
     */
    nov_u16 booty;
    nov_u16 info_types;
    nov_u16 flags;
    nov_i16 ship_type[NOV_DUDE_SHIPS];
    nov_i16 probability[NOV_DUDE_SHIPS];
    int     ship_count; /* entries with a usable ship id */
    int     loaded;
} nov_dude;

/* Bible dude Flags */
#define NOV_DUDE_FLAG_NO_PLAYER_HIT 0x0100u /* mutually untouchable w/ player */

/* Bible dude Booty */
#define NOV_DUDE_BOOTY_FOOD    0x0001u
#define NOV_DUDE_BOOTY_INDUST  0x0002u
#define NOV_DUDE_BOOTY_MEDICAL 0x0004u
#define NOV_DUDE_BOOTY_LUXURY  0x0008u
#define NOV_DUDE_BOOTY_METAL   0x0010u
#define NOV_DUDE_BOOTY_EQUIP   0x0020u
#define NOV_DUDE_BOOTY_MONEY   0x0040u

int nov_dude_parse(nov_dude *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

int nov_dude_load(nov_dude *out, const nov_store *store, nov_i16 dude_id);

/*
 * Weighted ship pick (Bible Probability fields). `roll` is any non-negative
 * value; it is taken modulo the probability total, so callers can pass a raw
 * random number. Falls back to the first usable ship id when probabilities
 * are absent. Returns -1 when the dude lists no ships.
 *
 * PE: FUN_0046b4b0 — close, the PE returns the slot and honours its
 * shipclass availability gate.
 */
nov_i16 nov_dude_pick_ship(const nov_dude *d, unsigned roll);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DUDE_H */
