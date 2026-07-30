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
