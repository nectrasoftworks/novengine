# NPC AI, governments and dudes — PE reverse

**Date:** 2026-07-29 (pass 2 — supersedes the S2 CRUISE/ENGAGE/FLEE note)
**Confidence:** A (decomp + name tables + DAT reads + Bible cross-check)
**PE anchors:** `AI_Routines` `00401000` · handlers `00402860` (wimpy trader),
`00402bd0` (brave trader), `00402e50` (warship), `004038b0` (warship, govt
patrol variant), `00403de0` (interceptor), `004048a0` (AiType > 4),
`00405120` (defense fleet), `00402980` (carrier fighter) ·
`CalcAIOdds` `004133f0` · order names `FUN_0040db70` · movement-state names
`AIStateName` `0040ddc0` · debug readout `0045f530`.

---

## The two AI fields (pass 1 got this wrong)

PE keeps **two** values per ship, with **separate name tables**:

| Field | Meaning | Names from |
|-------|---------|-----------|
| `ship+0xc8c8` | **order** — what the ship wants | `FUN_0040db70` |
| `ship+0xc8ca` | **movement state** — how it is flying right now | `AIStateName 0040ddc0` |

The debug overlay (`0045f530`) prints them side by side, which is what pins
the mapping: it calls `FUN_0040db70(ship+0xc8c8)` and
`AIStateName(ship+0xc8ca)`. Pass 1 attributed the *movement-state* names to
`+0xc8c8` and invented state meanings from them; every handler below actually
writes **orders**.

### Orders (`+0xc8c8`, name table at `0x0056b010`)

| # | Name | Meaning |
|--:|------|---------|
| 0 | HiJack | idle / decide |
| 1 | GoStel | fly to a stellar |
| 2 | HypOut | leave the system |
| 3 | DefRet | defensive retreat |
| 4 | FightSh | fight a ship (target at `+0x70`) |
| 5 | GoHome | |
| 6 | Wait | nothing to do, hold |
| 7 | Inspect | police scan of the player |
| 8 | JumpIn | arriving |
| 9 | Refuel | busy — handlers return early |
| 10 | FlyPr | fly to parent |
| 11 | HypPr | hyper out with parent |
| 12 | Protect | |
| 13 | Plunder | |
| 14 | UnPlunder | |
| 15 | Repair | busy — handlers return early |
| 16 | AtkAster | attack asteroid |
| 17 | Scoop | |
| 18 | DestSte | destroy stellar |
| 22 | CountWait | busy — handlers return early |

### Movement states (`+0xc8ca`, name table at `0x0056b0a0`)

`LoJack`(0) `KillSpd`(1) `FlyStel`(2) `FlyHypD`(3) `HypJmp`(4) `RunAwy`(5)
`T+F`(6) `Missle`(7) `Dock`(8) `Chase`(9) `Zoom`(10) `ChasSlw`(11)
`FormFly`(12) `JmpPar`(13) `WaitTarg`(14) `Board`(15) `VeerOff`(16)
`AfterBurn`(17) `ChaseSwarm`(18) `ChaseAst`(19) `KillAst`(20) `Scoop`(21)
`AttkStel`(22) `EnterHG`(23)

State 17 `AfterBurn` is how NPCs use the afterburner
([afterburner.md](afterburner.md)).

---

## Dispatch (`AI_Routines 00401000`)

```
if class == 0x2ff            → FX pseudo-ship: decay timer, return
if paused (DAT_00596d3b)     → return
mission AI override (+0xc8d2 → misn AIType 1/2)
if disabled                  → clear orders / skip
frame slicing: the full think runs only when
    DAT_00597992 % DAT_00591184 == ship_index % DAT_00591184
  (otherwise only cheap upkeep runs)
  — resolved (FUN_00432ea0): DAT_00591184 adapts to frame time
  (_DAT_00735448, nominal frames): ≤1.0 → 1, ≤1.3 → 2, ≤1.7 → 4,
  else 8. On-spec hardware N=1: every ship thinks every frame, so the
  engine's think-every-frame IS the PE behavior; slicing is slow-machine
  degradation only. N/A for the engine.
if defensive-fleet index +0x8c != -1     → 00405120
else if class flags2 & 3 and no parent   → 00402980   (carrier fighter)
else switch (AiType +0x88):
    1 → 00402860   2 → 00402bd0
    3 → 00402e50, or 004038b0 when govt flags2 & 0x1000
    4 → 00403de0   >4 → 004048a0
```

