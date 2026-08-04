# Keys: the PE's action set and default bindings

This answers the question `include/nov_keys.h` was written around and could not
answer from the shipped data: **which actions the original engine has, and what
each one is bound to by default.** It is recovered from the executable and
cross-checked against the manual that ships in `EV Nova/Documentation`.

## Where the bindings live

Three globals per binding, and it is worth keeping them straight:

| Address | Role |
|---------|------|
| `0x005914e6`–`0x0059154e` | **live** bindings, read by the in-flight dispatcher |
| `0x00734bc8`–`0x00734c0a` | the key dialog's **edit buffer**, 34 slots, DITL 4002 order |
| `FUN_004b4400` | writes the **factory defaults** into the live globals |

`FUN_00466850` copies live → dialog (opening the dialog and "Set Default"),
`FUN_00466a30` copies dialog → live (OK). The slot order below is the order of
those two copy functions, which is also the visual order of DITL 4002's 34 user
items — three columns of 12 / 11 / 11.

`FUN_004c7820` (the prefs writer, `0x8c`-byte blob) serialises the dialog array
at offsets `+0x08 … +0x4a`.

## Keycodes are PC set‑1 scancodes

Not Mac virtual keycodes, despite STR# 129. `FUN_004f1900(code)` is the whole
test — `(&DAT_0086e098)[code] & 1`, a 128-entry pressed-key array — so a binding
is just an index into it.

The PE carries its own **keycode → display name** table, a NULL-terminated list
of `{char *name, u32 code}` pairs at `0x005776dc`. That is the authority, and it
decodes to plain set‑1 with the extended (E0-prefixed) keys folded into
`0x60`–`0x6f`:

```
0x01 Esc   0x0f Tab    0x1c Enter  0x1d LCtrl  0x2a LShift 0x36 RShift
0x38 LAlt  0x39 Space  0x3b-0x44 F1-F10       0x57 F11    0x58 F12
0x60 Home  0x61 Up     0x62 PgUp   0x63 Left   0x64 Right  0x65 End
0x66 Down  0x67 PgDn   0x68 Insert 0x69 Delete 0x6b RCtrl  0x6f RAlt
```

Letters and digits are at their usual set‑1 positions (`0x10` Q … `0x1e` A …
`0x2c` Z). `0xff` means "unbound".

STR# 129 "Keys" is the *Mac* build's name table and does not apply here: its
entry *i* names Mac keycode *i+7*. Reading CE defaults out of it, as
`nov_keys.h` contemplated, would have produced wrong keys.

## The 34 rebindable actions

Default column is what `FUN_004b4400` installs. "Site" is where the in-flight
dispatcher reads it.

