#include "nov_port.h"
#include "nov_rank.h"
#include "nov_bits.h"

#include "nov_rmap.h"
#include "nov_rnd.h"

#include <stdio.h>
#include <string.h>

/*
 * Zero a pilot and seed it from the hull it starts in: credits, the
 * hull's expansion space, its hold. Gender defaults to male, the first
 * of the {G} dësc pair.
 *
 * PE: FUN_00489d70 [NewPilot] — subset, PE also collects the two names
 * and the strict-play flag and runs the chär template through 004cd4b0.
 */
void nov_pilot_init(nov_pilot *p, const nov_ship_class *cls, int start_credits)
{
    int cap;
    if (p == NULL) {
        return;
    }
    memset(p, 0, sizeof(*p));
    p->credits = start_credits > 0 ? start_credits : 0;
    p->free_mass = (cls && cls->free_mass > 0) ? (int)cls->free_mass : 0;
    cap = (cls != NULL) ? (int)cls->cargo : 0;
    if (cap < 0) {
        cap = -cap;
    }
    p->cargo_cap = cap;
    p->gender = 1; /* PE default male ({G} first string) */
    {
        int i;

        for (i = 0; i < 0x800; i++) {
            p->def_left[i] = -1; /* authored DefCount governs */
            p->spob_dead[i] = 0; /* no record: authored state governs */
        }
    }
    nov_bits_clear_all(&p->bits);
}

/*
 * PE: none — accessors over the pilot's persistent +0x466 column.
 */
nov_i16 nov_pilot_def_left(const nov_pilot *p, nov_i16 spob_id)
{
    int slot = (int)spob_id - 128;

    if (p == NULL || slot < 0 || slot >= 0x800) {
        return -1;
    }
    return p->def_left[slot];
}

/*
 * PE: none — the matching setter.
 */
void nov_pilot_set_def_left(nov_pilot *p, nov_i16 spob_id, nov_i16 left)
{
    int slot = (int)spob_id - 128;

    if (p == NULL || slot < 0 || slot >= 0x800) {
        return;
    }
    p->def_left[slot] = left;
}

/*
 * PE: none — accessors over the galaxy-wide life state the PE keeps in
 * its resident spöb table (runtime +0x47c countdown, +0x3c armour).
 */
nov_i16 nov_pilot_spob_dead(const nov_pilot *p, nov_i16 spob_id)
{
    int slot = (int)spob_id - 128;

    if (p == NULL || slot < 0 || slot >= 0x800) {
        return 0;
    }
    return p->spob_dead[slot];
}

/* PE: none — writer for the pilot's per-spöb destroyed-state array. */
void nov_pilot_set_spob_dead(nov_pilot *p, nov_i16 spob_id, nov_i16 state)
{
    int slot = (int)spob_id - 128;

    if (p == NULL || slot < 0 || slot >= 0x800) {
        return;
    }
    p->spob_dead[slot] = state;
}

/*
 * Tons aboard: the six standard holds, every jünk stack, and every live
 * mission's own cargo.
 *
 * PE: FUN_0046a5d0 [GetCargoUsed] — match. Its three sources are the
 * six commodity words at player +0x7a, each live mission slot's
 * quantity at mïsn runtime +0x14, and each jünk record's +0x22. Mission
 * cargo is summed here and nowhere else, which is exactly what makes it
 * unsellable: it fills the hold without ever being in it.
 *
 * The PE skips the mission and jünk loops when player +0x86 is set — a
 * mode flag we have no counterpart for and no caller that needs.
 */
int nov_pilot_cargo_used(const nov_pilot *p)
{
    int i;
    int n = 0;
    if (p == NULL) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        n += p->cargo[i];
    }
    for (i = 0; i < NOV_JUNK_MAX; i++) {
        if (p->junk[i] > 0) {
            n += p->junk[i];
        }
    }
    if (p->misn_cargo > 0) {
        n += p->misn_cargo;
    }
    return n;
}

/*
 * Hold space left, floored at zero.
 *
 * PE: none — derived; PE compares capacity against 0046a5d0 at each
 * call site rather than having a function for it.
 */
int nov_pilot_cargo_free(const nov_pilot *p)
{
    int free;
    if (p == NULL) {
        return 0;
    }
    free = p->cargo_cap - nov_pilot_cargo_used(p);
    return free > 0 ? free : 0;
}

/*
 * PE: FUN_00469760 minus FUN_0046a5d0 — match: the fleet's whole
 * capacity, clamped at 32000, less what is already aboard.
 */
int nov_pilot_cargo_free_fleet(const nov_pilot *p, int escort_cap)
{
    int cap;
    int free;

    if (p == NULL) {
        return 0;
    }
    cap = p->cargo_cap + (escort_cap > 0 ? escort_cap : 0);
    if (cap > 32000) {
        cap = 32000;
    }
    free = cap - nov_pilot_cargo_used(p);
    return free > 0 ? free : 0;
}

/*
 * Bible ModType 27 "increase maximum": every owned outfit pointing at
 * `outf_id` multiplies that item's Max.
 *
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — subset, its ModType-0x1b
 * multiplier only; the ammo and mount ceilings in the same function are
 * nov_pilot_ammo_for_weapon and nov_port_weapon_mount_fits.
 */
