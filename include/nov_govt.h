#ifndef NOV_GOVT_H
#define NOV_GOVT_H

#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * gövt resource (Nova Bible "govt"). Disk layout is the Bible field order as
 * consecutive BE i16 with no padding — verified against CE data: Federation
 * (id 128) has MaxOdds 200 at +0x16 and Interface 100 / NewsPic -32768 at
 * +0x30/+0x32, and the govt name string begins at +0x34.
 *
 * PE runtime table: DAT_005912d0, stride 0x88; flags @+0x20, Flags2 @+0x24,
 * MaxOdds-as-ratio @+0x60, per-govt ship speed/accel multiplier @+0x64
 * (GetMaxSpeed / GetAccel).
 */
/*
 * oütf ModType 44 unset marker. -1 is a real value there, meaning
 * "inhibit everyone", so the absence of the outfit needs its own value.
 */
#define NOV_REINF_NO_INHIBITOR (-32768)

typedef struct nov_govt {
    nov_i16 id;
    char    name[64];
    nov_i16 voice_type;
    nov_u16 flags;
    nov_u16 flags2;
    /*
     * Bible: "The government's theme color, encoded the same as HTML
     * colors (00RRGGBB)", then ShipColor. Disk offsets confirmed across
     * all 68 CE governments: both are <= 0x00ffffff and Color is set on
     * 66 of them.
     */
    nov_u32 color;
    nov_u32 ship_color;
    nov_i16 crime_tol;
    nov_i16 scan_fine;
    nov_i16 smug_penalty;
    nov_i16 disab_penalty;
    nov_i16 board_penalty;
    nov_i16 kill_penalty;
    nov_i16 shoot_penalty;
    nov_i16 initial_rec;
    nov_i16 max_odds; /* 100 = 1:1 (Bible) */
    /* Bible: matched bit-for-bit against a mïsn ScanMask to decide
     * whether this government considers that mission's cargo illegal.
     * Disk +0x32 (PE loader → runtime +0x24). */
    nov_u16 scan_mask;
    nov_i16 class_id[4];
    /*
     * Bible InhJam1-4: "the government's inherent jamming ability for
     * each of the four jamming types, from 0 to 100%." Disk +0x5c.
     * Flags 0x0080 halves it for this government's freighters.
     */
    nov_i16 inh_jam[4];
    nov_i16 ally[4];
    nov_i16 enemy[4];
    /*
     * Bible SkillMult @disk +0x30 (PE govt+0x64): NPC speed multiplier %,
     * < 1 → 100. nov_govt_speed_mult() gives the resolved factor.
     */
    nov_i16 skill_mult;
    /*
     * Bible NewsPic: "ID of a PICT resource to use as the background of
     * the news window … values less than 128 are ignored and the
     * standard independent/generic news background (ID 9000) is
     * substituted instead." Disk +0xae → PE govt runtime +0x44, which
     * Holovid (0047d180) reads and floors to 9000 itself. An earlier
     * guess of disk +0x34 was inside the name string — the eight CE
     * governments that set the field prove +0xae (9000..9008).
     */
    nov_i16 news_pic;
    /*
     * Bible Interface, disk +0xac (PE loader 004bd3c0 → govt runtime
     * +0x42, floored to -1 below 128): "ID of an ntf resource to use
     * when the player is flying a ship whose inherent attributes govt or
     * inherent combat govt is equal to this govt type." -1 = unset.
     */
    nov_i16 interface_id;
    int     loaded;
} nov_govt;

/* Bible govt Flags */
/*
 * Flags2 bits used by the star map's political boundaries (Bible gövt
 * Flags2, and PE FUN_004aa070 reads them at runtime +0x22).
 */
#define NOV_GOVT2_MINOR_BORDER  0x0002u /* smaller boundary radius */
#define NOV_GOVT2_NO_BORDER     0x0004u /* contributes no boundary at all */
/*
 * Bible gövt Flags2, the hypergate preferences the AI stellar picker
 * reads (PE FUN_0040c790 tests exactly these three bits):
 *   0x0020 "ships of this govt don't use hypergates"
 *   0x0040 "prefer to use hypergates instead of jumping out"
 *   0x0080 "prefer to use wormholes instead of jumping out"
 */
#define NOV_GOVT2_ROADSIDE_ASSIST 0x0010u /* repairs/refuels the player free */
#define NOV_GOVT2_NO_HYPERGATE  0x0020u
#define NOV_GOVT2_PREF_GATE     0x0040u
#define NOV_GOVT2_PREF_WORMHOLE 0x0080u

