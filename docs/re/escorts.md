# Escorts / fleet (S4)

**PE anchors (reference only):**
- Can hire more escorts: `docs/re/decomp/00468920_FUN_00468920.c` — counts fleet slots with type/flags; returns 1 if count < 6.
- Escort dialog: `docs/re/decomp/00446150_FUN_00446150.c` — `FUN_004cf760(0x3f4)` DLOG 1012, PICT 0x2145; lists escorts.
- Bar hire path: `docs/re/decomp/0047c8e0_FUN_0047c8e0.c` item 5 → `FUN_00468920` then shipyard `FUN_00492f30` with hire flag.

## Clean-room MVP

- Max **6** escorts (PE threshold in `FUN_00468920`).
- Slot: ship_id, name, alive, world position (when in space), AI as friendly wingman (FOF_FRIENDLY, role=escort).
- Hire: deduct credits (ship cost/4 MVP), add slot if under max.
- In space: escort NPCs spawn with player (`role=1`).
  - **Fight path:** `nov_traffic_nearest_hostile` → `nov_npc_ai_think(..., wingman=1)` → ENGAGE nearest `FOF_HOSTILE`; fire as `NOV_TEAM_PLAYER` (fleet wingman AI; PE hire gate `FUN_00468920`, ship AI `HandleShip`/`FUN_00417600`).
  - **Hits:** `nov_traffic_apply_hits` resolves pilot **and** escort combat pools (both `NOV_TEAM_PLAYER`). Bible damage order energy→shields then mass→armor. Player-team shots skip friendly-fire on escorts (`role=1`).
  - **Form-up:** CRUISE when no hostile in aggro; hold fleet **slot** behind player
    (`nov_escort_formup_point`, ~80 px + lateral; PLAY-GAPS R17 Close geometry).
  - Traffic friendlies (`role=0`, FOF_FRIENDLY) still never engage the player.
- Hyper: escorts dismissed from system traffic and re-spawn after jump with player.
- **Mission escort goals:** `escort_required` missions fail if no living wingman (`escort_alive==0`); complete on land only if `escort_fleet_count > 0`.

## Tests

- `nov-test-ai`: escort ENGAGE + player-team shot + `apply_hits` drops hostile armor.
- `nov-test-goals`: fail on escort lost; no complete with fleet 0; complete with fleet ≥1.

## Escort dialog (PE FUN_00446150)

| PE | Value |
|----|--------|
| Open | `FUN_004cf760(0x3f4)` → **DLOG 1012** |
| Art | `FUN_004b9050(0x2145)` → **PICT 8517** |
| Item 1 | Done (exit) |
| Item 2 | List |
| Item 5 | Dismiss selected escort (`FUN_00440aa0` path) |

Engine: `LAND_ESCORTS`, `nov_escort_nth_used` / `dismiss_nth`, bar Escorts → dialog.

## Deferrals

- Full upgrade/sell escort STR# paths; PE list control redraw.
- PE-accurate escort AI weights from `FUN_00417600` / fleet AI (beyond nearest-hostile ENGAGE).
