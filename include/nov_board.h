#ifndef NOV_BOARD_H
#define NOV_BOARD_H

#include "nov_dude.h"
#include "nov_ship.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Boarding / plunder — clean-room port of PE `FUN_00484230` (what is aboard +
 * capture odds) and `FUN_00482940` (the dialog loop and its escalating risk).
 * docs/re/boarding.md.
 *
 * The mechanic PE actually implements is a **greed gamble**: a danger counter
 * starts at random 15..40, every plunder action multiplies it, and before each
 * further action a random(100) roll against the counter can make the crew
 * scuttle the ship, ending the boarding with nothing more gained.
 */

/* Danger multipliers per action (PE doubles). */
#define NOV_BOARD_DANGER_CARGO  2.0f  /* DAT_00575900 — also outfits */
#define NOV_BOARD_DANGER_MONEY  1.25f /* DAT_00575908 */
#define NOV_BOARD_DANGER_FUEL   1.5f  /* DAT_005758e0 */
/* Captured ships arrive at half armour (DAT_005758a0). */
#define NOV_BOARD_CAPTURE_ARMOR 0.5f
/* Money is ~2.5 % of hull cost (DAT_00575910 × DAT_00575918). */
#define NOV_BOARD_MONEY_FRAC    0.025f
#define NOV_BOARD_MONEY_MIN     1000
/* Escorts lend 10 % of their crew and strength (DAT_00575920). */
#define NOV_BOARD_ESCORT_FRAC   0.1f
/* Capture odds divisor (DAT_00575928) and cap (PE 0x4b). */
/*
 * The divisor under the victim's STRENGTH, not its crew: the PE's
 * 10.0 at 0x00575928. The name is a leftover from when this was read as
 * a crew ratio.
 */
#define NOV_BOARD_CREW_FACTOR   10.0f
#define NOV_BOARD_CAPTURE_MAX   75

typedef enum nov_board_action {
    NOV_BOARD_DONE = 0,
    NOV_BOARD_TAKE_CARGO = 1,
    NOV_BOARD_TAKE_MONEY = 2,
    NOV_BOARD_TAKE_OUTFIT = 3,
    NOV_BOARD_TAKE_FUEL = 4,
    NOV_BOARD_CAPTURE = 5
} nov_board_action;

/* What this particular victim is carrying (rolled once when boarding). */
typedef struct nov_board_loot {
    int     credits;      /* -1 = none */
    int     cargo_type;   /* 0..5 commodity index, -1 = none */
    int     cargo_qty;
    nov_i16 outfit_id;    /* -1 = none */
    int     outfit_count;
    int     fuel;         /* units */
    int     capture_pct;  /* 0 = cannot be captured */
    float   danger;       /* current risk 0..100 */
} nov_board_loot;

/* Inputs for the roll — all engine-side facts. */
typedef struct nov_board_in {
    const nov_ship_class *target;      /* victim hull */
    nov_u16 booty;                     /* dëde Booty flags */
    int     target_govt_exempt;        /* victim govt flag 0x0800 */
    int     capturable;                /* victim hull may be captured */
    int     escort_roster_full;        /* PE FUN_00468920 said no */
    int     player_crew;               /* player hull Crew */
    int     player_strength;           /* player hull Strength */
    int     player_marines;            /* Σ ModType-25 ModVal owned */
    /*
     * Escort totals: only hulls whose AiType is above 2 count — a
     * freighter wingman is no help boarding (PE BoardScan sweep).
     */
    int     escort_crew;               /* Σ warship-escort hull Crew */
    int     escort_strength;           /* Σ warship-escort hull Strength */
    /* Σ |ModVal| of negative ModType 25 — flat percentage bonus. */
    int     player_marines_flat;
    /*
     * Credits this particular ship carries, or zero to derive them from
     * the hull's cost as every ordinary trader does. A përs sets it from
     * its own Credits field, +/- 25% — and the Bible reads zero there as
     * "ignored (no credits)", which is the same thing.
     */
    int     carried_credits;
    unsigned roll;                     /* pseudo-random seed for the roll */
} nov_board_in;

/*
 * Roll what is aboard. Deterministic in `roll` so tests and replays agree.
 * Money is ~2.5 % of hull cost (min 1000) when the dude carries money;
 * cargo is 50–100 % of the victim's hold of a random flagged commodity;
 * fuel is a random multiple of 10 up to the hull's capacity.
 *
 * PE: FUN_00484230 [BoardScan] — subset; a përs's own outfit grant is
 * nov_board_grant, and the general plunderable-outfit roll is not ported.
 */
void nov_board_roll(const nov_board_in *in, nov_board_loot *out);

/*
 * Resolve a përs's GrantClass/GrantProb/GrantCount into a granted outfit
 * (see nov_board.c). Needs the store to enumerate outfits by ItemClass.
 */
struct nov_store;
void nov_board_grant(const struct nov_store *store,
                     int grant_class,
                     int grant_prob,
                     int grant_count,
                     unsigned roll,
                     nov_i16 *out_id,
                     int *out_count);

/*
 * Capture chance in percent (PE FUN_00484230 tail).
 *
 * Crew and strength are NOT interchangeable here, and this comment used
 * to have them the wrong way round — it survived the fix to the code and
 * would have talked the next reader back out of it:
 *
 *   crew     = player crew     + 0.1 x escort crew
 *   strength = player strength + marines + 0.1 x escort strength
 *   pct      = strength / (target strength x 10) x 100
 *   +10      when CREW exceeds 5 x the target's crew
 *   then +5 - rnd(11), clamped to 1..75
 *
 * Marines count as strength, not as crew. The result is 0 when the
 * target is exempt, uncapturable, crewless, or the escort roster is
 * full. Escorts only contribute when their hull's AiType is above 2, and
 * a negative ModType-25 outfit adds straight to the percentage.
 *
 * PE: FUN_00484230 [BoardScan] — match, its tail.
 */
int nov_board_capture_pct(const nov_board_in *in);

/* Starting danger: PE random(26) + 15 → 15..40. */
float nov_board_start_danger(unsigned roll);

/*
 * Multiplier PE applies to the danger counter after `action`.
 * Cargo and outfits double it, money ×1.25, fuel ×1.5.
 *
 * PE: FUN_00482940 [BoardDialog] — match.
 */
float nov_board_danger_mult(int action);

/*
 * Roll the pre-action risk check: 1 when the crew scuttles the ship
 * (PE `random(100) <= danger`), which ends the boarding.
 *
 * PE: FUN_00482940 [BoardDialog] — match.
 */
int nov_board_risk_triggers(float danger, unsigned roll);

#ifdef __cplusplus
}
#endif

#endif /* NOV_BOARD_H */
