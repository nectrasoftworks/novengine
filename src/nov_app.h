/*
 * novengine app-internal header: the shared state and helpers that used
 * to be file-scope in main.c, now split across the app modules. This is
 * NOT part of the public engine API (include/) — novcore must not
 * include it.
 */
#ifndef NOV_APP_H
#define NOV_APP_H

#include "nov_asteroid.h"
#include "nov_misn.h"
#include "nov_board.h"
#include "nov_char.h"
#include "nov_combat.h"
#include "nov_cron.h"
#include "nov_junk.h"
#include "nov_oops.h"
#include "nov_dialog.h"
#include "nov_display.h"
#include "nov_escort.h"
#include "nov_flet.h"
#include "nov_galaxy.h"
#include "nov_govt.h"
#include "nov_hyper.h"
#include "nov_keys.h"
#include "nov_legal.h"
#include "nov_map.h"
#include "nov_rules.h"
#include "nov_nebu.h"
#include "nov_pict.h"
#include "nov_pilotlog.h"
#include "nov_port.h"
#include "nov_port_ui.h"
#include "nov_prefs.h"
#include "nov_profile.h"
#include "nov_sound.h"
#include "nov_rank.h"
#include "nov_rle.h"
#include "nov_save.h"
#include "nov_shan.h"
#include "nov_ship.h"
#include "nov_spob.h"
#include "nov_starfield.h"
#include "nov_store.h"
#include "nov_strl.h"
#include "nov_syst.h"
#include "nov_traffic.h"
#include "nov_world.h"

#include <SDL.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


/* Unique hyperlink destinations from the current sÿst (name-deduped). */
typedef struct hyper_dests {
    int    count;
    int    selected;
    nov_i16 id[NOV_SYST_MAX_HYPER];
    nov_i16 gx[NOV_SYST_MAX_HYPER];
    nov_i16 gy[NOV_SYST_MAX_HYPER];
    char   name[NOV_SYST_MAX_HYPER][48];
} hyper_dests;

typedef struct game_ship {
    nov_i16        id;
    nov_ship_class cls;
    nov_shan       shan;
    nov_sprite     sprite;
    nov_sprite     glow; /* engine glow; optional */
    int            has_glow;
    int            glow_w;
    int            glow_h;
    nov_body       body;
} game_ship;

/*
 * The player's per-frame carry-over: input intents the event handlers set,
 * and the counters the frame accumulates between ticks. Nine loose globals
 * threaded in one at a time until they were recognised as one thing. A
 * test can zero this and assert on it directly.
 */
typedef struct player_accum {
    int   fire_primary;   /* set by the fire key, consumed by the frame */
    int   fire_secondary;
    int   afterburning;   /* recomputed each frame from the held key */
    float ab_drain;       /* fuel owed by the afterburner, sub-unit */
    float fuel_regen_accum;
    int   fuel_tenths;
    float land_dwell;     /* seconds held steady over a landing target */
    /*
     * Desired heading in degrees while the turn-toward key is held (PE
     * ship +0x68, written at 0044c0b1), or < 0 for none. The frame
     * steers toward it at the hull's turn rate; a manual turn key wins.
     */
    float turn_to;
} player_accum;

/*
 * What the player's frame needs to reach the screen. Separated from the
 * simulation fields so a headless caller can see what it is leaving out:
 * pass a zeroed one and the hyperspace-arrival branch simply skips its
 * texture work.
 */
typedef struct player_render {
    SDL_Renderer *ren;
    SDL_Texture **nebu_tex;
    int          *nebu_w;
    int          *nebu_h;
    SDL_Texture **tex;
    int          *last_frame;
} player_render;

/*
 * Build with a designated initialiser, never field-by-field: an omission
 * then reads as NULL rather than as whatever was on the stack.
 */
