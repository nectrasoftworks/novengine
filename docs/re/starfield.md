# Starfield (EV Nova PE, CE r4 — `/EV Nova.exe-009211`, image base `0x00400000`)

Everything below is verified against Ghidra decompile/disassembly of the PE, the
Nova Bible, or the shipped `.rez` data. Anything not verified is called out
explicitly under **UNVERIFIED**.

Related: [ghidra.md](ghidra.md) · [main-menu.md](main-menu.md) (prefs dialog)

---

## 0. TL;DR for an implementer

| Thing | Value |
|-------|-------|
| Star count | **20 slots max**, `n = round(viewH / 600.0 * 20)` clamped by the 20 slots |
| Table | `DAT_005914c8` → array of 20 records, **stride `0x14` (20 bytes)** |
| Star graphic | **spïn 700 "Stars"** → rlëD 700, **5×5 px, 4×4 = 16 frames** |
| Frame per star | `rand(16)`, chosen once at seed time, **never animated** |
| Seeding | uniform: `x = rand(viewW) + camX - viewW/2`, `y = rand(viewH) + camY - viewH/2` |
| Parallax layers | **none — continuous per-star depth** `rand(35) * 0.01` ∈ `[0.00, 0.34]` |
| Apparent scroll | `(1 - depth)` × camera delta, i.e. **0.66×…1.00×**; parallax pref off ⇒ exactly 1.00× |
| Wrap | when sprite centre leaves `[-2w, viewW+2w]` (w=5 ⇒ `[-10, viewW+10]`), shift by `viewW + 2w` **and re-randomise the other axis** |
| Streaking | **none.** No line/elongation code anywhere. Hyperspace does not touch the starfield |
| Brightness | murk 0 ⇒ full (32/32). murk > 0 ⇒ `clamp(round(murk*0.9), 2, 29)/32` |
| Murk < 0 | starfield **hidden entirely** (Bible-documented) |
| In-flight nebula bitmap | **does not exist.** `nëbu` is a *star-map* decoration only |

---

## 1. The star graphic

Bible, spïn reserved IDs (`Nova Bible.txt`, "The spin resource" table):

```
700          Starfield
```

Actual resource (`./nov-list "EV Nova" --type spin`, and raw dump of the 12-byte
spïn record from `Nova Files/Nova Graphics 2.rez`):

```
spïn 700 "Stars" = 02bc 02bd 0005 0005 0004 0004
  SpritesID = 700   MasksID = 701
  xSize = 5   ySize = 5   xTiles = 4   yTiles = 4     → 16 frames of 5×5 px
rlëD 700 "Stars" (1520 bytes) holds the pixels.
```

Frame count is also confirmed at runtime: `FUN_004ad960` (the bulk sprite
loader) stores `xTiles * yTiles` into `sprite+0x54`
(`*(int *)(DAT_00593efc + 0x54) = local_12 * local_14;` at `~0x004ae2xx`), and
the seeder reads exactly that field to pick a frame.

`DAT_00593efc` = the loaded star sprite object (written at `0x004aec53`).

### 1.1 Pixel data (exported with `./nov-export-sprite "EV Nova" --id 700 --frame N`)

Every frame is a **plus / diamond**, never a filled square. Layout (frame 7):

```
 --      --      424242  --      --
 --      181818  C6C6C6  181818  --
 393939  C6C6C6  FFFFFF  C6C6C6  393939
 --      181818  CECECE  181818  --
 --      --      393939  --      --
```

`--` = transparent. Frames 0/1/8/9 are a bare 9-pixel plus (diagonals also
transparent); all other frames are the 13-pixel diamond above.

