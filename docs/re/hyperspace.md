# Hyperspace jump — PE reverse

**Date:** 2026-07-30 · **Confidence:** A for the state machine, timings and
arrival placement (objdump + Ghidra + `.data` reads); **B/C** where marked.

**Everything below lives inside one giant PE function**, `FUN_0044aa70`
(*UpdatePlayer*, `pe-engine-map.md`). Ghidra times out decompiling it, so most
citations are raw addresses from `objdump -d -M intel "EV Nova/EV Nova.exe"`.
Cold/out-of-line basic blocks of the same function live at `0044e…`, `0044f…`,
`00450…`, `00451…`, `00453…` and `004548c0…`; they are **not** separate
functions even though Ghidra names them so.

Supporting functions:

| Address | Working name | Role |
|---------|--------------|------|
| `004619b0` | `AngleOfNeg` | `(dx,dy) → atan2(dy,dx) − 90°`, i.e. **direction of `−(dx,dy)`** |
| `0043b670` | `HeadingFromTo(a,b)` | `AngleOfNeg(a−b)` ⇒ **heading pointing from `a` to `b`** |
| `0043b4a0` | `AddPolar(ang, amt, out)` | `out.x += sin(ang)·amt; out.y −= cos(ang)·amt` |
| `00461930` / `00461970` | sin / cos deg tables `007caba8` / `007cb148` (built at `00461830`) |
| `0043b710` | `Dist2(a,b)` | `dx²+dy²` |
| `0046b210` | `AngDiff(a,b)` | signed shortest angular difference, degrees |
| `0046d080` | `HasFastJump(ship)` | shïp Flags2 `0x0020` **or** owns outfit **ModType 37** |
| `0046df70` | `IsInertialess(ship)` | |
| `004640a0` / `004642e0` / `00463e70` | GetAccel / GetMaxSpeed / GetTurnRate |
| `00465610` | `JumpRadiusSq(ship)` | `(1000 + Σ ModType 23·count)²` |
| `0046efb0` | `WarpUpSoundTicks()` | `DAT_007354c2` if `DAT_00596d34` else `DAT_007354c0` |
| `004d5e10` | `TickCount()` | 60 Hz counter thread (`00865858`) |
| `004d6770` / `004d67d0` / `0046ab00` / `0046aad0` | sound is-playing / stop / play-at-rate / play |
| `00422340` | `PropagateJumpToEscorts(ship)` | copies `+0x50` (countdown) and `+0xa4` (start stamp) to every live escort that is not a carried fighter (`+0x8c` = −1), then calls `FUN_004106b0`, which sets order **HypPr (11)**, clears `+0x96`, and clears the target to −1. The `0xfffe` this row used to describe is a **dead store into the target field `+0x70`** — written and immediately overwritten by the −1 inside `004106b0`. `004106b0` also seeds an idle countdown to 1.0 and stamps `+0xa4` with TickCount, so an escort already winding up keeps its own timing. Ported: `nov_shiprt_propagate_jump` / `nov_shiprt_begin_hyper_follow` |
| `0041af90` | traffic/escort respawn on arrival (uses `+0x50 != 0` as the "this is a hyper arrival" flag) |

Angle convention (verified from the tables at `00461830`: `sin` at `007caba8`,
`cos` at `007cb148`): **0° = up (−y), increasing clockwise, degrees**. Note the
trap: `004619b0` returns the angle of the **negated** vector, so
`FUN_0043b670(a,b)` is "heading from *a* toward *b*", not the other way round.

---

## 1. Player ship fields used

| Offset | Type | Meaning |
|--------|------|---------|
| `+0x18/+0x1c` | f32 | position x, y |
| `+0x20/+0x24` | f32 | velocity x, y (per 30 Hz frame) |
| `+0x38` | f32 | fuel |
| `+0x44` | f32 | heading (degrees) |
| `+0x48` | f32 | commanded speed (inertialess ships) |
| `+0x4c` | f32 | control-loss timer |
| **`+0x50`** | **f32** | **hyperspace timer / phase** (see §2) |
| `+0x68` | i16 | desired heading (steering target) |
| `+0x6a` | i16 | nav mode; **3 = hyperspace destination selected** (set at `0044de28`, `0044dea7`, `0044e200`, `0044e456`) |
| `+0x6c` | i16 | index 0..15 into `syst.links[16]`; `-1` = none |
| `+0x74` | i16 | current system id |
| `+0x76` | i16 | ship class id (stride `0xabc` in `DAT_005912a4`) |
| `+0x86` | i16 | own ship-slot id |
| `+0x94` | i16 | **previous** system id (written on arrival) |
| `+0xa4` | i32 | `TickCount()` when the jump attempt started |
| `+0xc8d4` | i16 | engine-glow counter |
| `+0xc8dc` | i16 | linked ship (tractor beam / docking) |