typedef struct player_frame {
    const Uint8        *keys;
    const nov_keymap   *km; /* held controls honour the player's bindings */
    game_ship          *player;
    nov_player_vitals  *vitals;
    nov_pilot          *pilot;
    nov_combat         *combat;
    nov_world          *world;
    nov_traffic        *traffic;
    const nov_store    *store;
    float               dt;
    nov_calendar       *cal;
    nov_misn_log       *missions;
    nov_escort_fleet   *escorts;
    nov_legal          *legal;
    nov_hyper          *hyper_state;
    hyper_dests        *hyper;
    nov_galaxy         *galaxy;
    const nov_nebu_set *nebulae;
    const nov_nebu    **active_nebu;
    /* Salary on a day boundary; read-only. */
    const nov_rank_table *ranks;
    /* Timed events on a day boundary; firing records into the table. */
    nov_cron_table       *crons;
    /* Planetary disasters, rolled on the same boundary. */
    nov_oops_table       *oopses;
    nov_map_state        *map;
    /* Jumps still owed by a plotted course, and reinforcement state. */
    int                *multi_jump_left;
    float              *reinforce_cooldown;
    int                *reinforce_blocked;
    /*
     * Hyperspace flash outputs (g_disp.hyper_flash / g_disp.jump_flash
     * in production); NULL for a headless caller, which skips both. The
     * pref is passed by value so the bundle stays the whole story.
     */
    float              *hyper_flash;
    int                *jump_flash;
    int                 hyper_fx; /* "Hyperspace Effects" pref, un-inverted */
    player_accum       *acc;
    player_render       render;
    /*
     * The current selections, for the turn-toward key: an NPC slot and a
     * stellar index, each -1 for none. Passed in rather than reached for,
     * so a headless caller can drive them.
     */
    int                 target;
    int                 stellar_target;
} player_frame;

enum {
    MODE_SPACE = 0,
    MODE_LANDED = 1,
    /*
     * Legacy value. The PE has no separate hyperspace screen — the map is
     * the destination picker — so nothing enters this mode any more. The
     * branches still guarded on it are unreachable; kept for now so the
     * enum values do not shift under the save format.
     */
    /*
     * 2 was a separate hyperspace screen. The PE has no such thing —
     * the map dialog is the destination picker (docs/re/map.md §12
     * rows 1, 14, 15) — so the value is retired rather than reused, to
     * keep any stale integer in a save or a log from meaning something
     * new.
     */
    MODE_MAP = 3,
    MODE_MENU = 4 /* PE main screen: New / Open / Quit (FUN_00486ed0) */
};

/* --- prefs the render/dialog layers share (defined in main.c) --- */
extern int g_prefs_glows;
extern float g_prefs_bright;
extern int g_prefs_running_lights;
extern int g_prefs_weapon_fx;
extern int g_prefs_ambient_snd;
/*
 * "Hyperspace Effects" (DITL 4003 item 21) — PE DAT_005914e0, stored
 * INVERTED there (checkbox on = byte 0, 00488b52); this mirror keeps the
 * checkbox sense. Gates the departure gamma flash (0044aa95) and the
 * arrival white frame (CE hook 00872384).
 */
extern int g_prefs_hyper_fx;

/* --- nov_draw.c --- */
void debug_shot(SDL_Renderer *ren, int win_w, int win_h, int *running);
void present_frame(SDL_Renderer *ren, int win_w, int win_h, int *running);
SDL_Texture *frame_texture(SDL_Renderer *ren, const nov_sprite *sp, int frame);
/*
 * As frame_texture, but the texture is owned by the draw layer's cache and
 * must not be destroyed by the caller. For the per-frame draw path, where
 * building and tearing down a texture per visible object dominated the
 * frame. Cleared by nov_draw_texcache_clear at shutdown.
 *
 * PE: none — SDL texture cache; PE's decoded sprites live in SpriteWorld
 * for the life of the program.
 */
SDL_Texture *frame_texture_cached(SDL_Renderer *ren, const nov_sprite *sp,
                                  int frame);
void nov_draw_texcache_clear(void);
SDL_Texture *image_texture(SDL_Renderer *ren, const nov_image *img);
void draw_nebula(SDL_Renderer *ren, SDL_Texture *nebu_tex, int img_w,
                 int img_h, int win_w, int win_h, float cam_x, float cam_y);
