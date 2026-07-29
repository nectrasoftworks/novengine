# Escorts / fleet (S4)

**PE anchors (reference only):**
- Can hire more escorts: `docs/re/decomp/00468920_FUN_00468920.c` — counts fleet slots with type/flags; returns 1 if count < 6.
- Escort dialog: `docs/re/decomp/00446150_FUN_00446150.c` — `FUN_004cf760(0x3f4)` DLOG 1012, PICT 0x2145; lists escorts.
- Bar hire path: `docs/re/decomp/0047c8e0_FUN_0047c8e0.c` item 5 → `FUN_00468920` then shipyard `FUN_00492f30` with hire flag.

## Clean-room MVP

- Max **6** escorts (PE threshold in `FUN_00468920`).
- Slot: ship_id, name, alive, world position (when in space), AI as friendly wingman (FOF_FRIENDLY, role=escort).
- Hire: deduct credits (ship cost/4 MVP), add slot if under max.
- In space: escort NPCs spawn with player, ENGAGE hostiles, form-up when idle.
- Hyper: escorts dismissed from system traffic and re-spawn after jump with player.

## Deferrals

- Full DLOG 1012 UI chrome; upgrade/sell escort STR# paths.
