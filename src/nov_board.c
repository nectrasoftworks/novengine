#include "nov_board.h"

#include "nov_outf.h"
#include "nov_store.h"

#include <string.h>

/*
 * Small deterministic PRNG so a given `roll` always yields the same loot.
 *
 * PE: none — PE draws from GameRandom; ours has to be replayable for the
 * tests.
 */
static unsigned rnd_next(unsigned *state)
{
    *state = (*state * 1103515245u) + 12345u;
    return (*state >> 16) & 0x7fffu;
}

/*
 * Uniform value below n.
 *
 * PE: none — see rnd_next.
 */
static int rnd_below(unsigned *state, int n)
{
    if (n <= 0) {
        return 0;
    }
    return (int)(rnd_next(state) % (unsigned)n);
}

/*
 * Danger the counter starts at: 15..40.
 *
 * PE: FUN_00482940 [BoardDialog] — match.
 */
float nov_board_start_danger(unsigned roll)
{
    unsigned st = roll * 2654435761u + 1u;
    /* PE rolls random(0x1a) + 0xf. */
    return (float)(rnd_below(&st, 26) + 15);
}

/*
 * What each plunder action multiplies the danger counter by.
 *
 * PE: FUN_00482940 [BoardDialog] — match.
 */
float nov_board_danger_mult(int action)
{
    switch (action) {
    case NOV_BOARD_TAKE_CARGO:
    case NOV_BOARD_TAKE_OUTFIT:
        return NOV_BOARD_DANGER_CARGO;
    case NOV_BOARD_TAKE_MONEY:
        return NOV_BOARD_DANGER_MONEY;
    case NOV_BOARD_TAKE_FUEL:
        return NOV_BOARD_DANGER_FUEL;
    default:
        return 1.0f;
    }
}

/*
 * The roll before each further action: 1 when the crew scuttles the ship
 * and the boarding ends with nothing more taken.
 *
 * PE: FUN_00482940 [BoardDialog] — match.
 */
int nov_board_risk_triggers(float danger, unsigned roll)
{
    unsigned st = roll * 69069u + 7u;
    int r = rnd_below(&st, 100);
    if (danger <= 0.0f) {
        return 0;
    }
    /* PE rolls random(100) <= danger → the crew destroys the ship. */
    return (float)r <= danger ? 1 : 0;
}

/*
 * Capture chance in percent.
 *
 * STRENGTH decides the odds and CREW decides the bonus, which is the
 * opposite way round from how it reads. The percentage is the boarder's
 * total strength over ten times the victim's Strength; the flat +10 goes
 * to a boarder whose total CREW is more than five times the victim's
 * Crew. Marines (ModType 25) are strength, not crew.
 *
 * Every constant is the PE's, read out of the binary: the escort
 * fraction 0.1 at 0x00575920, the divisor 10.0 at 0x00575928, the ×100
 * at 0x005758f8, the ±5 jitter and the 1..75 clamp.
 *
 * PE: FUN_00484230 [BoardScan] — match, its tail. The caller supplies
 * the accumulation with the PE's own rules: only escorts whose hull
 * AiType is above 2 go into escort_crew / escort_strength — a freighter
 * wingman is no help boarding — and a ModType 25 outfit with a NEGATIVE
 * ModVal lands in player_marines_flat, its magnitude added straight to
 * the finished percentage below instead of to strength.
 */
int nov_board_capture_pct(const nov_board_in *in)
{
    float crew;
    float strength;
    float pct;
    int target_crew;
    float target_strength;
    unsigned st;

    if (in == NULL || in->target == NULL) {
        return 0;
    }
    if (in->target_govt_exempt || !in->capturable || in->escort_roster_full) {
        return 0;
    }
    target_crew = (int)in->target->crew;
    if (target_crew <= 0) {
        return 0; /* Bible: Crew 0 cannot be captured */
    }
    target_strength = (float)in->target->strength;
    if (target_strength <= 0.0f) {
        return 0;
    }

    crew = (float)in->player_crew +
           (float)in->escort_crew * NOV_BOARD_ESCORT_FRAC;
    strength = (float)in->player_strength + (float)in->player_marines +
               (float)in->escort_strength * NOV_BOARD_ESCORT_FRAC;

    pct = (strength / (target_strength * NOV_BOARD_CREW_FACTOR)) * 100.0f;
    /* The flat bonus goes on crew, not strength. */
    if (crew > (float)target_crew * 5.0f) {
        pct += 10.0f;
    }
    /* Negative ModType 25: a flat addition after the division. */
    pct += (float)in->player_marines_flat;
    /* PE jitter: +5 − random(11). */
    st = in->roll * 40503u + 13u;
    pct += 5.0f - (float)rnd_below(&st, 11);

    if (pct < 1.0f) {
        pct = 1.0f;
    }
    if (pct > (float)NOV_BOARD_CAPTURE_MAX) {
        pct = (float)NOV_BOARD_CAPTURE_MAX;
    }
    return (int)pct;
}

