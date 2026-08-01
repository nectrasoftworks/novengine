#include "nov_pemap.h"

/*
 * PE: FUN_00468af0 — subset, the per-stellar test.
 */
int nov_pe_stellar_is_port(const nov_spob *sp)
{
    if (sp == NULL) {
        return 0;
    }
    if ((sp->flags1 & NOV_SPOB_UNINHABITED) != 0u) {
        return 0;
    }
    if ((sp->flags2 & (NOV_SPOB2_HYPERGATE | NOV_SPOB2_WORMHOLE)) != 0u) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_00468af0 [HasLandableStellar] — match.
 */
int nov_pe_syst_has_landable(const nov_spob *const *stellars, int count)
{
    int i;
    int n = count;

    if (stellars == NULL) {
        return 0;
    }
    if (n > NOV_PE_MAP_LANDABLE_SLOTS) {
        n = NOV_PE_MAP_LANDABLE_SLOTS;
    }
    for (i = 0; i < n; i++) {
        if (nov_pe_stellar_is_port(stellars[i])) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: FUN_0046b9b0 [SystGroupLeader] — match.
 */
nov_i16 nov_pe_syst_group_leader(nov_i16 syst_id, nov_i16 leader)
{
    if (syst_id == -1) {
        return -1;
    }
    if (leader != -1) {
        return leader;
    }
    return syst_id;
}

/*
 * DITL 2000 items behind the six map buttons, by ordinal.
 *
 * PE: FUN_0049eef0 — subset, its six GetDialogItem calls in order.
 */
const int nov_pe_map_button_item[NOV_PE_MAP_BUTTONS] = { 1, 4, 5, 8, 9, 10 };

/*
 * Ordinals the PE guards with an enable flag; the rest are always live.
 *
 * PE: FUN_0049eef0 — subset, which of its six tests carry a flag.
 */
static int button_is_gated(int ordinal)
{
    return (ordinal >= 1 && ordinal <= 3);
}

/*
 * PE: FUN_0049eef0 [MapButtonsHitTest] — subset, the hit test.
 */
int nov_pe_map_button_hit(const nov_ditl *d,
                          const int enabled[NOV_PE_MAP_BUTTONS],
                          int x,
                          int y)
{
    int i;
    int hit = -1;

    if (d == NULL) {
        return -1;
    }
    for (i = 0; i < NOV_PE_MAP_BUTTONS; i++) {
        int item = nov_pe_map_button_item[i] - 1; /* DITL items are 1-based */
        const nov_ditl_item *r;

        if (item < 0 || item >= d->count) {
            continue;
        }
        if (button_is_gated(i) && (enabled == NULL || !enabled[i])) {
            continue;
        }
        r = &d->items[item];
        if (x >= r->left && x < r->right && y >= r->top && y < r->bottom) {
            hit = i; /* later items overwrite earlier ones, as the PE does */
        }
    }
    return hit;
}

/*
 * The star map palette, in the order FUN_004ad7c0 lays it out from
 * DAT_00733b2c. Each entry is six bytes: red, green, blue.
 *
 * PE: FUN_004ad7c0 — match, its thirteen slots.
 */
const nov_pe_rgb nov_pe_map_color[NOV_PE_MAP_COLORS] = {
    { 0x0000, 0x2200, 0x0000 }, /* 0  0x733b2c  darkest green */
    { 0x0000, 0xffff, 0x0000 }, /* 1  0x733b32  full green */
    { 0x0000, 0x9900, 0x0000 }, /* 2  0x733b38 */
    { 0x0000, 0x6666, 0x0000 }, /* 3  0x733b3e */
    { 0xffff, 0xffff, 0xffff }, /* 4  0x733b44  white */
    { 0x0000, 0x0000, 0x0000 }, /* 5  0x733b4a  NOT written here */
    { 0xc000, 0xc000, 0xc000 }, /* 6  0x733b50  light grey: no landable */
    { 0x8000, 0x8000, 0x8000 }, /* 7  0x733b56 */
    { 0x4000, 0x4000, 0x4000 }, /* 8  0x733b5c */
    { 20000, 20000, 20000 },    /* 9  0x733b62  (0x4e20) */
    { 4000, 4000, 4000 },       /* 10 0x733b68  (0x0fa0) */
    { 0x0000, 0x0000, 0x428f }, /* 11 0x733b6e  dark blue */
    { 0x0000, 0x0000, 0x0000 }  /* 12 0x733b74  black */
};

/*
 * PE: FUN_004ad7c0 — subset, narrowed to 8 bits per channel.
 */
int nov_pe_map_color_rgb8(int i,
                          unsigned char *r,
                          unsigned char *g,
                          unsigned char *b)
{
    if (i < 0 || i >= NOV_PE_MAP_COLORS || i == NOV_PE_MAP_COLOR_UNSET) {
        return 0;
    }
    if (r != NULL) {
        *r = (unsigned char)(nov_pe_map_color[i].r >> 8);
    }
    if (g != NULL) {
        *g = (unsigned char)(nov_pe_map_color[i].g >> 8);
    }
    if (b != NULL) {
        *b = (unsigned char)(nov_pe_map_color[i].b >> 8);
    }
    return 1;
}

/*
 * The Flags1 bit each service sits behind. The PE writes this as three
 * `if (arg == n) bits = k;` in a row rather than a shift, which is why
 * it is a table here and not arithmetic.
 *
 * PE: FUN_004682d0 — subset, its service-to-flag mapping.
 */
static unsigned int service_flag(nov_pe_service s)
{
    switch (s) {
    case NOV_PE_SERVICE_TRADING:
        return NOV_SPOB_COMMODITY;
    case NOV_PE_SERVICE_OUTFITTING:
        return NOV_SPOB_OUTFIT;
    case NOV_PE_SERVICE_SHIPYARD:
        return NOV_SPOB_SHIPYARD;
    default:
        return 0u;
    }
}

/*
 * PE: FUN_004682d0 — match.
 */
int nov_pe_syst_has_service(const nov_spob *const *stellars,
                            const int *destroyed,
                            int count,
                            nov_pe_service service)
{
    unsigned int want = service_flag(service);
    int i;

    if (stellars == NULL || want == 0u) {
        return 0;
    }
    if (count > NOV_SYST_MAX_STELLARS) {
        count = NOV_SYST_MAX_STELLARS;
    }
    for (i = 0; i < count; i++) {
        const nov_spob *sp = stellars[i];

        if (sp == NULL) {
            continue;
        }
        if (!nov_spob_is_port_state(sp, destroyed ? destroyed[i] : 0)) {
            continue;
        }
        if ((sp->flags1 & want) != 0u) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: FUN_00468210 — match.
 */
int nov_pe_syst_trades(const nov_spob *const *stellars,
                       const int *destroyed,
                       int count,
                       int commodity,
                       int (*trades)(const nov_spob *sp, int commodity))
{
    int i;

    if (stellars == NULL) {
        return 0;
    }
    if (count > NOV_SYST_MAX_STELLARS) {
        count = NOV_SYST_MAX_STELLARS;
    }
    for (i = 0; i < count; i++) {
        const nov_spob *sp = stellars[i];

        if (sp == NULL) {
            continue;
        }
        if (!nov_spob_is_port_state(sp, destroyed ? destroyed[i] : 0)) {
            continue;
        }
        /* The exchange bit gates the trade-level test, not the reverse. */
        if ((sp->flags1 & NOV_SPOB_COMMODITY) == 0u) {
            continue;
        }
        if (trades == NULL || trades(sp, commodity)) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: FUN_004aa980 [MapCollectMissionSystems] — match.
 *
 * Two markers can come out of one slot: the destination (or return)
 * system, and separately the mission's ship system when Flags 0x0200 is
 * set. Flags 0x0002 suppresses both.
 */
int nov_pe_map_mission_systems(const nov_pe_misn_slot *slots,
                               int n,
                               int (*spob_syst)(void *ctx, int spob_id),
                               void *ctx,
                               int *out,
                               int max)
{
    int i;
    int count = 0;

    if (slots == NULL || out == NULL || spob_syst == NULL || max <= 0) {
        return 0;
    }
    for (i = 0; i < n && count < max; i++) {
        const nov_pe_misn_slot *m = &slots[i];
        int syst = -1;

        if (!m->active) {
            continue;
        }
        if (m->dest_spob >= 0) {
            syst = spob_syst(ctx, m->dest_spob);
        }
        /*
         * Assignment, not a second append: the return leg replaces the
         * destination marker.
         */
        if (m->ret_spob >= 0 && m->ret_spob != m->dest_spob && m->ret_active) {
            int r = spob_syst(ctx, m->ret_spob);

            if (r != -1) {
                syst = r;
            }
        }
        if (syst != -1 &&
            (m->flags & NOV_PE_MISN_FLAG_HIDE_ON_MAP) == 0u) {
            out[count++] = syst;
        }
        if (count >= max) {
            break;
        }
        if ((m->flags & NOV_PE_MISN_FLAG_MARK_SHIP_SYST) != 0u &&
            (m->flags & NOV_PE_MISN_FLAG_HIDE_ON_MAP) == 0u &&
            m->ship_count > 0 && m->ship_syst >= 0) {
            out[count++] = m->ship_syst;
        }
    }
    return count;
}
