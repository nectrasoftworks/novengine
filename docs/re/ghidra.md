# Ghidra: EV Nova.exe

## Project

| | |
|--|--|
| MCP (default) | pyghidra-mcp project `session` under `/home/slava/ghidra_projects` |
| Program name | `/EV Nova.exe-009211` (from `list_project_binaries`) |
| Binary | `EV Nova/EV Nova.exe` (CE r4, PE32, Ambrosia 1.0.10.0) |
| Language | `x86:LE:32:default` / windows |
| Image base | `0x00400000` |
| SHA256 | `4fd5d9b4b98a0ea8ae479a582e0c353f30d75cb86816d1435cedaf591ceaef32` |

Headless / GUI (optional):

```sh
# Ghidra install
/home/slava/tools/ghidra/ghidraRun
# or: /home/slava/.local/bin/ghidra
```

Prefer **MCP decompile** for agent work. Server + client:

```sh
# Start server in the background (~45 s: JVM boot + project open)
./tools/ghidra/start_mcp_server.sh          # LOG=… PORT=… to override

# Talk to it without an MCP-capable client
python3 tools/ghidra/mcp_client.py list-tools
python3 tools/ghidra/mcp_client.py call decompile_function \
  '{"binary_name": "/EV Nova.exe-009211", "name_or_address": "GetMaxSpeed"}'
```

Three things the launcher exists to get right:

- `pyghidra-mcp` is a **uv tool** (`~/.local/share/uv/tools/pyghidra-mcp`), not
  a system-python package — `import pyghidra_mcp` under `python3` fails and
  always will. Use `~/.local/bin/pyghidra-mcp`.
- Ghidra 12 needs **JDK 21**; the default `java` is 1.8, so `JAVA_HOME` must be
  forced to `/home/slava/tools/jdk-21`.
- It serves a **copy** of the project, `session-mcp.gpr`, so a Ghidra GUI can
  hold `session.gpr` at the same time. Re-clone by deleting `session-mcp.rep`.

`--wait-for-analysis` is required even though the project is already analysed:
it does not re-run analysis (log says `Analysis already complete.. skipping`),
it only marks the program analysed before serving. Without it every tool call
returns `Analysis incomplete for binary …`.

`.mcp.json` registers the same server (HTTP) for Claude Code sessions; the
server must already be running. Stale `session.lock` with no live Ghidra
process can be removed.

**`search_code` and `search_strings` do not work** on this project — both
report their index as incomplete and never finish building it, however long
the server has been up. Do not wait on them and do not send an agent at a
question that needs them. Everything else works and is enough:
`list_xrefs` on a global finds every reader and writer, `disassemble` reads
a site that `decompile_function` renders badly (large functions come back
with the key reads stripped into `unaff_ESI` noise), and `read_bytes` walks
static tables directly. That combination recovered the whole key map in
[keys.md](keys.md) without either search tool.

Legacy Mac headless paths in `tools/ghidra/run_export_anchors.sh` need Linux
override:

```sh
export GHIDRA_HOME=/home/slava/tools/ghidra
# PROJECT_DIR must point at a fully analysed .gpr (or use MCP only)
```

## String anchors (for verification)

| String | Address | Code xref | Role |
|--------|---------|-----------|------|
| `landing on spob ` | `0056c68c` | `0045809c` in `FUN_00457580` | Land / dock |
| `HandleShip` | `0056b754` | `00417702` in `FUN_00417600` | Ship update |
| `HandleShipDisplay` | `0056b760` | (near above) | Ship draw |
| `loading ship sprites` | `0056b58c` | — | Sprite load |
| `resource.map` | `0056f0e1` | `004ce50b` in `FUN_004ce4d0` | REZ catalog |
| `destroying stellar` | `0056bc14` | — | Spob lifecycle |

## Working names (in Ghidra + docs)

| Address | Name | Role |
|---------|------|------|
| `00417600` | `GameLoop` | Main loop (not “HandleShip” alone) |
| `004186b0` | `FrameSimUpdate` | Per-frame sim |
| `00433050` | `HandleShip` | Ship tick + pos integrate |
| `0044aa70` | `UpdatePlayer` | Player frame |
| `00401000` | `AI_Routines` | NPC AI |
| `00435830` | `HandleShot` | Projectiles |
| `004133f0` | `CalcAIOdds` | AI odds |
| `004642e0` | `GetMaxSpeed` | Max speed |
| `00457580` | `TryLandOrDock` | Land / dock |
| `004ce4d0` | `LoadResourceMap` | resource.map |
| `00462410` | `GetStellarSpriteSize` | Land size |
| `00462390` | `SpriteBoundWidth` | Bound width |
| `0046e910` | `OutfitPrice` | |
| `0046e950` | `OutfitMass` | |
| `0048ea70` | `OutfitShopDialog` | |
| `004bd3c0` | `ShipEconomyLoad` | |

Process: [RE-PROCESS.md](RE-PROCESS.md) · census: [FUNCTION-CENSUS.md](FUNCTION-CENSUS.md) · full list: [functions-census.tsv](functions-census.tsv) · loop: [functions/GAME-LOOP.md](functions/GAME-LOOP.md)

## Notes for novengine

- Landing path is large and mixed with license/UI checks; CE may have
  altered registration paths. Distance/speed gates need careful isolation
  from the decompiler noise (obfuscated license probes near top of land fn).
- Spob records appear stride `0x498` (1176 bytes) in a runtime table at
  `DAT_005912a8` — larger than on-disk spöb (1118); runtime expansion.
- Ship type records also referenced with stride patterns; map carefully
  against Bible + EVNEW layouts, not only disk size.

## Headless export (preferred)

GUI MCP is optional. Prefer headless against the existing project:

```sh
# Close CodeBrowser first (no ghidra/EVNova.lock)

# Default: land, HandleShip, resource.map → docs/re/decomp/
./tools/ghidra/run_export_anchors.sh

# Extra entry points (hex, no 0x prefix required)
./tools/ghidra/run_export_anchors.sh 00462410 0048ea70
```

| Piece | Path |
|-------|------|
| Wrapper | `tools/ghidra/run_export_anchors.sh` |
| Script | `tools/ghidra/ExportAnchors.java` |
| Output | `docs/re/decomp/*.c`, `INDEX.md`, `STRING_XREFS.md` |
| Log | `docs/re/decomp/headless.log` |

Flags used: `-readOnly -noanalysis -process "EV Nova.exe"`.  
Ghidra 12 headless needs **Java** scripts here (PyGhidra not enabled for plain `analyzeHeadless`).

## Derived specs

| Doc | Role |
|-----|------|
| **[GHIDRA-BIBLE.md](GHIDRA-BIBLE.md)** | Full engine bible from RE (start here) |
| [physics-and-landing.md](physics-and-landing.md) | Short physics / land cheat sheet |
| [keys.md](keys.md) | All 34 rebindable actions, defaults, target selection |
| [MISSING-RUNTIME.md](MISSING-RUNTIME.md) | PE runtime tables we do not carry, and what they block |
| [engine-vs-ghidra.md](engine-vs-ghidra.md) | novengine vs original scorecard |

## Legal

Use for interoperability / clean-room verification only. Do not paste
decompiled engine code into the novengine tree.
