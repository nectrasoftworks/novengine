/*
 * Shared internals of the nov_traffic_* trio. Not part of the engine
 * API — include/ headers stay the public surface.
 */
#ifndef NOV_TRAFFIC_INTERNAL_H
#define NOV_TRAFFIC_INTERNAL_H

/* Bearing from (from) to (to) in PE degrees (0 = up). nov_traffic.c. */
float traffic_heading_to(float from_x, float from_y, float to_x, float to_y);

/*
 * Drop every reference the pool holds to a slot that has just died, so a
 * ship reusing that slot does not inherit them. nov_traffic.c.
 */
void traffic_forget_slot(struct nov_traffic *t, int index);

#endif /* NOV_TRAFFIC_INTERNAL_H */
