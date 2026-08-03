#include "nov_jam.h"

#include "nov_outf.h"
#include "nov_store.h"

#include <string.h>

/*
 * A ship's jamming strengths: gövt InhJam, plus the hull class's default
 * ModType 33-36 outfits, halved for gövt Flags 0x0080, clamped 0..100.
 *
 * The halving has no AiType condition — the Bible describes the flag as
 * a freighter discount, but FUN_00464810 keeps it in the plain non-player
 * arm and halves warships of a 0x0080 government just the same.
 *
 * PE: FUN_00464810 — match, less its per-ship cache; the disabled-ship
 * zero lives with the caller.
 */
void nov_jam_strength(const nov_govt *g,
                      const nov_ship_class *cls,
                      const struct nov_store *store,
                      int *out)
{
    int i;

    if (out == NULL) {
        return;
    }
    for (i = 0; i < NOV_JAM_TYPES; i++) {
        out[i] = 0;
    }
    if (g != NULL) {
        for (i = 0; i < NOV_JAM_TYPES; i++) {
            out[i] = (int)g->inh_jam[i];
        }
    }
    if (cls != NULL && store != NULL) {
        int slot;

        for (slot = 0; slot < 8; slot++) {
            nov_type t;
            const nov_res_ref *ref;
            const nov_u8 *blob;
            nov_u32 len = 0;
            nov_outf o;
            int k;

            if (cls->default_outf_count[slot] <= 0 ||
                cls->default_outf_id[slot] < 128) {
                continue;
            }
            (void)nov_type_parse("outf", &t);
            ref = nov_store_find(store, &t, cls->default_outf_id[slot]);
            if (ref == NULL) {
                continue;
            }
            blob = nov_store_data(store, ref, &len);
            if (blob == NULL ||
                nov_outf_parse(&o, cls->default_outf_id[slot], ref->name,
                               blob, (size_t)len) != NOV_OK) {
                continue;
            }
            /* Each matching slot adds once, whatever the count. */
            for (i = 0; i < NOV_JAM_TYPES; i++) {
                if (o.mod_type == NOV_MOD_JAM1 + i) {
                    out[i] += (int)o.mod_val;
                }
                for (k = 0; k < 3; k++) {
                    if (o.mod_type2[k] == NOV_MOD_JAM1 + i) {
                        out[i] += (int)o.mod_val2[k];
                    }
                }
            }
        }
    }
    for (i = 0; i < NOV_JAM_TYPES; i++) {
        if (g != NULL && (g->flags & NOV_GOVT_FREIGHTER_JAM) != 0u) {
            out[i] /= 2;
        }
        if (out[i] < 0) {
            out[i] = 0;
        }
        if (out[i] > 100) {
            out[i] = 100;
        }
    }
}

/*
 * PE: FUN_00431530 — match: `0 < draw && 100 - draw < strength`.
 */
int nov_jam_hit(int draw, int strength)
{
    return draw > 0 && 100 - draw < strength;
}

/*
 * PE: FUN_00431530 — match, its jam loop: the first type whose draw
 * loses decides, and the outcome is the Seeker 0x0010 pairing alone.
 */
nov_jam_result nov_jam_check(const int *draws,
                             nov_u16 seeker,
                             const int *jam)
{
    int i;

    if (draws == NULL || jam == NULL) {
        return NOV_JAM_NONE;
    }
    for (i = 0; i < NOV_JAM_TYPES; i++) {
        if (!nov_jam_hit(draws[i], jam[i])) {
            continue;
        }
        if ((seeker & NOV_SEEK_TURN_AWAY_JAM) != 0u) {
            return NOV_JAM_TURN_AWAY;
        }
        return NOV_JAM_LOSE_LOCK;
    }
    return NOV_JAM_NONE;
}
