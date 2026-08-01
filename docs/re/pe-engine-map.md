# PE catalog → novengine map (comparison phase)

**Date:** 2026-07-29 (engine Match pass)  
**PE census:** terminal (`doc` | `skip:*`), 3281 rows — [FUNCTION-CENSUS.md](FUNCTION-CENSUS.md)  
**Scorecards:** [engine-vs-ghidra.md](engine-vs-ghidra.md) · [SYSTEM-CATALOG.md](SYSTEM-CATALOG.md)  
**Rule:** clean-room only; decomp is reference, never paste into `src/`.

This file is the **single implementer-facing map** for curated PE roots and residual
gaps. Bulk anonymous `FUN_*` census rows are not listed here until a deepen pass
assigns a game role.

Legend: **Match** · **Close** · **Partial** · **Missing** · **RE-first**

---

## Curated PE roots → engine

| PE addr | PE name | Census | Engine locus | Disposition | One-line reason |
|---------|---------|--------|--------------|-------------|-----------------|
| `00417600` | GameLoop | doc | `src/main.c` `while (running)` (+ mode switch) | **Close** | SDL/event main loop covers sim+UI+land modes; PE profiler slots / exact frame chrome not mirrored |
| `004186b0` | FrameSimUpdate | doc | `src/main.c` space tick (`nov_body_step`, `nov_combat_step`, `nov_world_step`, `nov_traffic_*`) | **Close** | Per-frame orchestration present; PE call order / profile slots collapsed into one tick path |
| `00433050` | HandleShip | doc | `nov_body_step` / `nov_body_thrust_write_pf` | **Match** | PE ThrustVelWriter 0043b020 + pos integrate + disabled damp |
| `0044aa70` | UpdatePlayer | doc | `src/main.c` player input / fire / land / hyper | **Close** | Player frame distributed across main; PE-sized single function not one symbol |
| `00401000` | AI_Routines | doc | `nov_ai_decide` + `nov_npc_ai_order_step` | **Close** | AiType dispatch, PE order enum, govt/odds+shield retreats shipped; PE 24 movement states + frame slicing residual — [ai-and-npcs.md](ai-and-npcs.md) |
| `00435830` | HandleShot | doc | `nov_combat_step` + `apply_hits*` | **Close** | Damage core Match (R3); integrator chrome (guided/prox/trails) partial — [audit A4](audit-pe-fidelity.md) |
| `004133f0` | CalcAIOdds | doc | `nov_ai_calc_odds` + govt MaxOdds retreat | **Close** | Ratio Match, MaxOdds retreat wired via gövt; player rating scale residual — [ai-and-npcs.md](ai-and-npcs.md) |
| `004642e0` | GetMaxSpeed | doc | `nov_ship_motion_params` (`src/nov_ship.c`) via `nov_body_step` | **Close** | Player Match; NPC multiplier chain missing — [audit A1](audit-pe-fidelity.md) |
| `00457580` | TryLandOrDock | doc | `nov_world_land_target` / `nov_world_land_update` / approach helpers | **Match** | AABB, \|v\|≤0.75/frame, R=75 or ×1.75, uninhabited/hypergate/wormhole; dwell **Close** (R11) |
| `00462410` | GetStellarSpriteSize | doc | `stellar_land_radius` in `src/nov_world.c` | **Match** | Land R from display size ×1.75 (fallback 75) |
| `00462390` | SpriteBoundWidth | doc | `stellar_land_radius` uses `disp_w` / max(w,h) | **Close** | Engine uses spin display dims, not a separate PE bound-width helper |
| `004ce4d0` | LoadResourceMap | doc | `nov_rmap_parse` via `nov_store_load_game_dir` | **Match** | BRGR resource.map BE parse |
| `0046e910` | OutfitPrice | doc | `nov_outf_price` | **Match** | Cost + mass-flag scale |
| `0046e950` | OutfitMass | doc | `nov_outf_mass_tons` | **Match** | Mass + proportional flag |
| `0046fde0` | ProfileRegister | doc | — (no engine profiler) | **Close** | PE debug profiler chrome; non-goal for play |
| `0046fe20` | ProfileBegin | doc | — | **Close** | non-goal (same) |
| `0046fe80` | ProfileEnd | doc | — | **Close** | non-goal (same); PE also writes `profile.txt` |
| `0048ea70` | OutfitShopDialog | doc | `nov_port_ui` outfit + `nov_port_build_outfits` / buy path | **Close** | List+buy+Availability/OnPurchase; DITL chrome deferred |
| `004bd3c0` | ShipEconomyLoad | doc | `nov_ship` parse + `nov_port_*` trade-in/price | **Close** | Speed/accel/mass load Match; PE stellar-ID warning strings not ported |
| `004ca2c0` | DebugDumpFuel | doc | — | **Close** | PE `pilotlog.txt` debug dump; non-goal |
| `00428340` | HandleShipDisplay | doc | `src/main.c` ship/NPC draw (+ glow) | **Close** | SDL presentation path; not PE sprite-world display helper |

