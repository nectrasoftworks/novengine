# novengine vs Ghidra Bible (compliance)

**Date:** 2026-07-29 (PE catalog → `src/` comparison)  
**Bible:** [GHIDRA-BIBLE.md](GHIDRA-BIBLE.md)  
**Catalog:** [SYSTEM-CATALOG.md](SYSTEM-CATALOG.md)  
**PE→engine map:** [pe-engine-map.md](pe-engine-map.md) · [pe-engine-map.tsv](pe-engine-map.tsv)  
**Census:** [FUNCTION-CENSUS.md](FUNCTION-CENSUS.md) (terminal: `doc` | `skip:*`)  
**Task list:** [../TASKS.md](../TASKS.md)

Legend: **Match** · **Close** · **Partial** · **Missing** · **RE-first** (needs PE before implement)

All PE addresses below are census-**doc** unless noted. Do not describe them as sketch/raw/undoc.

---

## Curated PE roots (complete mapping)

| PE addr | PE name | Engine locus | Status | Reason |
|---------|---------|--------------|--------|--------|
| `00417600` | GameLoop | `src/main.c` `while (running)` | **Close** | SDL main loop; PE profiler slots not mirrored |
| `004186b0` | FrameSimUpdate | `main.c` space tick (`nov_body_step`, `nov_combat_step`, `nov_world_step`, `nov_traffic_*`) | **Close** | Orchestration present; PE slot order collapsed |
| `00433050` | HandleShip | `nov_body_step` / `nov_body_thrust_write_pf` | **Match** | PE ThrustVelWriter 0043b020 + damp 0.995 |
| `0044aa70` | UpdatePlayer | `main.c` player input / fire / land / hyper | **Close** | Distributed across main, not one PE-sized symbol |
| `00401000` | AI_Routines | `nov_npc_ai_think` | **Partial** | PE dispatches per AiType 1–4 + escort/fighter handlers; engine flattens to one state machine ([audit A2](audit-pe-fidelity.md)) |
| `00435830` | HandleShot | `nov_combat_step`; `nov_traffic_apply_hits*` | **Close** | Integrator AABB Match; damage fn `004192d0` unexported/unverified ([audit A4](audit-pe-fidelity.md)) |
| `004133f0` | CalcAIOdds | `nov_ai_calc_odds` + npc.odds | **Close** | Ratio Match; ally/hostile pool rules + player rating scale missing ([audit A3](audit-pe-fidelity.md)) |
| `004642e0` | GetMaxSpeed | `nov_ship_motion_params` via `nov_body_step` | **Close** | Player path Match; NPC ×(per-ship, govt, +3 DAT) multiplier chain missing ([audit A1](audit-pe-fidelity.md)) |
| `00457580` | TryLandOrDock | `nov_world_land_target` / `land_update` | **Match** | Gates Match; dwell **Close** (R11) |
| `00462410` | GetStellarSpriteSize | `stellar_land_radius` (`nov_world.c`) | **Match** | R = size×1.75 or 75 |
| `00462390` | SpriteBoundWidth | `stellar_land_radius` uses `disp_w` | **Close** | Display dims, not PE bound helper |
| `004ce4d0` | LoadResourceMap | `nov_rmap_parse` via `nov_store_load_game_dir` | **Match** | resource.map BE |
| `0046e910` | OutfitPrice | `nov_outf_price` | **Match** | Cost + mass-flag scale |
| `0046e950` | OutfitMass | `nov_outf_mass_tons` | **Match** | Mass + proportional flag |
| `0046fde0` | ProfileRegister | — | **Close** | PE profiler chrome; non-goal |
| `0046fe20` | ProfileBegin | — | **Close** | non-goal |
| `0046fe80` | ProfileEnd | — | **Close** | non-goal |
| `0048ea70` | OutfitShopDialog | `nov_port_ui` outfit + `nov_port_build_outfits` | **Close** | List+buy+Availability; DITL chrome deferred |
| `004bd3c0` | ShipEconomyLoad | `nov_ship` parse + `nov_port_*` | **Close** | Load/scale Match; PE warning strings not ported |
| `004ca2c0` | DebugDumpFuel | — | **Close** | PE pilotlog debug; non-goal |
| `00428340` | HandleShipDisplay | `main.c` ship/NPC draw | **Close** | SDL presentation path |

