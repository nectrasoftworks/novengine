# Game loop & per-frame sim (PE)

**Date:** 2026-07-29  
**Binary:** EV Nova CE r4 (`EV Nova.exe`)  
**Ghidra program:** `/EV Nova.exe-009211`  
**Confidence:** **A** (direct decomp + profile string labels)

This note corrects a prior mis-label: the string `"HandleShip"` is a **profiler
slot name**, not the only body of `FUN_00417600`. That function is the **main
game loop**. Real per-ship logic is elsewhere.

---

## Call graph (roots)

```
entry (0x008713e0)  … CRT / init …
        │
        ▼
  GameLoop                 FUN_00417600   (was misnamed HandleShip)
        │  while (!quit)
        ├─ profile start slot 0 ("game loop")
        ├─ FrameSimUpdate(1)   FUN_004186b0   // full sim when space UI active
        ├─ camera / scroll
        ├─ ProcessSpriteWorld / Animate / PostAnimate
        ├─ post-draw tasks
        └─ …
```

### Profiler infrastructure

| Addr | Name | Role |
|------|------|------|
| `0046fde0` | ProfileRegister | copy name into slot 0..0x3f |
| `0046fe20` | ProfileBegin | start timer for slot |
| `0046fe80` | ProfileEnd | accumulate ms into slot |
| `0046ff00` | ProfileWrite | dump `profile.txt` on loop exit |

### Profile slots (registered at GameLoop start)

| Slot | Label | Where timed | Primary callee(s) |
|------|-------|-------------|-------------------|
| 0 | `game loop` | outer while | whole frame |
| 1 | `pre draw tasks` | GameLoop | |
| 2 | `drawing` | GameLoop | |
| 3 | `post draw tasks` | GameLoop | |
| 4 | **`HandleShip`** | FrameSimUpdate | **`HandleShip` `00433050`** per active ship |
| 5 | **`HandleShipDisplay`** | FrameSimUpdate | **`00428340`** per ship |
| 6 | **`AI routines`** | FrameSimUpdate | prep + **`AI_Routines` `00401000`** |
| 7 | **`HandleShot`** | FrameSimUpdate | **`HandleShot` `00435830`** over shot pool |
| 8 | `misc handlers` | FrameSimUpdate | many small handlers |
| 9 | `collisions` | FrameSimUpdate | `004772d0` pairs + `00437e20` |
| 10 | **`player`** | FrameSimUpdate | **`UpdatePlayer` `0044aa70`**, display |
| 11 | `misc handlers2` | FrameSimUpdate | mission/world helpers |
| 12 | `DrawStatus` | FrameSimUpdate | `0045d030`, `0045d320` |
| 13 | `ProcessSpriteWorld` | GameLoop | `004781f0` |
| 14 | `AnimateSpriteWorld` | GameLoop | `00478480` |
| 15 | `PostAnimate` | GameLoop | `00439d40` |
| 0x14 (20) | **`calc AI odds`** | FrameSimUpdate | **`CalcAIOdds` `004133f0`** |

---

## FrameSimUpdate — `004186b0`

```c
void FrameSimUpdate(char full_ai);  // param_1
```

Order when `full_ai != 0` (normal space frame):

1. **player** (slot 10): `00469c90` clear flag → **`UpdatePlayer(player)`** → display helper  
2. **collisions** (slot 9): many `004772d0` sprite-layer pairs + `00437e20`  
3. **DrawStatus** (slot 12)  
4. **AI prep** (slot 6): clear per-ship AI flags at `ship+0xc0..0xc2`; build parent/target linkage  
5. **misc2** (slot 11): `00443760`, `004311f0`, `0042f1b0`, …  
6. **AI routines** (slot 6 again): for ship slots `1..0x3f`, if active & same system → **`AI_Routines(ship, 0)`**  
7. **calc AI odds** (slot 0x14): walk ships; when odds field `ship+0xc914` is “pending”, call **`CalcAIOdds(ship)`**  
8. **HandleShot** (slot 7): for `i in 0..0x7f`, shot base `DAT_005914b0 + i*0x48` → **`HandleShot`**  
9. **HandleShip** (slot 4) + **HandleShipDisplay** (slot 5): for slots `1..0x3f`  
10. **misc handlers** (slot 8): traffic, FX, etc.  
11. `0042f270(full_ai)` trailer  

