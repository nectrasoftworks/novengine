# EV Nova CE — Engine Bible (from Ghidra)

**Subject:** Windows Community Edition r4 — `EV Nova.exe` (PE32)  
**Ghidra project:** `ghidra/EVNova`  
**Image base:** `0x00400000`  
**Functions (auto-analysis):** ~3660  
**Last bulk export:** 2026-07-28 (headless)

This document is a **runtime / engine** reference reconstructed from reverse
engineering. It is **not** a dump of decompiled source. Control flow is
described in plain language; constants and layouts are those observed in the
binary.

### Authority stack

| Priority | Source | Use for |
|----------|--------|---------|
| 1 | This bible + headless decomp notes under `docs/re/decomp/` | Behaviour, runtime layouts, gates, load formulas |
| 2 | On-disk Ambrosia *Nova Bible* / EVNEW field lists | Resource blob field *names* and scenario intent |
| 3 | Playtesting against CE with owned data | UX polish only |

Where PE load math disagrees with older community notes, **PE wins** (e.g. Accel
scale — §5.2).

### Legal

- Interoperability and clean-room reimplementation only.
- Decompiled C under `docs/re/decomp/` is **reference material** — do not paste
  into a reimplementation.
- Game data remains copyright of Ambrosia / ATMOS / rights holders.

### Related docs

| Doc | Role |
|-----|------|
| [ghidra.md](ghidra.md) | Project open / headless how-to |
| [RE-PROCESS.md](RE-PROCESS.md) | Fresh-start RE methodology |
| [FUNCTION-CENSUS.md](FUNCTION-CENSUS.md) | Function inventory + status |
| [functions/GAME-LOOP.md](functions/GAME-LOOP.md) | Game loop / frame sim map |
| [physics-and-landing.md](physics-and-landing.md) | Short physics cheat sheet |
| [engine-vs-ghidra.md](engine-vs-ghidra.md) | novengine implementation scorecard |
| [../formats/rez.md](../formats/rez.md) | BRGR + resource.map on disk |
| [../formats/rle.md](../formats/rle.md) | rleD / rle8 sprite stream |
| Ambrosia *Nova Bible.txt* | Resource field encyclopaedia |

---

## 1. Methodology

### 1.1 Tools

```sh
# CodeBrowser closed — no ghidra/EVNova.lock
./tools/ghidra/run_export_anchors.sh
./tools/ghidra/run_export_anchors.sh 00462410 00462390 0046e910 0046e950
```

| Piece | Location |
|-------|----------|
| Wrapper | `tools/ghidra/run_export_anchors.sh` |
| Script | `tools/ghidra/ExportAnchors.java` |
| Output | `docs/re/decomp/` |

Flags: `-readOnly -noanalysis -process "EV Nova.exe"`.

### 1.2 Naming

| Style | Meaning |
|-------|---------|
| `FUN_xxxxxxxx` | Ghidra default name |
| *SuggestedName* | Working name |
| `DAT_xxxxxxxx` | Global / static |
| `+0xNN` | Byte offset into a runtime object |

### 1.3 Confidence

| Tag | Meaning |
|-----|---------|
| **A** | Direct decompile + constants read from image |
| **B** | Clear decompile, secondary site |
| **Disk** | On-disk resource layout (Bible/EVNEW/parse) |

---

## 2. Process overview

```
┌─────────────┐     BRGR .rez      ┌──────────────────┐
│ Nova Files/ │ ─────────────────► │ resource.map     │
│ Plug-ins/   │    (LE container)  │ (BE type catalog)│
└─────────────┘                    └────────┬─────────┘
                                            │ type+id → blob
                                            ▼
                                   ┌──────────────────┐
                                   │ Typed resources  │
                                   └────────┬─────────┘
                                            │ load → runtime tables
                                            ▼
┌──────────────┐   ~30 Hz frame    ┌──────────────────┐
│ Input / UI   │ ◄───────────────► │ Sim state        │
└──────────────┘                   │ player, ships,   │
                                   │ spobs, outfits   │
                                   └──────────────────┘
```

---

## 3. Global tables (runtime) **A**

