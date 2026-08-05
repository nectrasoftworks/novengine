/*
 * novengine session flow: loading and cycling the player's hull, the
 * chär start, landing and the port hub, hyperspace transitions and the
 * respawn set, and the save-blob pack/apply pair — carved out of
 * main.c. App layer only.
 */
#include "nov_notify.h"
#include "nov_rnd.h"
#include "nov_app.h"

/*
 * Owned by the app layer (nov_app_state.c). The offer list needs the
 * spöb -> system table, the government relations AvailStel's ally,
 * enemy and classmate bands ask about, and AvailRandom's roll table.
 * Pulling in nov_app_state.h would drag every other global with it and
 * shadow half this file's parameters.
 */
extern nov_galaxy galaxy;
extern nov_govt_table govts;
extern nov_misn_rolls misn_rolls;
extern nov_misn_pool misn_pool;
/*
 * The install root and current pilot file name, for the takeoff
 * autosave (PE writes the pilot on every launch, 00456103).
 */
extern const char *root;
extern char pilot_file[80];

#include "nov_bits.h"
#include "nov_char.h"
#include "nov_desc.h"
#include "nov_dude.h"
#include "nov_font.h"
#include "nov_hail.h"
#include "nov_intf.h"
#include "nov_log.h"
#include "nov_pers.h"
#include "nov_plt.h"
#include "nov_trade.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/*
 * Release a hull's decoded sprites and zero the record.
 *
 * PE: none — frees our own decoded sprite buffers; PE hands its sprites
 * back to SpriteWorld.
 */
void game_ship_clear(game_ship *gs)
{
    if (gs == NULL) {
        return;
    }
    nov_sprite_free(&gs->sprite);
    nov_sprite_free(&gs->glow);
    memset(gs, 0, sizeof(*gs));
}

/*
 * One blob for both F5 quick-save and the New Pilot initial save.
 *
 * PE: none — NOVP is our own save format. PE's pilot file is a .plt, read
 * by FUN_004cb260 and imported through nov_plt.
 */
void build_save_blob(nov_save_blob *blob,
                            const nov_pilot *pilot,
                            const game_ship *player,
                            const nov_player_vitals *vitals,
                            const nov_calendar *cal,
                            nov_i16 syst_id,
                            const nov_escort_fleet *escorts,
                            const nov_legal *lg,
                            const nov_misn_log *missions)
{
    int i;
    memset(blob, 0, sizeof(*blob));
    blob->credits = pilot->credits;
    blob->ship_id = player->id;
    blob->syst_id = syst_id;
    blob->fuel = vitals->fuel;
    blob->day = cal->day;
    for (i = 0; i < 6; i++) {
        blob->cargo[i] = pilot->cargo[i];
    }
    blob->bits = pilot->bits;
    blob->inv_count = pilot->inv_count;
    memcpy(blob->inv, pilot->inv, sizeof(blob->inv));
    blob->escorts = *escorts;
    nov_save_pack_pilot_meta(blob, pilot);
    nov_save_pack_legal(blob, lg);
    nov_save_pack_missions(blob, missions);
    nov_save_pack_oops(blob, &oopses);
    nov_save_pack_junk(blob, pilot);
    nov_save_pack_defense(blob, pilot);
    nov_save_pack_dead(blob, pilot);
    nov_save_pack_reinf(blob, pilot);
    /*
     * v17: the PE persists all three of these (map knowledge at record
     * +0x1a, ränks at +0x5dde, crön countdowns at +0x3088) and losing
     * them was the visible half of "saves are broken": the galaxy map
     * blanked, earned ranks vanished and running news events restarted
     * on every reload.
     */
    nov_save_pack_explored(blob, &galaxy);
    nov_save_pack_ranks(blob, &ranks);
    nov_save_pack_crons(blob, &crons);
}

/*
 * Write the current game to the pilot file, as the PE does without
 * being asked. Returns NOV_OK or the write error.
 *
 * PE: FUN_004c7db0 [PilotFileWrite gate] — close; called from the same
 * two places the PE calls it in play: every takeoff (00456103) and the
 * death tail under strict play (0044da30). The PE also re-rolls each
 * mission's ship-name timer before the takeoff write; we do not model
 * that timer, so our RNG stream sits those draws behind (noted at
 * nov_save_unpack_missions too).
 */
int autosave_pilot(sim_state *sim, const nov_store *store)
{
    nov_save_blob blob;
    char path[512];

    (void)store;
    if (sim == NULL || pilot_file[0] == '\0') {
        return NOV_ERR_ARG;
    }
    build_save_blob(&blob, &sim->pilot, &sim->player, &sim->vitals, &sim->cal,
                    sim->world.syst.id, &sim->escorts, &sim->legal,
                    &sim->missions);
    ensure_pilots_dir(root);
    snprintf(path, sizeof(path), "%s/Pilots/%s",
             root != NULL && root[0] != '\0' ? root : "EV Nova", pilot_file);
    return nov_save_write(path, &blob);
}

/*
 * Decode one rlëD (or rle8) resource by id into a sprite.
 *
 * TODO(RE): PE's own "load this sprite id" entry point is not located —
 * SpriteWorld owns the sprite records (00478[14]f0 family), so the loader
 * that feeds it from the resource fork is where to look. The decoder
 * itself is nov_rle and is already matched.
 */
int load_glow_sprite(const nov_store *store,
                            nov_i16 image_id,
                            nov_sprite *out,
                            int *out_w,
                            int *out_h)
{
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *ref;
    const nov_u8 *blob;
    nov_u32 len = 0;

    if (out == NULL || image_id < 128) {
        return NOV_ERR_ARG;
    }
    nov_sprite_free(out);
    memset(out, 0, sizeof(*out));
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);
    ref = nov_store_find(store, &t_rled, image_id);
    if (ref == NULL) {
        ref = nov_store_find(store, &t_rle8, image_id);
    }
    if (ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, ref, &len);
    if (blob == NULL || nov_rle_decode(out, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }
    if (out_w) {
        *out_w = out->width;
    }
    if (out_h) {
        *out_h = out->height;
    }
    return NOV_OK;
}


/*
 * Load one hull: the shïp record, its shän, and the base sprite plus the
 * optional engine glow.
 *
 * TODO(RE): PE parses the whole shïp table once at boot (ShipEconomyLoad
 * 004bd3c0) and attaches art elsewhere, so there is no single PE function
 * with this shape. Finding where the player's hull acquires its sprite on
 * a ship change would settle it.
 */
