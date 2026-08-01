# PE fidelity audit — second pass

**Date:** 2026-07-29 (post-R16–R21 commit)
**Rule:** binary logic is the guiding star. A row is **Match** only when the
engine mirrors the PE decision structure, not merely the headline formula.
**Sources:** fresh decomp exports in `docs/re/decomp/` (GameLoop, HandleShip,
AI_Routines, CalcAIOdds, HandleShot, GetMaxSpeed, ThrustVelWriter,
UpdatePlayer) + shipped engine read-only.

Verdicts here supersede older Match claims in `engine-vs-ghidra.md` /
`pe-engine-map.md`; those files carry the same downgrades.

---

## A1. GetMaxSpeed `004642e0` — was Match, now **Close**

PE structure (decomp `004642e0_GetMaxSpeed.c`):

| Branch | PE logic | Engine |
|--------|----------|--------|
| Base | shïp class float @`class*0xabc+0x40` (already /100 scaled on load) | Match (`nov_ship_motion_params`) |
| Player (`+0x86==0`) | base + Σ over 0x200 outfits: owned × ModType==8 ModVal / `DAT_005757b0`; cached in `DAT_007356a4`; recomputed when `DAT_00575744` guard fails | Equivalent-at-rest: ModType 8 baked into class via `nov_port_rebuild_ship` (timing differs, value same iff `DAT_005757b0`==100) |
| NPC | × per-ship float `ship+0x40` — **resolved**: `FUN_004254b0` spawn sets it from `FUN_0046b870(class)` = `(GameRandom(2V+1) + 100 − V) × 0.01` (`_DAT_00575738`), V = shïp **Skill** disk +0x60 → mem +0x9f8, clamp 1..50 | **Match** (`nov_npc.speed_mult` rolled at spawn; `skill_var` parsed) |
| NPC + govt | × govt float @govt+0x64 — **resolved**: gövt loader (004bd3c0) sets it from disk +0x30 (Bible **SkillMult**) × 0.01 (`_DAT_00575e60`), < 1 → 1.0 | **Match** (`nov_govt_speed_mult` applied at dude spawn) |
| NPC linked-target (`+0xc8dc` set, ≠ self) | × `_DAT_00575788` (0.333 board-approach) | **Match** (board steering caps speed ×0.333) |
| Person 0x3ff (`+0xc8d0==0x3ff`) — **Captain Hector**, shareware enforcer (STR# 30000 taunts) | × `_DAT_005757a8` (2.0) | **N/A** — registration nagware; a clean-room engine has no unregistered state, Hector never spawns |
| (player or parent==0) && `DAT_00596d2f`==0 | × `_DAT_005757b8` = **1.5** | **Match**: player in main.c step; player escorts ×1.5 at wing spawn, gated on strict play |
| Disabled-class flag `+0x9e8 & 0x400` | return 0 | n/a (engine handles disabled elsewhere) |
| Epsilon clamp | < `_DAT_00575744` → 0 | Missing (harmless?) |

**A1 complete** (2026-07-30): every multiplier term shipped — Skill
roll, govt SkillMult, linked-target ×0.333 via NPC boarding, player and
escort ×1.5, Hector ×2 flag-gated. Epsilon clamp `_DAT_00575744` is a
denormal guard with no behavioral effect.

## A2. AI_Routines `00401000` — was Match, now **Partial**

PE is an **AiType dispatcher**, not a single state machine
(decomp `00401000_FUN_00401000.c` lines 187–222):

| Selector | PE handler | Nova Bible AiType |
|----------|-----------|-------------------|
| `+0x88 == 1` | `FUN_00402860` | wimpy trader |
| `+0x88 == 2` | `FUN_00402bd0` | brave trader |
| `+0x88 == 3` | `FUN_00402e50`, or `FUN_004038b0` when govt flag 0x1000 | warship (govt patrol variant) |
| `+0x88 == 4` | `FUN_00403de0` | interceptor |
| `+0x88 > 4` | `FUN_004048a0` | (special) |
| parent `+0x9a != -1` | `FUN_00405120` | escort AI |
| fighter-bay flags `+0x9ec & 3`, no parent | `FUN_00402980` | carrier fighter |
| defensive idx `+0x8c != -1` | `FUN_00405120` path | defense fleet |

Plus: AI state pair `+0xc8c8` / `+0xc8ca` with states seen: 4 (attack),
8/10 (disabled-set), 0xb (board/dock parent), 0x13 (random re-roll leave),
0xf/0x11/0x12/0x14 (skip-frame states); frame-slicing — full AI think runs
every `DAT_00591184` frames per ship (`DAT_00597992 % DAT_00591184 ==
index % DAT_00591184`), otherwise only cheap upkeep; type 0x2ff (boom/FX
pseudo-ship) short-circuits at top.

Engine `nov_npc_ai_think`: one CRUISE/ENGAGE/FLEE machine for everyone.
FOF/courage/odds fields exist but AiType personalities are flattened.

**Partial needs:** RE the four-plus handler functions; then per-AiType
behavior in engine (T5.a work; census has the addresses above).

## A3. CalcAIOdds `004133f0` — **Match** (sixth pass, 2026-07-30)

Full decomp exported (`docs/re/decomp/004133f0_CalcAIOdds.c`):
`odds = hostile / max(self + allies, 1)` at `ship+0xc914` with

1. **Player term:** when hostile to the player, add player class
   Strength × clamp(`DAT_00735444` rating / (shïp-128 Strength × 6400),
   1.0, 2.0) — `_DAT_005750d8` = 1.0, `_DAT_005751a0` = 2.0d,
   `_DAT_00575040` = 2.0f. Rating = Σ Strength of kills (FUN_0046f1e0).
2. **Ally pool** = allied governments (`FUN_0046bc90`), skip disabled.
3. **Hostile pool** = enemy governments (`FUN_0046bdf0`) or any ship
   targeting self with order FightSh.

Engine: `nov_traffic` odds now pool by `nov_govt_allied/enemy` (FOF
fallback for independents), accumulate `rating_points` per kill, and
add the rating-scaled player term (`nov_traffic_set_player_info`).

## A4. HandleShot `00435830` — integrator **Close**; damage core **Match** (2nd pass)

`FUN_004192d0` (ApplyShotDamage) decompiled and compared; engine
`apply_damage_ship` rewritten to PE semantics (commit tracked in R3):

| PE rule (004192d0) | Engine |
|--------------------|--------|
| energy damage only ever hits shields | Match |
| shields go negative, floored at −MaxShield × 0.1 (`_DAT_00575208`) | Match |
| mass damage hits armor only once shields ≤ 0 | Match |
| weap flag 0x0020 pass-through: mass straight to armor, energy skipped | Match (`NOV_WEAP_FLAG_PASS_SHIELDS`, parsed @+28) |
| knockback Δv = Impact / ship Mass, shot→ship, then \|v\| ≤ GetMaxSpeed — player with afterburner lit clamps to ×1.8 (`_DAT_00575218` double = 1.8) | Match (NPC path clamps to class max; player path clamps to passed cap incl. ×1.5/×1.8 — body step no longer clamps coasting) |
| knockback suppressed while hyper countdown active (`ship+0x50 > 0`; idle = −1.0) | Missing (engine NPCs have no in-system jump spin-up state) |
| weapon can't-disable snap-back: shot that would newly disable + flag → armor := MaxArmor × (0.3333 or 0.1 if class `+0x9e8 & 0x10`) + 1.0 (`_DAT_00575238/208/230`) — confirms disable thresholds ⅓ / 10 % | Thresholds Match (`nov_ship_disable_armor_frac`); snap-back Missing (no can't-disable weapon flag parsed) |
| tractor: Impact < 0 pulls, dead zone 50 px per axis (`DAT_0057522c`) — live in CE data: weap 171 "Flower of Spring" Impact −5 | **Match** (both hit paths pull toward the shot; dead zone honored) |
| capture-intent guard (param_9): per-shot/beam flag (shot +0x11 / beam +0x20) set at fire time from the attacker's board intent; ApplyDamage also re-derives it via `FUN_00415e80` on the shooter or its escort owner | **Match** (booty-flagged shooters floor victim armor at 1.0; NPC boarding shipped) |
| param_10 "just-disabled snap-back" (armor := max×frac+1): only caller passing 1 also passes −32000 damage, which can never *newly* disable — branch is effectively dead in PE | N/A (dead code; documented) |
| player hit consequences: per-system legal record `FUN_00466fc0(syst, gov, 1/3, misn)`, grudge +0x96, damage accumulator +0xc910 ×1.75 | Partial (engine pilot.legal MVP) |
| attacker person==0x3ff damage ×2/×3/×5 by `DAT_0059799e` tier | **Resolved: Captain Hector** (shareware enforcer; përs slot 0x3ff). Tiers 41–60/61–90/>90 of `DAT_0059799e` = nag-escalation counter; kill taunts STR# 30000 idx 8+rand(6); kill credit skipped for him (`+0xc8d0 < 0x3ff` gate). N/A for the engine — no unregistered state |