| Symbol | Role |
|--------|------|
| `DAT_005912a0` | **Player** object |
| `DAT_005912a4` | **Ship class** table base (loaded hull defs) |
| `DAT_005912a8` | **Stellar (spob)** table base |
| `DAT_005912ac` | Current land-target spob record pointer |
| `DAT_005912c8` | **Outfit** runtime table base |
| `DAT_00596300` | Sprite/type table used by stellar size lookup |
| `DAT_00597a0e` | Land approach **timer** (word) |
| `DAT_00597a10` | Land approach **spob index** |
| `DAT_00575640` | double **0.75** — land \|v\| cap per axis per frame |
| `DAT_005756a0` | double **1.75** — land radius scale |
| `DAT_00575e48` | double **100** — Speed divisor |
| `DAT_00575e58` | double **0.1** — Maneuver × per-frame degrees |
| `DAT_00575e68` | double **10000** — Accel divisor |
| `DAT_00575e80` | double **0.25** — hull trade-in fraction |
| `DAT_00575e88` | double **0.5** — outfit contribution to trade-in |
| `DAT_00575940` | double **0.5** — outfit sell refund fraction (common path) |
| `DAT_00575738` | double **0.01** — mass-proportional outfit mass scale |

### Table strides **A**

| Table | Base | Stride | Notes |
|-------|------|--------|-------|
| Stellar | `DAT_005912a8` | **`0x498`** (1176) | Expanded vs on-disk spöb |
| Ship class | `DAT_005912a4` | **`0xabc`** (2748) | One slot per class instance |
| Outfit | `DAT_005912c8` | **`0x37c`** (892) | One slot per outfit type |

---

## 4. Player object (`DAT_005912a0`) **A**

| Offset | Type | Meaning |
|--------|------|---------|
| +0x18 | float | Position X (system pixels) |
| +0x1c | float | Position Y |
| +0x20 | float | Velocity X (**per frame**) |
| +0x24 | float | Velocity Y (**per frame**) |
| +0x38 | float | Fuel (printed as `%0.2f`) |
| +0x4c | float | Approach scalar (land state) |
| +0x6c | i16 | Targeted spob **index** |
| +0x72 | i16 | Related to equipped outfit link (sell path) |
| +0x74 | i16 | Compared to spob field +0x14 in size helper |
| +0x76 | i16 | Index into ship-class table (`× 0xabc`) |
| +0xa0 | i32 | **Credits (cash)** |

### Coordinate system **A** / **Disk**

- 2D system space; spob disk x/y are i16 relative to system centre.
- Land uses runtime spob `+4` / `+6` vs player `+0x18` / `+0x1c`.
- Sprite frame 0 = nose up (−Y); index increases clockwise.
- World ships draw **1:1** pixels; CE `ui_scale` is UI-only.

---

## 5. Simulation tick & motion units

### 5.1 Frame rate **A**

Design rate **~30 Hz** (Bible recharge wording + unit consistency).

### 5.2 Ship class load → per-frame floats **A**

When a `shïp` blob is loaded into `DAT_005912a4 + slot` (`FUN_004bd3c0`
ship-init path):

| Disk `shïp` field | Disk off | Runtime | Formula |
|-------------------|----------|---------|---------|
| Accel | +4 | float `+0x3c` | `Accel / 10000` **per frame²** |
| Speed | +6 | float `+0x40` | `Speed / 100` **per frame** |
| Maneuver | +8 | float `+0x38` | `Maneuver × 0.1` **° per frame** |
| Cost | +0x30 (i32) | i32 `+0x58` | as stored |
| (see also) | +0x3e | i16 `+0x9ee` | scales some outfit costs/mass |

**Continuous equivalents @ 30 Hz:**

| Quantity | Continuous |
|----------|------------|
| Max speed | `(Speed/100)×30` px/s |
| Accel | `(Accel/10000)×900` px/s² |
| Turn | `Maneuver×3` °/s |

Example Maneuver 10 → 1.0 °/frame → **30 °/s**.  
Example Speed 300 → 3.0 /frame → **90 px/s**.  
Example Accel 300 → 0.03 /frame² → **27 px/s²** continuous  
(time-to-max ≈ v/a ≈ 3.3 s — slower than a mistaken Accel/1000 model).

### 5.3 Integrator address