void draw_engine_glow(SDL_Renderer *ren, const nov_sprite *glow, int glow_w,
                      int glow_h, int frame, float screen_x, float screen_y,
                      int scale);
int npc_display_frame(const nov_npc *n);
void draw_npcs(SDL_Renderer *ren, const nov_traffic *traffic, float cam_x,
               float cam_y, int scale, const nov_disp *disp);
void draw_fx(SDL_Renderer *ren, const nov_traffic *traffic, float cam_x,
             float cam_y);
/*
 * Load the stellar bracket art (cicn 10000-10007) once at startup; the
 * stellar draw has no store to load it from lazily. Safe to call twice.
 *
 * PE: none — startup convenience; PE loads each cicn where it draws it.
 */
void nov_draw_load_brackets(SDL_Renderer *ren, const nov_store *st);
/*
 * Corner brackets on the selected target. Draws cicn 10008–10023 (four
 * corners × attacking red / other yellow / your own green / disabled
 * grey) at the target's bound box, pushed out by g_disp.target_flash
 * (decayed by the tick).
 *
 * PE: FUN_0042ede0 — match.
 */
void draw_target_brackets(SDL_Renderer *ren,
                          const nov_store *st,
                          const nov_traffic *traffic,
                          int target,
                          float cam_x,
                          float cam_y,
                          int scale);
void play_weapon_sound(const nov_combat *c, int slot);
void draw_beam(SDL_Renderer *ren, const nov_shot *s, float cam_x, float cam_y);
void draw_shots(SDL_Renderer *ren, const nov_combat *combat, float cam_x,
                float cam_y);
void draw_stars(SDL_Renderer *ren, const nov_starfield *sf,
                const nov_disp *disp);
void stellar_color(const nov_spob *s, Uint8 *r, Uint8 *g, Uint8 *b);
void draw_circle(SDL_Renderer *ren, int cx, int cy, int radius);
void fill_circle(SDL_Renderer *ren, int cx, int cy, int radius);
void draw_stellars(SDL_Renderer *ren, const nov_world *world, float cam_x,
                   float cam_y, int win_w, int win_h,
                   const nov_stellar *selected,
                   const nov_disp *disp);
int load_landscape_tex(SDL_Renderer *ren, const nov_store *store,
                       nov_i16 pict_id, SDL_Texture **out_tex);
int load_pict_strip_frames(SDL_Renderer *ren, const nov_store *store,
                           nov_i16 pict_id, int frame_h, int max_frames,
                           SDL_Texture **out_tex, int *out_n, int *out_fw,
                           int *out_fh);
void refresh_nebula_tex(SDL_Renderer *ren, const nov_nebu_set *nebulae,
                        const nov_syst *syst, const nov_nebu **active_nebu,
                        SDL_Texture **nebu_tex, int *nebu_w, int *nebu_h);
void draw_ring(SDL_Renderer *ren, int cx, int cy, int r);

/* --- shared runtime state (defined in main.c) --- */
extern nov_i16 g_dominated_syst;
extern player_accum g_player_acc;

/*
 * Main-screen art, loaded once at boot and drawn until the game starts.
 *
 * Twenty-two globals until they were read as what they are: a few images,
 * a few animation strips, and the six buttons. An image is a texture and
 * the size it was decoded at; a strip is its frames plus the cell size
 * they share. Nothing here is touched after loading except by the draw.
 */
typedef struct menu_image {
    SDL_Texture *tex;
    int          w;
    int          h;
} menu_image;

typedef struct menu_strip {
    SDL_Texture *tex[16];
    int          n;  /* frames actually loaded */
    int          cw; /* cell size; every frame shares it */
    int          ch;
} menu_strip;

