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
     */
    int radar_blank;
} nov_status_bar;

void nov_status_bar_free(nov_status_bar *sb);
int nov_status_bar_load(nov_status_bar *sb,
                        SDL_Renderer *ren,
                        const nov_store *store,
                        nov_i16 intf_id);
void nov_status_bar_layout(nov_status_bar *sb, int win_w, int win_h);
int nov_status_view_w(const nov_status_bar *sb, int win_w);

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
                     const char *target_name,
                     int target_can_land,
                     float px,
                     float py,
                     /*
                      * Nav readout (PE FUN_0045e400): the two-line box that
                      * shows the jump destination. `nav_mode` is the ship's
                      * +0x6a; `dest_name` is the destination system, or NULL
                      * for "No Destination". `dest_ready` brightens the box
                      * only when the jump is actually possible right now
                      * (clear of the no-jump radius and fuel >= 100).
                      */
                     int nav_mode,
                     const char *dest_name,
                     int dest_ready);

#ifdef __cplusplus
}
#endif

#endif /* NOV_STATUS_H */
