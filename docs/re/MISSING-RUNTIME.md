# Runtime records the engine does not carry

Things the PE keeps in a runtime table that we have no equivalent for, and
that some visible feature therefore approximates or omits. Each entry says
what the record is, what it blocks, and what reversing it would take.

This exists because the same few gaps keep turning up from different
directions — the target panel, the boarding dialog and the escort menu all
want the same two tables — and rediscovering them each time is waste.

| Record | PE address | Stride | Blocks |
|--------|-----------|--------|--------|
| mïsn runtime | `DAT_005914b4` | `0x8e6` | mission-ship names/subtitles, boarding "Capture Odds" wording |
| escort slots | `DAT_005914b8` | `0x14` | escort menu contents, fighter/escort bracket band, escort status panel |

---

## mïsn runtime — `DAT_005914b4`, stride `0x8e6`

The live state of an accepted mission, as distinct from the mïsn *resource*
we parse into `nov_misn`. Indexed by the mission slot a ship carries at
`ship+0xc8d2`.

Fields seen so far, all found while reversing something else:

| Offset | Meaning | Seen at |
|--------|---------|---------|
| `+0x0a` | state; `5` means "this escort/ship is disabled-for-capture" | `FUN_004687b0` |
| `+0x12` | a ship index, `-1` when unset | `FUN_0041f330` |
| `+0x14` | crew or strength count | `FUN_0041f330` |
| `+0x32`, `+0x33` | two flags the jettison path clears | `FUN_0041f330` |
| `+0x55` | flags; bit `0x400` suppresses a message | `FUN_0041f330` |
| `+0x6d` | **mission ship name** (C string, `> 0` first byte means present) | `FUN_0045f530` |
| `+0xad` | **mission ship subtitle** (same convention) | `FUN_0045f530` |

**Blocks:** the target display's name chain. The PE shows a mission ship's
own name over the përs name over the hull class (`0045f530`); we do the
last two. A story ship that should read as itself reads as its hull.

**To reverse:** the writer. `FUN_0041d6e0` (the mission-ship spawn tick,
frame slot 14) and `FUN_0041cf40` (MisnShipSpawn) populate it; the accept
path fills the rest. `list_xrefs` on `DAT_005914b4` gives the full set.

## escort slots — `DAT_005914b8`, stride `0x14`

Sixteen slots. Byte `+0x00` is "slot in use"; `+0x02` is a second flag the
board path checks; `+0x04` is a flags word where `0x400` marks a slot that
does not count as a live escort.

**Blocks:** the escort menu (`E`) and escort status panel (`I`) have no
contents; the bracket band that colours your own fighters green currently
infers ownership from our own `role`/`parent` rather than from this table.

**To reverse:** `FUN_004b4220` and the escort-hire path write it;
`00451c87` (the `I` key site) and `00450b4e` (the `E` key site) read it.

## shïp Length

Not a runtime table — a resource field we simply do not parse. The ship
info dialog (DLOG 1019) shows it in metres, STR# 2002 `[235]` "Length:"
with `[244]` "m" as the unit, and we leave the row out.

**To reverse:** the disk offset. `FUN_004bd3c0` copies it somewhere in
the type record; find the write that feeds the info dialog's Length row.

## Legal-status naming (STR# 134)

The star map and the player-info panel both name your standing with a
government — "No Record", "Minor Offender", … "Public Enemy", STR# 134
entries 1-12. We store the numeric record per government but have no
mapping from score to entry.

**To reverse:** the threshold table. `nov_legal_get` has the score; find
where the PE turns one into an STR# 134 index — the player-info screen
(`00499c10`) and the map panel both do it.

## spöb approach state — `DAT_00597a0e` / `DAT_00597a10`

Not a table, but engine state we substitute for. `+0x0e` is an approach
countdown seeded to `0x2ee` and `+0x10` is the stellar it belongs to;
`TryLandOrDock` uses the pair to tell "outside the box" from "inside but
too fast", and the uninhabited branch seeds them directly. We use a dwell
timer in `player_accum` instead, which gives the same gate but not the
same message timing.

**Blocks:** nothing visible. Recorded so the dwell timer is not mistaken
for a faithful port later.
