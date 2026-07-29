# WinNova `.rez` format

Windows EV Nova packages Mac-style resources inside BurgerLib **BRGR** archives.

## Outer container (old BRGR)

Little-endian unless noted.

```
offset  size  field
0       4     magic 'BRGR'
4       4     group_count          (almost always 1)
8       4     map_bytes            size of directory that follows
12      …     directory (map_bytes)
12+map  …     resource payloads
```

### Directory (old format)

Detected by BurgerLib when the first codec ID byte at offset 15 is `< 32`.
Nova files always use this form; the on-disk root is only **12** bytes (not 24).

One or more groups:

```
u32 type               (unused by Nova; always 1)
u32 base_id            (first resource number; usually 1)
u32 count
count × {
  u32 file_offset      low 29 bits = absolute file offset
                       high bits = compression / fixed flags (unused in Nova)
  u32 length           uncompressed size
  u32 name_offset      0, or offset into directory of a C string
}
optional name strings (e.g. "resource.map")
```

The **last** resource is almost always named `resource.map` and holds the Mac
type catalog. Remaining resources are opaque blobs addressed by 1-based index.

## `resource.map` (big-endian integers)

```
u32      constant 8
u32      type_count
type_count × {
  char[4]  mac_type        MacRoman fourcc (e.g. shïp, mïsn, rleD)
  u32      entries_offset  offset from start of resource.map
  u32      entry_count
}
entry_count total × {          /* 266 bytes each */
  u32      rez_index       1-based index into outer BRGR resources
  char[4]  mac_type        same fourcc again
  u16      resource_id     classic Mac ID (usually ≥ 128)
  char[256] name           MacRoman, NUL-padded; convert for display
}
```

Entry order matches the order of non-map blobs in the archive for stock files.
Prefer looking up by `rez_index` rather than assuming sequential layout.

## Plug-in override

Game loads every `.rez` in `Nova Files/` then every `.rez` in
`Nova Plug-ins/` (or `Plug-ins/`). A later resource with the same
`(type, id)` replaces the earlier one.

## Reference

- BurgerLib `brrezfile.cpp` (MIT) — outer BRGR
- EVNEW `CPlugIn.cpp` — `resource.map` read/write
- *Nova Bible* — per-type binary layouts once the blob is located