#define NOV_GOVT_XENOPHOBIC     0x0001u /* warships attack all but allies */
#define NOV_GOVT_ATTACK_CRIMINAL 0x0002u /* attacks criminal player at home */
#define NOV_GOVT_ALWAYS_ATTACK  0x0004u
#define NOV_GOVT_SHOTS_PASS     0x0008u /* player's shots miss this govt */
#define NOV_GOVT_RETREATS       0x0010u /* warships retreat on low shields */
#define NOV_GOVT_IGNORE_ATTACKED 0x0020u
#define NOV_GOVT_NEVER_ATTACK   0x0040u
#define NOV_GOVT_FREIGHTER_JAM  0x0080u
/*
 * "Keeps no legal record". It does more than suppress the record: the PE's
 * relation tests (FUN_0046bc90 / FUN_0046bdf0) both bail out the moment
 * either side carries it, so such a government is neither ally nor enemy
 * of anyone — not even of a government that names its class. Bounty
 * hunters and the like sit outside the diplomatic graph entirely.
 */
#define NOV_GOVT_NO_RECORD      0x0800u
#define NOV_GOVT_GREEDY_BRIBE   0x8000u /* larger bribe %, planets always take */

/*
 * The loader sweeps ids 128 through 383 — 004c2ce2's `SUB EBX,-0x80` over
 * a 256-iteration loop bounded by `CMP BP,0x100` — and IsAlly/IsEnemy
 * range-check their arguments in that same index space. A bound of 256
 * made ids 256..383 unreachable twice over, once in the sweep and again
 * in nov_govt_get, so a conversion with more than 128 governments lost
 * every one above 255 and each read back as "unset". Stock Nova ships 68,
 * ids 128..195, so nothing there is affected.
 */
enum { NOV_GOVT_MAX = 384, NOV_GOVT_FIRST_ID = 128 };

int nov_govt_parse(nov_govt *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

int nov_govt_load(nov_govt *out, const nov_store *store, nov_i16 id);

/* Resolved SkillMult factor: < 1 → 1.0, else × 0.01 (PE 004bd3c0). */
float nov_govt_speed_mult(const nov_govt *g);

/* Cached table of every gövt in the store. */
typedef struct nov_govt_table {
    nov_govt g[NOV_GOVT_MAX];
    int      count; /* number loaded */
} nov_govt_table;

void nov_govt_table_init(nov_govt_table *t);
int nov_govt_table_load(nov_govt_table *t, const nov_store *store);
const nov_govt *nov_govt_get(const nov_govt_table *t, nov_i16 id);

/*
 * Bible relations: two govts are allied when either one lists a class of the
 * other in its Ally fields (same for Enemy). Identical ids are always allied;
 * id < 0 (independent) is neither ally nor enemy.
 *
 * PE: Bible gövt Classes / Allies / Enemies — match.
 */
int nov_govt_allied(const nov_govt_table *t, nov_i16 a, nov_i16 b);

/*
 * The news-window background PICT for a stellar owned by `govt`: the
 * government's NewsPic, or the generic 9000 when it has none (or the
 * stellar is independent).
 *
 * PE: FUN_0047d180 [Holovid] — match, its PICT choice and 9000 fallback.
 */
nov_i16 nov_govt_news_pict(const nov_govt_table *t, nov_i16 govt);
int nov_govt_enemy(const nov_govt_table *t, nov_i16 a, nov_i16 b);

/*
 * Classmates: the same government, or two naming the same class in the
 * same slot. AvailStel's 30000 and 31000 bands use it.
 */
int nov_govt_classmate(const nov_govt_table *t, nov_i16 a, nov_i16 b);

/* MaxOdds as a ratio (PE stores this at govt+0x60): 200 → 2.0. */
float nov_govt_max_odds_ratio(const nov_govt *g);

/*
 * Will ships of `g` attack the player, given the player's legal record in
 * this govt's space? The order is never-attack, always-attack, xenophobia,
 * then a record below -CrimeTol (a negative record is the criminal one).
 *
 * PE: Bible gövt Flags 0x0040 / 0x0004 / 0x0001 and CrimeTol — match.
 */
int nov_govt_hostile_to_player(const nov_govt *g, int player_legal_record);

#ifdef __cplusplus
}
#endif

#endif /* NOV_GOVT_H */
