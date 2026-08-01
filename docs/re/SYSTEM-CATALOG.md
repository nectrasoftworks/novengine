# Adversarial PE system catalog (EV Nova CE)

**Date:** 2026-07-29 (PE catalog → `src/` comparison)  
**Method:** Terminal census + Ghidra decomp under `docs/re/decomp/` + Ambrosia Nova Bible + CE resource scan.  
**Rule:** Clean-room only — decomp is reference; never paste into `src/`.  
**Map:** [pe-engine-map.md](pe-engine-map.md) · scorecard [engine-vs-ghidra.md](engine-vs-ghidra.md)

Each section: PE anchors (census **doc** unless `skip:*`) · clean-room rules · engine status · unknowns.

---

## 1. Flight / motion + land

| Item | PE / Bible | Engine |
|------|------------|--------|
| Tick ~30 Hz | Bible + recharge wording | `NOV_TICK_HZ` **Match** |
| Speed/100, Accel/10000, Turn×3 | GetMaxSpeed `004642e0`; ship load `004bd3c0` | **Match** |
| Land AABB, \|v\|≤0.75/frame, R=width×1.75 | TryLandOrDock `00457580`, GetStellarSpriteSize `00462410` | **Match** |
| Approach 250, dwell | PE timer `0x2ee` uninhabited; land dwell | Approach **Match**; dwell **Close** (R11, 0.5s) |
| Integrator | HandleShip `00433050` + ThrustVelWriter `0043b020` | `nov_body_step` / `nov_body_thrust_write_pf` **Match** (R1) |
| Frame orchestration | GameLoop `00417600`, FrameSimUpdate `004186b0` | `main.c` loop **Close** |
| Player frame | UpdatePlayer `0044aa70` | `main.c` input/fire/land **Close** |

**Notes:** `docs/re/physics-and-landing.md`, `GHIDRA-BIBLE.md` §5–8, `functions/GAME-LOOP.md`.  
**Closed (R1):** FUN_0043b020 named; DAT_005754ac=4.0; disabled damp 0.995.

---

## 2. Combat projectiles + hits

| Item | PE / Bible | Engine |
|------|------------|--------|
| weap disk fields | Bible + `nov_weap_parse` | **Match** parse |
| Energy→shields, mass→armor | Bible / GHIDRA-BIBLE §11.3 | **Match** |
| Gun exits + inaccuracy | shan + Bible | **Match** |
| Projectile step+hit | HandleShot `00435830` (pool 0x80×0x48) | `nov_combat_step` + `apply_hits` ABS AABB **Match** (R3) |
| Escort pool hits | fleet AI + player team | `apply_hits` pilot+role=1 **Match** (campaign) |
| Escort form-up | parent +0x9a; PE slot matrix open | `nov_escort_formup_point` **Close** (R17) |
| System traffic | syst dudes | `nov_traffic_spawn_system` wired **Match** (R18) |
| Radar FOF | — | friendly green / hostile red **Match** (R19) |
| Main menu | PE splash 131 + title 8000 + spïn 600–610 + cölr128 + `00486ed0` | `nov_menu_*` + MODE_MENU **Match** (R16) |
| dësc bit dual-string | Bible `{bN}` | `nov_desc_expand` **Match** (R20) |
| Shipyard Availability | CE +108 | tech + bits gate **Match** (R21) |
| Radio / hail | `FUN_00454910`, STR# 3000/3001, DLOG 1007 | **Close** (R22 closed; `nov_hail.c` + comms dialog) |

**Notes:** `docs/re/escorts.md`, combat in `nov_traffic.c` / `nov_combat.c`.

---

## 3. NPC AI / FOF / odds

| Item | PE | Engine |
|------|-----|--------|
| Loop labels AI / calc AI odds | FrameSimUpdate slots; GameLoop | cited; odds field + formula **Match** (R6) |
| States CRUISE/ENGAGE/FLEE | AI_Routines `00401000` | `nov_npc_ai_think` **Match** |
| FOF hostile/friendly | clean-room + PE branches | **Match** |
| Flee armor/max < courage | PE courage (bible / AI_Routines) | **Match** armor-flee only |
| Odds ratio write | CalcAIOdds `004133f0` (census **doc**) | **Match** `nov_ai_calc_odds` → `npc.odds` |

