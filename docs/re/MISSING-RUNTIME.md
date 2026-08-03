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
| `+0x12` | **mission cargo type**, `-1` when the mission carries none | `FUN_0041f330` |
| `+0x14` | **mission cargo quantity** in tons | `FUN_0041f330` |
| `+0x32` | the cargo is aboard | `FUN_0041f330` |
| `+0x33` | the slot is live | `FUN_0041f330` |
| `+0x55` | flags; bit `0x400` suppresses the "cargo lost" message, `0x10` makes the load re-arm on reload | `FUN_0041f330`, `FUN_004ca120` |
| `+0x67`, `+0x69` | a counter the pilot load clears and re-arms to rnd(70)+70 | `FUN_004ca120` |
| `+0x20` | **DatePostInc** — days the calendar jumps on completion or auto-abort (disk `0x65e`) | `FUN_0043f8c0` |
| `+0x26` | specials destroyed so far | `FUN_00443c60` |
| `+0x28` | specials boarded so far | `FUN_00443c60` |
| `+0x2a` | specials disabled so far | `FUN_00443c60` |
| `+0x2c` | specials still owed a spawn | `FUN_0043f8c0`, `FUN_00443c60` |
| `+0x2e` | specials that jumped out | `FUN_00443c60` |
| `+0x30` | ShipCount, the goal target | `FUN_0043f8c0` |
| `+0x47`, `+0x49` | ShipNameID and the STR# line index rolled from it | `FUN_0043f8c0` |
| `+0x4f`, `+0x51` | ShipSubtitle and its rolled line index | `FUN_0043f8c0` |
| `+0x6d` | **mission ship name** (C string, `> 0` first byte means present) — rolled at accept from the ShipNameID STR# (disk +42) | `FUN_0043f8c0`, `FUN_0045f530` |
| `+0xad` | **mission ship subtitle** (same convention) — from ShipSubtitle (disk +50) | `FUN_0043f8c0`, `FUN_0045f530` |

**`FUN_0043f8c0` is the accept path** and fills most of the record from
the mïsn resource. Reading it settled three things the engine had wrong:

1. The ship name and subtitle are rolled **once, here**, and the chosen
   line index is kept at `+0x49`/`+0x51`. A ship keeps its name across
   system re-entries; rolling at spawn renamed it every visit.
2. The roll is `rnd(count) + 1` over the STR#'s *own* string count, read
   from the resource header — not a fixed range.
