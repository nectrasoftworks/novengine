#include "nov_hail.h"

#include <stdio.h>

#include "nov_strl.h"
#include "nov_traffic.h"

#include <string.h>

/* Bible gövt Flags 0x0400: "Can't hail ships of this govt." */
#define NOV_GOVT_NO_COMM 0x0400u
/* Bible gövt Flags2 0x0008: no greetings when hailed. */
#define NOV_GOVT2_NO_GREET 0x0008u

/*
 * The hail gate, then the class of reply that comes back.
 *
 * PE: FUN_00454910 [HailShip] — subset, PE's stellar branch (00480030)
 * and its përs mission-offer path are handled by their own callers.
 */
void nov_hail_try(const nov_hail_in *in, nov_hail_out *out)
{
    if (out == NULL) {
        return;
    }
    out->result = NOV_HAIL_ERR_SELF;
    out->msg = NOV_HAIL_MSG_NO_RESPONSE;
    if (in == NULL) {
        return;
    }
    /*
     * PE order (00454910): the player's own state is checked first —
     * cloaked, disabled, or already spinning up a jump all just beep.
     */
    if (in->self_cloaked || in->self_disabled || in->self_jumping) {
        out->result = NOV_HAIL_ERR_SELF;
        return;
    }
    if (!in->has_target) {
        out->result = NOV_HAIL_ERR_NO_TARGET;
        return;
    }
    /*
     * A target entering hyperspace can't be reached: PE distinguishes
     * a live ship (STR# 2002 0x36 "entering hyperspace") from a
     * disabled hulk (0x35 "No response.").
     */
    if (in->target_jumping) {
        out->result = in->target_disabled ? NOV_HAIL_NO_RESPONSE
                                          : NOV_HAIL_TARGET_JUMPING;
        return;
    }
    /* Silent classes: FX pseudo-ships, hulks, Hector, no-comm govts. */
    if (in->target_is_fx || in->target_disabled || in->target_is_hector) {
        out->result = NOV_HAIL_NO_RESPONSE;
        return;
    }
    /*
     * Government silence, checked for everything except the player's
     * own escorts (PE 00454910; Bible gövt Flags 0x0400 / Flags2
     * 0x0008, both inherited through a ship type's inherent govt).
     */
    if (!in->target_is_player_escort &&
        (((in->target_govt_flags & NOV_GOVT_NO_COMM) != 0u) ||
         ((in->target_govt_flags2 & NOV_GOVT2_NO_GREET) != 0u))) {
        out->result = NOV_HAIL_NO_RESPONSE;
        return;
    }

    out->result = NOV_HAIL_OK;
    /*
     * Response class (comm dialog 0047e470): a ship actively attacking
     * taunts; friendly governments are helpful, and a well-regarded
     * pilot gets the deferential variants; everyone else is curt.
     */
    if (in->target_hostile) {
        out->msg = NOV_HAIL_MSG_TAUNT;
    } else if (in->target_fof == NOV_FOF_FRIENDLY) {
        out->msg = in->player_respected ? NOV_HAIL_MSG_HELP_SIR
                                        : NOV_HAIL_MSG_HELP;
    } else if (in->target_fof == NOV_FOF_HOSTILE) {
        out->msg = NOV_HAIL_MSG_WHAT_WANT;
    } else {
        out->msg = NOV_HAIL_MSG_CHANNEL_OPEN;
    }
}

/*
 * Pull one of the five interchangeable variants of a message class.
 *
 * PE: FUN_004828c0 [PickHailLine] — match.
 */
int nov_hail_message(const nov_store *store,
                     int msg,
                     int variant,
                     char *out,
                     size_t out_sz)
{
    int idx;
    if (out == NULL || out_sz == 0) {
        return NOV_ERR_ARG;
    }
    out[0] = '\0';
    if (store == NULL || msg < 0 || variant < 0 || variant > 4) {
        return NOV_ERR_ARG;
    }
    /* PE FUN_004828c0: msg*5 + rand(5) + 1, STR# 3001 past msg 0x26. */
    if (msg < 0x26) {
        idx = msg * 5 + variant + 1;
        return nov_strl_get_one(store, 3000, idx, out, out_sz);
    }
    idx = msg * 5 + variant - 0xbd;
    return nov_strl_get_one(store, 3001, idx, out, out_sz);
}

/*
 * The mood/price multiplier rolled when the channel opens, 0.30..1.70.
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
float nov_hail_mood(int r0, int r1, int r2)
{
    /* PE rolls (rand(0x29) + 0x50) * 0.01, then ±0.5 on a 1-in-5 roll. */
    float mood = (float)((r0 % 0x29) + 0x50) * 0.01f;
    if ((r1 % 5) == 0) {
        mood -= 0.5f;
    } else if ((r2 % 5) == 0) {
        mood += 0.5f;
    }
    return mood;
}

