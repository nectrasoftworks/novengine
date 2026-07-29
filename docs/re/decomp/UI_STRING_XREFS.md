# UI string xrefs (mission / bar / shop dialogs)

## `offering mission `

- data @ `0056c1c0`
  - xref from `00442589` in `FUN_00442510` (`00442510`)

## `refusing mission`

- data @ `0056c1e0`
  - xref from `004430a2` in `FUN_00442510` (`00442510`)

## `beginning mission`

- data @ `0056c00c`
  - xref from `0043f393` in `FUN_0043f100` (`0043f100`)

## `Active missions:`

- data @ `0056e685`
  - xref from `004ca659` in `FUN_004ca2c0` (`004ca2c0`)

## `-The pay for having completed this mission is `

- data @ `0056cc88`
  - xref from `00482880` in `FUN_004826a0` (`004826a0`)

## `) has a bar but no bar description`

- data @ `0056dea5`
  - xref from `004bdb75` in `FUN_004bd3c0` (`004bd3c0`)

## `) lacks landing description`

- data @ `0056df39`
  - xref from `004becff` in `FUN_004bd3c0` (`004bd3c0`)

## `) lacks description`

- data @ `0056e00d`
  - xref from `004bf948` in `FUN_004bd3c0` (`004bd3c0`)

## `) lacks outfit picture`

- data @ `0056dff5`
  - xref from `004bf8ee` in `FUN_004bd3c0` (`004bd3c0`)

## `) lacks shipyard picture`

- data @ `0056d598`
  - xref from `004aefe9` in `FUN_004aeda0` (`004aeda0`)

## `) lacks purchase description`

- data @ `0056e2f9`
  - xref from `004c47fa` in `FUN_004bd3c0` (`004bd3c0`)

## `purchasing outfit`

- data @ `0056d0dc`
  - xref from `0048f90d` in `FUN_0048ea70` (`0048ea70`)

## `selling outfit`

- data @ `0056d118`
  - xref from `00490118` in `FUN_0048ea70` (`0048ea70`)

## `disposing dialog buffer`

- data @ `0056d370`
  - xref from `004ad600` in `FUN_004acac0` (`004acac0`)

## `loading mission data`

- data @ `0056b51c`
  - xref from `00416dae` in `FUN_00416100` (`00416100`)

## `mission success`

- data @ `0056c12c`
  - xref from `004404d7` in `FUN_00440410` (`00440410`)

## `aborting mission`

- data @ `0056c194`
  - xref from `00440bc5` in `FUN_00440aa0` (`00440aa0`)
- data @ `0056c32c`
  - xref from `00447dcd` in `FUN_00447d90` (`00447d90`)

## `doing mission cargo pickup`

- data @ `0056c1f4`
  - xref from `00443997` in `FUN_004438d0` (`004438d0`)

## `doing mission cargo dropoff`

- data @ `0056c210`
  - xref from `00443a62` in `FUN_004438d0` (`004438d0`)
  - xref from `00443bcb` in `FUN_004438d0` (`004438d0`)


---

## Clean-room summary (for novengine UI)

| Feature | PE function | dësc / resource rule |
|---------|-------------|----------------------|
| Offer mission dialog | `FUN_00442510` | Load dësc `4000 + missionIndex` (= `4000+(misn_id-128)`); empty desc auto-begins via `FUN_0043f100` |
| Begin mission | `FUN_0043f100` | Slot into active mission table; log "beginning mission" |
| Landing description | validated in `FUN_004bd3c0` | dësc id = **spob id** |
| Bar description | same | dësc id = **10000 + (spob_id − 128)** when HasBar |
| Outfit description | same | dësc id = **3000 + (outf_id − 128)** |
| Ship description | same | dësc id = **13000 + (ship_id − 128)** |
| Outfit buy/sell UI | `FUN_0048ea70` | "purchasing outfit" / "selling outfit" |
| Dialog dispose | `FUN_004acac0` | "disposing dialog buffer" |

Mission offer flow: log → load brief desc → dialog template (DITL 0x3f8/0x3fc) → accept/refuse buttons.

---

## Mouse / dialog chrome (2026-07-29)

**Yes, the original UI is clickable.** PE evidence:

| Evidence | Detail |
|----------|--------|
| Imports | `GetCursorPos`, `ScreenToClient`, `SetCursor`, `LoadCursorA` |
| Dialog create | `FUN_004cf760`: loads **DLOG** + **DITL** (`0x444c4f47`/`0x4449544c`), builds interactive dialog |
| Buttons init | `FUN_00416100` "initializing buttons"; dispose in `FUN_004acac0` |
| Button art | `FUN_0048bc90` slide pieces (ids 0x260+); PICT 7500–7502 left/mid/right bright |
| Spaceport | DLOG/DITL **1000**, PICT **8500** (618×517 chrome), STR# **150** labels |
| Offer mission | DITL 1016/1020 via `FUN_00442510` |

DITL items are mostly `userItem` hit-rects (not System 7 buttons); engine draws labels/art into them.

novengine: `nov_ditl`/`nov_strl` + spaceport hit-test on left-click.