typedef struct menu_art {
    menu_image   title;
    menu_image   splash;
    nov_sprite   btn_sp[6];      /* pixel masks, for hit-testing */
    SDL_Texture *btn_tex[6][2];  /* [button][normal|pressed] */
    int          btn_sizes[6][2];
    int          btn_loaded;
    menu_strip   logo;
    menu_strip   slide[3];
    menu_strip   roll;
} menu_art;

extern menu_art g_menu_art;

/*
 * The PE's display pass: where each object ended up on screen this frame,
 * and the camera it was placed against. The simulation fills it, the draw
 * consumes it, and nothing else looks at it — the two halves of the frame
 * meeting across one structure rather than six loose arrays.
 */
typedef struct display_pass {
    float    cam_x;
    float    cam_y;
    nov_disp stellar[NOV_WORLD_MAX_STELLARS];
    nov_disp roid[NOV_ROID_MAX];
    nov_disp star[NOV_STARFIELD_MAX];
    nov_disp ship[NOV_MAX_NPCS];
    /*
     * Target-bracket convergence offset in pixels — PE DAT_00735494.
     * Selecting an off-screen target sets it to 256 and it decays at 60
     * px/sec (0042ede0), so the brackets fly in on the new target.
     */
    float target_flash;
    /* The stellar brackets' own copy of it — PE DAT_00735490. */
    float stellar_flash;
    /*
     * The hyperspace departure gamma-flash level — PE DAT_007354a0.
     * -1 idle; while a jump runs, the percent-toward-white the PE hands
     * its per-frame screen-gamma setter (nov_hyper_flash_level), clamped
     * to 0..100 by update_player exactly as UpdatePlayer's entry block
     * does. GameLoop seeds the PE global to -1 (00417656); zero-init
     * lands in the same idle state on the first non-jump frame.
     */
    float hyper_flash;
    /*
     * The arrival white frame: latched by hyperspace arrival, hypergate
     * and wormhole transits (PE 0044f729 / 00456767 / 00456f27, the CE
     * pref hook 00872384), consumed by the next world_frame, which
     * paints the window white once — the PE fills its erase colour white,
     * presents, and puts the colour back (004b6990/004b6b90/004b6850).
     */
    int jump_flash;
} display_pass;

extern display_pass g_disp;

/*
 * The bottom-left message line (PE FUN_0047e2d0 / DAT_0073130c): one
 * slot, eight-second decay, white 12pt at the view's bottom-left in
 * flight and on the map. Post ONLY what a player is meant to read —
 * developer diagnostics stay on stdout.
 */
extern char  g_msg_text[256];
extern float g_msg_time;
void nov_message_post(const char *text);
/* The PE's DAT_007354aa: silence the message line wholesale. */
void nov_message_suppress(int on);
void post_launch_message(const nov_store *st,
                         const char *spob_name,
                         const nov_calendar *cal);
void post_arrival_message(const nov_store *st,
                          const char *syst_name,
                          const nov_calendar *cal,
                          int how);

/*
 * The tick's own scratch: the timers pacing the things it does
 * occasionally rather than every frame, and the state a hyperspace jump
 * carries across one. Nine counters that only the tick advances.
 */
typedef struct tick_scratch {
    float   traffic_arrival;    /* seconds toward the next hyper arrival */
    float   fleet;              /* toward the next flët */
    float   bomb;               /* a lit bomb's fuse */
    float   hector;             /* toward the next Hector roll */
    int     hector_on;          /* he is out there already */
    nov_i16 roid_syst;          /* which system the asteroid field is for */
    int     multi_jump_left;    /* hops still owed by a plotted course */
    float   reinforce_cooldown; /* before this system can call again */
    int     reinforce_blocked;  /* a call was already refused */
} tick_scratch;

extern tick_scratch g_tick;

/*
 * The simulation: everything a playthrough changes.
 *
 * The line drawn here is "what starting a new pilot resets". The scenario's
 * own data — the resource store, the government, rank, crön and flët
 * tables, the nebula set, the legal topology — stays outside it, because
 * those are read-only for the life of the process and belong to the
 * scenario rather than to the pilot flying it.
 *
 * Naming it is what lets a harness save, clear or compare a whole
 * simulation instead of doing it field by field and missing one, which is
 * exactly how tools/nov_test_app.c came to have a reproducibility question
 * it could not close.
 */
