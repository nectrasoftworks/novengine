#include "nov_spob.h"

#include "nov_endian.h"

#include <stdio.h>
#include <string.h>

/*
 * spöb binary, big-endian. Offsets and clamps come from the PE resource
 * loader FUN_004bd3c0, which copies the whole 0x45e-byte record into its
 * runtime table; the Bible's spöb section names each field.
 *
 * disk    runtime  field
 * 0x000   +0x04    XPos
 * 0x002   +0x06    YPos
 * 0x004   +0x0e    Type            live graphic, 0..255
 * 0x006   +0x30    Flags1 (u32)
 * 0x00a   +0x46a   Tribute         < 1 -> TechLevel * 1000
 * 0x00c   +0x12    TechLevel       clamped to >= 0 (after Tribute)
 * 0x00e   —        SpecialTech1..3 (0x00e/0x010/0x012)
 * 0x014   +0x0a    Govt            < 0x80 -> -1
 * 0x016   +0x0c    MinStatus
 * 0x018   +0x26    CustPicID
 * 0x01a   +0x28    CustSndID
 * 0x01c   +0x464   DefenseDude     < 0x80 -> -1
 * 0x01e   +0x468   DefCount
 * 0x020   +0x34    Flags2 (u16)
 * 0x022   +0x470   AnimDelay       ticks between frames
 * 0x024   +0x472   Frame0Bias      > 1 extends frame 0
 * 0x026   +0x47e   HyperLink1..8   each < 0x80 -> -1
 * 0x036   +0x68    OnDominate      255-byte control-bit string
 * 0x135   +0x167   OnRelease       255-byte control-bit string
 * 0x234   +0x38    Fee
 * 0x238   +0x46c   Gravity
 * 0x23a   +0x2c    Weapon          < 0x80 -> -1
 * 0x23c   +0x40    Strength        <= 0 means invincible
 * 0x240   +0x10    DeadType        outside 0..255 -> Type
 * 0x242   +0x47a   DeadTime
 * 0x244   +0x46e   ExplodType      < 0 -> -1
 * 0x246   +0x266   OnDestroy
 * 0x345   +0x365   OnRegen
 * 0x444   —        SpecialTech4..8 (0x444/6/8/a/c)
 *
 * The PE rebases Govt / DefenseDude / Weapon / HyperLink by -0x80 because
 * its runtime tables are 0-based. Ours are indexed by the raw 128-based
 * resource id, so we keep the raw value and only apply the "< 0x80 means
 * unset" half of the same test.
 */

/*
 * PE: FUN_004bd3c0 — subset, the spöb block of the master resource loader;
 * only the fields the engine reads.
 */
