#include "nov_jam.h"

#include <string.h>

void nov_jam_from_govt(const nov_govt *g, int ai_type, int *out)
{
    int i;
    int halve;

    if (out == NULL) {
        return;
    }
    for (i = 0; i < NOV_JAM_TYPES; i++) {
        out[i] = 0;
    }
    if (g == NULL) {
        return;
    }
    /* Bible: AiTypes 1 and 2 are the freighters. */
    halve = (g->flags & NOV_GOVT_FREIGHTER_JAM) != 0u &&
            (ai_type == 1 || ai_type == 2);
    for (i = 0; i < NOV_JAM_TYPES; i++) {
        int v = (int)g->inh_jam[i];

        if (halve) {
            v /= 2;
        }
        out[i] = v;
    }
}

int nov_jam_chance(const nov_weap *w, const int *jam, int type)
{
    int vuln;
    int strength;

    if (w == NULL || jam == NULL || type < 0 || type >= NOV_JAM_TYPES) {
        return 0;
    }
    if (!nov_weap_is_guided(w)) {
        return 0; /* Bible: JamVuln is ignored for unguided weapons */
    }
    vuln = (int)w->jam_vuln[type];
    strength = jam[type];
    if (vuln < 0) {
        vuln = 0;
    }
    if (strength < 0) {
        strength = 0;
    }
    /*
     * A weapon immune to a jamming type cannot be stopped by it however
     * strong, and jamming a type at 0% stops nothing however vulnerable
     * the weapon — so the effective chance is the lesser of the two.
     */
    return vuln < strength ? vuln : strength;
}

nov_jam_result nov_jam_check(const nov_weap *w,
                             const int *jam,
                             int (*roll100)(void))
{
    int i;

    if (w == NULL || jam == NULL || !nov_weap_is_guided(w)) {
        return NOV_JAM_NONE;
    }
    for (i = 0; i < NOV_JAM_TYPES; i++) {
        int chance = nov_jam_chance(w, jam, i);

        if (chance <= 0) {
            continue;
        }
        if (roll100 != NULL && roll100() >= chance) {
            continue;
        }
        if (roll100 == NULL && chance < 100) {
            continue;
        }
        /* Jammed. What happens next is the weapon's own Seeker flags. */
        if ((w->flags & NOV_SEEK_ATTACK_PARENT) != 0u) {
            return NOV_JAM_ATTACK_PARENT;
        }
        if ((w->flags & NOV_SEEK_TURN_AWAY_JAM) != 0u) {
            return NOV_JAM_TURN_AWAY;
        }
        return NOV_JAM_LOSE_LOCK;
    }
    return NOV_JAM_NONE;
}