int game_ship_load(game_ship *gs, const nov_store *store, nov_i16 ship_id)
{
    nov_type t_shan;
    nov_type t_ship;
    nov_type t_rled;
    nov_type t_rle8;
    const nov_res_ref *shan_ref;
    const nov_res_ref *ship_ref;
    const nov_res_ref *img_ref;
    const nov_u8 *blob;
    nov_u32 len = 0;
    nov_shan shan;
    nov_ship_class cls;
    nov_sprite sp;

    if (gs == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }

    (void)nov_type_parse("shan", &t_shan);
    (void)nov_type_parse("ship", &t_ship);
    (void)nov_type_parse("rled", &t_rled);
    (void)nov_type_parse("rle8", &t_rle8);

    shan_ref = nov_store_find(store, &t_shan, ship_id);
    ship_ref = nov_store_find(store, &t_ship, ship_id);
    if (shan_ref == NULL || ship_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }

    blob = nov_store_data(store, ship_ref, &len);
    if (blob == NULL ||
        nov_ship_parse(&cls, ship_id, ship_ref->name, blob, (size_t)len) !=
            NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    blob = nov_store_data(store, shan_ref, &len);
    if (blob == NULL || nov_shan_parse(&shan, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    img_ref = nov_store_find(store, &t_rled, shan.base_image_id);
    if (img_ref == NULL) {
        img_ref = nov_store_find(store, &t_rle8, shan.base_image_id);
    }
    if (img_ref == NULL) {
        return NOV_ERR_NOTFOUND;
    }
    blob = nov_store_data(store, img_ref, &len);
    if (blob == NULL) {
        return NOV_ERR_NOTFOUND;
    }

    memset(&sp, 0, sizeof(sp));
    if (nov_rle_decode(&sp, blob, (size_t)len) != NOV_OK) {
        return NOV_ERR_FORMAT;
    }

    game_ship_clear(gs);
    gs->id = ship_id;
    gs->cls = cls;
    gs->shan = shan;
    gs->sprite = sp;
    gs->has_glow = 0;
    if (shan.glow_image_id >= 128) {
        if (load_glow_sprite(store, shan.glow_image_id, &gs->glow, &gs->glow_w,
                             &gs->glow_h) == NOV_OK) {
            gs->has_glow = 1;
            if (shan.glow_x_size > 0) {
                gs->glow_w = shan.glow_x_size;
            }
            if (shan.glow_y_size > 0) {
                gs->glow_h = shan.glow_y_size;
            }
        }
    }
    /* Position set by caller after world load. */
    nov_body_init(&gs->body, 0.0f, 0.0f, 0.0f);

    printf(
        "Ship %d \"%s\": spd=%d turn=%d  sprite %dx%d×%d  weap=%d  glow=%s\n",
        (int)ship_id, cls.name, (int)cls.speed, (int)cls.turn, sp.width,
        sp.height, sp.frame_count, cls.weapon_count,
        gs->has_glow ? "yes" : "no");
    return NOV_OK;
}

/*
 * Step to the next loadable hull id, keeping position and heading.
 *
 * PE: none — a development control behind NOV_DEBUG; the original has no
 * way to cycle hulls in flight.
 */
int game_ship_next(game_ship *gs, const nov_store *store, int dir)
{
    nov_i16 id = gs->id;
    float x = gs->body.x;
    float y = gs->body.y;
    float h = gs->body.heading_deg;
    int tries;

    for (tries = 0; tries < 800; tries++) {
        id = (nov_i16)(id + dir);
        if (id < 128) {
            id = 400;
        }
        if (id > 900) {
            id = 128;
        }
        if (game_ship_load(gs, store, id) == NOV_OK) {
            gs->body.x = x;
            gs->body.y = y;
            gs->body.heading_deg = h;
            gs->body.vx = 0.0f;
            gs->body.vy = 0.0f;
            return NOV_OK;
        }
    }
    return NOV_ERR_NOTFOUND;
}

/*
 * Park the ship just off the system's first stellar, facing it.
 *
 * PE: none — engine boot and respawn placement. PE derives a new pilot's
 * position from the chär (FUN_004cd4b0) and a death from the escape-pod
 * path; neither has a "first stellar" rule.
 */
void place_at_first_stellar(game_ship *gs, const nov_world *world)
{
    if (world->stellar_count > 0) {
        /* Just outside the body so the player must drift in a little to land.
         */
        gs->body.x = world->stellars[0].wx + world->stellars[0].radius * 0.85f;
        gs->body.y = world->stellars[0].wy;
    } else {
        gs->body.x = world->origin_x;
        gs->body.y = world->origin_y;
    }
    gs->body.vx = 0.0f;
    gs->body.vy = 0.0f;
    gs->body.heading_deg = 270.0f; /* face toward planet center (left) */
}

/*
 * The random source nov_char_pick_system takes, as a callback.
 *
 * PE: none — a seam so the chär system pick is reproducible under a
 * pinned sequence; PE calls GameRandom directly.
 */
int char_rnd4(void)
{
    return nov_rnd(4);
}

/*
 * GameRandom(n) -> [0, n) for the starfield.
 *
 * PE: none — the same seam for the starfield and asteroid callbacks.
 */
int star_rnd(int n)
{
    if (n <= 0) {
        return 0;
    }
    return nov_rnd(n);
}

/*
 * Apply a chär starting-character template, mirroring PE FUN_004cd4b0's
 * "phase 1" pass: money, ship, starting system, combat rating, the legal
 * record seeded from the Govt/Status pairs, and the calendar start date.
 * The OnStart control-bit string is PE's phase 0 and runs last, after the
 * world is in place, so it is applied by the caller.
 *
 * `world`, `player` and `hyper` are reloaded to the chosen system/ship.
 * Returns the chär that was used.
 *
 * PE: FUN_004cd4b0 [ApplyStartChar] — subset, PE's phase 1; the OnStart
 * control-bit string (phase 0) runs in the caller, once the world is up.
 */
void apply_char_start(const nov_char *c,
                             const nov_store *store,
                             nov_pilot *pilot,
                             game_ship *player,
                             nov_world *world,
                             hyper_dests *hyper,
                             nov_calendar *cal,
                             nov_legal *lg,
                             const nov_legal_map *lmap,
                             const nov_govt_table *gt)
{
    nov_i16 syst_idx;

    if (c == NULL) {
        return;
    }
    pilot->credits = c->cash;
    /*
     * chär +0x1e goes to DAT_00735444, the rating accumulator
     * (004cd55c) — not to the kill counter. Landing it in combat_rating
     * left rating_points at zero, so every rating-gated mission and the
     * STR# 138 rating word were wrong from the first frame.
     */
    pilot->rating_points = c->kills;
    pilot->combat_rating = 0;

    /* Resource ids are 128-based; chär stores already-rebased indices. */
    if (game_ship_load(player, store, (nov_i16)(128 + c->ship_index)) !=
        NOV_OK) {
        printf("chär %d: starting ship %d unavailable\n", (int)c->id,
               128 + (int)c->ship_index);
    }

    syst_idx = nov_char_pick_system(c, char_rnd4);
    if (nov_world_load_system(world, store, (nov_i16)(128 + syst_idx),
                              pilot) ==
        NOV_OK) {
        hyper_dests_build(hyper, store, &world->syst);
    }
    place_at_first_stellar(player, world);

    /*
     * PE walks every system for each populated Govt slot: allies of that
     * government get +Status, enemies get -Status, and anything unrelated
     * keeps the InitialRec that nov_legal_init already applied.
     */
    nov_legal_init(lg, lmap, gt);
    (void)nov_char_apply_legal(c, lg, lmap, gt);

    nov_calendar_set_start(cal, c->start_day, c->start_month, c->start_year,
                           c->date_prefix, c->date_suffix);
}

/*
 * Arrive from the direction of the previous system on the galaxy map.
 *
 * PE: FUN_0044f3d0 — subset, only the arrival placement at 0044f486.
 */
void place_after_hyper(game_ship *gs,
                              const nov_world *world,
                              nov_i16 from_gx,
                              nov_i16 from_gy)
{
    float max_speed = 0.0f;

    nov_ship_motion_params(&gs->cls, &max_speed, NULL, NULL);
    /*
     * PE arrival (0044f486): 1350 px from the system centre along
     * (map heading departure->destination) + 180, heading untouched, and
     * velocity set to exactly max speed along that heading.
     */
    nov_hyper_arrive(&gs->body, (float)from_gx, (float)from_gy,
                     (float)world->syst.galaxy_x, (float)world->syst.galaxy_y,
                     max_speed, world->origin_x, world->origin_y);
}


/*
 * Console label for a hub service id.
 *
 * PE: none — a console aid; PE's spaceport names its items from DITL 1000.
 */
const char *hub_name(int id)
{
    switch (id) {
    case HUB_LEAVE:
        return "Leave";
    case HUB_OUTFIT:
        return "Outfit";
    case HUB_SHIPYARD:
        return "Shipyard";
    case HUB_BAR:
        return "Bar";
    case HUB_MISSIONS:
        return "Missions";
    case HUB_TRADE:
        return "Trade";
    case HUB_RECHARGE:
        return "Recharge";
    default:
        return "?";
    }
}

/*
 * Which services this stellar offers, in PE's draw order.
 *
 * PE: FUN_00491f30 [SpaceportDialog] — subset, only the per-item gating;
 * PE decides the same thing while drawing its DITL 1000 items, and that
 * drawing lives in nov_port_ui.
 */
void land_build_hub(const nov_spob *spob,
                           int can_recharge,
                           int *hub_ids,
                           int *hub_on,
                           int *hub_n)
{
    int inhabited;
    int n = 0;
    if (spob == NULL || hub_ids == NULL || hub_n == NULL) {
        return;
    }
    /*
     * All seven, always, in the PE's own draw order (004a0220, DITL
     * 1000). The PE never re-flows this list: every service keeps its
     * fixed rect and the ones the stellar does not offer are drawn
     * greyed. We used to omit them, so the buttons moved from planet to
     * planet and a player could not learn where anything was.
     *
     * The Mission BBS and Recharge are gated only on the stellar being
     * inhabited — spöb flag 0x0020 marks it uninhabited — while the
     * three shops each have their own flag. Recharge is additionally
     * gated on having credits and a part-empty tank, which the caller
     * supplies. Leave is always live.
     */
    inhabited = (spob->flags1 & NOV_SPOB_UNINHABITED) == 0;
    hub_ids[n] = HUB_RECHARGE;
    hub_on[n++] = inhabited && can_recharge;
    hub_ids[n] = HUB_TRADE;
    hub_on[n++] = nov_spob_has_trade(spob) != 0;
    hub_ids[n] = HUB_OUTFIT;
    hub_on[n++] = nov_spob_has_outfit(spob) != 0;
    hub_ids[n] = HUB_SHIPYARD;
    hub_on[n++] = nov_spob_has_shipyard(spob) != 0;
    hub_ids[n] = HUB_MISSIONS;
    hub_on[n++] = inhabited;
    hub_ids[n] = HUB_BAR;
    hub_on[n++] = nov_spob_has_bar(spob) != 0;
    hub_ids[n] = HUB_LEAVE;
    hub_on[n++] = 1;
    *hub_n = n;
}

/*
 * First 240 characters of a dësc, for the console.
 *
 * PE: none — a console aid; PE draws dëscs into their DITL wells.
 */
void print_desc_preview(const char *label, const char *text)
{
    char buf[280];
    size_t n;
    if (text == NULL || text[0] == '\0') {
        printf("%s: (no description)\n", label);
        return;
    }
    n = strlen(text);
    if (n > 240u) {
        n = 240u;
    }
    memcpy(buf, text, n);
    buf[n] = '\0';
    if (strlen(text) > 240u) {
        snprintf(buf + 237, 4, "...");
    }
    printf("%s: %s\n", label, buf);
}

/*
 * The player's Contribute mask for the offer builders, from the same
 * source the shops use.
 *
 * PE: FUN_0046cca0 [GetPlayerContribute] — subset, see nov_port.h.
 */
void player_contrib_mask(const nov_store *st,
                         sim_state *sim,
                         nov_u32 out[2])
{
    nov_u32 clo = 0;
    nov_u32 chi = 0;

    nov_port_player_contribute(st, &sim->player.cls, &sim->pilot, &ranks,
                               out);
    /*
     * Active cröns contribute too — the third arm of GetPlayerContribute
     * (0046cca0 walks the crön runtime at DAT_005914c0, not a mission
     * table as an earlier note here guessed).
     */
    nov_cron_contribute(&crons, &clo, &chi);
    out[0] |= clo;
    out[1] |= chi;
}

/*
 * Touch down: build the hub, start the ambient sound, advance the date
 * and pay the day's salary/tribute/cröns, roll the spaceport's own
 * mission offers and settle any mission that lands here.
 *
 * PE: FUN_00455e10 — subset. One ORDERING difference stands: the PE runs
 * the day tick (00466cb0) on TAKEOFF, after the spaceport dialog returns
 * (called from 00455e10 at the lift, not the landing), so a crön that
 * fires changes prices and opens missions on the NEXT landing, and the
 * day's tribute is not spendable until then. We advance the date here on
 * landing instead. The AvailLoc 3 offer chain (00448670) is likewise
 * the PE's, run from inside its own dialog. Moving the tick to takeoff
 * is invasive enough to leave as a known divergence.
 */
void enter_landed(const nov_stellar *st,
                  sim_state *sim,
                  port_state *port,
                  const nov_store *store,
                  SDL_Renderer *ren,
                  float *ambient)
{
    /* The nineteen it used to take, unpacked from the two it takes now. */
    SDL_Texture **land_tex = &port->tex;
    int *land_screen = &port->screen;
    int *hub_ids = port->hub_ids;
    int *hub_n = &port->hub_n;
    int *hub_sel = &port->hub_sel;
    nov_player_vitals *vitals = &sim->vitals;
    nov_misn_log *missions = &sim->missions;
    nov_pilot *pilot = &sim->pilot;
    nov_calendar *cal = &sim->cal;
    nov_i16 syst_id = sim->world.syst.id;
    nov_misn_offer *misn_offers = port->offers;
    int *misn_offer_count = &port->offer_count;
    int *misn_offer_sel = &port->offer_sel;
    int *misn_offer_loc = &port->offer_loc;
    nov_desc d;

    if (st == NULL) {
        return;
    }
    *land_screen = LAND_HUB;
    *hub_sel = 0;
    /*
     * PE 00491f30 greys Recharge unless the player has credits and a
     * part-empty tank; a dominated stellar fuels for free, so credits stop
     * mattering there.
     */
    {
        int dominated = nov_pilot_spob_dominated(pilot, st->spob.id);
        int can_recharge =
            vitals->fuel < vitals->max_fuel &&
            (dominated || (pilot != NULL && pilot->credits > 0));
        land_build_hub(&st->spob, can_recharge, hub_ids, port->hub_on,
                       hub_n);
    }
    /* Caller binds nov_port_ui slots after enter_landed when pui available. */
    /*
     * No free top-up on landing: PE only refuels automatically for a player
     * carrying an auto-refueller (outfit ModType 19), and charges 1 cr per
     * unit even then (FUN_004250f0). Everyone else uses Recharge. Repair is
     * likewise not done here — the PE restores shields and armour on
     * takeoff (00455e10), not on arrival.
     */
    if (pilot != NULL && pilot->has_autorefuel &&
        vitals->fuel < vitals->max_fuel) {
        int want = vitals->max_fuel - vitals->fuel;
        int bought = want < pilot->credits ? want : pilot->credits;
        if (bought > 0) {
            pilot->credits -= bought;
            vitals->fuel += bought;
            printf("  Auto-refueller: %d units for %d cr\n", bought, bought);
        }
    }
    /*
     * Ambient sound (PE 0048e970): CustSndID >= 128 only, and only with the
     * sound preference on. Flags2 0x0010 loops it; otherwise the PE waits
     * 480 + random(480) ticks at 60 Hz, i.e. 8-16 s, between replays.
     */
    if (g_prefs_ambient_snd && st->spob.cust_snd_id >= 128 &&
        ambient != NULL) {
        char tag[32];

        snprintf(tag, sizeof(tag), "snd-%d", (int)st->spob.cust_snd_id);
        (void)nov_sound_play_for(tag,
                                 snd_duration(store, st->spob.cust_snd_id));
        *ambient = (st->spob.flags2 & NOV_SPOB2_LOOP_SOUND) != 0u
                       ? 0.0f
                       : (float)(480 + nov_rnd(480)) / 60.0f;
    } else if (ambient != NULL) {
        *ambient = -1.0f; /* nothing to play here */
    }

    /* PE 00466cb0: landing advances the game date by one day. */
    nov_calendar_add_days(cal, 1);
    /*
     * PE 00466d64 pays every active rank's salary on each day tick,
     * honouring its SalaryCap. Salary can be negative (a standing fee).
     */
    if (pilot != NULL) {
        nov_i32 pay = nov_rank_daily_salary(&ranks, pilot->credits);

        if (pay != 0) {
            pilot->credits += pay;
            if (pilot->credits < 0) {
                pilot->credits = 0;
            }
            printf("  Rank %s: %d cr (credits %d)\n",
                   pay > 0 ? "salary" : "dues", pay, pilot->credits);
        }
        (void)pay_daily_tribute(store, pilot);
        {
            nov_u32 base[2] = {0, 0};

            nov_port_player_contribute(store, &sim->player.cls,
                                       &sim->pilot, &ranks, base);
            run_cron_day(&crons, &oopses, &sim->world, store, cal, pilot,
                         base[0], base[1]);
        }
    }
    /*
     * PE 00448670(3): the spaceport dialog itself offers AvailLoc 3
     * missions, separately from the bar and the mission computer.
     */
    if (misn_offers != NULL && misn_offer_count != NULL && pilot != NULL) {
        nov_u32 contrib[2];

        player_contrib_mask(store, sim, contrib);
        *misn_offer_loc = NOV_MISN_LOC_SPACEPORT;
        /*
         * The PE rebuilds its whole available list here, in
         * TryLandOrDock, and every screen you open afterwards reads
         * that one list. Rebuilding per screen instead is the thing
         * that would let a mission appear halfway through a visit.
         */
        nov_misn_pool_rebuild(
            &misn_pool, store, st->spob.id,
            &(nov_misn_avail){.bits = &pilot->bits,
                              .pilot = pilot,
                              .contrib = contrib,
                              .log = missions,
                              .fuel = vitals != NULL ? vitals->fuel : 0,
                              .hull_ai = sim->player.cls.inherent_ai,
                              .spob_syst = galaxy.spob_syst,
                              .hull = &sim->player.cls,
                              .spob_govt = st != NULL ? st->spob.government
                                                      : (nov_i16)-1,
                              .spob_id = st != NULL ? st->spob.id
                                                    : (nov_i16)-1,
                              .govts = &govts,
                              .syst_links = sim->world.syst.hyperlinks,
                              .syst_link_count = NOV_SYST_MAX_HYPER,
                              .rolls = &misn_rolls,
                              .syst_id = sim->world.syst.id});
        /*
         * The spaceport offers on the same timer the bar does — it is
         * one of the five screens that call MisnOfferOne (00492224,
         * 00492835). Only the mission computer shows a list.
         */
        *misn_offer_count = 0;
        *misn_offer_sel = 0;
        port_arm_offer(port, NOV_MISN_LOC_SPACEPORT);
    }

    if (missions != NULL && pilot != NULL) {
        int ncomp = 0;
        nov_misn_world mw;
        nov_misn_world_init(&mw, store, syst_id, st->spob.id, cal);
        mw.ranks = &ranks;
        mw.legal = &g_sim.legal;
        mw.legal_map = &legal_map;
        mw.govts = &govts;
        int pay = nov_misn_on_land(missions, pilot, &mw,
                                   &ncomp);
        /* pay already applied to pilot->credits inside nov_misn_on_land */
        if (pay > 0) {
            printf("  Mission pay +%d cr (credits %d)\n", pay, pilot->credits);
        }
    }

    /*
     * Escort standing orders settle here, gated on the stellar having a
     * shipyard — PE FUN_004229d0, run from the landed path. The report
     * uses CE's own words: STR# 2002 298/299 pick the number, 300 and
     * 301 the verb.
     */
    if (pilot != NULL && nov_spob_has_shipyard(&st->spob)) {
        int sold = 0;
        int upgraded = 0;
        int credits = pilot->credits;

        if (nov_escort_settle_orders(&g_sim.escorts, store, 1, &credits,
                                     &sold, &upgraded) > 0) {
            int delta = credits - pilot->credits;
            char was_were[32];
            char verb[64];

            pilot->credits = credits;
            if (sold > 0) {
                int gain = delta > 0 ? delta : 0;

                (void)nov_strl_get_one(store, 2002,
                                       sold == 1 ? 298 : 299, was_were,
                                       sizeof(was_were));
                (void)nov_strl_get_one(store, 2002, 300, verb, sizeof(verb));
                printf("  %d %s %s %d credits.\n", sold, was_were, verb,
                       gain);
            }
            if (upgraded > 0) {
                (void)nov_strl_get_one(store, 2002,
                                       upgraded == 1 ? 298 : 299, was_were,
                                       sizeof(was_were));
                (void)nov_strl_get_one(store, 2002, 301, verb, sizeof(verb));
                printf("  %d %s %s %d credits.\n", upgraded, was_were, verb,
                       delta < 0 ? -delta : 0);
            }
        }
    }

    printf("Landed on %s (tech %d)%s%s%s\n", st->spob.name,
           (int)st->spob.tech_level,
           nov_spob_has_bar(&st->spob) ? " [bar]" : "",
           nov_spob_has_outfit(&st->spob) ? " [outfit]" : "",
           nov_spob_has_shipyard(&st->spob) ? " [shipyard]" : "");
    if (nov_desc_load(&d, store, st->spob.id) == NOV_OK) {
        print_desc_preview("  ", d.text);
    }
    if (st->spob.cust_pic_id >= 128) {
        if (load_landscape_tex(ren, store, st->spob.cust_pic_id, land_tex) ==
            NOV_OK) {
            printf("  landscape PICT %d\n", (int)st->spob.cust_pic_id);
        }
    }
    {
        int i;
        printf("  Services:");
        for (i = 0; i < *hub_n; i++) {
            printf(" %s", hub_name(hub_ids[i]));
        }
        printf("\n  ↑↓ select  Enter open  Esc/L leave. Fuel refilled.\n");
    }
}

/*
 * Lift off: shields and armour back to full, port chrome released, back
 * to MODE_SPACE.
 *
 * PE: FUN_00455e10 — subset, the takeoff tail after its spaceport dialog
 * returns.
 */
void leave_landed(sim_state *sim, port_state *port, int *mode)
{
    const nov_stellar **landed = &sim->landed;
    int *land_screen = &port->screen;
    SDL_Texture **land_tex = &port->tex;
    nov_player_vitals *vitals = &sim->vitals;

    /*
     * PE 00455e10 restores shields AND armour to maximum on takeoff,
     * unconditionally and free of charge — there is no repair to buy and
     * no per-point cost anywhere in the binary.
     */
    if (vitals != NULL) {
        vitals->shields = vitals->max_shields;
        vitals->armor = vitals->max_armor;
    }
    *mode = MODE_SPACE;
    *landed = NULL;
    *land_screen = LAND_HUB;
    if (land_tex != NULL && *land_tex != NULL) {
        SDL_DestroyTexture(*land_tex);
        *land_tex = NULL;
    }
    printf("Lifted off.\n");
}


/*
 * Rebuild the available list after a mission has changed state. The PE
 * does this from the tail of its mission arrival handler (FUN_00443780
 * at 004438c0), which is the second and last place it rebuilds — an
 * accepted mission leaves the board, and one its OnAccept unlocked
 * joins it, without waiting for the next landing.
 *
 * PE: FUN_0043cf00 — match, called from that site.
 */
void misn_pool_refresh(const nov_store *store, sim_state *sim,
                       const nov_stellar *st)
{
    nov_u32 contrib[2];

    if (store == NULL || sim == NULL || st == NULL) {
        return;
    }
    player_contrib_mask(store, sim, contrib);
    nov_misn_pool_rebuild(
        &misn_pool, store, st->spob.id,
        &(nov_misn_avail){.bits = &sim->pilot.bits,
                          .pilot = &sim->pilot,
                          .contrib = contrib,
                          .log = &sim->missions,
                          .fuel = sim->vitals.fuel,
                          .hull_ai = sim->player.cls.inherent_ai,
                          .spob_syst = galaxy.spob_syst,
                          .hull = &sim->player.cls,
                          .spob_govt = st->spob.government,
                          .spob_id = st->spob.id,
                          .govts = &govts,
                          .syst_links = sim->world.syst.hyperlinks,
                          .syst_link_count = NOV_SYST_MAX_HYPER,
                          .rolls = &misn_rolls,
                          .syst_id = sim->world.syst.id});
}

/*
 * Arrive at a location that offers missions: forget nothing you have
 * not been made to forget, and start the clock on the next approach.
 *
 * The PE arms the deadline at `now + 15` ticks on entering the bar
 * (0047c938) and at `rnd(30) + now + 30` after each offer (004488ec).
 * Ticks are the Mac's sixtieths of a second.
 *
 * PE: FUN_0047c8e0 / FUN_00448670 — match.
 */
void port_arm_offer(port_state *port, int avail_loc)
{
    if (port == NULL) {
        return;
    }
    nov_misn_offer_enter(&port->offer_state, avail_loc);
    port->offer_due_ms =
        SDL_GetTicks() + NOV_MISN_OFFER_FIRST_TICKS * 1000u / 60u;
}

/*
 * Somebody comes over. Returns 1 when an offer was put on screen.
 *
 * PE: FUN_00448670 [MisnOfferOne] — match, its scan, its MisnAvail
 * re-test and its re-arm; the PE's re-test is FUN_00441b40 with
 * param_2 = 1, which also refreshes the cached AvailBits byte.
 */
int port_tick_offer(port_state *port, int avail_loc, const nov_store *st,
                    sim_state *sim)
{
    int idx;

    if (port == NULL || sim == NULL || SDL_GetTicks() < port->offer_due_ms) {
        return 0;
    }
    /*
     * The deadline re-arms only when an offer actually fires
     * (FUN_00448670 writes DAT_00776af4 on the return-1 path alone):
     * a tick that finds nothing offerable retries next frame, and
     * burns no RNG draw the PE would not.
     */
    {
        nov_u32 contrib[2];

        player_contrib_mask(st, sim, contrib);
        idx = nov_misn_offer_next(
            &misn_pool, &port->offer_state, avail_loc,
            &(nov_misn_avail){.bits = &sim->pilot.bits,
                              .pilot = &sim->pilot,
                              .contrib = contrib,
                              .log = &sim->missions,
                              .fuel = sim->vitals.fuel,
                              .hull_ai = sim->player.cls.inherent_ai,
                              .hull = &sim->player.cls,
                              .spob_govt = sim->landed != NULL
                                               ? sim->landed->spob.government
                                               : (nov_i16)-1,
                              .spob_id = sim->landed != NULL
                                             ? sim->landed->spob.id
                                             : (nov_i16)-1,
                              .govts = &govts});
    }
    if (idx < 0) {
        return 0;
    }
    port->offer_due_ms = SDL_GetTicks() +
                         (unsigned)(nov_rnd(NOV_MISN_OFFER_GAP_TICKS) +
                                    NOV_MISN_OFFER_GAP_TICKS) *
                             1000u / 60u;
    port->offers[0] = misn_pool.entry[idx];
    port->offer_count = 1;
    port->offer_sel = 0;
    return 1;
}

/*
 * Each port dialog offers for its own AvailLoc — trading centre 4,
 * shipyard 5, outfitter 6 — and a qualifying mission pops its offer
 * dialog over the shop. Without these three surfaces, 21 campaign
 * missions could never be offered.
 *
 * Entering only arms the approach timer; the offer itself arrives from
 * the idle pass, as it does in the bar. All five of these screens call
 * MisnOfferOne from their own dialogs (0048cad3, 0048ed09, 0049315c,
 * and the spaceport's 00492224); only the mission computer shows a
 * browsable list.
 *
 * PE: none for the enter hook. FUN_00448670 is not the offer chain —
 * it sets *count = 0, calls a timer, then tests if (*count > 0), which
 * is dead. The actual offering is the idle pass (port_tick_offer); this
 * function only arms the approach timer.
 */
void shop_offers_on_enter(int loc,
                          int ret_screen,
                          const nov_store *store,
                          const nov_stellar *st,
                          sim_state *sim,
                          port_state *port,
                          int *offer_return)
{
    nov_pilot *pilot = &sim->pilot;
    nov_misn_offer *offers = port->offers;
    int *count = &port->offer_count;
    int *sel = &port->offer_sel;
    int *offer_loc = &port->offer_loc;
    int *land_screen = &port->screen;

    (void)store;
    (void)st;
    if (offers == NULL || count == NULL || pilot == NULL) {
        return;
    }
    /*
     * Read the list the landing built. The shop dialogs do not rebuild
     * it — the PE only rebuilds on landing and when a mission changes
     * state, and a shop you walk into is neither.
     */
    /*
     * Trade, outfitter and shipyard offer on the timer too — all three
     * call MisnOfferOne from their own dialogs (0048cad3, 0048ed09,
     * 0049315c). Nothing here builds a list.
     */
    *offer_loc = loc;
    *count = 0;
    port_arm_offer(port, loc);
    *sel = 0;
    if (*count > 0) {
        *offer_return = ret_screen;
        *land_screen = LAND_OFFER;
        printf("Mission offer: %s  (Enter accept  Esc refuse)\n",
               offers[0].def.name);
    }
}

/*
 * Activate a hub service (keyboard Enter or mouse DITL hit): Leave,
 * Recharge, Outfitter, Shipyard, Bar, Mission BBS, Trade Center — with
 * the day costs each one charges and its own mission-offer chain.
 *
 * PE: FUN_00491f30 [SpaceportDialog] — close, PE's item actions; the
 * DITL drawing and hit-testing around them live in nov_port_ui.
 */
void activate_hub_service(int svc,
                          sim_state *sim,
                          port_state *port,
                          const nov_store *store,
                          int *mode,
                          int *misn_offer_return)
{
    /*
     * Aliases for the fields this used to take one at a time. Twenty-five
     * parameters, of which eleven were the simulation and eight were the
     * port; the body below is unchanged.
     */
    const nov_stellar **landed = &sim->landed;
    int *land_screen = &port->screen;
    nov_port_outfit_list *outfit_shop = &port->outfit_shop;
    nov_port_ship_list *ship_shop = &port->ship_shop;
    game_ship *player = &sim->player;
    nov_pilot *pilot = &sim->pilot;
    nov_misn_offer *misn_offers = port->offers;
    int *misn_offer_count = &port->offer_count;
    int *misn_offer_sel = &port->offer_sel;
    int *misn_offer_loc = &port->offer_loc;
    nov_misn_log *missions = &sim->missions;
    nov_player_vitals *vitals = &sim->vitals;
    nov_calendar *cal = &sim->cal;
    int *hub_ids = port->hub_ids;
    int *hub_n = &port->hub_n;

    if (landed == NULL || *landed == NULL) {
        return;
    }
    if (svc == HUB_LEAVE) {
        /* Port Leave must re-form fleet + system traffic (same as Esc/L). */
        leave_and_form_escorts(sim, port, store, mode);
        return;
    }
    if (svc == HUB_RECHARGE) {
        /*
         * PE 00491f30: deficit = maxFuel - fuel, bought = min(deficit,
         * credits) at 1 credit per unit, and free at a stellar the player
         * has dominated. Partial fills are allowed.
         */
        int dominated =
            nov_pilot_spob_dominated(pilot, (*landed)->spob.id);
        int bought;

        if (vitals == NULL || pilot == NULL ||
            vitals->fuel >= vitals->max_fuel) {
            printf("Fuel tanks already full.\n");
            return;
        }
        bought = nov_port_refuel_units(vitals->fuel, vitals->max_fuel,
                                       pilot->credits, dominated);
        if (!dominated) {
            pilot->credits -= bought;
        }
        vitals->fuel += bought;
        printf("Recharged %d fuel unit(s)%s — %d/%d, credits %d\n", bought,
               dominated ? " (free, you rule this world)" : " at 1 cr each",
               vitals->fuel, vitals->max_fuel, pilot->credits);
        if (hub_ids != NULL && hub_n != NULL) {
            int can = vitals->fuel < vitals->max_fuel &&
                      (dominated || pilot->credits > 0);
            land_build_hub(&(*landed)->spob, can, hub_ids, port->hub_on,
                           hub_n);
        }
        return;
    }
    if (svc == HUB_OUTFIT) {
        /* PE: visiting the outfitter costs a further day. */
        nov_calendar_add_days(cal, 1);
        pilot->credits += nov_rank_daily_salary(&ranks, pilot->credits);
        if (pilot->credits < 0) {
            pilot->credits = 0;
        }
        (void)pay_daily_tribute(store, pilot);
        {
            nov_u32 base[2] = {0, 0};

            nov_port_player_contribute(store, &sim->player.cls,
                                       &sim->pilot, &ranks, base);
            run_cron_day(&crons, &oopses, &sim->world, store, cal, pilot,
                         base[0], base[1]);
        }
        {
            nov_u32 contrib[2];

            nov_port_player_contribute(store, &sim->player.cls, pilot, &ranks,
                                       contrib);
            if (nov_port_build_outfits_for(outfit_shop, store,
                                           &(*landed)->spob, 0, &pilot->bits,
                                           nov_rank_price_mult(
                                               &ranks, &govts,
                                               (*landed)->spob.government),
                                           pilot, contrib) ==
            NOV_OK) {
            *land_screen = LAND_OUTFIT;
            /* PE 0048eb2d: the per-visit map/record flags reset at open. */
            port->outfit_bought_map = 0;
            port->outfit_cleaned_record = 0;
            /* And the owned-count snapshot the full-refund rule reads. */
            {
                int oi;

                memset(port->outfit_open_owned, 0,
                       sizeof(port->outfit_open_owned));
                for (oi = 0; oi < pilot->inv_count; oi++) {
                    int slot = (int)pilot->inv[oi].id - 128;

                    if (slot >= 0 && slot < 0x200) {
                        port->outfit_open_owned[slot] = pilot->inv[oi].count;
                    }
                }
            }
            printf("Outfitter: %d items  free mass %d  credits %d\n",
                   outfit_shop->count, pilot->free_mass, pilot->credits);
            printf("  ↑↓ browse  Enter/B buy  Esc back  (clickable later)\n");
            } else {
                printf("Outfitter: nothing in stock.\n");
            }
        }
        shop_offers_on_enter(NOV_MISN_LOC_OUTFIT, *land_screen,
                             store, *landed, sim, port, misn_offer_return);
        return;
    }
    if (svc == HUB_SHIPYARD) {
        /* PE: the shipyard costs four days. */
        {
            int d;

            for (d = 0; d < 4; d++) {
                nov_calendar_add_days(cal, 1);
                pilot->credits +=
                    nov_rank_daily_salary(&ranks, pilot->credits);
                if (pilot->credits < 0) {
                    pilot->credits = 0;
                }
                (void)pay_daily_tribute(store, pilot);
                {
            nov_u32 base[2] = {0, 0};

            nov_port_player_contribute(store, &sim->player.cls,
                                       &sim->pilot, &ranks, base);
            run_cron_day(&crons, &oopses, &sim->world, store, cal, pilot,
                         base[0], base[1]);
        }
            }
        }
        {
            nov_u32 contrib[2];

            nov_port_player_contribute(store, &sim->player.cls, pilot, &ranks,
                                       contrib);
            (void)nov_port_build_ships(ship_shop, store, &(*landed)->spob,
                                       &pilot->bits,
                                       nov_rank_price_mult(
                                           &ranks, &govts,
                                           (*landed)->spob.government),
                                       contrib, 0);
        }
        if (ship_shop->count > 0) {
            *land_screen = LAND_SHIPYARD;
            printf("Shipyard: %d hulls  credits %d  trade-in %d\n",
                   ship_shop->count, pilot->credits,
                   nov_port_trade_in_full(&player->cls, pilot, store));
            printf("  ↑↓ browse  Enter/B buy  Esc back\n");
        } else {
            printf("Shipyard: empty lot.\n");
        }
        shop_offers_on_enter(NOV_MISN_LOC_SHIPYARD, *land_screen,
                             store, *landed, sim, port, misn_offer_return);
        return;
    }
    if (svc == HUB_BAR) {
        nov_desc d;
        *land_screen = LAND_BAR;
        printf("Bar on %s.\n", (*landed)->spob.name);
        if (nov_desc_load(&d, store,
                          nov_spob_bar_desc_id((*landed)->spob.id)) ==
            NOV_OK) {
            print_desc_preview("  ", d.text);
        }
        /*
         * Nobody hands you a menu of jobs. The PE arms a timer on the
         * way in and somebody comes over when it expires; the list is
         * only ever consulted one entry at a time.
         */
        *misn_offer_loc = NOV_MISN_LOC_BAR;
        *misn_offer_count = 0;
        *misn_offer_sel = 0;
        port_arm_offer(port, NOV_MISN_LOC_BAR);
        return;
    }
    if (svc == HUB_MISSIONS) {
        *land_screen = LAND_MISSIONS;
        *misn_offer_loc = NOV_MISN_LOC_COMPUTER;
        *misn_offer_count =
            nov_misn_pool_select(&misn_pool, NOV_MISN_LOC_COMPUTER,
                                 misn_offers, NOV_MISN_OFFER_MAX);
        {
            int nb = nov_misn_pool_select(
                &misn_pool, NOV_MISN_LOC_BAR,
                misn_offers + *misn_offer_count,
                NOV_MISN_OFFER_MAX - *misn_offer_count);
            *misn_offer_count += nb;
        }
        *misn_offer_sel = 0;
        printf("Mission board: %d offers  active %d\n", *misn_offer_count,
               missions->active_count);
        printf("  ↑↓ select  Enter accept  Esc back\n");
        return;
    }
    if (svc == HUB_TRADE) {
        *land_screen = LAND_TRADE;
        /* PE 0048c730: seat the stellar's jünk pair when the doors open. */
        port->junk_bought_row =
            nov_junk_bought_here(&junks, (*landed)->spob.id, &pilot->bits);
        port->junk_sold_row =
            nov_junk_sold_here(&junks, (*landed)->spob.id, &pilot->bits);
        if (port->trade_sel >= 6) {
            port->trade_sel = 0;
        }
        printf("Trade Center on %s  cargo free %d/%d\n", (*landed)->spob.name,
               nov_pilot_cargo_free(pilot), pilot->cargo_cap);
        printf("  ↑↓ good  B buy  V sell  Esc done\n");
        shop_offers_on_enter(NOV_MISN_LOC_TRADE, LAND_TRADE,
                             store, *landed, sim, port, misn_offer_return);
    }
}

/*
 * Hyperspace jump: spend fuel, load destination system, respawn traffic,
 * place ship on the arrival edge facing the system center.
 *
 * PE: FUN_0044f3d0 — subset, the system swap and arrival; PE's same
 * function also runs the arrival sound, message and date, which we call
 * separately around this one.
 */

int do_hyper_jump(game_ship *player,
                  nov_world *world,
                  nov_combat *combat,
                  nov_traffic *traffic,
                  nov_player_vitals *vitals,
                  const nov_pilot *pilot,
                  const nov_store *store,
                  const nov_nebu_set *nebulae,
                  const nov_nebu **active_nebu,
                  SDL_Renderer *ren,
                  SDL_Texture **nebu_tex,
                  int *nebu_w,
                  int *nebu_h,
                  nov_i16 dest_id)
{
    nov_i16 from_gx;
    nov_i16 from_gy;
    nov_i16 from_id;

    if (player == NULL || world == NULL || combat == NULL || traffic == NULL ||
        vitals == NULL || store == NULL) {
        return NOV_ERR_ARG;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        printf("Hyper: not enough fuel (%d/%d need %d).\n", vitals->fuel,
               vitals->max_fuel, NOV_FUEL_PER_JUMP);
        return NOV_ERR_ARG;
    }

    from_gx = world->syst.galaxy_x;
    from_gy = world->syst.galaxy_y;
    from_id = world->syst.id;

    if (nov_world_load_system(world, store, dest_id, pilot) != NOV_OK) {
        printf("Hyper: failed to load system %d.\n", (int)dest_id);
        return NOV_ERR_NOTFOUND;
    }

    vitals->fuel -= NOV_FUEL_PER_JUMP;
    nov_combat_clear_shots(combat);
    nov_traffic_free(traffic);
    nov_traffic_init(traffic);
    /* Both selections index arrays this jump has just rebuilt. */
    g_sim.target = -1;
    g_sim.stellar_target = -1;
    g_port.board_npc = -1;
    g_port.comm_npc = -1;
    place_after_hyper(player, world, from_gx, from_gy);
    refresh_nebula_tex(ren, nebulae, &world->syst, active_nebu, nebu_tex,
                       nebu_w, nebu_h);

    /* Legal standing is per system: adopt the destination's record. */
    printf("Jumped %d → %d \"%s\"  fuel now %d/%d\n", (int)from_id,
           (int)world->syst.id, world->syst.name, vitals->fuel,
           vitals->max_fuel);
    return NOV_OK;
}

/*
 * One day of transit after a successful jump (T2.1).
 *
 * PE: FUN_0044f3d0 — subset, the post-arrival day tick it takes through
 * AdvanceDate (00466cb0 at 0044f95f), plus our mission day-pass.
 */
void after_hyper_calendar(nov_misn_log *missions,
                                 nov_calendar *cal,
                                 nov_pilot *pilot,
                                 const nov_store *store,
                                 nov_i16 syst_id)
{
    int nf = 0;
    nov_misn_world mw;
    if (cal == NULL) {
        return;
    }
    nov_misn_world_init(&mw, store, syst_id, 0, cal);
    mw.ranks = &ranks;
    mw.legal = &g_sim.legal;
    mw.legal_map = &legal_map;
    mw.govts = &govts;
    nov_misn_on_day_pass(missions, 1, pilot, &mw, &nf);
    /*
     * Bible AvailRandom: "Mission randomizing values are recalculated
     * each time you warp into a system". Landing does not move them,
     * which is why the bar looks the same all afternoon and different
     * after a jump.
     */
    nov_misn_reroll_availability(&misn_rolls);
    printf("  calendar day %d\n", cal->day + 1);
}

/*
 * Mission special ships (Bible ShipSyst/Dude) after jump / lift.
 *
 * PE: FUN_0041af90 — subset. The PE spawns mission ships ON ARRIVAL, the
 * same hook we use (FUN_0041cf40 is the per-ship spawn it calls, not the
 * scheduler). Its arrival loop carries filters we do not: it requires
 * mission+0x4b < 0, and for ShipSyst == -6 with +0xc == 1 it subtracts
 * already-live mission-linked ships from ShipCount; +0x55 & 1 forces an
 * auto-abort. Our per-entry nov_pers_pick also stands in for the PE's
 * once-per-slot rnd(7) == 0 draw.
 */
void respawn_mission_specials(nov_misn_log *missions,
                                    nov_traffic *traffic,
                                    const nov_store *store,
                                    nov_i16 syst_id,
                                    float px,
                                    float py)
{
    if (missions == NULL || traffic == NULL || store == NULL) {
        return;
    }
    nov_misn_clear_specials_flags(missions);
    (void)nov_misn_spawn_specials(missions, traffic, store, syst_id,
                                  galaxy.spob_syst, px, py);
    /*
     * And somebody you might have heard of. FUN_004235c0 runs the same
     * draw whenever a system is populated, so this belongs on the same
     * hook: CE ships 516 named characters and until now not one of them
     * had ever been in the sky.
     */
    {
        nov_i16 present[NOV_MAX_NPCS];
        int np = 0;
        int i;
        nov_i16 who;

        for (i = 0; i < NOV_MAX_NPCS; i++) {
            if (traffic->npcs[i].alive && traffic->npcs[i].pers_id >= 128) {
                present[np++] = traffic->npcs[i].pers_id;
            }
        }
        who = nov_pers_pick(store, syst_id, g_sim.world.syst.government,
                            &govts, &g_sim.pilot.bits,
                            g_sim.pilot.pers_retired, present, np, nov_rnd);
        if (who >= 128) {
            nov_pers pr;

            if (nov_pers_load(&pr, store, who) == NOV_OK &&
                pr.ship_type >= 128) {
                int slot = nov_traffic_spawn_special(
                    traffic, store, pr.ship_type,
                    px + (float)(nov_rnd(2000) - 1000),
                    py + (float)(nov_rnd(2000) - 1000),
                    (float)nov_rnd(360), NOV_FOF_NEUTRAL, 0);

                if (slot >= 0) {
                    nov_npc *n = &traffic->npcs[slot];

                    n->pers_id = who;
                    /*
                     * Their own weapons, on top of whatever the hull
                     * carries as standard. Applied to this ship's copy
                     * of the class, so the combat pool has to be built
                     * again from it.
                     */
                    nov_pers_apply_weapons(&n->cls, &pr);
                    (void)nov_combat_load_ship(&n->combat, store, &n->cls);
                    snprintf(n->name, sizeof(n->name), "%.*s",
                             (int)sizeof(n->name) - 1, pr.name);
                    if (pr.govt >= 128) {
                        n->gov = pr.govt;
                        {
                            const nov_govt *dg =
                                pr.govt >= 128
                                    ? nov_govt_get(&govts, pr.govt)
                                    : NULL;

                            n->no_disable =
                                dg != NULL &&
                                (dg->flags & NOV_GOVT_NO_RECORD) != 0u;
                        }
                    }
                    /*
                     * AI type and aggression come straight off the
                     * record; the PE clamps aggression to the courage
                     * classes it understands, below one to one and
                     * above two to four.
                     */
                    if (pr.ai_type > 0) {
                        n->ai_type = (int)pr.ai_type;
                    }
                    n->courage_class = (int)pr.aggression;
                    if (n->courage_class < 1) {
                        n->courage_class = 1;
                    }
                    if (n->courage_class > 2) {
                        n->courage_class = 4;
                    }
                    /* Coward is the shield percentage they run at. */
                    n->pers_coward = pr.coward;
                    if (pr.coward > 0) {
                        n->courage = (float)pr.coward / 100.0f;
                    }
                    /*
                     * Credits carried, +/- 25%, for whoever boards
                     * them. Negative means "work it out from the hull",
                     * which is what everybody else does.
                     */
                    if (pr.credits > 0) {
                        int spread = (int)(pr.credits / 2);
                        n->credits = (int)pr.credits - spread / 2 +
                                     (spread > 0 ? nov_rnd(spread) : 0);
                    }
                    /*
                     * ShieldMod is a percentage of the stock hull, and
                     * anything below zero means invincible — the PE
                     * scales the loaded shields and armour by it.
                     */
                    if (pr.shield_mod > 0) {
                        n->max_shields *= (float)pr.shield_mod / 100.0f;
                        n->shields = n->max_shields;
                        n->max_armor *= (float)pr.shield_mod / 100.0f;
                        n->armor = n->max_armor;
                    }
                    /*
                     * A person of a government carrying gövt flag
                     * 0x800 is placed as a hulk, not a pilot: no
                     * shields, barely any armour and dead in space.
                     * That is what CE's "Drifting Derelict" përs are.
                     */
                    {
                        const nov_govt *pg = nov_govt_get(&govts, pr.govt);

                        if (pg != NULL && (pg->flags & 0x0800u) != 0u) {
                            n->shields = 0.0f;
                            n->armor = n->max_armor * 0.1f;
                            n->disabled = 1;
                            n->body.vx = 0.0f;
                            n->body.vy = 0.0f;
                        }
                    }
                    nov_log("%s is here.\n", pr.name);
                }
            }
        }
    }
}

/*
 * Hired wingmen re-join the player after a jump or a lift-off
 * (docs/re/escorts.md), and inherit the player's ×1.5 speed bonus unless
 * strict play is on.
 *
 * The PE site is now located: FUN_0041af90, run on hyper arrival, walks
 * the table for live ships with parent 0 — the player's own — skips the
 * exempt and the mission-owned, and re-places each through FUN_0041e240
 * with the arrival flag. So the PE does carry escorts across in place and
 * re-position them, where we free and respawn; same roster, different
 * bookkeeping.
 *
 * PE: FUN_0041af90 — close, the arrival re-place; ours respawns from the
 * fleet slots instead of re-parenting table survivors.
 */
void respawn_escorts(nov_escort_fleet *fleet,
                            nov_traffic *traffic,
                            const nov_store *store,
                            float px,
                            float py,
                            int strict_play)
{
    int n;
    if (fleet == NULL || traffic == NULL || store == NULL ||
        fleet->count <= 0) {
        return;
    }
    n = nov_escort_spawn_in_space(fleet, traffic, store, px, py);
    if (n > 0) {
        int k;
        /*
         * PE GetMaxSpeed: player-parented ships get the ×1.5 bonus too
         * (parent == slot 0), gated on strict play (DAT_00596d2f).
         */
        if (!strict_play) {
            for (k = 0; k < NOV_MAX_NPCS; k++) {
                if (traffic->npcs[k].alive && traffic->npcs[k].role == 1) {
                    traffic->npcs[k].speed_mult *= NOV_PLAYER_SPEED_BONUS;
                }
            }
        }
        printf("  escorts: %d wingmen formed up\n", n);
    }
}

/*
 * PE GoStel: hand every idle NPC a stellar to visit so traffic actually goes
 * somewhere. Called after spawns and as ships finish their business.
 *
 * PE: FUN_0040c790 — close, PE's stellar picker runs per ship as it goes
 * idle; ours sweeps the table each frame and picks for everyone waiting.
 */
void assign_traffic_destinations(nov_traffic *traffic,
                                 const nov_world *world,
                                 const nov_govt_table *gt)
{
    int i;
    int n_stel;
    if (traffic == NULL || world == NULL) {
        return;
    }
    n_stel = world->stellar_count;
    if (n_stel <= 0) {
        return;
    }
    for (i = 0; i < NOV_MAX_NPCS; i++) {
        const nov_stellar *st;
        if (!nov_traffic_wants_dest(traffic, i)) {
            continue;
        }
        /*
         * PE stellar picker FUN_0040c790 reads the ship government's
         * Flags2 before choosing: 0x0080 prefers a wormhole, 0x0040
         * prefers a hypergate, 0x0020 rules hypergates out entirely, and
         * otherwise an ordinary port is chosen. Ships really do route
         * through gates — they just have to go *through* them on arrival
         * rather than parking on top.
         */
        {
            const nov_govt *g = nov_govt_get(gt, traffic->npcs[i].gov);
            nov_u16 gf2 = (g != NULL) ? g->flags2 : 0u;
            int want_worm = (gf2 & NOV_GOVT2_PREF_WORMHOLE) != 0u;
            int want_gate = (gf2 & NOV_GOVT2_PREF_GATE) != 0u;
            int no_gate = (gf2 & NOV_GOVT2_NO_HYPERGATE) != 0u;
            int pass;

            /*
             * Random base, not slot arithmetic: the old (i*7+3) start
             * meant each traffic slot always chose the same stellar, so
             * a ship docked at its pick was re-assigned that same berth
             * forever (PE's picker rolls GameRandom).
             */
            int base = nov_rnd(n_stel);

            st = NULL;
            /* Preference first, then anything else the ship may use. */
            for (pass = 0; pass < 2 && st == NULL; pass++) {
                int k;

                for (k = 0; k < n_stel; k++) {
                    const nov_stellar *c =
                        &world->stellars[(base + k) % n_stel];
                    int is_worm;
                    int is_gate;

                    if (!c->valid) {
                        continue;
                    }
                    is_worm = nov_spob_is_wormhole(&c->spob);
                    is_gate = nov_spob_is_hypergate(&c->spob);
                    if (is_gate && no_gate) {
                        continue;
                    }
                    if (pass == 0) {
                        if (!((want_worm && is_worm) ||
                              (want_gate && is_gate))) {
                            continue;
                        }
                    } else if (is_worm && !want_worm) {
                        /* An unpreferred wormhole is never a destination. */
                        continue;
                    }
                    st = c;
                    break;
                }
            }
            if (st == NULL) {
                continue;
            }
        }
        if (nov_traffic_set_dest_spob(traffic, i, st->wx, st->wy,
                                      st->spob.id,
                                      nov_spob_is_transit(&st->spob)) &&
            getenv("NOV_AIDEBUG") != NULL) {
            printf("  [ai] %s → %s (%.0f,%.0f)\n", traffic->npcs[i].name,
                   st->spob.name, (double)st->wx, (double)st->wy);
        }
    }
}

/*
 * Repopulate a system's ambient traffic from its sÿst dudes. Always
 * free+init first so leave/hyper/menu never stack NPCs on an existing
 * table.
 *
 * PE: none — call-site wiring; the spawn itself is
 * nov_traffic_refresh_system, which owns the AvgShips/dude rules.
 */
void respawn_system_traffic(nov_traffic *traffic,
                                   const nov_store *store,
                                   nov_i16 syst_id,
                                   float cx,
                                   float cy)
{
    if (traffic == NULL || store == NULL) {
        return;
    }
    /*
     * Bible AvgShips decides the population (0 = genuinely empty system);
     * pass 0 so nov_traffic reads it from the sÿst instead of a fixed count.
     */
    (void)nov_traffic_refresh_system(traffic, store, syst_id, cx, cy, 0);
}

/*
 * Push saved preferences into the live mirrors the draw path reads, and
 * into the SDL window.
 *
 * PE: none — PE's prefs dialog writes straight to its DAT_005914xx
 * globals and there is nothing to push; the window mode is SDL's.
 */
void apply_prefs(const nov_prefs *p, SDL_Window *w)
{
    if (p == NULL) {
        return;
    }
    g_prefs_glows = p->engine_glows;
    g_prefs_running_lights = p->running_lights;
    g_prefs_weapon_fx = p->weapon_fx;
    g_prefs_ambient_snd = p->ambient_snd;
    g_prefs_hyper_fx = p->hyper_fx;
    g_prefs_bright = 0.4f + 0.6f * ((float)p->brightness /
                                    (float)NOV_PREFS_BRIGHT_MAX);
    nov_sound_set_volume(p->volume);
    nov_music_set_enabled(p->intro_music);
    if (w != NULL) {
        (void)SDL_SetWindowFullscreen(
            w, p->windowed ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
    }
}

/*
 * Restore a NOVP blob into live game state (PE open-pilot path
 * MainScreenAction param 1 → 004c9e90 + prepare-universe steps).
 *
 * PE: none — NOVP is our own format. PE's counterpart reads a .plt
 * (FUN_004cb260) into the same live state; the import path is nov_plt.
 */
void apply_save_blob(const nov_save_blob *blob,
                     sim_state *sim,
                     const nov_store *store)
{
    /* Nine of the eleven it used to take were fields of the simulation. */
    nov_pilot *pilot = &sim->pilot;
    game_ship *player = &sim->player;
    nov_player_vitals *vitals = &sim->vitals;
    nov_combat *combat = &sim->combat;
    nov_misn_log *missions = &sim->missions;
    nov_escort_fleet *escorts = &sim->escorts;
    nov_calendar *cal = &sim->cal;
    nov_world *world = &sim->world;
    hyper_dests *hyper = &sim->hyper;
    int saved_fuel;
    int deaths;
    int i;

    pilot->credits = blob->credits;
    for (i = 0; i < 6; i++) {
        pilot->cargo[i] = blob->cargo[i];
    }
    pilot->bits = blob->bits;
    pilot->inv_count = blob->inv_count;
    memcpy(pilot->inv, blob->inv, sizeof(pilot->inv));
    *escorts = blob->escorts;
    /*
     * The save carries only the elapsed day count, so the displayed
     * date has to be rebuilt: seed from the scenario's chär — which is
     * where the start date, the prefix and the " NC" suffix live — and
     * replay the elapsed days over it. Assigning cal->day alone left
     * the display showing whatever the calendar was last seeded with,
     * which for a pilot loaded at startup was the engine's no-chär
     * fallback of 1 January 2250.
     */
    {
        nov_char dc;

        if (store != NULL && nov_char_default(&dc, store) == NOV_OK) {
            nov_calendar_set_start(cal, dc.start_day, dc.start_month,
                                   dc.start_year, dc.date_prefix,
                                   dc.date_suffix);
        }
        if (blob->day > 0) {
            nov_calendar_add_days(cal, blob->day);
        }
        cal->day = blob->day;
    }
    saved_fuel = blob->fuel;
    deaths = vitals->deaths;
    nov_save_unpack_pilot_meta(blob, pilot);
    nov_save_unpack_missions(blob, missions, store);
    /* The restored slots arrive already carrying. */
    nov_misn_sync_cargo(missions, pilot);
    /*
     * The per-system record was restored by every open path except the
     * in-flight one (F9), which re-did nine of these lines itself and
     * still dropped half the tails. It lives here now so a loaded pilot
     * is whole no matter which door it came in through.
     */
    nov_legal_init(&sim->legal, &legal_map, &govts);
    nov_save_unpack_legal(blob, &sim->legal);
    nov_save_unpack_oops(blob, &oopses);
    nov_save_unpack_junk(blob, pilot);
    nov_save_unpack_defense(blob, pilot);
    nov_save_unpack_dead(blob, pilot);
    nov_save_unpack_reinf(blob, pilot);
    nov_save_unpack_explored(blob, &galaxy);
    /*
     * A pre-v17 file carries no map, which would wake the pilot to a
     * dark galaxy. Every stellar the file says was visited implies its
     * system was explored, so rebuild at least that much. For a v17
     * file this is a subset of what unpack already lit.
     */
    {
        int si;

        for (si = 0; si < 0x800; si++) {
            if ((pilot->visited[si >> 3] & (1u << (si & 7))) != 0) {
                nov_galaxy_visit(&galaxy, galaxy.spob_syst[si]);
            }
        }
    }
    nov_save_unpack_ranks(blob, &ranks);
    nov_save_unpack_crons(blob, &crons);
    if (blob->ship_id >= 128) {
        (void)game_ship_load(player, store, blob->ship_id);
    }
    (void)nov_port_rebuild_ship(&player->cls, store, player->id, pilot);
    nov_combat_free(combat);
    nov_combat_init(combat);
    (void)nov_combat_load_ship(combat, store, &player->cls);
    nov_player_vitals_init(vitals, &player->cls);
    vitals->fuel = saved_fuel > vitals->max_fuel ? vitals->max_fuel
                                                 : saved_fuel;
    vitals->deaths = deaths;
    if (blob->syst_id >= 128 && blob->syst_id != world->syst.id) {
        (void)nov_world_load_system(world, store, blob->syst_id, pilot);
        place_at_first_stellar(player, world);
        hyper_dests_build(hyper, store, &world->syst);
    }
    /*
     * The standing shown is the one for the system the pilot wakes in,
     * and being there means it is on the map (PE marks the current
     * system explored whichever way a pilot opens).
     */
    pilot->legal = nov_legal_get(&sim->legal, world->syst.id);
    nov_galaxy_visit(&galaxy, world->syst.id);
}


/*
 * Can the player jump right now? PE FUN_0045e400 brightens the nav box on
 * exactly this test: clear of the no-jump radius and at least a jump's
 * worth of fuel.
 *
 * PE: FUN_0045e400 [NavReadout] — subset, only the predicate the readout
 * brightens on; the readout itself is nov_status.
 */
int hyper_jump_ready(const game_ship *player,
                            const nov_player_vitals *vitals,
                            const nov_world *world,
                            const nov_pilot *pilot,
                            const nov_store *store)
{
    int has_normal = 0;
    int i;

    if (player == NULL || vitals == NULL || world == NULL) {
        return 0;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        return 0;
    }
    for (i = 0; i < world->stellar_count; i++) {
        if (world->stellars[i].valid &&
            (world->stellars[i].spob.flags2 & 0x3000u) == 0u) {
            has_normal = 1;
            break;
        }
    }
    return nov_hyper_clear_of_center(
        player->body.x - world->origin_x, player->body.y - world->origin_y,
        (float)nov_pilot_jump_radius_bonus(pilot, store), has_normal);
}

/*
 * Start a hyperspace departure. The jump itself is not instantaneous: PE
 * FUN_0044aa70 brakes and aligns the ship, then runs a stretch of up to
 * 50 px per frame for as long as the warp-up sound lasts (about 4.7 s for
 * a default ship). We only validate and arm here — fuel, the no-jump
 * radius (which only applies when the system holds a stellar that is not
 * a gate or wormhole) and PE's 2 px-per-frame motion test; nov_hyper_step
 * drives it and the caller completes the jump on NOV_HYPER_ARRIVED.
 *
 * PE: FUN_0044bf50 — subset, only the arm-and-validate at the jump key's
 * site (0044c195, docs/re/keys.md slot 8).
 */
int begin_hyper_jump(nov_hyper *h,
                            const game_ship *player,
                            const nov_player_vitals *vitals,
                            const nov_world *world,
                            const nov_pilot *pilot,
                            const nov_store *store,
                            nov_i16 dest_id)
{
    int has_normal = 0;
    int i;
    int moving;
    int has_fast;

    if (h == NULL || player == NULL || vitals == NULL || world == NULL) {
        return NOV_ERR_ARG;
    }
    if (vitals->fuel < NOV_FUEL_PER_JUMP) {
        printf("Insufficient energy for hyperspace jump (%d/%d, need %d).\n",
               vitals->fuel, vitals->max_fuel, NOV_FUEL_PER_JUMP);
        return NOV_ERR_ARG;
    }
    /*
     * The no-jump zone only applies when the system holds a stellar that is
     * not a hypergate or wormhole (PE spob flags2 & 0x3000).
     */
    for (i = 0; i < world->stellar_count; i++) {
        if (world->stellars[i].valid &&
            (world->stellars[i].spob.flags2 & 0x3000u) == 0u) {
            has_normal = 1;
            break;
        }
    }
    if (!nov_hyper_clear_of_center(
            player->body.x - world->origin_x,
            player->body.y - world->origin_y,
            (float)nov_pilot_jump_radius_bonus(pilot, store), has_normal)) {
        printf("Can't initiate hyperspace jump - not yet far enough away "
               "from system center.\n");
        return NOV_ERR_ARG;
    }
    /* PE threshold: rounded per-axis velocity of 2 px per 30 Hz frame. */
    moving = fabsf(player->body.vx) / NOV_TICK_HZ >= 2.0f ||
             fabsf(player->body.vy) / NOV_TICK_HZ >= 2.0f;
    has_fast = nov_hyper_has_fast_jump(player->cls.flags2,
                                       pilot != NULL &&
                                           pilot->has_fastjump);
    nov_hyper_begin(h, dest_id, has_fast, moving);
    printf("Hyperspace jump to system %d engaged.\n", (int)dest_id);
    return NOV_OK;
}

/*
 * Lift off and put the system back: the launch message, ambient traffic,
 * the escort wing and any mission specials.
 *
 * PE: FUN_00455e10 — subset, the takeoff tail; PE's ships were never
 * despawned, so it has no re-forming to do beyond posting the line.
 */
void leave_and_form_escorts(sim_state *sim,
                            port_state *port,
                            const nov_store *store,
                            int *mode)
{
    nov_i16 syst_id = sim->world.syst.id;
    float px = sim->player.body.x;
    float py = sim->player.body.y;
    char from[256];

    /* "Launching from Earth on ..." — the name goes away with landed. */
    from[0] = '\0';
    if (sim->landed != NULL) {
        snprintf(from, sizeof(from), "%s", sim->landed->spob.name);
    }
    /*
     * The PE saves the pilot on every takeoff (PilotFileWrite at
     * 00456103, with the stellar just left). Without this a session
     * that never touched the quick-save key persisted nothing at all.
     */
    if (autosave_pilot(sim, store) != NOV_OK) {
        printf("Autosave failed: %s\n", pilot_file);
    }
    leave_landed(sim, port, mode);
    if (from[0] != '\0') {
        post_launch_message(store, from, &sim->cal);
    }
    /* free+init like hyper/menu — do not stack traffic or ghost escorts. */
    respawn_system_traffic(&sim->traffic, store, syst_id, px, py);
    respawn_escorts(&sim->escorts, &sim->traffic, store, px, py,
                    sim->pilot.strict);
    respawn_mission_specials(&sim->missions, &sim->traffic, store, syst_id, px,
                             py);
}

/* Full-screen galaxy chart: all systems + nebulae + links from here. */
