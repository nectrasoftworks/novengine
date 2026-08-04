#ifndef NOV_DESC_EXPAND_H
#define NOV_DESC_EXPAND_H

#include "nov_bits.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Description token expansion:
 *   - Mission tokens: <DST> <RST> <DSY> <RSY> <CT> <CQ> <PAY> <PN> …
 *   - Mutable dual-strings: {bN "yes" "no"}, {!bN …}, {G "m" "f"}, {P "paid" "unpaid"}
 * Unknown tokens / braces left intact only when parse fails.
 * Output always NUL-terminated.
 *
 * On the PE side the two halves are separate: FUN_004444f0 builds each
 * token's value from live state and feeds it to the substitution
 * primitive FUN_00445d70; the brace grammar is Bible-documented and its
 * handler is not located (see nov_desc_expand.c).
 */
typedef struct nov_desc_ctx {
    const char *player_name;     /* <PN> <PNN> default */
    const char *player_nick;     /* <PNN>; falls back to player_name */
    const char *ship_name;       /* <PSN> */
    const char *ship_type;       /* <PST> */
    const char *dest_system;     /* <DSY> */
    const char *dest_stellar;    /* <DST> */
    const char *return_system;   /* <RSY> */
    const char *return_stellar;  /* <RST> */
    const char *cargo_type;      /* <CT> */
    int         cargo_qty;       /* <CQ> */
    int         pay;             /* <PAY> absolute */
    const char *rank_long;       /* <PRK> default "captain" */
    const char *rank_short;      /* <SRK> */
    /*
     * <DL>, the mission deadline, already formatted the way the rest of
     * the game writes a date. 69 CE briefings say "by <DL>"; without it
     * they say that literally.
     */
    const char *deadline;
    /*
     * <SN>, the special ship's name — the one the mission rolled from
     * its ShipNameID at accept. 43 CE descs use it.
     */
    const char *special_ship;
    /*
     * <PRKnnn> / <SRKnnn>: the same as <PRK>/<SRK> but restricted to
     * ranks of government nnn. NULL leaves the tag reading as the
     * unrestricted one, which is what the PE falls back to when the
     * player holds no rank with that government.
     */
    const char *(*rank_for_govt)(void *user, int govt_id, int shortname);
    void *rank_user;
    /* Dual-string mutables (Bible dësc). bits NULL → all bN false. */
    const nov_bits *bits;
    int gender; /* 1 male (default), 0 female — {G} */
    int paid;   /* 1 registered (default) — {P} */
} nov_desc_ctx;

void nov_desc_ctx_defaults(nov_desc_ctx *ctx);

/* Expand into out[out_sz]. Returns NOV_OK. */
int nov_desc_expand(char *out,
                    size_t out_sz,
                    const char *src,
                    const nov_desc_ctx *ctx);

#ifdef __cplusplus
}
#endif

#endif /* NOV_DESC_EXPAND_H */
