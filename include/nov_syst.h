#ifndef NOV_SYST_H
#define NOV_SYST_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { NOV_SYST_MAX_STELLARS = 16, NOV_SYST_MAX_HYPER = 16 };

typedef struct nov_syst {
    nov_i16 id;
    char    name[256];
    nov_i16 galaxy_x; /* map position */
    nov_i16 galaxy_y;
    nov_i16 hyperlinks[NOV_SYST_MAX_HYPER]; /* system IDs or -1 */
    nov_i16 stellars[NOV_SYST_MAX_STELLARS];  /* spöb IDs or -1 */
    /*
     * Bible: DudeTypes ×8 (+68) with % Prob ×8 (+84), AvgShips (+100) —
     * "this number of ships, +/- 50%", 0 = empty system.
     */
    nov_i16 dude_types[8];
    nov_i16 dude_probs[8];
    nov_i16 num_ships; /* AvgShips */
    nov_i16 government;
    /*
     * Bible: BkgndColor "encoded the same as HTML colors (RRGGBB), set to
     * zero for pure black", then Murk "0-100 ... a value less than zero is
     * equivalent to zero murk but also hides the starfield". Disk offsets
     * confirmed across all 545 CE systems: the u32 at +142 is always
     * <= 0x00ffffff and the i16 at +146 only ever holds small values, with
     * control-bit text starting at +150.
     */
    nov_u32 bkgnd_color; /* 0x00RRGGBB */
    nov_i16 murk;
    /*
     * Bible, "what kinds of navigation hazards to put in the system":
     * Asteroids "from 0 to 16" and Interference "0 is no static, 100 is
     * complete sensor blackout", then AstTypes, "flag bits that determine
     * what types of asteroids will appear" over röid 128..143.
     *
     * Disk offsets pinned against all 541 CE systems: +106 spans 0..10
     * (533 non-zero), +108 spans 0..80, and every system with asteroids
     * has a non-zero mask at +148.
     */
    nov_i16 asteroids;
    nov_i16 interference;
    /*
     * Reinforcements (PE loader: disk +0x196 / +0x198 -> runtime +0xbe /
     * +0xc0). A ship of an allied government that is losing badly enough
     * calls in this flët; the interval is the cooldown in frames before
     * another call is possible. 344 CE systems set one.
     */
    nov_i16 reinforce_fleet;    /* raw 128-based flët id, or -1 */
    /*
     * Bible ReinfTime (disk +0x198): frames between the call and the
     * fleet's arrival — CE uses 300..900, ten to thirty seconds.
     */
    nov_i16 reinforce_time;
    /*
     * Bible ReinfIntrval (disk +0x19a): DAYS until the fleet is
     * available again after a call — CE uses 1..9. The PE keeps the
     * countdown on the resident sÿst record (+0xc4) and the day tick
     * decrements it; it persists across visits.
     */
    nov_i16 reinforce_interval;
    nov_u16 ast_types;
} nov_syst;

int nov_syst_parse(nov_syst *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size);

/*
 * Ships to place now: AvgShips ±50 % (Bible), 0 for an empty system.
 * `roll` seeds the variation so callers stay deterministic.
 *
 * PE: Bible sÿst AvgShips — match.
 */
int nov_syst_ship_count(const nov_syst *s, unsigned roll);

/* Weighted DudeTypes pick (Bible % Prob); -1 when the system lists none. */
nov_i16 nov_syst_pick_dude(const nov_syst *s, unsigned roll);

/* Count hyperlink slots with id > 0 (may include name-duplicates). */
int nov_syst_hyper_count(const nov_syst *s);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SYST_H */
