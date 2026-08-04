#ifndef NOV_ION_H
#define NOV_ION_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Ionization — the charge that ion weapons build up on a ship.
 *
 * Bible, wëap Ionization: "the amount of ionization energy to add to the
 * ship that gets hit by this weapon. When a ship is ionized it becomes
 * nearly immobilized until the ionization charge dissipates."
 *
 * Bible, shïp Deionize: "the rate at which this ship type dissipates
 * ionization charge. A value of 100 equals 1 point of ion energy per
 * 1/30th of a second. Higher values yield faster dissipation."
 *
 * Bible, shïp IonizeMax: "the amount of ion charge at which a ship of
 * this type will be considered fully ionized."
 *
 * oütf ModType 39 adds to Deionize on the same scale; ModType 40 adds to
 * IonizeMax.
 */

/* Bible: "100 equals 1 point of ion energy per 1/30th of a second." */
#define NOV_ION_RATE_UNIT 100.0f
#define NOV_ION_TICK_HZ 30.0f

/*
 * How much charge a hull sheds per second: Deionize / 100 points per
 * 1/30 s, so Deionize * 0.3 per second.
 *
 * PE: Bible shïp Deionize — match.
 */
float nov_ion_decay_rate(int deionize);

/*
 * Add `amount` of charge, then clamp. A hull with IonizeMax of 0 cannot
 * be ionized at all and stays at zero. Charge never exceeds IonizeMax,
 * so a ship recovers in a bounded time no matter how hard it was hit.
 *
 * PE: Bible wëap Ionization / shïp IonizeMax — match.
 */
float nov_ion_add(float charge, int amount, int ionize_max);

/*
 * Shed `dt` seconds of charge, never below zero.
 *
 * PE: Bible shïp Deionize — match.
 */
float nov_ion_decay(float charge, int deionize, float dt);

/*
 * 1 once the charge has reached IonizeMax (Bible: "fully ionized").
 *
 * PE: Bible shïp IonizeMax — match.
 */
int nov_ion_full(float charge, int ionize_max);

/*
 * The movement factor to apply while ionized.
 *
 * The Bible gives no curve, but the binary does, in three places that
 * agree exactly — turn rate (FUN_00463e70), acceleration (GetAccel) and
 * the speed cap (HandleShip):
 *
 *   if (0.2f < charge) { f = min(charge / IonizeMax, 0.7); value *= 1.0 - f; }
 *
 * So the penalty is linear in the charge fraction, does not engage at
 * all below a charge of 0.2, and saturates at seventy per cent — a
 * fully ionized ship keeps 0.3 of its performance, which is the Bible's
 * "nearly immobilized". The 0.05 floor this used to ramp to was six
 * times too harsh, and the old ramp was wrong at every point between.
 *
 * The PE applies the factor separately to acceleration, turn rate and
 * top speed rather than to one aggregate figure.
 *
 * Constants: 0.2 at 0x00575744, 0.7 at 0x00575798, 1.0 at 0x00575778.
 */
#define NOV_ION_ENGAGE 0.0f /* PE engages for any charge > 0 (0x00463fec) */
#define NOV_ION_MAX_PENALTY 0.7f
/* What a fully ionized ship keeps. Kept as a name for the tests. */
#define NOV_ION_MIN_MOBILITY (1.0f - NOV_ION_MAX_PENALTY)

float nov_ion_mobility(float charge, int ionize_max);

#ifdef __cplusplus
}
#endif

#endif /* NOV_ION_H */