**Position integrate (vel → pos)** is inside **`HandleShip` `00433050`** (**A**,
2026-07-29):

```c
// when DAT_00596d3b == 0 (sim not frozen)
ship->x += ship->vx * frame_scale;  // +0x18, +0x20, DAT_00735448
ship->y += ship->vy * frame_scale;  // +0x1c, +0x24
```

Ship table: `DAT_005912a0 + slot * 0xc948`, slots `0..0x3f` (player = 0).

**Thrust that writes +0x20/+0x24** is applied via helpers from `HandleShip` /
`UpdatePlayer` (`0044aa70`); pin exact writer next. Units above remain
authoritative.

**`FUN_00417600` is `GameLoop`**, not HandleShip. The string `"HandleShip"` is a
profiler **slot name** for the real `00433050` path. See
[functions/GAME-LOOP.md](functions/GAME-LOOP.md).

---

## 6. Stellar (spob) runtime record

`record = DAT_005912a8 + index * 0x498`

### 6.1 Fields **A**

| Off | Type | Meaning |
|-----|------|---------|
| +0x04 | i16 | System X |
| +0x06 | i16 | System Y |
| +0x0e | i16 | Graphics / type index (0..255) for sprite table |
| +0x14 | i16 | Compared to player +0x74 in size helper |
| +0x30 | u32 | flags1 |
| +0x34 | u16 | flags2 |
| +0x48 | … | Name (C string region) |
| +0x50 | through *ptr* | Non-zero → has sprite size path |

### 6.2 flags1 **A** (Bible-aligned)

| Mask | Meaning | Land behaviour |
|------|---------|----------------|
| `0x00000001` | Can land | Required |
| `0x00000010` | Station | Message variant (`DAT_007cab28`) |
| `0x00000020` | Uninhabited | Reject / special message; timer set |

### 6.3 flags2 **A**

| Mask | Meaning | Land behaviour |
|------|---------|----------------|
| `0x1000` | Hypergate | Special branch (not normal port) |
| `0x2000` | Wormhole | Special branch |
| `0x3000` | either | Combined tests |

### 6.4 Land radius R **A** (complete)

```
// FUN_00462410(spob_index) → size
if invalid / missing sprite:
    size = 0x96          // 150  (warning logged)
else:
    size = FUN_00462390(sprite_obj)
    // FUN_00462390:
    //   if no usable frame: return 0x20 (32)
    //   else return (i16)(obj+0x20) - (i16)(obj+0x1c)   // bound width

// In TryLandOrDock:
if (sprite_size_field == 0)
    R = 0x4B             // 75
else
    R = round(size * 1.75)   // DAT_005756a0
```

So with art, **R ≈ sprite_width × 1.75** (width from sprite bounds).  
Fallback width 32 → R ≈ 56, but only when size field non-zero and helper runs;
pure zero size field → **R = 75**.

Geometry:

```
in_range ⇔ |round(px−sx)| < R  ∧  |round(py−sy)| < R
```

---

## 7. Landing & docking — `FUN_00457580` (*TryLandOrDock*) **A**

| Entry | `00457580` |
| String | `"landing on spob "` |
| Export | `00457580_TryLandOrDock.c` |

### 7.1 Velocity gate

```
|vx| ≤ 0.75 ∧ |vy| ≤ 0.75     // per frame, DAT_00575640
```

Continuous: **22.5 px/s per axis**.

### 7.2 Approach state

| Symbol | Role |
|--------|------|
| `DAT_00597a10` | Spob index under approach |
| `DAT_00597a0e` | Timer; compared to **`0x2ee` (750)** |
| UI box | `0xFA` (250) half-extent in messaging helper |

Uninhabited path forces timer to `0x2ee` and shows a message instead of landing.

### 7.3 Commit

On success: log name, set `DAT_005912ac`, then post-land logic (defense, UI,
hypergate/wormhole branches on flags2).

### 7.4 Hypergate / wormhole

Land path tests flags2 `0x1000` / `0x2000` before treating the body as a normal
planet/station. String present in binary:  
`"travelled through hypergate to system "` — hypergate **completion** logging
(full destination picker not expanded in this doc revision).

---

## 8. Game loop & ship tick **A** (2026-07-29 correction)