**Missing among curated roots:** none. As of 2026-08-01 no curated root is
**RE-first** either — R4, R10 and R22 all closed. The remaining gaps are
**Close** (intentional MVP or chrome) plus the wider inventory in
[MISSING-RUNTIME.md](MISSING-RUNTIME.md), which this fifteen-row scorecard
was never meant to cover.

---

## Scorecard — physics / world / economy

| Area | Bible / PE | Engine | Status |
|------|------------|--------|--------|
| Tick 30 Hz | yes | `NOV_TICK_HZ` | **Match** |
| Speed/100 | GetMaxSpeed `004642e0` | `nov_ship_motion_params` | **Match** |
| Accel/10000 | bible + ship load | yes | **Match** |
| Turn ×3 °/s | yes | yes | **Match** |
| Land AABB | TryLandOrDock `00457580` | `nov_world_land_target` | **Match** |
| Land \|v\| 0.75/frame/axis | same | 22.5 px/s | **Match** |
| Land R = 75 or width×1.75 | GetStellarSpriteSize `00462410` | `stellar_land_radius` | **Match** |
| Approach near 250 | PE 0xFA | yellow box / approach | **Match** |
| Dwell before commit | PE timer (uninhabited 0x2ee path) | 0.5 s continuous | **Close** (R11) |
| Uninhabited no port | yes | denied | **Match** |
| Hypergate transit | flags2 | L opens hyper map | **Match** |
| Wormhole transit | flags2 | L random hyperlink jump | **Match** |
| resource.map BE | LoadResourceMap `004ce4d0` | `nov_rmap_parse` | **Match** |
| spin 1000 / 3000 | yes | yes | **Match** |
| Gun exits + inaccuracy ° | yes | yes | **Match** |
| Energy→shields, mass→armor | yes | yes | **Match** |
| ShieldRech 1000/frame | yes | recharge in space | **Match** |
| Fuel 100/jump | yes | yes | **Match** |
| Outfit price 0x200 | OutfitPrice `0046e910` | `nov_outf_price` | **Match** |
| Outfit mass 0x400 | OutfitMass `0046e950` | `nov_outf_mass_tons` | **Match** |
| Buy / sell 50% | yes | Enter / V | **Match** |
| Trade-in 25%+50% | ShipEconomyLoad path | hull + inv | **Match** |
| Hyperlinks + fuel debit | yes | yes | **Match** |
| Nebula on system | yes | yes | **Match** |
| JumpIn / multi-day hyper | chrome | instant | **Close** (non-goal cinematic) |
| Control-bit test/set grammar | Bible full | `nov_bits_eval_ctx` / `apply_ctx` | **Match** |
| Control-bit PE VM entry | `FUN_00447f20` validate → `FUN_00449020` evaluate; set path `FUN_00448020` → `FUN_00449370`; bits at `DAT_005914cc` | `nov_bits_*` | **Match** (R4 closed 2026-08-01) |
| Afterburner | `0044c8d0` + `0046e060` (renamed in Ghidra) | Tab + `nov_body_step_boost` ×1.8 + ModVal/sec drain | **Match** (R5; [afterburner.md](afterburner.md)) |
| Named integrator | HandleShip `00433050` + ThrustVelWriter `0043b020` | `nov_body_step` PE write | **Match** (R1) |
| Main menu | splash 131→title 8000; `00486ed0` n/o/q/e/p/a; spïn 600–610; cölr128; pixel-mask hits `00475e20`; rollover panel `0048c210/0048c580`; STR# 128 names `00489d70`; PICT 3000+idx thumbnail `004aeda0/004873b0` | `nov_menu_*` + `MODE_MENU` + `menu_hit_mask6` + rollover neutral-idle + random name defaults + additive thumbnail | **Match** (R16; residuals: pilot-file name prompt, dead-pilot 0x115 string, DLOG chrome) |
| Escort form-up | parent +0x9a; max 6 | `nov_escort_formup_point` | **Close** (R17) |
| System traffic spawn | syst dudes | `respawn_system_traffic` | **Match** (R18) |
| Radar FOF colors | fof / escort role | `status_draw_radar` | **Match** (R19) |
| dësc `{b}/{G}/{P}` | Bible dual-string | `nov_desc_expand` | **Match** (R20) |
| Shipyard Availability | CE ship +108 | `nov_port_build_ships` | **Match** (R21 Avail) |
| Radio / hail | `FUN_00454910` + STR# 3000/3001, DLOG 1007 | `nov_hail.c` + the comms dialog | **Close** (R22 closed; see hail.md) |

