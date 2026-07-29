# Ghidra: EV Nova.exe

## Project

| | |
|--|--|
| Project | `/Users/slava/evnova/ghidra/EVNova.gpr` |
| Binary | `EV Nova/EV Nova.exe` (CE r4, PE32) |
| Language | `x86:LE:32:default` / windows |
| Image base | `0x00400000` |
| Functions | ~3660 (auto-analysis complete) |

Open:

```sh
/Users/slava/ghidra/ghidra_12.0.4_PUBLIC/ghidraRun /Users/slava/evnova/ghidra/EVNova.gpr
```

Then open program **EV Nova.exe** in CodeBrowser. MCP socket appears under
`/var/folders/.../T/ghidra-mcp-slava/` as project `EVNova`.

## String anchors (for verification)

| String | Address | Code xref | Role |
|--------|---------|-----------|------|
| `landing on spob ` | `0056c68c` | `0045809c` in `FUN_00457580` | Land / dock |
| `HandleShip` | `0056b754` | `00417702` in `FUN_00417600` | Ship update |
| `HandleShipDisplay` | `0056b760` | (near above) | Ship draw |
| `loading ship sprites` | `0056b58c` | — | Sprite load |
| `resource.map` | `0056f0e1` | `004ce50b` in `FUN_004ce4d0` | REZ catalog |
| `destroying stellar` | `0056bc14` | — | Spob lifecycle |

## Working names (suggested)

| Address | Suggested name |
|---------|----------------|
| `FUN_00457580` | `TryLandOrDock` |
| `FUN_00417600` | `HandleShip` |
| `FUN_004ce4d0` | `LoadResourceMap` |
| `FUN_00462410` | `GetStellarSpriteSize` |
| `FUN_00462390` | `SpriteBoundWidth` |
| `FUN_0046e910` | `OutfitPrice` |
| `FUN_0046e950` | `OutfitMass` |
| `FUN_0048ea70` | `OutfitShopDialog` |
| `FUN_004bd3c0` | `ShipEconomyLoad` |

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
| [engine-vs-ghidra.md](engine-vs-ghidra.md) | novengine vs original scorecard |

## Legal

Use for interoperability / clean-room verification only. Do not paste
decompiled engine code into the novengine tree.