| Address | Name | Role |
|---------|------|------|
| `00417600` | **GameLoop** | Main `while` + profile slots |
| `004186b0` | **FrameSimUpdate** | Per-frame sim order |
| `00433050` | **HandleShip** | Per-ship tick + **position integrate** |
| `00428340` | HandleShipDisplay | Display path (slot 5) |
| `0044aa70` | **UpdatePlayer** | Player input / special (slot 10) |
| `00401000` | **AI_Routines** | NPC AI (slot 6) |
| `00435830` | **HandleShot** | Projectiles (slot 7) |
| `004133f0` | **CalcAIOdds** | Odds (slot 0x14) |
| `004642e0` | **GetMaxSpeed** | Effective max speed |

Full write-up: [functions/GAME-LOOP.md](functions/GAME-LOOP.md).  
Process / census: [RE-PROCESS.md](RE-PROCESS.md), [FUNCTION-CENSUS.md](FUNCTION-CENSUS.md).

---

## 9. Resource pipeline **A**

### 9.1 BRGR

See [formats/rez.md](../formats/rez.md). LE container, named `"resource.map"`.

### 9.2 `FUN_004ce4d0` (*LoadResourceMap*)

- BE swaps on all multi-byte map fields  
- Disk entry **`0x10A`** → runtime **`0x110`**  
- u16 id byte-swapped; name from +10  

---

## 10. Graphics linkage **Disk** + **A** (spin bases used in engine data)

| Link | Rule |
|------|------|
| Ship body | `shän.BaseImageID` → rleD/rle8 |
| Engine glow | `shän.GlowImageID` |
| Planet | `spöb` type N → spin **1000+N** → rleD |
| Weapon bolt | `wëap` graphic N → spin **3000+N** → rleD |
| Nebula art | PICT `9500+(nebu−128)×7+scale` |
| Landscape | `CustPicID` ≥ 128 → PICT |
| Land size | sprite bound width (§6.4) |

rle: [formats/rle.md](../formats/rle.md).  
PICT nebulae: DirectBitsRect `0x009A`, packType 3 = PackBits on **16-bit words**.

---

## 11. Weapons & combat **A** (resources) + design rules

### 11.1 Disk fields (Bible names; blob layout as in CE)

| Field | Use |
|-------|-----|
| Graphic N | spin 3000+N |
| Speed | shot speed (same family as ship Speed/100 per frame) |
| Count | lifetime frames |
| Reload | frames between volleys |
| Inaccuracy | degrees random yaw **at fire** |
| WeapCount | number of **gun exits** |
| MassDmg / EnergyDmg | armor / shields |
| Impact | knockback |
| ExplodType | hit FX |

### 11.2 Gun exits

`shän` GunPosX/Y: nose-up, +Y screen-down; rotate by heading.

### 11.3 Damage application (design rule, Bible)

Energy damage applies to **shields** first; mass damage to **armor**.  
(Hit-test function address not catalogued; rule is authoritative for reimpl.)

---

## 12. Fuel, outfit, shipyard **A** (complete formulas)

### 12.1 Fuel

| | |
|--|--|
| Storage | float @ player `+0x38` |
| Design unit | 100 ≈ 1 hyper jump (Bible) |
| Debug | `"Fuel: %0.2f"` in `FUN_004ca2c0` |

### 12.2 Credits

| | |
|--|--|
| Storage | i32 @ player `+0xa0` |
| On buy | `cash -= outfit_price` |
| On sell | `cash += refund` (see below) |
| Clamp | if cash &lt; 0 → 0 + warning |

### 12.3 Outfit runtime record (`DAT_005912c8 + id×0x37c`)

| Off | Meaning |
|-----|---------|
| +0x00 | short id-ish / availability count field used in mass helper |
| +0x02 | **Mass** (i16) |
| +0x04 | ModType family (1 = weapon path in sell scan) |
| +0x0c | Related weap/class link |
| +0x14 | Max stack (i16) |
| +0x16 | **Flags** (see below) |
| +0x24 | **Base cost** (i32) used by `FUN_0046e910` |
| +0x2a | Name region (log strings) |
| +0x169 | OnPurchase control blob / string |
| +0x268 | OnSell side |
| +0x378 | char; if non-zero, outfit **excluded** from trade-in value sum |

