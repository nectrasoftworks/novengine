#ifndef NOV_PERS_H
#define NOV_PERS_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * përs (special ship) resource — clean-room port of the loader block
 * in FUN_004bd3c0 (PE table DAT_005912d4, stride 0x794).
 *
 * Verified disk → PE-memory mapping:
 *   +0x28 → mem +0x61c  aggression / grudge scale (÷ _DAT_00575e48)
 *   +0x2a → mem +0x12   government
 *   +0x2c → mem +0x0c
 *   +0x2e → mem +0x0e
 *   +0x30 → mem +0x10   LinkMission (id, < 0x80 → none, else −0x80)
 *   +0x32 → mem +0x14   Flags
 *   +0x17e → mem +0x16
 *   +0x0a  → mem +0x0a  ShipType, valid 0x80..0x37f (else cleared),
 *            rebased by −0x80 and checked against the shïp table
 *            ("refers to nonexistent ship type" warning).
 */

/* Bible/PE përs Flags (mem +0x14), verified at their use sites. */
#define NOV_PERS_FLAG_NO_HAIL_MISN 0x0200u /* skip the hail mission offer */
#define NOV_PERS_FLAG_DISABLE_AFTER 0x0100u /* clear the përs once used */
#define NOV_PERS_FLAG_HYPER_AFTER 0x0800u   /* it jumps out after talking */
#define NOV_PERS_FLAG_SHIP_SWAP 0x0040u     /* mission may swap its ship */

typedef struct nov_pers {
    nov_i16 id;
    char    name[256];
    nov_i16 ship_type;    /* shïp id, or −1 */
    nov_i16 govt;         /* government id, or −1 */
    nov_i16 link_mission; /* mïsn id offered when hailed, or −1 */
    nov_u16 flags;
    nov_i16 aggression;
} nov_pers;

int nov_pers_parse(nov_pers *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Load përs by resource id. */
int nov_pers_load(nov_pers *out, const nov_store *store, nov_i16 id);

/*
 * Does hailing this përs offer its mission? PE (00454910): the përs
 * must have a LinkMission and must NOT carry flag 0x0200.
 *
 * PE: FUN_00454910 — subset, the LinkMission + flag 0x0200 gate.
 */
int nov_pers_offers_mission(const nov_pers *p);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PERS_H */
