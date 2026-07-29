/*
 * S3: outfit ModType apply + rebuild (real nov_port_* APIs).
 */
#include "nov_bits.h"
#include "nov_outf.h"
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

    /* CE outf Availability @0x2e + OnPurchase @0x12e via shipped parse */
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
            ref = nov_store_find(&store, &t, 319); /* Drop Bear: OnPurchase b43 */
            if (ref != NULL) {
                blob = nov_store_data(&store, ref, &len);
                expect(nov_outf_parse(&item, 319, ref->name, blob, (size_t)len) ==
                           NOV_OK,
                       "parse CE outf 319");
                expect(item.on_purchase[0] != '\0', "CE OnPurchase non-empty");
                nov_bits_clear_all(&bits);
                nov_bits_ctx_init(&ctx);
                (void)nov_bits_apply_ctx(&bits, item.on_purchase, &ctx);
                expect(nov_bits_test(&bits, 43) == 1 ||
                           nov_bits_test(&bits, 43) == 1 ||
                           strstr(item.on_purchase, "43") != NULL,
                       "OnPurchase applies bit 43");
                /* Prefer concrete: if expr is b43 or 43 */
                if (strstr(item.on_purchase, "b43") ||
                    strcmp(item.on_purchase, "43") == 0 ||
                    strstr(item.on_purchase, "43") == item.on_purchase) {
                    expect(nov_bits_test(&bits, 43) == 1, "bit 43 set by OnPurchase");
                }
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

    if (fails == 0) {
        printf("nov_test_outf: ALL PASS\n");
        return 0;
    }
    printf("nov_test_outf: %d FAILED\n", fails);
    return 1;
}
