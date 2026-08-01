#include "nov_pilotlog.h"

#include "nov_trade.h"

#include <stdio.h>
#include <string.h>

/* PE: none — the PE inlines the "yes"/"no" literals at each site. */
static const char *yn(int v)
{
    return v ? "yes" : "no";
}

/*
 * Write pilotlog.txt: the debug dump of everything the pilot is carrying.
 *
 * PE: FUN_004ca2c0 [DebugDumpFuel] — subset. Every line emitted here is
 * the PE's own format string, in the PE's order. Missing: the
 * "Output on %i/%i/%i at " timestamp, the plug-in list, the junk-type
 * cargo lines, the specialShip / auxShip tail of each mission, and the
 * mission-bits, escorts, items-owned, dominated, destroyed, ranks,
 * disasters and cron sections. "Current outfits" here stands in for the
 * PE's "Items currently owned", which names each outfit.
 */
int nov_pilotlog_write(const char *path,
                       const nov_pilot *pilot,
                       const nov_player_vitals *vitals,
                       const nov_ship_class *ship,
                       const nov_syst *syst,
                       const nov_calendar *cal,
                       const nov_misn_log *missions,
                       const nov_store *store)
{
    FILE *f;
    int i;
    int any;

    if (path == NULL || pilot == NULL) {
        return NOV_ERR_ARG;
    }
    f = fopen(path, "wb");
    if (f == NULL) {
        return NOV_ERR_IO;
    }
    (void)store;

    fprintf(f, "EV Nova pilot data dump\n\n");
    fprintf(f, "Game version:      %s\n", "1.0.A");
    fprintf(f, "\n");
    fprintf(f, "Plugins loaded:\n");
    fprintf(f, "  none\n");
    fprintf(f, "\n");

    fprintf(f, "Pilot name:        %s\n", pilot->name);
    fprintf(f, "Pilot nickname:    %s\n", pilot->ship_name);
    fprintf(f, "Pilot gender:      %s\n", pilot->gender ? "male" : "female");
    fprintf(f, "Strict play:       %s\n", yn(pilot->strict));
    fprintf(f, "Seen intro screen: %s\n", yn(1));
    fprintf(f, "Ship name:         %s\n", pilot->ship_name);
    fprintf(f, "Ship type:         %s (%i)\n",
            ship != NULL ? ship->name : "-",
            ship != NULL ? (int)ship->id : -1);
    fprintf(f, "Current system:    %s (%i)\n",
            syst != NULL ? syst->name : "-",
            syst != NULL ? (int)syst->id : -1);
    fprintf(f, "Legal status:      %i (in system %i)\n", pilot->legal,
            syst != NULL ? (int)syst->id : -1);
    if (cal != NULL) {
        /* PE prints month/day/year in that order. */
        fprintf(f, "Game date:         %i/%i/%i\n", cal->month, cal->mday,
                cal->year);
    }
    fprintf(f, "Fuel:              %0.2f\n",
            vitals != NULL ? (double)vitals->fuel : 0.0);
    fprintf(f, "Cash:              %i\n", pilot->credits);
    fprintf(f, "Kills:             %i\n", pilot->combat_rating);

    fprintf(f, "\nCurrent cargo:\n");
    any = 0;
    for (i = 0; i < 6; i++) {
        if (pilot->cargo[i] > 0) {
            fprintf(f, "  commodity %i: %i\n", i, pilot->cargo[i]);
            any = 1;
        }
    }
    if (!any) {
        fprintf(f, "  none\n");
    }

    fprintf(f, "\nCurrent outfits:\n");
    any = 0;
    for (i = 0; i < pilot->inv_count; i++) {
        if (pilot->inv[i].count > 0) {
            fprintf(f, "  outfit %i: %i\n", (int)pilot->inv[i].id,
                    pilot->inv[i].count);
            any = 1;
        }
    }
    if (!any) {
        fprintf(f, "  none\n");
    }

    fprintf(f, "\nActive missions:\n");
    any = 0;
    if (missions != NULL) {
        for (i = 0; i < NOV_MISN_ACTIVE_MAX; i++) {
            const nov_misn_active *a = &missions->active[i];

            if (!a->used) {
                continue;
            }
            any = 1;
            fprintf(f, "  %s (%i):\n", a->def.name, (int)a->def.id);
            fprintf(f, "    travelObjComplete:        %s\n",
                    yn(a->visited_travel));
            fprintf(f, "    shipObjComplete:          %s\n",
                    yn(a->combat_goal_done));
            fprintf(f, "    missionFailed:            %s\n", yn(0));
            fprintf(f, "    flags:                    %04X\n",
                    (unsigned)a->def.flags);
            fprintf(f, "    flags2:                   %04X\n",
                    (unsigned)a->def.flags2);
            fprintf(f, "    canAbort:                 %s\n",
                    yn(a->def.can_abort));
            fprintf(f, "    timeLeft:                 %i\n",
                    a->deadline_day >= 0 && cal != NULL
                        ? a->deadline_day - cal->day
                        : -1);
            fprintf(f, "    destStellar:              %i\n",
                    (int)a->travel_spob);
            fprintf(f, "    returnStellar:            %i\n",
                    (int)a->return_spob);
            fprintf(f, "    initialShipCount:         %i\n",
                    (int)a->def.ship_count);
            fprintf(f, "    specialShipCount:         %i\n",
                    a->special_quota);
            fprintf(f, "    specialShipDude:          %i\n",
                    (int)a->def.ship_dude);
            fprintf(f, "    specialShipGoal:          %i\n",
                    (int)a->def.ship_goal);
            fprintf(f, "    specialShipBehavior:      %i\n",
                    (int)a->def.ship_behav);
            fprintf(f, "    specialShipStart:         %i\n",
                    (int)a->accept_spob);
            fprintf(f, "    specialShipSyst:          %i\n",
                    (int)a->def.ship_syst);
            fprintf(f, "    specialShipsKilled:       %i\n", a->special_prog);
        }
    }
    if (!any) {
        fprintf(f, "  none\n");
    }

    fclose(f);
    return NOV_OK;
}
