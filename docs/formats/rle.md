# rleD / rle8 sprites

Nova ship and weapon sprites are stored as compressed **rleD** (16-bit) or
**rle8** (8-bit gray / indexed look) resources. Encoding matches EVNEW
`CRLEResource::CompileImage`.

## Header (16 bytes, big-endian)

| Offset | Type | Field        |
|--------|------|--------------|
| 0      | i16  | width        |
| 2      | i16  | height       |
| 4      | i16  | bpp (8 or 16)|
| 6      | i16  | reserved     |
| 8      | i16  | frame_count  |
| 10     | 6 B  | reserved     |

## Opcode stream

Tokens are **big-endian** `u32`:

```
bits 31..24  opcode
bits 23..0   count
```

| Opcode | Name        | Meaning |
|--------|-------------|---------|
| 0x00   | ENDOFFRAME  | Finish current frame; next frame begins |
| 0x01   | LINESTART   | Begin next scanline (y++); count unused for geometry |
| 0x02   | PIXELDATA   | `count` bytes of raw pixels follow (then pad to 4) |
| 0x03   | TRANSPARENT | Skip pixels (transparent). For 16bpp, `count` is bytes |
| 0x04   | PIXELRUN    | One `u32` BE pattern; replicate for `count` bytes/pixels |

Before each token, if a LINESTART is active, the stream is padded so the
offset from that line’s payload start is a multiple of 4.

### 16-bit pixels (rleD)

Mac RGB555 big-endian: `xRRRRRGGGGGBBBBB`. Engine expands to RGBA8888.

### Transparent run length

```
pixels = count >> ((bpp / 8) - 1)
```

So 8bpp: `count` pixels; 16bpp: `count / 2` pixels.

## Linking from ships

`shän` `BaseImageID` → rleD/rle8 resource ID.  
`FramesPer` (usually 36) is one full rotation.  
`BaseSetCount` may stack extra sets in the same sheet (banking, etc.).

Frame 0 is nose-up; frame index increases clockwise (as in classic EV).
