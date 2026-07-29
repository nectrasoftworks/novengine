# Boarding MVP (S7)

**PE anchors:**
- Capture/boarding strings near `docs/re/decomp/00482940_FUN_00482940.c` (capture path).
- STR# 150: Greetings / Request Assistance / Offer Bribe / Beg For Mercy / Capture Ship / Use As Escort.

## Clean-room MVP

- When an NPC is at low armor (`armor/max < 0.15`) and player within range, press **B** in space to board.
- Outcomes (random seed from ticks):
  - 50%: capture → hire as escort free if roster free
  - 30%: plunder 500–2000 cr
  - 20%: fail (ship self-destructs / no gain)
- Disabled NPC removed from traffic on success/fail.

## Deferrals

Full boarding dialog DITL, bribe amounts, crew combat minigame.
