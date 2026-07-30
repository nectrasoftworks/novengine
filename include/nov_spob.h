#ifndef NOV_SPOB_H
#define NOV_SPOB_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* flags1 (Bible / PE land path): */
#define NOV_SPOB_CAN_LAND      0x00000001u
#define NOV_SPOB_COMMODITY     0x00000002u
#define NOV_SPOB_OUTFIT        0x00000004u
#define NOV_SPOB_SHIPYARD      0x00000008u
#define NOV_SPOB_STATION       0x00000010u
#define NOV_SPOB_UNINHABITED   0x00000020u
#define NOV_SPOB_BAR           0x00000040u

/* spöb Flags2: loop the ambient sound rather than replaying it on a timer. */
#define NOV_SPOB2_LOOP_SOUND   0x0010u

/* flags2 (Bible / PE TryLandOrDock): */
#define NOV_SPOB2_HYPERGATE    0x1000u
#define NOV_SPOB2_WORMHOLE     0x2000u

/*
 * PE TryLandOrDock 00457580 landing-hail rules (R22): the landing
 * request IS a hail. flags1 0x10 (STATION) picks "docking" over
 * "landing" phrasing for fees/denials; flags1 0x20 (UNINHABITED) means
 * nobody answers — PE arms the 0x2ee response timer, prints STR# 2002
 * idx 0x35 "No response." and lets you land unattended.
 */

enum { NOV_SPOB_MAX_SPECIAL_TECH = 3 };

typedef struct nov_spob {
    nov_i16  id;
    char     name[256];
    nov_i16  x_pos;     /* system-local coords; (0,0) = center */
    nov_i16  y_pos;
    nov_i16  graphics;  /* type / spin graphic index 0–255 */
    nov_u32  flags1;
    nov_u16  flags2;
    nov_i16  tribute;
    nov_i16  tech_level;
    nov_i16  special_tech[NOV_SPOB_MAX_SPECIAL_TECH];
    nov_i16  government;
    nov_i16  min_status;
    nov_i16  cust_pic_id; /* landscape PICT, or <128 for none */
    /*
     * Ambient spaceport sound (Bible CustSndID). Below 128 means none.
     * Flags2 0x0010 loops it; otherwise the PE replays it on a timer of
     * 480 + random(480) ticks, i.e. 8-16 s at 60 Hz, and immediately when
     * the landscape is clicked.
     */
    nov_i16  cust_snd_id;
    /*
     * Bible HyperLink1-8: "IDs of the spöb resources of up to eight other
     * hypergates or wormholes to which this hypergate (or wormhole) is
     * connected." Disk +38; -1 for unused. CE leaves these empty on every
     * shipping gate except spöb 514 "Link", which points at wormhole 468 —
     * that lone entry is what pins the offset.
     */
    nov_i16  hyper_links[8];
    /*
     * Landing/docking fee (disk +0x234 → PE mem +0x38): charged once,
     * on landing, and skipped for stellars you have already visited
     * (TryLandOrDock 00457580). Denial strings STR# 2002 0x3d + 0x3e
     * hypergate / 0x3f docking / 0x40 landing.
     */
    nov_i32  land_fee;
} nov_spob;

int nov_spob_parse(nov_spob *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/* Normal port dock: CanLand, not uninhabited, not hypergate/wormhole. */
int nov_spob_can_land(const nov_spob *s);

/* Hypergate (flags2) — transit, not outfit port. */
int nov_spob_is_hypergate(const nov_spob *s);
/* Wormhole (flags2) — transit. */
int nov_spob_is_wormhole(const nov_spob *s);
/* Either transit type. */
int nov_spob_is_transit(const nov_spob *s);

/* 1 if item/ship tech is sold here (base tech or exact special-tech match). */
int nov_spob_offers_tech(const nov_spob *s, nov_i16 tech_level);

int nov_spob_has_outfit(const nov_spob *s);
int nov_spob_has_shipyard(const nov_spob *s);
int nov_spob_has_bar(const nov_spob *s);

/*
 * dësc IDs (Nova Bible + PE FUN_004bd3c0 validation):
 *   landing: spob id (128–2175)
 *   bar:     10000 + (spob_id - 128)  when HasBar
 */
nov_i16 nov_spob_landing_desc_id(nov_i16 spob_id);
nov_i16 nov_spob_bar_desc_id(nov_i16 spob_id);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SPOB_H */
