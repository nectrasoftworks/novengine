# Outfit → flight loadout (S3)

**PE anchors (reference only — not pasted into engine):**
- Buy/sell dialog: `docs/re/decomp/0048ea70_FUN_0048ea70.c` (`FUN_0048ea70`, log `"purchasing outfit"` / `"selling outfit"`).
- Unit price: `docs/re/decomp/0046e910_FUN_0046e910.c` (`FUN_0046e910`) — flag `0x200` × ship mass field.
- Mass: `docs/re/decomp/0046e950_FUN_0046e950.c` (`FUN_0046e950`) — flag `0x400`.
- Trade-in / ship econ: `docs/re/decomp/004bd3c0_FUN_004bd3c0.c`.
- Bible ModType: weapon=1, cargo=2, ammo=3, shield=4, shield rech=5, armor=6, accel=7, speed=8, turn=9, fuel=12.

## Clean-room behaviour

1. Base hull stats reload from `shïp` each rebuild.
2. Each installed inventory outfit applies ModType via `nov_port_apply_outf` (stats) or appends weapon slot (ModType 1 → weap id = ModVal).
3. Combat reloads from rebuilt ship weapon table so fire uses purchased guns.
4. Free mass / cargo cap / shield-armor-fuel ceilings refresh after install.

## Deferrals

- Full PE multi-ModType rows on one outf
- Ammo consumption tracking
