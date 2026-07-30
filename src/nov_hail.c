#include "nov_hail.h"

#include "nov_strl.h"
#include "nov_traffic.h"

#include <string.h>

/* Bible gövt Flags 0x0400: "Can't hail ships of this govt." */
#define NOV_GOVT_NO_COMM 0x0400u
/* Bible gövt Flags2 0x0008: no greetings when hailed. */
#define NOV_GOVT2_NO_GREET 0x0008u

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

float nov_hail_mood(int r0, int r1, int r2)
{
    /* PE: (rand(0x29) + 0x50) * 0.01, then ±0.5 on a 1-in-5 roll. */
    float mood = (float)((r0 % 0x29) + 0x50) * 0.01f;
    if ((r1 % 5) == 0) {
        mood -= 0.5f;
    } else if ((r2 % 5) == 0) {
        mood += 0.5f;
    }
    return mood;
}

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
