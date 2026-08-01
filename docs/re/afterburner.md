# Afterburner (R5) — PE reverse

**Date:** 2026-07-29 · **Confidence:** A (decomp + disasm + DAT reads)
**PE anchors:** `PlayerMovementInput` `0044c8d0` (was FUN_0044c8d0),
`PlayerHasAfterburner` `00464760`, `GetAfterburnerFuelRate` `0046e060`,
`IsInertialess` `0046df70`, `GetAccel` `004640a0`, `GetMaxSpeed` `004642e0`,
drain at `00451880`. Renames saved in Ghidra project `session`.

## Data model (Bible + CE)

- Outfit **ModType 15** = afterburner; **ModVal = fuel units/sec** (Bible line
  ~1864). Player "has afterburner" = any owned outfit with ModType 15 in any
  of the 4 mod slots (cached bool `DAT_007356b4`; debug override
  `DAT_00596d3a`).
- NPC afterburner is **not** outfit-driven: shïp flags 0x0020 (has AB when
  player has advanced combat rating) / 0x0040 (always, AI only); used via AI
  movement state 17 `AfterBurn` (state-name table `AIStateName` `0040ddc0`).

## Engage conditions (player, per frame)

All must hold (`0044c9ab` path):

1. AB key down (binding slot `DAT_00591516`) and not in UI/map overlay.
2. `PlayerHasAfterburner()`.
3. Hyper spin-up timer `+0x50` ≤ 0.
4. Fuel `+0x38` > 0.
5. Control-loss timer `+0x4c` ≤ 0.
6. Fuel ≥ `GetAfterburnerFuelRate()` (one tick of drain in the tank).

Sets `DAT_007cab1b = 1` (AB active this frame).

## Effect

- **Inertial ships** (`IsInertialess()==0`), thrust key held:
  `FUN_0043b4e0(heading, GetAccel()*dt, &vel, GetMaxSpeed() * 1.8)` — same
  acceleration, speed cap × **1.8** (`_DAT_00575610`, double).
- **Inertialess ships** (flags2 & 0x40 @ shïp+0x9ea, or player owns ModType
  0x26 inertial dampener): speed command capped at plain `GetMaxSpeed()` —
  **no AB boost observed** on this path.
- Turn rate unchanged; accel unchanged (only the cap rises).

## Fuel drain (`00451880` disasm)

```
fuel(+0x38) -= GetAfterburnerFuelRate(ship) * dt        ; per frame
GetAfterburnerFuelRate = first ModType-15 ModVal * (1/30)   ; _DAT_00575858
; => ModVal fuel units per second at 30 Hz, per Bible
fuel < 0 (_DAT_00575540) -> cutoff branch
```

Cached in `_DAT_007356b0`; cache invalidated by setting < `_DAT_005757d8`(0).

## Related constants read this pass

| DAT | Value | Meaning |
|-----|-------|---------|
| `00575610` | 1.8 (f64) | AB max-speed multiplier |
| `00575858` | 0.0333 (f64) | ModVal → per-tick fuel drain (1/30) |
| `00575540` | 0.0 | fuel floor |
| `005757b0` | 100.0 (f64) | ModType 8 speed ModVal scale (GetMaxSpeed) |
| `005757a0` | (accel twin of above in GetAccel) | ModType 7 scale |
| `005757a8` | 2.0 (f64) | ×2: GetAccel global; GetMaxSpeed when +0xc8d0==0x3ff (**Captain Hector**, the shareware enforcer — përs slot 0x3ff; STR# 30000) |
| `005757b8` | 1.5 (f64) | player (+ parent==0) speed bonus unless `DAT_00596d2f` (strict play) |
| `00575788` | 0.333 (f64) | linked-target (board/dock approach) speed+accel factor |
| `00575448` | 0.995 (f64) | disabled velocity damp (also spin +0x48) |
| `00575470` | 0.0333 (f64) | cloak fuel drain scale (`GetCloakFuelDrain` path) |

## Engine mapping

- `NOV_MOD_AFTERBURNER = 15` in `nov_outf.h`; ModVal = fuel/sec.
- Player AB state in `main.c` flight tick: engage per conditions above,
  cap = max_speed × `NOV_AFTERBURN_SPEED_MULT` (1.8f), drain
  ModVal × dt (already units/sec in continuous time).
- NPC AB: **shipped** — `nov_traffic_ai.c` passes `has_afterburner` into
  the movement layer, derived from the hull's default outfits at spawn.
  (This line previously read "deferred to T5 AiType work".)
