# EV Nova.exe function census

**Program:** `/EV Nova.exe-009211` (MCP Ghidra)  
**Binary:** `EV Nova/EV Nova.exe` PE32 CE r4 (Ambrosia 1.0.10.0)  
**Image base:** `0x00400000`  
**Process:** [RE-PROCESS.md](RE-PROCESS.md)  
**Last full enumeration:** 2026-07-29  
**Last terminal doc pass:** 2026-07-29

---

## Progress snapshot (equality check)

| Metric | Value |
|--------|-------|
| **Ghidra function count** (exhaustive `functions_only` page until empty) | **3281** |
| **Census function entries** | **3281** |
| **Counts equal** | **yes** |
| Missing addresses (Ghidra − census) | **0** |
| Extra addresses (census − Ghidra) | **0** |

### Status counts (terminal documentation pass)

| Status | Count |
|--------|------:|
| `doc` | 2890 |
| `skip:runtime` | 320 |
| `skip:thunk` | 71 |
| `undoc` | 0 |
| `raw` | 0 |
| `sketch` | 0 |
| `impl` | 0 |
| `blocked` | 0 |
| **Total** | **3281** |

**Terminal rule (this pass):** every row is one of `doc` | `skip:runtime` | `skip:thunk`.  
Every row has a non-empty durable note. Skip rows record a concrete reason (thunk/import, CRT/OS/bootstrap).  
`doc` notes come from the headless fundoc export (`ExportAllFunctionDocs`), prebuilt curated summaries, and decomp exports under `docs/re/decomp/`.

Per-function markdown: [functions/auto/](functions/auto/) (one file per census row; see [INDEX.md](functions/auto/INDEX.md)).

Status keys still used later: `impl` (clean-room Match) · `blocked` (needs more RE before implement). Intermediate tags `undoc` / `raw` / `sketch` are **cleared** by this pass.

---

## Machine-readable full list (every function)

| File | Format | Columns |
|------|--------|---------|
| **[functions-census.tsv](functions-census.tsv)** | TSV | `address`, `name`, `status`, `is_thunk`, `source`, `namespace`, `refcount`, `note` |
| **[functions-census.json](functions-census.json)** | JSON array | same fields |

**One row per Ghidra function.** The TSV/JSON are the authoritative complete census; this markdown is the summary + curated highlights.

Regenerate / re-verify: enumerate MCP `search_symbols_by_name` with `functions_only=true`, page `offset` by `limit` until empty page, merge by address, write the TSV/JSON, re-run `tools/nov_test_census.c` (or the build target `nov-test-census`).

---

## Classification rules (terminal pass)

| Tag | Rule |
|-----|------|
| `skip:thunk` | Ghidra `is_thunk`, `thunk_*`, import ordinals, CRT/GDI+ import stubs |
| `skip:runtime` | PE `entry` / TLS callbacks; all non-thunk functions at `≥ 0x00800000` (MSVC/CRT/OS region) |
| `doc` | Everything else — game logic + mid-image helpers with fundoc-backed notes |

Re-promote individual mid-image library helpers (e.g. pure heap wrappers in `005xxxxx`) to `skip:runtime` when confirmed non-game; do not leave gaps.

---

## Curated roots (named + deep notes)

| Address | Name | Status | Notes |
|---------|------|--------|-------|
| `00417600` | GameLoop | **doc** | Main loop; [functions/GAME-LOOP.md](functions/GAME-LOOP.md) |
| `004186b0` | FrameSimUpdate | **doc** | Per-frame sim |
| `00433050` | HandleShip | **doc** | Ship tick + pos integrate |
| `0044aa70` | UpdatePlayer | **doc** | Player frame |
| `00401000` | AI_Routines | **doc** | NPC AI |
| `00435830` | HandleShot | **doc** | Projectiles |
| `004133f0` | CalcAIOdds | **doc** | AI odds |
| `004642e0` | GetMaxSpeed | **doc** | Max speed helper |
| `00457580` | TryLandOrDock | **doc** | Land / dock |
| `00462410` | GetStellarSpriteSize | **doc** | Land size |
| `00462390` | SpriteBoundWidth | **doc** | Bound width |
| `004ce4d0` | LoadResourceMap | **doc** | resource.map |
| `0046e910` | OutfitPrice | **doc** | Outfit cost |
| `0046e950` | OutfitMass | **doc** | Outfit mass |
| `0046fde0` | ProfileRegister | **doc** | Profiler |
| `0046fe20` | ProfileBegin | **doc** | Profiler |
| `0046fe80` | ProfileEnd | **doc** | Profiler |
| `0048ea70` | OutfitShopDialog | **doc** | Outfit shop UI |
| `004bd3c0` | ShipEconomyLoad | **doc** | Economy load / warnings |
| `004ca2c0` | DebugDumpFuel | **doc** | Debug fuel dump |
| `00428340` | HandleShipDisplay | **doc** | Ship display path |

---

## Comparison status (after terminal doc pass)

**Done:** PE catalog → `src/` comparison for all curated roots + residuals R1–R14.  
Map: [pe-engine-map.md](pe-engine-map.md) · [pe-engine-map.tsv](pe-engine-map.tsv) · [engine-vs-ghidra.md](engine-vs-ghidra.md) · [SYSTEM-CATALOG.md](SYSTEM-CATALOG.md).

### Next step

1. **Implement** clean-room gaps from the residual list (**RE-first** only after PE facts; **Close** polish optional).  
2. Mark census `impl` only when scorecard is Match/Close with tests.  
3. Optionally **deepen** high fan-in `doc` rows (R1 thrust writer, R6 odds, R3 hits, R5 afterburner) to bible **A**-grade before coding.

Do **not** paste decomp into `src/`.

---

## How the census was built

1. Headless / MCP enumeration of all Ghidra functions (3281).  
2. Headless `ExportAllFunctionDocs` → fundoc TSV (signature, callees, strings, excerpt).  
3. Merge with prebuilt curated notes + `docs/re/decomp/*.c` index.  
4. Status defaults: terminal only as above; every note non-empty.
