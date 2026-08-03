# Star map + hyperspace destination selection — PE reverse

**Date:** 2026-07-30 · **Binary:** `EV Nova.exe` (Ghidra project `session`,
`/EV Nova.exe-009211`)
**Confidence:** **A** for the dialog/DITL layout, the coordinate transform, the
zoom ladder, the draw order, the visibility rules and the selection semantics
(decompiler + objdump + real DITL/DLOG/STR#/PICT reads, cross-checked against
the Bible). **B** where marked. **C / unverified** is called out inline.

> **Correction to `docs/re/spaceport.md`.** That file labels `00499c10` as
> "Map (DLOG 2000)" and `004a3aa0` as "Player Info (DLOG 1017)". **They are
> swapped.** `00499c10` pushes `0x3f9` = **1017** (`00499ca6`) and
> `004a3aa0` pushes `0x7d0` = **2000** (`004a3acf`). The map is `004a3aa0`.

---

## 0. PE anchors

| Address | Working name | Role |
|---------|--------------|------|
| `004a3aa0` | **MapDialog** | the whole map screen: `FUN_004cf760(2000, MapDraw, MapFilter)` + event loop |
| `004a51f0` | **MapDraw** | full redraw: nebulae → links/dots/names → info panels |
| `004a74f0` | **MapFilter** | dialog filter: keys, mouse-down → DITL item code (no Ghidra symbol; objdump only) |
| `004a8100` | **MapDrawSpace** | route lines, hyperlink lines, system dots, current-system marker, mission markers, system names |
| `0049f1f0` | **MapButtonsDraw(hilite)** | draws the 6 buttons from the STR# 150 cache |
| `0049eef0` | MapButtonsHitTest | point → 0..5 (button ordinal), −1 = miss |
| `004aab30` | **SystemFinder** | DLOG/DITL **3005**, prefix search over known systems |
| `004aa980` | MapCollectMissionSystems | fills `DAT_007dcf48[32]` from the 16 active mïsn slots |
| `004a7e80` | RouteCompact | drops leading `-1`s from the route array |
| `004a8080` | RouteToNavTarget | on close: route hop 1 → nav mode 3 + link index |
| `004a9d10` | BordersRestart | `FUN_00872410(0,0,0xff,0xff,rect)` — kick off border raster |
| `004aa620` | BordersBlit | paints the border cell grid into the map rect |
| `00466260` | **SystemDotColor(sys, RGBColor\*)** | the dot colour rule |
| `0046b920` | **SystResolve(sys)** | duplicate-group → the currently *visible* member, else −1 |
| `0046b9b0` | SystGroupLeader(sys) | `syst+0xba` if set, else self |
| `00432470` | RebuildSystemState | recomputes `+0x1ec` ("known") for every sÿst; also `00467970` |
| `00456480` | **HypergateUse** | opens the map in *hypergate-destination* mode and performs the gate jump |
| `0045e400` | **NavStatusBox** | the HUD's nav readout — the small "destination" box (§9) |
| `004ad960` | LoadUISprites | loads **cicn 15000 / 15001** → `DAT_007dc3b0` / `DAT_007dc3b4` (mission markers) |

Callers of `MapDialog` (`list_xrefs 0x004a3aa0`): `0044b120` (flight key
handler), `00446150`, `00442510`, `00456480` (hypergate), `00491f30`
(spaceport), `0043c470`, `0047c8e0`, `0048c730`, `0048ea70`, `00492f30`,
`004956a0`, `004982a0`. Several of those set `DAT_007354a6` first — see §8.

---

## 1. The screen: it *is* a dialog, DLOG/DITL **2000** "Map"

`004a3aa0` → `FUN_004cf760(2000, FUN_004a51f0, &LAB_004a74f0)` — exactly the
`spaceport.md` pattern.

**DLOG 2000** (24 bytes, `ff6a 0003 016b 025c 0002 …0007d0 0000 a80a`):
bounds `t=-150 l=3 b=363 r=604` ⇒ window **601 × 513**, procID 2, DITL 2000.
(The negative top is meaningless; `004cf760` re-centres.)

**DITL 2000** — 10 items, **all `userItem`** (type 0), all drawn by the PE.
Two of them sit outside the 601×513 window and are pure event pseudo-items,
same trick as DITL 1000.

| # | l, t, r, b | w × h | Purpose | Label (STR# 150) |
|--:|------------|-------|---------|------------------|
| 1 | 483, 483, 582, 508 | 99 × 25 | **Done** — closes | 5 `Done` |
| 2 | 8, 436, 594, 478 | 586 × 42 | **bottom info bar** (Ports / Hazards / date) | — |
| 3 | **9, 8, 467, 428** | **458 × 420** | **map canvas** | — |
| 4 | 408, 483, 433, 508 | 25 × 25 | **zoom out** (`scale ×= 4/3`) | 17 `-` |
| 5 | 438, 483, 463, 508 | 25 × 25 | **zoom in** (`scale ×= 3/4`) | 18 `+` |
| 6 | 474, 8, 594, 437 | 120 × 429 | **right info panel** (system detail) | — |
| 7 | 518, 537, 550, 569 | 32 × 32 (off-window, disabled) | pseudo: `DAT_005979a0 = 0; FUN_0046ba10()` (flush event queue) | — |
| 8 | 155, 483, 275, 508 | 120 × 25 | **Clear Route** | 49 `Clear Route` |
| 9 | 11, 483, 141, 508 | 130 × 25 | **Show / Hide Borders** (toggles `DAT_005914df`) | 56 `Show Borders` / 57 `Hide Borders` |
| 10 | 288, 483, 387, 508 | 99 × 25 | **Find** → System Finder | 60 `Find` |

Bottom button row, left→right on screen: **Show/Hide Borders · Clear Route ·
Find · − · + · Done**.

