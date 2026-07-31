# EV Nova Walkthrough (local RE corpus)

Mirror of [Slagblah’s EVN Walkthroughs](https://escape-velocity.games/EVN_Walkthroughs/html/index.html) plus a **linked-list graph** of every mission/cron node with ResIDs, AvailBits, On* lifecycle hooks, and cross-story edges — for reverse-engineering against CE data and Ghidra.

## Layout

| Path | What |
|---|---|
| [`md/INDEX.md`](md/INDEX.md) | Linked-list entry point |
| [`md/<story>.md`](md/) | Per-storyline linked lists |
| [`md/resid-index.md`](md/resid-index.md) | mïsn/crön ResID → node |
| [`md/bit-index.md`](md/bit-index.md) | control-bit token → missions |
| [`md/cross-links.md`](md/cross-links.md) | inter-storyline edges |
| [`data/walkthrough.json`](data/walkthrough.json) | Full graph (machine-readable) |
| [`data/bit_index.json`](data/bit_index.json) | Token → ref list |
| [`tools/parse_walkthrough.py`](tools/parse_walkthrough.py) | Regenerator |

## Stats

- **482** nodes (351 missions, 34 crons, 47 link missions)
- **411** unique ResIDs
- **332** semantic edges
- **669** unique bit/tokens

## Quick start

Open [`md/INDEX.md`](md/INDEX.md). For PE mïsn work, prefer ResID + AvailBits/On* over narrative text.

Regenerating needs the upstream HTML mirror, which is not kept in the
repo — re-fetch it into `walkthrough/html/` first:

```bash
python3 walkthrough/tools/parse_walkthrough.py
```
