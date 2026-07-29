# Boarding (PE-aligned MVP)

**PE anchors:**
- Boarding dialog: `FUN_00482940` → DLOG `0x3f3` (1011), PICT `0x2143` (8515).
- Capture/plunder UI loop + STR# 150: Capture Ship / Use As Escort / bribe / mercy.
- Nova Bible **ship Flags `0x0010`**: disabled at **10% armor** instead of default **33%**.
- Bible **Crew**: `0` → cannot board or capture.
- Bible **Strength** / marines (outfit ModType 25) feed capture odds (PE more complex).

## Clean-room rules (engine)

| Rule | Source | Engine |
|------|--------|--------|
| Disable thr | Bible Flags | `nov_ship_disable_armor_frac`: 0.33 or 0.10 |
| Boardable | thr + crew>0 | `nov_npc_is_disabled` + `find_boardable` |
| Crew 0 | Bible | skip board |
| Disabled AI | PE disabled ship | HOLD, no thrust/fire |
| Board range | MVP | 200 px |
| Outcomes | clean-room odds | `nov_traffic_board_attempt`: capture / plunder / fail |
| Capture | PE capture path | hire escort free if roster free |
| Disk Crew/Strength/Flags | CE ship @68/@70/@74 | `nov_ship_parse` |

## Deferrals

Full DITL 1011 chrome, bribe amounts, crew combat minigame, govt BoardPenalty/DisabPenalty, booty tables from dude.
