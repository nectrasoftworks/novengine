# Campaign playthrough readiness

Assessed 2026-07-31 against the 380 campaign missions the walkthrough
corpus resolves in CE data, on top of the two harnesses that pin the
mission layer: the conformance sweep (`nov-test-walkthrough`, every
mission's fields against ground truth) and the campaign replay
(`nov-test-campaign`, all 257 story branches through the bits VM and
cron layer).

**Verdict: the campaign is mechanically playable today through the
main storylines' bread-and-butter missions. Three enumerable gaps
would stop a player at specific story beats.**

## Proven ready

- **Mission logic end-to-end** — availability gating (bits, record,
  rating, random, stellar specs), accept / refuse / abort / success /
  failure with all seven On* hooks (OnShipDone included), Sxxx
  auto-starts, real time limits, CompGovt failure penalties.
- **Goal types covering most of the campaign** — delivery and travel,
  DESTROY, DISABLE, BOARD, ESCORT, with special ships spawning in
  their ShipSyst. Cargo pickup/dropoff modes work. The 176 missions
  with jünk-typed cargo (Michaleen, supplies, …) are mechanically fine
  — the cargo occupies hold and delivers — but display a commodity
  name, since jünk resources are not parsed.
- **Supporting systems** — crons load and tick daily against pilot
  bits; hyperspace, landing clearance (MinStatus with the mission
  override and rank bypass), police scans and smuggling, legal
  records, ranks, boarding, escorts, the PE-chrome port UI, saves.

## Gap 1 — offer surfaces (blocks 21 missions outright)

Offers are built for the mission computer (65 campaign missions), the
bar (208) and the main spaceport (85), but **not** for the trading
center (4), shipyard (5) or outfitter (12). Until offers are built on
entering those three port screens, those 21 missions can never be
offered in play, and some sit on storylines. Cheapest fix by far: the
per-location `nov_misn_build_offers` call pattern already exists.
(The single AvailLoc-2 mission is served by the përs LinkMission hail
path.)

## Gap 2 — observe / rescue / chase goals (25 story-critical missions)

Every major string uses them: the Polaris observation beats, Rebel
"Defend Rebel II", Rescue Raczak, Federation and Pirate scouting.
Bible semantics are modest against existing machinery:

| Goal | Bible rule | Engine leverage |
|------|-----------|-----------------|
| 4 OBSERVE | be in-system with the specials (cloaked ships must be onscreen; no cloak modeled yet, so presence suffices) | specials already spawn per ShipSyst |
| 5 RESCUE | specials start disabled; board one | boarding + note_boarded exist |
| 6 CHASE | specials all dead or driven to jump out | NPCs already hyper out |

Roughly the size of the DISABLE/BOARD work that is already done.

## Gap 3 — fidelity, not blockers

- **AvailShipType** (8 missions, e.g. the Vell-os Dart beats):
  unparsed, so those missions offer *too readily*; progression is
  unharmed.
- **DatePostInc** (41 missions): the calendar bump on completion is
  missing — pacing and deadline feel, not availability.
- **ShipStart** positions, **ShipNameID** naming, ShipBehav 2
  (attack stellars): cosmetic to rare.
- **Per-mission text ids** (BriefText … ShipDoneText at disk 52–64):
  the `4000 + (id − 128)` convention matches stock CE, so campaign
  briefings display; plugins with nonstandard ids would break.

## Confirmed safe to defer

**AuxShips** and **Require/Contribute** have *zero* uses across the
campaign's missions in CE data.

## Suggested order

1. Offer surfaces (hours; unblocks 21 missions).
2. OBSERVE / RESCUE / CHASE (one real feature; unblocks 25
   story-critical missions).
3. AvailShipType and DatePostInc as polish.

After 1–2, every mission node in the corpus should be both offerable
and completable in actual play — and the two harnesses will say so if
that claim slips.
