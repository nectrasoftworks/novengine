# EV Nova Walkthrough — RE corpus

Local mirror + linked-list graph of Slagblah’s EVN walkthroughs, structured for reverse-engineering mïsn flow, control bits, and ResIDs against CE data / Ghidra.

## Source

- **Upstream**: [https://escape-velocity.games/EVN_Walkthroughs/html/index.html](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)
- **Based on**: EV Nova 1.0.3 (Slagblah walkthroughs, last update 2004-03-03)
- **Local HTML mirror**: [`html/`](../html/) (offline copy of pages + images + CSS)
- **Machine-readable**: [`data/walkthrough.json`](../data/walkthrough.json), [`data/bit_index.json`](../data/bit_index.json)
- **Parser**: [`tools/parse_walkthrough.py`](../tools/parse_walkthrough.py)

## Stats

| Metric | Count |
|---|---:|
| nodes | 482 |
| missions | 351 |
| crons | 34 |
| link_missions | 47 |
| semantic_edges | 332 |
| bit_tokens | 669 |
| unique_resids | 411 |

## Storylines (linked lists)

### Major

- **[Vell-os](vellos.md)** — 54 nodes · [`html/vellos.html`](../html/vellos.html)
- **[Polaris](polaris.md)** — 84 nodes · [`html/polaris.html`](../html/polaris.html)
- **[Auroran](auroran.md)** — 73 nodes · [`html/auroran.html`](../html/auroran.html)
- **[Rebellion](rebellion.md)** — 68 nodes · [`html/rebellion.html`](../html/rebellion.html)
- **[Federation](federation.md)** — 68 nodes · [`html/federation.html`](../html/federation.html)
- **[Pirate](pirate.md)** — 45 nodes · [`html/pirate.html`](../html/pirate.html)

### Minor

- **[Wild Geese](wildgeese.md)** — 16 nodes · [`html/wildgeese.html`](../html/wildgeese.html)
- **[Bounty Hunter](bountyhunter.md)** — 17 nodes · [`html/bountyhunter.html`](../html/bountyhunter.html)

### Side

- **[Side Missions](sidemissions.md)** — 57 nodes · [`html/sidemissions.html`](../html/sidemissions.html)

## Reference indexes

- [ResID index](resid-index.md) — every mïsn/crön ID → node
- [Bit / token index](bit-index.md) — every `b`/`S`/`G`/`K`/… token → missions
- [Cross-storyline links](cross-links.md) — refuse/crossover edges

## Walkthrough field key (from original glossary)

Each mission node carries the PE-facing fields useful for RE:

| Field | RE use |
|---|---|
| ResID | mïsn resource id (CE blob / Nova Bible) |
| Available from / Travel to / Return to | spöb + sÿst ids |
| Ship Location / Ship Goal | special-ship spawn + goal enum |
| Location | bar / mission computer / spaceport / … |
| Random / Legal Record / Combat Rating | AvailRandom / AvailRecord / AvailRating |
| Cargo / Time Limit / Pay* | cargo, fail timer, reward |
| AvailBits | control-bit predicate |
| OnAccept / OnRefuse / OnSuccess / OnFailure / OnAbort / OnShipDone | lifecycle set-expressions |
| crön Pre-Holdoff / OnEnd | timed bit clear/set between missions |

## How to use for RE

1. Pick a campaign path (e.g. Vell-os) and walk the linked list.
2. For a failing gate, look up the `AvailBits` expression in [bit-index](bit-index.md) and see who sets those bits.
3. Cross-check ResID against CE `mïsn` via `nov-list` / Ghidra resource.map.
4. Crossovers (Vell-os refuse → Polaris, Wild Geese → Auroran, etc.) are in [cross-links](cross-links.md).
5. Original HTML remains authoritative for offer text and arrow diagrams under [`html/`](../html/).

## Original site map

- [html/index.html](../html/index.html) — glossary, combat ratings, legal scale, walkthrough key
- [html/vellos.html](../html/vellos.html) — Vell-os
- [html/polaris.html](../html/polaris.html) — Polaris
- [html/auroran.html](../html/auroran.html) — Auroran
- [html/rebellion.html](../html/rebellion.html) — Rebellion
- [html/federation.html](../html/federation.html) — Federation
- [html/pirate.html](../html/pirate.html) — Pirate
- [html/wildgeese.html](../html/wildgeese.html) — Wild Geese
- [html/bountyhunter.html](../html/bountyhunter.html) — Bounty Hunter
- [html/sidemissions.html](../html/sidemissions.html) — Side Missions