### 12.4 Outfit flags at +0x16 **A**

| Mask | Effect |
|------|--------|
| `0x0001` | Counts as **gun** toward MaxGun |
| `0x0002` | Counts as **turret** toward MaxTur |
| `0x0008` | Affects sell-UI enable bit |
| `0x0200` | **Cost × ship field +0x9ee** (min cost = base) — `FUN_0046e910` |
| `0x0400` | **Mass × ship+0x9ee × 0.01** (min mass = base) — `FUN_0046e950` |
| `0x0800` | Multi-buy / quantity path in outfit dialog |

### 12.5 Price helpers **A**

```
// FUN_0046e910(outf, ship_class)
price = outf.cost                    // +0x24
if (outf.flags & 0x200) and ship[+0x9ee] > 0:
    price = max(price, price * ship[+0x9ee])

// FUN_0046e950(outf, ship_class)  — mass
mass = outf.mass                     // +0x02
if (outf.flags & 0x400):
    mass = max(mass, round(mass * ship[+0x9ee] * 0.01))
```

### 12.6 Purchase (`FUN_0048ea70`) **A**

1. Resolve unit price via `FUN_0046e910`.  
2. Optionally limit quantity by cash: `cash / price`.  
3. Respect max stack and current owned counts.  
4. For each unit: `cash -= price`; log `"purchasing outfit"`; run OnPurchase.  
5. Refresh port UI / mass totals (`FUN_00463260`).

### 12.7 Sale **A**

1. Price via `FUN_0046e910`.  
2. Common refund path: `refund = round(price * 0.5)` (`DAT_00575940`).  
3. `cash += refund`; log `"selling outfit"`; OnSell side effects.

### 12.8 Ship trade-in value **A** (complete)

Computed while validating / loading a ship class (`FUN_004bd3c0`):

```
// Hull share
trade = round(ship.cost * 0.25)          // DAT_00575e80

// Plus non-flagged outfits mounted on that hull definition path:
for each outfit instance contributing to the ship:
    if outfit[+0x378] == 0:              // included in trade-in
        unit = FUN_0046e910(outfit, ship)
        trade += round(unit * count * 0.5)   // DAT_00575e88

// Warning if trade > ship.cost (and ship is marked purchasable +0xa28 ≠ 0):
//   ") has a trade-in value of " trade " but costs only " ship.cost
```

**Net purchase price** of a new hull (Bible + this math):

```
net = max(0, new_ship.cost − trade_in(current))
```

Bible’s “25% of ship and upgrades” matches **25% hull + 50% of contributing
outfit prices** (not 25% of outfit list prices).

### 12.9 Shipyard load constants for motion (recap)

Same function loads Accel/Speed/Maneuver floats (§5.2) and Cost at `+0x58`.

---

## 13. Hyperspace **A** (engine facts)

| Fact | Detail |
|------|--------|
| Fuel unit | 100 ≈ 1 jump (Bible); float at player +0x38 |
| System links | On-disk `sÿst` hyperlink[16] system IDs |
| Hypergate | spob flags2 `0x1000`; special land branch |
| Wormhole | flags2 `0x2000`; special land branch |
| Log chrome | `"travelled through hypergate to system "` |
| Jump chrome | `"JumpIn"` string present |
| Afterburner chrome | `"VeerOff"` / `"AfterBurn"` labels |

Duration-in-days, animation timeline, and arrival placement function are
**outside** the land routine; they are separate systems. Everything needed to
**gate** hypergate/wormhole vs normal land is specified in §6–§7.

---

## 14. Function catalog

