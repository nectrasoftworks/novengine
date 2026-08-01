#ifndef NOV_CICN_H
#define NOV_CICN_H

#include "nov_pict.h"
#include "nov_store.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * cicn (Mac colour icon) decoder.
 *
 * The PE decodes exactly two resource families through cicn: the map
 * decorations (15000+) and the targeting brackets — cicn 10000–10007 are
 * the four stellar-bracket corners × two colours, 10008–10023 the four
 * ship-bracket corners × four (attacking red, other yellow, your own
 * green, disabled grey), loaded at 004ad960 and drawn by 0042ede0.
 *
 * Layout on disk (Inside Macintosh "Color Icons"): a PixMap, two BitMaps
 * (mask and 1-bit fallback), a placeholder handle, then mask bits, the
 * 1-bit bits, a colour table, and the indexed pixel data. The mask
 * becomes the alpha channel.
 *
 * PE: FUN_004d2bd0 [cicn decode] — match.
 */
int nov_cicn_decode(nov_image *img, const nov_u8 *data, size_t size);

/* Load + decode cicn resource `id`. PE: FUN_004bbb80 — match. */
int nov_cicn_load(nov_image *img, const nov_store *store, nov_i16 id);

#ifdef __cplusplus
}
#endif

#endif /* NOV_CICN_H */
