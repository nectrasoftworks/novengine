# EV Nova PE reverse-engineering process (fresh start)

**Binary:** `EV Nova/EV Nova.exe` (CE r4, PE32, image base `0x00400000`)  
**Ghidra (MCP):** program name from `list_project_binaries` (e.g. `/EV Nova.exe-009211`)  
**Rule:** decomp under `docs/re/decomp/` is **reference only** — never paste into `src/`.

---

## Goal

1. **Document** every meaningful game function (and every global/table it touches)
   until the PE surface of the engine is catalogued.
2. **Compare** that catalog to `src/` / `include/`.
3. **Implement** clean-room until the scorecard is Match (or Close-with-note for
   chrome/non-goals).

We do **not** aim to re-document CRT, COM, QuickTime glue, or pure Windows
boilerplate at the same depth as game logic. Those are marked `skip:runtime`
in the census.

---

## Why a census (not ad-hoc anchors)

Prior work accumulated good bible material and ~70 decomp exports, but work
looped on the same open locators (integrator, AI odds, bit VM address, …)
without a complete inventory. The census is the single source of truth for
“what exists / what is documented / what is implemented.”

---

## Artifacts

| Path | Role |
|------|------|
| `docs/re/FUNCTION-CENSUS.md` | Census summary + equality check |
| `docs/re/functions-census.tsv` | **Full** machine-readable census (one row per Ghidra function) |
| `docs/re/functions-census.json` | Same data as JSON |
| `docs/re/functions/` | One note per documented game function (optional deep dive) |
| `docs/re/decomp/*.c` | Raw decomp exports (reference) |
| `docs/re/GHIDRA-BIBLE.md` | Curated engine behaviour (formulas, layouts) |
| `docs/re/SYSTEM-CATALOG.md` | Subsystem PE vs engine scorecard |
| `docs/re/engine-vs-ghidra.md` | Implementation compliance scorecard |
| `docs/TASKS.md` | Implementation task board |

---

## Function note template

For each game function that is more than a one-liner:

```markdown
# FUN_00xxxxxx — SuggestedName

| Field | Value |
|-------|-------|
| Entry | `00xxxxxx` |
| Size | N bytes / M instructions (approx) |
| Confidence | A / B / C |
| Subsystem | flight / combat / port / mission / ai / rez / ui / save / audio / other |
| Status | raw / sketched / documented / implemented / skip |
| Callers | … |
| Callees | … |
| Strings | … |
| Globals | `DAT_…` … |

## Signature (working)

```c
// return_type SuggestedName(args…);
```

## Behaviour

Plain-language control flow. Constants with values. Offsets into player/spob/ship.

## Implementation map

| PE behaviour | novengine locus | Match? |
|--------------|-----------------|--------|
| … | `src/…` | Match / Close / Missing / RE-first |
```

---

## Status tags (census)

| Tag | Meaning |
|-----|---------|
| `undoc` | Seen in binary; no note yet |
| `raw` | Decomp exported; not summarized |
| `sketch` | Short summary; offsets incomplete |
| `doc` | Full note + bible/catalog updated |
| `impl` | Clean-room implementation matches (scorecard Match/Close) |
| `skip:runtime` | CRT / OS / QT / license noise — not engine logic |
| `skip:thunk` | Jump thunk / import stub |
| `blocked` | Needs more RE before implement |

Confidence (same as bible): **A** direct decomp+constants, **B** clear but secondary, **Disk** on-disk layout.

---

## Work loop (one function or one call-graph slice)

1. **Pick** next `undoc` / `raw` from census (prefer high fan-in game roots).
2. **Decompile** via MCP (`decompile_function`, callees/strings/xrefs on).
3. **Export** decomp text to `docs/re/decomp/00xxxxxx_Name.c` when non-trivial.
4. **Write** note (inline in census for small fns; `functions/` for large).
5. **Rename** in Ghidra when confident (`rename_function` → SuggestedName).
6. **Update** GHIDRA-BIBLE / SYSTEM-CATALOG formulas only when **A**-grade.
7. **Map** to `src/`; if Missing and rules complete → implement clean-room.
8. **Mark** census status; never leave a half-finished row without a next step.

Batch size: prefer **one subsystem slice** (e.g. all callees of TryLandOrDock)
over scattering across the binary.

---

## Subsystem priority (documentation order)

Not “what is fun to implement,” but “what unblocks truth”:

1. **Entry / main / frame tick** — roots everything  
2. **Resource load** — rez / resource.map / typed loaders  
3. **Player + ship class runtime layouts** — offsets used everywhere  
4. **Flight integrator + land** — motion truth  
5. **Combat projectiles + hits**  
6. **NPC AI / HandleShip / odds**  
7. **Port UI dialog family** (already partly raw)  
8. **Missions + control-bit VM**  
9. **Outfits / shipyard / trade**  
10. **Escorts / boarding / save / audio**

Within a subsystem: **string-anchored** functions first, then callers, then
callees of documented roots.

---

## What we already have

- **Full census (3281)** with terminal statuses only: `doc` | `skip:runtime` | `skip:thunk`
- Per-function durable notes: `functions-census.tsv` + `docs/re/functions/auto/`
- ~90 decomp exports in `docs/re/decomp/` (reference; never paste into `src/`)
- Curated formulas in `GHIDRA-BIBLE.md`
- Implementation scorecard in `engine-vs-ghidra.md` / `SYSTEM-CATALOG.md`
- Task board in `docs/TASKS.md`

**Comparison phase (done 2026-07-29):** curated roots + residuals mapped in
[pe-engine-map.md](pe-engine-map.md) / [engine-vs-ghidra.md](engine-vs-ghidra.md).

**Next phase:** implement clean-room gaps from that map (`impl` only when
scorecard Match/Close). Deepen high fan-in **RE-first** rows (thrust writer,
CalcAIOdds, afterburner, bit VM address, CE pilot) to bible **A**-grade before
coding those slices.

---

## Legal

Interoperability / clean-room only. Game data copyright Ambrosia / ATMOS /
rights holders. Decompiled C is reference material, not source for the engine.
