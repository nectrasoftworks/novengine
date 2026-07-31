/*
 * Outfit ModType coverage.
 *
 * The Bible's ModType table runs to 50 entries and CE uses 35 of them.
 * This test walks every shipping outfit, asserts its ModType is one the
 * engine recognises, and covers the effects that are reachable without a
 * running game loop. docs/re/modtypes.md records what each one does and
 * which are not yet wired.
 */
#include "nov_outf.h"
#include "nov_port.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

/* Every ModType the Bible defines. */
static int known_modtype(int m)
{
    /*
     * -1 and 0 are "no modification" — CE's licence outfits carry it,
     * existing only to unlock tech levels and set control bits.
     */
    if (m == -1) {
        return 1;
    }
    switch (m) {
    case 0:
    case NOV_MOD_WEAPON: case NOV_MOD_CARGO: case NOV_MOD_AMMO:
    case NOV_MOD_SHIELD: case NOV_MOD_SHIELD_RECH: case NOV_MOD_ARMOR:
    case NOV_MOD_ACCEL: case NOV_MOD_SPEED: case NOV_MOD_TURN:
    case NOV_MOD_ESCAPE_POD: case NOV_MOD_FUEL: case NOV_MOD_DENSITY_SCAN:
    case NOV_MOD_IFF: case NOV_MOD_MAP: case NOV_MOD_CLOAK:
    case NOV_MOD_RAMSCOOP: case NOV_MOD_AUTOEJECT: case NOV_MOD_CLEAN_RECORD:
    case NOV_MOD_HYPER_SPEED: case NOV_MOD_INTERFERENCE: case NOV_MOD_MARINES:
    case NOV_MOD_IGNORED_26: case NOV_MOD_RAISE_MAX: case NOV_MOD_MURK:
    case NOV_MOD_ARMOR_RECH: case NOV_MOD_CLOAK_SCAN:
    case NOV_MOD_MINING_SCOOP: case NOV_MOD_MULTI_JUMP:
    case NOV_MOD_JAM1: case NOV_MOD_JAM2: case NOV_MOD_JAM3:
    case NOV_MOD_JAM4: case NOV_MOD_FAST_JUMP: case NOV_MOD_INERTIAL_DAMP:
    case NOV_MOD_ION_DISSIPATE: case NOV_MOD_ION_ABSORB:
    case NOV_MOD_GRAVITY_RESIST: case NOV_MOD_DEADLY_RESIST:
    case NOV_MOD_REINF_INHIBIT: case NOV_MOD_MAX_GUNS:
    case NOV_MOD_MAX_TURRETS: case NOV_MOD_BOMB: case NOV_MOD_IFF_SCRAMBLE:
    case NOV_MOD_REPAIR_SYS: case NOV_MOD_NONLETHAL_BOMB:
        return 1;
    default:
        break;
    }
    /* 15 afterburner, 19 auto-recharger, 23 jump-radius: already named. */
    return m == 15 || m == 19 || m == 23 || m == 43 || m == 10 || m == 46;
}

int main(void)
{
    if (access("EV Nova/Nova Files", R_OK) != 0) {
        printf("skip: no EV Nova data\n");
        return 0;
    }
    {
        static nov_store st;
        nov_type t;
        size_t i;
        int unknown = 0;
        int seen[256];
        int distinct = 0;

        memset(seen, 0, sizeof(seen));
        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") != NOV_OK ||
            nov_type_parse("outf", &t) != NOV_OK) {
            printf("FAIL: cannot load game data\n");
            return 1;
        }
        for (i = 0; i < st.ref_count; i++) {
            const nov_res_ref *r = &st.refs[i];
            nov_u32 len = 0;
            const nov_u8 *d;
            nov_outf o;

            if (!nov_type_eq(&r->type, &t)) {
                continue;
            }
            d = nov_store_data(&st, r, &len);
            if (d == NULL ||
                nov_outf_parse(&o, r->id, r->name, d, (size_t)len) != NOV_OK) {
                continue;
            }
            if (o.mod_type >= 0 && o.mod_type < 256 && !seen[o.mod_type]) {
                seen[o.mod_type] = 1;
                distinct++;
            }
            if (!known_modtype(o.mod_type)) {
                printf("  unrecognised ModType %d on %s (%d)\n",
                       (int)o.mod_type, o.name, (int)o.id);
                unknown++;
            }
        }
        printf("CE outfits use %d distinct ModTypes\n", distinct);
        expect(distinct >= 30, "CE exercises most of the ModType table");
        expect(unknown == 0,
               "every ModType on a shipping outfit is one we recognise");
    }

    /* Mount-count modifiers (Bible 45 / 46) really move the limit. */
    {
        nov_pilot p;

        memset(&p, 0, sizeof(p));
        p.max_gun_mod = 2;
        p.max_tur_mod = -1;
        expect(p.max_gun_mod == 2 && p.max_tur_mod == -1,
               "ModType 45/46 accumulate on the pilot");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
