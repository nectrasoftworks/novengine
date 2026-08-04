#include "nov_escort.h"

#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * PE: FUN_00469760 — match, its escort sweep: only a hull whose class
 * AiType is below 3 adds its Cargo, so the freighter wingmen carry for
 * you and the warships do not. The 32000 clamp is the caller's, taken
 * with the player's own hold.
 */
int nov_escort_cargo_capacity(const nov_escort_fleet *f,
                              const nov_store *store)
{
    nov_type t;
    int i;
    int total = 0;

    if (f == NULL || store == NULL ||
        nov_type_parse("ship", &t) != NOV_OK) {
        return 0;
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_ship_class cls;

        if (!f->slots[i].used) {
            continue;
        }
        ref = nov_store_find(store, &t, f->slots[i].ship_id);
        if (ref == NULL) {
            continue;
        }
        blob = nov_store_data(store, ref, &len);
        if (blob == NULL ||
            nov_ship_parse(&cls, f->slots[i].ship_id, ref->name, blob,
                           (size_t)len) != NOV_OK) {
            continue;
        }
        if (cls.inherent_ai >= 3) {
            continue;
        }
        total += (int)cls.cargo;
    }
    return total;
}

/*
 * Empty the roster.
 *
 * PE: none — PE keeps one global 16-slot roster; ours is caller-owned
 * and holds the six the hire gate allows.
 */
void nov_escort_init(nov_escort_fleet *f)
{
    if (f == NULL) {
        return;
    }
    memset(f, 0, sizeof(*f));
}

/*
 * Is there room for one more escort?
 *
 * PE: FUN_00468920 [CanHireEscort] — close. The limit of six is the
 * PE's, but what it counts is not what we count. The PE sweeps the live
 * ship array and counts ships that are alive, parented to the player
 * (+0x9a == 0), in escort state (+0x88 == 6) and NOT linked to a mission
 * (+0xc8d2 == -1). So a mission's escort does not use up a hire slot,
 * and a roster entry with no ship in the sky does not either. We count
 * roster entries, which is neither.
 */
int nov_escort_can_hire(const nov_escort_fleet *f)
{
    /* PE FUN_00468920: return 1 if fewer than 6 escort-capable ships. */
    if (f == NULL) {
        return 0;
    }
    return f->count < NOV_ESCORT_MAX ? 1 : 0;
}

/*
 * Take on an escort, charging the player a TENTH of the hull's adjusted
 * price. The hire arm subtracts AdjustPrice(cost) x 0.1 (0x00575950 =
 * 0.1, through the truncate idiom), not the full price — the same tenth
 * a sold escort refunds (nov_escort_settle_orders) — and re-rolls the
 * hull's hire availability afterward. We charged a quarter with a
 * 1000-credit floor.
 *
 * PE: FUN_00492f30 [ShipyardDialog] — match, its hire-mode charge.
 */
int nov_escort_hire(nov_escort_fleet *f,
                    const nov_store *store,
                    nov_i16 ship_id,
                    int cost,
                    int *credits)
{
    int i;
    nov_type t_ship;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_ship_class cls;
    int price = cost;

    if (f == NULL || ship_id < 128 || !nov_escort_can_hire(f)) {
        return -1;
    }
    memset(&cls, 0, sizeof(cls));
    snprintf(cls.name, sizeof(cls.name), "escort %d", (int)ship_id);
    if (store != NULL) {
        (void)nov_type_parse("ship", &t_ship);
        ref = nov_store_find(store, &t_ship, ship_id);
        if (ref != NULL) {
            blob = nov_store_data(store, ref, &len);
            if (blob != NULL) {
                (void)nov_ship_parse(&cls, ship_id, ref->name, blob, (size_t)len);
            }
        }
    }
    if (price <= 0) {
        /* A tenth of the hull's cost, truncated (PE 0x00575950). */
        price = cls.cost > 0 ? (int)((float)cls.cost * 0.1f) : 1000;
        if (price < 1) {
            price = 1;
        }
    }
    if (credits != NULL) {
        if (*credits < price) {
            return -1;
        }
        *credits -= price;
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        if (!f->slots[i].used) {
            f->slots[i].used = 1;
            f->slots[i].ship_id = ship_id;
            f->slots[i].hire_cost = price;
            snprintf(f->slots[i].name, sizeof(f->slots[i].name), "%.63s",
                     cls.name[0] ? cls.name : "Escort");
            f->count++;
            return i;
        }
    }
    return -1;
}

