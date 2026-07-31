# Walkthrough conformance sweep

`nov-test-walkthrough` checks every CE `mïsn` record against 4,668
expectations distilled from Slagblah's EVN 1.0.3 walkthroughs
(`walkthrough/data/conformance.tsv`, built by
`walkthrough/tools/gen_conformance.py` from the parsed graph). Every
one of the corpus's 411 ResIDs resolves against CE data.

Checked per mission: AvailBits and all six On* set-expressions
(whitespace-normalized), AvailRandom/Record/Rating, PayVal, CompGovt,
CompReward, TimeLimit, cargo, AvailLoc, and the travel/return/avail
stellar specs (including the Bible's coded govt-stellar ranges).

## Parser bugs the first sweep caught

1. **OnAccept and OnRefuse were swapped.** The slots at 0x15b/0x25a
   were mapped backwards, so every mission's accept effects ran on
   refusal and vice versa. Proof: mïsn 129 has `b511` (the underway
   bit that OnFailure's `!b511` clears) at 0x15b and the documented
   Polaris refusal fork (`S781 b4444`) at 0x25a. 32 missions showed
   the exact crosswise swap; 73 more had their OnAccept sitting in
   on_refuse with an empty on_accept.
2. **TimeLimit is at disk +0x40, not +0x44.** All six United
   Shipping / Gli-tech deadline missions carry their 70/50/40/25-day
   limits at +0x40; +0x44 is −1 across CE, so every deadline parsed
   as "none" and timed failure never fired. CanAbort stays at +0x42.
3. **OnShipDone exists at 0x660** (after the six 255-byte slots from
   0x5c and the two dwords at 0x656/0x65a) and was not parsed at all.

## The allowlist

`walkthrough/data/conformance-allow.tsv` carries the 137 reviewed
divergences between the 1.0.3 walkthroughs and CE data — they are
reported but do not fail the sweep. Classes:

- **Set-expression drift** (106): CE added or changed tokens — e.g.
  auto-start chains (`S837`/`S838` on the Polaris 7a/8a successes),
  abort cleanups (`!b511 !b515 !b518` on the Wild Geese line), and
  Gli-tech outfit removals (`D140`…). BountyHunter1's guard bit moved
  from `b0` to `b96`.
- **Narrative simplification** (12): the walkthrough names the spöb a
  player typically sees where CE uses a coded spec (govt-random
  stellar, chained return-only hops), e.g. Auroran 1 is available at
  `20007` = any *non*-Auroran world.
- **CE rebalance** (6): availability percentages, one CompGovt, one
  CompReward.
- **Jünk-typed mission cargo** (13): CE gives some missions cargo
  types ≥ 6 (jünk); the engine does not support jünk yet.

## Campaign graph replay

`nov-test-campaign` (walkthrough/data/campaign.tsv, gen_campaign.py)
walks every storyline in play order through the engine — the bits VM
applies each mission's OnAccept/OnShipDone/OnSuccess on the main line,
forks branch off it (OnRefuse from the offer state, OnAbort/OnFailure/
OnShipDone from the accepted state), and unreachable targets get the
cron layer's day ticks (mission-delay crons) before judgment. All 257
semantic edges of the graph traverse: 244 directly, 13 via story
history (the corpus lists some targets out of play order, repeats
one-shot missions narratively, or splits one encounter across
duplicate nodes). 38 "assists" mark spots where a prerequisite lives
in a mission the corpus never lists; assisted bits are reverted after
the node unless the mission's own strings manage them, so concurrent
storyline underway-bits (b511 and friends) cannot poison later gates.

Wiring OnShipDone (0x660) into the lifecycle — it fires once, the
moment the ShipGoal quota is met — was a prerequisite of the replay
and is now engine behavior.

## Still uncovered

Expectations exist only where the walkthrough states a concrete value;
fields the corpus never quantifies (DispWeight, DatePostInc, aux
ships, text ids) are not swept, and the replay drives bit state, not
the spatial game (it does not fly the routes or fight the bounties).
