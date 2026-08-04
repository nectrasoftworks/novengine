/*
 * The world-side control-bit set-expression effects: changing the
 * player's ship, moving them between systems, renaming the ship, and
 * destroying or regenerating a stellar.
 *
 * These live in their own translation unit because they want the app's
 * globals — nov_app_state.h's `store`, `g_sim`, `galaxy` — and every
 * other candidate file takes those same names as parameters, where the
 * globals would shadow them.
 *
 * PE: FUN_00449370's C/E/H, M/N, T and Y/U arms; the seam that reaches
 * them from core is nov_scriptfx.h.
 */
#include "nov_app.h"
#include "nov_app_state.h"
#include "nov_notify.h"
#include "nov_rnd.h"
#include "nov_scriptfx.h"
#include "nov_strl.h"

#include <stdio.h>
#include <string.h>

/*
 * Cxxx / Exxx / Hxxx: change the player's ship.
 *
 * The three differ only in what becomes of the outfit rack. C keeps
 * everything and adds nothing; E keeps everything and adds the hull's
 * own defaults; H keeps only the outfits flagged persistent and then
 * adds the defaults. The PE's H test is `flags & 0x24` — Bible 0x0004
 * or 0x0020 — which is nov_pilot_keep_persistent's mission case.
 *
 * PE: FUN_00449370 cases 'C', 'E', 'H' — match, bar its per-outfit Max
 * clamp, which nov_pilot_add_outf already applies on the way in.
 */
static void scriptfx_change_ship(nov_i16 hull_id, char how)
{
    if (hull_id < 128 || hull_id > 895) {
        return;
    }
    if (how == 'H') {
        (void)nov_pilot_keep_persistent(&g_sim.pilot, &store, 1);
    }
    g_sim.player.id = hull_id;
    if (nov_port_rebuild_ship(&g_sim.player.cls, &store, hull_id,
                              &g_sim.pilot) != NOV_OK) {
        return;
    }
    if (how == 'E' || how == 'H') {
        int k;

        /* The hull's own weapons and outfits come with it. */
        nov_pilot_seed_stock(&g_sim.pilot, &store, &g_sim.player.cls);
        for (k = 0; k < 8; k++) {
            nov_i16 oid = g_sim.player.cls.default_outf_id[k];
            int cnt = (int)g_sim.player.cls.default_outf_count[k];

            if (oid >= 128 && cnt > 0) {
                (void)nov_pilot_add_outf(&g_sim.pilot, oid, cnt, 0);
            }
        }
        (void)nov_port_rebuild_ship(&g_sim.player.cls, &store, hull_id,
                                    &g_sim.pilot);
    }
    nov_combat_free(&g_sim.combat);
    nov_combat_init(&g_sim.combat);
    (void)nov_combat_load_ship(&g_sim.combat, &store, &g_sim.player.cls);
    /*
     * The swap does NOT heal you. The PE's C/E/H arm ends with the
     * rebuild and then, only while the ship still reads as disabled,
     * nudges armour up in fixed steps:
     *
     *   while (IsDisabled(player) && player[0x58] < GetMaxArmor(player))
     *       player[0x58] += _DAT_00575530;
     *
     * The step loop lifts armour only until the ship just CLEARS its
     * disable threshold (armour/max >= the hull's fraction), never to
     * full, and it never clamps armour or shields DOWN — a swap to a
     * weaker hull leaves the old armour figure standing. Shields and
     * fuel are never touched. Calling nov_player_vitals_init here
     * recharged, repaired and refuelled the player every hull change.
     */
    {
        float need = g_sim.vitals.max_armor *
                     nov_ship_disable_armor_frac(&g_sim.player.cls);

        if (g_sim.vitals.max_armor > 0.0f && g_sim.vitals.armor < need) {
            g_sim.vitals.armor = need + 1.0f;
        }
        if (g_sim.vitals.armor > 0.0f) {
            g_sim.vitals.alive = 1;
        }
    }
    nov_notify("You are now flying a %s.", g_sim.player.cls.name);
}

/*
 * Txxx: rename the ship from a random line of STR# xxx, with the old
 * name put back wherever the line has a '*'.
 *
 * PE: FUN_00449370 case 'T' — match.
 */
static void scriptfx_rename_ship(nov_i16 str_id)
{
    char line[128];
    char out[64];
    size_t n = 0;
    size_t i;
    nov_strl l;

    if (str_id < 128 || nov_strl_load(&l, &store, str_id) != NOV_OK ||
        l.count <= 0) {
        return;
    }
    snprintf(line, sizeof(line), "%.127s",
             nov_strl_get(&l, nov_rnd(l.count) + 1));
    if (line[0] == '\0') {
        return;
    }
    out[0] = '\0';
    for (i = 0; line[i] != '\0' && n + 1 < sizeof(out); i++) {
        if (line[i] == '*') {
            const char *old = g_sim.pilot.ship_name;

            while (*old != '\0' && n + 1 < sizeof(out)) {
                out[n++] = *old++;
            }
        } else {
            out[n++] = line[i];
        }
    }
    out[n] = '\0';
    snprintf(g_sim.pilot.ship_name, sizeof(g_sim.pilot.ship_name), "%s", out);
}

