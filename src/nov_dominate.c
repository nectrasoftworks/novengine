#include "nov_dominate.h"

#include <string.h>

/*
 * PE: FUN_00480030 — subset, the starting fleet count and the Flags2
 * 0x0020 "always dominated" state.
 */
void nov_dom_init(nov_dom_state *st, const nov_spob *sp)
{
    if (st == NULL) {
        return;
    }
    memset(st, 0, sizeof(*st));
    if (sp == NULL) {
        return;
    }
    st->fleet_left = nov_spob_def_fleet(sp);
    /*
     * Bible Flags2 0x0020: "Stellar is always dominated". The PE seeds
     * this at new-pilot time — FUN_004b4690 walks every spöb and writes
     * the dominated byte (+0x46) from this flag.
     *
     * PE: FUN_004b4690 — subset, the ALWAYS_DOM arm.
     */
    if ((sp->flags2 & NOV_SPOB2_ALWAYS_DOM) != 0u) {
        st->dominated = 1;
    }
}

/*
 * PE: FUN_00480030 — close, the demand state machine; the PE drives it
 * from the stellar comm dialog and scrambles the wave itself through
 * FUN_00421fd0.
 */
nov_dom_result nov_dom_demand(nov_dom_state *st,
                              const nov_spob *sp,
                              int combat_rating,
                              int wave_out,
                              int *out_launch)
{
    if (out_launch != NULL) {
        *out_launch = 0;
    }
    if (st == NULL || sp == NULL) {
        return NOV_DOM_NONE;
    }
    /*
     * An always-dominated stellar has no exchange at all — the PE tests
     * the flag before anything else and falls straight through.
     */
    if ((sp->flags2 & NOV_SPOB2_ALWAYS_DOM) != 0u) {
        return NOV_DOM_NONE;
    }

    st->wave_out = wave_out ? 1 : 0;

    /* Demanding again on a stellar you hold hands it back. */
    if (st->dominated) {
        st->dominated = 0;
        st->fleet_left = nov_spob_def_fleet(sp);
        return NOV_DOM_RELEASED;
    }

    if (combat_rating < NOV_DOM_MIN_RATING) {
        return NOV_DOM_TOO_WEAK;
    }

    /* Anything past the rating gate counts as provoking the stellar. */
    st->provoked = 1;

    /* Nothing left to send up and nothing in the air: they give in. */
    if (st->fleet_left < 1 && !st->wave_out) {
        st->dominated = 1;
        return NOV_DOM_SURRENDER;
    }

    /* A wave is already up; the PE refuses without launching more. */
    if (st->wave_out) {
        return NOV_DOM_WAVE_OUT;
    }

    {
        nov_i16 wave = nov_spob_def_wave(sp);

        if (wave > st->fleet_left) {
            wave = st->fleet_left;
        }
        if (wave < 1) {
            /*
             * A fleet with ships left but a zero-sized wave would never
             * drain. The PE reaches this only through malformed data;
             * send what is left rather than looping forever.
             */
            wave = st->fleet_left;
        }
        st->fleet_left = (nov_i16)(st->fleet_left - wave);
        if (st->fleet_left < 0) {
            st->fleet_left = 0;
        }
        if (out_launch != NULL) {
            *out_launch = wave;
        }
        st->wave_out = 1;
    }
    return NOV_DOM_DEFIANT;
}

/*
 * PE: FUN_00423540 — subset, the per-stellar payout the PE's day tick adds
 * to the player's credits.
 */
int nov_dom_tribute(const nov_spob *sp)
{
    if (sp == NULL || sp->tribute < 0) {
        return 0;
    }
    return sp->tribute;
}

/*
 * PE: FUN_00480030 — subset, the MinStatus drop every demand costs.
 */
int nov_dom_status_penalty(const nov_spob *sp, int legal_now, int *out_legal)
{
    int ms;

    if (sp == NULL) {
        return 0;
    }
    ms = sp->min_status;
    if (ms <= -32767 || ms == 32767) {
        return 0; /* "ignored" and "can never land" are both left alone */
    }
    if (ms > legal_now) {
        return 0; /* already below the threshold */
    }
    if (out_legal != NULL) {
        *out_legal = ms - 1;
    }
    return 1;
}