int nov_spob_parse(nov_spob *out,
                   nov_i16 id,
                   const char *name,
                   const nov_u8 *data,
                   size_t size)
{
    int i;

    if (out == NULL || data == NULL) {
        return NOV_ERR_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (size < 24u) {
        return NOV_ERR_FORMAT;
    }

    out->id = id;
    out->x_pos = nov_read_be16s(data + 0);
    out->y_pos = nov_read_be16s(data + 2);
    out->graphics = nov_read_be16s(data + 4);
    out->flags1 = nov_read_be32(data + 6);
    out->tech_level = nov_read_be16s(data + 12);
    /*
     * Bible: "Tribute -1 or 0: default amount (1000 credits x Tech Level)".
     * The PE expands it at load, off the *unclamped* tech level, and only
     * then clamps a negative tech level to zero — so a negative tech level
     * leaves a negative tribute, which is what the original does.
     */
    out->tribute = nov_read_be16s(data + 10);
    if (out->tribute < 1) {
        out->tribute = (nov_i16)(out->tech_level * 1000);
    }
    if (out->tech_level < 0) {
        out->tech_level = 0;
    }
    for (i = 0; i < 3; i++) {
        out->special_tech[i] = nov_read_be16s(data + 14 + (size_t)i * 2u);
    }
    out->government = nov_read_be16s(data + 20);
    /* PE: any Govt below 0x80 is "independent", not government id 0. */
    if (out->government < 128) {
        out->government = -1;
    }
    out->min_status = nov_read_be16s(data + 22);
    out->cust_pic_id = 0;
    out->flags2 = 0;
    if (size >= 26u) {
        out->cust_pic_id = nov_read_be16s(data + 24);
    }
    out->cust_snd_id = 0;
    if (size >= 28u) {
        out->cust_snd_id = nov_read_be16s(data + 26);
    }
    out->defense_dude = -1;
    out->def_count = 0;
    if (size >= 32u) {
        nov_i16 dd = nov_read_be16s(data + 28);

        out->defense_dude = (dd < 128) ? (nov_i16)-1 : dd;
        out->def_count = nov_read_be16s(data + 30);
    }
    out->anim_delay = 0;
    out->frame0_bias = 0;
    if (size >= 38u) {
        out->anim_delay = nov_read_be16s(data + 0x22);
        out->frame0_bias = nov_read_be16s(data + 0x24);
    }
    {
        int k;

        for (k = 0; k < 8; k++) {
            out->hyper_links[k] = -1;
        }
    }
    if (size >= 54u) {
        int k;

        for (k = 0; k < 8; k++) {
            nov_i16 v = nov_read_be16s(data + 38 + (size_t)k * 2u);

            out->hyper_links[k] = (v >= 128) ? v : (nov_i16)-1;
        }
    }
    out->dead_type = out->graphics;
    out->explod_type = -1;
    out->gravity = 0;
    out->weapon = -1;
    if (size >= 0x23cu) {
        nov_i16 w;

        out->gravity = nov_read_be16s(data + 0x238);
        w = nov_read_be16s(data + 0x23a);
        out->weapon = (w < 128) ? (nov_i16)-1 : w;
    }
    if (size >= 0x246u) {
        out->strength = (nov_i32)nov_read_be32(data + 0x23c);
        /*
         * Bible DeadType: "-1: don't display different graphic type when
         * destroyed; 0-255: display this stellar graphic". The PE stores
         * the field then replaces anything outside 0..255 with Type, so
         * "no change" and "out of range" are the same code path.
         */
        out->dead_type = nov_read_be16s(data + 0x240);
        if (out->dead_type < 0 || out->dead_type > 255) {
            out->dead_type = out->graphics;
        }
        out->dead_time = nov_read_be16s(data + 0x242);
        out->explod_type = nov_read_be16s(data + 0x244);
        /* PE clamps a negative explosion type to -1 (no explosion). */
        if (out->explod_type < 0) {
            out->explod_type = -1;
        }
    }
    if (size >= 0x445u) {
        size_t k;

        for (k = 0; k + 1 < sizeof(out->on_destroy) && data[0x246 + k]; k++) {
            out->on_destroy[k] = (char)data[0x246 + k];
        }
        out->on_destroy[k] = '\0';
        for (k = 0; k + 1 < sizeof(out->on_regen) && data[0x345 + k]; k++) {
            out->on_regen[k] = (char)data[0x345 + k];
        }
        out->on_regen[k] = '\0';
    }
    if (size >= 0x234u) {
        size_t k;

        for (k = 0; k + 1 < sizeof(out->on_dominate) && data[0x36 + k]; k++) {
            out->on_dominate[k] = (char)data[0x36 + k];
        }
        out->on_dominate[k] = '\0';
        for (k = 0; k + 1 < sizeof(out->on_release) && data[0x135 + k]; k++) {
            out->on_release[k] = (char)data[0x135 + k];
        }
        out->on_release[k] = '\0';
    }
    /*
     * SpecialTech4-8 live past OnRegen rather than beside SpecialTech1-3;
     * the PE loader gathers all eight into one runtime array.
     */
    for (i = 3; i < NOV_SPOB_MAX_SPECIAL_TECH; i++) {
        out->special_tech[i] = 0;
    }
    if (size >= 0x44eu) {
        for (i = 3; i < NOV_SPOB_MAX_SPECIAL_TECH; i++) {
            out->special_tech[i] =
                nov_read_be16s(data + 0x444 + (size_t)(i - 3) * 2u);
        }
    }
    /* PE loader: mem+0x38 ← disk +0x234 landing/docking fee (i32). */
    out->land_fee = 0;
    if (size >= 0x238u) {
        out->land_fee = (nov_i32)nov_read_be32(data + 0x234);
        if (out->land_fee < 0) {
            out->land_fee = 0;
        }
    }
    if (size >= 34u) {
        out->flags2 = nov_read_be16(data + 32);
    }

    if (name != NULL) {
        snprintf(out->name, sizeof(out->name), "%s", name);
    } else {
        snprintf(out->name, sizeof(out->name), "spob %d", (int)id);
    }
    return NOV_OK;
}

/*
 * Total ships in the stellar's defence fleet (Bible DefCount).
 *
 * PE: FUN_004bd3c0 — subset, the DefCount wave decode the loader applies.
 */
nov_i16 nov_spob_def_fleet(const nov_spob *s)
{
    nov_i16 n;

    if (s == NULL) {
        return 0;
    }
    n = s->def_count;
    if (n < 1001) {
        return n;
    }
    if (n < 10001) {
        return (nov_i16)(n / 10 - 100);
    }
    return (nov_i16)(n / 10 - 1000);
}

/*
 * Ships launched per wave.
 *
 * PE: Bible spöb DefCount — match.
 */
nov_i16 nov_spob_def_wave(const nov_spob *s)
{
    if (s == NULL) {
        return 0;
    }
    /* Below 1001 there are no waves: the whole fleet scrambles at once. */
    if (s->def_count < 1001) {
        return nov_spob_def_fleet(s);
    }
    return (nov_i16)(s->def_count % 10);
}

/*
 * PE: Bible spöb Flags2 0x1000 — match.
 */
int nov_spob_is_hypergate(const nov_spob *s)
{
    return s != NULL && (s->flags2 & NOV_SPOB2_HYPERGATE) != 0u;
}

/*
 * PE: Bible spöb Flags2 0x2000 — match.
 */
int nov_spob_is_wormhole(const nov_spob *s)
{
    return s != NULL && (s->flags2 & NOV_SPOB2_WORMHOLE) != 0u;
}

/*
 * PE: Bible spöb Flags2 0x3000 — match.
 */
int nov_spob_is_transit(const nov_spob *s)
{
    return nov_spob_is_hypergate(s) || nov_spob_is_wormhole(s);
}

/*
 * PE: FUN_0046e3f0 — match.
 *
 * The state test is an equality, not a one-way veto: the PE lands you
 * when `destroyed` EQUALS the Flags1 0x0080 bit. Both halves matter.
 *
 *   ordinary stellar, intact      → land
 *   ordinary stellar, destroyed   → no. You blew up the spaceport.
 *   land-if-dead, intact          → no (the Bible's stated case)
 *   land-if-dead, destroyed       → land
 *
 * The second row is the one easily missed. Reading Flags1 0x0080 as
 * "requires destruction" and stopping there leaves every ordinary planet
 * landable after you have shot it to pieces.
 */
int nov_spob_can_land_state(const nov_spob *s, int destroyed)
{
    int wants_dead;

    if (s == NULL) {
        return 0;
    }
    /*
     * These two tests are the WHOLE of FUN_0046e3f0. It has no
     * uninhabited term and no transit term:
     *
     *   if ((spob[0x30] & 1) != 0 &&
     *       ((IsDestroyed(spob) && (spob[0x30] & 0x80) != 0) ||
     *        (!IsDestroyed(spob) && (spob[0x30] & 0x80) == 0))) return 1;
     *
     * Routing through nov_spob_can_land added both, which made an
     * uninhabited stellar that sets CanLand unlandable here and landable
     * there. Every PE caller that wants the uninhabited filter applies it
     * itself — TryLandOrDock (00457b8d) notably does not.
     */
    if ((s->flags1 & NOV_SPOB_CAN_LAND) == 0u) {
        return 0;
    }
    wants_dead = ((s->flags1 & NOV_SPOB_LAND_IF_DEAD) != 0u);
    if (!destroyed != !wants_dead) {
        return 0;
    }
    return 1;
}

/*
 * PE: FUN_0046e440 — match: nov_spob_can_land_state, and then not a
 * hypergate or wormhole. This is the test the star map's legal-status
 * panel counts domination with (FUN_00468d90), so a gate you hold does
 * not make you a Military Governor.
 */
int nov_spob_is_port_state(const nov_spob *s, int destroyed)
{
    if (!nov_spob_can_land_state(s, destroyed)) {
        return 0;
    }
    return ((s->flags2 & (NOV_SPOB2_HYPERGATE | NOV_SPOB2_WORMHOLE)) == 0u)
               ? 1
               : 0;
}

/*
 * Can the player land here, treating the stellar as intact and
 * excluding uninhabited rocks and transit bodies?
 *
 * The two extra tests are OURS, not the PE's — FUN_0046e3f0 has
 * neither, and TryLandOrDock does not add them. They are kept here
 * because most of our callers are the ones that in the PE apply the
 * uninhabited filter explicitly beside the CanLand call; the star map's
 * port list is the exception and is tracked as #115.
 *
 * PE: none — nov_spob_can_land_state is the port of FUN_0046e3f0.
 */
int nov_spob_can_land(const nov_spob *s)
{
    if (s == NULL) {
        return 0;
    }
    /* Transit bodies use separate handlers (flags2). */
    if (nov_spob_is_transit(s)) {
        return 0;
    }
    if ((s->flags1 & NOV_SPOB_CAN_LAND) == 0u) {
        return 0;
    }
    /* PE: uninhabited rejects normal landing / refuel. */
    if ((s->flags1 & NOV_SPOB_UNINHABITED) != 0u) {
        return 0;
    }
    return 1;
}

/*
 * PE: Bible spöb TechLevel / SpecialTech — match.
 */
int nov_spob_offers_tech(const nov_spob *s, nov_i16 tech_level)
{
    int i;
    if (s == NULL) {
        return 0;
    }
    if (tech_level <= s->tech_level) {
        return 1;
    }
    for (i = 0; i < NOV_SPOB_MAX_SPECIAL_TECH; i++) {
        if (s->special_tech[i] > 0 && s->special_tech[i] == tech_level) {
            return 1;
        }
    }
    return 0;
}

/*
 * PE: Bible spöb Flags1 0x0004 — match.
 */
int nov_spob_has_outfit(const nov_spob *s)
{
    return s != NULL && (s->flags1 & NOV_SPOB_OUTFIT) != 0u;
}

/*
 * PE: Bible spöb Flags1 0x0008 — match.
 */
int nov_spob_has_shipyard(const nov_spob *s)
{
    return s != NULL && (s->flags1 & NOV_SPOB_SHIPYARD) != 0u;
}

/*
 * PE: Bible spöb Flags1 0x0040 — match.
 */
int nov_spob_has_bar(const nov_spob *s)
{
    return s != NULL && (s->flags1 & NOV_SPOB_BAR) != 0u;
}

/*
 * PE: Bible dësc landing IDs — match.
 */
nov_i16 nov_spob_landing_desc_id(nov_i16 spob_id)
{
    return spob_id;
}

/*
 * PE: Bible dësc bar IDs — match.
 */
nov_i16 nov_spob_bar_desc_id(nov_i16 spob_id)
{
    /* PE: 10000 + 0-based spob index (id - 128). */
    return (nov_i16)(10000 + ((int)spob_id - 128));
}