Every handler opens with the same two guards: **disabled → return**, and
**order ∈ {Refuel, Repair, CountWait} → return**.

## AiType behaviour (Bible descriptions confirmed against the decomp)

### 1 — Wimpy trader (`00402860`)

- Idle: pick a stellar (`FUN_0040c790`) → `GoStel` with dest at `+0x6c`; no
  stellar → hyper out if able, else `Wait`.
- Shot at (grudge `+0x96` > 0, target set): **`DefRet`**; if its parent is the
  player (`+0x9a == 0`) it regroups with `FlyPr` instead.

### 2 — Brave trader (`00402bd0`)

Same idle logic, but when shot at it compares **per-axis** distance to the
attacker against `0x4e3` (1251 px): closer → **`FightSh`**, farther →
`DefRet` / `FlyPr`. That is the Bible's "fights back, but runs away when his
attacker is out of range".

### 3 — Warship (`00402e50`)

- Grudge check first: govt flags `& 4` (Bible "always attacks player") and
  the wants-target test `00464a90` → `FUN_00410700`, which sets **order 4
  `FightSh`** on the player (plus the përs hail-quote side effects); flags
  `& 0x40` ("never attacks player") clears the target instead. An earlier
  revision of this note misread the branch as the Inspect trigger —
  inspection is the interceptor's buzz plus the proximity scanner
  `00401800` (see [police-scan.md](police-scan.md)).
- If the movement state is `HypJmp`, the order becomes `HypOut`.
- Idle: look for a target (`FUN_0040e020`) → `FightSh`; else stellar / hyper.
- Shot at → `FightSh` unless already retreating or inspecting.
- Target invalid / disabled / boarded → back to `HiJack`, clear target.
- Two retreat rules (below).

### 4 — Interceptor (`00403de0`)

Warship rules plus: it picks a **random** in-system ship to buzz
(`Inspect`, remembering it at `+0x90` so it does not re-scan), parks at a
stellar when it finds no enemies, and drops the inspection when the target
stops being scannable. Person `0x3ff` ships (Captain Hector, the
shareware enforcer — never spawns registered) take an early branch.

### 5+ / defense fleet (`004048a0`, `00405120`)

`00405120` scans all 0x40 ships twice — first only those within
`DAT_00575060`, then any distance — for something hostile to it that is the
player or one of the player's ships, and targets the nearest.

---

## Movement layer (A2 scoping, 2026-07-30)

`FUN_00405590` (1094 lines, called from AI_Routines) is the **order →
movement-state mapper**: it writes `+0xc8ca` from the current order and
context (dozens of transitions recovered in
`docs/re/decomp/00405590_AIMoveExec.c`), and calls two per-frame
helpers when not disabled:

- `FUN_0040d9a0` — **fighter-bay launcher**: finds the ship's weapon
  with type 99 (Bible fighter bay; flag `+0x22 & 0x100` excluded),
  honors the per-weapon reload timer `ship+0xf8+i*200`, stores the bay
  index at `+0x72`, launches via `FUN_0041e640`, plays the bay sound.
- `FUN_00413610` — **system defense-fleet trigger**: when a govt ship's
  odds (`+0xc914`) exceed its government's MaxOdds (`govt+0x60` ×
  `_DAT_00575038`) and the system's defense counter (`syst+0xc4`) still
  has ships, spawns reinforcements.

Interesting transitions confirmed in the mapper: interceptors without
afterburner-capable hulls VeerOff (state 6→0x10 dance); flags2 & 2
(fighter) ships pick RunAwy 5; state 0x17 (AfterBurn) entered from the
chase path; `HypJmp` (4) reached via `FlyHypD` (3) with velocity scaled
`_DAT_00575088`; formation `JmpPar` (0xd) synced to the parent's state.

### State executor `FUN_00408150` (1801 lines, exported) — engine port

`nov_ai_move` now ports the states the engine's NPCs exercise, with the
PE constants:

| State | PE steering (per 30 Hz frame) | Engine |
|-------|-------------------------------|--------|
| 1 KillSpd | retro-face (slack turn+1°); \|v\| ≥ 1.75 px/f → full burn, else half burn + damp ×0.94; \|v\| < 0.35 → damp ×0.95, state 0 | `nov_ai_move_goto` arrival phase |
| 2 FlyStel | aim stellar (slack 5°); thrust when aligned; both axes < 500 px → speed target ×0.25; arrival radius = (9 − min(turn_pf, 8))×8 + 32, then brake ×0.98/frame | `nov_ai_move_goto` |
| 5 RunAwy | heading = bearing attacker→self (slack 20°), full thrust; afterburner ships burn away when the attacker is inside 165 px | `nov_ai_move_flee` |
| 6 T+F | lead-aim (FUN_0043b740; slack 15°); fires via 0040ce00/0040d470 | `nov_ai_move_attack` |
| 16 VeerOff | entered on head-on passes (both axes < 123 px, both headings within 31° of reciprocal, hull mass < 200, coin flip): heading ± 135° by ship-index parity at ×1.5 thrust, back to T+F when aligned within turn×3 | `nov_ai_move_attack` |
| 17 AfterBurn | ×2.75 thrust, speed cap ×1.8; drop to T+F inside 165 px per axis, else 1 %/frame | `nov_ai_move_attack`/`_flee` |
| 3 FlyHypD / 4 HypJmp | fly outward from the system origin (slack 3°); countdown then despawn | traffic HypOut path (churn) |
| 13 JmpPar | mirror parent heading, sync jump; give up after 30 s | open (needs parent linkage) |
| 9 Chase | straight pursuit beyond 200 px per axis (`_DAT_00575160`); closer in, a **velocity-matched intercept** — build the max-speed vector along the target bearing, subtract own velocity and steer along the difference, but only once the velocity heading and the bearing differ by more than 15°. Thrust slack turn + 1° | `nov_ai_move_chase` — used by refuel/repair helpers so they arrive *with* the player instead of overshooting |
| 18 ChaseSwarm | steer at the swarm leader (`ship+0xc906`), thrust within turn + 20° | `nov_ai_move_chase_swarm` — fighters hold station on their carrier inside 200 px |
| 12 FormFly | station-keeping on the parent | goto steering beyond swarm range, ChaseSwarm inside it |
| 7 Missle, 15 Board, 16 VeerOff, 17 AfterBurn | shipped (see above) | — |
| 21 Scoop | scan the pickup table (`DAT_005914a8`, 0x40 slots of 0x28: +0x04 position, +0x14 lifetime, +0x24 live), take the **nearest** live entry, steer at it with the attack slack; when *not* aligned, brake component-wise by accel × 1.75 per frame, clamping each axis at zero | `nov_ai_move_scoop` + a real pickup table: destroyed booty ships spill cargo, pirates fly to it, the player scoops it too |
| 22 AttkStel | steer at the target stellar, fire (`0040d910`) once inside turn + 15° | `nov_ai_move_attack_stellar` (returns the frames PE would shoot) |
| 23 EnterHG | set by the mapper when a ship reaches a hypergate stellar; the transit itself is the dock path, and the steering is the FlyStel arrival | `nov_ai_move_at_hypergate` over the shared goto steering |

`nov_body_step_boost2` carries the per-state thrust multiplier into the
physics step. Remaining A2: parent/fighter linkage (JmpPar, FormFly,
bays via `0040d9a0`), boarding approach (state 15, unlocks the A4
capture-intent clamp), swarm/asteroid states.

## Retreat rules (the earlier "PE exports no odds constants" claim was wrong)

Both live in the warship/interceptor handlers:

1. **Odds retreat.** Gated on govt flag `0x0010` (Bible: "warships of this
   govt will retreat") **and** shields below half max (`DAT_00575038` = 0.5).
   Then, if the government's **MaxOdds** (`govt+0x60`, a float — Bible: 100 =
   1:1, 200 = 2:1) is **less than** the ship's odds (`+0xc914`), the order
   becomes `DefRet`. A per-system defence-fleet lookup can double the
   tolerated odds via `DAT_00575040` (2.0).
2. **Shield retreat.** Threshold comes from the courage class `+0xc8cc`:
   1 → 0.30 × max shields (`DAT_00575048`), 2 → 0.15 (`DAT_00575050`),
   4 → −32767 (never). With a person attached (`+0xc8d0`), the threshold is
   `person+8 × 0.01 × max shields` instead. Requires **no parent** and govt
   flag `0x0010`; orders `HypOut`/`DefRet`/`HypPr` are exempt.