**Notes:** `docs/re/ai-and-npcs.md`.

---

## 4. Escorts / fleet

| Item | PE | Engine |
|------|-----|--------|
| Max 6 hire | `00468920` | **Match** |
| Bar hire path | `0047c8e0` item5 → shipyard | **Close** |
| Escort dialog DLOG 1012 | `00446150` (`0x3f4`, PICT `0x2145`) | **Close** LAND_ESCORTS + dismiss |
| Wingman ENGAGE + fire player team | HandleShip + hire | **Match** |
| apply_hits escort pools | — | **Match** |
| Hyper respawn | clean-room | **Match** |

**Notes:** `docs/re/escorts.md`, decomp `00468920`, `00446150`, `0047c8e0`.

---

## 5. Missions

| Item | PE / disk | Engine |
|------|-----------|--------|
| Cargo pick/drop | `004438d0`, CE cargo@16–22; PickupMode BOARD | **Match** (START/TRAVEL/BOARD via accept or `note_boarded`) |
| ShipGoal @38, CanAbort@66, TimeLimit@68 | CE scan + Bible | **Match** |
| Kill / escort goals | ShipGoal 0/3 | **Match** MVP |
| Disable / board goals | ShipGoal 1/2 | **Match** MVP (`special_quota` + role=2) |
| AvailBits test @0x5c | Bible grammar + CE | **Match** eval+gate |
| AvailRecord @4 / AvailRating @6 | Bible + CE BE i16 | **Match** legal/rating gates |
| OnAccept @0x25a, OnSuccess @0x359, OnFailure @0x458, OnAbort @0x557 | CE scan | **Match** apply via `nov_misn_world` |
| OnRefuse @0x15b | CE scan + Bible | **Match** `nov_misn_refuse` (CE 129→b511) |
| World ctx store/syst/spob/cal on all On* | clean-room | **Match** (lifecycle matrix + CE S797) |
| Special ship spawn | Bible ShipSyst/Dude @34–40 | **Match** MVP (`nov_misn_spawn_specials`) |

**Notes:** `docs/re/mission-goals.md`, `docs/re/control-bits.md`.  
**PE:** `0043f100` begin, `004438d0` cargo, `00442510` offer (census **doc**).  
**Tests:** `nov-test-misn` On* × b/G/D matrix; CE 129→S797; Accept/Abort/Failure S797; OnRefuse.

---

## 6. Control-bit expressions

| Item | Source | Engine |
|------|--------|--------|
| 10000 bits b0–b9999 | Bible | `NOV_BITS_MAX` **Match** |
| Test: bN ! & \| () G P O E | Bible | `nov_bits_eval_ctx` **Match** |
| Set: bN !bN ^bN R() S G D K X A F… | Bible | `nov_bits_apply_ctx` **Match** |
| PE VM address | `FUN_00447f20` validate → `FUN_00449020` evaluate; set `FUN_00448020` → `FUN_00449370`; bits `DAT_005914cc` | **Match** (R4 closed 2026-08-01) |

**Notes:** `docs/re/control-bits.md`.

---

## 7. Outfits / shipyard / trade

| Item | PE | Engine |
|------|-----|--------|
| Price 0x200 / mass 0x400 | OutfitPrice `0046e910` / OutfitMass `0046e950` | **Match** |
| Buy/sell 50%, trade-in 25%+50% | OutfitShopDialog `0048ea70`, ShipEconomyLoad `004bd3c0` | **Match** |
| Rebuild flight from inv | `0048ea70` path | **Match** |
| Trade levels 1.25 | `00469d30`, `0048c730` | **Match** |
| Outfit Availability / OnPurchase / OnSell | CE @0x2e/@0x12e/@0x22e | **Match** |

**Notes:** `docs/re/outfits-flight.md`.

---

## 8. Port UI dialogs