Machine-readable twin: [pe-engine-map.tsv](pe-engine-map.tsv).

---

## Residual list (implement / RE queue)

| ID | Topic | PE | Engine | Disposition | What “done” needs |
|----|-------|----|--------|-------------|-------------------|
| R1 | Thrust writer (`ship+0x20/+0x24`) | FUN_0043b020 **doc** + DAT_005754ac=4.0 | `nov_body_thrust_write_pf` / `nov_body_step` | **Match** | PE writer named + constants exported + tests |
| R2 | Hypergate destination UI | §17 #2 | L → hyper dest list in main | **Close** | PE dest-picker chrome; engine list is playable |
| R3 | HandleShot hit detail | `004192d0` ApplyShotDamage **doc** | `apply_damage_ship` | **Match** | shields-gate-armor + −10% floor + flag 0x20 pierce; audit A4 |
| R4 | Control-bit VM **address** | string `00416100`; grammar Bible | `nov_bits_eval_ctx` / `apply_ctx` | **RE-first** | PE entry address only; grammar **Match** |
| R5 | Afterburner formula | `PlayerMovementInput` 0044c8d0 + `GetAfterburnerFuelRate` 0046e060 | `nov_body_step_boost` ×1.8 + `nov_pilot_afterburn_rate` + Z (PE default) in `nov_player.c` | **Match** | Cap ×1.8 (DAT_00575610), drain ModVal/sec (ModType 15); [afterburner.md](afterburner.md); NPC AB (AI state 17) → T5 |
| R6 | Full AI odds graph | CalcAIOdds `004133f0` + gövt MaxOdds | `nov_ai_calc_odds` + `nov_ai_retreat_on_odds` | **Close** | Ratio + MaxOdds retreat shipped; player rating scale residual — [ai-and-npcs.md](ai-and-npcs.md) |
| R7 | Special ship spawn | Bible ShipSyst/Dude | `nov_misn_spawn_specials` | **Match** | closed |
| R8 | Outfit Availability/OnPurchase | CE + PE shop | shop gate + buy apply | **Match** | closed |
| R9 | Escorts DITL 1012 | `00446150` | LAND_ESCORTS + `nov_escort_dismiss_nth` | **Close** | chrome |
| R10 | CE pilot file format | Pilots/ incomplete | NOVP v2 multi-session | **RE-first** | CE layout open; NOVP v2 covers playthrough state |
| R11 | Land dwell PE timer | TryLandOrDock `0x2ee` uninhabited path | `NOV_LAND_DWELL_S` 0.5s | **Close** | PE timer not fully exported for inhabited dwell |
| R12 | Bit ops O/E/R/S/G/K… | Bible | `nov_bits_*` | **Match** | closed |
| R13 | AvailRecord/AvailRating | Bible + CE | `nov_misn_avail_*` | **Match** | closed |
| R14 | OnRefuse packing | CE @0x15b | `nov_misn_refuse` | **Match** | closed |
| R15 | PickupMode BOARD cargo | PE PickupMode=2; CE 350/155/394 (DROP_RETURN return=-1) | `note_boarded` + drop any land | **Match** | Board loads cargo; return=-1 drop on land; CE complete+pay |

### Playability residuals (inventory 2026-07-29)

