/*
 * Shared internals of the nov_traffic_* trio. Not part of the engine
 * API — include/ headers stay the public surface.
 */
#ifndef NOV_TRAFFIC_INTERNAL_H
#define NOV_TRAFFIC_INTERNAL_H

/* Bearing from (from) to (to) in PE degrees (0 = up). nov_traffic.c. */
float traffic_heading_to(float from_x, float from_y, float to_x, float to_y);

#endif /* NOV_TRAFFIC_INTERNAL_H */