| Screen | PE | Engine |
|--------|-----|--------|
| Hub 1000/8500 | `004cf760` family | **Close** (service hit; leave DITL audit chrome) |
| Trade 1001/8510 | `0048c730` | **Close** |
| Outfit 1002/8502 | OutfitShopDialog `0048ea70` | **Close** (list+buy+Availability/OnPurchase) |
| Shipyard 1004/8501 | `00492f30` | **Close** |
| Mission BBS 1006/8505 | `0043c470` | **Close** (offers+AvailBits/Record/Rating) |
| Offer 1016 | `00442510` | **Close** (accept/refuse → OnAccept/OnRefuse) |
| Bar 1013/8503 | `0047c8e0`+`004a2810` | **Match** layout |
| Gamble 1023 | `0047dc50` | **Close** (MVP; card art non-goal) |
| Holovid | `0047d180` | **Close** |
| Player info 1017 | `00499c10` | **Close** (text float MVP) |
| Escorts 1012 | `00446150` | **Close** LAND_ESCORTS list+Dismiss |
| Map 2000 | `004a3aa0` | **Close** (galaxy map MVP) |

**Notes:** `docs/re/port-ui-s10.md`, `decomp/PORT_DIALOGS.md`. Pixel chrome / DITL leave polish is Close-with-note (non-goal).

---

## 9. Hyper / map

| Item | PE | Engine |
|------|-----|--------|
| Fuel 100/jump | Bible | **Match** |
| Hyperlinks | syst | **Match** |
| Galaxy map | — | **Close** |
| JumpIn multi-day chrome | string JumpIn | **Close** (instant) |
| Hypergate dest UI | §17 open | L→hyper list **Close** (R2) |

---

## 10. Boarding

| Item | PE | Engine |
|------|-----|--------|
| Board flow | `00482940` DLOG 1011 | **Close** B-key + odds |
| Disable threshold | Bible 33% / Flags 0x0010 → 10% | **Match** |

**Notes:** `docs/re/boarding.md`.

---

## 11. Pilot save / load

| Item | PE | Engine |
|------|-----|--------|
| CE pilot file format | RE incomplete | **RE-first** (R10; format not fully exported) |
| Multi-session pilot state | clean-room NOVP v2 | **Match** cash/ship/bits/cargo/escorts/legal/rating/active missions |
| Debug fuel dump | DebugDumpFuel `004ca2c0` | **Close** non-goal (no pilotlog) |

**Notes:** `docs/re/pilot-save.md`.

---

## 12. Audio

| Item | PE | Engine |
|------|-----|--------|
| Loading sounds path | strings | cue counters **Close** (MVP) |
| Full snd decode / mixer | — | **RE-first** / non-goal (no complete PE mixer table) |

**Notes:** `docs/re/audio.md`.

---

## 13. Profiler (PE debug)

| Item | PE | Engine |
|------|-----|--------|
| ProfileRegister/Begin/End | `0046fde0` / `0046fe20` / `0046fe80` | **Close** non-goal |

---

## Bible §17 locator status

| # | Locator | Status |
|---|---------|--------|
| 1 | Per-frame ship integrator | **Match** — HandleShip + ThrustVelWriter `0043b020` (R1) |
| 2 | Hypergate destination UI | **Close** — hub opens hyper list (R2) |
| 3 | Projectile step+hit | **Match** — HandleShot ABS AABB + damage order (R3) |
| 4 | Control-bit VM address | **Closed 2026-08-01** — `00447f20` / `00449020` / `00448020`, cited in `src/nov_bits.c` |

---

## Changelog

| Date | Change |
|------|--------|
| 2026-07-29 | PE catalog → src comparison; pe-engine-map; residual gap split; census-terminal wording |
| 2026-07-29 | GameLoop/FrameSim map; HandleShip pos integrate; HandleShot; ship stride 0xc948; RE-PROCESS + census |
| 2026-07-29 | Initial adversarial catalog for all criterion-1 systems |
| 2026-07-29 | Control-bit test/set VM + misn AvailBits/On* CE offsets |
| 2026-07-29 | OnRefuse @0x15b + refuse path; port UI Partial→Close; escort DITL Close; audio/pilot CE RE-first |
