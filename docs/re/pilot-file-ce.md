# CE pilot file (`.plt`) — PE reverse

**Date:** 2026-07-30 · **Confidence:** A (reader decompiled field-by-field)
**PE anchors:** `PilotFileRead` `004cb260` (826 lines, exported to
`docs/re/decomp/004cb260_PilotFileRead.c`) · `OpenPilot` `004c9e90` ·
`PilotPrefsRead` `004cd3b0` · resource helpers `004f1df0` (open),
`004f2310` (size), `00500120` (read), `008725b0` (decrypt/validate).

## Container

The pilot is one **flat, unencrypted blob** loaded whole (`004f1df0`
opens the file, `004f2310` sizes it, `00500120` reads it into a locked
handle). `FUN_008725b0` — long suspected to be a decrypt pass keyed by
`0xb36a210f` — is only a validity check: first u16 (the stellar index)
must be < 0x800; `FUN_004d8ae0` ignores the magic argument entirely.
There is **no encryption** in the CE pilot format. Return codes seen by
`004c9e90`: `0` ok, `-0x2a` → alert dialog, `-0x2e` → "wrong version"
path, `-0x2b` → unreadable.

The record is a **fixed-size struct, ~0xE952 bytes** (the last field
lives at `+0xe94e`). Everything is big-endian Mac ordering, matching the
resource layout the rest of the game uses.

## Field map (offsets into the decrypted record)

| Offset | Size | Field | PE destination |
|--------|------|-------|----------------|
(The day and year rows above were labelled the other way round until the
write sites were read: `004cbe71`..`004cbe91` does `+0x14 -> 0x73545a`,
`+0x16 -> 0x73545c`, `+0x18 -> 0x735458`, and NewPilot fills those same
three globals from the chär's day/month/year. The destination column was
right the whole time; only the names were wrong.)

| `+0x00` | i16 | last stellar (spöb index; −1 → first inhabited) | `ship+0x92` |
| `+0x02` | i16 | ship class index | `ship+0x76` |
| `+0x04`…`+0x0e` | 6 × i16 | cargo: the six standard commodities | `ship+0x7a`…`+0x84` |
| `+0x12` | i16 | fuel | `ship+0x38` |
| `+0x14` | i16 | date — month | `DAT_0073545a` |
| `+0x16` | i16 | date — **day** | `DAT_0073545c` lo |
| `+0x18` | i16 | date — **year** | `DAT_00735458` lo |
| `+0x1a` | 0x800 × i16 | per-system known/explored flag | `syst+0x90` |
| `+0x141a` | 0x800 × i16 | per-system **legal record** | `DAT_00733bc8` |
| `+0x101a` | 0x200 × i16 | **owned outfit counts**, indexed by outfit id − 128 (invalid ids warned + zeroed) | `DAT_005993b4[]` |
| `+0x241a` | 0x100 × i16 | weapon counts per weapon id − 128 | `ship+200` |
| `+0x261a` | 0x100 × i16 | ammo counts per weapon id − 128 | `ship+0xd0` |
| `+0x281a` | i32 | **credits** | `ship+0xa0` |
| `+0x281e` | 16 × 0x14 | mission slots — status block (active flags, ids) | `DAT_005914b8` |
| `+0x295e` | 16 × 0x8e6 | mission slots — full mïsn payload copies | `DAT_005914b4` |
| `+0xb7be` | 10000 × u8 | **control bits** (one byte per bit; the Bible's 10 000 mission bits) | `DAT_005914cc` |
| `+0xdece` | 0x800 × u8 | per-stellar visited/known flags (only for real stellars) | `spob+0x46` |
| `+0xe6ce` | 0x40 × i16 | **escort ship types** (`% 1000`; ≥1000 flags a variant) — not the legal record, which is `+0x141a` | escort roster |
| `+0xe74e` | 0x40 × i16 | fighter ship types | fighter roster |
| `+0xe7ce` / `+0xe84e` / `+0xe8ce` | 3 × 0x40 × i16 | per-escort flags | `ship+0xbf`, `+0xbe`, `+0xc922` |
| `+0xe74e` | 0x40 × i16 | per-system: second record set (govt-paired) | legal table |
| `+0xe7ce` | 0x40 × i16 | per-system flags A (nonzero-tested) | system state |
| `+0xe84e` | 0x40 × i16 | per-system flags B (nonzero-tested) | system state |
| `+0xe8ce` | 0x40 × i16 | per-system third record set | system state |
| `+0xe94e` | i32 | **combat rating points** (Σ Strength of kills) | `DAT_00735444` |

The reader validates as it goes and prints warnings (`"pilot file has
invalid outfit item ID "`, `"… invalid weapon ID "`, `"… stellar ID out
of range"`, `"… system ID out of range"`), zeroing the offending entry
rather than failing the load — a plug-in that removes content still
opens old pilots.

Player prefs travel in a **separate resource** (`004cd3b0`, type
`0x63688a72`): window position `+0x30`, plus four (id, count) pairs at
`+0x20`/`+0x28` — the recent-plug-in list, defaulted to
`0x7ffd`/`0x2008`/10 when absent.

## Engine status

The engine's own save format (`NOVP` v4, `docs/re/pilot-save.md`) stores
the same *state* in its own compact layout. With no encryption in the
way, `nov_plt` reads CE `.plt` blobs directly: stellar, ship class,
cargo, date, credits, owned outfits, weapon/ammo counts, all 10 000
control bits, visited stellars and combat rating, with the PE's own
validation rules (warn + zero invalid ids). The 16 mission-slot payload
copies (0x8e6-byte mïsn runtime images) are recognized but not imported
— active missions do not survive a cross-engine transfer, matching a
fresh-landing state.

**Status:** format Match; import shipped via `nov_plt` + the Open Pilot
picker (`.plt` files listed beside `.npil`).