/*
 * Which band a mood lands in: -1 good, 0 normal, +1 bad.
 *
 * PE: FUN_0047e470 [CommDialog] — match, its 0.8 / 1.2 edges.
 */
int nov_hail_mood_band(float mood)
{
    if (mood < NOV_HAIL_MOOD_GOOD) {
        return -1;
    }
    if (mood <= NOV_HAIL_MOOD_BAD) {
        return 0;
    }
    return 1;
}

/*
 * Button 2, the assistance request: the reply ladder from hulk through
 * busy and not-in-trouble to "on my way".
 *
 * PE: FUN_0047e470 [CommDialog] — subset, the rank flags 0x0400 / 0x0800
 * that skip the fee entirely are asked for separately (nov_rank_grants).
 */
int nov_hail_assist(const nov_hail_assist_in *in)
{
    if (in == NULL) {
        return NOV_HAIL_MSG_NO_RESPONSE;
    }
    /* A hulk has nothing to offer (PE checks IsDisabled first). */
    if (in->target_disabled) {
        return NOV_HAIL_MSG_NO_RESPONSE;
    }
    /* Bible: "not talkative" governments refuse outright. */
    if (in->target_not_talkative) {
        return NOV_HAIL_MSG_CANT_HELP;
    }
    if (in->target_hostile) {
        return NOV_HAIL_MSG_DREAMS;
    }
    /* PE IsBusy: a ship on an errand brushes you off. */
    if (in->target_busy) {
        return NOV_HAIL_MSG_BUSY;
    }
    if (!in->player_in_trouble) {
        return NOV_HAIL_MSG_NO_TROUBLE;
    }
    /* PE announces the mood band before asking for the fee. */
    if (!in->accepts) {
        return NOV_HAIL_MSG_COMEDIAN;
    }
    /*
     * Wealth gate: PE scales credits by 5e-07 and treats a zero
     * result as "too poor to be worth talking to".
     */
    if ((float)in->player_credits * NOV_HAIL_WEALTH_SCALE < 1.0f &&
        nov_hail_mood_band(in->mood) > 0) {
        return NOV_HAIL_MSG_BROKE;
    }
    return NOV_HAIL_MSG_ON_MY_WAY;
}

/*
 * Will this ship take a bribe? Freighters and warships have separate
 * government flags and the PE splits them on AiType — but the first
 * thing it asks is whether the ship has a government at all:
 *
 *   if (ship.govt == -1) { bribable = 1; }
 *   else {
 *     if (ai < 3 && (flags & 0x2000)) bribable = 1;
 *     if (ai > 2 && (flags & 0x0200)) bribable = 1;
 *   }
 *
 * An unaffiliated ship is ALWAYS bribable, whatever it is flying. That
 * arm had no parameter to live in here, so every pirate and every
 * independent raider refused money that the original would have taken.
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
int nov_hail_bribable(nov_i16 govt,
                      nov_u16 govt_flags,
                      int ai_type,
                      int is_pers_3fe)
{
    /* PE has person 0x3fe always refuse, whatever its government. */
    if (is_pers_3fe) {
        return 0;
    }
    if (govt < 0) {
        return 1;
    }
    /*
     * Bible gövt Flags: 0x2000 freighters (AiType < 3) take bribes,
     * 0x0200 warships (AiType > 2) take bribes. PE splits on the same
     * AiType boundary, and 3 falls on the warship side of it.
     */
    if (ai_type < 3) {
        return (govt_flags & 0x2000u) != 0u;
    }
    return (govt_flags & 0x0200u) != 0u;
}

/*
 * Scale a caller-supplied base by the mood.
 *
 * PE: FUN_0047f9c0 [AskForPayment] — close, PE builds the whole demand
 * from the mood and the player's cash; that formula is
 * nov_hail_assist_price, and this is the simple scaling the bribe path
 * uses on top of a caller's figure.
 */
int nov_hail_bribe_demand(int base_credits, float mood)
{
    float d;
    if (base_credits < 0) {
        base_credits = 0;
    }
    if (mood <= 0.0f) {
        mood = 1.0f;
    }
    d = (float)base_credits * mood;
    if (d < 1.0f) {
        d = 1.0f;
    }
    return (int)(d + 0.5f);
}

/*
 * Judge the player's offer: paid, insulting, or cancelled.
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
nov_hail_bribe_result nov_hail_bribe(int bribable,
                                     int offer,
                                     int demand,
                                     int player_credits)
{
    if (!bribable) {
        return NOV_HAIL_BRIBE_REFUSED;
    }
    /* PE treats "no offer" as cancelling out of the amount dialog. */
    if (offer <= 0 || offer > player_credits) {
        return NOV_HAIL_BRIBE_CANCEL;
    }
    if (offer >= demand) {
        return NOV_HAIL_BRIBE_PAID;
    }
    return NOV_HAIL_BRIBE_INSULTED;
}

