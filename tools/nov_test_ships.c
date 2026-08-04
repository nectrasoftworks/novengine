/*
 * Shipyard Availability gate via shipped nov_port_build_ships + nov_ship_parse.
 * CE Fed Destroyer 141 Availability "b78 & P30" (PLAY-GAPS R21).
 */
#include "nov_bits.h"
#include "nov_port.h"
#include "nov_shan.h"
#include "nov_rules.h"
#include "nov_mapinfo.h"
#include "nov_galaxy.h"
#include "nov_trade.h"
#include "nov_syst.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_store.h"

#include <stdio.h>
#include <string.h>

static int fails;

static void expect(const char *name, int cond)
{
    if (!cond) {
        fprintf(stderr, "FAIL %s\n", name);
        fails++;
    } else {
        printf("ok: %s\n", name);
    }
}

static int list_has(const nov_port_ship_list *list, nov_i16 id)
{
    int i;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].id == id) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    nov_store store;
    nov_type t_ship;
    nov_type t_spob;
    const nov_res_ref *sref;
    const nov_res_ref *pref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_ship_class cls;
    nov_spob spob;
    nov_port_ship_list list;
    nov_bits bits;
    int rc;

    fails = 0;
    nov_store_init(&store);
    if (nov_store_load_game_dir(&store, "EV Nova") != NOV_OK) {
        fprintf(stderr, "skip: no EV Nova data\n");
        return 0;
    }
    (void)nov_type_parse("ship", &t_ship);
    sref = nov_store_find(&store, &t_ship, 141);
    expect("CE ship 141 present", sref != NULL);
    if (sref == NULL) {
        nov_store_free(&store);
        return fails ? 1 : 0;
    }
    blob = nov_store_data(&store, sref, &len);
    expect("blob", blob != NULL && len > 108u);
    rc = nov_ship_parse(&cls, 141, sref->name, blob, (size_t)len);
    expect("parse 141", rc == NOV_OK);
    expect("Availability has b78", strstr(cls.availability, "b78") != NULL);
    printf("  availability=[%s]\n", cls.availability);

    /*
     * Eight stock weapon slots, not four. The second half lives at disk
     * +0x6ce/+0x6d6/+0x6de and 52 of the 288 shipped classes use it —
     * every one of them with all four of the first slots already full,
     * so reading four sent them into space part-armed. The Fed
     * Destroyer here carries a fifth type; the Pirate Carrier below
     * carries four more.
     */
    expect("Fed Destroyer's fifth weapon slot is read",
           cls.weapons[4].weap_id == 129 && cls.weapons[4].count == 2);
    expect("and its sixth is empty", cls.weapons[5].weap_id < 0);
    expect("so it counts five armed slots", cls.weapon_count == 5);
    {
        const nov_res_ref *pc = nov_store_find(&store, &t_ship, 285);
        nov_u32 pclen = 0;
        const nov_u8 *pcblob =
            (pc != NULL) ? nov_store_data(&store, pc, &pclen) : NULL;
        static nov_ship_class pcls;

        if (pcblob != NULL &&
            nov_ship_parse(&pcls, 285, pc->name, pcblob, (size_t)pclen) ==
                NOV_OK) {
            expect("the Pirate Carrier's four extra slots all load",
                   pcls.weapons[4].weap_id == 129 &&
                       pcls.weapons[5].weap_id == 135 &&
                       pcls.weapons[6].weap_id == 190 &&
                       pcls.weapons[7].weap_id == 191);
            expect("with their counts", pcls.weapons[4].count == 6 &&
                                            pcls.weapons[5].count == 2);
            expect("and their ammunition",
                   pcls.weapons[5].ammo == 30 && pcls.weapons[6].ammo == 1);
            expect("eight armed slots in total", pcls.weapon_count == 8);
        }
    }

    /*
     * Contribute (disk +0x64/+0x68 → PE +0xa30/+0xa34): the Shuttle
     * contributes bit 0 of half [1] — the universal bit nearly every
     * stock oütf requires — and requires nothing.
     */
    {
        nov_ship_class shuttle;
        const nov_res_ref *shref = nov_store_find(&store, &t_ship, 128);

        expect("CE Shuttle present", shref != NULL);
        if (shref != NULL) {
            const nov_u8 *sb = nov_store_data(&store, shref, &len);

            expect("parse Shuttle",
                   sb != NULL &&
                       nov_ship_parse(&shuttle, 128, shref->name, sb,
                                      (size_t)len) == NOV_OK);
            expect("Shuttle Contribute halves",
                   shuttle.contribute[0] == 0u && shuttle.contribute[1] == 1u);
            expect("Shuttle Require empty",
                   shuttle.require[0] == 0u && shuttle.require[1] == 0u);
            expect("Shuttle hold is expandable",
                   shuttle.cargo == 10 && shuttle.cargo_expandable == 1);
        }
    }
    /* A negative disk Cargo reads back as a fixed hold. */
    {
        nov_u8 fix[0x388];
        nov_ship_class fixed;

        memset(fix, 0, sizeof(fix));
        fix[0] = 0xff;
        fix[1] = 0xf6; /* Cargo -10 */
        expect("fixed-hold fixture parses",
               nov_ship_parse(&fixed, 200, "fixture", fix, sizeof(fix)) ==
                   NOV_OK);
        expect("negative Cargo clears expandable",
               fixed.cargo == -10 && fixed.cargo_expandable == 0);
    }

    /* High-tech spob so tech_level 14 is offered. */
    memset(&spob, 0, sizeof(spob));
    (void)nov_type_parse("spob", &t_spob);
    pref = nov_store_find(&store, &t_spob, 128);
    if (pref != NULL) {
        const nov_u8 *pb;
        nov_u32 plen = 0;
        pb = nov_store_data(&store, pref, &plen);
        if (pb != NULL) {
            (void)nov_spob_parse(&spob, 128, pref->name, pb, (size_t)plen);
        }
    }
    /* Force tech high enough for Fed Destroyer if parse left it low. */
    if (spob.tech_level < cls.tech_level) {
        spob.tech_level = cls.tech_level;
    }
    printf("  spob tech=%d ship tech=%d\n", (int)spob.tech_level,
           (int)cls.tech_level);

    nov_bits_clear_all(&bits);
    rc = nov_port_build_ships(&list, &store, &spob, &bits, 1.0f, NULL, 0);
    expect("build without b78", rc == NOV_OK || rc == NOV_ERR_NOTFOUND);
    expect("141 omitted without bits", !list_has(&list, 141));

    nov_bits_set(&bits, 78);
    /* P30 in Availability is registration (nov_bits_eval default paid=1). */
    rc = nov_port_build_ships(&list, &store, &spob, &bits, 1.0f, NULL, 0);
    expect("build with b78", rc == NOV_OK);
    expect("141 present with b78", list_has(&list, 141));

    /* Shuttle 128 should always appear (blank Availability) at low tech. */
    {
        nov_ship_class sh;
        const nov_res_ref *r128 = nov_store_find(&store, &t_ship, 128);
        if (r128 != NULL) {
            nov_u32 l128 = 0;
            const nov_u8 *b128 = nov_store_data(&store, r128, &l128);
            if (b128 != NULL &&
                nov_ship_parse(&sh, 128, r128->name, b128, (size_t)l128) ==
                    NOV_OK) {
                expect("shuttle blank avail", sh.availability[0] == '\0');
                spob.tech_level = sh.tech_level;
                nov_bits_clear_all(&bits);
                (void)nov_port_build_ships(&list, &store, &spob, &bits, 1.0f, NULL, 0);
                expect("shuttle listed", list_has(&list, 128));
            }
        }
    }

    /* Bible shän Flags semantics (Nova Bible "Flags" table). */
    {
        nov_shan sh;
        memset(&sh, 0, sizeof(sh));
        sh.base_set_count = 3;
        sh.frames_per = 36;
        sh.anim_delay = 15; /* 0.5 s per frame */
        sh.flags = NOV_SHAN_BANKING;
        expect("level flight = set 0", nov_shan_bank_row(&sh, 0.0f) == 0);
        expect("Bible: second set is banking LEFT", nov_shan_bank_row(&sh, -6.0f) == 1);
        expect("Bible: third set is banking RIGHT", nov_shan_bank_row(&sh, 6.0f) == 2);
        expect("half deflection needed to engage bank art", nov_shan_bank_row(&sh, -2.0f) == 0);
        expect("banking art does not sequence-animate", nov_shan_seq_set(&sh, 10.0f) == 0);
        sh.flags = NOV_SHAN_SEQ_ANIM;
        expect("sequence starts at set 0", nov_shan_seq_set(&sh, 0.0f) == 0);
        expect("AnimDelay 15/30ths advances one set per 0.5 s", nov_shan_seq_set(&sh, 0.6f) == 1);
        expect("sequence advances again", nov_shan_seq_set(&sh, 1.1f) == 2);
        expect("sequence wraps by set count", nov_shan_seq_set(&sh, 1.6f) == 0);
        expect("sequence art has no banking sets", nov_shan_bank_row(&sh, 6.0f) == 0);
        sh.flags = NOV_SHAN_BANKING | NOV_SHAN_FOLD_ANIM;
        expect("Bible: 0x0001|0x0002 glows whenever turning", nov_shan_glow_on_turn(&sh) == 1);
        sh.flags = NOV_SHAN_BANKING;
        expect("plain banking does not force the glow", nov_shan_glow_on_turn(&sh) == 0);
    }

        /* Bible BlinkMode table (running lights). */
        {
            nov_shan bl;
            memset(&bl, 0, sizeof(bl));
            bl.blink_mode = 0;
            expect("BlinkMode 0 is ignored (lights steady on)",
                   nov_shan_light_level(&bl, 3.0f, 1) == 1.0f);
            bl.blink_mode = -1;
            expect("BlinkMode -1 is ignored too",
                   nov_shan_light_level(&bl, 3.0f, 1) == 1.0f);
            /* Square: 3 frames on, 3 off, 2 per group, 30 between groups. */
            bl.blink_mode = 1;
            bl.blink_a = 3; bl.blink_b = 3; bl.blink_c = 2; bl.blink_d = 30;
            expect("square wave on at t=0",
                   nov_shan_light_level(&bl, 0.0f, 1) == 1.0f);
            expect("square wave off during the gap",
                   nov_shan_light_level(&bl, 4.0f / 30.0f, 1) == 0.0f);
            expect("square wave on for the second blink",
                   nov_shan_light_level(&bl, 7.0f / 30.0f, 1) == 1.0f);
            expect("square wave dark between groups",
                   nov_shan_light_level(&bl, 20.0f / 30.0f, 1) == 0.0f);
            /* Triangle: min 8, max 32, +100/frame up, -100/frame down. */
            bl.blink_mode = 2;
            bl.blink_a = 8; bl.blink_b = 100; bl.blink_c = 32;
            bl.blink_d = 100;
            expect("triangle starts at the minimum intensity",
                   nov_shan_light_level(&bl, 0.0f, 1) > 0.24f &&
                       nov_shan_light_level(&bl, 0.0f, 1) < 0.26f);
            expect("triangle peaks at the maximum intensity",
                   nov_shan_light_level(&bl, 24.0f / 30.0f, 1) > 0.99f);
            /* Random: bounded by min/max. */
            bl.blink_mode = 3;
            bl.blink_a = 10; bl.blink_b = 20;
            {
                int k;
                int ok = 1;
                for (k = 0; k < 200; k++) {
                    float v = nov_shan_light_level(&bl, (float)k / 30.0f, 7);
                    if (v < 10.0f / 32.0f - 0.001f ||
                        v > 20.0f / 32.0f + 0.001f) {
                        ok = 0;
                    }
                }
                expect("random pulse stays within min..max", ok);
            }
        }

        /* Bible 0x0004 / 0x0080 extra-set selection. */
        {
            nov_shan st;
            memset(&st, 0, sizeof(st));
            st.base_set_count = 2;
            st.flags = NOV_SHAN_CARRY_ALT;
            expect("0x0004: second set when carrying nothing",
                   nov_shan_state_set(&st, 0, 0) == 1);
            expect("0x0004: first set while carrying",
                   nov_shan_state_set(&st, 1, 0) == 0);
            st.flags = NOV_SHAN_FOLD_FIRING;
            expect("0x0080: unfolds while firing",
                   nov_shan_state_set(&st, 0, 1) == 1);
            expect("0x0080: folds when not firing",
                   nov_shan_state_set(&st, 0, 0) == 0);
        }

        /* Bible alt sprites: cycle sets at AnimDelay, −1 when unused. */
        {
            nov_shan al;
            memset(&al, 0, sizeof(al));
            al.anim_delay = 15; /* 0.5 s per set */
            al.alt_image_id = 0;
            expect("no alt image → alt set −1",
                   nov_shan_alt_set(&al, 1.0f) == -1);
            al.alt_image_id = 1000;
            al.alt_set_count = 1;
            expect("single alt set never cycles",
                   nov_shan_alt_set(&al, 5.0f) == 0);
            al.alt_set_count = 4;
            expect("alt set 0 at t=0", nov_shan_alt_set(&al, 0.0f) == 0);
            expect("alt advances one set per AnimDelay",
                   nov_shan_alt_set(&al, 0.6f) == 1);
            expect("alt wraps by AltSetCount",
                   nov_shan_alt_set(&al, 2.1f) == 0);
        }

        /*
         * Bible weapon exit points: a POSITIVE ExitY is forward (the
         * Leviathan's nose cannon is y=70), compression follows the
         * sign of the rotated y, and PosZ subtracts per exit point.
         */
        {
            nov_shan ex;
            float dx = 0.0f, dy = 0.0f;
            memset(&ex, 0, sizeof(ex));
            ex.up_compress_x = 1.0f; ex.up_compress_y = 1.0f;
            ex.dn_compress_x = 1.0f; ex.dn_compress_y = 1.0f;
            ex.exit_x[0][0] = 0;  ex.exit_y[0][0] = 10; /* nose gun */
            ex.exit_x[0][1] = 4;  ex.exit_y[0][1] = 10; /* Gun point 1 */
            ex.exit_x[1][0] = 6;  ex.exit_y[1][0] = 0;  /* Turret */
            nov_shan_gun_world_offset(&ex, 0, 0, 0.0f, &dx, &dy);
            expect("a positive ExitY leaves from the NOSE at heading 0",
                   dx > -0.01f && dx < 0.01f && dy > -10.01f && dy < -9.99f);
            nov_shan_gun_world_offset(&ex, 1, 0, 0.0f, &dx, &dy);
            expect("turret exit uses its own class point",
                   dx > 5.99f && dx < 6.01f);
            nov_shan_gun_world_offset(&ex, 0, 1, 0.0f, &dx, &dy);
            expect("successive shots cycle the class's four points",
                   dx > 3.99f && dx < 4.01f);
            nov_shan_gun_world_offset(&ex, 0, 0, 90.0f, &dx, &dy);
            expect("exit rotates with the hull",
                   dx > 9.99f && dx < 10.01f);
            /* UpCompressY 50 halves the rotated y while it sits above. */
            ex.up_compress_y = 0.5f;
            nov_shan_gun_world_offset(&ex, 0, 0, 0.0f, &dx, &dy);
            expect("UpCompressY 0.5 halves the exit offset",
                   dy > -5.01f && dy < -4.99f);
            ex.up_compress_y = 1.0f;
            nov_shan_gun_world_offset(&ex, 0, 0, 0.0f, &dx, &dy);
            expect("compress 1.0 means no compression",
                   dy > -10.01f && dy < -9.99f);
            /*
             * The choice follows the ROTATED y, not the heading band:
             * at heading 180 the nose exit swings below the centre and
             * DnCompress applies.
             */
            ex.dn_compress_y = 0.5f;
            nov_shan_gun_world_offset(&ex, 0, 0, 180.0f, &dx, &dy);
            expect("DnCompress follows the rotated y below the centre",
                   dy > 4.99f && dy < 5.01f);
            /* PosZ SUBTRACTS unscaled, per exit point. */
            ex.dn_compress_y = 1.0f;
            ex.pos_z[0][0] = 3;
            nov_shan_gun_world_offset(&ex, 0, 0, 0.0f, &dx, &dy);
            expect("PosZ moves the muzzle up the screen, per point",
                   dy > -13.01f && dy < -12.99f);
            ex.pos_z[0][1] = -12;
            nov_shan_gun_world_offset(&ex, 0, 1, 0.0f, &dx, &dy);
            expect("its neighbour keeps its own Z",
                   dy > 1.99f && dy < 2.01f);
            expect("out-of-range exit class is refused",
                   (nov_shan_gun_world_offset(&ex, 4, 0, 0.0f, &dx, &dy),
                    dx == 0.0f && dy == 0.0f));
        }

        /*
         * InherentGovt bands (loader 004c14b9..004c157a, Bible): 128
         * fills both slots, 1128 is ATTRIBUTES-only — the band 192 of
         * the 288 shipped hulls sit in — and 2128 combat-only.
         */
        {
            nov_u8 sb2[0x4a];
            nov_ship_class sc2;

            memset(sb2, 0, sizeof(sb2));
            sb2[0x48] = 0x04; sb2[0x49] = 0xb0; /* 1200: attrs 72 */
            expect("1128-band shïp parses",
                   nov_ship_parse(&sc2, 300, "b", sb2, sizeof(sb2)) ==
                       NOV_OK);
            expect("1128 band is the ATTRIBUTES govt",
                   sc2.inherent_govt == 72 &&
                       sc2.inherent_combat_govt == -1);
            sb2[0x48] = 0x08; sb2[0x49] = 0x98; /* 2200: combat 72 */
            (void)nov_ship_parse(&sc2, 300, "b", sb2, sizeof(sb2));
            expect("2128 band is the COMBAT govt",
                   sc2.inherent_combat_govt == 72 &&
                       sc2.inherent_govt == -1);
            sb2[0x48] = 0x00; sb2[0x49] = 0x86; /* 134: both */
            (void)nov_ship_parse(&sc2, 300, "b", sb2, sizeof(sb2));
            expect("the plain band fills both",
                   sc2.inherent_govt == 6 &&
                       sc2.inherent_combat_govt == 6);
        }

        /*
         * AppearOn (disk +0x16b) gates whether a class exists in the
         * universe, separate from Availability. A blank expression is
         * always true; a set one follows the control bits.
         */
        {
            nov_ship_class ac;
            nov_bits ab;

            memset(&ac, 0, sizeof(ac));
            nov_bits_clear_all(&ab);
            expect("a blank AppearOn always appears",
                   nov_ship_appears(&ac, &ab) == 1);
            snprintf(ac.appear_on, sizeof(ac.appear_on), "!b333");
            expect("AppearOn !b333 appears while b333 is clear",
                   nov_ship_appears(&ac, &ab) == 1);
            nov_bits_set(&ab, 333);
            expect("and vanishes once b333 is set",
                   nov_ship_appears(&ac, &ab) == 0);
        }

        /* Verified CE shän flag usage (scan of every shän resource). */
        {
            static nov_store fs;
            nov_type ft;
            size_t i;
            int shans = 0;
            int banking = 0;
            int skew = 0;
            memset(&fs, 0, sizeof(fs));
            if (nov_store_load_game_dir(&fs, "EV Nova") == NOV_OK) {
                nov_type_parse("shan", &ft);
                for (i = 0; i < fs.ref_count; i++) {
                    const nov_res_ref *r = &fs.refs[i];
                    nov_u32 rlen = 0;
                    const nov_u8 *d;
                    nov_shan sh2;
                    if (memcmp(r->type.bytes, ft.bytes, 4) != 0) {
                        continue;
                    }
                    d = nov_store_data(&fs, r, &rlen);
                    if (d == NULL || nov_shan_parse(&sh2, d, rlen) != NOV_OK) {
                        continue;
                    }
                    shans++;
                    if ((sh2.flags & NOV_SHAN_BANKING) != 0u) {
                        banking++;
                    }
                    if ((sh2.flags & NOV_SHAN_SKEW_FIX) != 0u) {
                        skew++;
                    }
                }
                expect("CE shän resources load", shans > 200);
                expect("banking art is widespread in CE", banking > 100);
                /*
                 * PE only takes the skew path when a threshold table
                 * exists; no CE ship sets the flag, so the plain frame
                 * calculation is 1:1 for all stock data.
                 */
                expect("no CE ship uses skew correction (flag 0x0100)",
                       skew == 0);
                nov_store_free(&fs);
            }
        }

        /* shän 0x0100 skew correction. */
        {
            nov_shan sk;
            memset(&sk, 0, sizeof(sk));
            sk.frames_per = 36;
            sk.up_compress_y = 1.0f;
            sk.dn_compress_y = 1.0f;
            /* Without the flag: PE's plain heading→frame calculation. */
            expect("no skew flag → frame 0 at heading 0",
                   nov_shan_skew_frame(&sk, 0.0f) == 0);
            expect("no skew flag → frame 9 at heading 90",
                   nov_shan_skew_frame(&sk, 90.0f) == 9);
            sk.flags = NOV_SHAN_SKEW_FIX;
            /* compress 1.0 is the identity mapping. */
            expect("skew with compress 1.0 matches the plain mapping",
                   nov_shan_skew_frame(&sk, 90.0f) == 9);
            expect("skew keeps the cardinal headings fixed",
                   nov_shan_skew_frame(&sk, 0.0f) == 0 &&
                       nov_shan_skew_frame(&sk, 180.0f) == 18);
            /* Compressed art: intermediate headings shift toward the
             * poles, cardinals stay put. */
            sk.up_compress_y = 0.5f;
            sk.dn_compress_y = 0.5f;
            expect("skew leaves heading 0 on frame 0",
                   nov_shan_skew_frame(&sk, 0.0f) == 0);
            expect("skew leaves heading 90 on frame 9",
                   nov_shan_skew_frame(&sk, 90.0f) == 9);
            expect("compressed art shifts a 45 degree heading outward",
                   nov_shan_skew_frame(&sk, 45.0f) > 4);
            /* Every heading must land on a real frame. */
            {
                int deg;
                int ok = 1;
                for (deg = 0; deg < 360; deg++) {
                    int f = nov_shan_skew_frame(&sk, (float)deg);
                    if (f < 0 || f >= 36) {
                        ok = 0;
                    }
                }
                expect("skew frames stay inside the sprite range", ok);
            }
        }

    /*
     * Inertialess (PE FUN_0046df70): the hull flag settles it for anyone,
     * and only the player can earn it from an outfit.
     */
    {
        nov_ship_class plain;
        nov_ship_class floaty;

        memset(&plain, 0, sizeof(plain));
        memset(&floaty, 0, sizeof(floaty));
        floaty.flags2 = NOV_SHIP_FLAG2_INERTIALESS;

        expect("inertialess hull, flown by the player",
               nov_ship_inertialess(&floaty, 1, 0) == 1);
        expect("inertialess hull, flown by an NPC",
               nov_ship_inertialess(&floaty, 0, 0) == 1);
        expect("ordinary hull is not inertialess",
               nov_ship_inertialess(&plain, 1, 0) == 0);
        expect("player's dampener makes an ordinary hull inertialess",
               nov_ship_inertialess(&plain, 1, 1) == 1);
        expect("an NPC's dampener does not",
               nov_ship_inertialess(&plain, 0, 1) == 0);
        expect("no class is not inertialess",
               nov_ship_inertialess(NULL, 1, 0) == 0);
    }

    /*
     * InherentAI (Bible @0x42): the AI a hull flies with as your
     * escort, and the pair missions gate on — 1 and 2 carry cargo,
     * 3 and 4 fight (Flags 0x2000 / 0x4000). Every CE hull sets it, so
     * a sweep is the check: a wrong offset would show up as zeroes.
     */
    {
        int id;
        int seen = 0;
        int out_of_band = 0;

        for (id = 128; id < 512; id++) {
            const nov_res_ref *r = nov_store_find(&store, &t_ship, (nov_i16)id);
            const nov_u8 *b;
            nov_u32 bl = 0;
            nov_ship_class c;

            if (r == NULL) {
                continue;
            }
            b = nov_store_data(&store, r, &bl);
            if (b == NULL || nov_ship_parse(&c, (nov_i16)id, r->name, b,
                                            (size_t)bl) != NOV_OK) {
                continue;
            }
            seen++;
            if (c.inherent_ai < 1 || c.inherent_ai > 4) {
                out_of_band++;
            }
        }
        expect("CE hulls swept", seen > 200);
        expect("every CE hull's InherentAI is 1-4", out_of_band == 0);
    }

    /*
     * Eject (PE 004510b9). The hull stays where it was, disabled, with
     * the shields and armour it had left; the player flies off in ship
     * 895, which CE names "Escape Pod".
     */
    {
        nov_pilot ep;
        nov_ship_class ehull;
        static nov_traffic etr;
        nov_i16 pod = 0;
        const nov_res_ref *podref;

        podref = nov_store_find(&store, &t_ship, NOV_SHIP_ESCAPE_POD);
        expect("ship 895 exists", podref != NULL);
        if (podref != NULL) {
            expect("and CE calls it the Escape Pod",
                   strcmp(podref->name, "Escape Pod") == 0);
        }

        memset(&ehull, 0, sizeof(ehull));
        nov_pilot_init(&ep, &ehull, 0);
        memset(&etr, 0, sizeof(etr));
        nov_traffic_init(&etr);

        ep.has_escape_pod = 0;
        expect("no pod, no eject",
               player_eject(&ep, &etr, &store, 10.0f, 20.0f, 1.0f, 2.0f, 90.0f,
                            141, 50.0f, 60.0f, &pod) == 0);
        expect("and no hull comes back", pod == -1);

        ep.has_escape_pod = 1;
        expect("with a pod aboard you eject",
               player_eject(&ep, &etr, &store, 10.0f, 20.0f, 1.0f, 2.0f, 90.0f,
                            141, 50.0f, 60.0f, &pod) == 1);
        expect("into the Escape Pod", pod == NOV_SHIP_ESCAPE_POD);
        {
            int k;
            int found = 0;

            for (k = 0; k < NOV_MAX_NPCS; k++) {
                const nov_npc *n = &etr.npcs[k];

                if (!n->alive || n->ship_id != 141) {
                    continue;
                }
                found = 1;
                expect("the hull is left disabled", n->disabled == 1);
                expect("where it was", n->body.x == 10.0f && n->body.y == 20.0f);
                expect("still moving", n->body.vx == 1.0f && n->body.vy == 2.0f);
                expect("with what it had left",
                       n->shields == 50.0f && n->armor == 60.0f);
                break;
            }
            expect("a derelict is left behind", found == 1);
        }
        nov_traffic_free(&etr);
    }

    /*
     * The map's Goods Traded and Services rows (PE 004a51f0's panel,
     * its FUN_00468210 / FUN_004682d0 filters): the union over every
     * landable stellar in the system.
     */
    {
        nov_galaxy gal;

        nov_galaxy_init(&gal);
        if (nov_galaxy_load(&gal, &store) == NOV_OK) {
            unsigned goods = nov_mapinfo_goods(&store, gal.spob_syst, 130);
            unsigned svc = nov_mapinfo_services(&store, gal.spob_syst, 130);
            int c;
            int n_goods = 0;

            for (c = 0; c < NOV_CARGO_TYPES; c++) {
                if (goods & (1u << c)) {
                    n_goods++;
                }
            }
            /* Sol is the busiest system in the scenario. */
            expect("Sol trades several commodities", n_goods >= 4);
            expect("and offers all three shops",
                   (svc & NOV_MAPINFO_TRADING) != 0 &&
                       (svc & NOV_MAPINFO_OUTFITTING) != 0 &&
                       (svc & NOV_MAPINFO_SHIPYARD) != 0);

            /*
             * The bottom bar's two rows. Sol has ports; an empty id
             * has none and says so.
             */
            {
                char line[512];
                nov_syst sy;

                expect("Sol lists its ports",
                       nov_mapinfo_ports(line, sizeof(line), &store,
                                         gal.spob_syst, 130) >= 3);
                expect("Earth among them", strstr(line, "Earth") != NULL);
                expect("and they are comma-joined",
                       strstr(line, ", ") != NULL);
                expect("an empty system has no ports",
                       nov_mapinfo_ports(line, sizeof(line), &store,
                                         gal.spob_syst, 2000) == 0);
                expect("and says None", strcmp(line, "None") == 0);

                /* The hazard wording, over the PE's own thresholds. */
                memset(&sy, 0, sizeof(sy));
                sy.id = 2000;
                expect("a clear system has no hazards",
                       nov_mapinfo_hazards(line, sizeof(line), NULL, NULL,
                                           &sy) == 0);
                expect("and says None", strcmp(line, "None") == 0);

                sy.asteroids = 3;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("three asteroids is sparse",
                       strcmp(line, "Sparse asteroid field") == 0);
                sy.asteroids = 4;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("four is moderate",
                       strcmp(line, "Moderate asteroid field") == 0);
                sy.asteroids = 7;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("seven is dense",
                       strcmp(line, "Dense asteroid field") == 0);

                sy.asteroids = 0;
                sy.interference = 0x21;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("interference 33 is light",
                       strcmp(line, "Light interference") == 0);
                sy.interference = 0x43;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("67 is heavy",
                       strcmp(line, "Heavy interference") == 0);

                sy.interference = 0;
                sy.murk = 0x3d;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("murk 61 is greatly reduced visibility",
                       strcmp(line, "Greatly reduced visibility") == 0);

                /* Several at once join with ", " and capitalise once. */
                sy.asteroids = 10;
                sy.interference = 0x10;
                (void)nov_mapinfo_hazards(line, sizeof(line), NULL, NULL, &sy);
                expect("they join in the PE's order",
                       strcmp(line, "Dense asteroid field, light "
                                    "interference, greatly reduced "
                                    "visibility") == 0);
            }

            /*
             * The PE's two knowledge tiers (sÿst +0x90): 2 where you
             * have been, 1 one hop out from there, 0 beyond.
             */
            {
                int here = 130; /* Sol */
                int lvl_here;
                int reached = 0;
                int far = 0;
                int k;

                nov_galaxy_visit(&gal, (nov_i16)here);
                lvl_here = nov_galaxy_known_level(&gal, (nov_i16)here);
                expect("where you stand is fully known", lvl_here == 2);

                for (k = 0; k < gal.count; k++) {
                    int lv = nov_galaxy_known_level(&gal, gal.sys[k].id);

                    if (gal.sys[k].id == here) {
                        continue;
                    }
                    if (lv == 1) {
                        reached++;
                    } else if (lv == 0) {
                        far++;
                    }
                }
                expect("its neighbours are heard of", reached >= 1);
                expect("and the rest of the galaxy is not", far > 0);
                expect("an id that is not a system knows nothing",
                       nov_galaxy_known_level(&gal, 9999) == 0);
            }

            /* A system id nothing belongs to answers with nothing. */
            expect("an empty system trades nothing",
                   nov_mapinfo_goods(&store, gal.spob_syst, 2000) == 0);
            expect("and offers nothing",
                   nov_mapinfo_services(&store, gal.spob_syst, 2000) == 0);
            expect("no map, no answer",
                   nov_mapinfo_goods(&store, NULL, 130) == 0);
            nov_galaxy_free(&gal);
        } else {
            printf("skip: galaxy would not load\n");
        }
    }

    nov_store_free(&store);
    if (fails != 0) {
        fprintf(stderr, "nov_test_ships: %d fail(s)\n", fails);
        return 1;
    }
    printf("nov_test_ships: ALL PASS\n");
    return 0;
}
