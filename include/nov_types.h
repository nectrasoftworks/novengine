#ifndef NOV_TYPES_H
#define NOV_TYPES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8_t  nov_u8;
typedef uint16_t nov_u16;
typedef uint32_t nov_u32;
typedef int16_t  nov_i16;
typedef int32_t  nov_i32;

/* Mac resource type is four raw MacRoman bytes (not necessarily UTF-8). */
typedef struct nov_type {
    char bytes[4];
} nov_type;

/* Result codes: 0 = OK, negative = error. */
enum {
    NOV_OK = 0,
    NOV_ERR_IO = -1,
    NOV_ERR_FORMAT = -2,
    NOV_ERR_NOMEM = -3,
    NOV_ERR_NOTFOUND = -4,
    NOV_ERR_ARG = -5
};

#ifdef __cplusplus
}
#endif

#endif /* NOV_TYPES_H */
