#ifndef NOV_HAIL_H
#define NOV_HAIL_H

#include "nov_govt.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Radio hail — clean-room port of PE HailShip FUN_00454910 and the
 * comm dialog FUN_0047e470 (docs/re/hail.md).
 *
 * Responses come from STR# 3000: each message class has FIVE variants
 * and PE picks one at random when the channel opens
 * (FUN_004828c0: index = msg * 5 + rand(5) + 1, STR# 3001 for
 * msg >= 0x26).
 */

/* Verified message classes from STR# 3000 (index msg*5 + variant + 1). */
enum {
    NOV_HAIL_MSG_CHANNEL_OPEN = 0, /* "Channel open." */
    NOV_HAIL_MSG_NO_RESPONSE = 1,  /* "No response." */
    NOV_HAIL_MSG_WHAT_WANT = 2,    /* hostile-ish "What is it you want?" */
    NOV_HAIL_MSG_TAUNT = 3,        /* attacker "Calling to beg for your life?" */
    NOV_HAIL_MSG_HELP = 4,         /* friendly "What can I do for you?" */
    NOV_HAIL_MSG_HELP_SIR = 5      /* respectful "…, sir?" */
};

/* Outcome of trying to hail. */
typedef enum nov_hail_result {
    NOV_HAIL_OK = 0,          /* channel opens; use `msg` */
    NOV_HAIL_ERR_SELF,        /* cloaked / disabled / jumping: error beep */
    NOV_HAIL_ERR_NO_TARGET,   /* nothing selected */
    NOV_HAIL_TARGET_JUMPING,  /* STR# 2002 idx 0x36 */
    NOV_HAIL_NO_RESPONSE      /* STR# 2002 idx 0x35 */
} nov_hail_result;

/* Everything the gate needs; all engine-side facts, no globals. */
typedef struct nov_hail_in {
    /* Player state (PE checks these first). */
    int self_cloaked;
    int self_disabled;
    int self_jumping;
    /* Target selection. */
    int has_target;
    int target_jumping;
    int target_disabled;
    int target_is_fx;       /* class 0x2ff pseudo-ship */
    int target_is_hector;   /* person 0x3ff never answers */
    /*
     * PE skips the government silence check only for the player's own
     * escort with no mission (its condition is parent != 0 || mission
     * != -1), so ordinary traffic is always checked.
     */
    int target_is_player_escort;
    /* gövt Flags 0x0400 "Can't hail ships of this govt" (Bible). */
    nov_u16 target_govt_flags;
    /* gövt Flags2 0x0008: no greetings when hailed (Bible). */
    nov_u16 target_govt_flags2;
    /* Response selection. */
    int target_hostile;     /* attacking the player right now */
    int target_fof;         /* NOV_FOF_* */
    int player_respected;   /* high standing → the "sir" variants */
} nov_hail_in;

typedef struct nov_hail_out {
    nov_hail_result result;
    int msg; /* NOV_HAIL_MSG_* when result == NOV_HAIL_OK */
} nov_hail_out;

/* PE FUN_00454910 gate + response class. */
void nov_hail_try(const nov_hail_in *in, nov_hail_out *out);

/*
 * Pull one STR# 3000 variant for `msg` (PE picks rand(5) at open).
 * `variant` must be 0..4. Returns NOV_OK and fills `out`.
 */
int nov_hail_message(const nov_store *store,
                     int msg,
                     int variant,
                     char *out,
                     size_t out_sz);

#ifdef __cplusplus
}
#endif

#endif /* NOV_HAIL_H */
