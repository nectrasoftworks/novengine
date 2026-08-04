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
    NOV_HAIL_MSG_HELP_SIR = 5,     /* respectful "…, sir?" */
    /* Assistance / bribe exchange (comm dialog 0047e470 button 2). */
    NOV_HAIL_MSG_BROKE = 0x0c,     /* "…come back when you have some money." */
    NOV_HAIL_MSG_TIME_WASTER = 0x0d, /* "Stop wasting my time." */
    NOV_HAIL_MSG_NO_TROUBLE = 0x0e,/* "You're not in any trouble." */
    NOV_HAIL_MSG_BUSY = 0x10,      /* "I'm busy." */
    NOV_HAIL_MSG_RATHER_NOT = 0x11,/* "I'd rather not." */
    NOV_HAIL_MSG_PAY_FIRST = 0x12, /* "You'll have to pay me first." */
    NOV_HAIL_MSG_DREAMS = 0x13,    /* "In your dreams, pal." */
    NOV_HAIL_MSG_PLEASURE = 0x14,  /* "A pleasure doing business with you." */
    NOV_HAIL_MSG_CANT_HELP = 0x16, /* "Sorry sir, I can't help you." */
    NOV_HAIL_MSG_GOOD_MOOD = 0x17, /* "You're lucky - I'm in a good mood…" */
    NOV_HAIL_MSG_BAD_MOOD = 0x18,  /* "I'm in a bad mood today, so…" */
    NOV_HAIL_MSG_CANT_DO = 0x19,   /* "Sorry, I can't do that." */
    NOV_HAIL_MSG_COSTS = 0x1c,     /* "…I'll give you some help, but it'll cost" */
    NOV_HAIL_MSG_ON_MY_WAY = 0x1d, /* "Okay, I'm on my way." */
    NOV_HAIL_MSG_INSULTED = 0x1e,  /* "What? How dare you! Prepare to die!" */
    NOV_HAIL_MSG_COMEDIAN = 0x1f   /* "Ha ha ha. What a comedian." */
};

/*
 * Mood/price multiplier rolled when the channel opens
 * (comm dialog 0047e470): (GameRandom(0x29) + 0x50) × 0.01, i.e.
 * 0.80–1.20, then a 1-in-5 chance of −0.5 and otherwise a 1-in-5
 * chance of +0.5 — final range 0.30–1.70.
 */
#define NOV_HAIL_MOOD_MIN 0.30f
#define NOV_HAIL_MOOD_MAX 1.70f
/* Band edges (_DAT_005758c0 / _DAT_005758c8). */
#define NOV_HAIL_MOOD_GOOD 0.8f
#define NOV_HAIL_MOOD_BAD 1.2f
/* Player wealth scale: credits × 5e-07 (_DAT_005758a8); ≥ 1 = rich. */
#define NOV_HAIL_WEALTH_SCALE 5e-07f
/* Fuel below this lets you ask for a refuel (_DAT_005758d0 = 100). */
#define NOV_HAIL_FUEL_LOW 100.0f

/* Roll the mood multiplier exactly as PE does. r0/r1/r2 are the three
 * GameRandom draws: r0 in 0..0x28, r1 and r2 in 0..4. */
float nov_hail_mood(int r0, int r1, int r2);

/* Which mood band a multiplier lands in: −1 good, 0 normal, +1 bad. */
int nov_hail_mood_band(float mood);

/* Assistance request outcome (comm dialog button 2). */
typedef struct nov_hail_assist_in {
    int target_disabled;    /* a hulk cannot help */
    int target_not_talkative; /* gövt Flags2 0x0001/0x0008 */
    /*
     * PE IsAttackingMe (FUN_0040f780): alive, not disabled, not the
     * player's own escort, has a target, that target is the player,
     * and its order is not one of the busy set {5 GoHome, 7 Inspect,
     * 9 Refuel, 10 FlyPr, 0xb HypPr, 0xc Protect, 0xf Repair, 0x12}.
     */
    int target_hostile;
    /* PE IsBusy (FUN_00411270): order not in {0, 1, 2, 7, 0x14}. */
    int target_busy;
    /*
     * PE's "do you need help" test: the player's fuel is below 100
     * (_DAT_005758d0) with a real fuel capacity, or the player is
     * disabled. Not a hull-damage check.
     */
    int player_in_trouble;
    int player_credits;
    float mood;
    int accepts;            /* the ship's own willingness roll */
    /*
     * The busy-ship reply is [0x10] "I'm busy" below AiType 5 and
     * [0x16] "can't help you" at 5 and above; and a Flags2 0x0008
     * government produces NO message at all (that arm has no else).
     */
    int target_ai_type;
    int target_no_greet;    /* gövt Flags2 0x0008 */
} nov_hail_assist_in;

