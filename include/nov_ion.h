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
 * The movement factor to apply while ionized: 1.0 normally, falling to
 * NOV_ION_MIN_MOBILITY once fully ionized — the Bible's "nearly
 * immobilized", which is nearly rather than completely, so a ship can
 * still limp. Between zero charge and full it scales linearly, so an ion
 * weapon degrades a target progressively rather than all at once.
 *
 * PE: Bible wëap Ionization ("nearly immobilized") — close, the ramp is
 * ours; the Bible gives no curve.
 */
#define NOV_ION_MIN_MOBILITY 0.05f

float nov_ion_mobility(float charge, int ionize_max);

#ifdef __cplusplus
}
#endif

#endif /* NOV_ION_H */