typedef struct sim_state {
    nov_world          world;
    nov_traffic        traffic;
    nov_combat         combat;
    game_ship          player;
    nov_player_vitals  vitals;
    nov_pilot          pilot;
    nov_misn_log       missions;
    nov_escort_fleet   escorts;
    nov_calendar       cal;
    nov_legal          legal;
    nov_hyper          hyper_state;
    hyper_dests        hyper;
    nov_asteroid_field roids;
    nov_starfield      starfield;
    const nov_nebu    *active_nebu;
    const nov_stellar *landed;   /* the stellar we are on, or NULL */
    const nov_stellar *land_tgt; /* the one being approached, or NULL */
    /*
     * The selected target ship — PE player record +0x70, an index into
     * the NPC array, or -1 for none. See docs/re/keys.md.
     *
     * It is a slot index into an array that gets reused, so it is a
     * dangling reference waiting to happen: nov_target_forget() must be
     * called whenever a slot dies, and is wired into the same place
     * traffic_forget_slot is.
     */
    int                target;
    /*
     * The selected stellar — PE nav mode 2, player record +0x6a/+0x6c.
     * An index into world.stellars, or -1. Reloading the system rebuilds
     * that array, so this is cleared wherever the world is.
     */
    int                stellar_target;
} sim_state;

extern sim_state g_sim;

/*
 * g_sim.target, revalidated against the pool and cleared if the ship it
 * named is gone. Everything that reads the selection goes through this
 * rather than the field, so a reused slot cannot be mistaken for the
 * ship that used to hold it.
 *
 * PE: none — every PE reader re-validates ship+0x70 in place.
 */
int nov_target_current(void);

/*
 * g_sim.stellar_target, bounds-checked against the current system, or -1.
 * Same discipline as nov_target_current: the array is rebuilt on every
 * system change, so nothing reads the field directly.
 *
 * PE: none — same discipline, for PE's nav mode 2.
 */
int nov_stellar_target_current(void);

/*
 * Reload the status bar if the player's hull calls for a different ïntf
 * (PE FUN_004cda50). Cheap to call every frame — it compares ids first.
 *
 * PE: FUN_004cda50 — match.
 */
void sync_status_bar_intf(void);
const nov_stellar *nov_stellar_target(void);

/*
 * The spaceport: which screen is up and what it is showing.
 *
 * Sixteen globals, and — more to the point — most of the argument list of
 * every landed helper. activate_hub_service took twenty-five parameters,
 * of which eleven were fields of the simulation and eight were these. A
 * function that needs the port needs the port, not eight pieces of it.
 */
