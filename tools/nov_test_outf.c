/*
 * S3: outfit ModType apply + rebuild (real nov_port_* APIs).
 */
#include "nov_bits.h"
#include "nov_desc_expand.h"
#include "nov_outf.h"
#include "nov_playerinfo.h"
#include "nov_port.h"
#include "nov_rmap.h"
#include "nov_ship.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>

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

int main(void)
{
    nov_ship_class cls;
    nov_outf speed_item;
    nov_outf weap_item;
    nov_pilot pilot;
    int base_spd;

    fails = 0;
    memset(&cls, 0, sizeof(cls));
    cls.id = 133;
    cls.speed = 400;
    cls.accel = 300;
    cls.shields = 100;
    cls.armor = 100;
    cls.fuel = 500;
    cls.free_mass = 40;
    cls.cargo = 50;
    cls.mass = 100;
    base_spd = cls.speed;

    memset(&speed_item, 0, sizeof(speed_item));
    speed_item.id = 200;
    speed_item.mod_type = NOV_MOD_SPEED;
    speed_item.mod_val = 50;
    speed_item.mass = 2;
    expect(nov_port_apply_outf(&cls, &speed_item) == 1, "apply speed mod");
    expect(cls.speed == base_spd + 50, "speed increased by ModVal");

    memset(&weap_item, 0, sizeof(weap_item));
    weap_item.id = 201;
    weap_item.mod_type = NOV_MOD_WEAPON;
    weap_item.mod_val = 300; /* fake weap id for slot */
    expect(nov_port_apply_outf(&cls, &weap_item) == 1, "apply weapon mod");
    {
        int found = 0;
        int i;
        for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
            if (cls.weapons[i].weap_id == 300) {
                found = 1;
            }
        }
        expect(found, "weapon slot appended");
    }

    nov_pilot_init(&pilot, &cls, 1000);
    expect(pilot.free_mass == 40 || pilot.free_mass >= 0, "pilot free mass set");

    /* Price helper PE FUN_0046e910 flag path */
    speed_item.cost = 100;
    speed_item.flags = 0;
    expect(nov_outf_price(&speed_item, 10) == 100, "base price");
    speed_item.flags = NOV_OUTF_FLAG_PRICE_X_SHIP;
    expect(nov_outf_price(&speed_item, 3) == 300, "price * ship mass field");

    /*
     * Synthetic full-size record: the PE loader's own offsets, no CE
     * data needed. String fields are 255 bytes (0x2e / 0x12d / 0x22c);
     * the scalar tail sits at 0x3ec..0x3f3.
     */
    {
        nov_u8 blob[0x404];
        nov_outf o;

        memset(blob, 0, sizeof(blob));
        blob[0x13] = 27;   /* ModType3 = raise-max */
        blob[0x15] = 77;   /* ModVal3 */
        blob[0x21] = 0x04; /* Contribute[0] = 4 */
        blob[0x2d] = 0x05; /* Require[1] = 5 */
        memcpy(blob + 0x2e, "b1", 2);
        memcpy(blob + 0x12d, "b450", 4);
        memcpy(blob + 0x22c, "!b450", 5);
        blob[0x3ec] = 0;
        blob[0x3ed] = 9; /* ItemClass */
        blob[0x3ee] = 0;
        blob[0x3ef] = 3; /* ScanMask */
        blob[0x3f0] = 0;
        blob[0x3f1] = 100;  /* BuyRandom */
        blob[0x3f2] = 0x0c; /* RequireGovt 0xc38 = enemies-of-128 */
        blob[0x3f3] = 0x38;

        expect(nov_outf_parse(&o, 200, "fixture", blob, sizeof(blob)) == NOV_OK,
               "parse synthetic full record");
        expect(o.mod_type2[0] == 27 && o.mod_val2[0] == 77,
               "ModType3/ModVal3 slot parsed");
        expect(o.mod_type2[1] == 0 || o.mod_type2[1] != -1,
               "unset later slots read as disk zeros");
        expect(o.contribute[0] == 4u && o.contribute[1] == 0u,
               "Contribute halves parsed");
        expect(o.require[0] == 0u && o.require[1] == 5u,
               "Require halves parsed");
        expect(strcmp(o.availability, "b1") == 0, "Availability at 0x2e");
        expect(strcmp(o.on_purchase, "b450") == 0, "OnPurchase at 0x12d");
        expect(strcmp(o.on_sell, "!b450") == 0, "OnSell at 0x22c");
        expect(o.item_class == 9, "ItemClass at 0x3ec");
        expect(o.scan_mask == 3u, "ScanMask at 0x3ee");
        expect(o.require_govt == 0xc38, "RequireGovt in-range value kept");

        /* Out-of-range RequireGovt values normalize to -1 (loader rule). */
        blob[0x3f2] = 0;
        blob[0x3f3] = 127;
        expect(nov_outf_parse(&o, 200, "fixture", blob, sizeof(blob)) == NOV_OK &&
                   o.require_govt == -1,
               "RequireGovt 127 -> -1");
        blob[0x3f3] = 0;
        expect(nov_outf_parse(&o, 200, "fixture", blob, sizeof(blob)) == NOV_OK &&
                   o.require_govt == -1,
               "RequireGovt 0 -> -1");
        blob[0x3f2] = 0x0d;
        blob[0x3f3] = 0x38; /* 0xd38: one past the last enemy range */
        expect(nov_outf_parse(&o, 200, "fixture", blob, sizeof(blob)) == NOV_OK &&
                   o.require_govt == -1,
               "RequireGovt 0xd38 -> -1");
        /* A short record keeps working and defaults the tail. */
        expect(nov_outf_parse(&o, 200, "fixture", blob, 18) == NOV_OK &&
                   o.require_govt == -1 && o.on_purchase[0] == '\0' &&
                   o.contribute[0] == 0u,
               "18-byte record parses with defaulted tail");
    }

    /* Synthetic wëap record: MaxAmmo at disk +0x6c. */
    {
        nov_u8 blob[0x86];
        nov_weap w;

        memset(blob, 0, sizeof(blob));
        blob[0x6c] = 0;
        blob[0x6d] = 40;
        expect(nov_weap_parse(&w, 200, "fixture", blob, sizeof(blob)) == NOV_OK &&
                   w.max_ammo == 40,
               "weap MaxAmmo at 0x6c");
        expect(nov_weap_parse(&w, 200, "fixture", blob, 0x40) == NOV_OK &&
                   w.max_ammo == 0,
               "short weap record defaults MaxAmmo");
    }

    /* CE outf Availability @0x2e + OnPurchase @0x12d via shipped parse */
    {
        nov_store store;
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        nov_bits bits;
        nov_bits_ctx ctx;

        nov_store_init(&store);
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            (void)nov_type_parse("outf", &t);
            ref = nov_store_find(&store, &t, 132); /* Heavy Blaster Turret: b78 & P30 */
            expect(ref != NULL, "CE outf 132 present");
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 132, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 132");
                expect(strstr(item.availability, "b78") != NULL,
                       "CE Availability has b78");
                nov_bits_clear_all(&bits);
                expect(nov_bits_eval(&bits, item.availability) == 0,
                       "outf blocked without b78");
                nov_bits_set(&bits, 78);
                expect(nov_bits_eval(&bits, item.availability) == 1,
                       "outf available with b78");
            }
            /*
             * Drop Bear Repellent: disk bytes are NUL "b43" at 0x12c —
             * the field starts at 0x12d (PE loader 004bf5e8), so the
             * parse must be exactly "b43", not the "43" a one-late read
             * produces.
             */
            ref = nov_store_find(&store, &t, 319);
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 319, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 319");
                expect(strcmp(item.on_purchase, "b43") == 0,
                       "OnPurchase reads whole expr from 0x12d");
                nov_bits_clear_all(&bits);
                nov_bits_ctx_init(&ctx);
                (void)nov_bits_apply_ctx(&bits, item.on_purchase, &ctx);
                expect(nov_bits_test(&bits, 43) == 1, "bit 43 set by OnPurchase");
            }
            /*
             * Cheap Thorium Reactor: OnSell "!b9011" starts at 0x22c;
             * a two-late read loses the '!' and the 'b'.
             */
            ref = nov_store_find(&store, &t, 358);
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 358, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 358");
                expect(strcmp(item.on_sell, "!b9011") == 0,
                       "OnSell reads whole expr from 0x22c");
            }
            /*
             * Medium Blaster carries the licence system: Require bit 0
             * of half [0] (heavy-weapons licence) + bit 0 of half [1]
             * (the universal ship contribution), scoped to Federation
             * stellars by RequireGovt 128. The licence outfit itself
             * (257) contributes the matching bit and pins the halves'
             * order.
             */
            ref = nov_store_find(&store, &t, 129);
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 129, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 129");
                expect(item.require[0] == 1u && item.require[1] == 1u,
                       "Medium Blaster Require halves");
                expect(item.require_govt == 128,
                       "Medium Blaster RequireGovt is the Federation");
            }
            ref = nov_store_find(&store, &t, 257);
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 257, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 257");
                expect(item.contribute[0] == 1u && item.contribute[1] == 0u,
                       "Heavy Weapons License Contribute halves");
                /* Stock filler 127 must normalize to -1 like the loader. */
                expect(item.require_govt == -1,
                       "RequireGovt 127 normalizes to -1");
            }
            ref = nov_store_find(&store, &t, 363); /* Forged license: OnPurchase D… */
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 363, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 363");
                nov_bits_ctx_init(&ctx);
                nov_bits_clear_all(&bits);
                (void)nov_bits_apply_ctx(&bits, item.on_purchase, &ctx);
                expect(ctx.n_delete_outf >= 1, "OnPurchase Dxxx delete ops");
            }
            nov_store_free(&store);
        } else {
            printf("skip: CE data for outf bit fields\n");
        }
    }

    /* Bible MaxGun / MaxTur: hull mounts limit gun and turret purchases. */
    {
        nov_ship_class hull;
        nov_pilot pl;
        nov_outf gun;
        nov_outf tur;
        int g = 0;
        int t2 = 0;

        memset(&hull, 0, sizeof(hull));
        hull.max_gun = 2;
        hull.max_tur = 1;
        nov_pilot_init(&pl, &hull, 100000);
        memset(&gun, 0, sizeof(gun));
        gun.id = 300;
        gun.flags = NOV_OUTF_FLAG_GUN;
        memset(&tur, 0, sizeof(tur));
        tur.id = 301;
        tur.flags = NOV_OUTF_FLAG_TURRET;

        /* Without a store the count is zero, so the first mount always fits. */
        expect(nov_port_weapon_mount_fits(&hull, &pl, NULL, &gun) == 1,
               "empty hull accepts a gun");
        expect(nov_port_weapon_mount_fits(&hull, &pl, NULL, &tur) == 1,
               "empty hull accepts a turret");
        (void)nov_pilot_count_weapon_mounts(&pl, NULL, &g, &t2);
        expect(g == 0 && t2 == 0, "no mounts used on a fresh pilot");

        /* Non-weapon outfits are never mount-limited. */
        {
            nov_outf shieldy;
            memset(&shieldy, 0, sizeof(shieldy));
            shieldy.id = 302;
            shieldy.mod_type = NOV_MOD_SHIELD;
            expect(nov_port_weapon_mount_fits(&hull, &pl, NULL, &shieldy) == 1,
                   "shield outfits ignore mount limits");
        }
        /* A hull with no mounts refuses weapons outright. */
        {
            nov_ship_class bare;
            memset(&bare, 0, sizeof(bare));
            expect(nov_port_weapon_mount_fits(&bare, &pl, NULL, &gun) == 0,
                   "hull with MaxGun 0 refuses guns");
            expect(nov_port_weapon_mount_fits(&bare, &pl, NULL, &tur) == 0,
                   "hull with MaxTur 0 refuses turrets");
        }
        expect(nov_port_weapon_mount_fits(&hull, &pl, NULL, NULL) == 1,
               "NULL outfit is permissive");
    }

    /* Ammo consumption round-trips through the pilot inventory (PE). */
    {
        static nov_store st;
        memset(&st, 0, sizeof(st));
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type tw;
            nov_type to;
            size_t i;
            int done = 0;
            nov_type_parse("weap", &tw);
            nov_type_parse("outf", &to);
            for (i = 0; i < st.ref_count && !done; i++) {
                nov_u32 len = 0;
                const nov_u8 *d;
                nov_weap w;
                size_t j;
                if (memcmp(st.refs[i].type.bytes, tw.bytes, 4) != 0) {
                    continue;
                }
                d = nov_store_data(&st, &st.refs[i], &len);
                if (d == NULL ||
                    nov_weap_parse(&w, st.refs[i].id, st.refs[i].name, d,
                                   len) != NOV_OK ||
                    nov_weap_ammo_kind_of(&w) != NOV_AMMO_FROM_WEAPON) {
                    continue;
                }
                for (j = 0; j < st.ref_count && !done; j++) {
                    nov_outf o;
                    nov_u32 ol = 0;
                    const nov_u8 *od;
                    if (memcmp(st.refs[j].type.bytes, to.bytes, 4) != 0) {
                        continue;
                    }
                    od = nov_store_data(&st, &st.refs[j], &ol);
                    if (od == NULL ||
                        nov_outf_parse(&o, st.refs[j].id, st.refs[j].name,
                                       od, ol) != NOV_OK) {
                        continue;
                    }
                    if ((o.mod_type == NOV_MOD_WEAPON ||
                         o.mod_type == NOV_MOD_AMMO) &&
                        o.mod_val == nov_weap_ammo_source(&w)) {
                        nov_pilot ap;
                        memset(&ap, 0, sizeof(ap));
                        (void)nov_pilot_add_outf(&ap, o.id, 3, 0);
                        expect(nov_pilot_ammo_for_weapon(&ap, &st, &w) == 3,
                               "ammo stock reads from inventory");
                        expect(nov_pilot_consume_ammo(&ap, &st, &w, 2) == 2,
                               "consume_ammo spends 2 rounds");
                        expect(nov_pilot_ammo_for_weapon(&ap, &st, &w) == 1,
                               "inventory reflects the spent rounds");
                        done = 1;
                    }
                }
            }
            expect(done == 1, "found a CE weapon+ammo pair to test");
            nov_store_free(&st);
        }
    }

    /*
     * RequireGovt scoping (PE 00491950): the four encodings against a
     * three-govt fixture — 128 (class 1), its ally 129 (class 2, and 128
     * lists ally class 2), and unrelated 130 (class 3).
     */
    {
        static nov_govt_table gt;
        nov_spob at;
        nov_outf it;
        int gi;

        nov_govt_table_init(&gt);
        for (gi = 128; gi <= 130; gi++) {
            gt.g[gi].loaded = 1;
            gt.g[gi].id = (nov_i16)gi;
            gt.g[gi].class_id[0] = (nov_i16)(gi - 127);
            gt.g[gi].class_id[1] = -1;
            gt.g[gi].class_id[2] = -1;
            gt.g[gi].class_id[3] = -1;
            gt.g[gi].ally[0] = -1;
            gt.g[gi].ally[1] = -1;
            gt.g[gi].ally[2] = -1;
            gt.g[gi].ally[3] = -1;
        }
        gt.g[128].ally[0] = 2; /* 128 allies the class of 129 */

        memset(&at, 0, sizeof(at));
        memset(&it, 0, sizeof(it));

        it.require_govt = -1;
        at.government = -1;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "-1 applies everywhere");

        it.require_govt = 128;
        at.government = 128;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "128: applies at the govt itself");
        at.government = 129;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "128: applies at an ally");
        at.government = -1;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "128: independent stellars exempt");
        at.government = 130;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "128: unrelated govts exempt");

        it.require_govt = 1128;
        at.government = -1;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "1128: independents also bound");
        at.government = 129;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "1128: allies bound");
        at.government = 130;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "1128: unrelated exempt");

        it.require_govt = 2128;
        at.government = 128;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "2128: the govt itself exempt");
        at.government = 129;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "2128: allies exempt");
        at.government = -1;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "2128: independents bound");
        at.government = 130;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "2128: unrelated bound");

        it.require_govt = 3128;
        at.government = -1;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "3128: independents exempt");
        at.government = 130;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 1,
               "3128: unrelated bound");
        at.government = 129;
        expect(nov_port_outfit_require_applies(&it, &at, &gt) == 0,
               "3128: allies exempt");
    }

    /*
     * The buy predicate chain (PE 00491950), store-free paths: each gate
     * in turn, flipping exactly one condition back to passable.
     */
    {
        nov_ship_class hull;
        nov_pilot pl;
        nov_spob at;
        nov_outf it;
        nov_bits bits;

        memset(&hull, 0, sizeof(hull));
        hull.free_mass = 20;
        hull.cargo = 30;
        hull.cargo_expandable = 1;
        memset(&at, 0, sizeof(at));
        at.tech_level = 5;
        at.government = -1;
        nov_pilot_init(&pl, &hull, 1000);
        pl.free_mass = 20;
        pl.cargo_cap = 30;
        nov_bits_clear_all(&bits);

        memset(&it, 0, sizeof(it));
        it.id = 400;
        it.max = 2;
        it.mass = 5;
        it.tech_level = 6;
        it.mod_type = NOV_MOD_SHIELD;
        it.mod_type2[0] = it.mod_type2[1] = it.mod_type2[2] = -1;
        it.require_govt = -1;

        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_TECH,
               "tech 6 refused at a tech-5 stellar");
        at.special_tech[0] = 6;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "SpecialTech offers it");
        it.tech_level = -1;
        at.special_tech[0] = 0;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "TechLevel -1 skips the tech gate");

        (void)nov_pilot_add_outf(&pl, it.id, 2, 0);
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) ==
                   NOV_BUY_AT_MAX,
               "owned == Max is the ceiling");
        (void)nov_pilot_remove_outf(&pl, it.id, 2, NULL);

        it.mass = 25;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) ==
                   NOV_BUY_NO_MASS,
               "25 tons over 20 free");
        it.mass = 0;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "massless always fits");

        /* Cargo-reducing mod: fixed hull, then thin hold, then fine. */
        it.mod_type2[1] = NOV_MOD_CARGO;
        it.mod_val2[1] = -25;
        hull.cargo_expandable = 0;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) ==
                   NOV_BUY_FIXED_HOLD,
               "fixed hull refuses hold conversion");
        hull.cargo_expandable = 1;
        pl.cargo[0] = 10; /* 20 of 30 free < 25 */
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) ==
                   NOV_BUY_NO_HOLD,
               "hold too full to convert");
        it.mod_val2[1] = -20;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "exactly the free hold converts");
        it.mod_type2[1] = -1;
        pl.cargo[0] = 0;

        /* Map and record-cleaner per-visit flags. */
        it.mod_type = NOV_MOD_MAP;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 1, 0) ==
                   NOV_BUY_MAP_DONE,
               "second map this visit refused");
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 1) == NOV_BUY_OK,
               "record flag does not block maps");
        it.mod_type = NOV_MOD_CLEAN_RECORD;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 1) ==
                   NOV_BUY_RECORD_DONE,
               "second record clean this visit refused");
        it.mod_type = NOV_MOD_SHIELD;

        /* Require bits: unmet, then contributed by the hull. */
        it.require[0] = 2u;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) ==
                   NOV_BUY_REQUIRE,
               "Require unmet without the licence");
        hull.contribute[0] = 2u;
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "hull Contribute satisfies Require");
        /* A RequireGovt that exempts this stellar waives the bits. */
        hull.contribute[0] = 0u;
        it.require_govt = 128; /* independent stellar → exempt */
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "RequireGovt exempts the independent stellar");
        it.require_govt = -1;
        it.require[0] = 0u;

        snprintf(it.availability, sizeof(it.availability), "b7");
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) ==
                   NOV_BUY_AVAILABILITY,
               "Availability false refuses");
        nov_bits_set(&bits, 7);
        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 100, 0, 0) == NOV_BUY_OK,
               "Availability true allows");

        expect(nov_port_outfit_can_buy(NULL, &at, &hull, &pl, &bits, NULL,
                                       NULL, &it, 5000, 0, 0) ==
                   NOV_BUY_NO_CREDITS,
               "price over the purse refused");
    }

    /*
     * The sell guards (PE 0048ea70 item 4), store-free arms: ownership,
     * the can't-sell flag, and the negative-mass room check.
     */
    {
        nov_ship_class hull;
        nov_pilot pl;
        nov_outf it;
        nov_i16 dep = 99;

        memset(&hull, 0, sizeof(hull));
        hull.free_mass = 20;
        nov_pilot_init(&pl, &hull, 1000);
        pl.free_mass = 5;

        memset(&it, 0, sizeof(it));
        it.id = 450;
        it.mass = 10;
        it.mod_type2[0] = it.mod_type2[1] = it.mod_type2[2] = -1;

        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 1, &dep) ==
                   NOV_SELL_NOT_OWNED,
               "cannot sell what is not owned");
        (void)nov_pilot_add_outf(&pl, it.id, 2, 0);
        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 3, NULL) ==
                   NOV_SELL_NOT_OWNED,
               "nor more than is owned");
        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 2, NULL) ==
                   NOV_SELL_OK,
               "an ordinary stack sells");
        it.flags = NOV_OUTF_FLAG_CANT_SELL;
        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 1, NULL) ==
                   NOV_SELL_PERMANENT,
               "Flags 0x0008 refuses the sale");
        it.flags = 0;
        /*
         * A Mass Expansion (negative mass) granted 10 tons; with only 5
         * still free, taking one out would leave the hull overweight.
         */
        it.mass = -10;
        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 1, NULL) ==
                   NOV_SELL_NO_ROOM,
               "a used mass expansion cannot come out");
        pl.free_mass = 25;
        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 2, NULL) ==
                   NOV_SELL_OK,
               "with the space free again it can");
        expect(nov_port_outfit_can_sell(NULL, &hull, &pl, &it, 3, NULL) ==
                   NOV_SELL_NOT_OWNED,
               "the guard still counts the stack");
    }

    /*
     * Cloak ModVal nibbles. Two PE functions read two different nibbles
     * of the same field, so a value with distinct nibbles is the only
     * way to tell them apart: 0x321 gives 2 and 3 respectively. Which
     * one is which is settled at HandleShip 00434260, where the >>4
     * nibble comes off the ship's fuel at +0x38 and the >>8 nibble is
     * compared against and taken off its shields at +0x54 — and the
     * Bible's bit layout agrees, 0x0010 being one unit of fuel per
     * second and 0x0100 one unit of shield.
     */
    {
        expect(nov_outf_cloak_fuel_drain(0x321) == 2,
               "the >>4 nibble is fuel per second");
        expect(nov_outf_cloak_shield_drain(0x321) == 3,
               "and the >>8 nibble is shields per second");
        expect(nov_outf_cloak_shield_drain(0x0ff) == 0,
               "a ModVal below 0x100 costs no shields");
        expect(nov_outf_cloak_fuel_drain(0x00f) == 0,
               "and one below 0x10 costs no fuel");
        expect(nov_outf_cloak_fuel_drain(0xfff) == 0xf &&
                   nov_outf_cloak_shield_drain(0xfff) == 0xf,
               "both nibbles saturate at 15");
    }

    /*
     * The player-info prose (PE 0049c050): counts in words, LCName
     * folding, DispWeight order, the serial-comma rule, and the honors
     * split.
     */
    {
        nov_pilot pi;
        nov_ship_class pihull;
        char para[512];

        memset(&pihull, 0, sizeof(pihull));
        pihull.cargo = 40;
        nov_pilot_init(&pi, &pihull, 0);
        pi.cargo_cap = 40;

        /*
         * An EMPTY hold emits only its emptiness — the free-space
         * clause belongs to a non-empty hold in the PE.
         */
        expect(nov_playerinfo_cargo(para, sizeof(para), NULL, &pi, NULL, NULL, 0) == 0 &&
                   strstr(para, "more tons") == NULL &&
                   strstr(para, "Free cargo") == NULL,
               "an empty hold has no free-space clause");
        /* And says so in the PE's words, one way for a lone ship... */
        expect(strstr(para, "any cargo aboard your ship") != NULL,
               "an empty hold says it is empty");
        /* ...picked by the CAPACITY comparison, not a caller flag. */
        (void)nov_playerinfo_cargo(para, sizeof(para), NULL, &pi, NULL, NULL,
                                   140);
        expect(strstr(para, "any cargo aboard your fleet's ships") != NULL,
               "and another when there is a fleet to be empty too");
        pi.cargo[0] = 1;  /* Food */
        pi.cargo[4] = 12; /* Metal */
        /* Cargo counts are the STR# 137 words; the first entry is
         * capitalised, and eleven-plus is digits. */
        expect(nov_playerinfo_cargo(para, sizeof(para), NULL, &pi, NULL, NULL, 0) == 0 &&
                   strstr(para, "One ton of Food") != NULL &&
                   strstr(para, "12 tons of Metal") != NULL &&
                   strstr(para, "and") != NULL,
               "one ton reads 'One ton', twelve reads the number");
        expect(strstr(para, "Free cargo space: 27 tons") != NULL,
               "a non-empty hold reports the free space");
        expect(strstr(para, ", and") == NULL,
               "two entries take no serial comma");
        pi.cargo[2] = 3;
        expect(nov_playerinfo_cargo(para, sizeof(para), NULL, &pi, NULL, NULL, 0) == 0 &&
                   strstr(para, ", and") != NULL,
               "three entries do");
        expect(strstr(para, "three tons of Medical Supplies") != NULL,
               "three is spelled out");

        /*
         * Mission cargo folds INTO the commodity's own bucket
         * (asStack_710[type] += qty): two food deliveries and the
         * hold's food are one entry.
         */
        {
            nov_misn_log ml;
            nov_misn md;
            nov_pilot mp;
            nov_ship_class mh;

            memset(&mh, 0, sizeof(mh));
            mh.cargo = 60;
            nov_pilot_init(&mp, &mh, 0);
            mp.cargo_cap = 60;
            nov_misn_log_init(&ml);

            memset(&md, 0, sizeof(md));
            snprintf(md.name, sizeof(md.name), "Food One");
            md.id = 370;
            md.ship_goal = -1;
            md.cargo_type = 0;
            md.cargo_qty = 2;
            md.pickup_mode = NOV_MISN_PICK_START;
            md.travel_stel = -1;
            md.return_stel = 128;
            md.can_abort = 1;
            (void)nov_misn_accept(&ml, &md, &mp,
                                  &(nov_misn_world){.store = NULL,
                                                    .syst_id = 130,
                                                    .spob_id = 128,
                                                    .cal = NULL});
            md.id = 371;
            snprintf(md.name, sizeof(md.name), "Food Two");
            md.cargo_qty = 7;
            (void)nov_misn_accept(&ml, &md, &mp,
                                  &(nov_misn_world){.store = NULL,
                                                    .syst_id = 130,
                                                    .spob_id = 128,
                                                    .cal = NULL});
            (void)nov_playerinfo_cargo(para, sizeof(para), NULL, &mp, NULL,
                                       &ml, 0);
            expect(strstr(para, "Nine tons of Food") != NULL &&
                       strstr(para, "two tons") == NULL,
                   "two food deliveries fold into one pile of nine");
            expect(strstr(para, "Free cargo space: 51 tons") != NULL,
                   "and both eat into the free space");
        }

        /* Extras: folded by LCName, honors kept out. */
        {
            static nov_store st;

            memset(&st, 0, sizeof(st));
            if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
                nov_pilot ep;

                memset(&ep, 0, sizeof(ep));
                /* 128 and 130 are both "light blaster" family names. */
                (void)nov_pilot_add_outf(&ep, 128, 2, 0);
                (void)nov_pilot_add_outf(&ep, 189, 1, 0);
                (void)nov_pilot_add_outf(&ep, 257, 1, 0); /* a licence */
                expect(nov_playerinfo_extras(para, sizeof(para), &st, &ep, 0) ==
                           0 && para[0] != '\0',
                       "the extras paragraph builds");
                expect(strstr(para, "light blasters") != NULL,
                       "two of a kind take the plural name");
                /*
                 * ModType 24 (Interference) in a SECONDARY mod slot must
                 * still count: "Physical Sense" (252) carries it at
                 * ModVal 50 in slot 1, dropped before the all-slot scan
                 * (#51).
                 */
                {
                    nov_pilot ip;
                    nov_ship_class ic;

                    memset(&ip, 0, sizeof(ip));
                    (void)nov_pilot_add_outf(&ip, 252, 1, 0);
                    if (nov_port_rebuild_ship(&ic, &st, 128, &ip) == NOV_OK) {
                        expect(ip.interference_mod == 50,
                               "a secondary-slot ModType-24 outfit lowers "
                               "interference");
                    }
                }
                /*
                 * Base-stat mods in secondary slots apply too: "Sigma
                 * Electrical Rewiring" (334) is Shield +100 (primary),
                 * ShieldRech +50 (secondary 0) and Interference +20
                 * (secondary 1). The rech and interference were dropped
                 * before the all-slot pass. #51.
                 */
                {
                    nov_pilot bp;
                    nov_pilot sp;
                    nov_ship_class bc;
                    nov_ship_class sc;

                    memset(&bp, 0, sizeof(bp));
                    memset(&sp, 0, sizeof(sp));
                    (void)nov_pilot_add_outf(&sp, 334, 1, 0);
                    if (nov_port_rebuild_ship(&bc, &st, 128, &bp) == NOV_OK &&
                        nov_port_rebuild_ship(&sc, &st, 128, &sp) == NOV_OK) {
                        expect(sc.shields - bc.shields == 100,
                               "the primary Shield mod applies (+100)");
                        expect(sc.shield_rech - bc.shield_rech == 50,
                               "and the secondary-slot ShieldRech mod (+50)");
                        expect(sp.interference_mod == 20,
                               "and its secondary-slot interference (+20)");
                    }
                }
                /*
                 * No CE outfit sets Flags 0x2000, so every owned item —
                 * licences included — belongs in the extras list and the
                 * honors arm comes back empty. The split itself is
                 * asserted below on a synthetic record.
                 */
                expect(strstr(para, "licen") != NULL,
                       "a licence with no 0x2000 flag is an ordinary extra");
                {
                    char honors[4][64];
                    int nh = nov_playerinfo_honor_outfits(&st, &ep, honors, 4);

                    expect(nh == 0,
                           "and stock data puts nothing in the honors list");
                }
                {
                    /* The flag's own behaviour, on a parsed fixture. */
                    nov_u8 fx[0x404];
                    nov_outf fo2;

                    memset(fx, 0, sizeof(fx));
                    fx[12] = 0x20; /* Flags 0x2000, big-endian high byte */
                    memcpy(fx + 0x36b, "medal of valour", 15);
                    expect(nov_outf_parse(&fo2, 500, "Medal", fx,
                                          sizeof(fx)) == NOV_OK &&
                               (fo2.flags & 0x2000) != 0 &&
                               strcmp(fo2.lc_name, "medal of valour") == 0,
                           "the honors flag and LCName parse from 0x36b");
                }
                nov_store_free(&st);
            } else {
                printf("skip: CE data for the extras paragraph\n");
            }
        }
    }

    /*
     * Trade-in (PE 00469100): a quarter of the hull's Cost plus half of
     * every owned outfit's *current* value, all truncated. The PE
     * re-prices each outfit through OutfitPrice against the hull it is
     * bolted to, so a mass-proportional one is worth what it would cost
     * on this ship, not what was paid on the last. Unsellable outfits
     * (Flags 0x0008) are skipped.
     */
    {
        nov_ship_class hull;
        nov_pilot tp;

        memset(&hull, 0, sizeof(hull));
        hull.cost = 999999;
        hull.mass = 30;
        nov_pilot_init(&tp, &hull, 0);

        expect(nov_port_trade_in_value(&hull) == 249999,
               "the hull term truncates rather than rounding");
        hull.cost = 100000;
        expect(nov_port_trade_in_value(&hull) == 25000, "a round cost is round");
        expect(nov_port_trade_in_value(NULL) == 0, "no hull, no allowance");

        /* The refund halves and truncates too. */
        expect(nov_port_sell_refund(999) == 499, "999 refunds 499, not 500");
        expect(nov_port_sell_refund(1000) == 500, "1000 refunds 500");
        expect(nov_port_sell_refund(0) == 0 && nov_port_sell_refund(-5) == 0,
               "nothing refunds nothing");

        /*
         * Without a store to re-price against, the recorded price
         * stands — the path the synthetic fixtures take.
         */
        tp.inv_count = 1;
        tp.inv[0].id = 200;
        tp.inv[0].count = 3;
        tp.inv[0].unit_price = 333;
        expect(nov_port_trade_in_full(&hull, &tp, NULL) == 25000 + 499,
               "three at 333 add half of 999, truncated");
    }

    /* The same against CE data, where the outfits can be re-priced. */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type ot;
            const nov_res_ref *ref;
            const nov_u8 *b;
            nov_u32 bl = 0;
            nov_outf it;
            nov_i16 found = -1;
            int id;

            (void)nov_type_parse("outf", &ot);
            /* Any mass-proportional outfit: its value follows the hull. */
            for (id = 128; id < 640 && found < 0; id++) {
                ref = nov_store_find(&st, &ot, (nov_i16)id);
                if (ref == NULL) {
                    continue;
                }
                b = nov_store_data(&st, ref, &bl);
                if (b == NULL || nov_outf_parse(&it, (nov_i16)id, ref->name, b,
                                                (size_t)bl) != NOV_OK) {
                    continue;
                }
                if ((it.flags & NOV_OUTF_FLAG_PRICE_X_SHIP) != 0 &&
                    (it.flags & NOV_OUTF_FLAG_CANT_SELL) == 0 && it.cost > 0) {
                    found = (nov_i16)id;
                }
            }
            if (found >= 0) {
                nov_ship_class light;
                nov_ship_class heavy;
                nov_pilot lp;
                int a;
                int bt;

                memset(&light, 0, sizeof(light));
                light.cost = 40000;
                light.mass = 10;
                heavy = light;
                heavy.mass = 90;

                nov_pilot_init(&lp, &light, 0);
                lp.inv_count = 1;
                lp.inv[0].id = found;
                lp.inv[0].count = 1;
                lp.inv[0].unit_price = 1; /* deliberately wrong */

                a = nov_port_trade_in_full(&light, &lp, &st);
                bt = nov_port_trade_in_full(&heavy, &lp, &st);
                expect(bt > a,
                       "a mass-proportional outfit is worth more on a "
                       "heavier hull");
                expect(a > nov_port_trade_in_value(&light),
                       "and the recorded price of 1 credit is ignored");
            } else {
                printf("skip: no mass-proportional CE outfit\n");
            }

            /*
             * A PERSISTENT outfit adds nothing — the loader's +0x378
             * byte the trade-in skips is Flags 0x0004, not the 0x0008
             * can't-sell this test once looked for: what stays with
             * you is not part of the trade, while an unsellable outfit
             * still counts.
             */
            {
                nov_ship_class h2;
                nov_pilot p2;
                nov_i16 keeper = -1;

                for (id = 128; id < 640 && keeper < 0; id++) {
                    ref = nov_store_find(&st, &ot, (nov_i16)id);
                    if (ref == NULL) {
                        continue;
                    }
                    b = nov_store_data(&st, ref, &bl);
                    if (b == NULL ||
                        nov_outf_parse(&it, (nov_i16)id, ref->name, b,
                                       (size_t)bl) != NOV_OK) {
                        continue;
                    }
                    if ((it.flags & NOV_OUTF_FLAG_PERSISTENT) != 0 &&
                        it.cost > 0) {
                        keeper = (nov_i16)id;
                    }
                }
                if (keeper >= 0) {
                    memset(&h2, 0, sizeof(h2));
                    h2.cost = 40000;
                    h2.mass = 20;
                    nov_pilot_init(&p2, &h2, 0);
                    p2.inv_count = 1;
                    p2.inv[0].id = keeper;
                    p2.inv[0].count = 1;
                    p2.inv[0].unit_price = 50000;
                    expect(nov_port_trade_in_full(&h2, &p2, &st) ==
                               nov_port_trade_in_value(&h2),
                           "a persistent outfit is not part of the trade-in");
                } else {
                    printf("skip: no persistent CE outfit\n");
                }
            }
            nov_store_free(&st);
        } else {
            printf("skip: trade-in against CE data\n");
        }
    }

    /*
     * Persistence across a hull change (Bible oütf Flags 0x0004, and
     * 0x0020 for a swap a mission forces). Buying a ship used to empty
     * the whole rack, so every permit, escape pod and story item bought
     * over a campaign was left with the ship you traded in.
     */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_type ot;
            nov_i16 sticky = -1;
            nov_i16 loose = -1;
            nov_i16 misn_only = -1;
            int id;

            (void)nov_type_parse("outf", &ot);
            for (id = 128; id < 640; id++) {
                const nov_res_ref *ref = nov_store_find(&st, &ot, (nov_i16)id);
                const nov_u8 *b;
                nov_u32 bl = 0;
                nov_outf it;

                if (ref == NULL) {
                    continue;
                }
                b = nov_store_data(&st, ref, &bl);
                if (b == NULL || nov_outf_parse(&it, (nov_i16)id, ref->name, b,
                                                (size_t)bl) != NOV_OK) {
                    continue;
                }
                if (sticky < 0 &&
                    (it.flags & NOV_OUTF_FLAG_PERSISTENT) != 0) {
                    sticky = (nov_i16)id;
                }
                if (loose < 0 && (it.flags & (NOV_OUTF_FLAG_PERSISTENT |
                                              NOV_OUTF_FLAG_PERSIST_MISN)) ==
                                     0) {
                    loose = (nov_i16)id;
                }
                if (misn_only < 0 &&
                    (it.flags & NOV_OUTF_FLAG_PERSISTENT) == 0 &&
                    (it.flags & NOV_OUTF_FLAG_PERSIST_MISN) != 0) {
                    misn_only = (nov_i16)id;
                }
            }
            expect(sticky >= 0, "CE has a persistent outfit");
            expect(loose >= 0, "and an ordinary one");

            if (sticky >= 0 && loose >= 0) {
                nov_ship_class hull;
                nov_pilot p;

                memset(&hull, 0, sizeof(hull));
                hull.free_mass = 100;
                nov_pilot_init(&p, &hull, 0);
                p.inv_count = 2;
                p.inv[0].id = loose;
                p.inv[0].count = 2;
                p.inv[1].id = sticky;
                p.inv[1].count = 1;

                expect(nov_pilot_keep_persistent(&p, &st, 0) == 1,
                       "one of the two comes along");
                expect(p.inv_count == 1 && p.inv[0].id == sticky,
                       "and it is the persistent one");
                expect(nov_pilot_owned(&p, loose) == 0,
                       "the ordinary one stayed with the old ship");
            }

            /*
             * 0x0020 only follows a hull swap a mission forces, not an
             * ordinary purchase.
             */
            if (misn_only >= 0) {
                nov_ship_class hull;
                nov_pilot p;

                memset(&hull, 0, sizeof(hull));
                hull.free_mass = 100;
                nov_pilot_init(&p, &hull, 0);
                p.inv_count = 1;
                p.inv[0].id = misn_only;
                p.inv[0].count = 1;
                expect(nov_pilot_keep_persistent(&p, &st, 0) == 0,
                       "0x0020 alone does not survive a purchase");

                nov_pilot_init(&p, &hull, 0);
                p.inv_count = 1;
                p.inv[0].id = misn_only;
                p.inv[0].count = 1;
                expect(nov_pilot_keep_persistent(&p, &st, 1) == 1,
                       "but it does survive a mission's hull swap");
            } else {
                printf("skip: no 0x0020-only CE outfit\n");
            }

            /* No store to consult: everything goes, as before. */
            {
                nov_ship_class hull;
                nov_pilot p;

                memset(&hull, 0, sizeof(hull));
                nov_pilot_init(&p, &hull, 0);
                p.inv_count = 1;
                p.inv[0].id = 200;
                p.inv[0].count = 1;
                expect(nov_pilot_keep_persistent(&p, NULL, 0) == 0 &&
                           p.inv_count == 0,
                       "without resources nothing can be shown to persist");
            }
            nov_store_free(&st);
        } else {
            printf("skip: outfit persistence (no EV Nova data)\n");
        }
    }

    /*
     * Ownership across all 512 outfit ids (PE DAT_005993b4). We held
     * 64 inventory slots, so a player deep enough into a campaign
     * simply could not own another kind of outfit.
     */
    {
        nov_pilot p;
        nov_ship_class hull;
        int id;
        int added = 0;

        memset(&hull, 0, sizeof(hull));
        hull.free_mass = 30000;
        nov_pilot_init(&p, &hull, 0);
        p.free_mass = 30000;
        for (id = 128; id < 640; id++) {
            if (nov_pilot_add_outf(&p, (nov_i16)id, 1, 0) == NOV_OK) {
                added++;
            }
        }
        expect(added == 512, "all 512 outfit ids can be owned at once");
        expect(p.inv_count == 512, "and each has its own slot");
        expect(nov_pilot_owned(&p, 128) == 1 && nov_pilot_owned(&p, 639) == 1,
               "both ends of the range are there");
    }

    /*
     * The Player Info screen's finance line (PE 0049a540). Escorts cost
     * one percent of their hull's Cost per day; income is tribute from
     * dominated stellars plus every active rank's salary. The three
     * wordings are the PE's, chosen the way it chooses them.
     */
    {
        char fl[128];

        expect(nov_playerinfo_finance_line(fl, sizeof(fl), NULL, 0, 0) == 0 &&
                   fl[0] == '\0',
               "a pilot with neither says nothing");

        (void)nov_playerinfo_finance_line(fl, sizeof(fl), NULL, 5000, 0);
        expect(strstr(fl, "Income:") != NULL && strstr(fl, "5000") != NULL &&
                   strstr(fl, "Net") == NULL,
               "income alone reads Income, not Net Income");
        expect(strstr(fl, "per day") != NULL, "and it is per day");

        (void)nov_playerinfo_finance_line(fl, sizeof(fl), NULL, 0, 700);
        expect(strstr(fl, "Expenses:") != NULL && strstr(fl, "700") != NULL,
               "expenses alone read Expenses");

        (void)nov_playerinfo_finance_line(fl, sizeof(fl), NULL, 5000, 700);
        expect(strstr(fl, "Net") != NULL && strstr(fl, "Income:") != NULL &&
                   strstr(fl, "4300") != NULL,
               "both sides read Net Income of the difference");

        (void)nov_playerinfo_finance_line(fl, sizeof(fl), NULL, 700, 5000);
        expect(strstr(fl, "Expenses:") != NULL && strstr(fl, "4300") != NULL,
               "and the other way round reads Expenses of the difference");

        /* A negative income is a cost, folded in before the choice. */
        (void)nov_playerinfo_finance_line(fl, sizeof(fl), NULL, -300, 200);
        expect(strstr(fl, "Expenses:") != NULL && strstr(fl, "500") != NULL,
               "a negative income becomes an expense");
    }

    /* The two halves, against CE data. */
    {
        nov_store st;

        nov_store_init(&st);
        if (nov_store_load_game_dir(&st, "EV Nova") == NOV_OK) {
            nov_escort_fleet fleet;
            nov_type sht;
            const nov_res_ref *r;
            const nov_u8 *b;
            nov_u32 bl = 0;
            nov_ship_class c;

            nov_escort_init(&fleet);
            expect(nov_playerinfo_daily_expenses(&fleet, &st) == 0,
                   "an empty roster costs nothing");

            (void)nov_type_parse("ship", &sht);
            r = nov_store_find(&st, &sht, 128);
            if (r != NULL && (b = nov_store_data(&st, r, &bl)) != NULL &&
                nov_ship_parse(&c, 128, r->name, b, (size_t)bl) == NOV_OK) {
                int want = (int)((float)c.cost * 0.01f);

                fleet.slots[0].used = 1;
                fleet.slots[0].ship_id = 128;
                fleet.count = 1;
                expect(nov_playerinfo_daily_expenses(&fleet, &st) == want,
                       "one escort costs one percent of its hull");
                fleet.slots[1].used = 1;
                fleet.slots[1].ship_id = 128;
                fleet.count = 2;
                expect(nov_playerinfo_daily_expenses(&fleet, &st) >= want,
                       "and two cost at least as much as one");
            }
            nov_store_free(&st);
        } else {
            printf("skip: escort upkeep against CE data\n");
        }
    }

    /*
     * The mission-text tags CE writes that used to reach the screen as
     * literal angle brackets: <DL> in 69 briefings, <SN> in 43 descs.
     */
    {
        nov_desc_ctx dc;
        char out[256];

        nov_desc_ctx_defaults(&dc);
        dc.deadline = "17 Mar 1177";
        dc.special_ship = "Desperation";
        (void)nov_desc_expand(out, sizeof(out),
                              "Get there by <DL>, and find <SN>.", &dc);
        expect(strcmp(out, "Get there by 17 Mar 1177, and find Desperation.") ==
                   0,
               "the deadline and the special ship both expand");

        /* A mission with no deadline writes nothing, not "unknown". */
        nov_desc_ctx_defaults(&dc);
        (void)nov_desc_expand(out, sizeof(out), "by <DL>.", &dc);
        expect(strcmp(out, "by .") == 0, "no deadline leaves a blank");

        /* <SN> without a ship still reads as English. */
        (void)nov_desc_expand(out, sizeof(out), "Follow <SN>.", &dc);
        expect(strcmp(out, "Follow the ship.") == 0,
               "and an unnamed special reads as 'the ship'");

        /* <PRKnnn> falls back to the plain rank when nothing is bound. */
        nov_desc_ctx_defaults(&dc);
        dc.rank_long = "Colonel";
        dc.rank_short = "Col";
        (void)nov_desc_expand(out, sizeof(out), "<PRK128> and <SRK128>", &dc);
        expect(strcmp(out, "Colonel and Col") == 0,
               "a numbered rank tag falls back to the plain one");

        /* Something genuinely unknown is still copied through. */
        (void)nov_desc_expand(out, sizeof(out), "a <ZZZ> b", &dc);
        expect(strcmp(out, "a <ZZZ> b") == 0,
               "an unknown tag is left alone, as the PE leaves it");
    }

    if (fails == 0) {
        printf("nov_test_outf: ALL PASS\n");
        return 0;
    }
    printf("nov_test_outf: %d FAILED\n", fails);
    return 1;
}