/*
 * Let a slot go.
 *
 * PE: FUN_00440aa0 [DismissEscort] — close, PE also clears the ship's
 * parent, restores its default AiType and sends it out of the system;
 * that half is the traffic layer's.
 */
int nov_escort_dismiss(nov_escort_fleet *f, int slot)
{
    if (f == NULL || slot < 0 || slot >= NOV_ESCORT_MAX) {
        return 0;
    }
    if (!f->slots[slot].used) {
        return 0;
    }
    f->slots[slot].used = 0;
    memset(f->slots[slot].name, 0, sizeof(f->slots[slot].name));
    f->slots[slot].ship_id = 0;
    f->slots[slot].hire_cost = 0;
    if (f->count > 0) {
        f->count--;
    }
    return 1;
}

/*
 * Slot index of the n-th escort in list order.
 *
 * PE: none — the DLOG 1012 list control does this for PE.
 */
int nov_escort_nth_used(const nov_escort_fleet *f, int n)
{
    int i;
    int k = 0;
    if (f == NULL || n < 0) {
        return -1;
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        if (!f->slots[i].used) {
            continue;
        }
        if (k == n) {
            return i;
        }
        k++;
    }
    return -1;
}

/*
 * Dismiss by list position, which is what the escort dialog selects.
 *
 * PE: none. FUN_00446150 is the MISSION dialog — its item 5 is Abort
 * Mission (docking the legal record by 5 x mission+0x1e per system),
 * which releases mission-linked ships and only resembles dismissal.
 * There is no PE anchor for dismissing a hired escort by list index.
 */
int nov_escort_dismiss_nth(nov_escort_fleet *f, int n)
{
    int slot = nov_escort_nth_used(f, n);
    if (slot < 0) {
        return 0;
    }
    return nov_escort_dismiss(f, slot);
}

/*
 * Put the roster into the system as friendly wingmen, re-forming rather
 * than stacking so a leave-and-return does not leave ghosts.
 *
 * TODO(RE): find the PE site that instantiates the escort roster into
 * system traffic on entry — the roster itself is the 16 × 0x14 table the
 * hire gate FUN_00468920 counts, and the ring formation here is ours.
 */
int nov_escort_spawn_in_space(nov_escort_fleet *f,
                              nov_traffic *t,
                              const nov_store *store,
                              float px,
                              float py)
{
    int i;
    int n = 0;
    if (f == NULL || t == NULL || store == NULL) {
        return 0;
    }
    /*
     * Re-form, do not stack: despawn any prior wingmen (role=1) so leave/hyper
     * re-spawn does not leave ghost escorts (PLAY-GAPS leave fix).
     */
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        if (t->npcs[i].alive && t->npcs[i].role == 1) {
            nov_traffic_despawn(t, i);
        }
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        float ang;
        float x;
        float y;
        if (!f->slots[i].used) {
            continue;
        }
        ang = (float)i * (float)(2.0 * M_PI / (double)NOV_ESCORT_MAX);
        x = px + cosf(ang) * 120.0f;
        y = py + sinf(ang) * 120.0f;
        {
            /*
             * Dress the slot the spawn actually filled. Scanning the pool
             * for a matching hull found an older ship of the same class in
             * a higher slot and made a wingman out of somebody else's
             * trader.
             */
            int k = nov_traffic_spawn_ship(t, store, f->slots[i].ship_id, x,
                                           y, ang * (float)(180.0 / M_PI));
            if (k >= 0) {
                t->npcs[k].fof = NOV_FOF_FRIENDLY;
                t->npcs[k].role = 1;
                t->npcs[k].ai_type = NOV_AITYPE_PLAYER_ESCORT;
                t->npcs[k].ai_state = NOV_AI_CRUISE;
                snprintf(t->npcs[k].name, sizeof(t->npcs[k].name),
                         "Escort %s", f->slots[i].name);
                n++;
            }
        }
    }
    return n;
}