## CalcAIOdds `004133f0`

```
denom = own class Strength + Σ Strength of same-govt live undisabled ships
num   = Σ Strength of enemy-govt ships
      + Σ Strength of any ship targeting me whose order is FightSh
      + player contribution when the player is hostile:
          playerStrength × clamp(DAT_00735444 / (playerStrength × 6400), 1.0, 2.0)
odds  = num / max(denom, 1)          → ship+0xc914
```

The Bible mentions scaling each ship's strength to 30–100 % by current
shields; **1.0.10 does not do that in `004133f0`** — raw class Strength is
summed. Recorded as a deliberate divergence from the Bible text.

---

## gövt resource

Disk layout is the Bible field order as consecutive BE i16, verified against
CE data (Federation id 128: MaxOdds 200 at `+0x16`, Interface 100 / NewsPic
−32768 at `+0x30`/`+0x32`, name string from `+0x34`):

| Offset | Field | | Offset | Field |
|-------:|-------|-|-------:|-------|
| +0x00 | VoiceType | | +0x16 | MaxOdds |
| +0x02 | Flags | | +0x18 | Class1–4 |
| +0x04 | Flags2 | | +0x20 | Ally1–4 |
| +0x06 | CrimeTol | | +0x28 | Enemy1–4 |
| +0x08 | ScanFine | | +0x30 | Interface (<128 → 128) |
| +0x0a | SmugPenalty | | +0x32 | NewsPic (<128 → 9000) |
| +0x0c | DisabPenalty | | +0x34 | name string |
| +0x0e | BoardPenalty | | | |
| +0x10 | KillPenalty | | | |
| +0x12 | ShootPenalty | | | |
| +0x14 | InitialRec | | | |

Relations (Bible): two govts are allied when either lists a class of the
other in its Ally fields; likewise for Enemy. Xenophobes (flag `0x0001`)
treat every non-ally as an enemy. PE runtime table `DAT_005912d0`, stride
`0x88`; the per-govt **ship speed/accel multiplier** at `govt+0x64` is what
`GetMaxSpeed`/`GetAccel` apply to NPCs (audit A1).

## dëde resource

CE-verified layout (dude 128 "Lone Federation Ship": AIType 4, Govt 128,
InfoTypes 0x8000, 13 hulls, probabilities summing to 100):

| Offset | Field |
|-------:|-------|
| +0x00 | AIType (0 = use each ship's inherent type) |
| +0x02 | Govt (−1 independent) |
| +0x04 | Booty flags |
| +0x06 | InfoTypes |
| +0x08 | ShipType × 16 |
| +0x28 | Probability × 16 |
| +0x48 | Flags (0x0100 = no hits either way with the player) |

Ships inherit their dude's AI type and government — this is where NPC
government affiliation actually comes from.

---

## Engine mapping

| PE | Engine |
|----|--------|
| order enum | `nov_ai_order` (`NOV_AIO_*`, PE numbering) |
| AiType dispatch | `nov_ai_decide` per `nov_ai_type` |
| odds retreat | `nov_ai_retreat_on_odds` (MaxOdds ratio + 0.5 shield gate) |
| shield retreat | `nov_ai_retreat_on_shields` (0.30 / 0.15 / never) |
| gövt | `nov_govt` + `nov_govt_allied` / `nov_govt_enemy` / `nov_govt_max_odds_ratio` |
| dëde | `nov_dude` + `nov_dude_pick_ship` (weighted) |
| FOF | `nov_traffic_fof_from_govt` (replaces the ship-id parity heuristic) |
| per-frame | `nov_npc_ai_order_step` → order, then mapped onto the motion state |

Tests: `nov-test-aitype` (per-type decisions + both retreat rules),
`nov-test-govt` (layout, relations, CrimeTol), `nov-test-dude` (layout,
weighted picks).

Residuals — documented, not invented: the movement-state layer is still the
engine's own steering rather than PE's 24 states; frame slicing
(`DAT_00591184`) is not mirrored; carrier fighters, defense fleets and the
Plunder / Scoop / AtkAster / DestSte orders are unimplemented; the per-govt
speed multiplier (`govt+0x64`) is still missing from `GetMaxSpeed` (audit A1).
