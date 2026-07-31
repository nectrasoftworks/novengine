#include "nov_escort.h"

#include "nov_rmap.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void nov_escort_init(nov_escort_fleet *f)
{
    if (f == NULL) {
        return;
    }
    memset(f, 0, sizeof(*f));
}

int nov_escort_can_hire(const nov_escort_fleet *f)
{
    /* PE FUN_00468920: return 1 if fewer than 6 escort-capable ships. */
    if (f == NULL) {
        return 0;
    }
    return f->count < NOV_ESCORT_MAX ? 1 : 0;
}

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
        price = cls.cost > 0 ? (int)(cls.cost / 4) : 10000;
        if (price < 1000) {
            price = 1000;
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

int nov_escort_dismiss_nth(nov_escort_fleet *f, int n)
{
    int slot = nov_escort_nth_used(f, n);
    if (slot < 0) {
        return 0;
    }
    return nov_escort_dismiss(f, slot);
}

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
        if (nov_traffic_spawn_ship(t, store, f->slots[i].ship_id, x, y,
                                   ang * (float)(180.0 / M_PI)) == NOV_OK) {
            /* Mark last spawned NPC as escort wingman. */
            int k;
            for (k = NOV_MAX_NPCS - 1; k >= 0; k--) {
                if (t->npcs[k].alive && t->npcs[k].ship_id == f->slots[i].ship_id &&
                    t->npcs[k].role == 0) {
                    t->npcs[k].fof = NOV_FOF_FRIENDLY;
                    t->npcs[k].role = 1;
                    t->npcs[k].ai_type = NOV_AITYPE_PLAYER_ESCORT;
                    t->npcs[k].ai_state = NOV_AI_CRUISE;
                    snprintf(t->npcs[k].name, sizeof(t->npcs[k].name), "Escort %s",
                             f->slots[i].name);
                    n++;
                    break;
                }
            }
        }
    }
    return n;
}