/*
 * What this victim turned out to be carrying, from its hull and its dëde
 * Booty flags.
 *
 * PE: FUN_00484230 [BoardScan] — subset, the përs-specific booty and the
 * plunderable-outfit test FUN_00469230 are not ported, so the outfit
 * slot is always empty.
 */
void nov_board_roll(const nov_board_in *in, nov_board_loot *out)
{
    unsigned st;

    if (out == NULL) {
        return;
    }
    memset(out, 0, sizeof(*out));
    out->credits = -1;
    out->cargo_type = -1;
    out->outfit_id = -1;
    if (in == NULL || in->target == NULL) {
        return;
    }
    st = in->roll * 22695477u + 3u;

    /*
     * Money. A ship that carries its own figure — a përs — hands that
     * over instead of the hull-derived one, and it is not floored: the
     * designer said how much this person is worth.
     */
    if (in->carried_credits > 0) {
        out->credits = in->carried_credits;
    } else if ((in->booty & NOV_DUDE_BOOTY_MONEY) != 0u) {
        /* ~2.5 % of hull cost, randomised, floor 1000 (PE min). */
        double base = (double)(in->target->cost / 1000) *
                      (double)NOV_BOARD_MONEY_FRAC;
        double amount;
        if (base > 2.0) {
            amount = ((double)rnd_below(&st, (int)base) + base) * 1000.0;
        } else {
            amount = base * 1000.0;
        }
        out->credits = (int)amount;
        if (out->credits < NOV_BOARD_MONEY_MIN) {
            out->credits = NOV_BOARD_MONEY_MIN;
        }
    }

    /* Cargo: a random flagged commodity, 50–100 % of the victim's hold. */
    if ((in->booty & 0x3fu) != 0u) {
        int tries;
        int type = -1;
        for (tries = 0; tries < 64; tries++) {
            int t = rnd_below(&st, 7);
            if (t < 6 && (in->booty & (nov_u16)(1u << t)) != 0u) {
                type = t;
                break;
            }
        }
        if (type >= 0) {
            int hold = (int)in->target->cargo;
            if (hold < 0) {
                hold = -hold;
            }
            if (hold > 0) {
                /*
                 * FLOOR. 00484230's `(n + 1 - (n < 0x80000000)) >> 1` is
                 * the signed halve, and for a positive hold the carry
                 * cancels — a hold of 7 yields 3 to 5 tons there and
                 * yielded 4 to 7 here.
                 */
                int half = hold / 2;
                out->cargo_type = type;
                out->cargo_qty = rnd_below(&st, half) + half;
            }
        }
    }

    /* Fuel: a random multiple of 10 up to the hull's capacity. */
    if (in->target->fuel > 0) {
        out->fuel = rnd_below(&st, (int)in->target->fuel / 10) * 10;
    }

    out->capture_pct = nov_board_capture_pct(in);
    out->danger = nov_board_start_danger(in->roll);
}

/*
 * A përs's own boarding grant (Bible GrantClass/GrantProb/GrantCount):
 * with GrantProb percent chance it hands over an outfit of the named
 * ItemClass — one chosen uniformly among those that share it — in a
 * quantity between GrantCount/2 and GrantCount. Deterministic in `roll`.
 * `*out_id` is -1 and `*out_count` 0 when nothing is granted.
 *
 * PE: FUN_00484230 [BoardScan] — subset, its përs-grant arm.
 */
void nov_board_grant(const struct nov_store *store,
                     int grant_class,
                     int grant_prob,
                     int grant_count,
                     unsigned roll,
                     nov_i16 *out_id,
                     int *out_count)
{
    unsigned st = roll * 1103515245u + 12345u;
    nov_type t;
    nov_i16 candidates[64];
    int n = 0;
    size_t i;

    if (out_id != NULL) {
        *out_id = -1;
    }
    if (out_count != NULL) {
        *out_count = 0;
    }
    if (store == NULL || grant_class < 0 || grant_prob <= 0) {
        return;
    }
    /* The percent gate first — most boardings grant nothing. */
    if (rnd_below(&st, 100) + 1 > grant_prob) {
        return;
    }
    if (nov_type_parse("outf", &t) != NOV_OK) {
        return;
    }
    for (i = 0; i < store->ref_count && n < 64; i++) {
        const nov_res_ref *ref = &store->refs[i];
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf o;

        if (memcmp(ref->type.bytes, t.bytes, 4) != 0) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&o, ref->id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (o.item_class == (nov_i16)grant_class) {
            candidates[n++] = ref->id;
        }
    }
    if (n <= 0) {
        return;
    }
    if (out_id != NULL) {
        *out_id = candidates[rnd_below(&st, n)];
    }
    if (out_count != NULL) {
        int half = grant_count / 2;
        int span = grant_count - half;

        *out_count = half + (span > 0 ? rnd_below(&st, span + 1) : 0);
        if (*out_count < 1) {
            *out_count = 1;
        }
    }
}
