# Radio hail (R22) — PE reverse

**Date:** 2026-07-30 · **Confidence:** A (decomp + Bible + CE data)
**PE anchors:** `HailShip` `00454910` (exported) · comm dialog
`0047e470` (DLOG/DITL **1007**) · response picker `004828c0` ·
stellar comm `00480030` · përs mission offer `00441b40` / `00442510`.

## The gate (`00454910`)

Checked in this order — the player's own state first:

| Condition | Result |
|-----------|--------|
| player cloaked (`0046c7a0`), disabled (`004688e0`), or hyper countdown `+0x50` past `DAT_00575538` | error beep, nothing sent |
| no target (`+0x70 == -1`) — or the stellar-hail keys are held | stellar branch (below) |
| target's hyper countdown running, target **alive** | STR# 2002 idx **0x36** "Unable to send hail - target ship is entering hyperspace." |
| target's hyper countdown running, target **disabled** | STR# 2002 idx **0x35** "No response." |
| target class `0x2ff` (FX pseudo-ship), disabled, or person `0x3ff` (Captain Hector) | "No response." |
| government silence (below) | "No response." |
| otherwise | channel opens → comm dialog |

**Government silence.** PE evaluates it unless the ship is the
player's own escort with no mission (`+0x9a != 0 || +0xc8d2 != -1`),
and checks *two* governments: the ship's own (`+0x98`) and the ship
type's inherent-attributes govt (`class+0x9f6`). The Bible names the
bits: gövt **Flags 0x0400** "Can't hail ships of this govt" and
**Flags2 0x0008** "don't respond with greetings when hailed" — both
documented as inherited through a ship type's inherent govt.

**Stellar branch.** With a stellar selected (`+0x6a == 2`), PE refuses
with "No response." when the stellar is uninhabited (flags 0x20), is a
hypergate/wormhole (flags2 0x3000), or fails `0046e3f0`; otherwise it
opens the stellar comm dialog `00480030`.

## Responses (`0047e470` → `004828c0`)

The comm dialog rolls `rand(5)` once when it opens and reads

```
STR# 3000 index = msg * 5 + variant + 1        (msg < 0x26)
STR# 3001 index = msg * 5 + variant - 0xbd     (msg >= 0x26)
```

so every message class has **five** interchangeable variants. Verified
classes from CE data:

| msg | Text (variant 0) |
|----:|------------------|
| 0 | "Channel open." |
| 1 | "No response." |
| 2 | "What is it you want?" |
| 3 | "Calling to beg for your life?" (an attacker) |
| 4 | "What can I do for you?" |
| 5 | "What can I do for you, sir?" |

The dialog itself is DLOG **1007** / DITL 1007: 11 user items plus the
"Ship Identifier" static text — the buttons are drawn by the game, not
labelled in the resource.

## Engine mapping

`nov_hail` ports the gate verbatim (`nov_hail_try`) and the response
lookup (`nov_hail_message`); the `y` key hails the nearest ship in
space, prints the picked STR# 3000 line, and falls back to the exact
STR# 2002 strings for the two refusal cases. 21 unit tests cover every
branch above, including the escort exemption and the five-variant
indexing.

**Open (documented, not guessed):** the comm dialog's *buttons* —
request assistance / beg for mercy / demand surrender / bribe — and
the përs mission-offer branch (`00441b40` → `00442510`, with përs
flags 0x100 disable-after, 0x800 hyper-out, 0x40 ship-swap). Those
need the button hit-testing in `0047e470`'s 594 lines and the përs
resource fields; the gate and the greeting they sit behind are done.