| frame | centre (2,2) | cardinal (2,1) | diagonal (1,1) | tip (2,0) | opaque px |
|-------|--------------|----------------|----------------|-----------|-----------|
|  0 | 181818 | 101010 | – | 000000 | 9 |
|  1 | 313131 | 181818 | – | 000000 | 9 |
|  2 | 424242 | 212121 | 080808 | 080808 | 13 |
|  3 | 737373 | 313131 | 080808 | 080808 | 13 |
|  4 | 7B7B7B | 393939 | 080808 | 080808 | 13 |
|  5 | 9C9C9C | 525252 | 101010 | 181818 | 13 |
|  6 | C6C6C6 | 737373 | 181818 | 212121 | 13 |
|  7 | FFFFFF | C6C6C6 | 181818 | 424242 | 13 |
|  8 | 101818 | 081018 | – | 000000 | 9 |
|  9 | 422929 | 211810 | – | 000000 | 9 |
| 10 | 394252 | 212131 | 080810 | 080810 | 13 |
| 11 | 9C5A6B | 522129 | 100808 | 100808 | 13 |
| 12 | A57363 | 422929 | 100808 | 100808 | 13 |
| 13 | 949CA5 | 525263 | 081018 | 181829 | 13 |
| 14 | D6BDBD | 946363 | 291018 | 391821 | 13 |
| 15 | FFFFFF | CECE8C | 181810 | 423921 | 13 |

So: **frames 0–7 are a neutral-grey brightness ramp; frames 8–15 are the same
ramp tinted** (8/10/13 blue-grey, 9/11/12/14 red/orange, 15 yellow-white).
There is **no palette lookup and no per-layer colour** — colour is entirely
"which of the 16 sprite tiles did `rand(16)` pick".

Note the opaque **black** (`000000`, `080808`) pixels: the dim frames actively
paint black around the core, so a star is a small dark blob with a bright core,
not an isolated pixel. Reproducing this needs the real sprite, not a point plot.

---

## 2. Data structure

`DAT_005914c8` is a **pointer** to a heap array of 20 records, stride `0x14`.
Allocated/populated by `FUN_004af020` (loop at `0x004af935`–`0x004afa1f`,
`ADD EDI,0x14` / `CMP BX,0x14`):

```
+0x00  void*   sprite instance (created from DAT_00593efc via FUN_00475050)
+0x04  u8      active flag (1 = drawn)
+0x05  u8      (pad)
+0x06  i16     sprite frame index 0..15
+0x08  float   parallax depth  (0.00 .. 0.34)
+0x0c  float   world x
+0x10  float   world y
```

Creation (`0x004af935`+): 20 sprites, each `SetFrame(0)`, `SetVisible(0)`,
tint fields `+0xa4/+0xa6/+0xa8 = 0`, draw proc `0x00470ee0`, then added to
sprite list `DAT_00596d04` via `FUN_00477140`.

