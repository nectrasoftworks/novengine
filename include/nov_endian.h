#ifndef NOV_ENDIAN_H
#define NOV_ENDIAN_H

#include "nov_types.h"

#ifdef __cplusplus
extern "C" {
#endif

nov_u16 nov_read_be16(const nov_u8 *p);
nov_u32 nov_read_be32(const nov_u8 *p);
nov_i16 nov_read_be16s(const nov_u8 *p);
nov_i32 nov_read_be32s(const nov_u8 *p);

nov_u16 nov_read_le16(const nov_u8 *p);
nov_u32 nov_read_le32(const nov_u8 *p);

#ifdef __cplusplus
}
#endif

#endif /* NOV_ENDIAN_H */
