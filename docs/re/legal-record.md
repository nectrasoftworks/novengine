# Legal record / crime system — PE reverse

**Date:** 2026-07-29 · **Confidence:** A (decomp + DAT reads + Bible)
**PE anchors:** `FUN_00466fc0` (entry, called from `ApplyShotDamage 004192d0`)
· `FUN_00467140` (per-system apply + propagation) · records at
`DAT_00733bc8` · recursion guard `DAT_007cc590` · govt penalty table at
runtime `govt+0x48 + kind*2`.

## The record is per system, not global

PE stores **one i16 per system** in `DAT_00733bc8[syst]`, clamped to
±32000 (the low bound is written as `0x8300` = −32000). The engine previously
had a single `pilot.legal` int; that is now a view onto the current system's
entry.

Each system's starting value is its government's Bible **InitialRec**
("the player's initial legal record in systems controlled by this govt").

## Crime kinds

`FUN_00466fc0(syst, victim_govt, kind, misn_index)`; `kind` indexes the
government's penalty table, which is the Bible penalty fields in order:

| kind | Bible field | Raised by |
|-----:|-------------|-----------|
| 0 | SmugPenalty | smuggling detected |
| 1 | DisabPenalty | disabling a ship (`ApplyShotDamage` when shields ≤ 0) |
| 2 | BoardPenalty | boarding / piracy |
| 3 | KillPenalty | destroying a ship (`ApplyShotDamage` on death) |
| 4 | ShootPenalty | shooting a ship (Bible notes this is ignored) |

Governments with flag `0x0800` are exempt: `FUN_00466fc0` returns immediately
and nothing is recorded.

## Propagation (`FUN_00467140`)

For the crime system, each reached system computes a **signed delta** from the
relationship between *its* government and the victim's, then applies
`record[syst] -= delta` (so a positive penalty makes you more criminal):

| System's government | Delta |
|---------------------|-------|
| the victim's own govt | +penalty(victim) — full |
| allied with the victim | +penalty(victim) — full |
| **not** allied (enemy or unrelated) | −penalty(system govt) × 0.5 — *improves* your record |
| independent space (govt −1) | +penalty(victim) × 0.25, or −penalty × 0.5 if the victim is xenophobic |
| independent **victim** | only xenophobes (−½) and nosy govts (flag 0x0002, +½) care |

Then the crime spreads along the system's **hyperlinks**, multiplying the
scale by **0.65** per hop (`DAT_005757e8`), with `DAT_007cc590` preventing a
system from being visited twice. This is the Bible's "allied governments
communicate your actions" and "doing evil deeds to one government will
improve your rating with its enemies", implemented as a decaying flood fill.

Constants: cross-government scale `0.5` (`DAT_005757c8`), independent space
`0.25` (`DAT_005757f0`), hop decay `0.65` (`DAT_005757e8`), initial scale
`1.0` (`DAT_00575778`), clamps ±32000 (`DAT_005757e0`/`DAT_005757e4`).

## Consumers

- `nov_govt_hostile_to_player`: a record below −CrimeTol makes that
  government's warships attack (Bible CrimeTol).
- Mission availability already gates on AvailRecord
  ([avail-record-rating.md](avail-record-rating.md)).
- Police scans fine the player **ScanFine** when the record is still above
  CrimeTol — see [police-scan.md](police-scan.md).

## Engine mapping

| PE | Engine |
|----|--------|
| `DAT_00733bc8[syst]` | `nov_legal.rec[]` (2048 systems) |
| `DAT_007cc590` guard | `nov_legal.seen[]` |
| `FUN_00466fc0` | `nov_legal_apply` (incl. flag 0x0800 exemption) |
| `FUN_00467140` delta | `nov_legal_delta` |
| penalty table | `nov_legal_penalty` over gövt fields |
| InitialRec seeding | `nov_legal_init` |
| topology | `nov_legal_map_load` from sÿst govt + hyperlinks |

Crimes are queued on `nov_traffic` (`nov_traffic_push_crime`) when the player
kills or disables a ship, and drained in the main loop into `nov_legal_apply`;
`pilot.legal` is refreshed from the current system after each crime and on
every hyper jump. Records persist in **NOVP v4** (sparse: only non-zero
systems are written).

Tests: `nov-test-legal` (penalties, all five relationship cases, propagation
with decay, accumulation, clamps, exempt govts, and a CE-data check that a
kill in Sol spreads across the galaxy), plus the v4 round trip in
`nov-test-save`.

Residuals: the mission-index argument of `FUN_00466fc0` (mission-related
cargo is exempt from smuggling checks); the `DAT_005914c4`-driven fleet
reaction loop in `FUN_00466fc0` that makes nearby patrols respond to a
fresh crime. ScanFine / smuggling checks now live in
[police-scan.md](police-scan.md).