int nov_pilot_effective_max(const nov_pilot *p,
                            const nov_store *store,
                            nov_i16 outf_id,
                            int base_max)
{
    nov_type t;
    int mult = 0;
    int i;

    if (p == NULL || store == NULL || base_max <= 0) {
        return base_max;
    }
    if (nov_type_parse("outf", &t) != NOV_OK) {
        return base_max;
    }
    for (i = 0; i < NOV_PORT_INV_MAX; i++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf o;

        if (p->inv[i].id < 128 || p->inv[i].count < 1) {
            continue;
        }
        ref = nov_store_find(store, &t, p->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&o, p->inv[i].id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (o.mod_type == NOV_MOD_RAISE_MAX && o.mod_val == (int)outf_id) {
            mult += (int)p->inv[i].count;
        }
    }
    return mult > 0 ? base_max * mult : base_max;
}

/*
 * The shops' daily stock rolls. The PE keeps them ON the type records —
 * oütf +0x1e, shïp +0xa2c (buy) and +0xa2a (hire) — rerolled to
 * rnd(100)+1 on every day boundary by the tail of the day tick
 * (FUN_00466cb0), and an item is in stock while its BuyRandom is at
 * least the roll. Zeroed tables mean "not rolled yet", which stocks
 * everything with a positive BuyRandom, exactly as the PE's freshly
 * cleared tables do until the first day passes.
 */
static nov_i16 g_outf_roll[0x200];
static nov_i16 g_ship_buy_roll[0x300];
static nov_i16 g_ship_hire_roll[0x300];

/*
 * PE: FUN_00466cb0 [DayTick] — match, its two reroll loops.
 */
void nov_port_day_rolls(void)
{
    int i;

    for (i = 0; i < 0x300; i++) {
        g_ship_hire_roll[i] = (nov_i16)(nov_rnd(100) + 1);
        g_ship_buy_roll[i] = (nov_i16)(nov_rnd(100) + 1);
    }
    for (i = 0; i < 0x200; i++) {
        g_outf_roll[i] = (nov_i16)(nov_rnd(100) + 1);
    }
}

/*
 * PE: none — test/new-game plumbing; the PE's tables start zeroed.
 */
void nov_port_reset_rolls(void)
{
    memset(g_outf_roll, 0, sizeof(g_outf_roll));
    memset(g_ship_buy_roll, 0, sizeof(g_ship_buy_roll));
    memset(g_ship_hire_roll, 0, sizeof(g_ship_hire_roll));
}

/*
 * Is this outfit on today's shelf? Owning one zeroes its roll — the PE
 * writes the zero back so an owned item stays listed for selling back.
 *
 * PE: FUN_0046a220 [BuildOutfitShopList] — match, its BuyRandom arm.
 */
int nov_port_outf_in_stock(nov_i16 outf_id, int buy_random, int owned)
{
    int slot = (int)outf_id - 128;

    if (slot < 0 || slot >= 0x200) {
        return 0;
    }
    if (owned > 0) {
        g_outf_roll[slot] = 0;
        return 1;
    }
    return buy_random >= 1 && buy_random >= (int)g_outf_roll[slot];
}

/*
 * PE: FUN_00469e90 [BuildShipyardList] — match, its buy-mode gate
 * (BuyRandom +0xa28 vs the daily roll +0xa2c; zero never sells).
 */
int nov_port_ship_in_stock(nov_i16 ship_id, int buy_random)
{
    int slot = (int)ship_id - 128;

    if (slot < 0 || slot >= 0x300) {
        return 0;
    }
    return buy_random >= 1 && buy_random >= (int)g_ship_buy_roll[slot];
}

/*
 * PE: FUN_00469e90 [BuildShipyardList] — close, its hire-mode gate
 * (HireRandom +0xa26 vs the daily roll +0xa2a); the PE scales the roll
 * by a byte of the PLAYER's class (+0xab8, identity unread) that zeroes
 * it — and a zero roll hires everything — which is not carried.
 */
int nov_port_ship_for_hire(nov_i16 ship_id, int hire_random)
{
    int slot = (int)ship_id - 128;

    if (slot < 0 || slot >= 0x300) {
        return 0;
    }
    return hire_random >= 1 && hire_random >= (int)g_ship_hire_roll[slot];
}

/*
 * A hull recruiting escorts at this stellar today: of everything the
 * stellar's tech reaches and HireRandom allows, the priciest.
 *
 * PE: FUN_00469e90 [BuildShipyardList] — subset, PE builds the whole
 * hire list with the same function (hire mode reads shïp +0xa26 rather
 * than the +0xa28 buy counter) and shows it in the shipyard dialog.
 */
nov_i16 nov_port_pick_hireable(const nov_store *store, const nov_spob *spob)
{
    nov_type t;
    nov_i16 best = -1;
    nov_i32 best_cost = -1;
    int id;

    if (store == NULL || spob == NULL ||
        nov_type_parse("ship", &t) != NOV_OK) {
        return -1;
    }
    for (id = 128; id < 128 + 768; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_ship_class c;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_ship_parse(&c, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (!nov_spob_offers_tech(spob, c.tech_level)) {
            continue;
        }
        if (!nov_port_ship_for_hire(c.id, (int)c.hire_random)) {
            continue;
        }
        /* Of those recruiting today, the bar shows the priciest hull. */
        if (best < 0 || c.cost > best_cost) {
            best = (nov_i16)id;
            best_cost = c.cost;
        }
    }
    return best;
}

/*
 * How many of an outfit the pilot has.
 *
 * PE: none — an accessor over our sparse inventory; PE indexes a dense
 * per-outfit count table instead.
 */
int nov_pilot_owned(const nov_pilot *p, nov_i16 outf_id)
{
    int i;
    if (p == NULL) {
        return 0;
    }
    for (i = 0; i < p->inv_count; i++) {
        if (p->inv[i].id == outf_id) {
            return (int)p->inv[i].count;
        }
    }
    return 0;
}

/*
 * PE: FUN_004652a0 — match.
 *
 * The PE re-walks the outfit list on every call, testing each entry's
 * ModType against 0x1e; pilot->cloak_scan is that walk already done, so
 * this is the same predicate over a cached OR rather than a fresh scan.
 */
int nov_pilot_sees_cloaked(const nov_pilot *p, int kind, int scanned_marker)
{
    int bit;

    if (scanned_marker) {
        return 1;
    }
    if (p == NULL) {
        return 0;
    }
    /* Kind 0 wants bit 0x2 and kind 1 wants bit 0x1 — see the header. */
    bit = (kind == NOV_PE_CLOAKSEE_RADAR) ? 0x1 : 0x2;
    return ((p->cloak_scan & bit) != 0) ? 1 : 0;
}

/*
 * Does this ship carry a ModType-30 device with ModVal bit 8?
 *
 * `+0x86` SELECTS BETWEEN TWO SCANS; it does not reject NPCs. The player
 * walks their owned outfits and the answer is cached in DAT_007356c0;
 * anyone else walks their hull class's eight default-outfit slots:
 *
 *   else {
 *     for (i = 0; i < 8; i++)
 *       if (0 < class[+0x24 + i*2])                 // a count
 *         for (k = 0; k < 4; k++)
 *           if (outf[class[+0x14 + i*2]].modType[k] == 0x1e &&
 *               (outf[...].modVal[k] & 8) != 0) return 1;
 *   }
 *
 * Reading the first test as a player-only guard meant an NPC hull whose
 * class lists such an outfit had the capability in the original and not
 * here. `cls` and `store` may be NULL, in which case an NPC answers 0.
 *
 * PE: FUN_0046ca60 — match.
 */
int nov_pilot_cloak_scan_bit3(const nov_pilot *p,
                              int is_player,
                              const nov_ship_class *cls,
                              const nov_store *store)
{
    int i;

    if (is_player) {
        if (p == NULL) {
            return 0;
        }
        return ((p->cloak_scan & NOV_PE_CLOAKSCAN_BIT3) != 0) ? 1 : 0;
    }
    if (cls == NULL || store == NULL) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf o;
        int k;

        if (cls->default_outf_count[i] <= 0 || cls->default_outf_id[i] < 128) {
            continue;
        }
        (void)nov_type_parse("outf", &t);
        ref = nov_store_find(store, &t, cls->default_outf_id[i]);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&o, cls->default_outf_id[i], ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        /*
         * Each slot is tested for type AND bit together; a first
         * ModType-30 slot without bit 8 does not shadow a later slot
         * that has it, so nov_outf_find_mod's first-match walk is not
         * equivalent here.
         */
        if (o.mod_type == NOV_MOD_CLOAK_SCAN &&
            (o.mod_val & NOV_PE_CLOAKSCAN_BIT3) != 0) {
            return 1;
        }
        for (k = 0; k < 3; k++) {
            if (o.mod_type2[k] == NOV_MOD_CLOAK_SCAN &&
                (o.mod_val2[k] & NOV_PE_CLOAKSCAN_BIT3) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/*
 * Summed ModType 23 contribution to the no-jump radius. May be negative.
 *
 * PE: FUN_00465610 [JumpRadiusSq] — subset, PE folds the standard
 * 1000 px in and returns the squared radius; we return only the sum.
 */
int nov_pilot_jump_radius_bonus(const nov_pilot *p, const nov_store *store)
{
    int total = 0;
    int i;

    if (p == NULL || store == NULL) {
        return 0;
    }
    for (i = 0; i < p->inv_count; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;

        if (p->inv[i].count <= 0) {
            continue;
        }
        (void)nov_type_parse("outf", &t);
        ref = nov_store_find(store, &t, p->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        /* PE sums ModVal * count across every matching outfit. */
        if (item.mod_type == NOV_MOD_JUMP_DIST) {
            total += (int)item.mod_val * p->inv[i].count;
        }
    }
    return total;
}

/*
 * Afterburner drain from the first owned ModType 15 outfit.
 *
 * PE: FUN_0046e060 [GetAfterburnerFuelRate] — close, PE returns
 * ModVal/30 per tick; ours is the same figure in units per second.
 */
int nov_pilot_afterburn_rate(const nov_pilot *p, const nov_store *store)
{
    int i;
    int rate = 0;
    if (p == NULL || store == NULL) {
        return 0;
    }
    for (i = 0; i < p->inv_count; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        if (p->inv[i].count <= 0) {
            continue;
        }
        (void)nov_type_parse("outf", &t);
        ref = nov_store_find(store, &t, p->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        /*
         * All four mod slots, and the LAST match wins — the PE scans
         * every slot and overwrites, where we returned the first
         * slot-0 hit.
         */
        if (item.mod_type == NOV_MOD_AFTERBURNER) {
            rate = (int)item.mod_val;
        }
        {
            int k;

            for (k = 0; k < 3; k++) {
                if (item.mod_type2[k] == NOV_MOD_AFTERBURNER) {
                    rate = (int)item.mod_val2[k];
                }
            }
        }
    }
    return rate;
}

/*
 * Fuel regeneration per second: the hull's FuelRegen when it carries a
 * scoop, plus one share per owned ModType 18 ramscoop.
 *
 * PE: FUN_00463b30 [GetFuelRegen] — close, PE works in units per 30 Hz
 * frame; we scale to units per second.
 */
float nov_pilot_fuel_regen_rate(const nov_pilot *p,
                                const nov_store *store,
                                const nov_ship_class *cls)
{
    float rate = 0.0f;
    int i;
    /*
     * PE GetFuelRegen 00463b30: class FuelRegen (frames/unit) counts for
     * the player only with flags 0x0008 (fuel scoop); each ModType-18
     * ramscoop adds owned × 1/ModVal per frame. ×30 Hz → units/sec.
     */
    if (cls != NULL && (cls->flags & 0x0008u) != 0u && cls->fuel_regen > 0) {
        rate += 30.0f / (float)cls->fuel_regen;
    }
    if (p == NULL || store == NULL) {
        return rate;
    }
    for (i = 0; i < p->inv_count; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        if (p->inv[i].count <= 0) {
            continue;
        }
        (void)nov_type_parse("outf", &t);
        ref = nov_store_find(store, &t, p->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        /* All four mod slots (PE scans them all); guard division only. */
        if (item.mod_type == NOV_MOD_RAMSCOOP && item.mod_val != 0) {
            rate += (float)p->inv[i].count * 30.0f / (float)item.mod_val;
        }
        {
            int k;

            for (k = 0; k < 3; k++) {
                if (item.mod_type2[k] == NOV_MOD_RAMSCOOP &&
                    item.mod_val2[k] != 0) {
                    rate += (float)p->inv[i].count * 30.0f /
                            (float)item.mod_val2[k];
                }
            }
        }
    }
    return rate;
}

/*
 * Per-stellar "have I landed here" bits, which we use to charge a
 * landing fee only once.
 *
 * PE: none — PE has no visited table. TryLandOrDock charges the fee
 * (spöb +0x38) on every landing at a stellar the player has not
 * dominated, and the 0x800-byte pilot-file block that looks like this
 * one holds the dominated flags (docs/re/spaceport.md).
 */
int nov_pilot_spob_visited(const nov_pilot *p, nov_i16 spob_id)
{
    int idx = (int)spob_id - 128;
    if (p == NULL || idx < 0 || idx >= 0x800) {
        return 0;
    }
    return (p->visited[idx / 8] >> (idx % 8)) & 1;
}

/*
 * Has the player taken tribute from this stellar?
 *
 * PE: FUN_00480030 [StellarComm] — close, PE keeps a whole byte per
 * stellar at spöb +0x46; we pack a bit.
 */
int nov_pilot_spob_dominated(const nov_pilot *p, nov_i16 spob_id)
{
    int idx = (int)spob_id - 128;

    if (p == NULL || idx < 0 || idx >= 0x800) {
        return 0;
    }
    return (p->dominated[idx / 8] >> (idx % 8)) & 1;
}

/*
 * Set or clear the domination flag for one stellar.
 *
 * PE: FUN_00480030 [StellarComm] — close, PE writes spöb +0x46 to 1 when
 * the defence fleet is beaten and back to 0 when domination lapses.
 */
void nov_pilot_spob_set_dominated(nov_pilot *p, nov_i16 spob_id, int on)
{
    int idx = (int)spob_id - 128;

    if (p == NULL || idx < 0 || idx >= 0x800) {
        return;
    }
    if (on) {
        p->dominated[idx / 8] |= (unsigned char)(1u << (idx % 8));
    } else {
        p->dominated[idx / 8] &= (unsigned char)~(1u << (idx % 8));
    }
}

/*
 * Does the player dominate anything at all?
 *
 * PE: FUN_00441b40 [MisnAvail] — match, its AvailRecord −32001 test.
 */
int nov_pilot_dominates_any(const nov_pilot *p)
{
    size_t i;

    if (p == NULL) {
        return 0;
    }
    for (i = 0; i < sizeof(p->dominated); i++) {
        if (p->dominated[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/*
 * Record that the player has landed here.
 *
 * PE: none — see nov_pilot_spob_visited.
 */
void nov_pilot_spob_mark_visited(nov_pilot *p, nov_i16 spob_id)
{
    int idx = (int)spob_id - 128;
    if (p == NULL || idx < 0 || idx >= 0x800) {
        return;
    }
    p->visited[idx / 8] |= (unsigned char)(1u << (idx % 8));
}

/*
 * Add n of an outfit, remembering what was paid so a later sale or
 * trade-in can value it.
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — subset, the bookkeeping half of
 * its buy path; the purchase's OnPurchase set string is the caller's.
 */
int nov_pilot_add_outf(nov_pilot *p, nov_i16 outf_id, int n, nov_i32 unit_price)
{
    int i;
    if (p == NULL || outf_id < 128 || n <= 0) {
        return NOV_ERR_ARG;
    }
    for (i = 0; i < p->inv_count; i++) {
        if (p->inv[i].id == outf_id) {
            p->inv[i].count = (nov_i16)(p->inv[i].count + n);
            if (unit_price > 0) {
                p->inv[i].unit_price = unit_price;
            }
            return NOV_OK;
        }
    }
    if (p->inv_count >= NOV_PORT_INV_MAX) {
        return NOV_ERR_NOMEM;
    }
    p->inv[p->inv_count].id = outf_id;
    p->inv[p->inv_count].count = (nov_i16)n;
    p->inv[p->inv_count].unit_price = unit_price > 0 ? unit_price : 0;
    p->inv_count++;
    return NOV_OK;
}

/*
 * Remove up to n; returns how many went, and the unit price they were
 * carrying.
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — subset, the bookkeeping half of
 * its sell path.
 */
int nov_pilot_remove_outf(nov_pilot *p, nov_i16 outf_id, int n, nov_i32 *out_price)
{
    int i;
    int have;
    if (p == NULL || outf_id < 128 || n <= 0) {
        return 0;
    }
    for (i = 0; i < p->inv_count; i++) {
        if (p->inv[i].id != outf_id) {
            continue;
        }
        have = (int)p->inv[i].count;
        if (have <= 0) {
            return 0;
        }
        if (n > have) {
            n = have;
        }
        if (out_price != NULL) {
            *out_price = p->inv[i].unit_price;
        }
        p->inv[i].count = (nov_i16)(have - n);
        if (p->inv[i].count <= 0) {
            p->inv[i] = p->inv[p->inv_count - 1];
            p->inv_count--;
        }
        return n;
    }
    return 0;
}

/*
 * Shop ordering: higher DispWeight first, ties broken by id.
 *
 * PE: FUN_0046a220 [BuildOutfitShopList] — match, its selection sort
 * emits the highest DispWeight first.
 */
static int outf_disp_cmp(const void *a, const void *b)
{
    const nov_outf *oa = (const nov_outf *)a;
    const nov_outf *ob = (const nov_outf *)b;
    /* Higher DispWeight first (Bible). */
    if (oa->disp_weight != ob->disp_weight) {
        return (int)ob->disp_weight - (int)oa->disp_weight;
    }
    return (int)oa->id - (int)ob->id;
}

/*
 * Build the outfitter's shelf for a stellar, in the PE's own order:
 * the spöb buys-any arm, the tech ladder, the flag-gated Availability
 * and Require tests, the daily stock roll, the sell-anywhere override,
 * then the DispWeight dedup and the descending sort.
 *
 * PE: FUN_0046a220 [BuildOutfitShopList] — match, with pricing folded
 * in here (the PE's dialog calls AdjustPrice per row instead). Items
 * with TechLevel −1 (or 0x7fff) never shelve — they are grant-only —
 * and a zero Cost does NOT hide a row: the Vell-os story shops sell
 * free organs at SpecialTech 999.
 */
int nov_port_build_outfits_for(nov_port_outfit_list *list,
                               const nov_store *store,
                               const nov_spob *spob,
                               int stats_only,
                               const nov_bits *bits,
                               float price_mult,
                               const nov_pilot *owned,
                               const nov_u32 *contrib)
{
    nov_type t;
    int id;
    int i;
    int j;

    if (list == NULL || store == NULL || spob == NULL) {
        return NOV_ERR_ARG;
    }
    memset(list, 0, sizeof(*list));
    (void)nov_type_parse("outf", &t);

    for (id = 128; id < 640 && list->count < NOV_PORT_MAX_OUTFITS; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        int n_owned;
        int visible = 0;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        n_owned = owned != NULL ? nov_pilot_owned(owned, (nov_i16)id) : 0;

        /*
         * spöb Flags2 0x0400 ("the outfit shop can buy any nonpermanent
         * outfits the player owns"): an owned, sellable item shows.
         */
        if ((spob->flags2 & NOV_SPOB2_BUYS_ANY) != 0u && n_owned > 0 &&
            (item.flags & NOV_OUTF_FLAG_CANT_SELL) == 0) {
            visible = 1;
        }
        /*
         * The tech ladder. A TechLevel of −1 (or the 0x7fff filler)
         * never shelves — those items are granted, not sold.
         */
        if (item.tech_level >= 0 && item.tech_level < 0x7fff &&
            nov_spob_offers_tech(spob, item.tech_level)) {
            visible = 1;
        }
        /*
         * oütf Flags 0x4000: the Availability expression decides shelf
         * visibility (without it a false test only blocks the purchase).
         * Owned items skip the test — they must stay sellable.
         */
        if (visible && (item.flags & NOV_OUTF_FLAG_AVAIL_HIDES) != 0 &&
            n_owned < 1) {
            visible = bits != NULL && item.availability[0] != '\0'
                          ? nov_bits_eval(bits, item.availability)
                          : 1;
        }
        /* oütf Flags 0x0100: the Require bits gate the shelf too. */
        if (visible && (item.flags & NOV_OUTF_FLAG_REQUIRE_HIDES) != 0 &&
            n_owned < 1) {
            visible = contrib == NULL ||
                      ((item.require[0] & contrib[0]) == item.require[0] &&
                       (item.require[1] & contrib[1]) == item.require[1]);
        }
        /* The daily stock roll; owning one pins the item on the shelf. */
        if (visible &&
            !nov_port_outf_in_stock((nov_i16)id, item.buy_random, n_owned)) {
            visible = 0;
        }
        /* oütf Flags 0x0800: owned sell-anywhere items always show. */
        if ((item.flags & NOV_OUTF_FLAG_SELL_ANYWHERE) != 0 && n_owned > 0) {
            visible = 1;
        }
        if (!visible) {
            continue;
        }
        (void)stats_only;
        (void)price_mult;
        /*
         * The outfit shop does NOT adjust the price. All three of the
         * PE's outfit sites — buy at 0048f743, sell at 0049000b, and the
         * display inside 00490c70 — call AdjustPrice and then throw the
         * return value away unread, pricing off raw OutfitPrice instead
         * (0046e910). The ship path is the one that keeps it: 00494b57
         * stores the result. So the low-tech discount and the rank
         * PriceMod move ship prices and leave outfits alone.
         */
        list->items[list->count++] = item;
    }

    /*
     * oütf Flags 0x1000: an item with it hides every LATER item sharing
     * its DispWeight — the PE runs this before the sort, in id order.
     */
    for (i = 0; i < list->count; i++) {
        if ((list->items[i].flags & NOV_OUTF_FLAG_DISP_DEDUP) == 0) {
            continue;
        }
        for (j = i + 1; j < list->count; j++) {
            if (list->items[j].disp_weight == list->items[i].disp_weight) {
                memmove(&list->items[j], &list->items[j + 1],
                        (size_t)(list->count - j - 1) * sizeof(list->items[0]));
                list->count--;
                j--;
            }
        }
    }

    /* Sort by display weight descending. */
    if (list->count > 1) {
        for (i = 0; i < list->count - 1; i++) {
            for (j = i + 1; j < list->count; j++) {
                if (outf_disp_cmp(&list->items[i], &list->items[j]) > 0) {
                    nov_outf tmp = list->items[i];
                    list->items[i] = list->items[j];
                    list->items[j] = tmp;
                }
            }
        }
    }
    list->selected = 0;
    return list->count > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * Build the shipyard catalog in the PE's order: the tech ladder, the
 * daily stock roll, then the Require and Availability tests each gated
 * by its shïp +0x9ec flag, the DispWeight dedup and the descending
 * sort.
 *
 * PE: FUN_00469e90 [BuildShipyardList] — match (buy mode), with pricing
 * folded in here. A zero Cost hull still lists, as in the PE.
 */
int nov_port_build_ships(nov_port_ship_list *list,
                         const nov_store *store,
                         const nov_spob *spob,
                         const nov_bits *bits,
                         float price_mult,
                         const nov_u32 *contrib,
                         int hire)
{
    nov_type t;
    int id;
    int i;
    int j;

    if (list == NULL || store == NULL || spob == NULL) {
        return NOV_ERR_ARG;
    }
    memset(list, 0, sizeof(*list));
    (void)nov_type_parse("ship", &t);

    for (id = 128; id < 128 + 0x300 && list->count < NOV_PORT_MAX_SHIPS;
         id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_ship_class cls;

        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_ship_parse(&cls, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        /* The tech ladder; a negative TechLevel never lists. */
        if (cls.tech_level < 0 || !nov_spob_offers_tech(spob, cls.tech_level)) {
            continue;
        }
        /*
         * The daily roll. BuyRandom 0 never sells; the hire list reads
         * the OTHER counter, HireRandom (shïp +0xa26 against the +0xa2a
         * roll), which is what FUN_00469e90's hire mode does.
         */
        if (hire) {
            if (!nov_port_ship_for_hire(cls.id, (int)cls.hire_random)) {
                continue;
            }
        } else if (!nov_port_ship_in_stock(cls.id, (int)cls.buy_random)) {
            continue;
        }
        /* shïp +0x9ec 0x200: the hull's Require bits gate the catalog. */
        if ((cls.shop_flags & 0x200u) != 0u && contrib != NULL &&
            ((cls.require[0] & contrib[0]) != cls.require[0] ||
             (cls.require[1] & contrib[1]) != cls.require[1])) {
            continue;
        }
        /* shïp +0x9ec 0x100: the Availability expression gates it. */
        if ((cls.shop_flags & 0x100u) != 0u && bits != NULL &&
            cls.availability[0] != '\0' &&
            !nov_bits_eval(bits, cls.availability)) {
            continue;
        }
        /* PE 0049d640 AdjustPrice, same as the outfit list. */
        cls.cost = nov_rank_adjust_price(cls.cost, price_mult,
                                         cls.tech_level, spob->tech_level);
        list->items[list->count++] = cls;
    }

    /* shïp +0x9ec 0x4000: hide later hulls sharing the DispWeight. */
    for (i = 0; i < list->count; i++) {
        if ((list->items[i].shop_flags & 0x4000u) == 0u) {
            continue;
        }
        for (j = i + 1; j < list->count; j++) {
            if (list->items[j].disp_weight == list->items[i].disp_weight) {
                memmove(&list->items[j], &list->items[j + 1],
                        (size_t)(list->count - j - 1) * sizeof(list->items[0]));
                list->count--;
                j--;
            }
        }
    }

    /* Sort by DispWeight descending, ids ascending within a weight. */
    if (list->count > 1) {
        for (i = 0; i < list->count - 1; i++) {
            for (j = i + 1; j < list->count; j++) {
                int wi = (int)list->items[i].disp_weight;
                int wj = (int)list->items[j].disp_weight;

                if (wj > wi || (wj == wi &&
                                list->items[j].id < list->items[i].id)) {
                    nov_ship_class tmp = list->items[i];
                    list->items[i] = list->items[j];
                    list->items[j] = tmp;
                }
            }
        }
    }
    list->selected = 0;
    return list->count > 0 ? NOV_OK : NOV_ERR_NOTFOUND;
}

/*
 * Add a weapon to the assembled hull, stacking onto a matching slot.
 *
 * PE: none — bookkeeping for our single apply pass; PE never assembles a
 * modified hull (see nov_port_apply_outf).
 */
static int append_weapon_slot(nov_ship_class *cls, nov_i16 weap_id, int count)
{
    int i;
    if (cls == NULL || weap_id < 128 || count <= 0) {
        return 0;
    }
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        if (cls->weapons[i].weap_id == weap_id) {
            cls->weapons[i].count =
                (nov_i16)(cls->weapons[i].count + (nov_i16)count);
            return 1;
        }
    }
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        if (cls->weapons[i].weap_id <= 0) {
            cls->weapons[i].weap_id = weap_id;
            cls->weapons[i].count = (nov_i16)count;
            cls->weapons[i].ammo = -1;
            if (i >= cls->weapon_count) {
                cls->weapon_count = i + 1;
            }
            return 1;
        }
    }
    return 0;
}

/*
 * Guns and turrets currently mounted, counted from the outfits' WeapFlag
 * bits.
 *
 * The PE keeps the equivalent as state rather than a query: FUN_00463260
 * zeroes the player's 256-entry per-weapon-type count-and-ammo array
 * (ship+0xc8 onward, 200-byte stride) and re-adds every owned ModType 1
 * outfit's counts into it. We recount from the inventory on demand, so
 * there is no array to rebuild and no rebuild pass to forget to run.
 *
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — subset, its tally of oütf
 * Flags 0x0001 / 0x0002 across the inventory; FUN_00463260 is the
 * rebuild pass this replaces.
 */
int nov_pilot_count_weapon_mounts(const nov_pilot *p,
                                  const nov_store *store,
                                  int *out_guns,
                                  int *out_turrets)
{
    int guns = 0;
    int turrets = 0;
    int i;

    if (p != NULL && store != NULL) {
        for (i = 0; i < p->inv_count; i++) {
            nov_type t;
            const nov_res_ref *ref;
            const nov_u8 *blob;
            nov_u32 len = 0;
            nov_outf item;
            int c = (int)p->inv[i].count;
            if (c <= 0) {
                continue;
            }
            (void)nov_type_parse("outf", &t);
            ref = nov_store_find(store, &t, p->inv[i].id);
            if (ref == NULL) {
                continue;
            }
            blob = nov_store_data(store, ref, &len);
            if (blob == NULL ||
                nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                               (size_t)len) != NOV_OK) {
                continue;
            }
            /*
             * Independent bits, not an either/or: the PE adds to the
             * gun tally on 0x1 and the turret tally on 0x2, so an
             * outfit flagged both occupies one of each.
             */
            if ((item.flags & NOV_OUTF_FLAG_GUN) != 0) {
                guns += c;
            }
            if ((item.flags & NOV_OUTF_FLAG_TURRET) != 0) {
                turrets += c;
            }
        }
    }
    if (out_guns != NULL) {
        *out_guns = guns;
    }
    if (out_turrets != NULL) {
        *out_turrets = turrets;
    }
    return guns + turrets;
}

/*
 * Would one more of this outfit fit in the hull's mounts?
 *
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — subset, its mount ceiling:
 * the hull's MaxGun / MaxTur plus every ModType 45 / 46 aboard.
 */
int nov_port_weapon_mount_fits(const nov_ship_class *cls,
                               const nov_pilot *p,
                               const nov_store *store,
                               const nov_outf *item)
{
    int guns = 0;
    int turrets = 0;

    if (cls == NULL || item == NULL) {
        return 1;
    }
    /* Only gun/turret outfits are limited by the hull's mounts. */
    if ((item->flags & (NOV_OUTF_FLAG_GUN | NOV_OUTF_FLAG_TURRET)) == 0) {
        return 1;
    }
    (void)nov_pilot_count_weapon_mounts(p, store, &guns, &turrets);
    /*
     * Bible ModTypes 45 / 46 add to or subtract from the hull's mount
     * counts, so a mount-reinforcement outfit really does let one more
     * gun aboard.
     */
    if ((item->flags & NOV_OUTF_FLAG_TURRET) != 0) {
        int cap = (int)cls->max_tur + (p != NULL ? p->max_tur_mod : 0);

        return turrets < cap ? 1 : 0;
    }
    {
        int cap = (int)cls->max_gun + (p != NULL ? p->max_gun_mod : 0);

        return guns < cap ? 1 : 0;
    }
}

/*
 * Parse the pilot's i-th inventory stack. 0 when absent or unparseable;
 * the repeated find/parse dance this file kept spelling out.
 *
 * PE: none — the PE's outfit table is resident.
 */
static int inv_outf(const nov_pilot *p,
                    const nov_store *store,
                    int i,
                    nov_outf *item)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (p == NULL || store == NULL || i < 0 || i >= p->inv_count ||
        p->inv[i].count <= 0) {
        return 0;
    }
    (void)nov_type_parse("outf", &t);
    ref = nov_store_find(store, &t, p->inv[i].id);
    if (ref == NULL) {
        return 0;
    }
    blob = nov_store_data(store, ref, &len);
    return blob != NULL &&
           nov_outf_parse(item, p->inv[i].id, ref->name, blob,
                          (size_t)len) == NOV_OK;
}

/* Parse a wëap by id. 0 when absent. */
/*
 * PE: none — resource plumbing; the PE weap table is resident.
 */
static int store_weap(const nov_store *store, nov_i16 id, nov_weap *w)
{
    nov_type t;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (store == NULL || nov_type_parse("weap", &t) != NOV_OK) {
        return 0;
    }
    ref = nov_store_find(store, &t, id);
    if (ref == NULL) {
        return 0;
    }
    blob = nov_store_data(store, ref, &len);
    return blob != NULL &&
           nov_weap_parse(w, id, ref->name, blob, (size_t)len) == NOV_OK;
}

/*
 * PE: FUN_0046cca0 [GetPlayerContribute] — subset, see nov_port.h: the
 * active cröns' pairs join at the app call sites.
 */
void nov_port_player_contribute(const nov_store *store,
                                const nov_ship_class *cls,
                                const nov_pilot *pilot,
                                const nov_rank_table *ranks,
                                nov_u32 out[2])
{
    int i;

    out[0] = 0;
    out[1] = 0;
    if (cls != NULL) {
        out[0] = cls->contribute[0];
        out[1] = cls->contribute[1];
    }
    if (ranks != NULL) {
        for (i = 0; i < NOV_RANK_MAX; i++) {
            if (ranks->loaded[i] && ranks->active[i]) {
                out[0] |= ranks->rank[i].contribute_lo;
                out[1] |= ranks->rank[i].contribute_hi;
            }
        }
    }
    if (pilot != NULL) {
        for (i = 0; i < pilot->inv_count; i++) {
            nov_outf o;

            if (inv_outf(pilot, store, i, &o)) {
                out[0] |= o.contribute[0];
                out[1] |= o.contribute[1];
            }
        }
    }
}

/*
 * Owned outfits that install the given weapon (ModType 1 in any slot).
 *
 * PE: reads the resident per-weapon count at ship+0xc8 + w*0xc8; the
 * engine recounts from the inventory instead (see the note on
 * nov_pilot_count_weapon_mounts).
 */
static int pilot_weapon_count(const nov_pilot *p,
                              const nov_store *store,
                              nov_i16 weap_id)
{
    int i;
    int n = 0;

    for (i = 0; p != NULL && i < p->inv_count; i++) {
        nov_outf o;
        nov_i16 v;

        if (inv_outf(p, store, i, &o) &&
            nov_outf_find_mod(&o, NOV_MOD_WEAPON, &v) && v == weap_id) {
            n += (int)p->inv[i].count;
        }
    }
    return n;
}

/*
 * PE: FUN_004656a0 [GetOutfitCountAndMax] — match; see nov_port.h.
 */
int nov_port_outfit_at_max(const nov_store *store,
                           const nov_ship_class *cls,
                           const nov_pilot *pilot,
                           const nov_outf *item,
                           int *limit_out)
{
    int owned;
    int mult;
    int allowed;
    int i;

    if (limit_out != NULL) {
        *limit_out = 0;
    }
    if (item == NULL || pilot == NULL) {
        return 1;
    }
    owned = nov_pilot_owned(pilot, item->id);
    if (limit_out != NULL) {
        *limit_out = (int)item->max;
    }

    /*
     * Ammo ceiling: the launcher's MaxAmmo per installed launcher. Only
     * when the launcher sets MaxAmmo — 0 or −1 leaves the oütf Max in
     * charge (Bible), and the PE falls through to the general check.
     */
    if (item->mod_type == NOV_MOD_AMMO && item->mod_val >= 0) {
        nov_weap w;

        if (store_weap(store, item->mod_val, &w) && w.max_ammo > 0) {
            int cap =
                (int)w.max_ammo * pilot_weapon_count(pilot, store, w.id);

            if (limit_out != NULL && cap < *limit_out) {
                *limit_out = cap;
            }
            if (owned >= cap) {
                return 1;
            }
        }
    }

    /*
     * ModType 27 multiplies Max by the summed count of owned raisers
     * pointing at this item. The PE sums over all four mod slots
     * without breaking, so one outfit raising two different items
     * counts for both, and one naming this item twice counts twice.
     */
    mult = 0;
    for (i = 0; i < pilot->inv_count; i++) {
        nov_outf o;
        int k;

        if (!inv_outf(pilot, store, i, &o)) {
            continue;
        }
        if (o.mod_type == NOV_MOD_RAISE_MAX && o.mod_val == item->id) {
            mult += (int)pilot->inv[i].count;
        }
        for (k = 0; k < 3; k++) {
            if (o.mod_type2[k] == NOV_MOD_RAISE_MAX &&
                o.mod_val2[k] == item->id) {
                mult += (int)pilot->inv[i].count;
            }
        }
    }
    if (mult < 1) {
        mult = 1;
    }
    allowed = mult * (int)item->max;
    if (limit_out != NULL && (allowed < *limit_out || mult > 1)) {
        *limit_out = allowed;
    }
    if (owned >= allowed) {
        return 1;
    }

    /*
     * Gun/turret ceilings for flagged items: hull mounts plus ModType
     * 45/46. Two sequential arms, not a choice — an item flagged both
     * must clear both. Each arm lowers the reported max to its cap
     * before deciding, which is what FUN_0048ea70's option-buy prefill
     * reads; skipping that made shift-buy prefill more guns than the
     * hull mounts and abort the batch partway. The PE adds each owned
     * raiser type's ModVal once, not per copy — max_gun_mod/max_tur_mod
     * are the stats rebuild's own sums, which do the same.
     */
    if (cls != NULL &&
        (item->flags & (NOV_OUTF_FLAG_GUN | NOV_OUTF_FLAG_TURRET)) != 0) {
        int guns = 0;
        int turrets = 0;

        (void)nov_pilot_count_weapon_mounts(pilot, store, &guns, &turrets);
        if ((item->flags & NOV_OUTF_FLAG_GUN) != 0) {
            int cap = (int)cls->max_gun + pilot->max_gun_mod;

            if (limit_out != NULL && cap < *limit_out) {
                *limit_out = cap;
            }
            if (cap < 1 || cap <= guns) {
                return 1;
            }
        }
        if ((item->flags & NOV_OUTF_FLAG_TURRET) != 0) {
            int cap = (int)cls->max_tur + pilot->max_tur_mod;

            if (limit_out != NULL && cap < *limit_out) {
                *limit_out = cap;
            }
            if (cap < 1 || cap <= turrets) {
                return 1;
            }
        }
    }
    return 0;
}

/*
 * PE: FUN_00491950 [OutfitCanBuy] — match, its RequireGovt scoping
 * (00491b0a..00491de0); Bible RequireGovt table agrees.
 */
int nov_port_outfit_require_applies(const nov_outf *item,
                                    const nov_spob *spob,
                                    const nov_govt_table *govts)
{
    nov_i16 rg;
    nov_i16 sg;
    nov_i16 target;
    int linked;

    if (item == NULL) {
        return 0;
    }
    rg = item->require_govt;
    if (rg < 0 || spob == NULL) {
        return 1; /* -1: requirements apply in all outfit shops */
    }
    sg = spob->government;
    if (rg >= 0x80 && rg < 0x180) {
        /* Only on this govt's or an ally's stellars. */
        target = rg;
        return sg == target ||
               (sg != -1 && nov_govt_allied(govts, sg, target));
    }
    if (rg >= 0x468 && rg < 0x568) {
        /* Also on independent stellars — the only encoding that is. */
        target = (nov_i16)(rg - 1000);
        return sg == target || sg == -1 ||
               nov_govt_allied(govts, sg, target);
    }
    if (rg >= 0x850 && rg < 0x950) {
        /* Everywhere except this govt and its allies. */
        target = (nov_i16)(rg - 2000);
        linked = sg == target ||
                 (sg != -1 && nov_govt_allied(govts, sg, target));
        return !linked;
    }
    if (rg >= 0xc38 && rg < 0xd38) {
        /* Everywhere except this govt, its allies and independents. */
        target = (nov_i16)(rg - 3000);
        return sg != -1 && sg != target &&
               !nov_govt_allied(govts, sg, target);
    }
    return 1;
}

/*
 * PE: FUN_00491950 [OutfitCanBuy] — close; deviations listed in
 * nov_port.h (selected-row cash quirk, DAT_007354a9 gate, launched
 * fighters in the bay count).
 */
nov_port_buy_verdict nov_port_outfit_can_buy(const nov_store *store,
                                             const nov_spob *spob,
                                             const nov_ship_class *cls,
                                             const nov_pilot *pilot,
                                             const nov_bits *bits,
                                             const nov_govt_table *govts,
                                             const nov_rank_table *ranks,
                                             const nov_outf *item,
                                             nov_i32 price,
                                             int bought_map_here,
                                             int cleaned_record_here)
{
    int mass;
    nov_i16 cargo_val = 0;
    int has_cargo_mod = 0;
    int k;

    if (item == NULL || pilot == NULL) {
        return NOV_BUY_BAD_ITEM;
    }
    /* TechLevel −1 skips the tech gate entirely (PE 00491987). */
    if (item->tech_level != -1 && spob != NULL &&
        !nov_spob_offers_tech(spob, item->tech_level)) {
        return NOV_BUY_TECH;
    }
    if (nov_port_outfit_at_max(store, cls, pilot, item, NULL)) {
        return NOV_BUY_AT_MAX;
    }
    /* Massless items always fit (mass < 1 escape, PE 00491a4c). */
    mass = nov_outf_mass_tons(item, cls != NULL ? cls->mass : 0);
    if (mass >= 1 && mass > pilot->free_mass) {
        return NOV_BUY_NO_MASS;
    }

    /*
     * The ModType chain, in the PE's priority: a primary-slot ammo item
     * checks its launcher (a fighter bay counts hangared fighters); else
     * a cargo mod anywhere checks the hold; else a map, else a record
     * cleaner, checks the per-visit flag. The cargo scan keeps the LAST
     * matching slot's ModVal — the PE's loop does not break.
     */
    if (item->mod_type == NOV_MOD_AMMO) {
        if (item->mod_val >= 0) {
            nov_weap w;

            if (store_weap(store, item->mod_val, &w) && w.guidance == 99) {
                /*
                 * Fighter-bay ammo: room for one more fighter? Cap is
                 * MaxAmmo × installed bays (or the oütf Max when the bay
                 * sets none); the PE adds the player's launched fighters
                 * to the owned count (FUN_004694a0) — engine subset, no
                 * player bays fly yet.
                 */
                int cap;
                int held = nov_pilot_owned(pilot, item->id);

                if (w.max_ammo > 0) {
                    cap = (int)w.max_ammo *
                          pilot_weapon_count(pilot, store, w.id);
                } else {
                    cap = (int)item->max;
                }
                if (held >= cap) {
                    return NOV_BUY_BAY_FULL;
                }
            }
        }
    } else {
        if (item->mod_type == NOV_MOD_CARGO) {
            has_cargo_mod = 1;
            cargo_val = item->mod_val;
        }
        for (k = 0; k < 3; k++) {
            if (item->mod_type2[k] == NOV_MOD_CARGO) {
                has_cargo_mod = 1;
                cargo_val = item->mod_val2[k];
            }
        }
        if (has_cargo_mod) {
            if (cargo_val < 0) {
                if (cls == NULL || !cls->cargo_expandable) {
                    return NOV_BUY_FIXED_HOLD;
                }
                if (nov_pilot_cargo_free(pilot) < -(int)cargo_val) {
                    return NOV_BUY_NO_HOLD;
                }
            }
        } else if (nov_outf_find_mod(item, NOV_MOD_MAP, NULL)) {
            if (bought_map_here) {
                return NOV_BUY_MAP_DONE;
            }
        } else if (nov_outf_find_mod(item, NOV_MOD_CLEAN_RECORD, NULL)) {
            if (cleaned_record_here) {
                return NOV_BUY_RECORD_DONE;
            }
        }
    }

    if (nov_port_outfit_require_applies(item, spob, govts) &&
        (item->require[0] != 0u || item->require[1] != 0u)) {
        nov_u32 have[2];

        nov_port_player_contribute(store, cls, pilot, ranks, have);
        if ((item->require[0] & have[0]) != item->require[0] ||
            (item->require[1] & have[1]) != item->require[1]) {
            return NOV_BUY_REQUIRE;
        }
    }
    if (bits != NULL && item->availability[0] != '\0' &&
        !nov_bits_eval(bits, item->availability)) {
        return NOV_BUY_AVAILABILITY;
    }
    if ((nov_i32)pilot->credits < price) {
        return NOV_BUY_NO_CREDITS;
    }
    return NOV_BUY_OK;
}

/*
 * PE: FUN_0048ea70 [OutfitShopDialog] — match, its per-unit sell
 * guards; see nov_port.h.
 */
nov_port_sell_verdict nov_port_outfit_can_sell(const nov_store *store,
                                               const nov_ship_class *cls,
                                               const nov_pilot *pilot,
                                               const nov_outf *item,
                                               int qty,
                                               nov_i16 *dep_out)
{
    int owned;
    int after;
    int mass;
    int k;
    nov_i16 weap_id;

    if (dep_out != NULL) {
        *dep_out = -1;
    }
    if (item == NULL || pilot == NULL || qty < 1) {
        return NOV_SELL_NOT_OWNED;
    }
    owned = nov_pilot_owned(pilot, item->id);
    if (owned < qty) {
        return NOV_SELL_NOT_OWNED;
    }
    if ((item->flags & NOV_OUTF_FLAG_CANT_SELL) != 0) {
        return NOV_SELL_PERMANENT;
    }
    after = owned - qty;

    /*
     * A negative-mass item (a Mass Expansion) granted space the sale
     * takes back — the space must still be free (0048ea70's
     * FUN_00463470 check before each unit).
     */
    mass = nov_outf_mass_tons(item, cls != NULL ? cls->mass : 0);
    if (mass < 0 && pilot->free_mass + mass * qty < 0) {
        return NOV_SELL_NO_ROOM;
    }

    /*
     * A ModType-27 raiser cannot come out while the raised item would
     * exceed the cap the remaining raisers grant.
     */
    for (k = 0; k < 4; k++) {
        nov_i16 t = k == 0 ? item->mod_type : item->mod_type2[k - 1];
        nov_i16 v = k == 0 ? item->mod_val : item->mod_val2[k - 1];

        if (t == NOV_MOD_RAISE_MAX && v >= 128 && v < 0x280) {
            nov_type ty;
            const nov_res_ref *ref;
            const nov_u8 *blob;
            nov_u32 len = 0;
            nov_outf target;
            int excess;

            if (store == NULL || nov_type_parse("outf", &ty) != NOV_OK) {
                continue;
            }
            ref = nov_store_find(store, &ty, v);
            if (ref == NULL) {
                continue;
            }
            blob = nov_store_data(store, ref, &len);
            if (blob == NULL ||
                nov_outf_parse(&target, v, ref->name, blob, (size_t)len) !=
                    NOV_OK) {
                continue;
            }
            excess = nov_pilot_owned(pilot, v) - after * (int)target.max;
            if (excess > 0) {
                if (dep_out != NULL) {
                    *dep_out = v;
                }
                return NOV_SELL_RAISED_IN_USE;
            }
        }
    }

    /*
     * A launcher with MaxAmmo set cannot come out while the ammo aboard
     * no longer fits the remaining launchers. The PE counts a bay's
     * launched fighters too (FUN_004687b0 scan); none fly here yet.
     */
    weap_id = -1;
    if (item->mod_type == NOV_MOD_WEAPON) {
        weap_id = item->mod_val;
    } else {
        for (k = 0; k < 3; k++) {
            if (item->mod_type2[k] == NOV_MOD_WEAPON) {
                weap_id = item->mod_val2[k];
                break;
            }
        }
    }
    if (weap_id >= 128 && store != NULL) {
        nov_weap w;

        if (store_weap(store, weap_id, &w) && w.max_ammo > 0) {
            int ammo = 0;
            nov_i16 ammo_outf = -1;
            nov_i16 src = w.ammo_type;
            int excess;

            /*
             * The rounds aboard: the launcher's own count for a bay or
             * a self-feeding weapon, else the source weapon's.
             */
            if (src >= 0 && src < 256 && w.guidance != 99) {
                nov_weap srcw;

                if (store_weap(store, (nov_i16)(src + 128), &srcw)) {
                    ammo = nov_pilot_ammo_for_weapon(pilot, store, &srcw);
                }
            } else {
                ammo = nov_pilot_ammo_for_weapon(pilot, store, &w);
            }
            if (ammo < 0) {
                ammo = 0;
            }
            excess = ammo - after * (int)w.max_ammo;
            if (excess > 0) {
                int i;

                /* Name the ammo outfit for the message, if one exists. */
                for (i = 0; i < pilot->inv_count; i++) {
                    nov_outf o;
                    nov_i16 av;

                    if (inv_outf(pilot, store, i, &o) &&
                        nov_outf_find_mod(&o, NOV_MOD_AMMO, &av) &&
                        (av == weap_id ||
                         (src >= 0 && av == (nov_i16)(src + 128)))) {
                        ammo_outf = o.id;
                        break;
                    }
                }
                if (dep_out != NULL) {
                    *dep_out = ammo_outf;
                }
                return NOV_SELL_AMMO_LOADED;
            }
        }
    }
    return NOV_SELL_OK;
}

/*
 * Rounds held for a weapon that draws from an ammo outfit. -1 when the
 * weapon needs none.
 *
 * PE: FUN_00462ec0 [RebuildWeaponAmmo] — close, PE caches rounds in a
 * per-weapon array on the player record and rebuilds it from the
 * ModType 3 outfits; we count the owning outfit on demand.
 */
int nov_pilot_ammo_for_weapon(const nov_pilot *p,
                              const nov_store *store,
                              const struct nov_weap *w)
{
    nov_i16 src;
    int i;

    if (w == NULL || nov_weap_ammo_kind_of(w) != NOV_AMMO_FROM_WEAPON) {
        return -1; /* no ammo needed */
    }
    src = nov_weap_ammo_source(w);
    if (src < 0 || p == NULL || store == NULL) {
        return 0;
    }
    /*
     * The ammo supply is the outfit whose ModType is WEAPON and whose ModVal
     * points at the ammo weapon id.
     */
    for (i = 0; i < p->inv_count; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        if (p->inv[i].count <= 0) {
            continue;
        }
        (void)nov_type_parse("outf", &t);
        ref = nov_store_find(store, &t, p->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if ((item.mod_type == NOV_MOD_WEAPON ||
             item.mod_type == NOV_MOD_AMMO) &&
            item.mod_val == src) {
            return (int)p->inv[i].count;
        }
    }
    return 0;
}

/*
 * Spend rounds from the ammo stack. Returns how many were actually
 * available.
 *
 * TODO(RE): the pool is right — FUN_00462ec0 builds it from the
 * ModType 3 outfits — but the decrement site is not located. Find what
 * writes the player's per-weapon ammo array when a shot leaves the tube.
 */
int nov_pilot_consume_ammo(nov_pilot *p,
                           const nov_store *store,
                           const struct nov_weap *w,
                           int rounds)
{
    nov_i16 src;
    int i;
    int spent = 0;

    if (p == NULL || w == NULL || rounds <= 0 ||
        nov_weap_ammo_kind_of(w) != NOV_AMMO_FROM_WEAPON) {
        return 0;
    }
    src = nov_weap_ammo_source(w);
    if (src < 0 || store == NULL) {
        return 0;
    }
    for (i = 0; i < p->inv_count && spent < rounds; i++) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        if (p->inv[i].count <= 0) {
            continue;
        }
        (void)nov_type_parse("outf", &t);
        ref = nov_store_find(store, &t, p->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if ((item.mod_type == NOV_MOD_WEAPON ||
             item.mod_type == NOV_MOD_AMMO) &&
            item.mod_val == src) {
            int take = rounds - spent;
            if (take > p->inv[i].count) {
                take = p->inv[i].count;
            }
            p->inv[i].count = (nov_i16)(p->inv[i].count - take);
            spent += take;
        }
    }
    return spent;
}

/*
 * Fold one outfit's ModType into the assembled hull. Returns 1 when the
 * ModType was one of the numeric ones.
 *
 * Apply one (ModType, ModVal) pair to the hull.
 *
 * PE: none — PE never assembles a modified hull; each derived stat
 * rescans the inventory when it is asked for (GetMaxShield 00463550,
 * GetMaxArmor 004637a0, GetMaxFuel 00463a20).
 */
static int apply_one_stat_mod(nov_ship_class *cls, int mt, int mv)
{
    switch (mt) {
    case NOV_MOD_WEAPON:
        return append_weapon_slot(cls, (nov_i16)mv, 1);
    case NOV_MOD_CARGO:
        cls->cargo = (nov_i16)(cls->cargo + mv);
        return 1;
    case NOV_MOD_SHIELD:
        cls->shields = (nov_i16)(cls->shields + mv);
        return 1;
    case NOV_MOD_SHIELD_RECH:
        cls->shield_rech = (nov_i16)(cls->shield_rech + mv);
        return 1;
    case NOV_MOD_ARMOR_RECH:
        /* PE 004638e0: ModType 29 adds ModVal×0.001/frame, same units. */
        cls->armor_rech = (nov_i16)(cls->armor_rech + mv);
        return 1;
    case NOV_MOD_ARMOR:
        cls->armor = (nov_i16)(cls->armor + mv);
        return 1;
    case NOV_MOD_ACCEL:
        cls->accel = (nov_i16)(cls->accel + mv);
        return 1;
    case NOV_MOD_SPEED:
        cls->speed = (nov_i16)(cls->speed + mv);
        return 1;
    case NOV_MOD_TURN:
        cls->turn = (nov_i16)(cls->turn + mv);
        return 1;
    case NOV_MOD_FUEL:
        cls->fuel = (nov_i16)(cls->fuel + mv);
        return 1;
    default:
        return 0;
    }
}

/*
 * Fold every one of an outfit's four mod slots into the hull.
 *
 * PE: none — the assembled-hull model has no single PE counterpart; the
 * PE rescans the inventory per derived stat (see apply_one_stat_mod).
 * The four-slot loop mirrors how the PE's stat scanners read primary
 * plus the three secondary (ModType2/ModVal2) pairs uniformly.
 */
int nov_port_apply_outf(nov_ship_class *cls, const nov_outf *item)
{
    int applied = 0;
    int slot;

    if (cls == NULL || item == NULL) {
        return 0;
    }
    /*
     * Every one of the outfit's four mod slots contributes its base-stat
     * modifier — the PE applies them uniformly. Reading only the primary
     * dropped the Shield/Armor/Accel/Speed/Turn/Fuel mods that combo
     * outfits place in a secondary slot (ModType 8 alone is in a
     * secondary slot on 39 shipped outfits). #51.
     */
    for (slot = 0; slot < 4; slot++) {
        int mt = slot == 0 ? item->mod_type : item->mod_type2[slot - 1];
        int mv = slot == 0 ? item->mod_val : item->mod_val2[slot - 1];

        if (apply_one_stat_mod(cls, mt, mv)) {
            applied = 1;
        }
    }
    return applied;
}

/*
 * Reload the base hull and re-apply every owned outfit: the numeric
 * stats onto the class, the flag-like modifiers onto the pilot, and the
 * mass and hold ceilings that fall out of both.
 *
 * PE: FUN_0046d4b0 [RecomputePlayerOutfitState] — close, PE's pass
 * caches only the flag-like modifiers (bombs, inhibitors, govt
 * attitudes) and leaves the numbers to their own scans; ours folds the
 * two into one rebuild.
 */
int nov_port_rebuild_ship(nov_ship_class *out_cls,
                          const nov_store *store,
                          nov_i16 ship_id,
                          nov_pilot *pilot)
{
    nov_type t_ship;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_ship_class base;
    int i;
    int j;
    int mass_used = 0;
    nov_i16 smass;

    if (out_cls == NULL || store == NULL || ship_id < 128) {
        return NOV_ERR_ARG;
    }
    (void)nov_type_parse("ship", &t_ship);
    ref = nov_store_find(store, &t_ship, ship_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL ||
        nov_ship_parse(&base, ship_id, ref->name, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    smass = base.mass > 0 ? base.mass : base.free_mass;
    if (pilot != NULL) {
        pilot->has_iff = 0;
        pilot->has_density = 0;
        pilot->has_autorefuel = 0;
        pilot->has_fastjump = 0;
        pilot->has_grav_resist = 0;
        pilot->has_deadly_resist = 0;
        pilot->has_escape_pod = 0;
        pilot->has_autoeject = 0;
        pilot->has_mining_scoop = 0;
        pilot->has_repair_sys = 0;
        pilot->has_inertial_damp = 0;
        pilot->map_jumps = 0;
        pilot->hyper_speed_mod = 0;
        pilot->interference_mod = 0;
        pilot->marines = 0;
        pilot->murk_mod = 0;
        pilot->cloak_scan = 0;
        pilot->cloak_mod_val = 0;
        pilot->multi_jump = 0;
        pilot->jam[0] = 0;
        pilot->jam[1] = 0;
        pilot->jam[2] = 0;
        pilot->jam[3] = 0;
        pilot->ion_dissipate = 0;
        pilot->ion_capacity = 0;
        pilot->max_gun_mod = 0;
        pilot->max_tur_mod = 0;
        pilot->bomb_desc = -1;
        pilot->bomb_kind = 0;
        pilot->bomb_outf = -1;
        pilot->nonlethal_boom = -1;
        pilot->reinf_inhibit = NOV_REINF_NO_INHIBITOR;
        pilot->iff_scramble = -1;
        for (i = 0; i < pilot->inv_count; i++) {
            nov_type t_outf;
            const nov_res_ref *oref;
            const nov_u8 *oblob;
            nov_u32 olen = 0;
            nov_outf item;
            int c;
            (void)nov_type_parse("outf", &t_outf);
            oref = nov_store_find(store, &t_outf, pilot->inv[i].id);
            if (oref == NULL) {
                continue;
            }
            oblob = nov_store_data(store, oref, &olen);
            if (oblob == NULL ||
                nov_outf_parse(&item, pilot->inv[i].id, oref->name, oblob,
                               (size_t)olen) != NOV_OK) {
                continue;
            }
            c = (int)pilot->inv[i].count;
            c = (int)pilot->inv[i].count;
            /*
             * The PE applies EVERY one of an outfit's four mod slots
             * uniformly (each slot is a (ModType, ModVal) pair). We
             * used to read the primary slot alone, dropping any mod
             * that a combo outfit places in a secondary slot — the
             * shipped data puts Interference, Murk, Jam, IonDissipate
             * and MaxTurrets there. Run the whole per-mod handling once
             * per slot. #51.
             */
            {
                int slot;

                for (slot = 0; slot < 4; slot++) {
                    nov_i16 mt = slot == 0 ? item.mod_type
                                           : item.mod_type2[slot - 1];
                    nov_i16 mv = slot == 0 ? item.mod_val
                                           : item.mod_val2[slot - 1];

                if (mt == NOV_MOD_IFF) {
                    pilot->has_iff = 1;
                }
                if (mt == NOV_MOD_DENSITY_SCAN) {
                    pilot->has_density = 1;
                }
                if (mt == NOV_MOD_AUTOREFUEL) {
                    pilot->has_autorefuel = 1;
                }
                if (mt == NOV_MOD_FAST_JUMP) {
                    pilot->has_fastjump = 1;
                }
                /*
                 * The rest of the Bible's ModType table. Flags for the ones
                 * documented as having no ModVal; ModVal x count for the ones
                 * that scale, since owning two of an outfit doubles its effect.
                 */
                switch (mt) {
                case NOV_MOD_GRAVITY_RESIST:
                    pilot->has_grav_resist = 1;
                    break;
                case NOV_MOD_DEADLY_RESIST:
                    pilot->has_deadly_resist = 1;
                    break;
                case NOV_MOD_ESCAPE_POD:
                    pilot->has_escape_pod = 1;
                    break;
                case NOV_MOD_AUTOEJECT:
                    /*
                     * PE FUN_00464700 is a bare presence walk over the
                     * outfits and nothing more — it does not check for the
                     * escape pod the Bible says is required. Its one caller
                     * is the ship-destroyed handler, so the flag is all
                     * there is. Recording it the same way.
                     */
                    pilot->has_autoeject = 1;
                    break;
                case NOV_MOD_MINING_SCOOP:
                    pilot->has_mining_scoop = 1;
                    break;
                case NOV_MOD_REPAIR_SYS:
                    pilot->has_repair_sys = 1;
                    break;
                case NOV_MOD_INERTIAL_DAMP:
                    pilot->has_inertial_damp = 1;
                    break;
                case NOV_MOD_MAP:
                    if (mv > pilot->map_jumps) {
                        pilot->map_jumps = mv;
                    }
                    break;
                case NOV_MOD_HYPER_SPEED:
                    pilot->hyper_speed_mod += mv * c;
                    break;
                case NOV_MOD_INTERFERENCE:
                    pilot->interference_mod += mv * c;
                    break;
                case NOV_MOD_MARINES:
                    /* Positive marines fight as strength; negative ModVals
                     * are a flat percentage bonus applied after the odds. */
                    if (mv >= 0) {
                        pilot->marines += mv * c;
                    } else {
                        pilot->marines_flat += -(int)mv * c;
                    }
                    break;
                case NOV_MOD_MURK:
                    pilot->murk_mod += mv * c;
                    break;
                case NOV_MOD_CLOAK_SCAN:
                    pilot->cloak_scan |= mv;
                    break;
                case NOV_MOD_CLOAK:
                    /* The nibbles do not add; the best device wins. */
                    if (mv > pilot->cloak_mod_val) {
                        pilot->cloak_mod_val = mv;
                    }
                    break;
                case NOV_MOD_MULTI_JUMP:
                    pilot->multi_jump += mv * c;
                    break;
                case NOV_MOD_JAM1:
                case NOV_MOD_JAM2:
                case NOV_MOD_JAM3:
                case NOV_MOD_JAM4:
                    pilot->jam[mt - NOV_MOD_JAM1] +=
                        mv * c;
                    break;
                case NOV_MOD_ION_DISSIPATE:
                    pilot->ion_dissipate += mv * c;
                    break;
                case NOV_MOD_ION_ABSORB:
                    pilot->ion_capacity += mv * c;
                    break;
                case NOV_MOD_MAX_GUNS:
                    pilot->max_gun_mod += mv * c;
                    break;
                case NOV_MOD_MAX_TURRETS:
                    pilot->max_tur_mod += mv * c;
                    break;
                case NOV_MOD_BOMB:
                    /* PE 0046d4b0: only a ModVal above zero arms it. */
                    if (mv > 0) {
                        pilot->bomb_desc = mv;
                        pilot->bomb_kind = 1;
                        pilot->bomb_outf = item.id;
                    }
                    break;
                case NOV_MOD_NONLETHAL_BOMB:
                    pilot->nonlethal_boom = mv;
                    /* A lethal bomb already aboard takes precedence. */
                    if (pilot->bomb_kind < 1) {
                        pilot->bomb_kind = 2;
                        pilot->bomb_outf = item.id;
                    }
                    break;
                case NOV_MOD_REINF_INHIBIT:
                    /* -1 is a real value ("everyone"), so the unset marker
                     * has to be something else. */
                    pilot->reinf_inhibit = mv;
                    break;
                case NOV_MOD_IFF_SCRAMBLE:
                    pilot->iff_scramble = mv;
                    break;
                default:
                    break;
                }
                }
            }
            mass_used += nov_outf_mass_tons(&item, smass) * c;
            for (j = 0; j < c; j++) {
                (void)nov_port_apply_outf(&base, &item);
            }
        }
    }
    *out_cls = base;
    if (pilot != NULL) {
        int cap = (int)base.cargo;
        int used;
        if (cap < 0) {
            cap = -cap;
        }
        /*
         * A hold that shrank below what is aboard jettisons the
         * overflow (PE FUN_0046d4b0): every commodity and jünk count is
         * scaled by capacity/used and truncated, so installing an outfit
         * that eats cargo space really does throw goods overboard.
         */
        used = nov_pilot_cargo_used(pilot);
        if (used > cap && used > 0) {
            float f = (float)cap / (float)used;
            int k;

            for (k = 0; k < 6; k++) {
                pilot->cargo[k] = (int)((float)pilot->cargo[k] * f);
                if (pilot->cargo[k] < 0) {
                    pilot->cargo[k] = 0;
                }
            }
            for (k = 0; k < NOV_JUNK_MAX; k++) {
                pilot->junk[k] = (nov_i16)((float)pilot->junk[k] * f);
                if (pilot->junk[k] < 0) {
                    pilot->junk[k] = 0;
                }
            }
        }
        pilot->cargo_cap = cap;
        pilot->free_mass = (int)base.free_mass - mass_used;
        if (pilot->free_mass < 0) {
            pilot->free_mass = 0;
        }
    }
    return NOV_OK;
}

/*
 * Drop everything that does not follow you onto a new hull.
 *
 * Bible oütf Flags 0x0004 marks an outfit persistent — it stays with
 * you when you trade ships — and 0x0020 does the same for a hull swap a
 * mission's set expression forces. `by_mission` picks which bit
 * applies; the PE tests them at the two different sites. Everything
 * else is left with the old ship.
 *
 * Returns how many stacks were kept. The caller still has to rebuild
 * the ship stats: the kept outfits take mass and modify the new hull
 * exactly as they did the old one.
 *
 * PE: FUN_00423fa0 / FUN_00492f30 — close, their persistent-outfit
 * sweep; the PE walks its 512-slot owned table in place.
 */
int nov_pilot_keep_persistent(nov_pilot *p,
                              const nov_store *store,
                              int by_mission)
{
    nov_type t;
    int i;
    int n = 0;
    nov_u16 want = by_mission ? (nov_u16)(NOV_OUTF_FLAG_PERSISTENT |
                                          NOV_OUTF_FLAG_PERSIST_MISN)
                              : (nov_u16)NOV_OUTF_FLAG_PERSISTENT;

    if (p == NULL) {
        return 0;
    }
    if (store == NULL || nov_type_parse("outf", &t) != NOV_OK) {
        /* Nothing to consult: the old behaviour, everything goes. */
        memset(p->inv, 0, sizeof(p->inv));
        p->inv_count = 0;
        return 0;
    }
    for (i = 0; i < p->inv_count; i++) {
        const nov_res_ref *ref = nov_store_find(store, &t, p->inv[i].id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;

        if (p->inv[i].count <= 0 || ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, p->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if ((item.flags & want) == 0) {
            continue;
        }
        p->inv[n] = p->inv[i];
        n++;
    }
    for (i = n; i < NOV_PORT_INV_MAX; i++) {
        memset(&p->inv[i], 0, sizeof(p->inv[i]));
    }
    p->inv_count = n;
    return n;
}

/*
 * What the yard allows for the bare hull.
 *
 * PE: FUN_00469100 [TradeInValue] — subset, its hull term only.
 */
int nov_port_trade_in_value(const nov_ship_class *current)
{
    /*
     * PE 00469100: cost * 0.25 (_DAT_005757f0), truncated. Every
     * float-to-int in this binary truncates toward zero, so a hull
     * costing 999999 allows 249999, not 250000.
     */
    if (current == NULL || current->cost <= 0) {
        return 0;
    }
    return (int)((float)current->cost * 0.25f);
}

/*
 * The outfit that supplies a stock weapon, and what it costs.
 *
 * PE: none — a reverse lookup for our stock-weapon seeding; PE's
 * trade-in reads the owned-outfit table directly.
 */
static int outf_price_for_weap(const nov_store *store,
                               nov_i16 weap_id,
                               nov_i16 ship_mass,
                               nov_i16 *out_outf_id)
{
    nov_type t;
    int id;
    if (store == NULL || weap_id < 128) {
        return 0;
    }
    (void)nov_type_parse("outf", &t);
    for (id = 128; id < 640; id++) {
        const nov_res_ref *ref = nov_store_find(store, &t, (nov_i16)id);
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, (nov_i16)id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            continue;
        }
        if (item.mod_type == NOV_MOD_WEAPON && item.mod_val == weap_id) {
            if (out_outf_id) {
                *out_outf_id = item.id;
            }
            return (int)nov_outf_price(&item, ship_mass);
        }
    }
    return 0;
}

/*
 * Hull plus everything installed, at half what each is worth today.
 *
 * PE: FUN_00469100 [TradeInValue] — match. A quarter of the hull's Cost,
 * then half of every owned outfit's *current* value: the PE re-prices
 * each one through OutfitPrice against the hull it is bolted to, so a
 * mass-proportional outfit (Flags 0x0200) is worth what it would cost
 * on this ship rather than what you paid on the last one. The skip is
 * the byte at outf+0x378, which the loader (004bf5xx) sets from Flags
 * 0x0004 — the PERSISTENT bit, not the 0x0008 can't-sell this read as
 * before the loader was checked: a persistent outfit comes with you to
 * the new ship, so it is not part of the trade. The running total is
 * truncated at each step.
 */
int nov_port_trade_in_full(const nov_ship_class *current,
                           const nov_pilot *pilot,
                           const nov_store *store)
{
    int trade;
    int i;
    nov_type t;
    nov_i16 mass_field = current != NULL ? current->mass : 0;

    trade = nov_port_trade_in_value(current);
    if (pilot == NULL) {
        return trade;
    }
    if (store == NULL || nov_type_parse("outf", &t) != NOV_OK) {
        /*
         * No resources to re-price against — fall back to what was paid.
         * Only the synthetic fixtures land here.
         */
        for (i = 0; i < pilot->inv_count; i++) {
            int c = (int)pilot->inv[i].count;
            int p = (int)pilot->inv[i].unit_price;

            if (c > 0 && p > 0) {
                trade = (int)((float)trade + (float)p * (float)c * 0.5f);
            }
        }
        return trade;
    }
    /* Inventory includes stock weapons when seeded via nov_pilot_seed_stock. */
    for (i = 0; i < pilot->inv_count; i++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_outf item;
        int c = (int)pilot->inv[i].count;
        int p;

        if (c <= 0) {
            continue;
        }
        ref = nov_store_find(store, &t, pilot->inv[i].id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_outf_parse(&item, pilot->inv[i].id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if ((item.flags & NOV_OUTF_FLAG_PERSISTENT) != 0) {
            continue;
        }
        p = (int)nov_outf_price(&item, mass_field);
        if (p > 0) {
            trade = (int)((float)trade + (float)p * (float)c * 0.5f);
        }
    }
    return trade;
}

/*
 * What selling one unit back returns.
 *
 * Half the RAW OutfitPrice, truncated — an outfit priced 999 refunds
 * 499. The note here used to say "the shelf price it just ran through
 * AdjustPrice", which is wrong the same way the buy path was: 0048ffd8
 * calls AdjustPrice and the very next instruction reloads EAX from
 * 0049000b's OutfitPrice, so the adjusted figure is dead. The 0.5 is the
 * double at 0x00575940 and the conversion is the truncate idiom.
 *
 * One arm is missing, and it needs state this function does not have:
 * the PE snapshots each owned count when the outfitter opens, and an
 * outfit whose count now EXCEEDS that snapshot refunds at FULL price
 * (0049002a jumps past the halving). So selling back something bought in
 * the same visit costs nothing in the original and half its value here.
 *
 * PE: FUN_0048ea70 [OutfitShopDialog] — close, its halving arm only.
 */
int nov_port_sell_refund(nov_i32 unit_price)
{
    if (unit_price <= 0) {
        return 0;
    }
    return (int)((float)unit_price * 0.5f);
}

/*
 * Push a hull's standard weapons into the inventory, valued through the
 * outfit that supplies them, so a trade-in counts them.
 *
 * PE: none — PE leaves stock weapons on the hull record and values them
 * in place; the inventory round-trip is ours.
 */
void nov_pilot_seed_stock(nov_pilot *p,
                          const nov_store *store,
                          const nov_ship_class *cls)
{
    int i;
    nov_i16 mass;
    if (p == NULL || store == NULL || cls == NULL) {
        return;
    }
    mass = cls->mass > 0 ? cls->mass : cls->free_mass;
    for (i = 0; i < NOV_SHIP_MAX_WEAPONS; i++) {
        nov_i16 wid = cls->weapons[i].weap_id;
        int cnt = cls->weapons[i].count > 0 ? (int)cls->weapons[i].count : 0;
        nov_i16 oid = 0;
        int unit;
        if (wid < 128 || cnt <= 0) {
            continue;
        }
        unit = outf_price_for_weap(store, wid, mass, &oid);
        if (unit > 0 && oid >= 128) {
            (void)nov_pilot_add_outf(p, oid, cnt, (nov_i32)unit);
        }
    }
}

/*
 * Fuel units the Recharge button buys, given the tank and the purse.
 * One credit per unit, partial fills allowed, free where dominated.
 *
 * PE: FUN_00491f30 [SpaceportDialog] — match, its Recharge branch.
 */
int nov_port_refuel_units(int fuel, int max_fuel, int credits, int dominated)
{
    int deficit = max_fuel - fuel;

    if (deficit <= 0) {
        return 0;
    }
    if (dominated) {
        return deficit;
    }
    if (credits < 0) {
        credits = 0;
    }
    return deficit < credits ? deficit : credits;
}

/*
 * PE: FUN_00469030 — match.
 *
 * Written as the PE writes it: a run of independent tests from mildest
 * to deadliest, each overwriting the last. The rungs double from 100
 * except the first two, and the top is open — 25600 points and beyond
 * all read "Frightening".
 */
int nov_pilot_rating_index(int rating_points)
{
    int idx = (rating_points > 0) ? 1 : 0;

    if (rating_points > 99) {
        idx = 2;
    }
    if (rating_points > 199) {
        idx = 3;
    }
    if (rating_points > 399) {
        idx = 4;
    }
    if (rating_points > 799) {
        idx = 5;
    }
    if (rating_points > 1599) {
        idx = 6;
    }
    if (rating_points > 3199) {
        idx = 7;
    }
    if (rating_points > 6399) {
        idx = 8;
    }
    if (rating_points > 12799) {
        idx = 9;
    }
    if (rating_points > 25599) {
        idx = 10;
    }
    return idx;
}

/*
 * PE: FUN_00465af0 [DrawCredits] — match; see nov_port.h for the bands.
 */
char *nov_fmt_credits(int amount, char *out, size_t out_sz)
{
    if (out == NULL || out_sz == 0) {
        return out;
    }
    if (amount < 1000) {
        /* Negatives land here too, exactly as the PE's `< 1000` does. */
        (void)snprintf(out, out_sz, "%d", amount);
    } else if (amount < 1000000) {
        (void)snprintf(out, out_sz, "%d,%03d", amount / 1000, amount % 1000);
    } else {
        (void)snprintf(out, out_sz, "%d.%02dM", amount / 1000000,
                       (amount % 1000000) / 10000);
    }
    return out;
}