typedef struct port_state {
    int                   screen;   /* LAND_* */
    SDL_Texture          *tex;      /* the landscape behind the chrome */
    /*
     * The one-at-a-time mission offer: which jobs have been turned down
     * at this location, and when the next one is due. The PE runs the
     * same two pieces of state (DAT_00773eed and DAT_00776af4).
     */
    nov_misn_offer_state  offer_state;
    unsigned              offer_due_ms;
    int                   hub_ids[HUB_MAX];
    /* 1 when the stellar offers that service; the rest draw greyed. */
    int                   hub_on[HUB_MAX];
    int                   hub_n;
    int                   hub_sel;
    /*
     * The hub button currently held down (a HUB_* id, -1 none). The PE
     * spins while the mouse is down, drawing the button hilited, and
     * commits only if the release lands on the same button
     * (FUN_0049fe10's track loop).
     */
    int                   hub_pressed;
    int                   trade_sel;
    /*
     * The two seated jünk rows (PE DAT_007d4bb2/B4, recomputed when the
     * exchange opens at 0048c730): record slots into the jünk table, -1
     * for an empty seat. Row 6 = the type this stellar buys, row 7 =
     * the type it sells.
     */
    int                   junk_bought_row;
    int                   junk_sold_row;
    nov_port_outfit_list  outfit_shop;
    /*
     * Per-visit outfitter flags (PE statics DAT_007d4c08/09, cleared when
     * the dialog opens at 0048eb2d): once a map is bought or the record
     * cleaned, that category greys out for the rest of the visit
     * (00491950 reads them; the purchase path 00427770 sets them).
     */
    int                   outfit_bought_map;
    int                   outfit_cleaned_record;
    /*
     * Owned counts when the outfitter opened (PE 0048ea70's stack
     * snapshot): an item sold back down to this count refunds at FULL
     * price — buying and selling within one visit is a free undo; only
     * below the snapshot does the 50% cut apply. Indexed by id − 128.
     */
    nov_i16               outfit_open_owned[0x200];
    /*
     * The bar's news dialog text (PE 0047d600), composed once when the
     * dialog opens: a crön's line, an öops story, or the quiet-day
     * fallback, under the STR# 8100 headline.
     */
    char                  news_head[128];
    char                  news_text[512];
    nov_port_ship_list    ship_shop;
    /* The mission board, rebuilt by whichever screen was entered last. */
    nov_misn_offer        offers[NOV_MISN_OFFER_MAX];
    int                   offer_count;
    int                   offer_sel;
    int                   offer_loc;
    /* A mission offered by hail rather than by the board. */
    nov_misn              pending_misn;
    nov_i16               pending_misn_id;
    int                   escort_hail_npc;
    /*
     * The plunder dialog (PE FUN_00482940, DLOG 1011 + PICT 8515). The
     * boarding is a conversation, not a single roll: each thing you take
     * raises the chance the crew scuttles the ship under you, so the
     * victim, what it turned out to be carrying and the running danger
     * all have to persist between button presses.
     */
    int                   board_npc; /* NPC slot, -1 when not boarding */
    nov_board_loot        board_loot;
    nov_board_in          board_in;
    float                 board_danger;
    int                   board_took; /* anything taken yet */
    /*
     * The post-accept briefing (Bible BriefText). Held as expanded text
     * because the dësc is resolved once, at accept, when the mission's
     * substitution context is still to hand.
     */
    char                  brief_title[96];
    char                  brief_text[NOV_DESC_MAX];
    int                   brief_return; /* screen to restore on Okay */
    /*
     * The comms dialog (PE DLOG 1007). Open while hailing a ship: the
     * NPC slot, the reply it gave, and the class/status lines beside it.
     */
    /*
     * The capture prompt (PE DLOG 1018, runner 00497eb0): "keep your old
     * ship as an escort?" — armed when a capture succeeds and the two
     * PE gates pass. Holds the prize hull until the player answers.
     */
    int                   capture_ask;   /* 1 while the prompt is up */
    nov_i16               capture_prize; /* the captured hull's ship id */
    int                   capture_npc;   /* the boarded slot to despawn */
    int                   comm_npc; /* NPC slot, -1 when closed */
    char                  comm_msg[240];
    char                  comm_class[96];
    char                  comm_status[64];
    nov_i16               comm_pict;
    /* Govt Flags2 bit 0: the {1,4,2} bribe item set (FUN_004a0bc0). */
    int                   comm_bribe;
    /* STR# 150 label for the middle button: 23 / 25 / 32 (1-based). */
    int                   comm_middle;
} port_state;

extern port_state g_port;

/* --- nov_mapui.c --- */
void map_find_apply(nov_map_state *m, const nov_galaxy *gal, const char *text,
                    const nov_i16 *links);
nov_i16 map_spob_syst(const nov_galaxy *g, nov_i16 spob_id);
int map_dominated_syst(nov_i16 syst_id);
const char *map_syst_name(const nov_galaxy *g, nov_i16 id);
void hyper_dests_clear(hyper_dests *hd);
void hyper_dests_build(hyper_dests *hd, const nov_store *store,
                       const nov_syst *syst);
