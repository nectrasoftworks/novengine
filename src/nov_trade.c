#include "nov_trade.h"

#include "nov_spob.h"

#include <stdio.h>

static const int k_base[NOV_CARGO_TYPES] = {75, 350, 750, 900, 200, 550};

static const char *k_names[NOV_CARGO_TYPES] = {
    "Food", "Industrial", "Medical Supplies",
    "Luxury Goods", "Metal", "Equipment"
};

static const char *k_abbr[NOV_CARGO_TYPES] = {
    "Food", "IndGds", "MedGds", "LuxGds", "Metal", "Equpt"
};

/*
 * Does this stellar actually trade? A commodity exchange with nothing
 * priced is not one.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — close, PE gates the button on
 * spöb Flags 0x0002 alone (0049fe10) and lets the dialog show six empty
 * rows; we also require a priced commodity.
 */
int nov_spob_has_trade(const nov_spob *s)
{
    int t;
    if (s == NULL || (s->flags1 & NOV_SPOB_COMMODITY) == 0u) {
        return 0;
    }
    for (t = 0; t < NOV_CARGO_TYPES; t++) {
        if (nov_trade_level(s, t) != 0) {
            return 1;
        }
    }
    return 0;
}

/*
 * Price level for one commodity: 0 none, 1 low, 2 medium, 4 high, read
 * out of the spöb Flags nibbles.
 *
 * PE: FUN_00469d30 [TradeLevel] — match.
 */
int nov_trade_level(const nov_spob *spob, int cargo_type)
{
    nov_u32 f;
    if (spob == NULL || cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return 0;
    }
    f = spob->flags1;
    /* Exact bit tests from PE FUN_00469d30. */
    switch (cargo_type) {
    case 0:
        if ((f & 0x10000000u) != 0u) {
            return 1;
        }
        if ((f & 0x20000000u) != 0u) {
            return 2;
        }
        if ((f & 0x40000000u) != 0u) {
            return 4;
        }
        break;
    case 1:
        if ((f & 0x01000000u) != 0u) {
            return 1;
        }
        if ((f & 0x02000000u) != 0u) {
            return 2;
        }
        if ((f & 0x04000000u) != 0u) {
            return 4;
        }
        break;
    case 2:
        if ((f & 0x00100000u) != 0u) {
            return 1;
        }
        if ((f & 0x00200000u) != 0u) {
            return 2;
        }
        if ((f & 0x00400000u) != 0u) {
            return 4;
        }
        break;
    case 3:
        if ((f & 0x00010000u) != 0u) {
            return 1;
        }
        if ((f & 0x00020000u) != 0u) {
            return 2;
        }
        if ((f & 0x00040000u) != 0u) {
            return 4;
        }
        break;
    case 4:
        if ((f & 0x00001000u) != 0u) {
            return 1;
        }
        if ((f & 0x00002000u) != 0u) {
            return 2;
        }
        if ((f & 0x00004000u) != 0u) {
            return 4;
        }
        break;
    case 5:
        if ((f & 0x00000100u) != 0u) {
            return 1;
        }
        if ((f & 0x00000200u) != 0u) {
            return 2;
        }
        if ((f & 0x00000400u) != 0u) {
            return 4;
        }
        break;
    default:
        break;
    }
    return 0;
}

/*
 * Base price before the spread.
 *
 * PE: none — PE reads the six figures from STR# 4004 at run time; these
 * are the CE values compiled in.
 */
int nov_trade_base_price(int cargo_type)
{
    if (cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return 0;
    }
    return k_base[cargo_type];
}

/*
 * The spread: 1.25 normally, 1.10 for a criminal, 1.50 where the player
 * has dominated the stellar.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its preamble.
 */
float nov_trade_mult(int legal_record, int wide_spread)
{
    /* PE order: wide-spread flag wins, then criminal record, else default. */
    if (wide_spread) {
        return NOV_TRADE_MULT_WIDE;
    }
    if (legal_record < 0) {
        return NOV_TRADE_MULT_CRIMINAL;
    }
    return NOV_TRADE_MULT_DEFAULT;
}