---

## Scorecard — port UI (PE-first)

| Screen | PE (census **doc** family) | Engine | Status |
|--------|----------------------------|--------|--------|
| Spaceport DLOG 1000 / PICT 8500 | hub services | Float + DITL hit + landscape | **Close** (leave DITL chrome) |
| Trade 1001 / 8510 | `0048c730` levels + 1.25 | Implemented | **Close** |
| Outfit 1002 / 8502 | OutfitShopDialog `0048ea70` | List + buy + Availability/OnPurchase | **Close** |
| Shipyard 1004 / 8501 | `00492f30` | List + trade-in + preview | **Close** |
| Mission BBS 1006 / 8505 | `0043c470` | Offers + AvailBits/Record/Rating | **Close** |
| Mission offer 1016 | `00442510` | Accept + OnRefuse refuse | **Close** |
| Bar 1013 / 8503 | `0047c8e0` + `004a2810` | DLOG-sized 2×2 | **Match** |
| Gamble 1023 | `0047dc50` | Simplified faces | **Close** (non-goal card art) |
| Holovid 1014 | `0047d180` | 9000 dismiss | **Close** |
| Player info DLOG 2000 | `004a3aa0` | Text float | **Close** |
| Escorts dialog | `00446150` DLOG 1012 | LAND_ESCORTS list+Dismiss | **Close** |
| Buttons 7500–02 | 3-slice | Loaded | **Match** |
| Status bar intf128 + PICT700 | flight HUD | Right strip | **Close** (scale deferred) |

---

## Scorecard — combat / AI / meta

| Area | PE | Engine | Status |
|------|-----|--------|--------|
| Stock weapons + projectiles | HandleShot `00435830` | `nov_combat_step` + AABB hits | **Match** |
| NPC spawn + return fire | AI_Routines `00401000` | CRUISE/ENGAGE/FLEE + FOF | **Match** |
| AI states / flee courage | CalcAIOdds `004133f0` + courage flee | `nov_ai_calc_odds` + courage-only flee | **Match** (R6 ratio; flee not odds-gated) |
| Escorts / fleet fight+hits | hire PE | hire 6; ENGAGE; apply_hits wingman | **Match** gameplay MVP |
| Mission cargo/kill/escort/time | cargo PE `004438d0` | S1/S6/S11 | **Match** MVP |
| Mission special ships | Bible ShipSyst/Dude | `nov_misn_spawn_specials` role=2 | **Match** MVP |
| Mission ShipGoal disable/board | Bible 1/2 | special_quota + boarding | **Match** MVP |
| Mission AvailBits + On* bits | CE offsets + Bible | `nov_misn_*` + bits | **Match** |
| Mission AvailRecord / AvailRating | Bible + CE @4/@6 | `nov_misn_avail_*` | **Match** |
| Mission OnRefuse | CE @0x15b | `nov_misn_refuse` | **Match** |
| Control bits array 10k | Bible | `nov_bits` | **Match** |
| Pilot save/load | CE block A read (R10) | NOVP v2 F5/F9 + missions/meta + `.plt` import | **Close** — block B (ranks, tribute) still unread |
| Sound / music | loading-sounds strings | cue counters | **Close** MVP; mixer **RE-first**/non-goal |
| Boarding | `00482940` + disable thresholds | `nov_traffic_board_attempt` | **Close** |

---

## Adversarial residual list

