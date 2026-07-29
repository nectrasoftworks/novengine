#ifndef NOV_SAVE_H
#define NOV_SAVE_H

#include "nov_bits.h"
#include "nov_escort.h"
#include "nov_misn.h"
#include "nov_port.h"
#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct nov_save_blob {
    int         credits;
    nov_i16     ship_id;
    nov_i16     syst_id;
    int         fuel;
    int         day;
    int         cargo[6];
    nov_bits    bits;
    nov_inv_slot inv[NOV_PORT_INV_MAX];
    int         inv_count;
    nov_escort_fleet escorts;
} nov_save_blob;

int nov_save_write(const char *path, const nov_save_blob *s);
int nov_save_read(const char *path, nov_save_blob *s);

#ifdef __cplusplus
}
#endif

#endif /* NOV_SAVE_H */
