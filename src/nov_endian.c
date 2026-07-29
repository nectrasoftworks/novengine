#include "nov_endian.h"

nov_u16 nov_read_be16(const nov_u8 *p)
{
    return (nov_u16)(((nov_u16)p[0] << 8) | (nov_u16)p[1]);
}

nov_u32 nov_read_be32(const nov_u8 *p)
{
    return ((nov_u32)p[0] << 24) | ((nov_u32)p[1] << 16) |
           ((nov_u32)p[2] << 8) | (nov_u32)p[3];
}

nov_i16 nov_read_be16s(const nov_u8 *p)
{
    return (nov_i16)nov_read_be16(p);
}

nov_i32 nov_read_be32s(const nov_u8 *p)
{
    return (nov_i32)nov_read_be32(p);
}

nov_u16 nov_read_le16(const nov_u8 *p)
{
    return (nov_u16)((nov_u16)p[0] | ((nov_u16)p[1] << 8));
}

nov_u32 nov_read_le32(const nov_u8 *p)
{
    return (nov_u32)p[0] | ((nov_u32)p[1] << 8) |
           ((nov_u32)p[2] << 16) | ((nov_u32)p[3] << 24);
}