Full write-up: [PLAY-GAPS-INVENTORY.md](PLAY-GAPS-INVENTORY.md). **Classify before code.**

| ID | Topic | PE anchors | Engine | Disposition | What “done” needs |
|----|-------|------------|--------|-------------|-------------------|
| R16 | Main menu / boot | MainScreen family `00486880/0048bfb0/0048c210/0048c580/004861b0/00486ed0` — [main-menu.md](main-menu.md) | `nov_menu_*` PE tick rates, rollover 607 fade, press tracking, New/Open stay-at-menu flow, pilot panel | **Match** | Logic 1:1; residual chrome: pixel-mask hit, pilot name/thumbnail, prefs/about DLOGs |
| R17 | Escort form-up | max 6 `00468920`; parent +0x9a | `nov_escort_formup_point` + hold band | **Close** | slot trail; PE matrix unexported |
| R18 | Traffic spawn call sites | syst dudes @+68 | `respawn_system_traffic` on menu→space, land leave, hyper, F9 | **Match** | shipped spawn path |
| R19 | Radar FOF colors | RadarDraw `0045d600` + `PlayerHasIFF` 004654b0 | IFF-gated FOF colors + density fat blips | **Match** | colors need IFF outfit (ModType 14); target blink + interference static residual |
| R20 | dësc `{b}/{G}/{P}` | Bible dual-string; CE fixture | `nov_desc_expand` + port UI | **Match** | nov-test-desc |
| R21 | Shipyard gates | Availability CE **+108** | tech + Availability bits | **Match** (Avail); Require **Close** | nov-test-ships |
| R22 | Radio / hail | HandleShip person branch only | none | **RE-first** | PE hail strings/hooks |

### Gap split (open work only)

| Disposition | IDs | Meaning for next phase |
|-------------|-----|------------------------|
| **Missing** | *(none)* | — |
| **RE-first** | R4, R5, R10, **R22** (+ audio mixer non-goal) | Bit VM address, afterburner DAT, CE pilot, hail tables |
| **Close** | R2, R9, R11, **R17**, R21-Require + port UI chrome | Form-up geometry MVP; Require offsets |
| **Match (play residuals)** | **R16, R18–R21 (Avail)** | Menu, spawn wire, radar, desc, shipyard Avail |
| **Match** | R1, R3, R6–R8, R12–R15 + physics/combat/AI roots | Shipped + tests |

---

## Subsystem summary (RE-PROCESS priority)

| Subsystem | PE anchors | Engine | Overall |
|-----------|------------|--------|---------|
| Entry / frame tick | GameLoop, FrameSimUpdate | `main.c` loop | **Close** |
| Resource load | LoadResourceMap | `nov_rmap` / `nov_store` | **Match** |
| Player + ship layouts | HandleShip notes, bible | `nov_ship` / pilot | **Close** (offsets partial) |
| Flight + land | HandleShip, TryLand*, GetMaxSpeed, sizes | `nov_phys`, `nov_world` | **Match** (R1 thrust writer) |
| Combat | HandleShot | `nov_combat`, apply_hits | **Match** (R3 AABB hits) |
| NPC AI / odds | AI_Routines, CalcAIOdds | `nov_npc_ai_think` / `nov_ai_calc_odds` | **Match** (R6) |
| Port UI | OutfitShop + dialog family | `nov_port_ui` | **Close** |
| Missions + bits | misn CE + `00416100` string | `nov_misn`, `nov_bits` | **Match** grammar; R4 address **RE-first** |
| Outfits / trade | OutfitPrice/Mass, shop | `nov_outf`, `nov_port`, `nov_trade` | **Match** |
| Escorts | hire/dialog PE | `nov_escort` | **Match** gameplay / **Close** chrome |
| Save / audio | CE format open; loading sounds | NOVP v2 `nov_save` / `nov_sound` | **Match** multi-session NOVP; CE **RE-first**; audio **Close** |

---

## Next implement order (from this map)

1. **R5** afterburner when remaining DAT scales exported.  
2. **R4/R10** PE bit-VM address / CE pilot format if format-compat required.  
3. Port/UI **Close** chrome only as play polish (non-blocking).

Do **not** start implement work by re-scanning all 3281 census rows.