| Slot | Global | Default | Key | Action | Site |
|-----|--------|---------|-----|--------|------|
| 0 | `DAT_00591510` | `0x61` | Up | Accelerate | `004502f1` |
| 1 | `DAT_00591512` | `0x66` | Down | Decelerate / reverse | `0044c84d` |
| 2 | `DAT_0059150e` | `0x64` | Right | Turn right | `0044c96a` |
| 3 | `DAT_0059150c` | `0x63` | Left | Turn left | `0044c954` |
| 4 | `DAT_00591516` | `0x2c` | Z | Afterburner | `0044c9b2` |
| 5 | `DAT_005914f4` | `0x1e` | A | **Turn toward target** (held) | `0044c0b1` |
| 6 | `DAT_005914fe` | `0x23` | H | Arm hyperspace nav | `0044b85b` |
| 7 | `DAT_00591500` | `0x2b` | \\ | **Cycle hyperspace destination** | `0044b8b9` |
| 8 | `DAT_00591502` | `0x24` | J | Jump | `0044c195` |
| 9 | `DAT_005914f6` | `0x31` | N | **Clear target / destination** | `0044b7c4` |
| 10 | `DAT_005914ee` | `0x15` | Y | Hail | `00451c4f` |
| 11 | `DAT_005914f0` | `0x26` | L | Land / dock | `0044bd3b` |
| 12 | `DAT_005914ea` | `0x39` | Space | Fire primary | `0044e9c1` |
| 13 | `DAT_005914ec` | `0x1d` | LCtrl | Fire secondary | `0044ea51` |
| 14 | `DAT_005914e6` | `0x11` | W | Next secondary weapon | `0044eab4` |
| 15 | `DAT_005914e8` | `0x1f` | S | Secondary safety | `0044bfc7` |
| 16 | `DAT_005914fa` | `0x29` | `` ` `` | **Cycle target ship** | `0044bafe` |
| 17 | `DAT_005914fc` | `0x13` | R | **Target nearest ship** | `0044be15` |
| 18 | `DAT_0059153a` | `0x12` | E | Escort menu | `00450b4e` |
| 19 | `DAT_00591546` | `0x21` | F | Escorts: attack target | `00450cf4` |
| 20 | `DAT_00591548` | `0x20` | D | Escorts: defend me | `00450cf4` |
| 21 | `DAT_0059154a` | `0x2f` | V | Escorts: hold position | `00450cf4` |
| 22 | `DAT_0059154c` | `0x2e` | C | Escorts: recall / dock | `00450cf4` |
| 23 | `DAT_00591514` | `0x01` | Esc | Menu / abort | `00417b66` |
| 24 | `DAT_005914f2` | `0x1c` | Enter | Comms accept | `00450ae7` |
| 25 | `DAT_00591506` | `0x30` | B | Board | `0044bdf8` |
| 26 | `DAT_00591504` | `0x25` | K | Jettison cargo | `00451907` |
| 27 | `DAT_00591508` | `0x2d` | X | Eject / escape pod | `004510b9` |
| 28 | `DAT_0059150a` | `0x0c` | - | Self destruct | `00451970` |
| 29 | `DAT_00591538` | `0x16` | U | Cloak toggle | `00451db0` |
| 30 | `DAT_005914f8` | `0x32` | M | Star map | `0044bc1e` |
| 31 | `DAT_00591518` | `0x19` | P | Player info | `00451b91` |
| 32 | `DAT_00591536` | `0x17` | I | Escort/fighter status | `00451c87` |
| 33 | `DAT_0059154e` | `0x58` | F12 | HUD/overlay toggle | `00450f6d` |

Slots 33 and 32 are the least certain — the action is identified from what the
site does, not from a label, and neither appears in the manual.

Note `docs/re/spaceport.md` has slots 30 and 31 **swapped**: `DAT_005914f8` is
the map (its site calls the map at `004a3aa0`) and `DAT_00591518` is player info
(`00499c10`). `docs/re/map.md` has it right.

### Not rebindable

The dialog has 34 slots but `FUN_004b4400` writes 54 globals. The extra ones are
fixed:

- `0x0059151a`–`0x00591520` = F1–F4, scanned as an array at `0044ba09`
- `0x0059153c`–`0x00591544` = keys `1`–`5` (`0x02`–`0x06`), escort **group**
  select. `FUN_00469ca0` suppresses exactly these five while a menu is up
  (`DAT_007354b4 > 0`), which is why it exists as a wrapper over `FUN_004f1900`.

  In flight the same keys do double duty: `1`–`4` and F1–F4 select the
  system's nth **stellar**, and F5 selects the nearest landable one. See
  the stellar selection section below.
- `0x00591522` Insert, `0x00591524` Delete, `0x00591526` Home, `0x0059152c` F6,
  `0x0059152e` `4`, `0x00591530` End, `0x00591532` PgUp, `0x00591534` PgDn.
  `0x00591528` / `0x0059152a` are `0xff` — reserved and unbound.

### Modifiers

Read directly, never through a slot: `0x2a`/`0x36` LShift/RShift, `0x38`/`0x6f`
LAlt/RAlt, `0x1d`/`0x6b` LCtrl/RCtrl.

`FUN_00469ca0(code)` is the edge-safe test used in flight (suppresses the 1–5
group keys during menus); `FUN_00469cf0` drops the menu blacklist but keeps the
keys-disabled flag `DAT_00596d3c`; `FUN_00469d10` pumps the event queue and
applies **neither** test.

So `FUN_00469d10` is the only genuinely raw one of the three, and that is what
it is for: while `DAT_00596d3c` is set the flight loop sees no keys at all, and
a modal that reads through `00469d10` still does. Ported as
`nov_keys_gate_allows` (`NOV_KEYGATE_FLIGHT` / `_PLAIN` / `_PUMP`).

## Target selection

This is the part `docs/screenshot-fidelity.md` task 1 was blocked on. The player
ship record carries the selection:

| Field | Meaning |
|-------|---------|
| `ship+0x70` | **selected target ship** index, `-1` for none |
| `ship+0x72` | selected *secondary weapon* index, `-1` for none |
| `ship+0x6a` | nav mode — `2` = stellar, `3` = hyperspace link, `4` = hypergate |
| `ship+0x6c` | nav destination index for that mode |
| `ship+0x68` | desired facing, written by the turn-toward-target key |

Ships live in a 64-entry array at `DAT_005912a0`, stride `0xc948`; slot 0 is the
player. Three selectors write `ship+0x70`:

**`FUN_00461bd0(cur, systemId)` — cycle forward** (and `FUN_00461f60`, the
identical function counting down, used when Shift is held). Walks slots
`cur+1 … 0x3f`, returns `cur` unchanged if nothing qualifies. A candidate must
be alive (`+0xb8`), in the player's system (`+0x74`), not dying
(`FUN_004688e0`), not cloaked (`FUN_0046c7a0`, unless the player can see cloaks
via `FUN_0046ca60`), and pass `FUN_004159c0`.

Before scanning it classifies all 64 slots into three flag arrays — captured
escorts, hired escorts, and player-owned craft — and then requires the
candidate's "is mine" flag to *equal* whether Ctrl is held. That is the
manual's "your targeting computer will skip over your fighters and escorts …
hold down the Alt key to force it to include them", except the PE build uses
**Ctrl** (`0x1d`/`0x6b`), not Alt.

**`FUN_00462bd0()` — nearest HOSTILE**, plain `R`. Nearest by squared
distance among ships that are attacking the player (`FUN_0040f6d0`: alive,
undisabled, unbusy, aiming at the player) or fighting a live player escort
in order 4. A passing trader is never offered.

**`FUN_00462850()` — nearest anything**, `Alt`+`R`. Drops the hostility gate
AND the `FUN_004687b0` disabled test — which is what makes a derelict
selectable so you can board it — but adds its own exclusion: ships still in
order 21, Emerge (`FUN_004159c0`), are skipped. The two scans differ in more
than one flag, which is why the engine keeps them as one function with a
mode rather than a single boolean over disabled ships.

`Alt`+`N` clears the target (`ship+0x70 = -1` at `0044b824`); plain `N` clears
the nav destination (`+0x6a = +0x6c = -1` at `0044de40`).

Two predicates worth naming, since the HUD panel and the bracket colour both
need them:

- `FUN_004687b0(ship)` → **disabled**. Outfit flag `0x800`, or escort state 5,
  or armour below the fraction at `_DAT_00575800`/`_DAT_00575808`.
- `FUN_0046c7a0(ship)` → **cloaked**, from `+0x64` against three thresholds at
  `_DAT_00575840`/`44`/`48`, gated on `+0xc8d8`.
- `FUN_004688e0(ship)` → **dying** (`+0x3c` explosion timer, `+0x58` health).

The manual documents the bracket colours the brackets task needs: red for a
threatening ship, blue for friendly or neutral, grey for disabled, green for
fighters and escorts.

## Stellar selection

The other half of nav mode 2. `0044ba04`–`0044df50`: keys `1`–`4` (and
F1–F4, a fixed second binding) resolve to slots 0–3 of the system's own
spöb list (`syst+0x2a`, 16 entries); F5 resolves to `FUN_00462db0`. The
chosen spöb is verified to be in the player's system, then

```
ship+0x6a = 2          nav mode: stellar
ship+0x6c = spobIndex
DAT_00735490 = 256.0   bracket convergence, decays at 60 px/sec
```

**`FUN_00462db0(player)` — the nearest one you can use.** Walks the
system's 16 spöb slots and keeps the nearest by squared distance where
the stellar exists (`+0x44`) and carries spöb Flags `0x0001` "can
land/dock here". A **hypergate or wormhole** (Flags2 `0x3000`) qualifies
only within `_DAT_00575750`, a *double* holding 250000 — so a radius of
**500 px**. Selecting a gate across the system is never what you meant;
picking one by its slot key still works at any range.

The brackets on the result are `FUN_0042eac0`, cicn 10000–10007 — see the
bracket notes above. `+0x46` chooses the colour and is not a selection
flag: `FUN_004b4220` and `FUN_004b4690` both derive it from spöb Flags
`0x0020` "uninhabited".

## Legal

Use for interoperability / clean-room verification only.
