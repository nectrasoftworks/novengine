#include "nov_trade.h"

#include "nov_spob.h"

static const int k_base[NOV_CARGO_TYPES] = {75, 350, 750, 900, 200, 550};

static const char *k_names[NOV_CARGO_TYPES] = {
    "Food", "Industrial", "Medical Supplies",
    "Luxury Goods", "Metal", "Equipment"
};

static const char *k_abbr[NOV_CARGO_TYPES] = {
    "Food", "IndGds", "MedGds", "LuxGds", "Metal", "Equpt"
};

/* PE mult default 1.25 (double 0x3ff40000 in FUN_0048c730). */
static const float k_mult = 1.25f;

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

int nov_trade_base_price(int cargo_type)
{
    if (cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return 0;
    }
    return k_base[cargo_type];
}

int nov_trade_unit_price(const nov_spob *spob, int cargo_type)
{
    int lvl;
    int base;
    float p;
    int ip;

    lvl = nov_trade_level(spob, cargo_type);
    if (lvl == 0) {
        return 0;
    }
    base = nov_trade_base_price(cargo_type);
    if (lvl == 1) {
        p = (float)base / k_mult;
    } else if (lvl == 4) {
        p = (float)base * k_mult;
    } else {
        p = (float)base;
    }
    ip = (int)(p + 0.5f);
    if (ip < 5) {
        ip = 5;
    }
    return ip;
}

const char *nov_trade_name(int cargo_type)
{
    if (cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return "?";
    }
    return k_names[cargo_type];
}

const char *nov_trade_abbrev(int cargo_type)
{
    if (cargo_type < 0 || cargo_type >= NOV_CARGO_TYPES) {
        return "?";
    }
    return k_abbr[cargo_type];
}