Player ship is **slot 0** at `DAT_005912a0`. Other ships: `DAT_005912a0 + slot * 0xc948`.

---

## Runtime ship entity

| Item | Value | Confidence |
|------|-------|------------|
| Table base | `DAT_005912a0` | A |
| Stride | **`0xc948`** (51528) | A |
| Max slots | **`0x40`** (64) | A |
| Active flag | `ship + 0xb8` (char ≠ 0) | A |
| System id | `ship + 0x74` (i16) | A |
| Ship class idx | `ship + 0x76` (i16, 0..0x2ff) | A |
| Slot self-index | `ship + 0x86` (i16) | A |
| AI state | `ship + 0x88` (i16) | A (values 5/6 seen in disable/capture paths) |
| Government | `ship + 0x98` (i16) | A |
| Dude class | `ship + 0x78` (i16) | A |
| Parent escort | `ship + 0x9a` (i16) | A |
| Mission link | `ship + 0xc8d2` (i16) | A |
| Person class | `ship + 0xc8d0` (i16) | A |
| Target ship | `ship + 0x70` (i16) | A |
| Pos X/Y | `ship + 0x18` / `+0x1c` (float) | A |
| Vel X/Y | `ship + 0x20` / `+0x24` (float, **per-frame units**) | A |
| Heading | `ship + 0x44` (float degrees) | A |
| Desired heading | `ship + 0x68` (i16) | A |
| Fuel | `ship + 0x38` (float) | A (also drained in HandleShip afterburner path) |
| Cash (player) | `player + 0xa0` (i32) | A (bible) |

Ship **class** table remains `DAT_005912a4` stride **`0xabc`** (bible).

---

## HandleShip — `00433050` (real integrator home)

```c
void HandleShip(int ship);  // ship entity pointer
```

High-level steps (**A**):

1. Validate type / govt / dude / parent / mission index; kill entity on bad type.  
2. Tick weapon reload timers (`+0xf8` family, stride 200, up to 0x100 weapons).  
3. If disabled (`004687b0`): damp velocity by `DAT_00575448` (**0.995** double).  
4. Person / hail / capture branches (`+0xc8d0` person table `DAT_005912d4` stride `0x794`).  
5. Tractor / match-velocity to linked ship (`+0xc8dc`).  
6. Afterburner / fuel drains via helpers.  
7. If ship-class max speed & accel are both 0 → zero velocity; else:
   - **`GetMaxSpeed(ship)`** (`004642e0`)
   - optional `0043b020` (thrust/turn path when `0046df70` allows)
   - **Position integrate** (when `DAT_00596d3b == 0`):

```c
// frame scale DAT_00735448 (BSS float/double pair with DAT_0073544c)
ship->x += ship->vx * frame_scale;
ship->y += ship->vy * frame_scale;
```

8. Afterburn residual `+0xc` path, turn-to-desired-heading, weapon fire helpers, etc. (large tail — still being walked).

**§17 locator #1 (named integrator):** closed for **position step** — it lives **inside HandleShip**. Thrust application that **writes** `+0x20/+0x24` continues through helpers called from HandleShip / UpdatePlayer (next note).

### GetMaxSpeed — `004642e0`

Returns effective max speed (float10):

- Base: ship class runtime `+0x40` (loaded as Speed/100).  
- Player (slot 0): can add outfit mod type **8** speed boosts from inventory table.  
- NPCs: `* ship+0x40` scale; × govt factor; optional escort scale.  
- Clamped ≥ 0.

---

## UpdatePlayer — `0044aa70`

