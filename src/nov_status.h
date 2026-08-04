#ifndef NOV_STATUS_H
#define NOV_STATUS_H

#include "nov_combat.h"
#include "nov_intf.h"
#include "nov_port.h"
#include "nov_traffic.h"
#include "nov_world.h"

#include <SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Status bar layout: PICT-local coords → screen (right strip). */
typedef struct nov_status_bar {
    nov_intf     intf;
    nov_i16      intf_id; /* which ïntf is loaded, for change detection */
    SDL_Texture *bg;
    int          pict_w;
    int          pict_h;
    int          ox;
    int          oy;
    int          sw;
    int          sh;
    float        scale;
    int          loaded;
    /*
     * 1 while sensor interference is blanking the scope this frame — see
     * nov_interf.h. The caller rolls it once per frame and stores it here.
     *
     * PE: FUN_0045d030 [interference roll] — match.
     */
    int radar_blank;
    /* Effective interference, for the per-contact dropout and blink. */
    int radar_interf;
} nov_status_bar;

void nov_status_bar_free(nov_status_bar *sb);
int nov_status_bar_load(nov_status_bar *sb,
                        SDL_Renderer *ren,
                        const nov_store *store,
                        nov_i16 intf_id);
void nov_status_bar_layout(nov_status_bar *sb, int win_w, int win_h);
int nov_status_view_w(const nov_status_bar *sb, int win_w);

/*
 * What the target panel shows — the fields PE FUN_0045f530 reads. The
 * caller resolves them from the selected NPC so this file stays free of
 * pilot/govt headers; `pict` is the PICT 3000+gfx target picture, drawn
 * additively (the art marks transparency with black), and stays owned by
 * the caller.
 *
 * PE: FUN_0045f530 [target display] — match, these are the fields it reads.
 */
typedef struct nov_status_target {
    int          valid;    /* 0 → the panel reads "No Target" */
    const char  *name;     /* escort/përs/class display name */
    const char  *subtitle; /* class subtitle, may be empty */
    SDL_Texture *pict;     /* may be NULL */
    int          pict_w;
    int          pict_h;
    float        shields;
    float        max_shields;
    float        armor;
    float        max_armor;
    int          disabled;
    int          hector;      /* the status line reads "Ambrosia" */
    int          hide_status; /* shïp flag 0x0200 */
    int          armor_disp;  /* shïp flag 0x0100 */
    const char  *corner;      /* govt name / "Escort" / "Fighter" / NULL */
} nov_status_target;

void nov_status_draw(SDL_Renderer *ren,
                     nov_status_bar *sb,
                     int win_w,
                     int win_h,
                     const nov_world *world,
                     const nov_traffic *traffic,
                     const nov_player_vitals *vitals,
                     const nov_combat *combat,
                     const nov_pilot *pilot,
                     const char *ship_name,
                     const nov_status_target *targ,
                     float px,
                     float py,
                     /*
                      * Nav readout (PE FUN_0045e400): the two-line box that
                      * shows the jump destination. `nav_mode` is the ship's
                      * +0x6a; `dest_name` is the destination system, or NULL
                      * for "No Destination". `dest_ready` brightens the box
                      * only when the jump is actually possible right now
                      * (clear of the no-jump radius and fuel >= 100).
                      *
                      * PE: FUN_0045e400 [NavReadout] — match.
                      */
                     int nav_mode,
                     const char *dest_name,
                     int dest_ready);

#ifdef __cplusplus
}
#endif

#endif /* NOV_STATUS_H */
