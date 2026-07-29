#ifndef NOV_DESC_EXPAND_H
#define NOV_DESC_EXPAND_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Mission description token expansion (Nova Bible + PE FUN_004444f0 path).
 * Replaces <DST> <RST> <DSY> <RSY> <CT> <CQ> <PAY> <PN> <PNN> <PSN> <PST> etc.
 * Unknown tokens left intact. Output always NUL-terminated.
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
