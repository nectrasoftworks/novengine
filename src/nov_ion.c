#include "nov_ion.h"

float nov_ion_decay_rate(int deionize)
{
    if (deionize <= 0) {
        return 0.0f;
    }
    return ((float)deionize / NOV_ION_RATE_UNIT) * NOV_ION_TICK_HZ;
}

float nov_ion_add(float charge, int amount, int ionize_max)
{
    if (ionize_max < 1) {
        return 0.0f; /* this hull cannot be ionized */
    }
    if (amount > 0) {
        charge += (float)amount;
    }
    if (charge > (float)ionize_max) {
        charge = (float)ionize_max;
    }
    if (charge < 0.0f) {
        charge = 0.0f;
    }
    return charge;
}

float nov_ion_decay(float charge, int deionize, float dt)
{
    if (dt <= 0.0f) {
        return charge;
    }
    charge -= nov_ion_decay_rate(deionize) * dt;
    return charge < 0.0f ? 0.0f : charge;
}

int nov_ion_full(float charge, int ionize_max)
{
    return ionize_max >= 1 && charge >= (float)ionize_max;
}

float nov_ion_mobility(float charge, int ionize_max)
{
    float frac;

    if (ionize_max < 1 || charge <= 0.0f) {
        return 1.0f;
    }
    frac = charge / (float)ionize_max;
    if (frac >= 1.0f) {
        return NOV_ION_MIN_MOBILITY;
    }
    return 1.0f - frac * (1.0f - NOV_ION_MIN_MOBILITY);
}