| Address | Working name | Role |
|---------|--------------|------|
| `00457580` | *TryLandOrDock* | Land / dock |
| `00417600` | *GameLoop* | Main game loop (not ship display) |
| `004186b0` | *FrameSimUpdate* | Per-frame sim |
| `00433050` | *HandleShip* | Ship tick + integrate |
| `0044aa70` | *UpdatePlayer* | Player frame |
| `00401000` | *AI_Routines* | NPC AI |
| `00435830` | *HandleShot* | Projectiles |
| `004133f0` | *CalcAIOdds* | AI odds |
| `004642e0` | *GetMaxSpeed* | Max speed helper |
| `004ce4d0` | *LoadResourceMap* | resource.map |
| `00462410` | *GetStellarSpriteSize* | Land size helper |
| `00462390` | *SpriteBoundWidth* | width = right−left |
| `0048ea70` | *OutfitShopDialog* | Buy/sell outfits |
| `0046e910` | *OutfitPrice* | Cost with mass-flag scale |
| `0046e950` | *OutfitMass* | Mass with proportional flag |
| `004bd3c0` | *ShipEconomyLoad* | Load ship class, trade-in, warnings |
| `004ca2c0` | *DebugDumpFuel* | Includes fuel print |

---

## 15. Constants cheat sheet

| Constant | Value | Meaning |
|----------|-------|---------|
| Sim rate | ~30 Hz | Design frame rate |
| Speed scale | /100 | per-frame max speed |
| Accel scale | /10000 | per-frame accel |
| Turn scale | ×0.1 °/frame | = ×3 °/s |
| Land \|v\| | 0.75 /frame/axis | |
| Land \|v\| cont. | 22.5 px/s/axis | |
| Land R default | 75 | no sprite size field |
| Land R scale | ×1.75 | of sprite bound width |
| Size fallback | 32 or 150 | helper defaults |
| Near UI | 250 | approach messaging |
| Approach cmp | 750 | timer |
| Spob stride | 0x498 | |
| Ship class stride | 0xabc | |
| Outfit stride | 0x37c | |
| Hull trade-in | 25% of cost | |
| Outfit→trade-in | 50% of unit price × count | |
| Outfit sell | 50% of unit price (common) | |
| Fuel / jump | 100 | |
| Stellar spin base | 1000 | |
| Weapon spin base | 3000 | |

---

## 16. String anchor table

| String | Data VA | Function |
|--------|---------|----------|
| `landing on spob ` | `0056c68c` | `FUN_00457580` |
| `HandleShip` | `0056b754` | `FUN_00417600` |
| `HandleShipDisplay` | `0056b760` | `FUN_00417600` |
| `resource.map` | `0056f0e1` | `FUN_004ce4d0` |
| `purchasing outfit` | `0056d0dc` | `FUN_0048ea70` |
| `selling outfit` | `0056d118` | `FUN_0048ea70` |
| `has a trade-in value of ` | `0056e195` | `FUN_004bd3c0` |
| `Fuel:              %0.2f` | `0056e625` | `FUN_004ca2c0` |
| `warning: tried to get size of nonexistent sprite for stellar ` | (size helper) | `FUN_00462410` |
| `JumpIn` | `0056b051` | chrome |
| `VeerOff` / `AfterBurn` | `0056b15d` | chrome |
| `travelled through hypergate to system ` | file search | hypergate log |

---

## 17. Still-open PE addresses (not incomplete specs)

These are **locator** tasks only; many **rules** above are already implementable:

1. ~~Name the per-frame ship integrator~~ → **pos integrate in HandleShip `00433050`**; still pin **thrust writer** for +0x20/+0x24.  
2. Map hypergate **destination selection** UI function.  
3. ~~Map projectile step + hit~~ → **`HandleShot` `00435830`** (detail remaining).  
4. Decode control-bit expression VM (Availability / OnPurchase text) — **address**.

---

## 18. Export & maintenance

```sh
./tools/ghidra/run_export_anchors.sh
./tools/ghidra/run_export_anchors.sh 00462410 00462390 0046e910 0046e950 0048ea70 004bd3c0
```

Update this bible when a new **A**-grade formula or offset is proven.

---

## 19. Changelog

| Date | Change |
|------|--------|
| 2026-07-28 | Initial bible |
| 2026-07-29 | **Game loop map:** GameLoop/FrameSim/HandleShip/UpdatePlayer/AI/HandleShot; ship stride 0xc948; pos integrate; §17 #1/#3 |
| 2026-07-28 | **Full pass:** land size (`00462410`/`00462390`), Accel/Speed/Turn load scales, outfit price/mass/buy/sell, trade-in 25%+50%, cash @+0xa0, table strides; removed partial sections |

---

*End of EV Nova CE Engine Bible (Ghidra).*