Huge function (player input, death, hyper, land handoff, weapon fire, …).  
Called only for **slot 0**. Contains its own position integrate for some modes
and calls `FUN_0044b120` → **`TryLandOrDock`**.

Export: `docs/re/decomp/0044aa70_UpdatePlayer.c` (reference only).

---

## AI_Routines — `00401000`

```c
void AI_Routines(int ship, char param_2);
```

- Special type `0x2ff`: decay `+0x4c`, deactivate.  
- Mission-linked ships adjust AI state `+0x88` (e.g. 6).  
- When approach `+0x4c <= 0`: `00411d00` (state machine entry).  
- Disabled ships force shields-related field.  
- Branches on AI flags `+0xc2` → `00413990`.  

Full state table still **sketch** — continue walking `00411d00` / fire helpers.

---

## CalcAIOdds — `004133f0`

```c
float CalcAIOdds(int ship);
```

Builds a combat-strength / odds score:

- Uses ship-class field at class `+0xc` (strength-ish).  
- Calls `0040faa0(ship, player)` (can-see / range gate).  
- Walks other ships: if not disabled and govt hostile (`0046bc90` / `0046bdf0`), accumulate strength.  
- Writes result into odds field used by FrameSimUpdate (`+0xc914` walk).

---

## HandleShot — `00435830`

```c
void HandleShot(int *shot);  // shot record at DAT_005914b0 + i*0x48
```

| Shot table | |
|------------|--|
| Base | `DAT_005914b0` |
| Stride | **`0x48`** (72) |
| Count | **`0x80`** (128) |
| Weap table | `DAT_005912b4`, stride **200** |

Steps projectiles, system match vs player `+0x74`, hit tests vs ships (ABS dx/dy vs weap radius), damage application helpers (`00420d30`, `00421500`, …).

**§17 locator #3 (projectile step+hit):** entry named — **`HandleShot`**.

---

## Frame scale

`DAT_00735448` / `DAT_0073544c` live in **.bss** (not in file image).  
Used as `frame_scale` multiplier on vel→pos and many drains.  
At design 30 Hz with fixed step this is typically **1.0**; variable timing may differ. Treat as **per-frame unit** consistent with Speed/100 and Accel/10000 load formulas.

Disabled-ship velocity damp constant: **`DAT_00575448` = 0.995** (double, on disk).

---

## Implementation map (novengine)

| PE | novengine | Status |
|----|-----------|--------|
| GameLoop structure | `main.c` event/sim loop | Close (no profiler) |
| FrameSimUpdate order | traffic + combat + phys | Partial |
| HandleShip pos integrate | `nov_body_step` / phys | Close |
| GetMaxSpeed + outfits | `nov_port_rebuild_ship` | Close |
| UpdatePlayer | input + land + fire in main/port | Partial |
| AI_Routines | `nov_npc_ai_think` | Close MVP |
| CalcAIOdds | courage flee only | Partial / RE-first depth |
| HandleShot | `nov_combat_step` | Close |

---

## Next functions to document (priority)

1. Thrust writer that mutates `+0x20/+0x24` (called from HandleShip / UpdatePlayer — candidates `0043b020`, turn helpers, input path).  
2. `00411d00` AI state machine.  
3. Damage apply from HandleShot (`00420d30` family).  
4. Control-bit VM (still open address).  
5. Continue raw→doc for existing port/mission exports.

---

## Decomp exports (reference only)

| File | Function |
|------|----------|
| `docs/re/decomp/00417600_GameLoop.c` | GameLoop |
| `docs/re/decomp/00433050_FUN_00433050.c` | HandleShip |
| `docs/re/decomp/0044aa70_UpdatePlayer.c` | UpdatePlayer |
| `docs/re/decomp/00401000_FUN_00401000.c` | AI_Routines |
| `docs/re/decomp/00435830_FUN_00435830.c` | HandleShot |
| `docs/re/decomp/004133f0_FUN_004133f0.c` | CalcAIOdds |
| `docs/re/decomp/004642e0_GetMaxSpeed.c` | GetMaxSpeed |
