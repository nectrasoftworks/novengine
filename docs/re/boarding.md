# Boarding, plunder and capture — PE reverse

**Date:** 2026-07-29 (pass 2 — replaces the MVP note's invented odds)
**Confidence:** A (decomp + DAT reads + Bible)
**PE anchors:** `FUN_00484230` (what is aboard + capture odds) ·
`FUN_00482940` (dialog loop, DLOG `0x3f3`, PICT `0x2143`) ·
`FUN_00484d30` (dialog painter) · `FUN_00423fa0` (swap to captured hull) ·
`FUN_00468920` (escort roster limit).

---

## The mechanic is a greed gamble

PE does **not** roll one capture-or-plunder outcome. Boarding opens a dialog
where the player takes as much as they dare:

1. A **danger counter** starts at `random(26) + 15` → **15..40**.
2. Each plunder action multiplies it: cargo **×2**, outfits **×2**
   (`DAT_00575900`), money **×1.25** (`DAT_00575908`), fuel **×1.5**
   (`DAT_005758e0`).
3. Before each *further* action PE rolls `random(100) <= danger`. On a hit the
   crew scuttles the ship: shields, armour and fuel are zeroed, message
   STR# 2002 / 0x71 is shown, and the boarding ends with nothing more taken.

So two cargo grabs from a starting 20 put the counter at 80 — near-certain
loss of everything still aboard. This risk/reward curve is the whole point of
the screen, and the old engine MVP (a single 20–60 % capture roll with
invented plunder credits) modelled none of it.

## What is aboard (`FUN_00484230`)

Booty flags come from the victim's **dëde** (runtime `dude+0x44`), exactly as
the Bible says. With no flags at all nothing can be taken — the Bible's
"repelled while attempting to board".

| Loot | Rule |
|------|------|
| **Money** | needs Booty `0x0040`. base = (hull cost / 1000) × **0.025** (`DAT_00575910`); if base > 2 → `(random(base) + base) × 1000`, else `base × 1000`; **minimum 1000 cr**. Without the flag, a përs ship instead yields person cost/1000 × 0.5 |
| **Cargo** | needs any of Booty `0x0001..0x0020`; PE picks `random(7)` until it lands on a set flag (food / industrial / medical / luxury / metal / equipment), then takes `random(half) + half` where `half = (hold + 1) / 2` → **50–100 % of the victim's hold** |
| **Outfits** | a random outfit the victim actually carries whose ModType ≠ 99 and which passes `FUN_00469230`; the offered count is however many it has, limited by what the player can afford/fit |
| **Fuel** | `random(hull fuel / 10) × 10` |

## Capture odds (`FUN_00484230` tail)

```
crew     = player Crew + Σ marines (outfit ModType 25 ModVal)
                       + 0.1 × Σ escort Crew        (DAT_00575920)
strength = player Strength + 0.1 × Σ escort Strength
pct      = 100 × crew / (target Crew × 10)          (DAT_00575928)
if strength > target Strength × 5 →  pct += 10
pct += 5 − random(11)                               (±5 jitter)
clamp 1 … 75                                        (PE 0x4b)
pct = 0 when: victim govt flag 0x0800, hull marked uncapturable
              (class+0xab8 == 0), target Crew == 0, or the escort
              roster is full (FUN_00468920)
```

Only ships whose AiType > 2 and which are parented to the player (i.e. real
warship escorts) contribute their crew.

## Capture outcome (`FUN_00482940` item 7)

- `random(100) > pct` (or pct < 1) → repelled, message 0x7d.
- else `random(10) == 0` → the prize **blows up** during the fight (0x71).
- else if the escort roster is full → message 0x7c.
- else if the hull may be flown by the player, PE asks (`FUN_00497eb0`):
  - **no** → keep it as an escort: AI type 6, parent = player, armour set to
    **0.5 × max** (`DAT_005758a0`), govt/person/target cleared, message 0x7b.
  - **yes** → prompt for a name (default hull name + three random digits) and
    `FUN_00423fa0` swaps the player into the captured hull.

## Engine mapping

| PE | Engine |
|----|--------|
| danger counter | `nov_board_start_danger` (15..40), `nov_board_danger_mult`, `nov_board_risk_triggers` |
| loot roll | `nov_board_roll` (money / cargo / fuel from hull + dëde Booty) |
| capture odds | `nov_board_capture_pct` (crew, marines, escort tenths, strength bonus, jitter, 75 % cap) |
| captured armour | `NOV_BOARD_CAPTURE_ARMOR` 0.5 |
| booty source | `nov_npc.booty`, stamped from the dude at spawn |
| BoardPenalty | `nov_traffic_push_crime(..., NOV_CRIME_BOARD)` → [legal-record.md](legal-record.md) |

Still Bible-only (unchanged): disable threshold 33 % / 10 % via ship Flags
`0x0010` (`nov_ship_disable_armor_frac`), Crew 0 cannot be boarded.

Tests: `nov-test-plunder` (danger band and escalation, all four loot rules
including the 1000-cr floor and the empty-hold case, capture odds with
marines / escorts / strength bonus / every zero case) and `nov-test-board`
(disable thresholds, the no-booty "repelled" rule, outcome sweep).

Residuals: the DITL 1011 chrome and its per-action buttons; përs-specific
booty (`person+0x784..0x788` grants a random outfit of a given type);
`FUN_00469230`'s plunderable-outfit test; the rename prompt and hull swap for
"use as my ship"; the outfit-affordability loop.
