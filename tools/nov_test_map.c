/*
 * Star map: the fixed 1:SCALE projection, the seven-level zoom ladder and
 * the hyperspace destination selection. See docs/re/map.md.
 * PE map dialog 004a3aa0, draw 004a51f0, filter 004a74f0.
 */
#include "nov_govt.h"
#include "nov_map.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        printf("FAIL: %s\n", msg);
        fails++;
    } else {
        printf("ok: %s\n", msg);
    }
}

int main(void)
{
    /* Projection is centre + (v - pan)/scale, uniform on both axes. */
    {
        nov_map_state m;
        int x;
        int y;

        nov_map_init(&m);
        m.scale = 1.0f;
        nov_map_project(&m, 238, 218, 0, 0, &x, &y);
        expect(x == 238 && y == 218, "the pan point lands on the canvas centre");

        nov_map_project(&m, 238, 218, 100, -50, &x, &y);
        expect(x == 338 && y == 168,
               "at scale 1 a galaxy unit is one pixel");

        m.scale = 2.0f;
        nov_map_project(&m, 238, 218, 100, -50, &x, &y);
        expect(x == 288 && y == 193,
               "scale is a divisor: bigger means zoomed out");

        m.pan_x = 100;
        m.pan_y = -50;
        nov_map_project(&m, 238, 218, 100, -50, &x, &y);
        expect(x == 238 && y == 218, "panning re-centres on the pan point");

        /* There is no fit-to-bounds anywhere: two points keep their ratio. */
        {
            int ax;
            int bx;

            nov_map_init(&m);
            m.scale = 1.0f;
            nov_map_project(&m, 0, 0, 10, 0, &ax, NULL);
            nov_map_project(&m, 0, 0, 20, 0, &bx, NULL);
            expect(bx - ax == 10,
                   "spacing depends only on scale, never on the data bounds");
        }
    }

    /* Projection and unprojection round-trip. */
    {
        nov_map_state m;
        int x;
        int y;
        int gx;
        int gy;

        nov_map_init(&m);
        m.pan_x = 300;
        m.pan_y = -120;
        nov_map_project(&m, 238, 218, 512, 64, &x, &y);
        nov_map_unproject(&m, 238, 218, x, y, &gx, &gy);
        expect(abs(gx - 512) <= 1 && abs(gy - 64) <= 1,
               "unproject inverts project to within a pixel");
    }

    /* Seven zoom levels, gated at 0.5 and 2.0. */
    {
        nov_map_state m;
        int steps;
        float levels[16];
        int n = 0;

        nov_map_init(&m);
        expect(m.scale == NOV_MAP_SCALE_INIT, "the map opens at 0.5625");

        /* Walk all the way in, then all the way out, collecting levels. */
        while (nov_map_zoom_in(&m)) {
            ;
        }
        levels[n++] = m.scale;
        expect(m.scale > NOV_MAP_SCALE_MIN * 0.8f &&
                   m.scale < NOV_MAP_SCALE_MIN,
               "zooming in stops just below the 0.5 gate");
        for (steps = 0; steps < 20 && nov_map_zoom_out(&m); steps++) {
            levels[n++] = m.scale;
        }
        expect(n == 7, "there are exactly seven zoom levels");
        expect(m.scale > NOV_MAP_SCALE_MAX,
               "zooming out stops just past the 2.0 gate");
        expect(fabsf(levels[0] - 0.421875f) < 0.0001f,
               "the closest level is 0.421875 (237%)");
        expect(fabsf(levels[3] - 1.0f) < 0.0001f,
               "the middle level is exactly 1.0 (100%)");
    }

    /* Names are drawn only at or below 1.1. */
    {
        nov_map_state m;

        nov_map_init(&m);
        m.scale = 1.0f;
        expect(nov_map_names_visible(&m), "names show when zoomed in");
        m.scale = 1.7777f;
        expect(!nov_map_names_visible(&m), "and hide when zoomed out");
        m.scale = 0.5f;
        expect(fabsf(nov_map_zoom_percent(&m) - 200.0f) < 0.01f,
               "zoom percent is 1 / scale");
    }

    /* Tab cycles the destination over the current system's links. */
    {
        nov_map_state m;
        nov_i16 links[16];
        int i;

        for (i = 0; i < 16; i++) {
            links[i] = -1;
        }
        links[0] = 130;
        links[3] = 145;
        links[7] = 200;

        nov_map_init(&m);
        expect(m.nav_mode == NOV_NAV_OFF, "the nav system starts off");
        expect(nov_map_dest_syst(&m, links) == -1, "and has no destination");

        nov_map_cycle_dest(&m, links, +1);
        expect(m.nav_mode == NOV_NAV_HYPER, "cycling turns the nav system on");
        expect(nov_map_dest_syst(&m, links) == 130, "first link selected");
        nov_map_cycle_dest(&m, links, +1);
        expect(nov_map_dest_syst(&m, links) == 145,
               "cycling skips the empty slots");
        nov_map_cycle_dest(&m, links, +1);
        expect(nov_map_dest_syst(&m, links) == 200, "third link");
        nov_map_cycle_dest(&m, links, +1);
        expect(nov_map_dest_syst(&m, links) == 130, "and wraps around");
        nov_map_cycle_dest(&m, links, -1);
        expect(nov_map_dest_syst(&m, links) == 200, "cycling backwards works");

        /* A system with no links has nothing to select. */
        for (i = 0; i < 16; i++) {
            links[i] = -1;
        }
        nov_map_cycle_dest(&m, links, +1);
        expect(m.nav_mode == NOV_NAV_OFF && nov_map_dest_syst(&m, links) == -1,
               "a system with no hyperlinks leaves the nav system off");
    }

    /* Clicking a system selects it; only a linked one becomes a destination. */
    {
        nov_map_state m;
        nov_i16 links[16];
        int i;

        for (i = 0; i < 16; i++) {
            links[i] = -1;
        }
        links[2] = 145;

        nov_map_init(&m);
        nov_map_select(&m, 145, links);
        expect(m.selected == 145, "the clicked system is highlighted");
        expect(m.nav_mode == NOV_NAV_HYPER && m.nav_index == 2,
               "a linked system becomes the jump destination");
        expect(nov_map_dest_syst(&m, links) == 145, "and reads back");

        nov_map_select(&m, 999, links);
        expect(m.selected == 999,
               "an unlinked system is still highlighted");
        expect(nov_map_dest_syst(&m, links) == -1,
               "but it is not a reachable destination");
    }

    /* Political-boundary weighting (PE 004aa34a / 004aa3a0). */
    {
        int r2 = 100 * 100;

        expect(nov_map_border_weight(r2 + 1, r2, 1.0f, 0) == 0,
               "a cell outside the disc gets no weight");
        expect(nov_map_border_weight(r2, r2, 1.0f, 0) == 1,
               "right on the rim the weight floors at 1");
        /* Centre, major govt: 10000 * 0.2 * 1.0 = 2000 -> clamped to 255. */
        expect(nov_map_border_weight(0, r2, 1.0f, 0) == 255,
               "the centre saturates at 255");
        /* A minor government weighs double, so it saturates sooner. */
        expect(nov_map_border_weight(0, 100, 1.0f, NOV_GOVT2_MINOR_BORDER) >
                   nov_map_border_weight(0, 100, 1.0f, 0),
               "a minor government is weighted more per unit area");
        /* Weight falls with squared distance, not linearly. */
        {
            int near = nov_map_border_weight(10 * 10, 60 * 60, 0.1f, 0);
            int mid = nov_map_border_weight(30 * 30, 60 * 60, 0.1f, 0);
            int far = nov_map_border_weight(50 * 50, 60 * 60, 0.1f, 0);

            expect(near > mid && mid > far, "weight falls off with distance");
            expect((near - mid) < (mid - far) * 3,
                   "and does so as r2 - d2, not linearly in d");
        }
        expect(nov_map_border_shade(0) == 0.0f, "no weight paints nothing");
        expect(nov_map_border_shade(255) > 0.49f &&
                   nov_map_border_shade(255) <= 0.51f,
               "a full-strength cell paints at about half the theme colour");
        expect(nov_map_border_shade(64) < nov_map_border_shade(255),
               "weaker influence paints darker");
    }

    /* System Finder prefix matching. */
    {
        expect(nov_map_name_matches("Sol", "sol") == 1,
               "the Finder is case-insensitive");
        expect(nov_map_name_matches("Solace", "sol") == 1,
               "it is a prefix match, not an exact one");
        /*
         * The strip applies to both sides. 298 of the 545 shipped system
         * names carry a space, hyphen or apostrophe, so comparing the
         * raw name lost every query that spanned one.
         */
        expect(nov_map_name_matches("Tau Ceti", "tauc") == 1,
               "a query can span a word break");
        expect(nov_map_name_matches("Barnard's Star", "barnards") == 1,
               "and an apostrophe");
        expect(nov_map_name_matches("HJG-1034", "hjg10") == 1,
               "and a hyphen, digits included");
        expect(nov_map_name_matches("Tau Ceti", "tau ceti") == 1,
               "and the query is stripped the same way");
        expect(nov_map_name_matches("Tau Ceti", "taud") == 0,
               "but a wrong letter after the break still misses");
        expect(nov_map_name_matches("Sol", "solace") == 0,
               "a prefix longer than the name does not match");
        expect(nov_map_name_matches("Kania", "sol") == 0, "and misses miss");
        expect(nov_map_name_matches("Sol", "") == 0,
               "an empty field matches nothing");
        expect(nov_map_name_matches(NULL, "sol") == 0, "NULL is safe");
    }

    /* Hypergate mode. */
    {
        nov_map_state m;
        nov_i16 dests[3];
        nov_i16 links[16];
        int i;

        for (i = 0; i < 16; i++) {
            links[i] = -1;
        }
        links[0] = 999; /* a normal hyperlink, irrelevant in gate mode */
        dests[0] = 200;
        dests[1] = 300;
        dests[2] = -1;

        nov_map_init(&m);
        nov_map_cycle_dest(&m, links, +1);
        expect(m.nav_mode == NOV_NAV_HYPER, "a normal jump target is set");

        expect(nov_map_gate_begin(&m, dests, 3) == 0,
               "gate mode opens with real destinations");
        expect(m.gate_mode == 1, "gate mode is on");
        expect(m.gate_count == 2, "only real destinations are kept");
        /* An empty gate does NOT enter gate mode (PE returns -1). */
        {
            nov_map_state em;
            nov_i16 none[2] = {-1, -1};

            nov_map_init(&em);
            expect(nov_map_gate_begin(&em, none, 2) == -1,
                   "a gate with no in-range destination is refused");
            expect(em.gate_mode == 0, "and no empty gate mode is entered");
        }
        expect(m.nav_mode == NOV_NAV_OFF && m.nav_index == -1,
               "entering gate mode clears the previous selection");

        expect(nov_map_gate_select(&m, 500) == 0,
               "a system the gate does not reach is refused");
        expect(m.selected == 500, "though it is still highlighted");
        expect(m.nav_index == -1, "and sets no destination");

        expect(nov_map_gate_select(&m, 300) == 1, "a gate target is accepted");
        expect(m.nav_mode == NOV_NAV_HYPERGATE,
               "gate mode uses nav mode 4");
        expect(m.nav_index == 300,
               "and carries the system id, not a link index");

        nov_map_gate_end(&m);
        expect(m.gate_mode == 0 && m.gate_count == 0, "gate mode ends");
    }

    /* Route planning. */
    {
        nov_map_state m;
        nov_i16 links[16];
        int i;

        for (i = 0; i < 16; i++) {
            links[i] = -1;
        }
        links[0] = 145;

        nov_map_init(&m);
        expect(m.route_len == 0, "the route starts empty");
        expect(nov_map_route_add(&m, 145) == 1, "a hop is appended");
        expect(nov_map_route_add(&m, 145) == 0,
               "appending the same hop twice is a no-op");
        expect(nov_map_route_add(&m, 200) == 1, "a different hop appends");
        expect(m.route_len == 2, "two hops planned");

        /* Closing the map turns hop 1 into the destination. */
        nov_map_route_commit(&m, links, NULL, NULL);
        expect(nov_map_dest_syst(&m, links) == 145,
               "the first hop becomes the jump destination");

        for (i = 0; i < NOV_MAP_ROUTE_MAX + 5; i++) {
            (void)nov_map_route_add(&m, (nov_i16)(300 + i));
        }
        expect(m.route_len == NOV_MAP_ROUTE_MAX,
               "the route is capped at 32 hops");
        nov_map_route_clear(&m);
        expect(m.route_len == 0, "and can be cleared");
    }

    /*
     * A hop that is not reachable from here leaves every field alone.
     * FUN_004a8080 writes nav_mode, nav_index and its redraw flag only
     * on a match and falls off the end otherwise — it does not clear the
     * destination and it never touches the selection. Routing through
     * nov_map_select did both, producing nav_mode HYPER with nav_index
     * -1, a state the original cannot reach.
     */
    {
        nov_map_state m;
        nov_i16 links[16];
        int i;

        for (i = 0; i < 16; i++) {
            links[i] = -1;
        }
        links[3] = 145;

        nov_map_init(&m);
        expect(nov_map_route_add(&m, 145) == 1, "plot a reachable hop");
        nov_map_route_commit(&m, links, NULL, NULL);
        expect(m.nav_index == 3 && m.nav_mode == NOV_NAV_HYPER,
               "a reachable hop arms the jump");

        /* Now plot one that is not a neighbour and re-commit. */
        nov_map_route_clear(&m);
        (void)nov_map_route_add(&m, 999);
        nov_map_route_commit(&m, links, NULL, NULL);
        expect(m.nav_index == 3 && m.nav_mode == NOV_NAV_HYPER,
               "an unreachable hop leaves the armed destination alone");
        expect(m.selected != 999,
               "and does not move the selection, which the PE never does here");
    }


    /*
     * A plotted course advances as you fly it. nov_map.h: "on closing the
     * map, hop 1 becomes the jump destination" — and arriving there has to
     * consume the hop, or J would keep aiming at the system you are in.
     */
    {
        nov_map_state m;
        nov_i16 links_a[16];
        nov_i16 links_b[16];
        int i;

        for (i = 0; i < 16; i++) {
            links_a[i] = -1;
            links_b[i] = -1;
        }
        links_a[0] = 200; /* from the start you can reach 200 */
        links_b[0] = 300; /* from 200 you can reach 300 */

        nov_map_init(&m);
        expect(nov_map_route_add(&m, 200), "first hop plots");
        expect(nov_map_route_add(&m, 300), "second hop plots");
        expect(m.route_len == 2, "the course is two hops");

        nov_map_route_commit(&m, links_a, NULL, NULL);
        expect(nov_map_dest_syst(&m, links_a) == 200,
               "closing the map makes hop 1 the destination");

        /* Arriving somewhere off the course changes nothing. */
        expect(nov_map_route_arrive(&m, 999, links_b, NULL, NULL) == 0,
               "arriving off-course consumes no hop");
        expect(m.route_len == 2, "and leaves the course intact");

        expect(nov_map_route_arrive(&m, 200, links_b, NULL, NULL) == 1,
               "arriving at hop 1 consumes it");
        expect(m.route_len == 1, "leaving one hop");
        expect(nov_map_dest_syst(&m, links_b) == 300,
               "and the next hop becomes the destination");

        expect(nov_map_route_arrive(&m, 300, links_b, NULL, NULL) == 1,
               "arriving at the last hop consumes it too");
        expect(m.route_len == 0, "the course is complete");
        expect(nov_map_dest_syst(&m, links_b) == -1,
               "and no destination is left set");
    }

    /*
     * The border raster's coarse-to-fine schedule (PE 004a9d10 restart,
     * 004a9d50 pass): 8, 4, 2, 1, then exact and idle until something
     * moves the view.
     */
    {
        nov_map_state bm;

        nov_map_init(&bm);
        expect(bm.border_step == 8 && !bm.border_done,
               "a fresh map starts at the coarsest step");
        expect(nov_map_borders_step(&bm) == 8, "first pass rasterizes at 8");
        expect(nov_map_borders_step(&bm) == 4, "then 4");
        expect(nov_map_borders_step(&bm) == 2, "then 2");
        expect(nov_map_borders_step(&bm) == 1, "then exact");
        expect(bm.border_done, "and marks itself done");
        expect(nov_map_borders_step(&bm) == 1 && bm.border_done,
               "a finished raster stays finished");

        /* Zooming invalidates it, and the schedule starts over. */
        bm.scale = 1.0f;
        expect(nov_map_zoom_in(&bm), "zoom in accepted");
        expect(!bm.border_done && bm.border_step == 8,
               "a zoom restarts the refinement");
        (void)nov_map_borders_step(&bm);
        nov_map_borders_restart(&bm);
        expect(bm.border_step == 8 && !bm.border_done,
               "and so does an explicit restart");
    }

    printf(fails ? "FAILED (%d)\n" : "PASSED\n", fails);
    return fails ? 1 : 0;
}
