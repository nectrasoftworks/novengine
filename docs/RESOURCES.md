# Resources and data formats

## Game archives

EV Nova stores most data in **`.rez`** files (BRGR layout).

Each archive holds named blobs. One blob is usually `resource.map`.
That map lists classic Mac resource **type** (four bytes) and **id**.

The engine:

1. Maps the file into memory (`nov_rez`).
2. Parses `resource.map` (`nov_rmap`).
3. Merges entries into a `nov_store` catalog.

Payload bytes stay big-endian on disk.
Parsers use `nov_endian` helpers.
Do not cast raw resource memory to host C structures.

## Store API (concept)

| Operation | Meaning |
|-----------|---------|
| `nov_store_init` / `nov_store_free` | Lifetime |
| `nov_store_add_rez` | Merge one archive |
| `nov_store_load_game_dir` | Load a full install root |
| `nov_store_find` | Lookup by type + id |
| `nov_store_data` | Borrow payload pointer + length |
| `nov_store_count_type` | Count resources of a type |
| `nov_store_trim_name` | Strip `;designer comment` from names |

Names on disk often look like `Recover Stolen Art;Special Klavs 03b`.
The loader trims the `;…` half for display and logic.

## Load order for a game root

```
<root>/Nova.rez
<root>/Nova Files/*.rez     (alphabetical)
<root>/Nova Plug-ins/*.rez  or Plug-ins/  (alphabetical, last)
```

Same `(type, id)` from a later file **wins**.
That is the plug-in override model.

## Resource type aliases

Types are four **MacRoman** bytes, not UTF-8.
Many Nova types use diacritics (for example `shïp`, `spöb`, `mïsn`).

`nov_type_parse` accepts:

- Exact four MacRoman bytes, or
- ASCII aliases (case-insensitive for known names).

| Alias | Mac type (common spelling) | Typical content |
|-------|----------------------------|-----------------|
| `ship` | shïp | Hull stats, weapons, capacity |
| `shan` | shän | Animation set, gun exits, glow |
| `weap` | wëap | Weapon behaviour |
| `outf` | oütf | Outfit / commodity shop items |
| `syst` | sÿst | Star system |
| `spob` | spöb | Stellar / planet / station |
| `misn` | mïsn | Mission |
| `cron` | crön | Timed event |
| `desc` | dësc | Description text |
| `dude` | düde | Random ship pool |
| `pers` | përs | Named special ship |
| `govt` | gövt | Government |
| `flet` | flët | Fleet |
| `junk` | jünk | Special trade good |
| `oops` | öops | Planetary disaster |
| `nebu` | nëbu | Nebula |
| `rank` | ränk | Rank / honour |
| `char` | chär | Starting character |
| `rled` / `rle8` | rlëD / rlë8 | Sprites |
| `spin` | spïn | Stellar spin sprites |
| `pict` | PICT | Pictures |
| `cicn` | cicn | Colour icons |
| `str#` / `str` | STR# / STR | String lists / strings |
| `snd` | snd | Sounds |
| `intf` | ïntf | Interface layout |
| `colr` | cölr | Colour layout (menu) |
| `boom` | bööm | Explosion set |
| `roid` | röid | Asteroid definition |
| `ebug` | ëbug | Engine debug flags |

Source of truth for the alias table: `src/nov_rmap.c`.

## Record parsers

Each gameplay type has a dedicated module.
Typical pattern:

1. Find resource in store.
2. Check minimum length.
3. Read fixed big-endian fields into a C struct.
4. Validate indexes and counts.
5. Return `NOV_OK` or `NOV_ERR_*`.

Negative tests must cover:

- Truncated blobs
- Oversized counts
- Invalid IDs
- Wrong length multiplies

## Sprites (rle)

`nov_rle` expands compressed sprite resources into a `nov_sprite`:

- Width, height, frame count
- Packed RGBA8888 frames, top-left origin
- Heap pixels freed with `nov_sprite_free`
- Serial number for texture cache invalidation

The PE may keep tokens compressed and blit in place.
This port decodes once for simple SDL use (`PE: close` on the loader).

## Strings

- `nov_strl` loads STR# lists (0-based in memory; tools often show 1-based).
- Description bodies use `dësc` plus `nov_desc_expand` for tokens.

## Pilot files

Two formats appear in this project:

| Format | Module | Notes |
|--------|--------|-------|
| **NOVP** | `nov_save` | Clean-room save used for play (versioned) |
| **CE `.plt`** | `nov_plt` | Research reader for original pilot layout |

Do not commit real commercial pilots.
Tests use synthetic NOVP blobs and tiny fixtures.

See [SAVE-FORMAT.md](SAVE-FORMAT.md).

## Safety rules

1. Treat every resource and save as **untrusted**.
2. Check length before every offset read or multiply.
3. Use fixed-width types (`nov_i16`, `nov_u32`, …).
4. Preserve PE signedness and saturation where behaviour depends on them.
5. Keep resource type spellings stable in docs and comments (`shïp`, not only `ship`) when you talk about disk types.

## Tools

- `nov-list` — inspect what loaded.
- `nov-export-sprite` — dump frames for visual check.
- `nov-test-restypes`, `nov-test-rle`, `nov-test-pict`, `nov-test-cicn`,
  `nov-test-corpus` — parser and corpus checks.