/* Returns the STR# 3000 message class for the exchange. */
int nov_hail_assist(const nov_hail_assist_in *in);

/*
 * The repair/refuel fee PE's pay dialog (0047f9c0) demands, built in
 * CommDialog 0047e470: (3000 + 1000 * rand(credits * 1e-4)) * mood —
 * pirate governments (Flags 0x8000) start from 10000 — and when that
 * lands above a third of the player's cash it is rounded down to
 * thousands and clamped into [1000, 20000]. `roll` is the caller's
 * rand() so the engine stays deterministic in tests. Each refusal
 * bumps the next demand by 1000 (refusals counted by the caller).
 *
 * PE: FUN_0047f9c0 [AskForPayment] — close, PE re-opens the dialog.
 */
int nov_hail_assist_price(int player_credits,
                          float mood,
                          int greedy,
                          int roll,
                          int refusals);

/*
 * Bribe an attacker to leave (comm dialog 0047e470). Bible gövt
 * Flags: 0x2000 "Freighters will take bribes" (AiType < 3) and
 * 0x0200 "Warships will take bribes" (AiType > 2). Person 0x3fe
 * never takes one.
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
int nov_hail_bribable(nov_i16 govt,
                      nov_u16 govt_flags,
                      int ai_type,
                      int is_pers_3fe);

typedef enum nov_hail_bribe_result {
    NOV_HAIL_BRIBE_PAID = 0,     /* 0x14 "A pleasure doing business…" */
    NOV_HAIL_BRIBE_INSULTED = 1, /* 0x1e "How dare you! Prepare to die!" */
    NOV_HAIL_BRIBE_TOO_POOR = 2, /* 0x0c "…come back when you have money." */
    NOV_HAIL_BRIBE_REFUSED = 3,  /* 0x13 "In your dreams, pal." */
    NOV_HAIL_BRIBE_CANCEL = NOV_HAIL_BRIBE_TOO_POOR /* legacy alias */
} nov_hail_bribe_result;

/*
 * The demanded sum scales with the mood multiplier; PE announces the
 * band first (good/normal/bad → 0x17 / 0x12 / 0x18) and then takes
 * the player's offer. An offer at or above the demand is accepted, a
 * lesser one is an insult, and a zero offer cancels.
 *
 * PE: none — see nov_hail.c; the PE has no caller-supplied base here.
 */
int nov_hail_bribe_demand(int base_credits, float mood);
/*
 * Resolve a bribe (PE FUN_0047f9c0). `accept` is 1 when the player
 * takes the standing demand outright; 0 is the haggle. A haggle
 * succeeds on `haggle_roll <= 35` (36%), discounting `*demand` by a
 * quarter, re-rounded to hundreds. The outcomes: TOO_POOR when credits
 * cannot cover the (possibly discounted) demand, PAID on an accepted
 * deal, INSULTED on a failed haggle or a walk-away — which sets the
 * ship on the player and permanently raises the next demand by 1000
 * (the caller applies both).
 */
nov_hail_bribe_result nov_hail_bribe_resolve(int bribable,
                                             int accept,
                                             int haggle_roll,
                                             int *demand,
                                             int player_credits);
nov_hail_bribe_result nov_hail_bribe(int bribable,
                                     int offer,
                                     int demand,
                                     int player_credits);
/* STR# 3000 class for a bribe result. */
int nov_hail_bribe_msg(nov_hail_bribe_result r);

