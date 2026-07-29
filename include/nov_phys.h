#ifndef NOV_PHYS_H
#define NOV_PHYS_H

#include "nov_ship.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct nov_body {
    float x;
    float y;
    float vx;
    float vy;
    float heading_deg; /* 0 = up, clockwise */
    int   thrust; /* -1 reverse/brake (come about + burn), 0 coast, +1 forward */
    int   turn;   /* -1 left (CCW), 0 none, +1 right (CW); ignored while reverse */
} nov_body;

void nov_body_init(nov_body *b, float x, float y, float heading_deg);

/*
 * Integrate one step.
 * left/right: positive turn = clockwise (same as increasing sprite frame).
 * Reverse (thrust < 0): turn to face against velocity, then forward-thrust to
 * kill speed — no backward thrusters.
 */
void nov_body_step(nov_body *b,
                   const nov_ship_class *cls,
                   float dt);

/* Wrap into [0, world_w) x [0, world_h). */
void nov_body_wrap(nov_body *b, float world_w, float world_h);

/* Sprite frame for heading given frames_per rotation. */
int nov_body_frame(const nov_body *b, int frames_per);

#ifdef __cplusplus
}
#endif

#endif /* NOV_PHYS_H */
