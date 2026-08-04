/*
 * Commodity price levels and the PE spread multipliers
 * (FUN_00469d30 level bits, FUN_0048c730 preamble). Drives shipped nov_trade.
 */
#include "nov_rules.h"
#include "nov_traffic.h"
#include "nov_trade.h"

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
    nov_spob s;
    fails = 0;

    /* Bible base prices (STR# 4004). */
    expect(nov_trade_base_price(NOV_CARGO_FOOD) == 75, "food base 75");
    expect(nov_trade_base_price(NOV_CARGO_INDUSTRIAL) == 350,
           "industrial base 350");
    expect(nov_trade_base_price(NOV_CARGO_MEDICAL) == 750, "medical base 750");
    expect(nov_trade_base_price(NOV_CARGO_LUXURY) == 900, "luxury base 900");
    expect(nov_trade_base_price(NOV_CARGO_METAL) == 200, "metal base 200");
    expect(nov_trade_base_price(NOV_CARGO_EQUIPMENT) == 550,
           "equipment base 550");

    /* Level bits per commodity (PE FUN_00469d30). */
    memset(&s, 0, sizeof(s));
    expect(nov_trade_level(&s, NOV_CARGO_FOOD) == 0, "no flags → no trade");
    s.flags1 = 0x10000000u; /* food low */
    expect(nov_trade_level(&s, NOV_CARGO_FOOD) == 1, "food low bit");
    s.flags1 = 0x20000000u;
    expect(nov_trade_level(&s, NOV_CARGO_FOOD) == 2, "food medium bit");
    s.flags1 = 0x40000000u;
    expect(nov_trade_level(&s, NOV_CARGO_FOOD) == 4, "food high bit");
    s.flags1 = 0x00001000u;
    expect(nov_trade_level(&s, NOV_CARGO_METAL) == 1, "metal low bit");
    s.flags1 = 0x00000400u;
    expect(nov_trade_level(&s, NOV_CARGO_EQUIPMENT) == 4,
           "equipment high bit");
    s.flags1 = 0x00040000u;
    expect(nov_trade_level(&s, NOV_CARGO_LUXURY) == 4, "luxury high bit");

    /* Spread multipliers (PE FUN_0048c730 preamble doubles). */
    expect(nov_trade_mult(0, 0) == NOV_TRADE_MULT_DEFAULT,
           "clean record trades at 1.25");
    expect(nov_trade_mult(50, 0) == NOV_TRADE_MULT_DEFAULT,
           "good record still 1.25");
    expect(nov_trade_mult(-1, 0) == NOV_TRADE_MULT_CRIMINAL,
           "criminal record narrows to 1.10");
    expect(nov_trade_mult(-500, 0) == NOV_TRADE_MULT_CRIMINAL,
           "deeply criminal still 1.10");
    expect(nov_trade_mult(0, 1) == NOV_TRADE_MULT_WIDE,
           "wide-spread stellar trades at 1.50");
    expect(nov_trade_mult(-500, 1) == NOV_TRADE_MULT_WIDE,
           "wide-spread flag outranks the record");

    /*
     * Prices follow the level and multiplier, and every quotient is
     * TRUNCATED as the PE's float-to-int casts are: 93.75 sells as 93,
     * never 94.
     */
    memset(&s, 0, sizeof(s));
    s.government = 130; /* governed stellar: the record matters here */
    s.flags1 = 0x10000000u; /* food LOW → base / mult */
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, 0, 0) == 60,
           "food low at 1.25 → 60");
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, -5, 0) == 68,
           "criminal buys food low at 68 (worse deal)");
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, 0, 1) == 50,
           "wide spread sells food low at 50 (better deal)");
    s.flags1 = 0x40000000u; /* food HIGH → base * mult */
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, 0, 0) == 93,
           "food high at 1.25 truncates 93.75 to 93");
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, -5, 0) == 82,
           "criminal sells food high at 82 (82.5 truncated)");
    s.flags1 = 0x20000000u; /* MEDIUM → base exactly */
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, 0, 0) == 75,
           "medium level ignores the multiplier");
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_FOOD, -5, 1) == 75,
           "medium level ignores record and flag too");
    s.flags1 = 0x00001000u; /* metal LOW: 200/1.1 = 181.81… */
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_METAL, -5, 0) == 181,
           "criminal metal low truncates to 181");
    /*
     * On an independent stellar (spöb govt −1) the PE never reads the
     * record — the full 1.25 spread stands however criminal you are.
     */
    s.government = -1;
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_METAL, -5, 0) == 160,
           "independent stellar ignores the criminal record");
    expect(nov_trade_unit_price_mult(&s, NOV_CARGO_METAL, -5, 1) == 133,
           "domination still widens it (200/1.5 → 133)");

    /* PE floor of 5 credits. */
    {
        nov_spob cheap;
        memset(&cheap, 0, sizeof(cheap));
        cheap.flags1 = 0x00001000u; /* metal low: 200/1.25 = 160 */
        expect(nov_trade_unit_price_mult(&cheap, NOV_CARGO_METAL, 0, 0) == 160,
               "metal low at 160");
        expect(nov_trade_unit_price(&cheap, NOV_CARGO_FOOD) == 0,
               "unflagged commodity is not traded");
    }

    /* Buy/sell click quantity (PE 10 per click unless the modifier is held). */
    expect(nov_trade_click_qty(100, 100, 0) == 10, "plain click moves ten");
    expect(nov_trade_click_qty(3, 100, 0) == 3, "cash limits the click");
    expect(nov_trade_click_qty(100, 4, 0) == 4, "space limits the click");
    expect(nov_trade_click_qty(100, 100, 1) == 100,
           "modifier click takes everything affordable");
    expect(nov_trade_click_qty(0, 100, 1) == 0, "broke player buys nothing");
    expect(nov_trade_click_qty(-5, 100, 0) == 0, "negative cash is clamped");
    expect(nov_trade_click_qty(99999, 99999, 1) == 32000,
           "PE clamps the amount at 32000");

    /*
     * The amount prompt's accept loop (PE 0049e8e0): refused entries
     * are refilled and asked again, never silently clamped.
     */
    {
        char refill[16];

        expect(nov_trade_prompt_filter("25", 100, refill, sizeof(refill)) ==
                   25,
               "clean entry within the cap accepted");
        expect(nov_trade_prompt_filter("0", 100, refill, sizeof(refill)) == 0,
               "zero is a valid answer");
        expect(nov_trade_prompt_filter("100", 100, refill, sizeof(refill)) ==
                   100,
               "the cap itself accepted");
        expect(nov_trade_prompt_filter("101", 100, refill, sizeof(refill)) ==
                       -1 &&
                   strcmp(refill, "100") == 0,
               "over the cap: refused, refilled with the cap");
        expect(nov_trade_prompt_filter("1a2", 100, refill, sizeof(refill)) ==
                       -1 &&
                   strcmp(refill, "12") == 0,
               "mixed entry: refused, refilled with its digits");
        expect(nov_trade_prompt_filter("abc", 100, refill, sizeof(refill)) ==
                       -1 &&
                   refill[0] == '\0',
               "all-letters entry: refused, field cleared");
        expect(nov_trade_prompt_filter("", 100, refill, sizeof(refill)) ==
                       -1 &&
                   refill[0] == '\0',
               "empty entry: refused, field stays empty");
        expect(nov_trade_prompt_filter(NULL, 100, refill, sizeof(refill)) ==
                   -1,
               "NULL text refused");
        expect(nov_trade_prompt_filter("999999999999", 100, refill,
                                       sizeof(refill)) == -1 &&
                   strcmp(refill, "100") == 0,
               "an absurd number refills with the cap, not garbage");
        expect(nov_trade_prompt_filter("-5", 100, refill, sizeof(refill)) ==
                       -1 &&
                   strcmp(refill, "5") == 0,
               "a minus sign is a non-digit: digits-only refill");
    }

    /*
     * The hold and the purse both bound a click, and a mission's cargo
     * counts against the hold without being sellable.
     */
    {
        nov_pilot tp;
        nov_ship_class th;

        memset(&th, 0, sizeof(th));
        th.cargo = 30;
        nov_pilot_init(&tp, &th, 1000);
        tp.cargo_cap = 30;
        tp.misn_cargo = 28; /* a mission is using most of the hold */

        expect(nov_pilot_cargo_free(&tp) == 2,
               "a mission's cargo leaves two tons free");
        expect(nov_trade_click_qty(1000, nov_pilot_cargo_free(&tp), 0) == 2,
               "so a ten-ton click moves two");
        expect(nov_trade_click_qty(1000, nov_pilot_cargo_free(&tp), 1) == 2,
               "and the modifier cannot make room");

        tp.misn_cargo = 30;
        expect(nov_pilot_cargo_free(&tp) == 0, "a full hold is full");
        expect(nov_trade_click_qty(1000, nov_pilot_cargo_free(&tp), 0) == 0,
               "and buys nothing at all");

        /* Broke, with room to spare. */
        tp.misn_cargo = 0;
        tp.credits = 3;
        expect(nov_trade_click_qty(tp.credits, nov_pilot_cargo_free(&tp), 0) ==
                   3,
               "three credits buy three tons at a credit each");

        /*
         * The fleet's hold counts too (PE FUN_00469760): escorts add
         * their capacity, and the total clamps at 32000.
         */
        expect(nov_pilot_cargo_free_fleet(&tp, 100) == 130,
               "a freighter escort's hold adds to the free figure");
        expect(nov_pilot_cargo_free_fleet(&tp, 40000) == 32000,
               "and the fleet total clamps at 32000");
        tp.misn_cargo = 25;
        expect(nov_pilot_cargo_free_fleet(&tp, 100) == 105,
               "what is aboard comes off the fleet figure");
        tp.misn_cargo = 0;
    }

    /* Names / abbreviations exist for every commodity. */
    {
        int t;
        for (t = 0; t < NOV_CARGO_TYPES; t++) {
            expect(nov_trade_name(t)[0] != '\0' &&
                       nov_trade_name(t)[0] != '?',
                   "commodity has a name");
        }
        expect(nov_trade_name(-1)[0] == '?', "bad index is rejected");
    }

    /*
     * Jettison (PE 0041f330): the hold empties, the tonnage leaves as
     * pods — one per five tons, at least one and never more than twelve
     * — and mission cargo only goes when asked for.
     */
    {
        nov_pilot jp;
        nov_ship_class jhull;
        static nov_traffic tr;
        int tons;
        int lost = 0;
        int pods;
        int i;

        memset(&jhull, 0, sizeof(jhull));
        jhull.cargo = 100;
        nov_pilot_init(&jp, &jhull, 0);
        jp.cargo_cap = 100;
        memset(&tr, 0, sizeof(tr));

        expect(jettison_cargo(&jp, &tr, NULL, NULL, 0.0f, 0.0f, 0.0f, 0.0f,
                              0.0f, 0, &lost) == 0,
               "an empty hold dumps nothing");

        jp.cargo[0] = 7;
        jp.junk[3] = 3;
        tons = jettison_cargo(&jp, &tr, NULL, NULL, 0.0f, 0.0f, 0.0f, 0.0f,
                              0.0f, 0, &lost);
        expect(tons == 10, "commodities and jünk both go overboard");
        expect(jp.cargo[0] == 0 && jp.junk[3] == 0, "and the hold is empty");
        pods = 0;
        for (i = 0; i < NOV_MAX_PICKUPS; i++) {
            if (tr.pickups[i].alive) {
                pods++;
            }
        }
        expect(pods == 2, "ten tons leave as two pods");

        /* floor(tons/5), not a rounded (tons+2)/5: 13 tons is 2 pods. */
        memset(&tr, 0, sizeof(tr));
        jp.cargo[0] = 13;
        (void)jettison_cargo(&jp, &tr, NULL, NULL, 0.0f, 0.0f, 0.0f, 0.0f,
                             0.0f, 0, &lost);
        pods = 0;
        for (i = 0; i < NOV_MAX_PICKUPS; i++) {
            if (tr.pickups[i].alive) {
                pods++;
            }
        }
        expect(pods == 2, "thirteen tons truncate to two pods, not three");

        /* The clamp at both ends. */
        memset(&tr, 0, sizeof(tr));
        jp.cargo[0] = 1;
        expect(jettison_cargo(&jp, &tr, NULL, NULL, 0.0f, 0.0f, 0.0f, 0.0f,
                              0.0f, 0, &lost) == 1,
               "a single ton still dumps");
        pods = 0;
        for (i = 0; i < NOV_MAX_PICKUPS; i++) {
            if (tr.pickups[i].alive) {
                pods++;
            }
        }
        expect(pods == 1, "and makes exactly one pod");

        memset(&tr, 0, sizeof(tr));
        jp.cargo_cap = 500;
        jp.cargo[1] = 400;
        expect(jettison_cargo(&jp, &tr, NULL, NULL, 0.0f, 0.0f, 0.0f, 0.0f,
                              0.0f, 0, &lost) == 400,
               "a big hold dumps all of it");
        pods = 0;
        for (i = 0; i < NOV_MAX_PICKUPS; i++) {
            if (tr.pickups[i].alive) {
                pods++;
            }
        }
        expect(pods == 12, "but never more than twelve pods");
    }

    printf("\nnov_test_trade: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