`syst` table `DAT_005912b0`, stride `0x1fc`: `+0x00` map x (i16), `+0x02` map y
(i16), `+0x0a` `links[16]` (i16), `+0x2a` `spobs[16]` (i16), `+0x90` visited
flag. `spob` table `DAT_005912a8`, stride `0x498`, `+0x34` flags2
(`0x1000` hypergate, `0x2000` wormhole).

`+0x50` sentinel values:

| Value | Meaning |
|-------|---------|
| `-1.0` | idle (set on load / after landing) |
| `0.0` | idle |
| `1.0` | **phase 1** — braking / retro-alignment, held constant |
| `2.0 … 30+` | **phase 2** — in the jump, counts up by `dt` each frame |
| `-999.0` (`_DAT_005755a0`) | transient "arrival in progress" flag, set around the traffic respawn at `0044f8xx` and cleared to `0.0` immediately after |

---

## 2. State machine

### 2.0 Trigger and gate — `0044c1d0` … `0044c4e9`

`DAT_007354a5 = 1` (jump key held this frame). Then, in order:

```
if (+0x6a != 3)                    -> error path 0044c628
if (+0x6c == -1)                   -> error path 0044c628   "You have to select a destination…"
if (+0x50 == -999.0)               -> error path 0044c628   (already arriving)
if (+0x38 fuel < 100.0)            -> error path 0044c628   "Insufficient energy for hyperspace jump."
bl = 1
for i in 0..15:                                              /* 0044c220 */
    s = syst[cur].spobs[i];  if (s == -1) continue
    if (spob[s].flags2 & 0x3000) continue          /* hypergates & wormholes don't count */
    if (Dist2((0,0), pos) <= JumpRadiusSq(ship)) bl = 0
if (+0xc8dc != -1 && +0xc8dc != +0x86) bl = 0      /* held by tractor beam / docked */
if (bl == 0):                                                /* 0044eed5 -> 0044c2e0 */
    if (+0x50 > 0)  keep the running jump going
    else            error beep DAT_0059156c + message, no jump
else:                                                        /* 0044c310 */
    (mission-abort warning text if DAT_0073130c > 0)
    (if +0x50 <= 0: scan for escorts that cannot jump -> warning text + DAT_00591570 beep)
    -> 0044c4da
0044c4da: if (HasFastJump(ship))  -> 0044c4e9   (skip phase 1 entirely)
          else                    -> 0044f020
0044f020: if (|round(vx)| < 2 && |round(vy)| < 2) -> 0044c4e9   (already stopped: jump now)
          else                                    -> 0044f275   (enter phase 1)
```

