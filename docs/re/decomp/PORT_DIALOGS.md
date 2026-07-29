# Port dialogs (PE → novengine)

Rule: **Ghidra first, then clean-room.**

| Screen | PE function | DLOG/DITL | PICT | STR# buttons |
|--------|-------------|-----------|------|--------------|
| Spaceport | (land hub) | 1000 | 8500 | 150 |
| Trade | `FUN_0048c730` | 1001 | 8510 | 150 |
| Outfit | `FUN_0048ea70` | **1002** (`0x3ea`) | 8502 (`0x2136`) | Buy/Done |
| Shipyard | `FUN_00492f30` | **1004** (`0x3ec`) | 8501 (`0x2135`) | Buy Ship/Done |
| Mission BBS | `FUN_0043c470` | **1006** (`0x3ee`) | 8505 (`0x2139`) | Accept/Done |
| Bar | `FUN_0047c8e0` | **1013** / 1021 | 8503 / 8504 | STR#150 Done/Gamble/Holovid/Hire… |
| Gamble | `FUN_0047dc50` | **1023** | 8529 (+ card 8530–) | Bet faces 3–6 |
| Holovid news | `FUN_0047d180` | **1014** | 9000 / 9001 | empty DITL, click Done |
| Single mission offer | `FUN_00442510` | 1016 / 1020 | 8521–23 / 8528 | Accept/Refuse |

Create dialog: `FUN_004cf760(dlog_id, …)` loads DLOG then DITL (`0x444c4f47` / `0x4449544c`).

Hit-test: DITL `userItem` rects; mouse via Win32 cursor APIs.

novengine: `port_dlg` + `port_ui_load_all`; mouse on hub + outfit/shipyard/mission buttons.

## Trade (2026-07-29)

| PE | Value |
|----|-------|
| Open | `FUN_0048c730` → `FUN_004cf760(0x3e9)` = DLOG **1001** |
| PICT | `FUN_004b9050(0x213e)` = **8510** |
| Level | `FUN_00469d30(type, flags1)` → 0/1/2/4 |
| Price | base/STR#4004; low÷1.25 med×1 high×1.25 min 5 |
| Cargo used | `FUN_0046a5d0` sum of 6 holds |

## Mission offer

| PE | Value |
|----|-------|
| Open | `FUN_00442510` → DLOG **1016** or **1020** |
| Accept | `FUN_0043f100` beginning mission |


## Buttons (2026-07-29)

| PE | Value |
|----|-------|
| Art | PICT **7500/7501/7502** left/mid/right bright (`FUN_0048bc90` uses 0x260+ set on Mac; CE uses 7500+) |
| 7501 | 2×25 raw packType3 rows (no PackBits count) — decoder special-case |

## Bar UI — what actually shows (PE review 2026-07-29)

**Chrome:** DLOG **1013** 263×185 + PICT **8503** (same size). Portrait alt: DLOG **1021** + PICT **8504** when `DAT_007353f0` loads a face PICT into item 8.

**Redraw:** `FUN_0047cfe0` — blit PICT to DLOG rect only (`FUN_004b9070`); text in item **7**; optional portrait in item **8** (1021 only).

**Buttons:** `FUN_004a2810` loops items **1–6** only. Enable mask:
`[Done=1, Gamble=1, Holovid=1, item4=0, Hire=FUN_00468920, item6=0]`.

| DITL | On chrome? | Label | Action |
|------|------------|-------|--------|
| 7 | yes (well) | — | bar desc / person dialogue (`FUN_0047d600`) |
| 5 | yes TL | Hire Escort | shipyard if hire ok |
| 2 | yes TR | Gamble | `FUN_0047dc50` |
| 3 | yes BL | Holovid | `FUN_0047d180` |
| 1 | yes BR | Done | leave bar |
| 4 | **OUT** y>185 | — | always disabled in draw |
| 6 | **OUT** y>185 | — | always disabled; handler `FUN_00448670(1)` |
| 8–10 | **OUT** 32×32 | — | player / map / escorts handlers; not bar art |

DITL bound_bottom=335 is **not** the window size. PE window = DLOG. Do **not** stretch PICT to DITL bounds.

novengine: DLOG-sized layout; draw only in-frame 1/2/3/5; desc click → bar mission offer.

## Mission tokens (Bible + FUN_004444f0)

`<PN> <PNN> <PSN> <PST> <DST> <DSY> <RST> <RSY> <CT> <CQ> <PAY> <PRK> <SRK> <REG>`

Implemented in `nov_desc_expand`.
