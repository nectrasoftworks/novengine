# Physics & landing (from EV Nova.exe)

Verified against Ghidra project `ghidra/EVNova` (CE r4 PE32), 2026-07-28.

> Full narrative: **[GHIDRA-BIBLE.md](GHIDRA-BIBLE.md)**.

## Tick model

Original sim advances in discrete frames at **~30 Hz** (Bible shield-recharge
wording; consistent with load-time unit scales).

## Ship motion — PE load formulas (**authoritative**)

From ship-class init in `FUN_004bd3c0` (constants in `.rdata`):

| Bible field | Disk | Runtime per-frame | Continuous @ 30 Hz |
|-------------|------|-------------------|--------------------|
| Speed | i16 | `Speed / 100` | `(Speed/100)×30` px/s |
| Accel | i16 | `Accel / 10000` | `(Accel/10000)×900` px/s² |
| Maneuver | i16 | `Maneuver × 0.1` °/frame | `Maneuver × 3` °/s |

Constants:

| VA | double | Role |
|----|--------|------|
| `DAT_00575e48` | 100 | Speed divisor |
| `DAT_00575e68` | 10000 | Accel divisor |
| `DAT_00575e58` | 0.1 | Maneuver × °/frame |

Example: Maneuver 10 → 1 °/frame → 30 °/s.  
Speed 300 → 3.0 /frame → 90 px/s.  
Accel 300 → 0.03 /frame² → 27 px/s² continuous.

> **Note:** An earlier reimpl note used Accel/1000; that is **wrong for CE PE**.
> Use **/10000**.

### Player velocity fields

| Off | Meaning |
|-----|---------|
| +0x18 / +0x1c | pos x/y float |
| +0x20 / +0x24 | vel x/y float, **per frame** |
| +0x38 | fuel float |
| +0x6c | target spob index |
| +0xa0 | credits i32 |

`FUN_00417600` (*HandleShip*) is display/HUD, **not** the integrator.

Heading: 0° = up (−Y), clockwise +.

## Landing (`FUN_00457580`)

### Geometry — AABB

```
|round(px - sx)| < R  &&  |round(py - sy)| < R
```

### Radius R (complete)

```
size = FUN_00462410(index)     // sprite bound width via FUN_00462390
if (sprite_size_field == 0)
    R = 75
else
    R = round(size * 1.75)     // DAT_005756a0
```

Missing sprite → helper may return 150 (with warning) or 32.

### Velocity gate

```
|vx| ≤ 0.75 && |vy| ≤ 0.75     // per frame, DAT_00575640
// continuous: 22.5 px/s each axis
```

### Approach / UI

| Item | Value |
|------|-------|
| Timer compare | 750 (`0x2ee`) |
| Near messaging half-extent | 250 (`0xFA`) |
| Uninhabited | flags1 `0x20` — no normal land |
| Hypergate / wormhole | flags2 `0x1000` / `0x2000` |

### Spob table

Stride **`0x498`**; x/y at +4/+6; flags1 +0x30; flags2 +0x34; name +0x48.

## Economy (quick)

| Rule | Formula |
|------|---------|
| Hull trade-in | `round(cost × 0.25)` |
| Outfit in trade-in | `round(price × count × 0.5)` if included |
| Outfit sell | often `round(price × 0.5)` |
| Outfit price flag 0x200 | `max(cost, cost × ship[+0x9ee])` |

## Weapons (quick)

| Field | Rule |
|-------|------|
| Graphic N | spin 3000+N |
| Inaccuracy | degrees at fire |
| WeapCount | gun exits, not fan |

## Ship draw scale

1:1 system pixels. CE UI scale does not scale world hulls.

## See also

- [GHIDRA-BIBLE.md](GHIDRA-BIBLE.md) — full engine bible  
- [engine-vs-ghidra.md](engine-vs-ghidra.md) — novengine gaps  
