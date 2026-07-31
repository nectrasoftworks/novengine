# novengine task list

**Date:** 2026-07-31 (originally 2026-07-29; refreshed after the 07-30 and 07-31 sessions)  
**Baseline:** `49a93b2` on `ssh://git@git.home.arpa/slava/novaslop.git`  
**Method:** Ghidra / PE first (`docs/re/GHIDRA-BIBLE.md`, `docs/re/decomp/`), then clean-room C99.  
**Do not** paste decompiled PE into the engine.

Status keys: `[ ]` todo · `[~]` partial · `[x]` done · `[?]` needs PE RE first

Related scorecards: [engine-vs-ghidra.md](re/engine-vs-ghidra.md) · [pe-engine-map.md](re/pe-engine-map.md) · [PORT_DIALOGS.md](re/decomp/PORT_DIALOGS.md)  
Session writeups: [SESSION-2026-07-30.md](re/SESSION-2026-07-30.md) · Readiness: [../playthrough-readiness.md](../playthrough-readiness.md)

**Mission layer (2026-07-31):** pinned by two harnesses — `nov-test-walkthrough`
(every campaign mission's fields vs the walkthrough corpus) and
`nov-test-campaign` (257 story branches through the bits VM + crön clock).  
**Close polish (optional):** R2 hypergate UI, R9 escort DITL, R11 land dwell.  
Full table: [pe-engine-map.md](re/pe-engine-map.md).

---

## Current priorities (2026-07-31)

From [playthrough-readiness.md](../playthrough-readiness.md) and the
post-session code review:

1. ~~Offer surfaces~~ — **done 2026-07-31** (trade/shipyard/outfitter
   run the offer chain on entry).
2. ~~OBSERVE / RESCUE / CHASE goals~~ — **done 2026-07-31** (T3.b5).
3. ~~Review findings~~ — **done 2026-07-31** (grudge flag wired; gate
   MinStatus gate reachable; CrimeTol guards agree).
4. **Fidelity polish** — AvailShipType (8 missions offer too readily),
   DatePostInc (41 missions), jünk cargo names.
5. **Warning hygiene** — restore the warning-clean build (~29 sites).

---

## How to use this list

1. Pick a **track** (T0–T9) that unblocks play, not just polish.  
2. For UI / combat / AI / economy: **export PE** (`tools/ghidra/run_export_anchors.sh <addr>`) → note in `docs/re/` → implement.  
3. Prefer small vertical slices (one mission goal type, one AI state) over big-bang rewrites.  
4. Check off items and note commit hashes when done.  
5. Purchased data (`EV Nova/`) stays out of git.

---

## Snapshot: what works today (2026-07-31)

| Area | State |
|------|--------|
| BRGR + resource.map multi-archive | Done |
| Flight physics (PE units), afterburner, ionization, jamming, guided homing | Done |
| Land / lift, uninhabited / hypergate / wormhole, MinStatus clearance | Done |
| Weapons: beams, proximity fuses, blast radius, turret arcs, stellar weapons | Done |
| System traffic + AI (FOF, flee, hyper churn, reinforcements, dock dwell) | Done |
| crön timed events, flët fleets, planetary domination + tribute | Done |
| Hyper + full galaxy map, nebulae, radar interference | Done |
| Port chrome (spaceport, trade, outfit, shipyard, missions, bar 2×2) | Done (player-info 2000, gamble art, escort dialog open) |
| Missions: delivery/goto/kill/disable/board/escort/observe/rescue/chase, On* hooks, specials, time limits | Done |
| Control bits VM + availability gating (bits, record, rating, random) | Done (two harnesses pin it) |
| Police scans, legal records, ranks (price mult, privileges, assist fee) | Done |
| Escorts (hire, form-up, hyper, respawn), boarding + plunder | Done (management dialog open) |
| Main menu, New Pilot, rebindable keys, NOVP save v4 | Done |
| Audio | Silent cue counter — no playback yet |

---

## T0 — Process & repo hygiene

Keep the project maintainable while features land.

| ID | Task | Status | Notes |
|----|------|--------|--------|
| T0.1 | Keep `docs/re/engine-vs-ghidra.md` scorecard updated after each PE-align pass | [x] | 2026-07-29: physics + port UI + AI/meta rows |
| T0.2 | Update root `README.md` Status / keys table to match reality | [x] | Status, keys, mouse, smoke |
| T0.3 | Split `src/main.c` (~5.8k) into modules | [x] | `nov_status.c` + `nov_port_ui.c` (~3.1k left in main) |
| T0.4 | Add smoke script: load data dir, exit 0 after init (optional headless/dummy video) | [x] | `scripts/smoke.sh` |
| T0.5 | Log PE anchors for every new UI/AI feature in `docs/re/decomp/` | [x] | Ongoing rule |

**T0 done 2026-07-29.** Further splits (flight loop, galaxy map UI) can land as T12 later.

---

## T1 — Control bits & availability (gates everything)

Without this, shops and missions will always be wrong for the real scenario.

| ID | Task | PE / bible | Status | Acceptance |
|----|------|------------|--------|------------|
| T1.1 | Locate control-bit expression parse / eval in PE | Bible §17 #4; xrefs from outfit/mission avail | [?] | Named functions + decomp notes |
| T1.2 | Document expression grammar (ops, registers, bit indices) | From decomp + Nova Bible “control bits” | [x] | `docs/re/control-bits.md` Bible grammar Match |
| T1.3 | Clean-room evaluator: eval(expr, pilot_bits) → bool | — | [x] | `nov_bits_eval` + nov-test-bits |
| T1.4 | Wire outfit buy / stock filter to evaluator | `FUN_0048ea70` path | [x] | Availability gate in `nov_port_build_outfits` |
| T1.5 | Wire mission offer filter to evaluator | `FUN_00448670` / board build | [~] | high-pay >20k needs bit 7 |
| T1.6 | Wire spob services / government flags if bit-gated | Land hub build | [ ] | Hub buttons match scenario |
| T1.7 | OnPurchase / OnSell / mission Success/Fail bit ops | Bible mission/outfit fields | [x] | On* via `process_set_fx`+world; outf OnPurchase/OnSell |

**Depends on:** T1.1–T1.2 before heavy mission/AI work that assumes correct gating.

---

## T2 — Game clock, pilot state, persistence

| ID | Task | PE / notes | Status | Acceptance |
|----|------|------------|--------|------------|
| T2.1 | Game date / day counter (mission “incrementing date”) | Mission success/abort logs in decomp | [x] | `nov_calendar`; +1 day per hyper jump |
| T2.2 | Pilot runtime blob: cash, bits, cargo, outfits, ship, fuel, legal, kills | Player @ `DAT_005912a0` layouts in bible | [~] | Single `nov_pilot` (or rename) owns all |
| T2.3 | Legal / record / rating fields used by missions | misn AvailRecord / AvailRating | [x] | pilot.legal/combat_rating; offer gates; docs/re/avail-record-rating.md |
| T2.4 | RE pilot save format (Pilots/) | CE pilot files | [x] | docs/re/pilot-file-ce.md; NOVP is the engine's own format |
| T2.5 | Load pilot | — | [x] | F9 + Open Pilot picker; NOVP v4 |
| T2.6 | Save pilot | — | [x] | F5; nov-test-save round trips v2/v3/v4 |
| T2.7 | New pilot / death / restart flow | Main screen init chain | [~] | New Pilot dialog (name/ship/gender/strict); death still respawns |
| T2.8 | Main menu | MainScreen family | [x] | PE chrome + rollover + dialogs (main-menu.md) |

---

## T3 — Missions (full goals, not only delivery)

Current: build offers by loc/spob/random; accept; pay on land. Missing most mïsn goal types.

### T3.a — Data & offer pipeline

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T3.a1 | Parse full mïsn goal fields needed (TravelStel, ReturnStel, ShipCount, Cargo*, Comp*/Fail*, time, ScanMask, …) | [~] | Struct complete for goals we implement |
| T3.a2 | Offer list: AvailLoc (BBS/bar/…) + AvailStel + random + **bits** (T1) | [~] | |
| T3.a3 | Bar person dialogue text (`FUN_0047d600`) + offer next bar mission (`FUN_00448670(1)`) | [~] | Desc text richer; item-6 path still via desc click |
| T3.a4 | Refuse path marks mission refused / cooldown if PE does | [x] | OnRefuse @0x15b; `nov_misn_refuse` on offer Esc/Refuse |

### T3.b — Goal types (implement one vertical slice each)

| ID | Goal | PE hints | Status | Acceptance |
|----|------|----------|--------|------------|
| T3.b1 | Cargo pickup / dropoff | `FUN_004438d0` | [x] | CE cargo @16–22; start/travel pickup; travel/return drop |
| T3.b2 | Go-to stellar / system (no cargo) | TravelStel | [~] | Complete on land at target |
| T3.b3 | Time limit fail | Day clock T2.1 | [x] | TimeLimit@68; day-pass + land fail |
| T3.b4 | Kill ships (bounty / destroy count) | ShipCount + dudes | [x] | ShipGoal DESTROY + kills_needed |
| T3.b5 | Observe / rescue / chase (ShipGoal 4/5/6) | Bible semantics | [x] | 2026-07-31; nov-test-goals; cargo-scan side lives in police scans |
| T3.b6 | Escort mission (protect AI ship) | Needs T5 escorts + AI | [x] | ShipGoal ESCORT; fail if wingman dead |
| T3.b7 | Disable / board special ship | Boarding T6 | [x] | ShipGoal 1/2 + special_quota; update_special_goals / note_boarded |
| T3.b8 | Special ship appear in system | SpecialShip fields | [x] | `nov_misn_spawn_specials` role=2 |

### T3.c — Lifecycle

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T3.c1 | Accept → active slot (log “beginning mission”) | [~] | `FUN_0043f100` behaviour |
| T3.c2 | Success pay + bits + cargo clear | [~] | |
| T3.c3 | Abort from UI / fail conditions | [x] | `A` landed aborts first abortable; cargo unloaded |
| T3.c4 | Active mission list in player info | [~] | Names + destinations |
| T3.c5 | Mission cargo blocks free space correctly | [x] | Shared hold; nov-test-goals covers it |

---

## T4 — Outfits, ship loadout, weapons in flight

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T4.1 | Buying outfit modifies **flight** stats (accel, shields, fuel, radar, …) | [x] | `nov_port_rebuild_ship` |
| T4.2 | Stock weapons from ship class **and** weapon outfits in inventory | [x] | ModType weapon appends slots + combat reload |
| T4.3 | Ammo / missile counts from outfits | [x] | AmmoType kinds; rounds from inventory; fuel-per-shot |
| T4.4 | Max guns/turrets/fighters limits from shïp | [x] | MaxGun/MaxTur checks in the buy path (main.c) |
| T4.5 | Sell outfit restores mass/stats | [~] | |
| T4.6 | Afterburner: PE formula + key | [x] | ×1.8 cap + ModVal/sec drain, Tab; docs/re/afterburner.md |
| T4.7 | Jamming / armour / special flags from outfits | [?] | As needed for combat AI |

---

## T5 — AI / NPC systems (major gap)

Today: spawn from dudes (or fallback hulls), fly toward player, shoot in range. No AI types, no AI odds, no fleet roles.

### T5.a — PE reverse (do first)

| ID | Task | PE anchors | Status |
|----|------|------------|--------|
| T5.a1 | Map “AI routines” / “calc AI odds” call graph | `HandleShip` / `FUN_00417600` strings; export callers | [?] |
| T5.a2 | Document dude AI class / personality fields | dëde / shïp / government | [?] |
| T5.a3 | Document AI states (cruise, attack, flee, dock, jump, escort, hold) | Decomp state machine | [?] |
| T5.a4 | Document freighter vs warship vs pirate behaviour differences | Playtest + PE | [?] |
| T5.a5 | Write `docs/re/ai-and-npcs.md` bible section | Clean-room rules only | [x] |

### T5.b — Core NPC sim

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T5.b1 | NPC identity: gov, legal status, courage, aggro, cargo, mission role | [~] | fof/courage/role/max S/A on `nov_npc` |
| T5.b2 | AI state machine (idle → engage → disengage → flee) | [x] | `nov_npc_ai_think` CRUISE/ENGAGE/FLEE |
| T5.b3 | Target selection (player, enemy gov, mission target) | [~] | Hostile→player; friendly ignore |
| T5.b4 | Steering: pursue, intercept lead, circle, brake | [~] | Pursue/brake/flee turn-away |
| T5.b5 | Weapon AI: range bands, primary vs secondary, ammo save | [~] | |
| T5.b6 | Flee when armor low / odds bad (“calc AI odds”) | [x] | armor/max < courage → FLEE |
| T5.b7 | System traffic density from sÿst / dude tables | [~] | Spawn rates feel PE-ish |
| T5.b8 | NPC hyper in/out of system | [x] | nov_traffic_hyper_churn: HypOut departures + paced arrivals |
| T5.b9 | NPC land / dock at spobs (optional visual) | [x] | dock_dwell / docked_at in nov_traffic |
| T5.b10 | Friendly fire / gov hostility matrix | [x] | gövt ally/enemy classes → nov_traffic_fof_from_govt |
| T5.b11 | Collision / ramming rules if PE has them | [?] | |
| T5.b12 | Disable threshold (shields/armor) for boarding | [x] | `disabled` state; boarding targets it |

### T5.d — AI deep-review follow-ups (2026-07-31)

From the Kania stuck-ships review. The lifecycle bugs (HYPOUT had no
movement, dwell-blind destination pass, think() clobbering order states,
player-centred churn, deterministic stellar picker) are fixed; these
remain:

| ID | Task | Status | Notes |
|----|------|--------|--------|
| T5.d1 | NPC-vs-NPC combat: per-ship target index, take_target consumed, fire at the actual target | [ ] | Today ENGAGE always aims at the player; PE picks among ships (0040e020 / 00410700) |
| T5.d2 | `can_hyper` from real ability, not `!has_dest`; distinguish has_target / enemy_available | [ ] | NOV_AIO_WAIT is currently unreachable |
| T5.d3 | Churn pacing/cap from sÿst AvgShips + dëde, not hardcoded 18 s / 8 ships; flët spawns respect the cap | [ ] | spawn_fleet can run to NOV_MAX_NPCS |
| T5.d4 | Gate transit per PE order 0x14: per-axis stellar-size/4 proximity + EnterHG countdown, no dead stop | [ ] | NOV_MS_ENTERHG exists, nothing sets it |
| T5.d5 | Dwell branch upkeep: recharge shields/armor + cloak tick while docked | [ ] | PE recharges every non-disabled ship every frame |
| T5.d6 | Unimplemented orders: GOHOME/JUMPIN/PROTECT/PLUNDER/ATKASTER/DESTSTE/…; FLYPR reachable | [ ] | Enum-only today |
| T5.d7 | spawn_special slot identification without the position-match scan | [ ] | Mis-tags plausible on close same-class spawns |

### T5.c — Special traffic

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T5.c1 | Mission special ships spawn (T3.b8) | [x] | `nov_misn_spawn_specials` |
| T5.c2 | Police / freighter / pirate archetypes from data | [~] | Police scan/inspect wired; loadout prefs still generic |
| T5.c3 | Carrier / fighter launch if data requires | [?] | Later |

---

## T6 — Escorts & fleet (bar Hire + combat wingmen)

PE: bar Hire → can-hire check `FUN_00468920` → shipyard-like hire; escort dialog `FUN_00446150`; fleet slots (~16) with flags.

| ID | Task | PE | Status | Acceptance |
|----|------|-----|--------|------------|
| T6.1 | Escort slot table on pilot (ship type, name, fuel, orders, upgrades) | Escort stride in PE | [ ] | Persist in pilot (T2) |
| T6.2 | Can-hire check (max escorts, PE `FUN_00468920`) | `00468920` | [ ] | Hire disabled when full |
| T6.3 | Hire UI: real hire list (not only open shipyard) | Bar item 5 path | [ ] | Pay + gain escort |
| T6.4 | Escort management dialog | `FUN_00446150` DLOG 0x3f4 | [ ] | List, dismiss, orders |
| T6.5 | Escort AI: form up, attack my target, hold, go to | AI T5 | [ ] | Wingmen in space |
| T6.6 | Escort hyper with player | — | [ ] | Same jump |
| T6.7 | Escort death / abandon | — | [ ] | Slot cleared |
| T6.8 | Sell / upgrade escort if PE supports | STR# Upgrade Escort | [ ] | |
| T6.9 | Captured ships → escort or “use as my ship” | Capture T7 | [ ] | |

---

## T7 — Boarding, capture, salvage, tribute

| ID | Task | PE / strings | Status |
|----|------|--------------|--------|
| T7.1 | RE boarding flow | `FUN_00482940`, capture strings | [x] docs/re/boarding.md |
| T7.2 | Disabled ship → board dialog | Greetings / bribe / mercy STR# | [x] `nov_board` + B key |
| T7.3 | Capture ship → escort or swap hull | “Use As Escort” / “Use As My Ship” | [~] capture odds done; escort/swap flow open |
| T7.4 | Plunder cargo | — | [x] nov-test-plunder |
| T7.5 | Demand tribute / dominate stellar | `dominating stellar` log | [x] `nov_dominate` + defence fleets + daily tribute |
| T7.6 | Release stellar | `releasing stellar` | [?] |

---

## T8 — Combat depth

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T8.1 | Name PE projectile step + hit functions (locator) | [?] | Docs only |
| T8.2 | Weapon point exits / dual guns already partial | [~] | Match PE exit points for more hulls |
| T8.3 | Turrets / rear guns if ship has them | [x] | Bible guidance 3/4/7/8/9/10; nov_weap_aim_deg |
| T8.4 | Blast radius / FAE already partial | [x] | beams + prox fuses + blast radius (85f4771) |
| T8.5 | Death spoils / salvage crates | [ ] | Optional |
| T8.6 | Player death: insurance / restart rules | [ ] | Not only free respawn |
| T8.7 | Asteroids / hazards if in data for system | [x] | röid 0x28 record; frag/particles; per-frame units |
| T8.8 | Cloak / planet-type special combat flags | [?] | |

---

## T9 — Hyperspace, systems, exploration

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T9.1 | JumpIn chrome / multi-day transit | [ ] | Day clock + optional delay UI |
| T9.2 | Hypergate destination selection UI (PE map) | [?] | Not only open hyper list |
| T9.3 | Wormhole randomness already partial | [~] | Verify vs PE |
| T9.4 | System contrib / interference / weather | [x] | Radar interference `0045d030`; 139 CE systems |
| T9.5 | Visited / mapped / domain fog on galaxy map | [~] | Visited yes; more PE layers later |
| T9.6 | Autopilot / route (Clear Route STR#) | [ ] | Optional |

---

## T10 — Port UI fidelity (continue PE-first)

Chrome is largely in place; finish depth and remaining dialogs.

### T10.a — Spaceport hub

| ID | Task | Status |
|----|------|--------|
| T10.a1 | Audit all DITL 1000 items vs PICT 8500 (leave OUT-of-frame issue) | [ ] |
| T10.a2 | Service visibility from spob flags (trade/outfit/shipyard/bar) | [~] |
| T10.a3 | Landscape CustPicID + landing dësc polish | [~] |
| T10.a4 | Recharge / refuel button if present on hub | [ ] |

### T10.b — Shops

| ID | Task | Status |
|----|------|--------|
| T10.b1 | Outfit: tech level + bits (T1) + mass/cash checks | [~] |
| T10.b2 | Outfit: sell list / scrap | [~] |
| T10.b3 | Shipyard: require empty cargo / mission rules if PE | [ ] |
| T10.b4 | Trade: full 6 commodities + PE levels | [~] |
| T10.b5 | Previews 6000+/5000+ already | [x] |

### T10.c — Bar & nested

| ID | Task | Status |
|----|------|--------|
| T10.c1 | Bar layout PE-correct (8503, 2×2) | [x] |
| T10.c2 | Portrait bar 1021/8504 when face present | [ ] |
| T10.c3 | Gamble: card PICTs 8530+, PE stake/rules | [~] |
| T10.c4 | Holovid: gov-specific news PICT | [~] |
| T10.c5 | Hire → real escort hire (T6) | [ ] |
| T10.c6 | Player info DLOG 2000 (`FUN_004a3aa0`) | [ ] |
| T10.c7 | Map/info DLOG 1017 (`FUN_00499c10`) | [ ] |
| T10.c8 | Escorts dialog when fleet non-empty (T6) | [ ] |

### T10.d — Mission UI

| ID | Task | Status |
|----|------|--------|
| T10.d1 | Mission BBS list + brief in DITL panes | [~] |
| T10.d2 | Token expand full set (`nov_desc_expand`) | [~] |
| T10.d3 | Offer dialog art variants 1016/1020 | [~] |
| T10.d4 | Abort mission UI | [ ] |

### T10.e — Chrome polish

| ID | Task | Status |
|----|------|--------|
| T10.e1 | Status bar scale option (1:1 vs fit-height) — deferred | [ ] |
| T10.e2 | 3-part buttons 7500–02 already | [x] |
| T10.e3 | Modal stack: child dialogs over parent (bar→gamble) | [~] |
| T10.e4 | Keyboard + mouse parity on all port screens | [~] |

---

## T11 — Audio

| ID | Task | Status | Acceptance |
|----|------|--------|------------|
| T11.1 | Inventory CE sound resources (snd / music types) | [ ] | Doc |
| T11.2 | SDL_mixer (or miniaudio) playback layer | [ ] | |
| T11.3 | Weapon fire / hit / explosion | weap sound fields | [ ] |
| T11.4 | UI beeps / landing / jump | PE string init “loading sounds” | [ ] |
| T11.5 | Music beds (space / land / combat) | “starting music” | [ ] |
| T11.6 | Volume prefs | — | [ ] |

---

## T12 — Performance & structure

| ID | Task | Status |
|----|------|--------|
| T12.1 | Cap NPC/FX pools; recycle consistently | [~] |
| T12.2 | Don’t reload PICTs every frame (cache already partial) | [~] |
| T12.3 | Split main.c (see T0.3) | [x] 2026-07-31: five pure-motion slices → nov_draw / nov_mapui / nov_dlgui / nov_rules / nov_session + nov_app.h; then the event loop: app state hoisted to file scope (nov_app_state.h), handlers per event type in nov_events.c, keydown split per mode (menu / hub hotkeys / map find / game keys). main.c 10.3k → 3.0k. Remaining candidate: nov_traffic.c (2.9k) movement dispatch |
| T12.4 | Optional fixed timestep leftover handling | [ ] |

---

## Recommended work order (next 8–12 slices)

Concrete sequence that builds AI/escorts without boiling the ocean:

| Sprint | Deliverable | Unlocks |
|--------|-------------|---------|
| **S1** | T2.1 game day + T3.b1 cargo pickup/dropoff + T3.c3 abort | Missions feel real |
| **S2** | T5.a PE AI notes + T5.b2–b6 state machine / flee / target | **Done** (`nov_npc_ai_think`, docs/re/ai-and-npcs.md) |
| **S3** | T4.1–T4.3 outfits affect flight + weapons | **Done** (rebuild+combat reload) |
| **S4** | T6.1–T6.5 escort slots + hire + wingman AI | **Done** (fleet max 6, bar hire, respawn) |
| **S5** | T1 control-bit RE + evaluator MVP | **Done** (bit7 veteran gate) |
| **S6** | T3.b4 bounty kills + T3.b6 escort mission | **Done** |
| **S7** | T7 boarding MVP | **Done** (B near crippled) |
| **S8** | T2.4–T2.6 pilot save/load | **Done** F5/F9 novpilot |
| **S9** | T11 audio MVP | **Done** cue counter + weap |
| **S10** | T10 remaining dialogs (2000, 1017, gamble art) | **Done** MVP polish + campaign |

AI/NPC (T5) and escorts (T6) are deliberately early: they are the largest *gameplay* hole after basic flight/port.

---

## PE export checklist (AI / escorts / missions)

Run when CodeBrowser is closed:

```sh
# AI / ship loop
./tools/ghidra/run_export_anchors.sh 00417600   # HandleShip (AI routines strings)

# Escorts / hire
./tools/ghidra/run_export_anchors.sh 00468920 00446150 00492f30

# Missions
./tools/ghidra/run_export_anchors.sh 0043f100 004438d0 00440aa0 00447d90 00448670 0047d600

# Boarding / capture (add addrs as found via string xrefs)
# "capturing" "boarding" already near 00482940
./tools/ghidra/run_export_anchors.sh 00482940
```

Add new exports to `docs/re/decomp/` and summarize rules in bible or a dedicated `docs/re/*.md` before coding.

---

## Definition of "campaign playable" (milestone)

Call the project **campaign-playable** when all of:

1. [x] New pilot → fly → land → trade/outfit → take mission → complete → pay  
2. [x] At least three mission goal types (cargo, goto, kill or escort)  
3. [x] NPC AI with flee/friend-foe, not only aggro player  
4. [x] At least one escort can be hired and fights/hypers with you  
5. [x] Control bits gate something visible (outfit or mission)  
6. [x] Save / load pilot  
7. [x] No purchase of Nova data required in-repo (still BYO files)

**Met 2026-07-29** after S1–S10.  
**Re-verified 2026-07-29** after escort fight-path fix (`45ab695`) and hit resolution (`6c4dbe6`): wingmen ENGAGE nearest HOSTILE, fire as `NOV_TEAM_PLAYER`, and `apply_hits` resolves escort combat pools so hostile armor drops; escort goals fail without living wingman / need fleet count to complete.


## Changelog

| Date | Change |
|------|--------|
| 2026-07-31 | **Docs refresh:** header, snapshot, statuses brought current; priorities from playthrough-readiness.md |
| 2026-07-31 | **Mission harnesses:** walkthrough corpus (482 nodes), conformance sweep (`nov-test-walkthrough`), campaign replay of 257 branches (`nov-test-campaign`); readiness assessment |
| 2026-07-31 | **Law & rank:** police scans (Inspect → contraband/fines/hostility), spöb MinStatus landing clearance, rank privileges 0x0100/0x0400/0x0800 + assist fee, rank price multiplier on hulls |
| 2026-07-31 | **Hygiene:** two frame-loop fixes, eleven dead novcore functions removed, `make game`/`make world`, Mac build fixed |
| 2026-07-30 | **Systems session** (see SESSION-2026-07-30.md): crön, flët, domination, ionization, jamming + guided homing, radar interference, reinforcements, stellar weapons, rebindable keys, spöb/röid/BuyRandom parsers, nebulae; corpus + restype census tests |
| 2026-07-29 | **S11:** parse ShipGoal@38 CanAbort@66 TimeLimit@68; timed fail + goal routing |
| 2026-07-29 | **Escort integrity:** wingman ENGAGE+fire player-team; mission escort complete/fail; `45ab695` |
| 2026-07-29 | Initial detailed task list from PE vs engine review |
| 2026-07-29 | **T0 complete:** scorecard, README, split status/port UI, smoke.sh |
| 2026-07-29 | **S1 start:** calendar day on hyper; cargo pick/drop; mission abort (A) |
| 2026-07-29 | **S10:** campaign-playable checklist; port-ui-s10 notes |
| 2026-07-29 | **S9:** nov_sound cue MVP; PE loading sounds |
| 2026-07-29 | **S8:** pilot NOVP save/load F5/F9 |
| 2026-07-29 | **S7:** boarding MVP; 00482940 notes; B key |
| 2026-07-29 | **S6:** kill+escort goals; docs/re/mission-goals.md |
| 2026-07-29 | **S5:** control-bits MVP + pay>20k gate bit7; docs/re/control-bits.md |
| 2026-07-29 | **S4:** escorts max6 PE 00468920; bar hire; hyper form-up; nov-test-escort |
| 2026-07-29 | **S3:** outfit→flight via rebuild; notes 0048ea70/0046e910; nov-test-outf |
| 2026-07-29 | **S2:** AI CRUISE/ENGAGE/FLEE+FOF; notes cite 00417600_HandleShip; nov-test-ai |
