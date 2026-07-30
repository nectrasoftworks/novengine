#ifndef NOV_PILOTLOG_H
#define NOV_PILOTLOG_H

#include "nov_escort.h"
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_store.h"
#include "nov_syst.h"
#include "nov_traffic.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * pilotlog.txt — clean-room port of PE FUN_004ca2c0.
 *
 * The original writes a plain-text dump of the current pilot next to the
 * executable. Field order, labels and column alignment below are taken
 * from the format strings in that function; the mission block reproduces
 * its per-mission key list.
 */

int nov_pilotlog_write(const char *path,
                       const nov_pilot *pilot,
                       const nov_player_vitals *vitals,
                       const nov_ship_class *ship,
                       const nov_syst *syst,
                       const nov_calendar *cal,
                       const nov_misn_log *missions,
                       const nov_store *store);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PILOTLOG_H */