Confirmed in integrator (keep):
- Blast on expiry: square AABB `|dx|<=R && |dy|<=R`, R = weap `+0x18`;
  flag `+0x20 & 0x8000` selects real blast vs FX-only.
- Blast immunity: shïp class flag `+0x9e8 & 0x400` excluded.
- Owner immune to own blast unless weap flag `+0x20 & 0x100` (hurt self).
- Guided (type 1): target validity, sub-munition `+0x22 & 0x400`,
  proximity arm delay `_DAT_005754c0` (seconds before it can hit).
- Frame anim via FrameRate `+0x72`; trail/puff spawn from `+0x60`.
- Type 9 (beam-ish) forces target -1.

**Third pass (2026-07-30):** full decomp exported to
`docs/re/decomp/004192d0_ApplyDamage.c`. Constant block `005751f0`
re-read: 60.0 d, 0.1 d @208, 1.8 d @218, 50.0 f @22c (tractor dead
zone), 1.0 d @230, 0.3333 d @238; `_DAT_005751fc` is a **float 0.0**
threshold (not a double). `ship+0x50` identified as the hyperspace
countdown timer (idle −1.0; HandleShip `00433050` jump path). Player
knockback clamp implemented engine-side with afterburner-aware cap.

**Fourth pass (2026-07-30):** beam-hit resolver `0042f270` exported
(`docs/re/decomp/0042f270_BeamHits.c`) — beams call ApplyDamage with
impact = weap mem+0x10, mass +0x2, energy +0x4, pierce = flags&0x20,
no-kill = beam+0x20; param_8 = (shooter's target == victim). Tractor
implemented (weap 171 live). Remaining: `FUN_0046f3f0` compare;
capture-intent flag once NPC boarding exists.

## A5. HandleShip `00433050` — Match rows stand, three gaps

Confirmed Match: thrust writer call gating (`FUN_0046df70`), position
integrate `pos += v*dt` when not paused, damp `_DAT_00575448` on disable.

Gaps:

1. **Damp also hits spin** `+0x48` (turn rate), not just vx/vy. Engine
   bodies have no persistent spin state (turn is a per-frame command,
   zeroed while disabled) — equivalent behavior, N/A.
2. **Banking — shipped (2026-07-30):** the flag word is the shän
   Flags (0x0001 = extra sets are banking art); the accumulator
   `+0xc8e4` ramps ±1/frame toward ±8 (`_DAT_005754a8`/`_DAT_005754b4`)
   and selects the bank row (`+0xc8f8`). Engine: `nov_body.bank` ramps
   in the physics step; `nov_shan_bank_row` (engage at half deflection,
   set 1 left / 2 right) shifts both the player's and NPCs' sprite
   frames. **Correction (Bible-verified):** the flag word is the shän
   Flags and `0x0002` is *not* a spin — it animates moving parts
   (folding wings) on landing/takeoff/hyperspace, and `0x0001|0x0002`
   means banking art **plus** engine glow whenever turning. The
   sequenced animation is `0x0008`, paced by AnimDelay in 30ths of a
   second. All three now implemented (`nov_shan_seq_set`,
   `nov_shan_glow_on_turn`) with tests; `0x0010` stops NPC animation
   while disabled. Remaining shän flags (0x0004 KeyCarried set, 0x0020
   / 0x0040 disabled-sprite hiding, 0x0080 unfold-while-firing, 0x0100
   skew correction) are documented in `nov_shan.h` and open.
3. **Fuel/recharge — verified fifth pass (2026-07-30):**
   - Ship loader: mem+0x50 ← disk +0x10 ShieldRech × 0.001
     (`_DAT_00575e78`), mem+0x54 ← disk +0x36 **ArmorRech** × 0.001,
     mem+0x34 ← disk +0x5e **FuelRegen** (frames per unit). Engine's
     rech/1000 per 30 Hz frame formula confirmed exact; **armor_rech was
     never parsed** (always 0) — fixed, plus `fuel_regen` field.
   - `00463680` GetShieldRech: player adds ModType 5 × ModVal × 0.001
     (cached); NPC **AiType 5 escorts ×1.333** (`_DAT_00575760`).
     Engine: NPCs now recharge each frame when not disabled; wingmen
     get the 1.333.
   - `004638e0` GetArmorRech: 0 while disabled; player adds ModType
     **29** boosters — engine parses + applies ModType 29.
   - `GetFuelRegen 00463b30`: rate = 1/FuelRegen per frame when class
     flags2 & 8 (fuel scoop) or ship is any NPC; player ramscoops =
     ModType **18**, each 1/ModVal per frame. Engine:
     `nov_pilot_fuel_regen_rate` + space-tick accumulator (player).
     NPC fuel is untracked in the engine (their jumps don't spend it).
   - `GetCloakFuelDrain 00464db0`: ModType **17** cloak, ModVal
     nibble-packed. Corrected: `00464db0` reads `(val>>4)&0xf` (verified
     at `00464df9`), but the nibble that actually drains fuel is
     `(val>>8)&0xf`, read by `FUN_00465090` — HandleShip calls it at
     `0043428f`, refuses the cloak when fuel is below it, and subtracts
     it scaled by `0.0333`. What the `>>4` nibble feeds is still open.
     **Since implemented**
     for NPCs: `nov_npc.has_cloak` / `cloak` / `cloak_dir` with
     `nov_npc_cloaked` reproducing IsCloaked `0046c7a0`, and both target
     selectors skipping cloaked ships. Still open: the *player* has no
     cloak, and the fuel half of the nibble has nothing to drain because
     NPC fuel is untracked (above).

## A6. Shot damage / disable — audit queue (Ghidra live)

Priority export list for the next deepen pass:

| Addr | Role guess | Why |
|------|-----------|-----|
| `004192d0` | ApplyShotDamage | A4 damage order |
| `0046f3f0` | Hit FX / knockback | A4 |
| `00402860/00402bd0/00402e50/004038b0/00403de0/004048a0/00405120/00402980` | AiType handlers | A2 |
| `0040faa0` / `0046bc90` / `0046bdf0` | hostility/ally tests | A3 |
| `00463550/004637a0/00463680/004638e0/00463a20/00463b30/00464db0/00465090` | stat getters (shield/armor/recharge/fuel) | A5 |
| `0046df70` | CanThrust (afterburner gate?) | R5 |
| `00463e70` | GetTurnRate | turn formula verify |
| `004640a0` | GetAccel(?) | thrust chain |

---

## Status summary after this pass

| Root | Old | New |
|------|-----|-----|
| GetMaxSpeed | Match | **Close** (NPC multiplier chain missing; player 1.5× shipped) |
| AI_Routines | Match | **Partial** (AiType dispatch flattened) |
| CalcAIOdds | Match | **Close** (pool rules + player scale; engine FOF pools are the model stand-in until gov relations land) |
| HandleShot | Match→Close | damage core **Match** (004192d0 verified + implemented); integrator chrome Close |
| HandleShip | Match | **Match** (3 noted gaps: spin damp, banking, fuel rates) |

## Third pass (same day, /goal review)

Every claim marked this session was re-reviewed against the binary:

| Item | Verdict | Action |
|------|---------|--------|
| R16 main menu | was chrome-guesswork | full RE ([main-menu.md](main-menu.md)); engine rebuilt to PE logic (rollover 607, tick rates, press tracking, stay-at-menu flow, pilot panel) |
| R3 damage | claim unbacked | 004192d0 decompiled; engine damage order rewritten + tests |
| R19 radar | over-colored | IFF gate (ModType 14) + density blips implemented |
| R5 afterburner | — | verified + shipped earlier this session |
| R18 spawn | claim scoped to call sites | holds; PE continuous arrivals = T5.b8 (open) |
| R20 dësc | Bible grammar + CE fixture + tests | holds without PE decompile (data-driven) |
| R21 shipyard Avail | CE +108 data-verified + tests | holds; Require offsets still Close |
| R17 escort form-up | Close | unchanged; PE escort AI handler `00405120` is the next deepen target |


---

## Fourth pass — gameplay systems sweep (same session)

Goal directive: treat every gameplay RE claim as suspect. Each row below was
re-derived from the binary, not from the previous notes.

| System | Previous state | Verdict | Now |
|--------|----------------|---------|-----|
| **AI (A2)** | "AiType dispatch flattened", state names attributed to `+0xc8c8` | **wrong mapping** — the names belong to `+0xc8ca`; `+0xc8c8` is a separate *order* enum | Full order enum + per-AiType handlers + both retreat rules ([ai-and-npcs.md](ai-and-npcs.md)) |
| **Odds retreat (A3)** | "PE does not export odds→FLEE constants" | **wrong** — govt **MaxOdds** (`govt+0x60`) vs `+0xc914`, gated on shields < 50 % | `nov_ai_retreat_on_odds` |
| **Governments** | no module at all | missing backbone | `nov_govt`: full gövt layout, Bible ally/enemy classes, CrimeTol, MaxOdds |
| **Dudes** | first-ship-only helper | ignored AIType/Govt/Booty/probabilities | `nov_dude`: weighted hull pick, govt + AI type inheritance |
| **FOF** | ship-id parity heuristic | invented | derived from government relations |
| **Legal record** | single `pilot.legal` int | PE keeps **one record per system** that propagates | `nov_legal` + NOVP v4 ([legal-record.md](legal-record.md)) |
| **Boarding** | "clean-room odds" 20–60 %, invented loot | invented | PE danger gamble + real loot and capture formulas ([boarding.md](boarding.md)) |
| **Trade** | "mult ≈ 1.25" | incomplete — 1.10 for criminals, 1.50 wide-spread | `nov_trade_mult`, legal-aware pricing |
| **Weapons** | every weapon a forward gun, no ammo model | incomplete | Bible guidance modes, turret aiming, ammo kinds |
| **Mount limits** | MaxGun/MaxTur parsed but unused | missing | purchase refused without a free mount |

### Still open (documented, not invented)

- `govt+0x64` per-government speed/accel multiplier: read site known
  (`GetMaxSpeed`/`GetAccel`), source of the value not yet found — A1 remains
  **Close**.
- PE's 24 movement states (mapper `00405590` exported and scoped; the
  engine steering layer is the remaining gap). Frame slicing resolved:
  `DAT_00591184` is frame-time-adaptive (`FUN_00432ea0`: ≤1.0 nominal
  frame → 1); at full rate every ship thinks every frame — engine
  behavior already matches, N/A.
- Beams, point-defence auto-fire, fighter bays (guidance 0/3/9/10/99 are
  classified and excluded from the projectile path, not yet simulated).
- Ammo *consumption* wiring (semantics done; inventory decrement pending).
- NPC hyper arrivals/departures; escort formation matrix (R17).
- Police ScanFine / smuggling checks; hailing (R22).