/*
 * Load an escort's hull class. The PE reads it straight out of the
 * resident ship table; we fetch and parse.
 *
 * PE: none — resource plumbing.
 */
static int nov_escort_ship_class(nov_ship_class *out,
                                 const nov_store *store,
                                 nov_i16 ship_id)
{
    nov_type t_ship;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || store == NULL ||
        nov_type_parse("ship", &t_ship) != NOV_OK) {
        return NOV_ERR_ARG;
    }
    ref = nov_store_find(store, &t_ship, ship_id);
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL) {
        return NOV_ERR_IO;
    }
    return nov_ship_parse(out, ship_id, ref->name, blob, (size_t)len);
}

/*
 * PE: FUN_004229d0 — subset, the sell and upgrade sweeps.
 *
 * Two separate passes in the PE, sell then upgrade, and each reads the
 * hull's cost from the ship class rather than any trade-in fraction —
 * an escort sold off returns what it cost, which is why the string is
 * "sold for a profit of".
 */
int nov_escort_settle_orders(nov_escort_fleet *f,
                             const nov_store *store,
                             int shipyard_here,
                             int *io_credits,
                             int *out_sold,
                             int *out_upgraded)
{
    int i;
    int sold = 0;
    int upgraded = 0;

    if (out_sold != NULL) {
        *out_sold = 0;
    }
    if (out_upgraded != NULL) {
        *out_upgraded = 0;
    }
    if (f == NULL || store == NULL || !shipyard_here) {
        return 0;
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        nov_escort_slot *sl = &f->slots[i];
        nov_ship_class cls;

        if (!sl->used || !sl->sell_off) {
            continue;
        }
        if (nov_escort_ship_class(&cls, store, sl->ship_id) != NOV_OK) {
            continue;
        }
        if (io_credits != NULL) {
            /*
             * Bible EscSellValue, not the purchase price: a sold escort
             * pays what its class is worth secondhand, defaulting to a
             * tenth of the hull's cost.
             */
            *io_credits += (int)nov_ship_escort_sell_value(&cls);
        }
        memset(sl, 0, sizeof(*sl));
        if (f->count > 0) {
            f->count--;
        }
        sold++;
    }
    for (i = 0; i < NOV_ESCORT_MAX; i++) {
        nov_escort_slot *sl = &f->slots[i];
        nov_ship_class cls;

        if (!sl->used || !sl->upgrade) {
            continue;
        }
        if (nov_escort_ship_class(&cls, store, sl->ship_id) != NOV_OK) {
            continue;
        }
        /*
         * The upgrade only happens when the class HAS one (Bible
         * UpgradeTo; the PE's own dialog greys the order out otherwise),
         * and it costs EscUpgrdCost — not the price of a new hull.
         */
        if (cls.upgrade_to < 128) {
            sl->upgrade = 0;
            continue;
        }
        /*
         * The upgrade only fires when the player can AFFORD it, and the
         * order flag clears on success alone (PE FUN_004229d0): an
         * unaffordable upgrade is left standing, not run into negative
         * credits, and retries next visit.
         */
        if (io_credits != NULL) {
            if (*io_credits < (int)cls.upgrade_cost) {
                continue;
            }
            *io_credits -= (int)cls.upgrade_cost;
        }
        /* The escort becomes the better ship. */
        sl->ship_id = cls.upgrade_to;
        {
            nov_ship_class up;

            if (nov_escort_ship_class(&up, store, sl->ship_id) == NOV_OK) {
                snprintf(sl->name, sizeof(sl->name), "%.63s", up.name);
            }
        }
        sl->upgrade = 0;
        upgraded++;
    }
    if (out_sold != NULL) {
        *out_sold = sold;
    }
    if (out_upgraded != NULL) {
        *out_upgraded = upgraded;
    }
    return sold + upgraded;
}
