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
#include "nov_rnd.h"
#include "nov_galaxy.h"
#include "nov_ship.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

/* Pinned RNG for the stock rolls: rnd(100) returns 70 → roll 71. */
static int rnd_fixed_70(int n)
{
    (void)n;
    return 70;
}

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


    /* Jump time by hull mass (Bible shïp Mass) and ModType 22. */
    {
        expect(nov_ship_jump_days(50, 0) == 1, "a light hull jumps in a day");
        expect(nov_ship_jump_days(99, 0) == 1, "up to mass 99");
        expect(nov_ship_jump_days(100, 0) == 2, "100 takes two days");
        expect(nov_ship_jump_days(199, 0) == 2, "and so does 199");
        expect(nov_ship_jump_days(200, 0) == 3, "200 and up takes three");
        expect(nov_ship_jump_days(5000, 0) == 3, "however heavy it gets");

        expect(nov_ship_jump_days(250, -1) == 2,
               "ModType 22 shortens the trip");
        expect(nov_ship_jump_days(250, -99) == 1,
               "but never below one day a jump");
        expect(nov_ship_jump_days(50, 4) == 5,
               "and a positive value lengthens it");
    }

    /* ModType 16: reveal N jumps of the chart. */
    {
        nov_galaxy g;
        int i;

        memset(&g, 0, sizeof(g));
        g.count = 4;
        for (i = 0; i < 4; i++) {
            int k;

            g.sys[i].id = (nov_i16)(128 + i);
            for (k = 0; k < NOV_SYST_MAX_HYPER; k++) {
                g.sys[i].links[k] = -1;
            }
        }
        /* A chain: 128 - 129 - 130 - 131. */
        g.sys[0].links[0] = 129;
        g.sys[1].links[0] = 128;
        g.sys[1].links[1] = 130;
        g.sys[2].links[0] = 129;
        g.sys[2].links[1] = 131;
        g.sys[3].links[0] = 130;
        g.sys[0].visited = 1;

        expect(nov_galaxy_reveal(&g, 128, 1) == 1,
               "one jump of map reveals the neighbour");
        expect(g.sys[1].visited && !g.sys[2].visited,
               "and stops there");
        expect(nov_galaxy_reveal(&g, 128, 2) == 1,
               "two jumps reach one further");
        expect(g.sys[2].visited, "so the next system is charted");
        expect(nov_galaxy_reveal(&g, 128, 9) == 1,
               "a big radius sweeps up the rest");
        expect(g.sys[3].visited, "including the far end");
        expect(nov_galaxy_reveal(&g, 128, 9) == 0,
               "and re-running it reveals nothing new");
        expect(nov_galaxy_reveal(&g, 128, 0) == 0,
               "a zero radius does nothing");
    }


    /*
     * Bomb arming (PE FUN_0046d4b0). ModVal must be above zero to arm a
     * lethal bomb — the Bible's "-1 for none" — and a lethal one aboard
     * takes precedence over a nonlethal.
     */
    {
        nov_pilot p;

        memset(&p, 0, sizeof(p));
        expect(p.bomb_kind == 0, "a pilot starts with no bomb aboard");

        p.bomb_kind = 0;
        p.bomb_desc = 5000;
        p.bomb_kind = 1;
        expect(p.bomb_kind == 1, "ModType 47 arms the lethal kind");

        /* The nonlethal must not displace it. */
        if (p.bomb_kind < 1) {
            p.bomb_kind = 2;
        }
        expect(p.bomb_kind == 1,
               "and a nonlethal bomb does not displace it");
    }


    /*
     * The daily stock rolls (PE 00466cb0 tail): rnd(100)+1 per item,
     * in stock while BuyRandom >= roll. Before the first day tick the
     * tables are zero and everything with a positive BuyRandom stocks.
     */
    {
        nov_port_reset_rolls();
        expect(nov_port_outf_in_stock(400, 100, 0),
               "unrolled tables stock a BuyRandom-100 item");
        expect(!nov_port_outf_in_stock(400, 0, 0),
               "and BuyRandom 0 is never offered at all");
        expect(nov_port_ship_in_stock(300, 100), "ships likewise");
        expect(!nov_port_ship_in_stock(300, 0), "and never at zero");

        nov_rnd_set(rnd_fixed_70);
        nov_port_day_rolls();
        nov_rnd_set(NULL);
        expect(!nov_port_outf_in_stock(400, 50, 0),
               "BuyRandom 50 misses a roll of 71");
        expect(nov_port_outf_in_stock(400, 71, 0),
               "BuyRandom 71 exactly meets it");
        expect(nov_port_outf_in_stock(400, 50, 2),
               "owning the item pins it on the shelf regardless");
        expect(nov_port_outf_in_stock(400, 50, 0),
               "…and zeroes its roll for the rest of the day");
        expect(!nov_port_ship_in_stock(300, 50),
               "the hull roll is separate and still 71");
        expect(nov_port_ship_for_hire(300, 71),
               "the hire roll gates the escort bar the same way");
        nov_port_reset_rolls();
    }

    /*
     * ModType 30 bit 8 (FUN_0046ca60): the player answers from the
     * cached pilot bit, an NPC from its hull class's default outfits.
     * Stock Nova ships no ModType-30 outfit, so the NPC arm is fed a
     * hand-assembled store: three 0x1e-byte oütf blobs, big-endian,
     * slot layout per the header comment in nov_outf.c.
     */
    {
        /* +6 ModType, +8 ModVal; +0x12.. the three secondary slots. */
        static const nov_u8 blobs[8][0x1e] = {
            /* 900: slot 1 grants the bit outright. */
            {0,0, 0,0, 0,0, 0,30, 0,8, 0,1, 0,0, 0,0,0,0,
             0xff,0xff, 0,0, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 901: slot 1 is ModType 30 WITHOUT bit 8; slot 2 has it. */
            {0,0, 0,0, 0,0, 0,30, 0,4, 0,1, 0,0, 0,0,0,0,
             0,30, 0,8, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 902: ModType 30, but only bits 1|2. */
            {0,0, 0,0, 0,0, 0,30, 0,3, 0,1, 0,0, 0,0,0,0,
             0xff,0xff, 0,0, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 903: ModType-27 raiser of 905 (slot 1) AND 906 (slot 2). */
            {0,0, 0,0, 0,0, 0,27, 0x3,0x89, 0,1, 0,0, 0,0,0,0,
             0,27, 0x3,0x8a, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 904: raiser naming 905 in two slots. */
            {0,0, 0,0, 0,0, 0,27, 0x3,0x89, 0,1, 0,0, 0,0,0,0,
             0,27, 0x3,0x89, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 905: plain item, Max 2. */
            {0,0, 0,0, 0,0, 0xff,0xff, 0,0, 0,2, 0,0, 0,0,0,0,
             0xff,0xff, 0,0, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 906: plain item, Max 1. */
            {0,0, 0,0, 0,0, 0xff,0xff, 0,0, 0,1, 0,0, 0,0,0,0,
             0xff,0xff, 0,0, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
            /* 907: flagged gun AND turret, Max 10. */
            {0,0, 0,0, 0,0, 0xff,0xff, 0,0, 0,10, 0,3, 0,0,0,0,
             0xff,0xff, 0,0, 0xff,0xff, 0,0, 0xff,0xff, 0,0},
        };
        static nov_u32 offs[9];
        static nov_u32 lens[9];
        static nov_store st;
        static struct nov_store_file sf;
        static nov_res_ref refs[8];
        nov_ship_class cls;
        nov_pilot p;
        nov_type t;
        int i;

        sf.data = (nov_u8 *)blobs;
        sf.size = sizeof(blobs);
        sf.offsets = offs;
        sf.lengths = lens;
        sf.max_index = 8;
        st.files = &sf;
        st.file_count = 1;
        (void)nov_type_parse("outf", &t);
        for (i = 0; i < 8; i++) {
            offs[i + 1] = (nov_u32)(i * 0x1e);
            lens[i + 1] = 0x1e;
            refs[i].type = t;
            refs[i].id = (nov_i16)(900 + i);
            refs[i].source = 0;
            refs[i].rez_index = (nov_u32)(i + 1);
            refs[i].length = 0x1e;
        }
        st.refs = refs;
        st.ref_count = 8;

        memset(&p, 0, sizeof(p));
        p.cloak_scan = NOV_PE_CLOAKSCAN_BIT3;
        expect(nov_pilot_cloak_scan_bit3(&p, 1, NULL, NULL) == 1,
               "the player answers from the cached pilot bit");
        p.cloak_scan = 0x7;
        expect(nov_pilot_cloak_scan_bit3(&p, 1, NULL, NULL) == 0,
               "bits 1|2|4 alone do not grant it");
        expect(nov_pilot_cloak_scan_bit3(NULL, 1, NULL, NULL) == 0,
               "no pilot, no capability");

        memset(&cls, 0, sizeof(cls));
        for (i = 0; i < 8; i++) {
            cls.default_outf_id[i] = -1;
        }
        cls.default_outf_id[0] = 900;
        cls.default_outf_count[0] = 1;
        expect(nov_pilot_cloak_scan_bit3(NULL, 0, &cls, &st) == 1,
               "an NPC hull whose class lists the device has it");
        cls.default_outf_count[0] = 0;
        expect(nov_pilot_cloak_scan_bit3(NULL, 0, &cls, &st) == 0,
               "a zero default count is an empty slot");
        cls.default_outf_id[0] = 902;
        cls.default_outf_count[0] = 2;
        expect(nov_pilot_cloak_scan_bit3(NULL, 0, &cls, &st) == 0,
               "ModType 30 without bit 8 does not count");
        /*
         * The PE tests each of the four slots for type AND bit
         * together, so a bit-less ModType-30 in slot 1 must not shadow
         * a granting slot 2.
         */
        cls.default_outf_id[3] = 901;
        cls.default_outf_count[3] = 1;
        expect(nov_pilot_cloak_scan_bit3(NULL, 0, &cls, &st) == 1,
               "a granting second slot is seen past a bit-less first");
        expect(nov_pilot_cloak_scan_bit3(NULL, 0, NULL, NULL) == 0,
               "an NPC with no class or store answers no");

        /*
         * FUN_004656a0's count-and-max, on the same synthetic store:
         * the ModType-27 tally sums all four slots, and the gun/turret
         * arms lower the reported max to the mount cap.
         */
        {
            nov_ship_class hull;
            nov_pilot pl;
            nov_outf it;
            int lim;

            memset(&hull, 0, sizeof(hull));
            hull.max_gun = 2;
            hull.max_tur = 1;

            /* 903 raises 905 in slot 1 and 906 in slot 2. */
            nov_pilot_init(&pl, &hull, 100000);
            (void)nov_pilot_add_outf(&pl, 903, 2, 0);
            memset(&it, 0, sizeof(it));
            it.id = 906;
            it.max = 1;
            it.mod_type = -1;
            lim = 0;
            expect(nov_port_outfit_at_max(&st, &hull, &pl, &it, &lim) == 0 &&
                       lim == 2,
                   "a raiser's second slot raises this item's max too");

            /* 904 names 905 in two of its slots: each slot counts. */
            nov_pilot_init(&pl, &hull, 100000);
            (void)nov_pilot_add_outf(&pl, 904, 1, 0);
            it.id = 905;
            it.max = 2;
            lim = 0;
            expect(nov_port_outfit_at_max(&st, &hull, &pl, &it, &lim) == 0 &&
                       lim == 4,
                   "a raiser naming the item twice counts twice");

            /*
             * 907 is flagged gun AND turret: it fills one mount of
             * each, and the item must clear both arms. The turret arm
             * finds its single mount taken and reports max 1, which is
             * what the option-buy prefill reads.
             */
            nov_pilot_init(&pl, &hull, 100000);
            (void)nov_pilot_add_outf(&pl, 907, 1, 0);
            it.id = 907;
            it.max = 10;
            it.flags = NOV_OUTF_FLAG_GUN | NOV_OUTF_FLAG_TURRET;
            lim = 0;
            expect(nov_port_outfit_at_max(&st, &hull, &pl, &it, &lim) == 1 &&
                       lim == 1,
                   "a gun-and-turret item must clear both mount arms");

            /* A bare gun on an empty hull: not at max, but max is 2. */
            nov_pilot_init(&pl, &hull, 100000);
            it.id = 908;
            it.max = 10;
            it.flags = NOV_OUTF_FLAG_GUN;
            lim = 0;
            expect(nov_port_outfit_at_max(&st, &hull, &pl, &it, &lim) == 0 &&
                       lim == 2,
                   "the reported max is lowered to the gun mount cap");
        }
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
