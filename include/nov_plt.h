#ifndef NOV_PLT_H
#define NOV_PLT_H

#include "nov_bits.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * CE pilot file (.plt) reader — clean-room port of PilotFileRead
 * 004cb260 (docs/re/pilot-file-ce.md). The file is one flat,
 * unencrypted big-endian record (~0xE952 bytes); FUN_008725b0 only
 * checks that the leading stellar index is < 0x800.
 */

enum { NOV_PLT_MIN_SIZE = 0xE952 };

typedef struct nov_plt {
    nov_i16 stellar;      /* +0x00 spöb index (not id); −1 = unknown */
    nov_i16 ship_class;   /* +0x02 shïp index (id − 128) */
    nov_i16 cargo[6];     /* +0x04 six standard commodities */
    nov_i16 month;        /* +0x14 */
    nov_i16 year;         /* +0x16 */
    nov_i16 day;          /* +0x18 */
    nov_i32 credits;      /* +0x281a */
    nov_i32 rating;       /* +0xe94e Σ Strength of kills */
    nov_i16 outfits[0x200];  /* +0x101a counts by outfit id − 128 */
    nov_i16 weapons[0x100];  /* +0x241a counts by weapon id − 128 */
    nov_i16 ammo[0x100];     /* +0x261a rounds by weapon id − 128 */
    nov_bits bits;           /* +0xb7be one byte per control bit */
    nov_u8  visited[0x800];  /* +0xdece per-stellar explored flags */
    /*
     * Active missions imported from the real game's pilot file: 16
     * status blocks at +0x281e (byte 0 the active flag) and 16 runtime
     * images at +0x295e whose +0x4d holds the mission INDEX (id - 128).
     * misn_count active slots, their resource ids in misn_id.
     */
    nov_i16 misn_id[16];
    int     misn_count;
} nov_plt;

/* Parse a whole .plt blob. NOV_OK, or NOV_ERR_FORMAT on bad size/lead. */
int nov_plt_parse(nov_plt *out, const nov_u8 *data, size_t size);

/* Load + parse a .plt file from disk. */
int nov_plt_load(nov_plt *out, const char *path);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PLT_H */
