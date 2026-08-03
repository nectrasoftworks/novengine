/*
 * Boarding loot + capture odds + the escalating danger gamble
 * (PE FUN_00484230 / FUN_00482940). Drives shipped nov_board.
 */
#include "nov_board.h"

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

static void freighter(nov_ship_class *c)
{
    memset(c, 0, sizeof(*c));
    c->cost = 2000000; /* 2 M credits */
    c->cargo = 100;
    c->fuel = 400;
    c->crew = 10;
    c->strength = 50;
}

int main(void)
{
    nov_ship_class tgt;
    nov_board_in in;
    nov_board_loot loot;
    fails = 0;

    freighter(&tgt);
    memset(&in, 0, sizeof(in));
    in.target = &tgt;
    in.capturable = 1;
    in.player_crew = 5;
    in.player_strength = 60;
    in.roll = 12345u;

    /* Danger starts in PE's 15..40 band and is deterministic per roll. */
    {
        unsigned r;
        int min_seen = 999;
        int max_seen = -1;
        for (r = 0; r < 500u; r++) {
            float d = nov_board_start_danger(r);
            if ((int)d < min_seen) {
                min_seen = (int)d;
            }
            if ((int)d > max_seen) {
                max_seen = (int)d;
            }
        }
        expect(min_seen >= 15, "danger never starts below 15");
        expect(max_seen <= 40, "danger never starts above 40");
        expect(max_seen > 30, "danger spans its band");
        expect(nov_board_start_danger(7u) == nov_board_start_danger(7u),
               "same roll gives the same danger");
    }

    /* Danger multipliers per PE action. */
    expect(nov_board_danger_mult(NOV_BOARD_TAKE_CARGO) == 2.0f,
           "cargo doubles the danger");
    expect(nov_board_danger_mult(NOV_BOARD_TAKE_OUTFIT) == 2.0f,
           "outfits double the danger");
    expect(nov_board_danger_mult(NOV_BOARD_TAKE_MONEY) == 1.25f,
           "money raises danger 25%");
    expect(nov_board_danger_mult(NOV_BOARD_TAKE_FUEL) == 1.5f,
           "fuel raises danger 50%");
    expect(nov_board_danger_mult(NOV_BOARD_DONE) == 1.0f,
           "leaving does not change danger");

    /* Escalation: two cargo grabs from 20 reach 80 — near-certain doom. */
    {
        float d = 20.0f;
        d *= nov_board_danger_mult(NOV_BOARD_TAKE_CARGO);
        d *= nov_board_danger_mult(NOV_BOARD_TAKE_CARGO);
        expect(d == 80.0f, "greed compounds the danger");
        {
            /* At 80 the risk should fire for most seeds. */
            unsigned r;
            int fired = 0;
            for (r = 0; r < 100u; r++) {
                fired += nov_board_risk_triggers(80.0f, r);
            }
            expect(fired > 60, "high danger usually scuttles the ship");
        }
        {
            unsigned r;
            int fired = 0;
            for (r = 0; r < 100u; r++) {
                fired += nov_board_risk_triggers(15.0f, r);
            }
            expect(fired < 40, "low danger usually survives");
        }
        expect(nov_board_risk_triggers(0.0f, 5u) == 0,
               "zero danger never triggers");
    }

    /* Money: only with the money booty flag, ~2.5 % of hull cost, min 1000. */
    in.booty = 0;
    nov_board_roll(&in, &loot);
    expect(loot.credits == -1, "no money flag → no credits aboard");
    in.booty = NOV_DUDE_BOOTY_MONEY;
    nov_board_roll(&in, &loot);
    expect(loot.credits >= 50000, "2 M hull carries at least 2.5% in cash");
    expect(loot.credits <= 100000, "cash stays within the PE randomisation");
    {
        nov_ship_class cheap;
        nov_board_in ci = in;
        nov_board_loot cl;
        freighter(&cheap);
        cheap.cost = 1000; /* tiny hull */
        ci.target = &cheap;
        nov_board_roll(&ci, &cl);
        expect(cl.credits == NOV_BOARD_MONEY_MIN,
               "cheap hulls still carry the PE minimum");
    }

    /* Cargo: a flagged commodity, 50–100 % of the victim's hold. */
    in.booty = NOV_DUDE_BOOTY_METAL;
    nov_board_roll(&in, &loot);
    expect(loot.cargo_type == 4, "only the flagged commodity is aboard");
    expect(loot.cargo_qty >= 50 && loot.cargo_qty <= 100,
           "cargo is 50-100% of the hold");
    in.booty = 0;
    nov_board_roll(&in, &loot);
    expect(loot.cargo_type == -1, "no cargo flags → no cargo");
    {
        /* An empty hull yields no cargo even when flagged. */
        nov_ship_class empty;
        nov_board_in ei = in;
        nov_board_loot el;
        freighter(&empty);
        empty.cargo = 0;
        ei.target = &empty;
        ei.booty = NOV_DUDE_BOOTY_FOOD;
        nov_board_roll(&ei, &el);
        expect(el.cargo_type == -1, "a hull with no hold carries no cargo");
    }

    /* Fuel: a multiple of 10, never beyond the hull's capacity. */
    in.booty = 0;
    nov_board_roll(&in, &loot);
    expect(loot.fuel % 10 == 0, "fuel comes in units of 10");
    expect(loot.fuel <= 400, "fuel never exceeds the hull's tank");

    /*
     * Capture odds. STRENGTH decides them and CREW decides the flat
     * bonus, which is the opposite way round from how it reads — the
     * PE divides the boarder's total strength by ten times the victim's
     * Strength, and gives +10 to a boarder with more than five times
     * the victim's Crew. Marines are strength, not crew.
     */
    in.roll = 999u;
    in.player_strength = 100000; /* against the target's own Strength */
    expect(nov_board_capture_pct(&in) == NOV_BOARD_CAPTURE_MAX,
           "overwhelming strength is capped at 75%");
    in.player_strength = 1;
    in.player_crew = 1;
    expect(nov_board_capture_pct(&in) >= 1,
           "a hopeless boarding still shows 1%");
    in.player_strength = 50;
    {
        int base = nov_board_capture_pct(&in);
        in.player_marines = 200;
        expect(nov_board_capture_pct(&in) > base,
               "marines improve the capture chance, on the strength side");
        in.player_marines = 0;
        in.escort_strength = 2000;
        expect(nov_board_capture_pct(&in) > base,
               "escorts lend a tenth of their strength");
        in.escort_strength = 0;

        /* And crew buys the flat ten, not the ratio. */
        in.player_crew = 1;
        base = nov_board_capture_pct(&in);
        in.player_crew = (int)(in.target->crew * 5 + 1);
        expect(nov_board_capture_pct(&in) == base + 10,
               "five times the victim's crew is worth exactly ten points");
        in.player_crew = 1;
        in.escort_crew = 0;

        /*
         * A negative ModType 25 is a FLAT bonus: its magnitude lands on
         * the finished percentage after the division, not on strength.
         */
        base = nov_board_capture_pct(&in);
        in.player_marines_flat = 7;
        expect(nov_board_capture_pct(&in) == base + 7,
               "negative marines add their magnitude to the percentage");
        in.player_marines_flat = 0;
    }
    {
        /* Strength bonus: +10 when the player outguns 5x. */
        nov_board_in si = in;
        int without;
        int with;
        si.player_strength = 100; /* target strength 50 → not 5x */
        without = nov_board_capture_pct(&si);
        si.player_strength = 300; /* > 5 × 50 */
        with = nov_board_capture_pct(&si);
        expect(with > without, "outgunning the victim adds the PE bonus");
    }

    /* Uncapturable cases all read 0 %. */
    {
        nov_board_in bad = in;
        bad.capturable = 0;
        expect(nov_board_capture_pct(&bad) == 0, "uncapturable hull → 0%");
        bad = in;
        bad.target_govt_exempt = 1;
        expect(nov_board_capture_pct(&bad) == 0, "exempt govt → 0%");
        bad = in;
        bad.escort_roster_full = 1;
        expect(nov_board_capture_pct(&bad) == 0, "full escort roster → 0%");
        {
            nov_ship_class crewless;
            freighter(&crewless);
            crewless.crew = 0;
            bad = in;
            bad.target = &crewless;
            expect(nov_board_capture_pct(&bad) == 0,
                   "Bible: Crew 0 cannot be captured");
        }
        expect(nov_board_capture_pct(NULL) == 0, "NULL input is safe");
    }

    /* Captured ships arrive at half armour (PE DAT_005758a0). */
    expect(NOV_BOARD_CAPTURE_ARMOR == 0.5f,
           "captured hulls start at half armour");

    /* A full roll fills every field consistently. */
    in.booty = (nov_u16)(NOV_DUDE_BOOTY_MONEY | NOV_DUDE_BOOTY_FOOD);
    in.roll = 4242u;
    nov_board_roll(&in, &loot);
    expect(loot.credits > 0 && loot.cargo_type == 0 && loot.cargo_qty > 0,
           "money and food both aboard when both flagged");
    expect(loot.danger >= 15.0f && loot.danger <= 40.0f,
           "rolled loot carries its starting danger");
    expect(loot.capture_pct > 0, "capture odds included in the roll");
    {
        nov_board_loot again;
        nov_board_roll(&in, &again);
        expect(again.credits == loot.credits && again.cargo_qty == loot.cargo_qty,
               "the same roll reproduces the same loot");
    }

    printf("\nnov_test_plunder: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
