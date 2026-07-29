# Adversarial PE system catalog (EV Nova CE)

**Date:** 2026-07-29  
**Method:** Ghidra decomp under `docs/re/decomp/` + Ambrosia Nova Bible + CE resource scan.  
**Rule:** Clean-room only — decomp is reference; never paste into `src/`.

Each section: PE anchors · clean-room rules · engine status · unknowns.

---

## 1. Flight / motion + land

| Item | PE / Bible | Engine |
|------|------------|--------|
| Tick ~30 Hz | Bible + recharge wording | `NOV_TICK_HZ` **Match** |
| Speed/100, Accel/10000, Turn×3 | GHIDRA-BIBLE ship load `004bd3c0` | **Match** |
| Land AABB, \|v\|≤0.75/frame, R=width×1.75 | `00457580` TryLandOrDock, `00462410` | **Match** |
| Approach 250, dwell | PE timer `0x2ee` uninhabited; land dwell | Approach **Match**; dwell **Close** (0.5s) |
| Integrator | §17 open locator | Euler clamp **Close** |

**Notes:** `docs/re/physics-and-landing.md`, `GHIDRA-BIBLE.md` §6–7.  
**Unknown:** named per-frame integrator address (writes player +0x20/+0x24).

---

## 2. Combat projectiles + hits

| Item | PE / Bible | Engine |
|------|------------|--------|
| weap disk fields | Bible + `nov_weap_parse` | **Match** parse |
| Energy→shields, mass→armor | Bible / GHIDRA-BIBLE §11.3 | **Match** |
| Gun exits + inaccuracy | shan + Bible | **Match** |
| Projectile step+hit | §17 open locator | Clean-room step in `nov_combat_step` **Close** |
| Escort pool hits | fleet AI + player team | `apply_hits` pilot+role=1 **Match** (campaign) |

**Notes:** `docs/re/escorts.md`, combat in `nov_traffic.c` / `nov_combat.c`.  
**Unknown:** named PE projectile step/hit functions.

---

## 3. NPC AI / FOF / odds

| Item | PE | Engine |
|------|-----|--------|
| Loop labels AI / calc AI odds | `00417600` HandleShip | cited; odds table **RE-first** |
| States CRUISE/ENGAGE/FLEE | clean-room from labels + play | **Match** MVP |
| FOF hostile/friendly | clean-room | **Match** MVP |
| Flee armor/max < courage | odds MVP | **Match** MVP |
| Full odds call graph | export backlog | **RE-first** |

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
| Cargo pick/drop | `004438d0`, CE cargo@16–22 | **Match** |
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
**PE:** `0043f100` begin, `004438d0` cargo, `00442510` offer.  
**Tests:** `nov-test-misn` On* × b/G/D matrix; CE 129→S797; Accept/Abort/Failure S797; OnRefuse.

---

## 6. Control-bit expressions

| Item | Source | Engine |
|------|--------|--------|
| 10000 bits b0–b9999 | Bible | `NOV_BITS_MAX` **Match** |
| Test: bN ! & \| () G P O E | Bible | `nov_bits_eval_ctx` **Match** |
| Set: bN !bN ^bN R() S G D K X A F… | Bible | `nov_bits_apply_ctx` **Match** |
| PE VM address | §17 #4 | **RE-first** (grammar complete from Bible) |

**Notes:** `docs/re/control-bits.md`. String `"propagating mission bit effects"` in `00416100`.

---

## 7. Outfits / shipyard / trade

| Item | PE | Engine |
|------|-----|--------|
| Price 0x200 / mass 0x400 | `0046e910` / `0046e950` | **Match** |
| Buy/sell 50%, trade-in 25%+50% | `0048ea70`, `004bd3c0` | **Match** |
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
| Outfit 1002/8502 | `0048ea70` | **Close** (list+buy+Availability/OnPurchase) |
| Shipyard 1004/8501 | `00492f30` | **Close** |
| Mission BBS 1006/8505 | `0043c470` | **Close** (offers+AvailBits/Record/Rating) |
| Offer 1016 | `00442510` | **Close** (accept/refuse → OnAccept/OnRefuse) |
| Bar 1013/8503 | `0047c8e0`+`004a2810` | **Match** layout |
| Gamble 1023 | `0047dc50` | **Close** (MVP; card art non-goal) |
| Holovid | `0047d180` | **Close** |
| Player info 2000 | `004a3aa0` | **Close** (text float MVP) |
| Escorts 1012 | `00446150` | **Close** LAND_ESCORTS list+Dismiss |
| Map/info 1017 | `00499c10` | **Close** (galaxy map MVP) |

**Notes:** `docs/re/port-ui-s10.md`, `decomp/PORT_DIALOGS.md`. Pixel chrome / DITL leave polish is Close-with-note (non-goal).

---

## 9. Hyper / map

| Item | PE | Engine |
|------|-----|--------|
| Fuel 100/jump | Bible | **Match** |
| Hyperlinks | syst | **Match** |
| Galaxy map | — | **Close** |
| JumpIn multi-day chrome | string JumpIn | **Close** (instant) |
| Hypergate dest UI | §17 open | L→hyper list **Close** |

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
| CE pilot file format | RE incomplete | NOVP v1 custom **RE-first** (format not fully exported) |
| Cash / ship / bits / cargo / escorts | — | **Match** NOVP fields |

**Notes:** `docs/re/pilot-save.md`.

---

## 12. Audio

| Item | PE | Engine |
|------|-----|--------|
| Loading sounds path | strings | cue counters **Close** (MVP) |
| Full snd decode / mixer | — | **RE-first** / non-goal (no complete PE mixer table) |

**Notes:** `docs/re/audio.md`.

---

## Bible §17 locator status

| # | Locator | Status |
|---|---------|--------|
| 1 | Per-frame ship integrator | **Open** — Euler used; no named export |
| 2 | Hypergate destination UI | **Open** — hub opens hyper list |
| 3 | Projectile step+hit | **Open** — clean-room combat |
| 4 | Control-bit VM address | **Open** — Bible grammar implemented; PE entry not named |

Evidence of blocked/open searches: `{SCRATCH}/pe-blocked-locators.txt` when headless fails; existing decomp INDEX otherwise.

---

## Changelog

| Date | Change |
|------|--------|
| 2026-07-29 | Initial adversarial catalog for all criterion-1 systems |
| 2026-07-29 | Control-bit test/set VM + misn AvailBits/On* CE offsets |
| 2026-07-29 | OnRefuse @0x15b + refuse path; port UI Partial→Close; escort DITL Close; audio/pilot CE RE-first |