> **Do not confuse with the asteroid table.** `FUN_004216b0` / `FUN_00421830`
> operate on `DAT_005912d8`, an array of **16 records of stride `0x24`**, whose
> count comes from `syst + 0x94` = the **Asteroids** field (Bible: "How many
> asteroids to put in the system, from 0 to 16"), gated on `syst + 0x1f4` =
> **AstTypes**. That is the asteroid field, not the starfield. (Confirmed:
> `FUN_00421830` checks `syst+500 == 0 → return`, and uses an `+0x20` active
> byte inside the 0x24 stride.)

---

## 3. Seeding / re-seeding — `FUN_0046ebf0`

Called once per system entry. Callers: `FUN_00489210` (new pilot),
`FUN_0044d371`, `FUN_0044f3d0`, `FUN_00456480` (hypergate travel,
string `"travelled through hypergate to system "`), `FUN_00456ca0`, `FUN_004b4690`.

```c
// 0x0046ebf0
if (syst[playerSyst].murk < 0) { FUN_0046ede0(); return; }   // hide all 20
viewW = port.right - port.left;      // DAT_00596d10 +0x3a - +0x36
viewH = port.bottom - port.top;      // DAT_00596d10 +0x38 - +0x34
count = round(viewH / 600.0 * 20.0); // _DAT_00575868 = 600.0 (double, verified)
for (i = 0; i < 20; i++) {
    star[i].active = 1;                      // NB: set in BOTH branches
    if (i >= count) continue;                // slots >= count keep stale x/y/frame
    star[i].frame = rand(sprite->frameCount);          // rand(16)
    star[i].x = rand(viewW) + camX - viewW/2;          // camX = DAT_005912a0 + 0x18
    star[i].y = rand(viewH) + camY - viewH/2;          // camY = DAT_005912a0 + 0x1c
    star[i].depth = (DAT_005914d7 /*Parallax pref*/ != 0)
                      ? rand(0x23) * 0.01f              // _DAT_00575738 = 0.01
                      : 0.0f;
}
```

Verified in disassembly at `0x0046ec5d`–`0x0046edd6`.

* `rand` = `FUN_004683b0(n)`, a Lehmer/minstd generator (`0x41a7` = 16807,
  seed `DAT_007ccdd8`), returning `(n * (seed & 0xffff)) >> 16` ⇒ uniform `[0, n-1]`.
* `_DAT_00575868` = `0000000000c08240` = **600.0** (double) — verified with `read_bytes`.
* `_DAT_00575738` = `7b14ae47e17a843f` = **0.01** (double) — verified.
* `DAT_005914d7` is the **Parallax Starfield** preference (DITL 18). It is read
  in exactly one place besides the prefs dialog/load/save: this line. Confirmed
  by `list_xrefs 0x005914d7`.
* **Quirk (verified, not a decompiler artifact):** at `0x0046ece2` the
  `i >= count` path also writes `active = 1`. Slots beyond `count` therefore stay
  visible with whatever position/frame they had before. On a 600px-tall view
  `count == 20` so it never bites; on a shorter view it does.

`FUN_0046ede0` = "hide starfield": sets `active = 0` on all 20 (unrolled ×5).
This is the Bible's murk rule:

> **Murk** … "A value less than zero is equivalent to zero murk but also hides
> the starfield."

That sentence is what pins **`syst_runtime + 0xbc` = Murk** and
**runtime syst stride = `0x1fc` (508)** (`IMUL ESI,ESI,0x7f` + `[EBX + ESI*4 + 0xbc]`
at `0x0046ec01`).

---

## 4. Per-frame scroll — `FUN_0046ee50`

Called from `GameLoop` at `0x00417ae8` (also from the two hyper/land transition
functions). Call site, `0x00417aa3`–`0x00417ae8`:

```
dx = DAT_005997c4 - player.x        // DAT_005997c4/c8 = snapshot of player x/y
dy = DAT_005997c8 - player.y        //   taken earlier this frame at 0x004178ca
if (DAT_00596d34) { dx *= 2.0f; dy *= 2.0f; }   // _DAT_005751f8 = 2.0f (verified)
StarScroll(dx, dy);
```

```c
// 0x0046ee50
for (i = 0; i < 20; i++) {
    if (!star[i].active) continue;
    if (star[i].depth > 0.0f) {          // _DAT_005757d8 = 0.0 (double, verified)
        star[i].x -= dx * star[i].depth;
        star[i].y -= dy * star[i].depth;
    }
}
```

Since `dx = prevCam - curCam`, moving the star by `-dx*depth` makes it **follow**
the camera by `depth`. Star positions are world-space and are drawn relative to
the camera, so:

> **apparent screen scroll = (1 − depth) × camera motion.**

With `depth ∈ [0.00, 0.34]` that is **0.66× … 1.00×** of the camera. There are
**no discrete layers** — depth is a continuous per-star random.

With the Parallax pref **off**, every star gets `depth = 0` ⇒ everything scrolls
at exactly 1.00× (a rigid world-locked field), which is the "no parallax" look.

`DAT_00596d34` is a global also consulted by `HandleShip`, `PlayerMovementInput`
and `FUN_0042cbb0`, and it selects between two frame counters in `FUN_0046efb0`.
It is set/cleared in `GameLoop` at `0x00417cfb` / `0x004184c3` / `0x00418551` /
`0x00418571`. **UNVERIFIED:** its exact meaning; behaviourally it is a
"this frame covers two sim ticks, double all motion" flag. Whatever it means for
ships, it applies identically to the starfield.

---

## 5. Per-frame wrap + draw — `FUN_0042e590`

Called from `FrameSimUpdate` at `0x00419063` and from `FUN_00419210` at `0x004192a0`,
in the middle of a run of per-object display updaters
(`…0042cd10, 0042d890, 0042cbb0, 0042e160(explosions), 0042e590(stars), 0042c660, …`).

### 5.1 Murk → brightness

```c
murk = syst[playerSyst].murk;                  // i16 at runtime +0xbc
if (murk == 0) level = 0x20;                   // 32 = full
else { level = round(murk * 0.9);              // _DAT_005753c0 = 0.9 (double, verified)
       if (level > 0x1d) level = 0x1d;         // clamp [2, 29]
       if (level <  2  ) level = 2;   }
```

Then per visible star (`0x0042e6a2`–`0x0042e75c`):

```c
SetVisible(spr, 1);
SetFrame(spr, star[i].frame);
SetDrawProc(spr, FUN_004711e0);
if (screenDepth == 16) {          // DAT_00596d10 + 0xc4
    spr->0xa2 = 0x20;             // alpha = 32/32 (opaque)
    spr->0xaa = 0;
    spr->0xa4 = spr->0xa6 = spr->0xa8 = level;   // R,G,B scale out of 32
} else {                          // 8-bit indexed
    spr->0xa2 = (level == 0x20) ? 0 : level;     // 0 = "no translucency table"
    spr->0xaa = spr->0xa4 = spr->0xa6 = spr->0xa8 = 0;
}
```

Semantics of `+0xa2` (alpha, 0–32) and `+0xa4/a6/a8` (R/G/B scale, 0–32) are
inferred from `FUN_0042e160` (the explosion updater), which computes a
`clamp(…, 0, 0x20)` fade value into `+0xa2` and then writes `0x20` to all four
for a normal fully-lit draw. **UNVERIFIED:** the blitter `FUN_004711e0` itself
was not decoded, so the exact curve (linear multiply vs. table lookup) is not
confirmed — only that 32 = full and lower = dimmer.

**Consequence worth flagging:** with real Nova data (murk values 3, 5, 7, 13,
17, 20, 50, 80), a murk-5 system renders its stars at `5/32 ≈ 16 %` brightness,
while a murk-50 system renders at `29/32 ≈ 91 %`. Low murk dims the starfield
*more* than high murk. That is what the code does; it reads like an engine
quirk, but it is unambiguous in both the decompile and the disassembly
(`0x0042e5f6 FMUL double ptr [0x005753c0]`, `0x0042e62f CMP SI,0x1d`,
`0x0042e63a CMP SI,0x2`).

### 5.2 Wrap

`w = SpriteWidth(spr)` (`FUN_00462390` = `spr->right - spr->left`),
`h = SpriteHeight(spr)` (`FUN_004623d0`). Both are **5** for the star sprite.
`spr->0x1c` / `spr->0x1a` are the sprite's screen left/top **from the previous
frame**.

```c
cx = w/2 + spr->left;                 // sprite centre on screen, last frame
cy = h/2 + spr->top;

if (cx < -2*w)            { star.x += (2*w + viewW); star.y = rand(viewH) + camY - viewH/2; }
else if (cx > 2*w + viewW){ star.x -= (2*w + viewW); star.y = rand(viewH) + camY - viewH/2; }

if (cy < -2*h)            { star.y += (2*h + viewH); star.x = rand(viewW) + camX - viewW/2; }
else if (cy > 2*h + viewH){ star.y -= (2*h + viewH); star.x = rand(viewW) + camX - viewW/2; }
```

Two things a naive `%` wrap gets wrong:

1. the wrap band is the viewport **grown by 2 sprite widths on each side**
   (`viewW + 10`), not exactly `viewW`; and
2. **the perpendicular coordinate is re-randomised on every wrap**
   (`0x0042e800`, `0x0042e866`, `0x0042ea2e`, `0x0042ea80`), so a star never
   re-enters at the same row it left on.

### 5.3 Draw position

```
screenX = trunc(star.x - camX) + DAT_005997b8 - w        // w = 5, sprite width
screenY = trunc(star.y - camY) + DAT_005997ba - h        // h = 5
SetSpritePos(spr, screenX, screenY);        // FUN_00475af0, 0x0042e95a
```

`DAT_005997b8` / `DAT_005997ba` = the viewport centre, written once in
`FUN_004ac380` at `0x004ac4cd` as `round(width * 0.5)` / `round(height * 0.5)`
(`_DAT_00575a88 = 0.5`, verified). Both conversions are the x87 TRUNCATE
idiom, not a round.

> **Corrected (#91) — the earlier note here had the stack shift backwards.**
> The decompiler's `sVar10` (the sprite width) is right. `SUB ECX,
> [ESP+0x20]` at `0x0042e94a` runs with one extra `PUSH EDX` (`0x0042e8f2`)
> live, so the slot is frame-`[ESP+0x1c]` — LOWER, not higher: a live push
> moves ESP down, so `[ESP+n]` reaches `frame+n-4`. The proof is the same
> scratch slot the note originally cited: Y's truncation writes `FIST
> [ESP]` before the push and X's writes `FIST [ESP+0x4]` after it. The Y
> subtrahend is `h` (`SUB EDI,EBX`, EBX = sprite height), and X's is the
> sprite WIDTH — every star sat 5 px right of the original until the code
> followed suit.

So X is centred on the viewport while Y is offset by a whole sprite height —
asymmetric, and probably a copy/paste slip in the original (the explosion
updater `FUN_0042e160` correctly subtracts `w/2` and `h/2`). It matters little
visually because the wrap logic re-centres the distribution within a frame or
two, but it means star Y sits ~2–3 px higher than a "correct" centring.

---

## 6. Streaking / hyperspace

**There is no streak or elongation code.** The star record has no length,
angle, or previous-position field; the draw path is a single 5×5 sprite blit at
an integer position. Speed affects nothing except how fast the field scrolls.

Hyperspace:

* The **Hyperspace Effects** pref is `DAT_005914e0` (DITL 21). Outside the prefs
  dialog / load / save it is read only in `UpdatePlayer` (`0x0044aa95`) and
  `PlayerMovementInput` (`0x0044cf34`).
* The effect it gates is a **full-screen brightness ramp**: `FUN_00467d60(pct, ms)`
  (gamma/brightness set, via `FUN_004f1c70`), driven by the float `DAT_007354a0`.
* `FUN_00467e60` — the per-step effect hook — is a bare `RET` in this CE PE
  (`0x00467e60 RET`). So in the Windows build the hyperspace visual is just the
  fade.
* The two hyper-arrival functions (`FUN_00456480` hypergate, `FUN_00456ca0`)
  call `FUN_0046ebf0` to **re-seed** the field for the new system and
  `FUN_0046ee50` once, nothing else. The starfield is untouched by hyperspace
  apart from that re-seed.

**UNVERIFIED:** whether the Mac original had a non-stub `FUN_00467e60`. This
document describes the PE only.

---

## 7. System background / nebula

### 7.1 `nëbu` is a star-map decoration, not a flight backdrop

Bible, "The nëbu resource":

> "Nëbu resources contain info on the nebulae (or other space phenomena) which
> are displayed **in the background of the star map**. These images don't
> actually have any effect on events in the game, they're just there to look
> pretty."
>
> "…the engine will pick the best nebula image to display for a given **map
> scale** (the map scales used in Nova are 42.1 %, 56.2 %, 75.0 %, 100.0 %,
> 133.3 %, 177.7 %, 237.0 %)."

`nëbu` fields are `XPos/YPos/XSize/YSize` **in star-map coordinates**, plus
`ActiveOn` / `OnExplore`. There is no in-flight nebula bitmap in EV Nova. The
only in-flight "nebula" cues are per-system: `BkgndColor`, `Murk`,
`Interference`, and asteroid types.

### 7.2 `sÿst` fields that touch the starfield

Verified disk layout of `sÿst` (428 bytes) by parsing all 545 stock resources:

| disk off | field |
|---------:|-------|
| 100 | AvgShips |
| 102 | Govt |
| 104 | Message |
| 106 | Asteroids (0–16) |
| 108 | Interference |
| 110…125 | Person ×8 |
| 132 | AstTypes (Sol = `0x000F` = all four metal sizes) — *inferred* |
| **142…145** | **BkgndColor** (`00RRGGBB`; e.g. Alphara/Obatta = `00 19 19 00`) |
| **146** | **Murk** (0–100; 187/545 systems non-zero; values 3,5,7,13,17,20,50,80) |
| 148…427 | Visibility control-bit expression (Pascal-ish string, e.g. Sol `"!(b147 \| b305)"`) |
| 406 | ReinfFleet |
| 408 | ReinfTime |
| 410 | ReinfIntrval |

Runtime record stride is `0x1fc` (508) with Asteroids at `+0x94` and Murk at
`+0xbc` — a consistent `+42` shift from disk for that block.

**UNVERIFIED:** the runtime offset of BkgndColor (`+0xb8` by the same `+42`
shift is plausible but the read site was not located; `0x0046746e` reads
`syst[i] + 0xb8` as an `i16` compared against `-1`, which does not fit a colour).
Bible-side the field is unambiguous, so an implementation should clear the
flight view to `BkgndColor` (0 ⇒ pure black) and draw the 20 star sprites on top.

Starfield interactions, both in `FUN_0046ebf0` / `FUN_0042e590`:

* `Murk < 0` → whole starfield hidden.
* `Murk == 0` → stars at full brightness.
* `Murk > 0` → stars scaled to `clamp(round(murk*0.9), 2, 29)/32`.

---

## 8. Where our `src/` differs from the PE

Our implementation is `draw_stars()` in `src/main.c:1688`, called at
`src/main.c:6535`.

| # | novengine now | PE |
|---|---------------|----|
| 1 | **220 stars** | **≤ 20**, `round(viewH/600 * 20)` |
| 2 | 1-pixel `SDL_RenderDrawPoint` | **5×5 sprite** from rlëD 700 — a plus/diamond with a bright core, opaque black skirt and soft cardinal glow |
| 3 | 2 hard-coded colours: `(100,110,140)` and `(190,200,230)` | **16 sprite frames**, `rand(16)` per star: an 8-step neutral ramp `#181818 → #FFFFFF` plus an 8-step tinted ramp (blue-grey, red/orange, yellow) |
| 4 | positions from a fixed lattice `i*157+13`, `i*89+41` | `rand(viewW)`/`rand(viewH)` around the camera (Lehmer RNG). The lattice makes a visibly regular comb after `% win_w` — this alone probably accounts for most of "doesn't look right" |
| 5 | 2 discrete depths, `0.3` / `0.65` **alternating by index parity** | one continuous `rand(35)*0.01` per star, no layers, no parity pattern |
| 6 | screen offset = `-cam * depth`, so scroll is `0.30×` / `0.65×` | scroll is `(1 − depth)` ⇒ **0.66×…1.00×**. Our near layer is 2× too slow and our far layer 3× too slow; the PE's parallax is a *subtle* ≤34 % spread, ours is a 2:1 spread |
| 7 | `%` wrap on the window rect | wrap band is `viewW + 10` / `viewH + 10`, **and the perpendicular axis is re-randomised on each wrap** |
| 8 | no Parallax pref effect (`nov_prefs.parallax` is parsed but unused in the draw) | pref off ⇒ all depths 0 ⇒ uniform 1.00× scroll |
| 9 | no murk handling | murk < 0 hides the field; murk > 0 dims it to `clamp(round(murk*0.9),2,29)/32` |
| 10 | clears to a hard-coded `(4,6,14)` | clears to the system's `BkgndColor` (`sÿst` disk +142) |
| 11 | draws a **full-screen `nëbu` PICT with parallax** behind the stars (`draw_nebula`, `src/main.c:1299`, called at `src/main.c:6531`) | **no such thing.** `nëbu` is star-map-only per the Bible. This is a pure invention and is the largest visual divergence |
| 12 | scroll derived from the camera position directly | scroll derived from the **per-frame camera delta**, doubled when `DAT_00596d34` is set |
| 13 | star count fixed regardless of window size | scales with view height (`/600 × 20`), capped at 20 |

---

## 9. Address index

| Address | Role |
|---------|------|
| `0x0046ebf0` | `StarfieldSeed` — per-system seed/reseed of all 20 stars |
| `0x0046ede0` | `StarfieldHide` — clears all 20 active flags (murk < 0) |
| `0x0046ee50` | `StarfieldScroll(dx, dy)` — per-frame parallax displacement |
| `0x0042e590` | `StarfieldDisplay` — murk shading, wrap, sprite placement |
| `0x004af020` | allocates the 20 star sprite instances into `DAT_005914c8` |
| `0x004ad960` | bulk spïn loader; loads spïn 700 → `DAT_00593efc` at `0x004aec53` |
| `0x004683b0` | `GameRandom(n)` — Lehmer 16807, seed `DAT_007ccdd8`, returns `[0, n-1]` |
| `0x00462390` / `0x004623d0` | sprite bound width / height |
| `0x00475af0` / `0x00475830` / `0x00475b80` / `0x00475970` | sprite SetPos / SetFrame / SetVisible / SetDrawProc |
| `0x004ac380` | writes viewport centre `DAT_005997b8` / `DAT_005997ba` |
| `0x00417ae8` | `GameLoop` call site of `StarfieldScroll` |
| `0x00419063` | `FrameSimUpdate` call site of `StarfieldDisplay` |
| `0x004216b0` / `0x00421830` | **asteroids** (`DAT_005912d8`, 16 × 0x24) — *not* stars |

| Global | Meaning |
|--------|---------|
| `DAT_005914c8` | ptr → star array (20 × 0x14) |
| `DAT_00593efc` | star sprite (spïn 700) |
| `DAT_005914d7` | Parallax Starfield pref (DITL 18) |
| `DAT_005914e0` | Hyperspace Effects pref (DITL 21) |
| `DAT_005912a0` | player/camera record (`+0x18` x, `+0x1c` y, `+0x74` system index) |
| `DAT_005912b0` | system table, stride `0x1fc` (`+0x94` Asteroids, `+0xbc` Murk, `+0x1f4` AstTypes) |
| `DAT_00596d10` | display port (`+0x34..+0x3a` rect, `+0xc4` bit depth) |
| `DAT_005997b8` / `DAT_005997ba` | viewport centre x / y |
| `DAT_005997c4` / `DAT_005997c8` | previous-frame camera x / y (snapshot at `0x004178ca`) |
| `DAT_00596d34` | "double motion this frame" flag (meaning unverified) |
| `_DAT_00575868` | `600.0` — star density reference height |
| `_DAT_00575738` | `0.01` — depth scale |
| `_DAT_005753c0` | `0.9` — murk → brightness scale |
| `_DAT_005757d8` | `0.0` — depth threshold for scrolling |
| `_DAT_005751f8` | `2.0f` — double-motion multiplier |
| `_DAT_00575a88` | `0.5` — viewport centre multiplier |
