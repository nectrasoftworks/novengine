/*
 * Radio hail gate + STR# 3000 responses.
 * PE HailShip 00454910 / comm dialog 0047e470; Bible gövt flags.
 */
#include "nov_hail.h"
#include "nov_traffic.h"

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

static nov_hail_result run(nov_hail_in *in, int *out_msg)
{
    nov_hail_out o;
    nov_hail_try(in, &o);
    if (out_msg != NULL) {
        *out_msg = o.msg;
    }
    return o.result;
}

int main(void)
{
    nov_hail_in in;
    int msg = -1;

    fails = 0;

    /* Player-side blockers come first (PE checks them before target). */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.self_cloaked = 1;
    expect(run(&in, NULL) == NOV_HAIL_ERR_SELF, "cloaked player cannot hail");
    in.self_cloaked = 0;
    in.self_disabled = 1;
    expect(run(&in, NULL) == NOV_HAIL_ERR_SELF, "disabled player cannot hail");
    in.self_disabled = 0;
    in.self_jumping = 1;
    expect(run(&in, NULL) == NOV_HAIL_ERR_SELF, "jumping player cannot hail");

    memset(&in, 0, sizeof(in));
    expect(run(&in, NULL) == NOV_HAIL_ERR_NO_TARGET, "no target selected");

    /* A ship entering hyperspace: live vs hulk pick different strings. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_jumping = 1;
    expect(run(&in, NULL) == NOV_HAIL_TARGET_JUMPING,
           "live target jumping → 'entering hyperspace'");
    in.target_disabled = 1;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE,
           "disabled target jumping → 'No response.'");

    /* Silent classes. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_disabled = 1;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE, "hulks never answer");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_is_fx = 1;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE, "FX pseudo-ships ignored");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_is_hector = 1;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE, "Captain Hector never answers");

    /* Bible gövt Flags 0x0400 / Flags2 0x0008. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_govt_flags = 0x0400u;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE,
           "govt Flags 0x0400 blocks hails");
    /* The hull's inherent govt is tested too. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_hull_govt_flags = 0x0400u;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE,
           "a no-comm hull type silences the channel whatever it flies");
    /* Flags2 0x0008 is NOT part of the hail gate. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_govt_flags2 = 0x0008u;
    expect(run(&in, NULL) == NOV_HAIL_OK,
           "govt Flags2 0x0008 does not block the hail itself");
    /* PE exempts the player's own escort from the government check. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_govt_flags = 0x0400u;
    in.target_is_player_escort = 1;
    expect(run(&in, NULL) == NOV_HAIL_OK,
           "your own escort answers regardless of its govt");

    /* Response classes, keyed on AiType (not FOF). */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_hostile = 1;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_WHAT_WANT,
           "an attacker asks what you want");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_ai_type = 6;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_HELP,
           "an AiType-6 ship offers help");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_ai_type = 5;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_HELP_SIR,
           "an AiType-5 ship gives the deferential reply");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_is_player_escort = 1;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_WHAT_WANT,
           "a parented non-hostile ship asks what you want");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_ai_type = 3;
    expect(run(&in, &msg) == NOV_HAIL_OK &&
               msg == NOV_HAIL_MSG_CHANNEL_OPEN,
           "everyone else opens the channel with a greeting");

    /* Mood roll + bands (comm dialog 0047e470 open). */
    {
        float m;
        int i;
        int lo_ok = 1;
        int saw_low = 0;
        int saw_high = 0;
        /* Base band: no ±0.5 adjustment (r1,r2 both non-multiples of 5). */
        m = nov_hail_mood(0, 1, 1);
        expect(m > 0.799f && m < 0.801f, "mood base starts at 0.80");
        m = nov_hail_mood(0x28, 1, 1);
        expect(m > 1.199f && m < 1.201f, "mood base tops out at 1.20");
        /* 1-in-5 downward, else 1-in-5 upward. */
        m = nov_hail_mood(0, 0, 1);
        expect(m > 0.299f && m < 0.301f, "a good roll drops the mood by 0.5");
        m = nov_hail_mood(0x28, 1, 0);
        expect(m > 1.699f && m < 1.701f, "a bad roll raises the mood by 0.5");
        for (i = 0; i < 400; i++) {
            /* r1 and r2 must vary independently: with r2 = 3*r1 the
             * "+0.5" branch is unreachable, since 3 is coprime to 5. */
            m = nov_hail_mood(i * 7, i / 5, i);
            if (m < NOV_HAIL_MOOD_MIN - 0.001f ||
                m > NOV_HAIL_MOOD_MAX + 0.001f) {
                lo_ok = 0;
            }
            if (nov_hail_mood_band(m) < 0) {
                saw_low = 1;
            }
            if (nov_hail_mood_band(m) > 0) {
                saw_high = 1;
            }
        }
        expect(lo_ok, "mood always lands in 0.30..1.70");
        expect(saw_low && saw_high, "both mood extremes are reachable");
        expect(nov_hail_mood_band(0.7f) == -1, "below 0.8 is a good mood");
        expect(nov_hail_mood_band(1.0f) == 0, "0.8..1.2 is a normal mood");
        expect(nov_hail_mood_band(1.5f) == 1, "above 1.2 is a bad mood");
    }

    /* Assistance request outcomes (button 2). */
    {
        nov_hail_assist_in a;
        memset(&a, 0, sizeof(a));
        a.player_in_trouble = 1;
        a.accepts = 1;
        a.mood = 1.0f;
        a.player_credits = 5000000;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_ON_MY_WAY,
               "a willing ship comes to help");
        a.target_disabled = 1;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_NO_RESPONSE,
               "a hulk cannot answer a call for help");
        a.target_disabled = 0;
        a.target_no_greet = 1;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_NO_RESPONSE,
               "a Flags2 0x0008 govt says nothing at all");
        a.target_no_greet = 0;
        a.target_hostile = 1;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_DREAMS,
               "someone shooting at you says 'In your dreams'");
        a.target_hostile = 0;
        a.player_in_trouble = 0;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_NO_TROUBLE,
               "no trouble → nothing to help with");
        a.player_in_trouble = 1;
        a.target_busy = 1;
        a.target_ai_type = 3;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_BUSY,
               "a busy low-AiType ship says 'I'm busy.'");
        a.target_ai_type = 6;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_CANT_HELP,
               "a busy AiType-5+ ship says it can't help you");
        a.target_ai_type = 0;
        a.target_busy = 0;
        a.accepts = 0;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_COMEDIAN,
               "an unwilling ship laughs you off");
        a.accepts = 1;
        a.mood = 1.5f;
        a.player_credits = 100;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_BROKE,
               "a bad mood plus an empty wallet gets you nothing");
    }

    /* Bribes (Bible gövt Flags 0x2000 freighters / 0x0200 warships). */
    {
        nov_hail_bribe_result r;
        expect(nov_hail_bribable(150, 0x2000u, 2, 0) == 1,
               "freighter govt flag 0x2000 takes bribes");
        expect(nov_hail_bribable(150, 0x2000u, 4, 0) == 0,
               "0x2000 does not cover warships");
        expect(nov_hail_bribable(150, 0x0200u, 4, 0) == 1,
               "warship govt flag 0x0200 takes bribes");
        expect(nov_hail_bribable(150, 0x0200u, 1, 0) == 0,
               "0x0200 does not cover freighters");
        expect(nov_hail_bribable(150, 0x2200u, 4, 1) == 0,
               "person 0x3fe never takes a bribe");
        /*
         * The arm that had nowhere to live: the PE's first test is
         * whether the ship has a government at all, and an unaffiliated
         * one always takes money whatever it is flying.
         */
        expect(nov_hail_bribable(-1, 0u, 1, 0) == 1,
               "an unaffiliated freighter takes a bribe with no flag set");
        expect(nov_hail_bribable(-1, 0u, 4, 0) == 1,
               "and so does an unaffiliated warship");
        expect(nov_hail_bribable(-1, 0u, 4, 1) == 0,
               "but person 0x3fe still refuses, government or none");
        /* The demand scales with mood. */
        expect(nov_hail_bribe_demand(1000, 1.0f) == 1000,
               "a normal mood asks for the base sum");
        expect(nov_hail_bribe_demand(1000, 0.5f) == 500,
               "a good mood asks for less");
        expect(nov_hail_bribe_demand(1000, 1.7f) == 1700,
               "a bad mood asks for more");
        expect(nov_hail_bribe_demand(0, 1.0f) >= 1,
               "the demand is never zero");
        /* Outcomes (PE FUN_0047f9c0's three returns). */
        {
            int d = 1000;

            r = nov_hail_bribe_resolve(1, 1, 0, &d, 5000);
            expect(r == NOV_HAIL_BRIBE_PAID &&
                       nov_hail_bribe_msg(r) == NOV_HAIL_MSG_PLEASURE,
                   "accepting the demand buys them off");
            d = 1000;
            r = nov_hail_bribe_resolve(1, 1, 0, &d, 500);
            expect(r == NOV_HAIL_BRIBE_TOO_POOR &&
                       nov_hail_bribe_msg(r) == NOV_HAIL_MSG_BROKE,
                   "too poor to pay is turned away, not freed");
            /* A successful haggle (roll <= 35) discounts to hundreds. */
            d = 1000;
            r = nov_hail_bribe_resolve(1, 0, 10, &d, 5000);
            expect(r == NOV_HAIL_BRIBE_PAID && d == 700,
                   "a won haggle pays three quarters, to hundreds");
            /* A failed haggle is an insult — attack and escalation. */
            d = 1000;
            r = nov_hail_bribe_resolve(1, 0, 90, &d, 5000);
            expect(r == NOV_HAIL_BRIBE_INSULTED &&
                       nov_hail_bribe_msg(r) == NOV_HAIL_MSG_INSULTED,
                   "a lost haggle insults them into attacking");
            d = 1000;
            r = nov_hail_bribe_resolve(0, 1, 0, &d, 5000);
            expect(r == NOV_HAIL_BRIBE_REFUSED &&
                       nov_hail_bribe_msg(r) == NOV_HAIL_MSG_DREAMS,
                   "an unbribable ship says 'In your dreams'");
        }
    }

    /* Assistance dispatch (PE 00410c30 / 00410c70). */
    {
        expect(nov_hail_dispatch_for(0) == NOV_HAIL_DISPATCH_REFUEL,
               "a healthy player gets a refuel run (order 9)");
        expect(nov_hail_dispatch_for(1) == NOV_HAIL_DISPATCH_REPAIR,
               "a disabled player gets a repair run (order 0xF)");
        expect((int)NOV_HAIL_DISPATCH_REFUEL == NOV_AIO_REFUEL &&
                   (int)NOV_HAIL_DISPATCH_REPAIR == NOV_AIO_REPAIR,
               "dispatch orders match the PE AI order enum");
    }

    /* Comm button 3: ask for information (0047e470 local_22 == 3). */
    {
        expect(nov_hail_info(1, 0, 0, 1) == NOV_HAIL_MSG_NO_RESPONSE,
               "a hulk gives no response to an info request");
        expect(nov_hail_info(0, 1, 0, 1) == NOV_HAIL_MSG_NO_RESPONSE,
               "a not-talkative govt gives no response");
        expect(nov_hail_info(0, 0, 1, 1) == NOV_HAIL_MSG_TIME_WASTER,
               "an attacker says 'Stop wasting my time.'");
        expect(nov_hail_info(0, 0, 0, 0) == NOV_HAIL_MSG_TIME_WASTER,
               "a ship that would not help brushes you off");
        expect(nov_hail_info(0, 0, 0, 1) == NOV_HAIL_MSG_GREETING,
               "a willing ship transmits its greeting");
        /* Escort command menu (parent is the player, AiType 6, no
         * live mission link). */
        expect(nov_hail_is_own_escort(1, 6, 0) == 1,
               "your own AiType-6 escort gets the command menu");
        expect(nov_hail_is_own_escort(0, 6, 0) == 0,
               "someone else's escort does not");
        expect(nov_hail_is_own_escort(1, 3, 0) == 0,
               "a non-escort AiType does not get the menu");
        expect(nov_hail_is_own_escort(1, 6, 1) == 0,
               "and a mission-linked escort is not dismissable");
    }

    /* The comm dialog has exactly three buttons (0047e470 + DITL 1007). */
    {
        /*
         * Button 2 covers BOTH "request assistance / beg for mercy"
         * (the Bible names it in the singular) and, against an
         * attacker, the bribe. Assert both reach real outcomes so the
         * "missing mercy/surrender buttons" reading cannot creep back.
         */
        nov_hail_assist_in a;
        memset(&a, 0, sizeof(a));
        a.player_in_trouble = 1;
        a.accepts = 1;
        a.mood = 1.0f;
        a.player_credits = 5000000;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_ON_MY_WAY,
               "button 2 as 'request assistance' resolves");
        a.target_hostile = 1;
        expect(nov_hail_assist(&a) == NOV_HAIL_MSG_DREAMS,
               "button 2 as 'beg for mercy' resolves against a hostile");
        expect(nov_hail_bribe(1, 1000, 1000, 5000) == NOV_HAIL_BRIBE_PAID,
               "button 2's bribe path resolves");
        expect(nov_hail_info(0, 0, 0, 1) == NOV_HAIL_MSG_GREETING,
               "button 3 resolves");
    }

    /* Real STR# 3000 text (msg * 5 + variant + 1). */
    if (access("EV Nova/Nova Files", R_OK) == 0) {
        static nov_store store;
        memset(&store, 0, sizeof(store));
        if (nov_store_load_game_dir(&store, "EV Nova") == NOV_OK) {
            char a[220];
            char b[220];
            int v;
            int distinct = 1;
            expect(nov_hail_message(&store, NOV_HAIL_MSG_CHANNEL_OPEN, 0, a,
                                    sizeof(a)) == NOV_OK &&
                       strcmp(a, "Channel open.") == 0,
                   "STR# 3000[1] is 'Channel open.'");
            expect(nov_hail_message(&store, NOV_HAIL_MSG_NO_RESPONSE, 0, a,
                                    sizeof(a)) == NOV_OK &&
                       strcmp(a, "No response.") == 0,
                   "message class 1 variant 0 is 'No response.'");
            /* Five variants exist for every class PE can pick. */
            nov_hail_message(&store, NOV_HAIL_MSG_HELP, 0, a, sizeof(a));
            for (v = 1; v < 5; v++) {
                if (nov_hail_message(&store, NOV_HAIL_MSG_HELP, v, b,
                                     sizeof(b)) != NOV_OK ||
                    b[0] == '\0') {
                    distinct = 0;
                }
            }
            expect(distinct == 1, "all five variants of a class resolve");
            expect(nov_hail_message(&store, NOV_HAIL_MSG_HELP, 5, b,
                                    sizeof(b)) != NOV_OK,
                   "variant index is bounded to 0..4");
            nov_store_free(&store);
        }
    }

    /*
     * Repair/refuel fee (PE 0047e470 → 0047f9c0). The cap is a cap: the
     * rounding to thousands and both clamps sit at the merge point after
     * it and run whether or not it fired, so the answer is ALWAYS a
     * round thousand in [1000, 20000]. The bases of 3000 and 10000 are
     * only ever a starting point — a player with no money cannot be
     * quoted 3000, because a third of nothing caps it to nothing and the
     * floor lifts it to 1000.
     */
    expect(nov_hail_assist_price(0, 1.0f, 0, 0, 0) == 1000,
           "a broke player is capped to nothing and floored to 1000");
    expect(nov_hail_assist_price(0, 1.0f, 1, 0, 0) == 1000,
           "and a greedy government cannot squeeze more out of them");
    expect(nov_hail_assist_price(5000, 1.0f, 0, 0, 0) == 1000,
           "5000 credits caps the 3000 base to 1665, which rounds to 1000");
    expect(nov_hail_assist_price(1000, 0.3f, 0, 0, 0) == 1000,
           "the normalized fee never drops below the 1000 floor");
    expect(nov_hail_assist_price(1000, 9.0f, 1, 7, 0) <= 20000,
           "the normalized fee is capped at 20000");
    expect(nov_hail_assist_price(0, 1.0f, 0, 0, 2) == 3000,
           "each refusal raises the next demand by 1000");
    /*
     * The wealth scale is 5e-07 on the ordinary path and 1e-04 only for
     * a Flags-0x8000 government — a factor of two hundred. At ten
     * million credits the ordinary span is 5, the greedy span 1000.
     */
    expect(nov_hail_assist_price(10000000, 1.0f, 0, 4, 0) == 7000,
           "ten million gives an ordinary span of 5, so roll 4 asks 7000");
    expect(nov_hail_assist_price(10000000, 1.0f, 1, 4, 0) == 14000,
           "and the greedy arm reaches its own base plus four thousand");

    /* The money dialog's line (PE FUN_004826a0 / DLOG 1008). */
    {
        char b[128];

        /* The amount is abbreviated, as FUN_004826a0 emits it. */
        (void)nov_hail_pay_line(b, sizeof(b), NOV_PAY_MISSION, 5000, 0);
        expect(strcmp(b, "-The pay for having completed this mission is "
                         "5,000 credits.") == 0,
               "the mission-pay lead-in, verbatim");
        (void)nov_hail_pay_line(b, sizeof(b), NOV_PAY_DEMAND, 1234567, 0);
        expect(strcmp(b, "Pay me 1.23M credits.") == 0,
               "and a large demand is abbreviated, not spelled out");
        (void)nov_hail_pay_line(b, sizeof(b), NOV_PAY_OFFER, 1, 0);
        expect(strcmp(b, "I'll pay you 1 credit.") == 0,
               "one credit is singular — the PE pluralises below two");
        (void)nov_hail_pay_line(b, sizeof(b), NOV_PAY_OFFER, 0, 0);
        expect(strcmp(b, "I'll pay you 0 credit.") == 0,
               "and zero is singular too, exactly as the PE has it");
        (void)nov_hail_pay_line(b, sizeof(b), NOV_PAY_DEMAND, 200, 0);
        expect(strcmp(b, "Pay me 200 credits.") == 0,
               "a ship demands in the first person");
        (void)nov_hail_pay_line(b, sizeof(b), NOV_PAY_DEMAND, 200, 1);
        expect(strcmp(b, "Pay us 200 credits.") == 0,
               "a planet demands in the collective");
    }

    if (fails == 0) {
        printf("nov_test_hail: ALL PASS\n");
        return 0;
    }

    printf("nov_test_hail: %d FAILED\n", fails);
    return 1;
}