void draw_galaxy_full(SDL_Renderer *ren, int win_w, int win_h,
                      const nov_galaxy *gal, const nov_nebu_set *nebs,
                      nov_i16 here_id, const nov_map_state *ms,
                      const nov_syst *here, nov_port_ui *pui,
                      const nov_legal *lg,
                      int (*dominated_here)(nov_i16 syst_id),
                      const nov_govt_table *gt, const nov_misn_log *missions,
                      const nov_store *store, const nov_calendar *cal);

/* --- nov_dlgui.c --- */
enum { DLG_LIST_ROW_H = 15 };
void build_keys_dialog(nov_dialog *d, const nov_keymap *keys,
                       const nov_ditl *ditl, int ditl_ok, int armed);
void build_prefs_dialog(nov_dialog *d, nov_prefs *p, const nov_ditl *ditl,
                        int ditl_ok, const nov_store *store);
void build_map_find_dialog(nov_dialog *d, char *text, size_t text_sz);
void build_trade_qty_dialog(nov_dialog *d,
                            const char *caption,
                            char *text,
                            size_t text_sz);
void build_new_pilot_dialog(nov_dialog *d, char *name, size_t name_sz,
                            char *ship, size_t ship_sz, char *file,
                            size_t file_sz, int *gender, int *strict);
void build_open_pilot_dialog(nov_dialog *d, int *sel, int row_count);
void build_about_dialog(nov_dialog *d);
void build_confirm_dialog(nov_dialog *d, const char *msg);
void dialog_origin(const nov_dialog *d, int win_w, int win_h, int *ox,
                   int *oy);
void draw_dialog(SDL_Renderer *ren, const nov_dialog *d, int win_w, int win_h,
                 int hover, const char rows[][64], int row_count);

/* --- shared rule tables (defined in main.c) --- */
extern nov_rank_table ranks;
extern nov_cron_table crons;
extern nov_oops_table oopses;
extern nov_junk_table junks;
extern nov_flet_table flets;
extern nov_govt_table govts;
extern nov_legal_map legal_map;

/* nov_rules.c moved to novcore; see include/nov_rules.h. */

/* --- nov_session.c --- */
void game_ship_clear(game_ship *gs);
void build_save_blob(nov_save_blob *blob, const nov_pilot *pilot,
                     const game_ship *player, const nov_player_vitals *vitals,
                     const nov_calendar *cal, nov_i16 syst_id,
                     const nov_escort_fleet *escorts, const nov_legal *lg,
                     const nov_misn_log *missions);
int load_glow_sprite(const nov_store *store, nov_i16 image_id, nov_sprite *out,
                     int *out_w, int *out_h);
int game_ship_load(game_ship *gs, const nov_store *store, nov_i16 ship_id);
int game_ship_next(game_ship *gs, const nov_store *store, int dir);
void place_at_first_stellar(game_ship *gs, const nov_world *world);
int char_rnd4(void);
int star_rnd(int n);
void apply_char_start(const nov_char *c, const nov_store *store,
                      nov_pilot *pilot, game_ship *player, nov_world *world,
                      hyper_dests *hyper, nov_calendar *cal, nov_legal *lg,
                      const nov_legal_map *lmap, const nov_govt_table *gt);
void place_after_hyper(game_ship *gs, const nov_world *world, nov_i16 from_gx,
                       nov_i16 from_gy);
const char *hub_name(int id);
void land_build_hub(const nov_spob *spob, int can_recharge, int *hub_ids,
                    int *hub_on, int *hub_n);
void print_desc_preview(const char *label, const char *text);
void enter_landed(const nov_stellar *st, sim_state *sim, port_state *port,
                  const nov_store *store, SDL_Renderer *ren,
                  float *ambient);
void leave_landed(sim_state *sim, port_state *port, int *mode);
/*
 * Rebuild the available-mission list after a mission changes state —
 * the PE's second and last rebuild trigger.
 */
/* Install the world-side set-expression effects (C/E/H, M/N, T, Y/U). */
void install_scriptfx(void);

