# novengine vs Ghidra Bible (compliance)

**Date:** 2026-07-29  
**Bible:** [GHIDRA-BIBLE.md](GHIDRA-BIBLE.md)  
**Task list:** [../TASKS.md](../TASKS.md)

Legend: **Match** · **Close** · **Partial** · **Missing** · **RE-first** (needs PE before implement)

---

## Scorecard — physics / world / economy

| Area | Bible | Engine | Status |
|------|--------|--------|--------|
| Tick 30 Hz | yes | `NOV_TICK_HZ` | **Match** |
| Speed/100 | yes | yes | **Match** |
| Accel/10000 | yes | yes | **Match** |
| Turn ×3 °/s | yes | yes | **Match** |
| Land AABB | yes | yes | **Match** |
| Land \|v\| 0.75/frame/axis | yes | 22.5 px/s | **Match** |
| Land R = 75 or width×1.75 | yes | spin xSize ×1.75 | **Match** |
| Approach near 250 | yes | yellow box / approach | **Match** |
| Dwell before commit | PE timer | 0.5 s continuous in box | **Close** |
| Uninhabited no port | yes | denied | **Match** |
| Hypergate transit | flags2 | L opens hyper map | **Match** |
| Wormhole transit | flags2 | L random hyperlink jump | **Match** |
| resource.map BE | yes | yes | **Match** |
| spin 1000 / 3000 | yes | yes | **Match** |
| Gun exits + inaccuracy ° | yes | yes | **Match** |
| Energy→shields, mass→armor | yes | yes | **Match** |
| ShieldRech 1000/frame | yes | recharge in space | **Match** |
| Fuel 100/jump | yes | yes | **Match** |
| Outfit price 0x200 | × ship mass | `nov_outf_price` | **Match** |
| Outfit mass 0x400 | × ship×0.01 | `nov_outf_mass_tons` | **Match** |
| Buy / sell 50% | yes | Enter / V | **Match** |
| Trade-in 25%+50% | yes | hull + inv (stock seeded) | **Match** |
| Hyperlinks + fuel debit | yes | yes | **Match** |
| Nebula on system | yes | yes | **Match** |
| JumpIn / multi-day hyper | chrome | instant | **Close** |
| Control-bit VM | expressions | not implemented | **RE-first** (T1) |
| Afterburner | PE formula TBD | — | **RE-first** (T4.6) |
| Named integrator | open address | Euler + clamp | **Close** |

---

## Scorecard — port UI (PE-first)

| Screen | PE | Engine | Status |
|--------|-----|--------|--------|
| Spaceport DLOG 1000 / PICT 8500 | hub services | Float + DITL hit + landscape | **Partial** (leave DITL out-of-frame audit open) |
| Trade 1001 / 8510 | levels + 1.25 | Implemented | **Close** |
| Outfit 1002 / 8502 | buy/sell | List + buy + preview 6000+ | **Partial** (no bit gate; sell partial) |
| Shipyard 1004 / 8501 | buy hull | List + trade-in + preview 5000+ | **Close** |
| Mission BBS 1006 / 8505 | board | Offers + brief tokens | **Partial** |
| Mission offer 1016 | accept/refuse | LAND_OFFER | **Close** |
| Bar 1013 / 8503 | `FUN_0047c8e0` + `FUN_004a2810` | DLOG-sized; Hire/Gamble/Holovid/Done | **Match** (layout) |
| Gamble 1023 | card game | Simplified faces | **Partial** |
| Holovid 1014 | news PICT | 9000 dismiss | **Close** |
| Player info DLOG 2000 | full sheet | Text float | **Partial** |
| Escorts dialog | `FUN_00446150` | Stub | **Missing** |
| Buttons 7500–02 | 3-slice | Loaded | **Match** |
| Status bar intf128 + PICT700 | flight HUD | Right strip + bars/radar/text | **Close** (scale option deferred) |

---

## Scorecard — combat / AI / meta

| Area | Engine | Status |
|------|--------|--------|
| Stock weapons + projectiles | yes | **Close** |
| NPC spawn from dudes + return fire | CRUISE/ENGAGE/FLEE + FOF | **Partial** (S2) |
| AI states / odds / FOF | nov_npc_ai_think | **Partial** (S2) |
| Escorts / fleet | hire max 6; ENGAGE hostile + fire player-team; form-up; hyper respawn | **Close** (S4 + fix) |
| Mission goals beyond delivery | cargo/kill/escort + TimeLimit/CanAbort/ShipGoal parse | **Close** (S1/S6/S11) |
| Control bits | bit7 high-pay gate | **Partial** (S5) |
| Pilot save/load | NOVP F5/F9 | **Partial** (S8) |
| Sound / music | cue counters | **Partial** (S9) |
| Boarding | B near crippled | **Partial** (S7) |

---

## What changed (history)

1. Spob `flags2` + uninhabited / hypergate / wormhole  
2. Outfit price/mass PE helpers; buy/sell use them  
3. Ship mass @ +0x3e; stock weapons seeded for trade-in  
4. Land approach box 250 + dwell before green L  
5. Damage order + shield recharge; accel/10000; land R ×1.75  
6. Port DLOG/DITL/PICT chrome; bar layout fixed to PE 2×2 (2026-07-29)  

---

## Legal

Greenfield reimpl; decomp under `docs/re/decomp/` is reference only.
