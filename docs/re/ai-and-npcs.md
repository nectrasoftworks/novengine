# AI / NPC clean-room notes (S2)

**Date:** 2026-07-29  
**PE anchors (do not paste decomp into engine):**
- Game loop / profiling labels: `docs/re/decomp/00417600_HandleShip.c` — strings `"AI routines"` (slot 6), `"calc AI odds"` (slot 0x14) in `FUN_00417600` main loop setup.
- Per-ship display/tick naming: `HandleShip` / `HandleShipDisplay` same file.
- Traffic damage/hits still clean-room; PE hit path not fully named (bible open locator).

Full PE AI state machine not fully exported; engine uses these anchors + Bible + observed CE traffic.

## States (novengine)

| State | Meaning |
|-------|---------|
| `CRUISE` | Patrol / travel; not engaged |
| `ENGAGE` | Pursue + fire on hostile target |
| `FLEE` | Turn away, thrust full, stop firing when armor low |
| `HOLD` | Idle (escorts later) |

## Friend / foe (MVP)

- `NOV_FOF_HOSTILE` — engage player when in aggro range  
- `NOV_FOF_FRIENDLY` — ignore player (traders / same side)  
- `NOV_FOF_NEUTRAL` — engage only if fired upon (future)

Spawn assigns FOF from dude/ship index heuristic until govt tables land.

## Odds / flee

Flee when `armor / max_armor < courage` (default courage ~0.35). Return to ENGAGE if shields recover and threat distant (optional later).

## PE backlog

- Export full AI odds function when Ghidra free  
- Government hostility matrix from gövt resources  