/*
 * The STR# 3000 class for a bribe outcome.
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
int nov_hail_bribe_msg(nov_hail_bribe_result r)
{
    switch (r) {
    case NOV_HAIL_BRIBE_PAID:
        return NOV_HAIL_MSG_PLEASURE;
    case NOV_HAIL_BRIBE_INSULTED:
        return NOV_HAIL_MSG_INSULTED;
    case NOV_HAIL_BRIBE_CANCEL:
        return NOV_HAIL_MSG_BROKE;
    default:
        break;
    }
    return NOV_HAIL_MSG_DREAMS;
}

/*
 * Which order a ship that agrees to help is given.
 *
 * PE: FUN_0047e470 [CommDialog] — match, it dispatches Repair
 * (FUN_00410c70) when the player is disabled and Refuel (FUN_00410c30)
 * otherwise.
 */
nov_hail_dispatch nov_hail_dispatch_for(int player_disabled)
{
    /* PE picks Repair when IsDisabled(player), otherwise Refuel. */
    return player_disabled ? NOV_HAIL_DISPATCH_REPAIR
                           : NOV_HAIL_DISPATCH_REFUEL;
}

/*
 * Button 3, ask for information.
 *
 * PE: FUN_0047e470 [CommDialog] — match, its local_22 == 3 branch.
 */
int nov_hail_info(int target_disabled,
                  int target_not_talkative,
                  int target_attacking,
                  int target_will_help)
{
    /* PE checks the hulk / not-talkative pair first. */
    if (target_disabled || target_not_talkative) {
        return NOV_HAIL_MSG_NO_RESPONSE;
    }
    if (target_attacking || !target_will_help) {
        return NOV_HAIL_MSG_TIME_WASTER;
    }
    return NOV_HAIL_MSG_GREETING;
}

/*
 * Is the hailed ship one of ours? PE opens the escort command menu
 * instead of the ordinary exchange.
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
int nov_hail_is_own_escort(int is_player_escort, int ai_type)
{
    /* PE tests parent is the player (+0x9a == 0) and AiType 6. */
    return is_player_escort && ai_type == NOV_AITYPE_PLAYER_ESCORT;
}

/*
 * The fee the helper asks for: a base scaled by mood and the player's
 * cash, normalized hard once it passes a third of their money, and a
 * thousand more for every refusal so far.
 *
 * PE: FUN_0047f9c0 [AskForPayment] — close, PE re-opens the dialog for
 * each refusal; we take the roll and the refusal count from the caller
 * so the price stays deterministic in tests.
 */
int nov_hail_assist_price(int player_credits,
                          float mood,
                          int greedy,
                          int roll,
                          int refusals)
{
    int span;
    int base = greedy ? 10000 : 3000;
    int price;

    if (player_credits < 0) {
        player_credits = 0;
    }
    span = (int)((float)player_credits * 0.0001f);
    if (span > 0) {
        base += (roll % span) * 1000;
    }
    price = (int)((float)base * (mood > 0.0f ? mood : 1.0f));
    /* Above a third of the player's cash PE normalizes hard. */
    if ((float)price > (float)player_credits * 0.333f) {
        price = (price / 1000) * 1000;
        if (price > 20000) {
            price = 20000;
        }
        if (price < 1000) {
            price = 1000;
        }
    }
    return price + refusals * 1000;
}

/*
 * PE: FUN_004826a0 — match.
 *
 * The lead-ins for OFFER and DEMAND are CE's own words, STR# 2002
 * entries 189 and 187/188, kept inline here because the three are
 * two words each and a store dependency for that buys nothing. The
 * pluralisation is the PE's exact test: below two, "credit".
 */
int nov_hail_pay_line(char *out,
                      size_t out_sz,
                      nov_pay_mode mode,
                      long amount,
                      int pay_us)
{
    const char *lead;
    const char *unit = (amount < 2) ? "credit" : "credits";

    if (out == NULL || out_sz == 0) {
        return NOV_ERR_ARG;
    }
    switch (mode) {
    case NOV_PAY_OFFER:
        lead = "I'll pay you"; /* STR# 2002 entry 189 */
        break;
    case NOV_PAY_DEMAND:
        /* entry 188 "Pay us" with no target, 187 "Pay me" with one */
        lead = pay_us ? "Pay us" : "Pay me";
        break;
    case NOV_PAY_MISSION:
    default:
        lead = "-The pay for having completed this mission is";
        break;
    }
    snprintf(out, out_sz, "%s %ld %s.", lead, amount, unit);
    return NOV_OK;
}
