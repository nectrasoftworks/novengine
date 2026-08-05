# Pilot save format (NOVP)

## Purpose

**NOVP** is the clean-room pilot save format for novengine.

It is **not** the commercial CE `.plt` file.
A separate module (`nov_plt`) can read CE pilots for research.
Play and tests use NOVP through `nov_save`.

Current version constant:

```c
enum { NOV_SAVE_VERSION = 17 };
```

(See `include/nov_save.h`.)

## Design goals

1. Round-trip all fields the engine needs for multi-session play.
2. Stay compatible with older version numbers written by this engine.
3. Keep tests synthetic — no commercial pilot required.
4. Version the blob so new fields can append without silent corruption.

## Blob contents (overview)

`nov_save_blob` holds pilot identity and progress, including:

| Area | Examples |
|------|----------|
| Identity | Pilot name, ship name, gender, strict flag |
| Position | Ship class id, system id, fuel, day |
| Wealth | Credits, cargo[6], inventory slots |
| Standing | Legal, combat rating, rating points |
| Story | Control bits, active missions, retired persons |
| Standing extras | Active ränks |
| Events | Running crön clocks |
| Escorts | Escort fleet + standing orders |
| Galaxy memory | Explored systems, visited / dominated stellars, dead stellar map |
| Markets | Active öops disasters, junk holdings |
| Defence | Thinned defence fleets, reinforcement timers |

Exact field list: `include/nov_save.h`.

## Version history (summary)

Versions accumulate tails. Readers accept older files and default new
fields. Writers emit the current version.

| Version | Added (summary) |
|---------|-----------------|
| v1 | Base pilot (credits, ship, system, fuel, day, cargo, bits, inv) |
| v2 | Legal / combat rating, active missions, domination flags |
| v3 | Pilot identity (name, ship name, gender, strict) |
| v4 | Sparse per-system legal records |
| v5 | Visited and dominated stellar bitmaps |
| v6 | Escort standing orders |
| v7 | Active öops disasters |
| v8 | Junk holdings |
| v9 | Thinned defence fleets |
| v10 | Reinforcement regeneration countdowns |
| v11 | Mission ship name/subtitle; special destroy/disable counts |
| v12 | Mission ship_done / specials_seen (avoid double OnShipDone) |
| v13 | Pilot dead flag |
| v14 | Retired persons bitmap |
| v15 | Rating points (strength-weighted standing, not kill count) |
| v16 | Galaxy-wide stellar life / dead map |
| v17 | Explored-system map, active ränks, running crön clocks |

When you add persistent state:

1. Bump `NOV_SAVE_VERSION` if the on-disk shape changes.
2. Extend pack/unpack with defaults for old files.
3. Add round-trip tests in `nov-test-save`.
4. Document the tail here and in the header comment.

## Mission progress

`nov_save_misn` stores enough to resume multi-hop missions without
replaying rewards:

- Mission id and display name
- Accept / travel / return locations
- Cargo modes and flags
- Pay, abortability, goals
- Counters for special ships and combat goals
- Ship name strings for story ships

Full mission text comes back from the store by id when data is present.
Offline tests may rely on fields stored in the blob.

## Pack helpers

| Function | Role |
|----------|------|
| `nov_save_pack_legal` | Sparse legal systems |
| `nov_save_pack_oops` / `unpack` | Disasters |
| `nov_save_pack_junk` / `unpack` | Junk cargo |
| `nov_save_pack_defense` | Defence fleet thinning |
| `nov_save_pack_dead` | Stellar life map |
| `nov_save_pack_explored` | Explored-system map |
| `nov_save_pack_ranks` | Active ränks |
| `nov_save_pack_crons` | Running crön clocks |

Session code (`nov_session.c`) owns when pack/apply runs relative to
land, death, and menu open/save. Every load path goes through
`apply_save_blob`; every write goes through `build_save_blob`.

## When the game saves

The PE writes the pilot file without being asked, and so do we:

| Trigger | PE anchor |
|---------|-----------|
| New pilot created | `FUN_00489d70` (two writes) |
| Every takeoff | `FUN_00455e10`, call at `00456103` |
| Death under strict play | `FUN_0044d371`, calls at `0044da30`/`0044da53` |

F5 (manual quick-save) is ours, on top of the PE's schedule. An
ordinary (non-strict) death is deliberately NOT saved: reopening the
pilot resumes from the last takeoff, which is the PE's behaviour and
the manual's promise.

## Compatibility rules

1. Never break read of older NOVP versions without a migration plan.
2. Do not silently drop missions or bits on load.
3. Failed load must leave state consistent (no half-applied pilot).
4. CE `.plt` support is optional research; do not require it for play.

## Tests

`tools/nov_test_save.c` covers:

- Version round-trips
- Sparse tails
- Mission fields
- Failure paths where implemented

Run via the normal test suite.

## Clean-room note

NOVP field choices come from observed PE / CE behaviour and this engine’s
needs. They are not a copy of a proprietary file layout document.
Keep provenance notes in code comments when a field maps to a known PE
address or DAT_ symbol.
