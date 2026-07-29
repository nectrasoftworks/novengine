# novengine vs Ghidra Bible (compliance)

**Date:** 2026-07-29 (adversarial PE-align pass)  
**Bible:** [GHIDRA-BIBLE.md](GHIDRA-BIBLE.md)  
**Catalog:** [SYSTEM-CATALOG.md](SYSTEM-CATALOG.md)  
**Task list:** [../TASKS.md](../TASKS.md)

Legend: **Match** · **Close** · **Partial** · **Missing** · **RE-first** (needs PE before implement)

---

## Scorecard — physics / world / economy

| Area | Bible / PE | Engine | Status |
|------|------------|--------|--------|
| Tick 30 Hz | yes | `NOV_TICK_HZ` | **Match** |
| Speed/100 | yes | yes | **Match** |
| Accel/10000 | yes | yes | **Match** |
| Turn ×3 °/s | yes | yes | **Match** |
| Land AABB | yes | yes | **Match** |
| Land \|v\| 0.75/frame/axis | yes | 22.5 px/s | **Match** |
| Land R = 75 or width×1.75 | yes | spin xSize ×1.75 | **Match** |
| Approach near 250 | yes | yellow box / approach | **Match** |
| Dwell before commit | PE timer | 0.5 s continuous in box | **Close** (timer value unexported) |
| Uninhabited no port | yes | denied | **Match** |
| Hypergate transit | flags2 | L opens hyper map | **Match** |
| Wormhole transit | flags2 | L random hyperlink jump | **Match** |
| resource.map BE | yes | yes | **Match** |
| spin 1000 / 3000 | yes | yes | **Match** |
| Gun exits + inaccuracy ° | yes | yes | **Match** |
| Energy→shields, mass→armor | yes | yes | **Match** |
| ShieldRech 1000/frame | yes | recharge in space | **Match** |
| Fuel 100/jump | yes | yes | **Match** |
| Outfit price 0x200 | `0046e910` | `nov_outf_price` | **Match** |
| Outfit mass 0x400 | `0046e950` | `nov_outf_mass_tons` | **Match** |
| Buy / sell 50% | yes | Enter / V | **Match** |
| Trade-in 25%+50% | yes | hull + inv (stock seeded) | **Match** |
| Hyperlinks + fuel debit | yes | yes | **Match** |
| Nebula on system | yes | yes | **Match** |
| JumpIn / multi-day hyper | chrome | instant | **Close** (non-goal cinematic) |
| Control-bit test/set grammar | Bible full | `nov_bits_eval_ctx` / `apply_ctx` incl. R/O/E/S/G/K… | **Match** |
| Control-bit PE VM entry | §17 #4 | address open only | **RE-first** |
| Afterburner | AfterBurn string only | — | **RE-first** (formula unexported) |
| Named integrator | §17 #1 | Euler + clamp | **Close** / **RE-first** address |

---

## Scorecard — port UI (PE-first)

| Screen | PE | Engine | Status |
|--------|-----|--------|--------|
| Spaceport DLOG 1000 / PICT 8500 | hub services | Float + DITL hit + landscape | **Close** (leave DITL chrome) |
| Trade 1001 / 8510 | `0048c730` levels + 1.25 | Implemented | **Close** |
| Outfit 1002 / 8502 | `0048ea70` | List + buy + Availability/OnPurchase | **Close** |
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

| Area | Engine | Status |
|------|--------|--------|
| Stock weapons + projectiles | yes | **Close** (step PE unnamed) |
| NPC spawn + return fire | CRUISE/ENGAGE/FLEE + FOF | **Close** |
| AI states / flee courage | `nov_npc_ai_think` | **Close** (odds graph RE-first) |
| Escorts / fleet fight+hits | hire 6; ENGAGE; apply_hits wingman pools | **Match** gameplay MVP |
| Mission cargo/kill/escort/time | S1/S6/S11 | **Match** MVP |
| Mission special ships | ShipSyst/Dude spawn role=2 | **Match** MVP |
| Mission ShipGoal disable/board | Bible 1/2 + boarding | **Match** MVP |
| Mission AvailBits + On* bits | CE offsets + Bible VM | **Match** |
| Mission AvailRecord / AvailRating | Bible + CE @4/@6 | **Match** (`nov_misn_avail_*` + pilot) |
| Mission OnRefuse | CE @0x15b + Bible | **Match** `nov_misn_refuse` |
| Control bits array 10k | `nov_bits` | **Match** |
| Pilot save/load | NOVP F5/F9 | **RE-first** CE format; NOVP MVP **Close** fields |
| Sound / music | cue counters | **Close** MVP; mixer **RE-first**/non-goal |
| Boarding | PE 33%/10% disable + crew + odds (`00482940`) | **Close** |

---

## Adversarial residual list

| ID | Residual | PE anchor | Engine locus | Disposition |
|----|----------|-----------|--------------|-------------|
| R1 | Named ship integrator | §17 #1 | `nov_body_step` | **RE-first** / Close Euler |
| R2 | Hypergate dest UI | §17 #2 | hyper map | **RE-first** / Close |
| R3 | Named projectile hit | §17 #3 | `nov_combat_step` / apply_hits | **RE-first** / Close rules |
| R4 | Control-bit VM **address** | §17 #4, `00416100` string | `nov_bits_*` | **RE-first** address; grammar **Match** |
| R5 | Afterburner formula | AfterBurn `0056b15d` | — | **RE-first** |
| R6 | Full AI odds graph | `00417600` slot 0x14 | courage flee | **RE-first** / Close MVP |
| R7 | Special ship spawn | Bible ShipSyst/Dude @34/@36 | `nov_misn_spawn_specials` role=2 | **Match** MVP (closed) |
| R8 | Outfit Availability/OnPurchase | CE @0x2e/@0x12e, Bible, PE +0x169 | shop gate + buy apply | **Match** (closed) |
| R9 | Escorts DITL 1012 chrome | `00446150` | LAND_ESCORTS + dismiss_nth | **Close** |
| R10 | CE pilot file format | Pilots/ | NOVP v1 | **RE-first** (format incomplete) |
| R11 | Land dwell PE timer | TryLandOrDock | 0.5s | **Close** (timer unexported) |
| R12 | Bit ops O/E/R/S/G/K… | Bible | implemented in VM | **Match** (closed) |
| R13 | AvailRecord/AvailRating | Bible + CE @4/@6 | `nov_misn_avail_*` | **Match** (closed) |
| R14 | OnRefuse CE packing | CE @0x15b, Bible | `nov_misn_refuse` | **Match** (closed) |

**Catalogued PE-specified rules with complete constants/grammar are Match or Close-with-note.** Residuals above are RE-first (with PE-blocked evidence under scratch when export fails) or Close chrome/timer — not invented formulas.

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

---

## Legal

Greenfield reimpl; decomp under `docs/re/decomp/` is reference only.
