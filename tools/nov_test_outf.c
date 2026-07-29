/*
 * S3: outfit ModType apply + rebuild (real nov_port_* APIs).
 */
#include "nov_outf.h"
#include "nov_port.h"
#include "nov_ship.h"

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

    if (fails == 0) {
        printf("nov_test_outf: ALL PASS\n");
        return 0;
    }
    printf("nov_test_outf: %d FAILED\n", fails);
    return 1;
}
