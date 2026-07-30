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
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_govt_flags2 = 0x0008u;
    expect(run(&in, NULL) == NOV_HAIL_NO_RESPONSE,
           "govt Flags2 0x0008 blocks greetings");
    /* PE exempts the player's own escort from the government check. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_govt_flags = 0x0400u;
    in.target_is_player_escort = 1;
    expect(run(&in, NULL) == NOV_HAIL_OK,
           "your own escort answers regardless of its govt");

    /* Response classes. */
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_hostile = 1;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_TAUNT,
           "an attacker taunts");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_fof = NOV_FOF_FRIENDLY;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_HELP,
           "friendly ships offer help");
    in.player_respected = 1;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_HELP_SIR,
           "a respected pilot gets the deferential reply");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_fof = NOV_FOF_HOSTILE;
    expect(run(&in, &msg) == NOV_HAIL_OK && msg == NOV_HAIL_MSG_WHAT_WANT,
           "hostiles are curt");
    memset(&in, 0, sizeof(in));
    in.has_target = 1;
    in.target_fof = NOV_FOF_NEUTRAL;
    expect(run(&in, &msg) == NOV_HAIL_OK &&
               msg == NOV_HAIL_MSG_CHANNEL_OPEN,
           "neutral traffic just opens the channel");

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

    if (fails == 0) {
        printf("nov_test_hail: ALL PASS\n");
        return 0;
    }
    printf("nov_test_hail: %d FAILED\n", fails);
    return 1;
}
