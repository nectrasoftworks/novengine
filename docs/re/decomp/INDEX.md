# Decomp export from EV Nova.exe

Reference only — never paste into `src/`.  
Process: [../RE-PROCESS.md](../RE-PROCESS.md) · [../FUNCTION-CENSUS.md](../FUNCTION-CENSUS.md)

**Census (2026-07-29):** all 3281 Ghidra functions are terminal (`doc` | `skip:*`).  
Durable notes: [../functions/auto/](../functions/auto/) + [../functions-census.tsv](../functions-census.tsv).  
This directory holds deeper hand-exported decomp for high-value roots only.

## Frame / sim roots (2026-07-29)

| Entry | Name | File |
|-------|------|------|
| `00417600` | GameLoop | `00417600_GameLoop.c` |
| `00433050` | HandleShip | `00433050_FUN_00433050.c` |
| `0044aa70` | UpdatePlayer | `0044aa70_UpdatePlayer.c` |
| `00401000` | AI_Routines | `00401000_FUN_00401000.c` |
| `00435830` | HandleShot | `00435830_FUN_00435830.c` |
| `004133f0` | CalcAIOdds | `004133f0_FUN_004133f0.c` |
| `004642e0` | GetMaxSpeed | `004642e0_GetMaxSpeed.c` |
| `00457580` | TryLandOrDock | `00457580_TryLandOrDock.c` |

Narrative: [../functions/GAME-LOOP.md](../functions/GAME-LOOP.md)

## Other exports

All `docs/re/decomp/*.c` — see directory listing. Older `00417600_FUN_*` / `00417600_HandleShip.c` may duplicate GameLoop; prefer `00417600_GameLoop.c`.

Also see STRING_XREFS.md, PORT_DIALOGS.md
