#include "nov_ion.h"

/*
 * Deionize is points per 1/30 s at a scale of 100; this is the same rate
 * in points per second.
 *
 * PE: HandleShip 0x00433050 — match, its per-frame decay of ship +0x5c
 * (settled, #79): Deionize x 0.3/s, the only decay writer of the field.
 */
float nov_ion_decay_rate(int deionize)
{
    /*
     * The loader floors an unset/negative Deionize to 1.0 point per
     * frame (the same as Deionize 100) — so an un-set ship still
     * recovers, at the default rate. Returning 0 left it ionized
     * forever. #51.
     */
    if (deionize <= 0) {
        deionize = 100;
    }
    return ((float)deionize / NOV_ION_RATE_UNIT) * NOV_ION_TICK_HZ;
}

/*
 * PE: FUN_0046f3f0 — match (settled, #79/#90): the bare add to ship
 * +0x5c with no clamp; IonizeMax is read only by the fraction
 * (FUN_0046c160), never at the add or decay.
 */
float nov_ion_add(float charge, int amount, int ionize_max)
{
    /*
     * NO clamp: the only two writers of ship +0x5c are FUN_0046f3f0's
     * bare add and HandleShip's decay, and neither reads IonizeMax —
     * it is read only where the fraction divides by it. Sustained ion
     * fire in the original suppresses a target for as long as it takes
     * to bleed off an arbitrarily large charge; capping at IonizeMax
     * put a ceiling on that recovery time, and zeroing on max < 1
     * wiped charge already present.
     */
    (void)ionize_max;
    if (amount > 0) {
        charge += (float)amount;
    }
    if (charge < 0.0f) {
        charge = 0.0f;
    }
    return charge;
}

/*
 * PE: HandleShip 0x00433050 — match, the decay applied to ship +0x5c.
 */
float nov_ion_decay(float charge, int deionize, float dt)
{
    if (dt <= 0.0f) {
        return charge;
    }
    charge -= nov_ion_decay_rate(deionize) * dt;
    return charge < 0.0f ? 0.0f : charge;
}

/*
 * PE: FUN_0046c160 — match, the IonizeMax comparison the fraction reads
 * (settled, #79): IonizeMax < 1 is "cannot be ionized", not a default.
 */
int nov_ion_full(float charge, int ionize_max)
{
    return ionize_max >= 1 && charge >= (float)ionize_max;
}

/*
 * How much of its performance an ionized ship keeps.
 *
 * The curve is in the binary after all, not ours to invent. Three sites
 * carry it identically — turn rate at FUN_00463e70, acceleration in
 * GetAccel, and the speed cap in HandleShip — and each reads:
 *
 *   if (0.2f < ship[0x5c]) {
 *     f = IonFraction(ship);
 *     if (0.7 < f) { f = 0.7; }
 *     value = (1.0 - f) * value;
 *   }
 *
 * So it is linear in the fraction, engaged only once the charge passes
 * 0.2, and capped at a seventy per cent penalty — a floor of 0.3, not
 * the 0.05 this used to ramp down to. Constants read out of the binary:
 * 0.7 at 0x00575798, 1.0 at 0x00575778, 0.2 at 0x00575744.
 *
 * Worth knowing: the PE applies this factor SEPARATELY to acceleration,
 * turn rate and top speed rather than to one aggregate.
 *
 * PE: FUN_00463e70 — match, its ion arm.
 */
float nov_ion_mobility(float charge, int ionize_max)
{
    float frac;

    /* The PE engages for any charge above 0.0 (the FCOMP operand at
     * 00463fec reads 0.0f, not 0.2 — #51). */
    if (ionize_max < 1 || charge <= NOV_ION_ENGAGE) {
        return 1.0f;
    }
    frac = charge / (float)ionize_max;
    if (frac > NOV_ION_MAX_PENALTY) {
        frac = NOV_ION_MAX_PENALTY;
    }
    return 1.0f - frac;
}
