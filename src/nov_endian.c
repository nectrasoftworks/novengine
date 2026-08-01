#include "nov_endian.h"

/*
 * Mac resource blobs are big-endian; every parser in the tree reads its
 * fields through these.
 *
 * PE: none — the PE byte-swaps inline at each field (the `x >> 0x18 | ...`
 * idiom all over LoadResourceMap FUN_004ce4d0); there is no shared reader.
 */
nov_u16 nov_read_be16(const nov_u8 *p)
{
    return (nov_u16)(((nov_u16)p[0] << 8) | (nov_u16)p[1]);
}

/* PE: none — inline byte swap in the PE, as nov_read_be16 above. */
nov_u32 nov_read_be32(const nov_u8 *p)
{
    return ((nov_u32)p[0] << 24) | ((nov_u32)p[1] << 16) |
           ((nov_u32)p[2] << 8) | (nov_u32)p[3];
}

/* PE: none — inline byte swap in the PE, as nov_read_be16 above. */
nov_i16 nov_read_be16s(const nov_u8 *p)
{
    return (nov_i16)nov_read_be16(p);
}

/* PE: none — inline byte swap in the PE, as nov_read_be16 above. */
nov_i32 nov_read_be32s(const nov_u8 *p)
{
    return (nov_i32)nov_read_be32(p);
}

/*
 * The BRGR container around the resources is little-endian, unlike the
 * resources themselves.
 *
 * PE: none — the PE reads the BRGR directory with native loads
 * (FUN_00500d80), x86 being little-endian already.
 */
nov_u32 nov_read_le32(const nov_u8 *p)
{
    return (nov_u32)p[0] | ((nov_u32)p[1] << 8) |
           ((nov_u32)p[2] << 16) | ((nov_u32)p[3] << 24);
}