`0049f1f0` draws items **1, 4, 5, 8, 9, 10** (in that order — the button
ordinal used by the hit test) with the STR# 150 cache at `DAT_007d83aa`
(0x100 stride, STR# index = stored value + 1), enable flags:

| ordinal | DITL | enabled when |
|--------:|-----:|--------------|
| 0 | 1 | always |
| 1 | 4 | `DAT_007dc743` = `scale < 2.0` |
| 2 | 5 | `DAT_007dc742` = `scale > 0.5` |
| 3 | 8 | `DAT_007dc744` = a route exists (`DAT_00735404[1..31]` has a non-`-1`) |
| 4 | 9 | always |
| 5 | 10 | always |

**Chrome:** `DAT_007dc73c = FUN_004b9050(0x213d)` = **PICT 8509**, blitted over
the whole dialog port before anything else (`004a5232` in `MapDraw`, also on
route add). PICT 8509 exists in `Nova Files` (verified with `nov-list`).

No other PICT is loaded by the map. (`FUN_00499c10`'s `PICT 8518/8519/8520`
belong to *Player Info*, not the map.)

---

## 2. Coordinate transform — the one constant that matters

Everywhere (`004a3aa0` hit test, `004a51f0`, `004a8100`) the same expression:

```
cx = mapRect.left + ((mapRect.right  - mapRect.left) + 1) >> 1     /* = 9  + 229 = 238 */
cy = mapRect.top  + ((mapRect.bottom - mapRect.top ) + 1) >> 1     /* = 8  + 210 = 218 */

screen_x = round( cx + (syst.x - panX) / SCALE )
screen_y = round( cy + (syst.y - panY) / SCALE )
```

* `syst.x` = `sÿst+0x00` (i16), `syst.y` = `sÿst+0x02` (i16) — raw galaxy
  coordinates, stride `0x1fc` from `DAT_005912b0`.
* `panX` = `DAT_005997b4` (i16), `panY` = `DAT_005997b6` (i16) — the map-space
  point pinned to the centre of the canvas.
* `SCALE` = `_DAT_005759d8` — a **double divisor**, *not* a multiplier.
  Bigger = zoomed **out**. `1.0` ⇒ 1 galaxy unit = 1 pixel.
* All rounds are x87 half-even (`ROUND` + the sign fix-up the decompiler emits).

There is **no** fit-to-bounds / min-max normalisation anywhere. The map is a
fixed 1 : `SCALE` window onto galaxy space, panned by `(panX, panY)`.

### Zoom ladder (`004a3aa0` items 4/5, gates in `004a74f0` at `004a74f1`)

| Constant | Value | Meaning |
|----------|-------|---------|
| `_DAT_005759d8` | **0.5625** (initial, `.data`) | current `SCALE` |
| `_DAT_005759e8` | 0.0 | sanity floor: `if (SCALE <= 0) SCALE = 1.0` |
| `_DAT_005759f0` | 4/3 | item 4 multiplier (zoom **out**) |
| `_DAT_005759f8` | 0.75 | item 5 multiplier (zoom **in**) |
| `_DAT_00575a00` | **0.5** | zoom-in gate + "big dots" threshold |
| `_DAT_00575a08` | **2.0** | zoom-out gate |
| `_DAT_00575a10` | **1.1** | name-shrink / name-hide threshold |
| `_DAT_00575a18` | 4.0 | system-name Y offset from the dot |
| `_DAT_00575a20` | 7.0 | system-name X offset from the dot |
| `_DAT_00575a28` | 1000.0 | debug-mode zoom readout (`round(1000/SCALE)`) |
| `DAT_00575a30` | 8.0f | arrowhead length on hypergate destination arrows |

Reachable divisors from 0.5625 by ×4/3 and ×3/4 within the gates:

| `SCALE` | 0.421875 | 0.5625 | 0.75 | 1.0 | 1.333… | 1.777… | 2.370… |
|---------|---------:|-------:|-----:|----:|-------:|-------:|-------:|
| map % (=1/SCALE) | 237.0 % | 177.7 % | 133.3 % | **100 %** | 75.0 % | 56.2 % | 42.1 % |

**Exactly matches the Bible** (line ~3521): *"the map scales used in Nova are
42.1%, 56.2%, 75.0%, 100.0%, 133.3%, 177.7%, and 237.0%"* — seven levels.
Default on a fresh install is `SCALE = 0.5625` = **177.7 %**; the value
persists (it lives in `.data` and is read/written across sessions).

### Panning

* **Drag:** mouse-down inside item 3 that does *not* hit a system starts a drag
  loop (`004a3aa0`, `004a4104`…): while the button is down,
  `panX -= (mouse.h - lastH) * SCALE`, `panY -= (mouse.v - lastV) * SCALE`,
  redraw. i.e. the map follows the cursor 1:1 in screen pixels.
* **Arrow keys:** ±10 **galaxy units** per press (`004a7b20`/`4a7b93`/
  `4a7be6`/`4a7c40`), independent of zoom.
* **Space:** re-centre on the current system and select it, plus sound
  `DAT_00591570` (`004a7a48`).
* **Find:** centres on the found system (`004aab30`, `panX/panY = syst.x/y`).

---

## 3. What is drawn, in order (`004a51f0` → `004a8100`)

`004a51f0` blits PICT 8509, then:

### 3.1 Nebula backdrops (first, behind everything)

Table `DAT_005914a0`, **stride 0x208, 32 entries** (Bible line 121:
*"Max Nebulae 32"*). Fields used: `+0x00` XPos, `+0x02` YPos, `+0x04` XSize,
`+0x06` YSize (all i16), `+0x08` and `+0x09` two enable bytes — a nebula is
drawn only when **both** are non-zero (record present ∧ `ActiveOn` true —
the split is **B**, the "both non-zero" test is verified).

```
left   = round(cx + (XPos - panX)/SCALE)
top    = round(cy + (YPos - panY)/SCALE)
right  = round(left + XSize/SCALE)
bottom = round(top  + YSize/SCALE)
```

i.e. **XPos/YPos are the top-left corner in the same galaxy units as sÿst x/y,
and XSize/YSize are a size in those units.** Bible line 3537: *"The image's
position on the star map … expressed in the scale of the 'normal' map zoom
level"* — "normal" = `SCALE = 1.0`, which is exactly the identity case above.

Images: `FUN_004b9050(0x251c + 7*n + i)` = **PICT 9500 + 7·n + i**, `i` = 0..6
(Bible line 3515: *"9500-9724 … up to seven PICT resources … the first
nebula's PICTs are 9500-96, the second's are 9507-13"*, and line 123
*"Max Images Per Nebula 7"*). Nova's own data has PICT 9500‑02, 9507‑09,
9514‑16, 9521‑23 → 4 nebulae × 3 sizes.

Variant choice (`004a5810`…`004a5884`): walk `i = 0..6`, take the first loaded
PICT whose **width ≥ required width** (or whose height ≥ required height);
otherwise keep the last loaded one. Then `FUN_004b9070(pict, &destRect)`
blits it **stretched into the computed rect**. Bible line 3525: *"If a nebula
image of the proper size … isn't available, Nova will pick the closest one and
stretch it as necessary."*

### 3.2 Government-border shading (only when `DAT_005914df` — "Show Borders")

* Two byte planes, `DAT_00890160` (govt id) and `DAT_00a3e160` (weight),
  laid out `[col][row][layer]` with `col < 0x35c` (860), `row < 0x200` (512),
  `layer < 4`, i.e. `idx = layer + row*4 + col*0x800`. Each plane is
  `860*512*4 = 0x1AE000` bytes — exactly `0xa3e160 − 0x890160`. Both are
  cleared on map open (`004a3aa0`).
* One cell = **2 × 2 screen pixels**: `PaintRect(left + col*2, top + row*2,
  … + step*2)` in `004aa620`.
* Colour = the govt with the **highest weight** among the 4 layers, taken from
  the gövt record (`DAT_005912d0 + govt*0x88`, `+0x7c/+0x7e/+0x80` = R/G/B u16)
  scaled by `weight * 0.5` (`_DAT_00575a00` reused as 0.5).
* Computation is **incremental**: `DAT_007dcf8e` is the cell step
  (`8` on restart in `004a9d10`, driven down to `1`), advanced from the
  dialog's **null events** (`004a75a9` → `0x872520`). So the shading refines
  progressively while the map sits idle. The raster kernel itself lives in the
  `.p_text` overlay (`0x872410` / `0x872520`) — **not decompiled here (C)**.
* Toggling the button calls `FUN_004c7820` on close to persist the pref
  (`DAT_005914df` is also written by `FUN_004c7400`, the prefs loader).

### 3.3 `004a8100` — the space layer

Called with the item-3 rect. Order inside it:

1. **Route lines.** Only when *not* in hypergate mode. `DAT_00735404[0..31]`
   (i16) is the plotted route (`[0]` = current system). For each consecutive
   non-`-1` pair: `PenSize(2,2)`, colour `DAT_00733b32` = **bright green
   (0,0xFFFF,0)**, line between the two systems' map positions; `PenSize(1,1)`.
2. **Hyperlinks out of the current system** — all 16 of `syst[cur].links[]`
   that resolve (`SystResolve != -1`), colour `DAT_00733b62` =
   **(0x4E20)³ ≈ 30 % grey**, or `DAT_00733b68` = **(0x0FA0)³ ≈ 6 % grey**
   when in hypergate mode (links deliberately dimmed).
3. **Hyperlinks out of every other system** — gated on
   `+0x1eb ∧ +0x90 > 0 ∧ +0x1ec` (§4), de-duplicated via the
   `DAT_007dc746[0x800]` "already emitted" byte map (the current system is
   marked first). Same colours, except the one link that *is* the selected
   hyperspace destination, which uses `DAT_00733b38` = **(0,0x9900,0) medium
   green**.
4. **The selected hyperlink again, on top**, in `DAT_00733b38`, when
   `player+0x6a == 3` and `+0x6c` is in `0..15`.
5. **System dots.** For every sÿst with `+0x1eb ∧ +0x1ed`, drawn when
   `sys == current` **or** (`SystResolve != -1` ∧ `+0x90 > 0`) **or** `+0x1ec`
   **or** it is a mission-marked system:
   ```
   inset = (SCALE > 0.5) ? 4 : 5 ;  PenSize = (SCALE > 0.5) ? 1 : 2
   r = InsetRect({y,x,y,x}, -inset, -inset)      /* a (2*inset)² square      */
   PaintOval (r) in the default pen colour       /* fills/erases the disc    */
   RGBForeColor(SystemDotColor(sys)) ; FrameOval(r)
   ```
   ⇒ **a hollow ring, coloured by the rule in §5.** Not a filled dot.
6. **Mission markers** (§7): `cicn 15000` at `(x−16, y−16)-(x, y)`,
   `cicn 15001` at `(x, y−16)-(x+16, y)`.
7. **Current-system marker**, last: `InsetRect(-2)` when `SCALE > 0.5` else
   `-3`, colour `PTR_DAT_00575af0` → `{0x0000,0xFFFF,0xFFFF}` = **cyan**,
   painted solid (`FUN_00872492`) — a small filled cyan blob in the middle of
   the current system's ring.
8. **Hypergate destination arrows** (hypergate mode only, §8).
9. **System names.** Font `DAT_00735684` size `DAT_00735686` (default **9**,
   set at `004b32e1`), colour `PTR_DAT_00575ad8` = **white**. Drawn for every
   sÿst with `+0x1eb ∧ +0x90 > 0`, **and** (`SCALE <= 1.1` **or** the system is
   the selected one). Position: `(dot.x + 7, dot.y + 4)`
   (`_DAT_00575a20` / `_DAT_00575a18`). Text is `sÿst+0xcc` (Pascal string).
   When `SCALE >= 1.1` the size drops by 2 (→ 7) — but at those zooms only the
   selected system's name is drawn anyway.

`004a51f0` re-runs the same name pass itself after `004a8100` (identical code
at `004a6…`), so labels always end up on top.

### 3.4 Selection marker (`004a51f0`, right after the nebulae)

Around `DAT_007dcf8a` (the **selected** system), colour `DAT_00733b32`
(bright green), `PenSize(1,1)`:

```
inset = (SCALE > 0.5) ? 5 : 8
r = InsetRect({y,x,y,x}, -inset, -inset)
/* eight 3-px corner ticks: */
(l+1,t)->(l+4,t)   (l+1,b)->(l+4,b)   (r-1,t)->(r-4,t)   (r-1,b)->(r-4,b)
(l,t+1)->(l,t+4)   (l,b-1)->(l,b-4)   (r,t+1)->(r,t+4)   (r,b-1)->(r,b-4)
```

⇒ the classic **four corner brackets** around the selected system.

---

## 4. Which systems are visible — the runtime sÿst flags

Runtime sÿst record: base `DAT_005912b0`, stride `0x1fc`.

| Offset | Type | Meaning |
|--------|------|---------|
| `+0x00 / +0x02` | i16 | map x, y |
| `+0x08` | i16 | Govt id |
| `+0x0a` | i16 ×16 | `links[16]` |
| `+0x2a` | i16 ×16 | `spobs[16]` |
| `+0x90` | i16 | **exploration level** — `0` unknown, `1` "heard of / seen", `≥2` actually visited |
| `+0x94` | i16 | asteroid density |
| `+0x96` | i16 | interference |
| `+0xb8 / +0xba` | i16 | duplicate-group **next** / **leader** |
| `+0xbc` | i16 | visibility (murk) |
| `+0xcc` | pstr | system name |
| **`+0x1eb`** | u8 | **active**: this record is the currently-visible member of its duplicate group (sÿst `Visibility` expression true). Written by the sÿst loader (`004bdd57`) and by the ncb re-evaluation (`00448615`, `004484f9`). |
| **`+0x1ec`** | u8 | **known**: visited *or* adjacent to a visited system — recomputed by `00432470` / `00467970` |
| **`+0x1ed`** | u8 | **exists**: the record was loaded (`004bdd65`) |

`SystResolve` = `FUN_0046b920(id)` (`0046b920`): follow `+0xba` then the
`+0xb8` chain and return the first member with `+0x1eb` set; `-1` if none.
This is the sÿst **Visibility** mechanism — Bible lines 6163‑6183: *"The
Visibility field controls how and when to make the system visible … Using the
Visibility field to replace one system with another …"*.

**The known rule** (`00432470`, verified; `00467970` is the identical pass run
after ncb changes):

```
for every sys:                                   /* pass 1 */
    if (+0x1ed && GroupLeader(sys) != sys)
        +0x90 = max(+0x90, leader.+0x90)         /* duplicates share knowledge */
    +0x1ec = 0
for every sys:                                   /* pass 2 */
    if (+0x1eb && +0x1ed && +0x90 > 0):
        +0x1ec = 1                               /* the visited system itself   */
        for each of its 16 links l:
            if (SystResolve(l) != -1) SystResolve(l).+0x1ec = 1   /* neighbours */
```

So — answering the question directly — **yes, unvisited-but-adjacent systems
do show**: they get `+0x1ec = 1` and are therefore drawn as dots and are
hit-testable, but their **name is not drawn** (that needs `+0x90 > 0`), their
dot uses the "unexplored" colour, and the info panels show `<Unknown>`
(STR# 2002 `0x136`).

Summary of the three per-object gates:

| What | Gate |
|------|------|
| Dot drawn | `+0x1eb ∧ +0x1ed ∧ ( sys==current ∨ (resolve ∧ +0x90>0) ∨ +0x1ec ∨ mission-marked )` |
| Links drawn from a system | `+0x1eb ∧ +0x90 > 0 ∧ +0x1ec` (the current system is always drawn) |
| Name drawn | `+0x1eb ∧ +0x90 > 0 ∧ (SCALE ≤ 1.1 ∨ selected)` |
| Clickable | `+0x1eb` **only** (`004a3d5d`) — then filtered, see §6 |
| Finder candidate | `+0x1eb ∧ +0x90 > 0 ∧ +0x1ec` |

---

## 5. Dot colour — `FUN_00466260(sysIdx, RGBColor *out)`

All colours are hard-coded `RGBColor`s built at `004ad7c0` (they live in
`.bss`, so they must be read from the initialiser, not the file image).

```
leader  = GroupLeader(sys)   ; real = SystResolve(sys)
if (real == -1 or leader == -1)                 -> DAT_00733b5c  {0x4000,0x4000,0x4000} dark grey
if (leader.+0x90 < 1)          /* unexplored */ -> DAT_00733b5c  dark grey
if (!FUN_00468af0(real))       /* no landable */-> DAT_00733b50  {0xC000,0xC000,0xC000} light grey
/* otherwise classify the system's real, non-hypergate, non-hidden,
   currently-known stellars (spob +0x44 set, flags2 & 0x3000 == 0,
   flags & 0x20 == 0, FUN_0046e3f0 true) and take the first match: */
any dominated (spob+0x46)                       -> DAT_00733b32  {0,0xFFFF,0}      bright green
any that you cannot land on
   (govt hostile FUN_0046e860, or MinStatus
    above your record in that govt)             -> {0x0000,0x0000,0xFFFF}          blue
else if your legal record there < 0             -> {0xFFFF,0x0000,0x0000}          red
else                                            -> {0xFFFF,0x6666,0x0000}          orange
no qualifying stellars at all                   -> DAT_00733b50  light grey
```

(`DAT_00733bc8[...]` is the player's legal record used for the MinStatus and
`< 0` tests — the exact index base is **B**; the *effect* is verified by the
same array feeding the "Legal Status:" readout in the right panel.)

Other colours in play:

| Symbol | Value | Used for |
|--------|-------|----------|
| `DAT_00733b32` | (0, 0xFFFF, 0) | route lines, selection brackets, dominated dots |
| `DAT_00733b38` | (0, 0x9900, 0) | the **selected** hyperlink line |
| `DAT_00733b50` | (0xC000)³ | info-panel **labels**, uninhabited-system dots |
| `DAT_00733b5c` | (0x4000)³ | unexplored dots, the date in the bottom bar |
| `DAT_00733b62` | (0x4E20)³ | normal hyperlink lines |
| `DAT_00733b68` | (0x0FA0)³ | hyperlink lines while picking a hypergate destination |
| `PTR_DAT_00575ad8` → `0x575ad0` | (0xFFFF)³ white | all value text, system names |
| `PTR_DAT_00575af0` → `0x575ae8` | (0, 0xFFFF, 0xFFFF) cyan | current-system marker |
| `PTR_DAT_00575acc` | runtime | the "restore" pen colour (black) — **C** |

---

## 6. Selection: mouse, keyboard, and the `+0x6a` / `+0x6c` writes

Player-ship nav fields (base `DAT_005912a0`), now fully pinned down via
`0045e400`:

| `+0x6a` (nav mode) | `+0x6c` | Meaning | HUD string (STR# 2002) |
|---|---|---|---|
| `-1` | — | nav system off | `0x156` "Nav System Off" |
| `2` | **spöb index** | stellar navigation / autopilot target | `0x157` "Stellar Navigation" + spöb name, or `0x158` "No Destination" |
| **`3`** | **link index 0..15** into `syst[cur].links[]` | **hyperspace destination** | `0x159` "Hyperspace" + dest system name, `0x15a` "Unexplored System", or `0x158` |
| **`4`** | **system index** | **hypergate destination** (see §8) | — |

`DAT_007dcf8a` = the map's **selected system index** (not written to the ship).
Initialised on open (`004a3d8f`): if `+0x6a == 3 ∧ +0x6c != -1 ∧
!DAT_007d4c0a` → `SystResolve(syst[cur].links[+0x6c])`, else the current
system.

### 6.1 Mouse (`004a74f0` `mouseDown` → item 3, then `004a3aa0`)

Hit test (`004a3f6a`…): for `sys = 0 .. 0x7ff` in index order, skip unless
`+0x1eb`; build the dot's screen point, `InsetRect(pt, -10, -10)` ⇒ a
**20 × 20 hit box**, `PtInRect(mouse)`. The first hit that survives the
extra filters wins:

* accept immediately if the system is a mission-marked one, or the selected
  one, or `+0x1ec` (known), or (hypergate mode) one of the gate's targets;
* otherwise, accept only if it is linked to the reference system (the current
  system, or — while shift is held with a route in progress — the route's last
  hop), and it does not sit on the same map coordinates as that reference.

Then:

**No system hit** → start the **drag-pan** loop (§2).

**System hit, no shift** (and `DAT_007d4c0a == 0`, i.e. **not landed**):

```
DAT_007dcf8a = hit
if (!hypergate mode):
    find i in 0..15 with SystResolve(syst[cur].links[i]) == hit
    if found:  player+0x6a = 3 ;  player+0x6c = i        /* 004a4247 */
    else:                        player+0x6c = -1        /* 004a4218 */
    DAT_00596d20 = 1 ; FUN_0045d320()                     /* HUD dirty  */
else:  /* hypergate mode */
    if hit is one of the gate's destinations: +0x6a = 4 ; +0x6c = hit
    else:                                     +0x6a = -1 ; +0x6c = -1
```

**⇒ that is the entire "select a hyperspace destination" interaction: click an
adjacent system on the map.** Nothing writes `+0x6a`/`+0x6c` from any other
UI except the Tab key (below), `004a8080` (route hop 1 on close) and the
hypergate path.

**System hit + Shift** (scancodes `0x2A` LShift / `0x36` RShift, tested by
`FUN_00469d10`) → **route plotting** instead:
`DAT_00735404[0..31]` is the route (`[0]` = current system). Shift-clicking a
system that is linked to the route's tail appends it; shift-clicking the tail
itself pops it; shift-clicking the current system clears the route. Adding a
hop plays sound `DAT_00597950`-guarded chrome, re-blits PICT 8509, and sets
`DAT_007dc744` (enables "Clear Route"). Route lines are drawn 2 px thick in
bright green (§3.3).

On **close** (`004a3aa0`, `004a4f2a`): if the map was not opened read-only,
`FUN_004a8080` turns the route's **first hop** into the hyperspace
destination (`+0x6a = 3`, `+0x6c` = the matching link index).

### 6.2 Keyboard (`004a74f0`, objdump)

Key codes are PC set‑1 **scancodes** for modifiers/prefs (`0x2A`/`0x36` shift,
`DAT_005914f8` default `0x32` = **M**), ASCII for characters.

| Key | Effect |
|-----|--------|
| Return / Escape | item 1 (Done) |
| `M` (the prefs map key, held) | item 1 (Done) — pressing M again closes the map |
| **Tab** or `\` | **cycle the hyperspace destination** — `004a78b6`: `+0x6a = 3`; scan `syst[cur].links[0..15]` for entries that resolve; advance `+0x6c` (wrapping 0..15, `-1` if there are none); redraw items 2/3/6, `FUN_0045d320()`, `DAT_007dcf8a = SystResolve(links[+0x6c])`. In hypergate mode (`004a7747`) it cycles the gate's ≤8 targets and writes `+0x6a = 4`, `+0x6c = sysIdx`. Suppressed when `DAT_007d4c0a` (landed). |
| Space | re-centre + select the current system, sound `DAT_00591570` |
| `-` | item 4 (zoom out) |
| `+` / `=` | item 5 (zoom in) |
| arrows (translated codes `0x96` / `0x15` / `0x0b` / `0x0a`) | pan ±10 galaxy units in x / y — **B** on which code is which arrow |
| `c` | item 8 (Clear Route) — **B** (the compare at `004a7671` tail-jumps through `0x8722f0`) |
| `f` or `s` | item 10 (Find) |

`mouseDown` outside item 3 → `FUN_0049eef0(pt)` → ordinal 0..5 → DITL item
1 / 4 / 5 / 8 / 9 / 10. Null events drive the border raster (§3.2).

---

## 7. Mission markers and the other overlays

* `DAT_007dcf48[32]` (i16) — filled on open by `FUN_004aa980` from the 16
  active mïsn slots (`DAT_005914b4`, stride `0x8e6`; `DAT_005914b8`, stride
  `0x14`): the mission's **destination stellar's system** (`spöb+0x14`), and,
  for missions with flags bit `0x200` and a valid `+0x10` system, that system
  too; missions with flag bit `0x2` are skipped.
  Systems in this list are drawn with **cicn 15000** at `(x−16, y−16)-(x, y)`
  (upper-left of the dot).
* `DAT_007dcf88` (i16) — a single "highlight this system" slot written by the
  mission-info / mission-BBS screens (`0043ca0d`, `0043ca2a`, `0043f6d2`,
  `0043f6f4`; cleared to `-1` elsewhere in those functions). Drawn with
  **cicn 15001** at `(x, y−16)-(x+16, y)` (upper-right). When
  `DAT_007dc745 == 0` this highlight *suppresses* the cicn‑15000 one for the
  same system.
* Both cicns are loaded once by `FUN_004ad960` (`004aea40`: `FUN_004bbb80(0x3a98)`
  → `DAT_007dc3b0`; `004aea50`: `0x3a99` → `DAT_007dc3b4`). `cicn 15000` and
  `cicn 15001` both exist in Nova's data (394 bytes each).
* Systems carrying either marker are drawn **even if unknown** (§4).

---

## 8. The hypergate destination mode — the "specific box" #1

`FUN_00456480` (**HypergateUse**, reached when the player lands on a spöb with
`flags2 & 0x1000`):

```
player+0x6a = -1 ; player+0x6c = -1
DAT_007354a6 = 1 ; DAT_007354ce = <the gate's spöb index>
FUN_004a3aa0()                      /* the SAME map dialog, in gate mode */
DAT_007354a6 = 0 ; DAT_007354ce = -1
if (player+0x6a == 4 && player+0x6c != -1) -> teleport to that system
else -> message STR# 2002 0x32
```

What `DAT_007354a6` changes inside the map:

* the bottom bar shows the centred prompt **STR# 2002 `0x134`
  `" - Please select a hypergate destination - "`** instead of the Ports /
  Hazards readout, while nothing is picked yet (`004a6a…`);
* the right panel's heading becomes STR# 2002 `0x154` **"Hypergate
  Destination:"** (instead of `0x151` "Current System:", `0x152` "Selected
  System:", `0x153` "Destination System:");
* all hyperlink lines are drawn in the near-black `DAT_00733b68` instead of
  `DAT_00733b62`;
* route lines are **not** drawn;
* the gate's ≤8 destinations (`spöb+0x47e`, 8 × i16, stride `0x24c` per spöb)
  are drawn as **lines from the current system to each target with a two-stroke
  arrowhead** (`FUN_0043b670` heading, `FUN_0043b4a0` ±45° at length
  `DAT_00575a30 = 8.0`), white `PenSize(3,3)` for the selected one, cyan
  `PenSize(2,2)` for the rest; each target also gets `+0x1ec = 1` forced
  (`004a979c`) so it is visible and clickable;
* clicking / Tab writes `+0x6a = 4`, `+0x6c = <system index>`.

## 9. The nav readout box — the "specific box" #2 (`FUN_0045e400`)

This is the small **status-bar panel** that shows the current jump destination
during flight. Rect = `DAT_007355fc / 007355fe / 00735600 / 00735602` (top /
left / bottom / right — a layout-resource rect, source **C**); font
`DAT_00735676` size `DAT_00735678`.

```
+0x6a == -1 : STR# 2002 0x156 "Nav System Off"                      (dim)
+0x6a ==  2 : 0x157 "Stellar Navigation"        at rect.top + 0x0c
              +0x6c == -1 ? 0x158 "No Destination"                  (dim)
                          : spöb name (spöb+0x48)                   (bright)
                                                 at rect.top + 0x1d
+0x6a ==  3 : 0x159 "Hyperspace"                 at rect.top + 0x0c
              bright iff a jump is possible right now:
                 outside the no-jump radius (FUN_00465610 vs every
                 non-hypergate/wormhole stellar) AND fuel >= 100
                 (_DAT_005756e0);  also bright while +0x50 > _DAT_005756d8
              +0x6c == -1        -> 0x158 "No Destination"
              dest.+0x90 < 1     -> 0x15a "Unexplored System"
              else               -> dest system name (sÿst+0xcc)
                                                 at rect.top + 0x1d
```

**If the user is remembering "a specific box" for the hyperspace destination,
this is it** — a two-line readout in the flight HUD, not a separate dialog.
There is **no** stand-alone "pick a jump destination" list window anywhere in
the binary: selection is (a) Tab/`\` cycling through
`syst[cur].links[]` in flight or on the map, or (b) clicking a linked system on
the map. Everything else is the map dialog.

---

## 10. The info panels (`004a51f0`)

All labels are `DAT_00733b50` (light grey), all values `PTR_DAT_00575ad8`
(white). Font `DAT_00735684` size `DAT_00735686` (9).

### 10.1 Bottom bar, DITL item 2 (`x0 = item2.left`, `y0 = item2.top`)

A 1-px rule is drawn along `y0` from `item6.left + 1` to `item6.right − 2`.

| Position | Content |
|----------|---------|
| `(x0+10, y0+12)` | STR# 2002 `0x135` **"Ports:"** |
| `(x0+45, y0+12)`, wraps to `(x0+45, y0+24)` | comma-joined (`", "`) names of the selected system's stellars — `spöb+0x48`, skipping `flags & 0x20` and anything `FUN_0046e3f0` rejects; `0x14f` "None" if empty; `0x136` "<Unknown>" if `+0x90 < 1` |
| `(x0+10, y0+36)` | STR# 2002 `0x137` **"Navigation Hazards:"** |
| `(x0+110, y0+36)` | built from `0x138` "gravity shear" (any spöb `+0x46c != 0`), then `sÿst+0x94` → `0x139/0x13a/0x13b` sparse/moderate/dense (< 4 / < 7 / else) + `0x13c` "asteroid field", `sÿst+0x96` → `0x13d/0x13e/0x13f` light/moderate/heavy (< 0x22 / < 0x43 / else) + `0x140` "interference", `sÿst+0xbc` → `0x141/0x142/0x143` reduced/severely reduced/greatly reduced (< 0x1f / < 0x3d / else) + `0x144` "visibility". Joined with `", "`, first letter capitalised. `0x14f` "None" if empty |
| right-aligned at `(item2.right − w − 5, y0+36)` | the in-game **date** (`FUN_00468450(DAT_00735458…00735464)`), colour `DAT_00733b5c` (dark grey). In debug mode (`DAT_00596d3a`) this is replaced by `round(1000 / SCALE)` |
| centred at `y0+24` | **hypergate mode only**, STR# 2002 `0x134` |

### 10.2 Right panel, DITL item 6 (`x1 = item6.left`, `y1 = item6.top`)

A 1-px rule along `item6.bottom − 1`.

| Position | Content |
|----------|---------|
| `(x1+10, y1+12)` | heading: `0x151` "Current System:" / `0x152` "Selected System:" / `0x153` "Destination System:" (when `+0x6a==3 ∧ +0x6c!=-1`) / `0x154` "Hypergate Destination:" |
| `(x1+15, y1+26)` | selected system name, or `0x136` "<Unknown>" |
| — | if `FUN_00468af0(sel)` is false: `(x1+10, y1+75)` `0x14e` **"Uninhabited System"**, and nothing else |
| `(x1+10, y1+75)` / `(x1+15, y1+88)` | `0x145` **"Government:"** / gövt name (`DAT_005912d0 + govt*0x88`) or `0x14d` "Independent" |
| `(x1+10, y1+119)` / `(x1+15, y1+132)` | `0x146` **"Legal Status:"** / `FUN_00468d90(sel)` |
| `(x1+10, y1+155)` / `(x1+15, y1+168 + 12·n)` | `0x147` **"Goods Traded:"** / up to 6 commodity names (`DAT_0067cccc`, stride 0x100) filtered by `FUN_00468210(sel, n)`; `0x14f` "None" if none; `0x136` "<Unknown>" if `+0x90 < 2` |
| `(x1+10, y1+250)` / `(x1+15, y1+263 + 12·n)` | `0x148` **"Services:"** / `0x149` "Trading", `0x14a` "Outfitting", `0x14b` "Shipyard" filtered by `FUN_004682d0(sel, n)`; `0x14c` "None Available" if none; `0x136` if `+0x90 < 2` |

Note the **two knowledge tiers**: `+0x90 ≥ 1` unlocks the name and port list,
`+0x90 ≥ 2` unlocks goods and services.

---

## 11. The System Finder — DLOG/DITL **3005** (`FUN_004aab30`)

DLOG 3005: bounds `t=40 l=40 b=145 r=324` ⇒ **284 × 105**, DITL 3005, 5 items:

| # | l, t, r, b | Type | Text |
|--:|------------|------|------|
| 1 | 165, 72, 235, 92 | **Button** | `Find` (default, outlined by `FUN_004cfa40(dlg,1)`) |
| 2 | 7, 5, 39, 37 | PICT (disabled) | icon **PICT 199** (`0x00c7`) |
| 3 | 83, 72, 153, 92 | **Button** | `Cancel` |
| 4 | 50, 7, 293, 24 | StaticText (disabled) | `Enter the name of a system to find:` |
| 5 | 60, 38, 260, 54 | **EditText** | (initial text cleared to `DAT_0056d1e0` = "") |

Opened by DITL item 10 / the `f` or `s` key. It is a **nested modal** over the
map (`FUN_004cf760(0xbbd, 0, 0)`, its own `FUN_004cfdd0` loop); Cancel = item 3,
Find = item 1.

Matching (`004aabf8`…):

1. Normalise the typed text: keep only `a-z` and `0-9` **after**
   `FUN_004d6230` (the locale lower-case table); everything else dropped.
2. For every sÿst with `+0x1eb ∧ +0x90 > 0 ∧ +0x1ec`, normalise its name
   (`+0xcc`) the same way and compute the **common prefix length**.
3. Keep the candidate with the longest prefix; ties broken by the **shorter**
   name; first-found wins otherwise.
4. If nothing matched, or the best prefix is `< 2` characters while more than
   one system matched at all → error sound `DAT_0059156c`.
5. Otherwise: `DAT_007dcf8a = found`, `panX = found.x`, `panY = found.y`
   (i.e. **select it and centre the map on it**), success sound `DAT_00591570`.

The map is *not* redrawn by the finder itself — the caller's
`FUN_004cfdb0(DAT_007dcf94)` invalidation does it.

---

## 12. Delta vs. our current `src/main.c`

Read as an audit of what was missing; most rows have since been closed
and now say so. What is genuinely left: the progressive border
refinement (row 10), and the right-aligned date in the bottom bar
(§10.1).

| # | Ours (`src/main.c`) | Original |
|--:|---------------------|----------|
| 1 | ~~`MODE_HYPER` is a separate modal~~ — **fixed.** H and M open the same map; the mode, `draw_hyper_map` and its list are gone | **One screen.** The map dialog *is* the destination picker. There is no separate hyperspace mode, no mini-panel, no list. |
| 2 | ~~fit-to-bounds~~ — **fixed.** `nov_map_project` is `centre + (v − pan)/SCALE`, uniform, over the PE's seven levels | Fixed `centre + (syst − pan)/SCALE`, uniform, **7 discrete zoom levels** (42.1 %…237.0 %), drag/arrow/space panning. |
| 3 | ~~full-window, no dialog~~ — **fixed.** `nov_port_ui_map_frame` places the canvas, info bar and panel from DITL 2000 over PICT 8509, falling back to the whole window when the resource is absent | **DLOG 2000, 601 × 513**, canvas is DITL item 3 at (9, 8, 467, 428) = 458 × 420, chrome PICT 8509. |
| 4 | ~~no buttons~~ — **fixed.** The frame draws all six with their enabled states | Six: **Show/Hide Borders · Clear Route · Find · − · + · Done** (STR# 150 5/17/18/49/56/57/60). |
| 5 | ~~filled squares~~ — **fixed.** Hollow rings, radius 4 or 5 by zoom, coloured by the §5 rule | **Hollow ovals** (`FrameOval` over a filled disc), radius 4 or 5 by zoom, coloured by the §5 rule: dominated green, unlandable blue, negative-record red, normal orange, uninhabited light grey, unexplored dark grey. |
| 6 | ~~squares~~ — **fixed.** Cyan blob on the current system, four green corner brackets on the selection | Current = small **cyan filled blob** on top of the ring; selected = **four green corner brackets** at inset 5/8. |
| 7 | ~~only the current system's links~~ — **fixed.** Links come from every known system | Links are drawn from **every known system** (`+0x1eb ∧ +0x90>0 ∧ +0x1ec`), de-duplicated, in 30 % grey; the selected link in medium green. |
| 8 | ~~`s->visited` only~~ — **fixed** for the tiers: `nov_galaxy_known_level` returns 2 where you have been, 1 one hop out, 0 beyond, and the panel gates on it. The third flag (`+0x1ec`) is still folded into the same derivation | Three flags + a **two-tier** knowledge level: `+0x90 ≥ 1` name/ports, `+0x90 ≥ 2` goods/services; `+0x1ec` = visited **or adjacent to visited** — that is what makes neighbours appear. |
| 9 | ~~translucent rects~~ — **fixed.** The nëbu's own picture, stretched into its map rect under the same transform | **PICT 9500 + 7·n + i**, best-fit of 7 size variants, stretched into `(XPos,YPos)-(XPos+XSize, YPos+YSize)` transformed by the same `centre + (v − pan)/SCALE`. |
| 10 | ~~no shading~~ — **mostly fixed.** The Show Borders toggle rasters government influence; the PE's *progressive* refinement (coarse first, finer on idle) is the gap | "Show Borders" toggle → progressive 2×2-pixel govt-influence raster (§3.2), persisted in prefs. |
| 11 | ~~no route~~ — **fixed.** Shift-click plots, Clear Route clears, and hop 1 becomes the destination on close | Shift-click plots a route (up to 32 hops), drawn 2 px bright green; "Clear Route"; on close hop 1 becomes the jump destination. |
| 12 | ~~no search~~ — **fixed.** The Finder does prefix matching over known names | **System Finder** DLOG 3005: prefix match, selects + centres. |
| 13 | ~~no markers~~ — **fixed.** cicn 15000 / 15001 at the dot's upper-left and upper-right | cicn 15000 / 15001 at the dot's upper-left / upper-right for mission destinations. |
| 14 | ~~Tab toggles a view~~ — **fixed.** Tab and `\` cycle the destination, arrows pan | `Tab` / `\` **cycles the hyperspace destination** (`+0x6c` over `links[0..15]`) — the same key as in flight. Arrows pan. `↑↓` do nothing. |
| 15 | ~~Jump is committed with `J` from inside the map~~ — **fixed.** J only jumps from flight; the map arms the destination and Esc commits it | Selecting a system **only sets `+0x6a = 3`, `+0x6c = link index`**; the jump itself is a separate flight action (`docs/re/hyperspace.md`). The map never jumps. While landed (`DAT_007d4c0a = 1`, set at `00491f50`) the map selection still moves but the `+0x6a`/`+0x6c` write is suppressed. |
| 16 | `hyper_dests_build` de-duplicates by **system name** | The engine de-duplicates by the sÿst **duplicate-group** mechanism (`+0xb8`/`+0xba` + the `Visibility` flag `+0x1eb`), via `FUN_0046b920`. Name matching is only used by the *Finder*. |
| 17 | ~~no panels~~ — **fixed.** Right panel: Government, Legal Status (STR# 134), Goods Traded, Services. Bottom bar: Ports and Navigation Hazards. The right-aligned date is still missing | **Bottom bar** (Ports / Navigation Hazards / date) and **right panel** (heading, name, Government, Legal Status, Goods Traded, Services) — §10. |
| 18 | ~~no nav readout~~ — **fixed.** The status bar shows "Hyperspace" over the destination name, brightened only when the jump is possible | `FUN_0045e400` draws "Hyperspace" + destination name in a status-bar box, brightened only when the jump is actually possible — §9. |
| 19 | ~~no hypergate mode~~ — **fixed.** `gate_mode` dims links, arrows the gate destinations and shows the prompt | `DAT_007354a6` mode with the STR# 2002 `0x134` prompt, dimmed links, and arrowed gate destinations — §8. |

## 13. Open questions / unverified

* `PTR_DAT_00575acc` (the "restore" pen colour, `.bss` at `0x0085f6e8`) — used
  everywhere as `RGBForeColor(default)`; almost certainly black, not proven.
* The border raster kernel (`0x872410` / `0x872520` in `.p_text`) — the cell
  weights and the govt-influence falloff are not decompiled. Only the blit
  (`004aa620`) and the progressive-refinement driver are.
* Arrow-key → axis assignment (`0x96`/`0x15`/`0x0b`/`0x0a` post-`FUN_004d6230`).
* `c` → "Clear Route" goes through the `0x8722f0` trampoline; the compare
  (`cmp eax,0x63`) is unambiguous, the branch target is inferred.
* `DAT_00733bc8[...]` indexing (system index vs government index) in
  `FUN_00466260`.
* nëbu `+0x08` / `+0x09` — two independent enable bytes; the split between
  "record present" and "ActiveOn true" is inferred, not proven.
* The status-bar nav-box rect source (`DAT_007355fc`… — presumably a cölr
  resource, same family as cölr 128).


---

## 14. Follow-up findings (implementation pass)

These were resolved while porting; §12's "unverified" list shrinks accordingly.

### 14.1 The border raster kernel

`0x872410` and `0x872520` are CE **trampolines**, not the kernel:

* `FUN_00872410` clamps the canvas half-extents into `DAT_0088c014/018`, then
  tail-calls **`FUN_004a9d50`** (clear + coarse-to-fine refine driver).
* `FUN_00872520` gates on `DAT_007dcf90 < 0x801` and tail-calls
  **`FUN_004a75c0`** (the progressive pass over all 0x800 systems).

The real per-system splat is **`FUN_004aa070`**:

```c
if (!syst.+0x1eb /*active*/ || !syst.+0x1ec /*known*/ || syst.+0x90 < 1) skip;
if (syst.govt == -1) skip;
if (govt.Flags2 & 0x0004) skip;              /* "doesn't affect boundaries" */
if (!HasLandableStellar(sys) /*00468af0*/) skip;
project(syst.x, syst.y) -> (cx, cy);
r = (govt.Flags2 & 0x0002)                   /* "minor" government          */
      ? 11.0 / SCALE + 9                     /* _DAT_00575a38 = 11.0        */
      : 22.0 / SCALE + 12;                   /* _DAT_00575a40 = 22.0        */
if (cellSize > 1) { cx -= cx % cellSize; cy -= cy % cellSize; r -= r % cellSize; }
splat a DISC of radius r (r*r is passed on) into the accumulation buffers
    DAT_00890160 / DAT_00a3e160, stepping by cellSize
```

Both radius constants read out of `.data` as doubles and are **verified**.
The Bible's gövt Flags2 table matches exactly: `0x0002` "considered *minor*
for the purposes of drawing the political boundaries", `0x0004` "this govt's
systems don't affect the political boundaries on the map".

**RESOLVED** by hand-disassembling `004aa25e`, `004aa34a`/`004aa3a0` and the
blit `004aa620`. The decompiler could not follow the CE trampolines, but the
listing is unambiguous:

```c
dx = cellX - centreX;  dy = cellY - centreY;      /* 004aa2f9..004aa327 */
d2 = dx*dx + dy*dy;
if (d2 > r2) skip;                                 /* 004aa329, a DISC   */
K = (govt.Flags2 & 0x0002) ? 0.4 : 0.2;            /* 575a48 / 575a50    */
w = round((r2 - d2) * K * SCALE);                  /* 004aa356/35c       */
w = clamp(w, 1, 255);                              /* 004aa3ef..004aa405 */
```

The weight therefore falls with the **squared** distance, and it is scaled by
`SCALE`, so zooming out concentrates influence.

Each raster cell holds **four (government, weight) byte pairs** in the two
planes `DAT_00890160` (govt) and `DAT_00a3e160` (weight). The merge at
`004aa590` is the interesting part:

```c
for (slot = 0; slot < 4; slot++) {
    if (weight[slot] == 0) continue;                 /* free slot        */
    if (!GovtsAllied(newGovt, govt[slot])) continue;  /* FUN_0046bc90    */
    if (w > weight[slot]) { govt[slot] = newGovt; weight[slot] = w; }
    handled = 1; break;
}
if (!handled) put (newGovt, w) into the first free slot;
```

So one slot per **alliance group**, strongest member wins within it — which
is what keeps an alliance drawn as a single territory rather than a
patchwork.

The blit (`004aa620`) picks the slot with the highest weight and paints the
cell with `component * weight * 0.5` (`_DAT_00575a00`) of that government's
theme colour, so a full-strength cell lands at roughly half the theme colour
and fades toward the rim.

### 14.2 gövt theme colour

Bible: "Color — the government's theme color, encoded the same as HTML
colors (00RRGGBB)", followed by ShipColor. Disk offsets found by scanning
all 68 CE governments: **Color at +0x30**, **ShipColor at +0x34** (both
always `<= 0x00ffffff`; Color is non-zero on 66 of the 68).

### 14.3 The duplicate-group chain

`FUN_0046b920` = `SystResolve(index)`:

```c
head = syst[i].+0xba;
if (head == -1) return syst[i].+0x1eb ? i : -1;
for (s = head; s != -1; s = syst[s].+0xb8)
    if (syst[s].+0x1eb) return s;
return -1;
```

So `+0xba` is the group head and `+0xb8` the next link. The chain is built at
the **end of the resource loader**, `004beb49`..`004bef75` — a nested scan
the decompiler renders as unreachable stubs, but which disassembles cleanly:

```c
for (outer = 0; outer < 0x800; outer++) {
    if (!syst[outer].+0x1eb) continue;         /* must exist            */
    if (syst[outer].+0xba != -1) continue;     /* already in a group    */
    syst[outer].+0xba = outer;                 /* heads its own group   */
    prev = outer;
    for (inner = 0; inner < 0x800; inner++) {
        if (!syst[inner].+0x1eb) continue;
        if (syst[inner].x != syst[outer].x) continue;   /* +0x00 */
        if (syst[inner].y != syst[outer].y) continue;   /* +0x02 */
        if (syst[inner].+0xba != -1 && inner <= outer) continue;
        syst[prev].+0xb8 = inner;              /* link                  */
        syst[inner].+0xba = outer;             /* group head            */
        prev = inner;
    }
}
```

**Two systems are duplicates when they occupy the same galaxy x and y** —
not when they share a name. Our galaxy now groups by position accordingly.

### 14.4 spöb MinStatus on the map

The blue "you may not land here" ring uses spöb `MinStatus` (disk +22,
already parsed): Bible -32767 means "ignored", otherwise it is the record
you need in that system. We take the most permissive MinStatus across a
system's landable stellars, since being able to land anywhere in the system
is what the ring is really saying.


### 14.5 spöb HyperLink1-8

Bible: "IDs of the spöb resources of up to eight other hypergates or
wormholes to which this hypergate (or wormhole) is connected." **Disk +38**,
eight i16, -1 for unused.

Pinning this offset was awkward because **CE populates it on exactly one
resource**: every one of the 16 `HG-*` hypergates and all 24 wormholes ships
with all eight entries `-1`, and only spöb 514 "Link" carries a value
(`HyperLink1 = 468`, itself a wormhole). That single entry, plus the eight
consecutive `ffff` at +38..+52 visible in every gate record, is what fixes
the offset. A scenario that actually uses hypergate travel would populate
these; the shipping one does not, so gate mode is unreachable in CE without
a plug-in.