/*
 * Yxxx / Uxxx: destroy or regenerate a stellar. Both go through the
 * world's own destruction and regeneration state, so the day tick's
 * DeadTime countdown and OnRegen string carry on from here.
 *
 * PE: FUN_00449370 case 'Y' — match. Like case 'U' (#93), it indexes the
 * GLOBAL spöb array by id - 0x80, so it reaches any stellar in the
 * galaxy; the pilot's life map carries a kill in a system not currently
 * loaded. The explosion the PE also spawns for an in-system stellar is
 * driven from our damage side rather than the script.
 */
static void scriptfx_destroy_spob(nov_i16 spob_id)
{
    int i;
    int seen = 0;

    for (i = 0; i < g_sim.world.stellar_count; i++) {
        nov_stellar *st = &g_sim.world.stellars[i];

        if (st->valid && st->spob.id == spob_id) {
            seen = 1;
            if (!st->destroyed) {
                st->armour = 0;
                st->destroyed = 1;
                st->regen_days =
                    st->spob.dead_time < 0 ? 1 : st->spob.dead_time;
            }
            nov_pilot_set_spob_dead(
                &g_sim.pilot, spob_id,
                st->spob.dead_time < 0
                    ? (nov_i16)-1
                    : (nov_i16)(st->regen_days + 1));
        }
    }
    /*
     * The PE indexes the GLOBAL spöb table, so a stellar outside the
     * loaded system dies too; the pilot's life map carries it until
     * that system is next entered.
     */
    if (!seen) {
        nov_type t;
        const nov_res_ref *ref;
        const nov_u8 *blob;
        nov_u32 len = 0;
        nov_spob sp;

        if (nov_type_parse("spob", &t) != NOV_OK ||
            (ref = nov_store_find(&store, &t, spob_id)) == NULL ||
            (blob = nov_store_data(&store, ref, &len)) == NULL ||
            nov_spob_parse(&sp, spob_id, ref->name, blob, (size_t)len) !=
                NOV_OK) {
            return;
        }
        nov_pilot_set_spob_dead(&g_sim.pilot, spob_id,
                                sp.dead_time < 0
                                    ? (nov_i16)-1
                                    : (nov_i16)(sp.dead_time + 1));
    }
}

/*
 * PE: FUN_00449370 case 'U' — match, its clear of the countdown and
 * restore of full armour.
 */
static void scriptfx_regen_spob(nov_i16 spob_id)
{
    int i;

    for (i = 0; i < g_sim.world.stellar_count; i++) {
        nov_stellar *st = &g_sim.world.stellars[i];

        if (st->valid && st->spob.id == spob_id) {
            st->destroyed = 0;
            st->regen_days = -1;
            st->armour = st->spob.strength;
        }
    }
    /* Galaxy-wide, as the PE's global-table write is. */
    nov_pilot_set_spob_dead(&g_sim.pilot, spob_id, (nov_i16)-2);
}

/*
 * Mxxx / Nxxx: move the player to another system. M lands them on the
 * first stellar with velocity zeroed; N keeps their position relative
 * to the centre. Either way the hired escorts come along.
 *
 * PE: FUN_00449370 cases 'M', 'N' — close; the PE also carries every
 * live fleet ship's system field across, which our escorts re-form from
 * the roster on arrival instead.
 */
static void scriptfx_move_player(nov_i16 syst_id, char how)
{
    float px = g_sim.player.body.x;
    float py = g_sim.player.body.y;

    if (syst_id < 128 || syst_id == g_sim.world.syst.id) {
        return;
    }
    if (nov_world_load_system(&g_sim.world, &store, syst_id, &g_sim.pilot) !=
        NOV_OK) {
        return;
    }
    if (how == 'M') {
        place_at_first_stellar(&g_sim.player, &g_sim.world);
        g_sim.player.body.vx = 0.0f;
        g_sim.player.body.vy = 0.0f;
    } else {
        g_sim.player.body.x = px;
        g_sim.player.body.y = py;
    }
    g_sim.stellar_target = -1;
    g_sim.target = -1;
    nov_galaxy_visit(&galaxy, syst_id);
    nov_misn_clear_specials_flags(&g_sim.missions);
    nov_notify("You have been moved to %s.", g_sim.world.syst.name);
}

/*
 * The world-side set-expression effects, installed once at start-up.
 *
 * PE: none — the seam is ours; see nov_scriptfx.h.
 */
void install_scriptfx(void)
{
    static const nov_scriptfx fx = {scriptfx_change_ship, scriptfx_move_player,
                                    scriptfx_rename_ship, scriptfx_destroy_spob,
                                    scriptfx_regen_spob};

    nov_scriptfx_set(&fx);
}