| ID | Residual | PE anchor | Engine locus | Disposition |
|----|----------|-----------|--------------|-------------|
| R1 | Thrust writer (+0x20/+0x24) | FUN_0043b020 + DAT_005754ac=4.0 | `nov_body_thrust_write_pf` | **Match** — PE writer + tests |
| R2 | Hypergate dest UI | §17 #2 | hyper dest list in `main.c` | **Close** — playable list; PE chrome open |
| R3 | HandleShot hit detail | `00435830` **doc** | `nov_combat_step` / `apply_hits` | **Match** — ABS AABB + damage order |
| R4 | Control-bit VM **address** | `00447f20` / `00449020` / `00448020` | `nov_bits_*` | **Match** — address located 2026-08-01 |
| R5 | Afterburner formula | `PlayerMovementInput`/`GetAfterburnerFuelRate`; DATs read | `nov_body_step_boost` + `nov_pilot_afterburn_rate` | **Match** — [afterburner.md](afterburner.md); NPC AB state 17 → T5 |
| R6 | Full AI odds graph | CalcAIOdds `004133f0` + AI_Routines **doc** | `nov_ai_calc_odds` | **Match** — PE ratio write; courage armor-flee only (no invented odds→FLEE) |
| R7 | Special ship spawn | Bible ShipSyst/Dude @34/@36 | `nov_misn_spawn_specials` role=2 | **Match** (closed) |
| R8 | Outfit Availability/OnPurchase | CE @0x2e/@0x12e, PE shop | shop gate + buy apply | **Match** (closed) |
| R9 | Escorts DITL 1012 chrome | `00446150` | LAND_ESCORTS + dismiss_nth | **Close** |
| R10 | CE pilot file format | block A read; block B open | `nov_plt` import + NOVP v2 | **Close** — format Match per pilot-file-ce.md; block B still unread |
| R11 | Land dwell PE timer | TryLandOrDock | `NOV_LAND_DWELL_S` 0.5s | **Close** (timer unexported) |
| R12 | Bit ops O/E/R/S/G/K… | Bible | implemented in VM | **Match** (closed) |
| R13 | AvailRecord/AvailRating | Bible + CE @4/@6 | `nov_misn_avail_*` | **Match** (closed) |
| R14 | OnRefuse CE packing | CE @0x15b, Bible | `nov_misn_refuse` | **Match** (closed) |
| R15 | PickupMode BOARD cargo | PE PickupMode=2; CE 350/155/394 DROP_RETURN return=-1 | `note_boarded` + drop on any land | **Match** — CE board+land completes and pays |

### Gap split (open implement vs RE)

| Kind | Count | IDs |
|------|------:|-----|
| **Missing** | 0 | — |
| **RE-first** | 0 | — (R4, R10 and R22 all closed 2026-08-01) |
| **Close** (open polish) | 3 | R2, R9, R11 |
| **Match** (closed) | 9 | R1, R3, R6, R7, R8, R12, R13, R14, R15 |

**RE-first** = PE fact still open (address, formula, format) — do not invent.  
**Missing** = PE documented enough that engine should implement clean-room now.  
**Close** = intentional MVP/chrome divergence with note.

---

## What changed (history)

1. Spob `flags2` + uninhabited / hypergate / wormhole  
2. Outfit price/mass PE helpers; buy/sell use them  
3. Ship mass @ +0x3e; stock weapons seeded for trade-in  
4. Land approach box 250 + dwell before green L  
5. Damage order + shield recharge; accel/10000; land R ×1.75  
6. Port DLOG/DITL/PICT chrome; bar layout fixed to PE 2×2 (2026-07-29)  
7. Escort fight + apply_hits wingman pools (2026-07-29)  
8. **Control-bit Bible VM** + misn AvailBits/On* CE offsets; SYSTEM-CATALOG (2026-07-29)  
9. R() one-arm random; S/G/K/D/X/A/F sinks; outf Availability/OnPurchase/OnSell; CE blob tests  
10. Sxxx auto-start via load+accept; D/A/F on mission On* paths; CE 129→797 on_land test  
11. Mission special ships ShipSyst/Dude spawn (role=2 HOSTILE/FRIENDLY); nov-test-specials  
12. Boarding PE disable 33%/10% (Flags 0x0010), crew 0 block, board_attempt odds  
13. Escorts DLOG 1012 (FUN_00446150): load chrome, list, dismiss_nth  
14. `nov_misn_world` unifies On* set-fx (store/syst/spob/cal); accept/abort/on_land/day_pass/combat  
15. Lifecycle matrix OnAccept/Success/Abort/Failure × b/G/D + CE S797 on Accept/Abort/Failure  
16. ShipGoal DISABLE/BOARD: `special_quota` + role=2 scan / note_boarded  
17. AvailRecord/AvailRating Bible gates on offers; pilot legal + combat_rating  
18. OnRefuse CE @0x15b + `nov_misn_refuse` (CE 129→b511); port UI Partial→Close; catalog hygiene  
19. **2026-07-29 comparison pass:** full curated-root map; residual dispositions aligned; [pe-engine-map.md](pe-engine-map.md); census-terminal PE wording (no sketch/raw/undoc for `doc` addrs)

---

## Legal

Greenfield reimpl; decomp under `docs/re/decomp/` is reference only.