void misn_pool_refresh(const nov_store *store, sim_state *sim,
                       const nov_stellar *st);

/*
 * The player's Contribute mask — the ship's, plus every outfit's. Both
 * the offer gates and the crön tick ask for it.
 */
void player_contrib_mask(const nov_store *store, sim_state *sim,
                         nov_u32 out[2]);

/* Arrive somewhere that offers missions; start the approach timer. */
void port_arm_offer(port_state *port, int avail_loc);

/* One idle pass: put an offer on screen if one is due. */
int port_tick_offer(port_state *port, int avail_loc,
                    const nov_store *store, sim_state *sim);

void shop_offers_on_enter(int loc, int ret_screen,
                          const nov_store *store, const nov_stellar *st,
                          sim_state *sim, port_state *port,
                          int *offer_return);
void activate_hub_service(int svc,
                          sim_state *sim,
                          port_state *port,
                          const nov_store *store,
                          int *mode,
                          int *misn_offer_return);
/*
 * Not collapsed onto sim_state: update_player calls this and holds a
 * player_frame, not a simulation. Folding sim_state into player_frame is
 * the move that would fix both, and it is a bigger one than this.
 *
 * PE: FUN_0044f3d0 — subset, the system swap and arrival.
 */
int do_hyper_jump(game_ship *player, nov_world *world, nov_combat *combat,
                  nov_traffic *traffic, nov_player_vitals *vitals,
                  const nov_pilot *pilot,
                  const nov_store *store, const nov_nebu_set *nebulae,
                  const nov_nebu **active_nebu, SDL_Renderer *ren,
                  SDL_Texture **nebu_tex, int *nebu_w, int *nebu_h,
                  nov_i16 dest_id);
void after_hyper_calendar(nov_misn_log *missions, nov_calendar *cal,
                          nov_pilot *pilot, const nov_store *store,
                          nov_i16 syst_id);
void respawn_mission_specials(nov_misn_log *missions, nov_traffic *traffic,
                              const nov_store *store, nov_i16 syst_id,
                              float px, float py);
void respawn_escorts(nov_escort_fleet *fleet, nov_traffic *traffic,
                     const nov_store *store, float px, float py,
                     int strict_play);
/*
 * Give idle traffic somewhere to be. Takes the government table rather
 * than reading the global, so a harness can control what the ships see.
 *
 * PE: FUN_0040c790 — close, PE picks per ship as it goes idle.
 */
void assign_traffic_destinations(nov_traffic *traffic, const nov_world *world,
                                 const nov_govt_table *gt);
void respawn_system_traffic(nov_traffic *traffic, const nov_store *store,
                            nov_i16 syst_id, float cx, float cy);
void apply_prefs(const nov_prefs *p, SDL_Window *w);
/*
 * Write the game to the current pilot file, as the PE does on every
 * takeoff (00456103) and on a strict-play death (0044da30).
 */
int autosave_pilot(sim_state *sim, const nov_store *store);

void apply_save_blob(const nov_save_blob *blob, sim_state *sim,
                     const nov_store *store);
int hyper_jump_ready(const game_ship *player, const nov_player_vitals *vitals,
                     const nov_world *world, const nov_pilot *pilot,
                     const nov_store *store);
int begin_hyper_jump(nov_hyper *h, const game_ship *player,
                     const nov_player_vitals *vitals, const nov_world *world,
                     const nov_pilot *pilot, const nov_store *store,
                     nov_i16 dest_id);
void leave_and_form_escorts(sim_state *sim, port_state *port,
                            const nov_store *store, int *mode);

/* --- nov_player.c --- */
/*
 * The player's frame. PE keeps this as one function bracketed by profiler
 * slot 2; ours was spread through the main loop. Same operations in the
 * same order: input, afterburner, physics, the hyperspace departure,
 * vitals recharge and fuel regeneration.
 *
 * PE: FUN_0044aa70 [UpdatePlayer] — match.
 */
void update_player(player_frame *pf);

#endif /* NOV_APP_H */