**Gating summary (deliverable #5):**

* Nav mode must be 3 with a valid hyperlink index (`+0x6c != -1`).
* Fuel `+0x38` **≥ 100.0** (`_DAT_005755a4`; Bible line 4841 "Fuel capacity.
  100 = 1 jump", line 3721 ModType 12 "100 = 1 jump").
* Distance from the **system origin (0,0)** must exceed
  `1000 + Σ (ModType 23 ModVal × count)` pixels — but only if the system
  contains at least one stellar that is **not** a hypergate/wormhole
  (`flags2 & 0x3000`). Bible line 89: "Jump Distance 1000 pixels"; Bible line
  3805 ModType 23 "hyperspace dist mod — amount to increase or decrease the
  no-jump zone's radius by". Note the engine measures to the **system centre**,
  not to the individual planets, even though it iterates the spob list.
* Not held by a tractor beam / not linked to another ship (`+0xc8dc`).
  Bible line 6987; message "Your ship is unable to enter hyperspace while held
  by a tractor beam." (STR# 2002 idx `0x24`).
* Being disabled kills a running jump — see §6.
* Message text (from `Nova Data 5.rez`, STR# **2002**):
  idx `0x24` tractor beam, idx `0x2a` "Can't initiate hyperspace jump - not yet
  far enough away from system center.", plus "You have to select a destination
  before you can start a hyperspace jump." and "Insufficient energy for
  hyperspace jump."

### 2.1 Phase 1 — brake and align (`+0x50 == 1.0`), `0044f275`

Entered only when the ship is **moving** (`|round(vx)| ≥ 2` or
`|round(vy)| ≥ 2`) **and** does not have fast jumping.

```
+0xa4 = TickCount()                      /* 0044f27a  jump-start timestamp   */
+0x50 = 1.0                              /* 0044f280                          */
if (IsInertialess(ship)):                /* 0044f0e3                          */
     +0x48 -= GetAccel(ship) * dt ; clamp at 0
else:                                    /* 0044f127                          */
     +0x68 = HeadingFromTo(vel*100, (0,0))          /* = retro, opposite of v */
     steer-override flag = 1
     slack = max(20.0, GetTurnRate(ship) + 1.0)     /* _DAT_005755e8 = 20.0f  */
     if (|AngDiff(+0x68, round(+0x44))| < slack):   /* 0044f2b6               */
          AddPolar(round(+0x44), GetAccel(ship,&vel), &vel)   /* retro-burn   */
          if (+0xc8d4 < 0x18) +0xc8d4 += 3          /* engine glow           */
     vel.x *= 0.992 ; vel.y *= 0.992                /* _DAT_005755f0 (f64)   */
```

`+0x50` **stays at exactly 1.0** for the whole of phase 1 — the count-up block
at `0044c6de` is skipped while `+0x50 <= 1.0` and the "instant" flag is clear.
Phase 1 ends the frame the rounded per-axis velocity drops below 2, at which
point the gate falls through to `0044c4e9`.

Ships with **fast jumping** (shïp Flags2 `0x0020`, or outfit ModType 37 —
Bible lines 5261 and 3897) skip phase 1 completely: `0044c4da` jumps straight
to `0044c4e9`.

### 2.2 Jump start — `0044c4e9`

```
instant_flag = 1
if (shipclass.flags & 0x2 && !(flags & 0x80) && +0xc8fc > 0) +0xc8fa = -1
                                          /* fold/unfold wing animation, Bible 0x0002 */
if (+0x50 <= 1.0):                        /* 0044c528                          */
     +0x50 = 2.0                          /* 0044c548  -> phase 2              */
     +0xa4 = TickCount()                  /* 0044c554  (re-stamped)            */
     DAT_00596d20 = 1 ; DAT_007cab1c = 0x7fff
     snd = DAT_00596d34 ? DAT_00591554 : DAT_00591550
     if (!isPlaying(snd)):
         DAT_00591a98 = snd
         PlayAtRate(snd, (double)shipclass[+0x44])   /* 0046ab00, pitch = jump speed */
         DAT_007cab18 = 0                            /* "warp-up finished" latch     */
```

### 2.3 Phase 2 — the jump proper, `0044c6de` … `0044c831`

Runs every frame while `instant_flag` is set **or** `+0x50 > 1.0`:

```
PropagateJumpToEscorts(ship)                 /* 00422340                       */
+0x50 += dt                                  /* dt = _DAT_00735448 (f64),
                                                1.0 at 30 Hz                   */
if (!HasFastJump(ship)):                     /* 0044f414                       */
     vel.x *= 0.98 ; vel.y *= 0.98           /* _DAT_005755f8 (f64)            */
if (+0x50 > 30.0 && !isPlaying(snd128) && !isPlaying(snd129)):
     DAT_007cab18 = 1                        /* warp-up sound has finished     */
if (+0x50 >= 30.0 && DAT_007cab18):          /* 0044f486                       */
     DAT_007cab18 = 0 ; play DAT_00591558 (snd 130 "Warp out")
     ==> ARRIVE (§4)
else if (+0x50 > 30.0):                      /* 0044c76f  watchdog             */
     limit = WarpUpSoundTicks() / shipclass[+0x44]
     if (TickCount() - +0xa4 > limit):
          stop the warp-up sound; DAT_007cab18 = 1; play DAT_00591558
```

`_DAT_005755a8 = 30.0f` — the timer threshold. With `dt = 1.0` at 30 Hz this is
**30 frames = 1.0 s minimum**; the real gate is the warp-up sound finishing
(§3).

If neither condition holds and `+0x50 == -999.0`, it is reset to `0.0`
(`0044c833`).

---

## 3. Timing constants and the animation clock

### 3.1 Ship jump-speed factor — shipclass `+0x44` (`004c24c0`)

```
flags(+0x9e8) & 0x0001 -> 0.7          /* Bible: "Slow jumping (75% normal speed)"     */
flags        & 0x0002 -> 1.3           /* Bible: "Semi-fast jumping (125%)"            */
flags        & 0x0004 -> 1.6           /* Bible: "Fast jumping (150%)"                 */
else                  -> 1.0
value *= 1.3                           /* _DAT_00575e90 (f64) */
if (value < 0) value = 0.5
```

So the stored factor is **0.91 / 1.3 / 1.69 / 2.08**. Bible line 5141 lists
75 % / 125 % / 150 %; the code actually uses **70 % / 130 % / 160 %** relative
to the default. The same field is used as the **sound playback rate** for the
warp-up sound and as the animation rate multiplier.

### 3.2 Warp sounds (`004b07d3` … `004b085e`)

| Global | `snd` id | Name (Nova Sounds.rez) | Bytes | ima4 packets | Samples | Rate | Duration (ticks, 60 Hz) |
|--------|----------|------------------------|-------|--------------|---------|------|-------------------------|
| `DAT_00591550` | 128 | `Warp up` | 71 280 | 2094 | 134 016 | 22 050 | **364** (6.08 s) |
| `DAT_00591554` | 129 | `Warp up.x2` | 98 684 | 2900 | 185 600 | 44 100 | **252** (4.21 s) |
| `DAT_00591558` | 130 | `Warp out` | 29 630 | 869 | 55 616 | 22 050 | 151 (2.52 s) |

Durations are cached at `DAT_007354c0[0..1]` as
`numFrames·60 / sampleRate` (`004b0a07`), **pre-seeded to 350 ticks**
(`0x15e`, `004b07e7`) if the resource fails to load — which is a deliberate
approximation of snd 128's 364. Packet/duration figures above were computed
from the resource headers, not read out of the PE; treat them as **B** (the
formula is verified, the decoded frame count is inferred from `ima4`
64-samples-per-packet).

`DAT_00596d34` picks the "x2" variant. It is recomputed every frame in the
game loop (`00417ce6` / `004184b0`):

```
if (isPlaying(snd129))                            DAT_00596d34 = 1
else if ((FUN_00872375(...) & 1) == 0)            DAT_00596d34 = 0
else if (|AngDiff(+0x68, round(+0x44))| > 10)     DAT_00596d34 = 1
else if (isPlaying(snd128))                       DAT_00596d34 = 0
else                                              DAT_00596d34 = 1
```

`FUN_00872375` is a CE hot-patch trampoline that overwrites its argument with
`DAT_00890144` and tail-jumps through import slot `[0xbed5f8]` — **unresolved**
(confidence C). The practical effect is: the longer "x2" warp-up is used when
the ship is still more than 10° off the departure vector.

### 3.3 Effective departure duration

The warp-up sound is played at rate `shipclass[+0x44]`, so it lasts
`L / jumpSpeed` ticks, and the watchdog at `0044c76f` uses exactly that number.
Departure length is therefore

```
t_departure = max(30 frames of +0x50, L / jumpSpeed ticks)
```

| Ship flags | jumpSpeed | snd 128 (L=364) | snd 129 (L=252) |
|------------|-----------|-----------------|-----------------|
| Slow (0x0001) | 0.91 | 400 ticks ≈ **6.7 s** | 277 ≈ 4.6 s |
| default | 1.30 | 280 ticks ≈ **4.7 s** | 194 ≈ 3.2 s |
| Semi-fast (0x0002) | 1.69 | 215 ticks ≈ **3.6 s** | 149 ≈ 2.5 s |
| Fast (0x0004) | 2.08 | 175 ticks ≈ **2.9 s** | 121 ≈ 2.0 s |

---

## 4. The visual effect (deliverable #2)

**There is no sprite stretching and no starfield line-drawing.** The whole
effect is that the *player's position* is advanced enormously each frame while
the camera tracks it, so everything in the system whips past. The code is at
`0044ccaf` … `0044d000` (still inside `FUN_0044aa70`).

```
if (+0x50 <= 1.0) skip                                  /* phase 2 only        */
if (player disabled) skip
A     = HeadingFromTo(syst[cur].map, syst[dest].map)    /* 0044cd7e            */
slack = max(30.0, GetTurnRate(ship))                    /* _DAT_005755a8 30.0f */
if (|AngDiff(A, round(+0x44))| > slack) skip            /* must be aligned     */

L     = WarpUpSoundTicks()
s     = shipclass[+0x44]                                /* jump speed          */
e     = TickCount() - +0xa4
T     = e * s / (L * 0.01)                              /* _DAT_00575560 = 0.01 */
if (s != 0):
     X = DAT_00596d34 ? 1.5 : 1.0                       /* _DAT_005755d0        */
     T -= (X * 35.0) / s                                /* _DAT_00575568 = 35.0 */
if (T <= 0) skip                                        /* lead-in, no motion   */

if (hyperspace-effects pref DAT_005914e0 == 0):         /* 004505e0             */
     DAT_007354a0 = T * 0.3 - 15.0                      /* 0x575628 / 0x575630  */

if (T > 50.0) T = 50.0                                  /* _DAT_005755d8        */
AddPolar(round(+0x44), T * dt, &pos)                    /* 0044cf59 -> 0043b4a0 */
                                                        /* NOTE: &pos, not &vel */
if (+0xc8d4 < 0x20) { +0xc8d4 += 4; clamp to 0x20 }     /* engine glow to 32    */
```

Key numbers:

* `T = 100·e·s / L − 35X/s`, ramping **linearly** with elapsed ticks.
* Motion begins at `e₀ = 0.35·X·L/s²` ticks. Default ship, snd 128:
  `e₀ = 0.35·1.0·364/1.3² ≈ 75 ticks ≈ 1.26 s` after the jump starts.
* `T` saturates at **50.0** (`_DAT_005755d8`), reached at
  `e = (50 + 35X/s)·L/(100·s)` — default ship ≈ 215 ticks ≈ 3.6 s.
* The advance is applied to the **position** in *pixels per 30 Hz frame*, so
  peak displacement is **50 px/frame = 1500 px/s** on top of the normal
  velocity integration. It is an **absolute** number, **not** a multiple of the
  ship's max speed (a fast Nova ship is ~5 px/frame, so this is roughly
  10–15× max speed at peak).
* Total extra distance flown during a default-ship departure ≈ 3 400 px.
* Velocity meanwhile decays by **×0.98/frame** unless the ship has fast
  jumping, and is clamped per axis to `GetMaxSpeed(ship) × 1.8`
  (`DAT_005997bc` / `DAT_005997c0`, written at `00453c13` from
  `_DAT_00575610 = 1.8`; the same constant as the afterburner cap).
* Engine glow `+0xc8d4` ramps to **32** (`0x20`) at +4/frame during phase 2,
  vs. a cap of **24** (`0x18`) at +3/frame during phase 1.
* Ship animation: shïp Flags `0x0002` (extra frames for folding wings) is
  triggered at `0044c515`; Bible line 679 confirms "cycled upon landing, taking
  off, and entering/exiting hyperspace".
* `DAT_007354a0` is a **0..100 level ramp** consumed at the top of
  `FUN_0044aa70` (`0044aac3`): clamped to `[0,100]` while `+0x50 > 0` and fed
  to `FUN_00467e60`; reset to `-1` with `FUN_00467d60(100, 0)` when the jump
  ends. `FUN_00467d60` writes a 16.16 gain to `_DAT_00575878` with an optional
  interpolated ramp — most plausibly the **music/sound volume duck** during the
  jump (`FUN_00467e60` is a stub in this build, so this is **unverified**,
  confidence C). It only runs when the *Hyperspace Effects* preference
  `DAT_005914e0` is **0**, i.e. it is the fallback for players who turned the
  effect off. `FUN_00872384` (called on arrival) likewise zeroes an RGB tint at
  `[0x870064]+0x34` when `DAT_005914e0 != 0` — an arrival colour flash that the
  preference suppresses. The polarity of `DAT_005914e0` vs. the checkbox label
  (`main-menu.md` DITL 21 "Hyperspace Effects") is **not** re-verified here.

---

## 5. Arrival (deliverable #3) — `0044f486` … `0044f97f`

```
DAT_007cab18 = 0 ; play snd 130 "Warp out" (DAT_00591558, vol 0x32)

pos.x = pos.y = 0                                        /* 0044f4cd           */
A   = HeadingFromTo(syst[cur].map, syst[dest].map)       /* 0044f5ae           */
H   = (A + 180) mod 360                                  /* 0044f5b6..0044f5db */
AddPolar(H, 1350.0, &pos)                                /* 0044f5df, 0x575600 */
vel = (0, 0)                                             /* 0044f5e7           */
if (!IsInertialess(ship)):
     AddPolar(round(+0x44), GetMaxSpeed(ship,&vel), &vel)   /* 0044f66d        */
else:
     +0x48 = GetMaxSpeed(ship)                              /* 0044f975        */

+0x94 = old system id ; +0x74 = dest system id
+0x6a = -1 ; +0x6c = -1 ; +0x70 = -1
+0x38 fuel -= 100.0                                      /* _DAT_005755a4      */
… day advance / mission tick / traffic respawn …
+0x50 = -999.0 ; FUN_0041af90(dest, 0) ; … ; +0x50 = 0.0
```

**Exact answers:**

* **Distance from centre: exactly 1350.0 px** (`DAT_00575600`, f32). Not
  random, no jitter.
* **Direction:** `dirvec(A + 180)` where `A` is the heading from the departure
  system toward the destination system **on the galaxy map**. Because
  `dirvec` and `HeadingFromTo` are exact inverses, this is
  `1350 · unit(departure_map_pos − destination_map_pos)` — i.e. you appear on
  the side of the destination system that faces the system you came from.
  Fully deterministic; no randomness anywhere in this path.
* **Heading:** *unchanged* from the departure alignment. Phase 2 only runs
  while the ship is within `max(30°, turnRate)` of `A`, so the arrival heading
  is `A ± 30°`, and `A` points from the arrival point straight at the system
  origin. Nothing writes `+0x44` at arrival.
* **Velocity:** zeroed, then set to **exactly `GetMaxSpeed(ship)` along the
  current heading** (or, for inertialess ships, the commanded speed `+0x48` is
  set to max speed). You arrive at full speed heading for the system centre.
* **Fuel:** `-100.0` per jump.
* Escorts: `FUN_00422340` copied `+0x50` and `+0xa4` to every escort each
  frame of phase 2, so they run the same timeline; on arrival
  `FUN_0041af90` re-spawns them, and the temporary `+0x50 = -999.0` is what
  tells that routine "this is a hyper arrival" (it then staggers the escorts
  using the loop at `0041b0xx`).
* **Multi-jump** (Bible line 3885, ModType 32): the arrival block loops
  `FUN_0046cdd0()` times, re-picking the next system with `FUN_0046b920` and
  re-running the system change, before finishing. Only the *last* hop's
  placement survives.
* System-change bookkeeping seen in the same block: `syst[+0x90] = 1` (visited)
  for both systems, `DAT_005997b4/b6 = syst[dest].map x/y`, `DAT_00734c20[0..999]`
  reseeded from `FUN_004683b0`, `DAT_007353f4 = random + 30`, and the
  first-visit description dialog when `syst[+0x92] == -1`.

---

## 6. Aborting a jump

* Too close to the centre while `+0x50 > 0`: the jump **continues**
  (`0044c2e0`), it is only blocked at initiation.
* `00453bef` (a cold block of `FUN_0044aa70`): stops both warp-up sounds, sets
  `+0x50 = 0.0` and `+0x3c = -1.0`. Reached from the disabled path — message
  "Ship disabled - hyperspace field collapsed." (present in `Nova Data 5.rez`).
* `0044c2fd`: `+0x50 = 0.0` when the gate fails and `DAT_007cab41` was already
  set this frame.

## 7. "Jump ready" notification — `0044d113` … `0044d365`

Runs every frame while `+0x6a == 3 && +0x6c != -1`, using the same
`JumpRadiusSq` test against the system origin. When the player crosses out of
the no-jump zone and has ≥ 100 fuel it plays `DAT_00591570` once (latched by
`DAT_007cab34`), clears the "not far enough" text and shows STR# 2002
"You're well beyond safe hyperspace range - you can initiate hyperjump at any
time."

---

## 8. Constants read this pass

| VA | Type | Value | Role |
|----|------|-------|------|
| `00575538` | f32 | 0.0 | comparisons |
| `00575540` | f64 | 0.0 | comparisons |
| `00575548` | f64 | 100.0 | ×100 when building the retro vector; fuel/jump compare |
| `0057555c` | f32 | 1.0 | phase-1 sentinel; `turnRate + 1` |
| `00575560` | f64 | 0.01 | denominator scale for the stretch progress |
| `00575568` | f64 | 35.0 | stretch lead-in offset |
| `005755a0` | f32 | −999.0 | "arrival in progress" sentinel |
| `005755a4` | f32 | 100.0 | **fuel per jump** |
| `005755a8` | f32 | 30.0 | `+0x50` completion threshold; phase-2 alignment slack |
| `005755d0` | f64 | 1.5 | lead-in factor X for the `Warp up.x2` variant |
| `005755d8` | f32 | 50.0 | **max extra px/frame during the stretch** |
| `005755e0` | f64 | 0.985 | spin damping |
| `005755e8` | f32 | 20.0 | phase-1 alignment slack floor |
| `005755f0` | f64 | 0.992 | phase-1 velocity damping |
| `005755f8` | f64 | 0.98 | phase-2 velocity damping (no fast jump) |
| `00575600` | f32 | **1350.0** | **arrival radius from system centre** |
| `00575610` | f64 | 1.8 | per-axis velocity clamp = maxSpeed × 1.8 |
| `00575628` | f64 | 0.3 | audio ramp slope |
| `00575630` | f64 | 15.0 | audio ramp offset |
| `00575e90` | f64 | 1.3 | global jump-speed scale applied to shipclass `+0x44` |
| `00735448` | f64 | frame `dt` (1.0 at 30 Hz) | integration step |
| `007354c0/c2` | i16 | 364 / 252 (fallback 350) | warp-up sound length in ticks |

Globals: `DAT_00591550/54/58` warp sounds, `DAT_0059156c` error beep,
`DAT_00591570` jump-ready beep, `DAT_007cab18` warp-up-finished latch,
`DAT_007cab34` jump-ready latch, `DAT_007cab41` per-frame handled latch,
`DAT_007354a5` jump-key-held, `DAT_007354a0` 0..100 level ramp,
`DAT_00596d34` warp-up variant selector, `DAT_005914e0` Hyperspace Effects
preference, `DAT_00596d20..26` redraw flags, `DAT_007cab1c` message-state
reset (`0x7fff`).

---

## 9. Not covered / open

* **NPC hyperspace.** NPCs use the same `+0x50` field (reads at `00432ef0`,
  `00433429`, `0043397e`, `004346a0`, `00434d88` inside `HandleShip`
  `00433050`) and AI orders `HypOut`/`HypPr`/`JumpIn` — see `ai-and-npcs.md`.
  Their spin-up/arrival numbers were **not** re-derived here.
* **Days elapsed per jump.** Bible lines 5029–5041 (Mass 1-99 → 1 day,
  100-199 → 2, 200+ → 3) and ModType 22 (`hyperspace speed mod`, min 1
  day/jump). The arrival block calls `FUN_00477c70`, `FUN_004b6b90`,
  `FUN_004b6990`, `FUN_004b6850`, `FUN_00477c40` — and the day advance is in
  **none of them**. Traced since: `004b6990`/`004b6b90` are RGBFore/BackColor,
  `004b6850` is the event pump, and `00477c40`/`00477c70` are SpriteWorld
  layer accessors (they assert `SpriteWorld.c:700`). The day advance is
  `FUN_00466cb0`, called once per day — the auto-abort function
  `FUN_00447d90` runs it in a loop over DatePostInc, logging
  "incrementing date N days … auto-abort post increment".
* `FUN_00872375` (the CE import trampoline feeding `DAT_00596d34`) is
  unresolved.
* `FUN_00467e60` is a stub in this build, so the meaning of the
  `DAT_007354a0` ramp (music duck vs. screen fade) is inferred, not proven.
* Hypergate / wormhole transit is a **different** code path (the land routine,
  `FUN_00457580` + spob flags2 `0x1000` / `0x2000`) and is not part of this
  state machine — see `GHIDRA-BIBLE.md` §7.4.

---

## 10. Addendum — steering during the jump (does the PE turn the ship to `A`?)

**Answer: yes, it is fully automatic, and player turn input is locked out for
the whole jump.** Confidence **A** — every claim below is a raw address from
`objdump -d` of `EV Nova.exe`, not inference.

### 10.1 `+0x68` is written with `A` every frame of phase 2 — `0044eeb3`

The write lives in a block reached from `0044c18a`, which executes **near the
top** of the per-frame player update — *before* the jump gate at `0044c1d0`,
before the phase-2 count-up at `0044c6de`, and before the stretch block at
`0044ccaf`.

```
0044c18a: if (+0x6a != 3)                       -> 0044c195   (skip)
0044ed00: DAT_00597a10 = -1 ; DAT_00597a0e = -1
0044ed12: if (+0x6c == -1)                      -> 0044c195
0044ed1d: if (+0x50 <= 0.0)                     -> 0044c195
0044ed31: if (HasFastJump(ship))                -> 0044edfd
0044ed40: if (|round(vel.x)| >= 2)              -> 0044c195
0044ed9f: if (|round(vel.y)| >= 2)              -> 0044c195
0044edfd: A = HeadingFromTo(syst[cur].map, syst[dest].map)     /* call at 0044eeac */
0044eeb3:     mov WORD PTR [esi+0x68], ax       /* +0x68 = A                      */
0044eeb7:     mov BYTE PTR [esp+0x47], 1        /* steer-override flag            */
0044eebc:     jmp 0044c195
```

* It is **every frame**, not once at phase-2 entry.
* The velocity test at `0044ed40`/`0044ed9f` is **the identical test** that
  promotes the ship out of phase 1 at `0044f020`. So the instant the ship is
  slow enough to enter phase 2, this block starts writing `A`, and it keeps
  writing `A` for every subsequent phase-2 frame (velocity only decays from
  there, ×0.98/frame).
* During **phase 1** the test fails (that is the definition of phase 1), so
  `+0x68` keeps the retrograde value written by the phase-1 block at
  `0044f184`. Ships with fast jumping bypass the velocity test entirely
  (`0044ed3a`) and get `A` immediately.

**This is the piece the port was missing.** The correct sequence is:
phase 1 steers to retrograde and brakes → the frame `|round(v)| < 2`, `+0x68`
flips from retrograde to `A` **and** the jump promotes to phase 2 → phase 2
turns the ship from retrograde to `A` at the ship's turn rate → once inside
`max(30°, turnRate)` the stretch gate at `0044cd9b` opens. The turn is not
instant, and the engine deliberately pays for it: the stretch progress
subtracts a lead-in of `35·X / jumpSpeed` (`_DAT_00575568 = 35.0`), and the
longer `Warp up.x2` sound is selected while `|AngDiff(+0x68, +0x44)| > 10°`.

Nothing else fights the write: the nav-target heading write at `0044c181` is
gated on `+0x50 <= 0` (`0044c0c7`), and the phase-1 retro write at `0044f184`
is only reachable via `0044f275`, which requires `|round(v)| >= 2`.

### 10.2 The turn rule — steer-override branch `0044c923` → `00450086`

Also inside `FUN_0044aa70`. `[esp+0x47]` is the steer-override local (set at
`0044c185`, `0044eeb7`, `0044f188`, `0045007c`, `00450b40`, `00450b82`,
`0045299e` — i.e. shared by every autopilot mode, not jump-specific).

```
0044c8d0: turn = GetTurnRate(ship)                 /* FUN_00463e70, degrees      */
0044c8d7..0044c921:  di = round(turn)              /* integer degrees            */
0044c923: if ([esp+0x47] == 0) -> 0044c92e         /* manual-key path            */

00450086: step = (double)di * dt                   /* dt = _DAT_00735448 (f64)   */
004500f8: diff = |AngDiff(+0x68, round(+0x44))|    /* FUN_0046b210, abs          */
0045011d: if (diff <= step) -> 004548d0 -> 0044c92e         /* no turn this frame */
00450126: if (disabled [esp+0x5b]) -> 004548d7 -> 0044c92e  /* no turn            */
00450131: d = (float)(+0x68) - (+0x44)
00450148:   while (d >= 360.0) d -= 360.0          /* _DAT_00575604 = 360.0f     */
0045016c:   while (d <  0.0)   d += 360.0
0045019a: if (d <= 180.0)  { +0x44 += step ; dir = +1 }   /* _DAT_00575608 = 180.0f */
          else             { +0x44 -= step ; dir = -1 }
0044c980: wrap +0x44 into [0, 360)                 /* _DAT_005755b8 = 360.0 (f64) */
```

Precisely:

* **Rate:** `round(GetTurnRate(ship))` degrees per 30 Hz frame, scaled by `dt`.
  Note the **rounding to whole degrees** at `0044c8d7`.
* **Slack / deadband:** if `|AngDiff| <= step` the ship does **not** turn and
  does **not** snap — the heading simply converges to within one frame's worth
  of turn of `A` and stays there. Combined with the stretch gate's
  `max(30°, turnRate)` at `0044cd9b`, the gate opens well before convergence.
* **Direction:** shortest path, decided by normalising `+0x68 − +0x44` into
  `[0,360)` and comparing against `180.0`. `d <= 180` ⇒ heading increases.
* `dir` (`ebx`, ±1) feeds the banking-sprite accumulator `+0xc8e4` /
  `+0xc8f8` at `0044cb17`…`0044cb5d` (`[esp+0x47]` is re-read at `0044cb49`
  and `00450591` for that purpose only).

### 10.3 Player turn input is disabled for the whole jump — `0044c92e`

```
0044c92e: if (+0x50 > 0.0)        -> 0044c980   /* skip the turn keys entirely */
0044c946: if (disabled)           -> 0044c980
0044c94d: if ([esp+0x47] != 0)    -> 0044c980
0044c954: read turn-left  binding DAT_0059150c    -> 004501f4
0044c96a: read turn-right binding DAT_0059150e    -> 004501f4
```

Both `+0x50 > 0` and the steer-override flag independently suppress the manual
turn keys, so manual steering is dead from the moment phase 1 starts until
`+0x50` returns to `0` after arrival. **Do not keep player turn input live
during phase 2** — that is not what the PE does.

### 10.4 Implementation note for the port

The gate as originally written in §4 is correct, but it must be paired with
the automatic steering. Per phase-2 frame, in this order:

1. If `nav_mode == 3 && link != -1 && jump_timer > 0` and
   (`has_fast_jump || (|round(vx)| < 2 && |round(vy)| < 2)`):
   set `desired_heading = A` and `steer_override = true`.
2. If `steer_override`: turn toward `desired_heading` by
   `round(turn_rate) * dt` degrees along the shortest path, no turn when
   `|AngDiff| <= step`.
3. Suppress player turn keys whenever `jump_timer > 0`.
4. Then apply the §4 stretch gate `|AngDiff(A, heading)| <= max(30, turnRate)`.

With that ordering the gate opens after roughly
`|A − retrograde| / round(turnRate)` frames, which for a 180° flip on a 3 °/frame
ship is 60 frames = 2 s — comfortably inside the ~4.7 s default departure and
just past the ~1.26 s stretch lead-in.