3. DatePostInc's disk offset is `0x65e`, immediately ahead of the sixth
   description string at `0x660`. Five CE missions set it: 172 (180
   days), 609 and 610 (14), 659 (185, the Auroran training) and 608
   (`-1`, which the Bible's "greater than zero" makes inert).

`FUN_00443c60` is the goal tick, and it decides every ShipGoal against
the mission's **own** counters, never the player's kill total:

| Goal | Test |
|------|------|
| 0 destroy | `ShipCount <= +0x26` |
| 1 disable | `ShipCount <= +0x2a`, and `+0x26 > 0` **fails** it outright |
| 2 board / 5 rescue | `ShipCount <= +0x28` |
| 3 escort | fails on `+0x26` or `+0x2a` above zero, else met while one is alive |
| 6 chase | `ShipCount <= +0x2e + +0x26` |
| −1 none | met on sight; the mission asks nothing of its ships |

Every comparison is `<=`, so a goal with ShipCount 0 is met the moment it
is looked at — there is no floor of one.

**Still to reverse:** `+0x2c` and `+0x2e`, the still-owed and jumped-out
counts. We track destroyed and disabled now, but derive chase progress by
scanning live traffic each tick, which agrees on the outcome and not on
ships that leave offscreen. `FUN_0041d6e0` (the mission-ship spawn tick,
frame slot 14) and `FUN_0041cf40` (MisnShipSpawn) are the writers.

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

## jünk — specialised commodities (23 resources)

**PORTED** (nov_junk + pilot.junk holdings): the parser, the exchange's
two seated rows (PE DAT_007d4bb2/B4 — bought-here at base × spread with
BuyOn, sold-here at base ÷ spread with SellOn, last table match wins),
cargo accounting (GetCargoUsed 0046a5d0's jünk loop) and a v8 save tail.
The PE runtime is the 0x80 × 0x526 table at DAT_005914bc, loader pass
004c58c5, holdings column +0x22.

**Still open from the same table:** jünk contraband in the police scan
(`police-scan.md`); the tribbles (0x0001) and perishable (0x0002) hold
behaviours — no stock CE record sets either flag, and the PE function
that applies them is unlocated; the status-bar Abbrev line
(FUN_004612c0 reads runtime +0x128); the player-info LCName grouping
(0049c050).

**To implement:** no reversing needed — the Bible documents every field.
It needs a parser, cargo slots beyond the six, and the buy/sell gating on
SoldAt/BoughtAt.

## öops — planetary disasters (19 resources)

**PORTED** (nov_oops): daily Freq roll (FUN_00424f90) beside the crön
clock, base+delta price override with the 5-cr floor (0048c730), the
disaster name in the exchange row, v7 save tail. Open: the +0x20d
re-roll gate byte (no stock record reaches it), Stellar -1's random
inhabited pick (nothing supplies the picker), and the news surface
(0047d600 reads the table for Holovid).

The Bible: "Oops resources contain info on planetary disasters … these
occurrences simply affect the price of a single commodity at a planet or
station, for good or bad. Nova uses the name of the resource in the
commodity exchange dialog box to indicate that a disaster is currently
going on at a planet." Fields: `Stellar` (a spöb id, `-1` for any planet
or station, `-2` for mission news), `Commodity`, `PriceDelta`, `Duration`
in days, `Freq` percent chance per day, and an `ActivateOn` control-bit
test.

**What we do:** nothing. The type is registered in `nov_rmap.c` and never
read.

**To implement:** no reversing needed either. It wants a parser, a daily
roll against `Freq`, an active-disaster list with expiry, the price delta
folded into `nov_trade_unit_price`, and the disaster's name shown in the
commodity exchange.

## The census's "implemented" list is unverified

`docs/re/resource-census.md` lists both of the above under **"Scenario
data — implemented"**, and `nov-test-restypes` has them in its
`IMPLEMENTED[]` array, so the test passes.

That array is a hand-maintained claim that nothing checks. The census was
written to close exactly this class of hole — "an entirely unread
resource type has no function to find and no table to compare" — but it
only closed half of it: a type that is *listed* is never verified to be
*used*. Of the 23 types on that list, `jünk` and `öops` are the two with
no reader at all. (`spïn`, `cölr` and `bööm` have no dedicated header but
are genuinely parsed inline, so they are fine.)

## Smaller undocumented gaps found in the same sweep

Verified against `docs/re/` and absent from all of it:

- **sÿst `Visibility` / `OnVisit`** — `map.md` documents the PE mechanism
  (runtime `+0x1eb`, the duplicate-group active flag written by the sÿst
  loader) but not that we do not implement it. `nov_galaxy.c` keeps one
  entry per position with *every* system visible, and the control-bit
  strings past sÿst `+150` are unparsed, so a scenario that hides or
  swaps systems by control bit gets neither.
- **Generic ModTypes inert at purchase** — buying an outfit whose
  ModType is outside the handled set prints "mod N not applied yet" and
  does nothing. The set is named in `nov_outf.h` so nothing is silently
  unrecognised, but "named" is not "acted on".
- **`fallback_ships[]`** — when the düde pick fails, traffic spawns from
  a hard-coded five-hull list rather than anything the scenario chose.

## Legal-status naming (STR# 134) — **done**

`FUN_00468d90` is the threshold table, ported as `nov_legal_status_index`.
The ladder is CrimeTol scaled by powers of four and it is **not**
symmetric — the criminal side has a rung at `-CrimeTol` that the citizen
side has no mirror for, so a single offence is named ("Minor Offender")
and a single good deed is not (anything above zero is just "Citizen"
until `4 × CrimeTol`).

Two overrides sit on top, in order: dominating any stellar in the system
replaces the record entirely (16 with some stellar still free, 17 with
none), and a government with Flags `0x0001` gives 0, which the PE renders
from STR# 2002 entry 396 rather than from this table. The domination
count reads only the **first three** stellar slots — the same short-slot
habit as `FUN_00468af0`, which reads four.

The index is one less than the STR# 134 entry. That offset is pinned by
`nov_test_legal` against the shipped strings rather than assumed: under
the other alignment a record one point above zero would come out
"Public Enemy" instead of "Citizen". Entries 17 and 18 ("Military
Dictator" / "Military Governor") are the domination pair.

## spöb approach state — `DAT_00597a0e` / `DAT_00597a10`

Not a table, but engine state we substitute for. `+0x0e` is an approach
countdown seeded to `0x2ee` and `+0x10` is the stellar it belongs to;
`TryLandOrDock` uses the pair to tell "outside the box" from "inside but
too fast", and the uninhabited branch seeds them directly. We use a dwell
timer in `player_accum` instead, which gives the same gate but not the
same message timing.

**Blocks:** nothing visible. Recorded so the dwell timer is not mistaken
for a faithful port later.

## The remaining PE gap list

`src/nov_unimplemented.c` is generated by `tools/ghidra/gen_unimplemented.py`
and holds one stub per PE function our docs describe that no source file
cites. It is the work list. Two things about it are worth knowing before
reading a number off it.

**It over-reported by half until 2026-08-01.** The address scanner wrote the
optional prefix outside the word boundary — `(?:FUN_)?\b` — which can never
match, so every address cited only as `FUN_0043b710` read as uncited. 79 of
the 157 stubs were functions already built a few files over. The same trap
had already cost three attempts in `check_addrs.py`; if either scanner is
touched, test it against a `FUN_`-prefixed citation first.

**The platform layer is excluded on purpose.** `NOT_PORTED` in the generator
lists 18 addresses that are real PE functions our docs name but that SDL,
libc or our own dialog layer replaces wholesale — TickCount is a Win32
`CreateThread` counter, `FUN_004d6030` is `strncpy`, `FUN_00467e60` is a bare
RET. Each was decompiled before it was ruled out and each carries its reason,
which the generator copies into the head of the generated file.

What is left is 92, and all 92 are game logic.

### Traps found while porting from this list

- **`FUN_0046df70` (IsInertialess) has no Ghidra function.** `decompile_function`
  answers "symbol not found"; the listing at that address is a perfectly
  ordinary function. It was the only address of the ninety-odd where this
  happened, but a "not found" from the decompiler is not evidence the
  address is wrong.
- **`FUN_0040fc00` compares two fields of the same ship.** At `0040fc51` it
  reads `[EBX+0x86]` and compares `[EBX+0x70]` against it, both from the
  ship being asked about rather than from the loop's other ship. The
  listing agrees with the decompiler, so this is the PE's own oddity and
  not an artifact. Anyone porting it should decide deliberately whether to
  reproduce the behaviour or the evident intent.
- **The `0049f1f0 … 004a2f50` family draws, it does not hit-test.** Each
  takes the ordinal of the button to highlight and paints the row; the
  hit-testing lives elsewhere. `FUN_0049eef0` on the map side really is a
  hit test and uses `PtInRect`, which is what makes the difference visible.

### The gap list is now a manifest, not a stub file

`src/nov_unimplemented.c` holds **zero stubs**. Every address our docs
describe is in one of three states, and the generator enforces the split:

* **implemented**, carrying its `PE:` anchor — `tools/check_annotations.py`
  proves every function has exactly one;
* **`NOT_PORTED`** — real PE functions that are Toolbox, C runtime, Win32,
  the sound driver or SpriteWorld. SDL and libc stand where they did, so
  they are not work. Each was decompiled before it was ruled out;
* **`DEFERRED`** — real work, blocked on runtime state or a subsystem the
  engine does not have. Each carries what the function is and what it
  needs. These are the ones to pick up.

Both lists live in `tools/ghidra/gen_unimplemented.py` and are copied into
the head of the generated file, so the reasons travel with the code.

**As of the destub pass, `DEFERRED` holds four entries** — all of them
branch targets inside the flight key dispatcher (`0044c2e0`, `0044d371`,
`0044eab4`, `0044eed5`), which Ghidra times out on. They are not separately
portable functions; they are listed only because our own docs cite them.

Everything else that was deferred has either been ported or moved to
`NOT_PORTED` with the reason: the modal dialog shells (Toolbox
CreateDialog + ModalDialog loops around content that is ported or thin,
where `nov_dialog`/`nov_dlgui` stands), the political-border raster, and
the main-screen layout and sound loaders.

The five clusters below are kept as the historical record of how the set
was worked through:

1. **A ship runtime record** with hyper countdown, destination, disable
   timer and capture intent. Unblocks `00422340` (escort jump propagation),
   `0041af90` (arrival respawn), `004688e0` (IsDisabled), `00415e80`
   (capture intent), `0044fff0` (ship destroyed) and the two damage
   helpers.
2. **The AI movement layer.** We model the order layer in `nov_ai_decide`;
   the per-AiType handlers `00402980` / `004038b0` / `00405120` and the
   attack-move pair `0040ce00` / `0040d470` are the steering underneath it.
3. **The mïsn runtime** (`DAT_005914b4`, stride `0x8e6`) and its ship
   slots. Unblocks `00447d90` (auto-abort) and the calendar functions.
4. **A modal dialog runner.** Fifteen of the deferred entries are dialogs;
   the DLOG and PICT ids are already in `decomp/DIALOG_IDS.md`, so this is
   plumbing rather than reversing.
5. **The political-border raster** — `004a9d10` and `004a9d50`, a
   coarse-to-fine fill the star map draws underneath everything else.

Two addresses in the deferred list are not function entries at all:
`0044c2e0`, `0044d371` and `0044eed5` are branch targets inside the flight
key dispatcher, which Ghidra times out on. They are recorded because our
own docs cite them, not because they are separately portable.