/*
 * Unit price at this stellar: base ÷ spread, base, or base × spread,
 * with a five-credit floor. The float quotient is TRUNCATED — the PE's
 * float-to-int casts are x87 truncation, so 200 ÷ 1.1 is 181, not 182.
 * The criminal narrowing only exists on governed stellars: the PE reads
 * the record gated on the stellar's govt (spöb+0xa != -1), so an
 * independent port keeps the full 1.25 spread whatever your record.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — match, its price-table build;
 * the crön price adjustments PE applies on top are not ported.
 */
int nov_trade_unit_price_mult(const nov_spob *spob,
                             int cargo_type,
                             int legal_record,
                             int wide_spread)
{
    int lvl;
    int base;
    float mult;
    float p;
    int ip;

    lvl = nov_trade_level(spob, cargo_type);
    if (lvl == 0) {
        return 0;
    }
    base = nov_trade_base_price(cargo_type);
    if (spob != NULL && spob->government == -1) {
        legal_record = 0;
    }
    mult = nov_trade_mult(legal_record, wide_spread);
    if (lvl == 1) {
        p = (float)base / mult;
    } else if (lvl == 4) {
        p = (float)base * mult;
    } else {
        p = (float)base;
    }
    ip = (int)p; /* PE truncation, not rounding */
    if (ip < 5) {
        ip = 5; /* PE floor */
    }
    return ip;
}

/*
 * Unit price with a clean record and the ordinary spread.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — subset, see
 * nov_trade_unit_price_mult.
 */
int nov_trade_unit_price(const nov_spob *spob, int cargo_type)
{
    return nov_trade_unit_price_mult(spob, cargo_type, 0, 0);
}

/*
 * How much one Buy or Sell click moves, clamped by what is affordable
 * and what fits.
 *
 * PE: FUN_0048c730 [TradeCenterDialog] — close, its items 0xd / 0xe;
 * PE's modifier opens an amount dialog rather than lifting the ten-unit
 * cap in place.
 */
int nov_trade_click_qty(int affordable, int space_or_held, int modifier_held)
{
    int n;
    if (affordable < 0) {
        affordable = 0;
    }
    if (space_or_held < 0) {
        space_or_held = 0;
    }
    n = affordable < space_or_held ? affordable : space_or_held;
    if (!modifier_held && n > 10) {
        n = 10; /* PE default click moves ten units */
    }
    if (n > 32000) {
        n = 32000; /* PE clamp before the amount dialog */
    }
    return n;
}

/*
 * PE: FUN_0049e8e0 [TradeQuantityPrompt] — match; see nov_trade.h.
 */
int nov_trade_prompt_filter(const char *text,
                            int max,
                            char *refill,
                            size_t refill_sz)
{
    size_t i;
    size_t n = 0;
    int clean = 1;
    long v;

    if (refill != NULL && refill_sz > 0) {
        refill[0] = '\0';
    }
    if (text == NULL || text[0] == '\0') {
        /* PE: beep and clear the field (its refill is the empty string). */
        return -1;
    }
    /*
     * The digit strip: any character outside '0'..'9' marks the entry
     * dirty; the digits it did contain become the refill.
     */
    v = 0;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            clean = 0;
            continue;
        }
        if (refill != NULL && n + 1 < refill_sz) {
            refill[n++] = text[i];
        }
        /* Saturate rather than wrap; the PE's overflow lands in the
         * negative branch below either way. */
        if (v <= 320000L) {
            v = v * 10 + (text[i] - '0');
        }
    }
    if (refill != NULL && n < refill_sz) {
        refill[n] = '\0';
    }
    if (!clean) {
        return -1;
    }
    if (v < 0) {
        if (refill != NULL && refill_sz > 1) {
            refill[0] = '0';
            refill[1] = '\0';
        }
        return -1;
    }
    if (v > (long)max) {
        if (refill != NULL) {
            snprintf(refill, refill_sz, "%d", max > 0 ? max : 0);
        }
        return -1;
    }
    return (int)v;
}

/*
 * Full commodity name.
 *
 * PE: none — PE reads STR# 4000 at run time; these are the CE strings
 * compiled in.
 */
const char *nov_trade_name(int cargo_type)
{
    if (cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return "?";
    }
    return k_names[cargo_type];
}

/*
 * Short commodity name for the trade rows.
 *
 * PE: none — PE reads STR# 4002 at run time; these are the CE strings
 * compiled in.
 */
const char *nov_trade_abbrev(int cargo_type)
{
    if (cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return "?";
    }
    return k_abbr[cargo_type];
}