/*
 * Assistance dispatch (PE 00410c30 / 00410c70): a ship that agrees to
 * help clears its grudge and hyper countdown, targets the player, and
 * takes the Refuel order (9) — or Repair (0xF) when the player is
 * disabled. On arrival PE tops the player's armour up until they are
 * no longer disabled and prints STR# 2002 idx 0x180 "Repairs
 * complete"; the ship then leaves (order 0xE).
 * Predicates 0040fca0 / 0040fce0 recognise a ship already en route.
 *
 * PE: FUN_0047e470 [CommDialog] — match, its dispatch choice.
 */
typedef enum nov_hail_dispatch {
    NOV_HAIL_DISPATCH_NONE = 0,
    NOV_HAIL_DISPATCH_REFUEL = 9,
    NOV_HAIL_DISPATCH_REPAIR = 15
} nov_hail_dispatch;

nov_hail_dispatch nov_hail_dispatch_for(int player_disabled);

/*
 * Comm dialog button 3 — ask for information / a greeting
 * (0047e470 `local_22 == 3`): a hulk or a government whose Flags2
 * 0x0001 marks it "not talkative" gives 0x01 "No response."; a ship
 * that is attacking you, or that would not help you, answers 0x0d
 * "Stop wasting my time."; anyone else offers its greeting text.
 *
 * PE: FUN_0047e470 [CommDialog] — match, its button-3 branch.
 */
#define NOV_HAIL_MSG_GREETING (-1) /* use the ship's own comm quote */
int nov_hail_info(int target_disabled,
                  int target_not_talkative,
                  int target_attacking,
                  int target_will_help);

/*
 * PE offers an escort command menu (message 0x26) when you hail your
 * own escort — a ship whose parent is the player and whose AiType is
 * 6. Confirming dismissal clears the parent, restores the hull's
 * default AiType, and sends the ship out of the system (00410670).
 *
 * PE: FUN_0047e470 [CommDialog] — match.
 */
int nov_hail_is_own_escort(int is_player_escort, int ai_type,
                           int mission_linked);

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
    /*
     * The hull's INHERENT government's Flags (class +0x9f6 → gövt +0x30):
     * the PE tests Flags 0x0400 on BOTH this and the ship's own govt, so
     * a hull whose type is no-comm is silent whatever it is flying under.
     */
    nov_u16 target_hull_govt_flags;
    /* gövt Flags2 0x0008: kept for the assist path, not the hail gate. */
    nov_u16 target_govt_flags2;
    /* Response selection. */
    int target_hostile;     /* attacking the player right now */
    int target_fof;         /* NOV_FOF_* */
    int target_ai_type;     /* the reply class is keyed on this */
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
 *
 * PE: FUN_004828c0 [PickHailLine] — match.
 */
int nov_hail_message(const nov_store *store,
                     int msg,
                     int variant,
                     char *out,
                     size_t out_sz);

/*
 * The money dialog's one line of text — DLOG 1008 shows an amount with a
 * lead-in that depends on who is talking about whose money:
 *
 *   NOV_PAY_MISSION   "-The pay for having completed this mission is N"
 *   NOV_PAY_OFFER     STR# 2002 189 "I'll pay you" + " N"
 *   NOV_PAY_DEMAND    189/188: "Pay me N" from a ship with a target,
 *                     "Pay us N" when nothing specific is asking — the
 *                     collective voice of a planet demanding tribute
 *
 * followed by "credit" or "credits": the PE pluralises on amount < 2,
 * so 0 credits, 1 credit, 2 credits.
 *
 * `pay_us` matters only for DEMAND and mirrors the PE's test of the
 * player's target field being -1.
 *
 * PE: FUN_004826a0 — match, the wording; the dialog shell around it is
 * FUN_00482280 (DLOG 1008, PICT 8514).
 */
typedef enum nov_pay_mode {
    NOV_PAY_MISSION = 0,
    NOV_PAY_OFFER = 1,
    NOV_PAY_DEMAND = 2
} nov_pay_mode;

int nov_hail_pay_line(char *out,
                      size_t out_sz,
                      nov_pay_mode mode,
                      long amount,
                      int pay_us);

#ifdef __cplusplus
}
#endif

#endif /* NOV_HAIL_H */
