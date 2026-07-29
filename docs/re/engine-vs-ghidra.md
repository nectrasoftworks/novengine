# novengine vs Ghidra Bible (compliance)

**Date:** 2026-07-28  
**Bible:** [GHIDRA-BIBLE.md](GHIDRA-BIBLE.md)

Legend: **Match** · **Close** · **Out of scope** (needs more PE / not in bible as implementable rule)

---

## Scorecard (post-alignment)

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
| Dwell before commit | PE timer | 0.5 s (15 frames) continuous in box | **Close** (PE unit scale ambiguous; hold required) |
| Uninhabited no port | yes | denied | **Match** |
| Hypergate transit | flags2 | L opens hyper map | **Match** |
| Wormhole transit | flags2 | L random hyperlink jump | **Match** |
| resource.map BE | yes | yes | **Match** |
| spin 1000 / 3000 | yes | yes | **Match** |
| Gun exits + inaccuracy ° | yes | yes | **Match** |
| Energy→shields, mass→armor | yes | overflow energy to armor | **Match** |
| ShieldRech 1000/frame | yes | recharge in space | **Match** |
| Fuel 100/jump | yes | yes | **Match** |
| Outfit price 0x200 | × ship mass field | `nov_outf_price` | **Match** |
| Outfit mass 0x400 | × ship×0.01 | `nov_outf_mass_tons` | **Match** |
| Buy / sell 50% | yes | Enter / V | **Match** |
| Trade-in 25%+50% | yes | hull + inv (stock seeded) | **Match** |
| Hyperlinks + fuel debit | yes | yes | **Match** |
| Nebula on system | yes | yes | **Match** |
| JumpIn / multi-day hyper | chrome | instant | **Close** (visual/time only) |
| Control-bit VM | expressions | always allow stock filter | **Out of scope** (needs expression RE) |
| Afterburner | string only | — | **Out of scope** (no PE formula) |
| Named integrator | open address | Euler + clamp | **Close** (units match PE load) |

**Implementable bible rules: matched.** Remaining rows are presentation, unlocated PE, or need a control-bit interpreter not yet reverse-engineered.

---

## What changed to reach this

1. Spob `flags2` + uninhabited / hypergate / wormhole handling  
2. Outfit price/mass PE helpers; buy/sell use them  
3. Ship `mass` @ +0x3e; stock weapons seeded into pilot for trade-in  
4. Land approach box 250 + dwell before green L  
5. Damage order + shield recharge  
6. Accel /10000 and land R ×1.75 (prior pass)

---

## Legal

Greenfield reimpl; decomp under `docs/re/decomp/` is reference only.
