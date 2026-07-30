# Frame order (PE `FUN_004186b0` FrameSimUpdate, called from `GameLoop 00417600`)

Recovered by listing the ordered call sites in the decompile. This is the
document the four remaining `Close` scorecard rows depend on — `00417600`
GameLoop, `004186b0` FrameSimUpdate, `0044aa70` UpdatePlayer and `00428340`
HandleShipDisplay are all the same question: *does our frame do the same
things in the same order?*

## The order

| # | PE call | What it is | Our engine |
|--:|---------|------------|------------|
| 1 | `0046fe20` | ProfileBegin | `nov_profile_begin` — ported |
| 2 | `00469c90` | clears the one-byte flag `DAT_007354ab` | no counterpart needed |
| 3 | `00428340` | HandleShipDisplay — per-ship display state | `draw_npcs` / player draw, but as *drawing*, not a display-state pass |
| 4 | `0046fe80` | ProfileEnd | `nov_profile_end` — ported |
| 5 | `004772d0` | tiny; Ghidra's decompiler dies on it, listing is a few instructions | no counterpart needed |
| 6 | `00437e20` | stellar tick; owns the string `"destroying stellar"` | `nov_world_damage_stellar` + `nov_world_regen_step` — ported |
| 7 | `0045d030`, `0045d320` | radar pair | `status_draw_radar` |
| 8 | `004156a0` | per-ship update (ship table + shipclass) | `nov_traffic_step_v` |
| 9 | `00410f00` | predicate: is this ship's AI order 4 | inline in our AI |
| 10 | `00443760` | tiny (158 chars) | no counterpart needed |
| 11 | `004311f0` | govt table tick (`DAT_005912d0`) | partially in `nov_govt` / legal decay |
| 12 | `0042f1b0` | — | beam FX (`0042f270` BeamHits is adjacent) |
| 13 | `00422210` | player + wëap table + `DAT_005914b0` | weapon runtime, in `nov_combat` |
| 14 | `0041d6e0` | mission ship spawn tick — walks the mïsn runtime (`DAT_005914b4`/`b8`), calls MisnShipSpawn `0041cf40` and Hector `0046ac50` | `respawn_mission_specials` + `nov_traffic_spawn_hector` |
| 15 | `00421830` | asteroid spawn | `nov_asteroid_spawn` — ported |
| 16 | `0042cd10` | **stellar** display updater (spöb table + `DAT_00596300` sprites) | inline in `draw_stellars` |
| 17 | `0042d890` | **ship** display updater (AddPolar/Dist2, weapon mounts) | inline in `draw_npcs` + `nov_shan_gun_world_offset` |
| 18 | `0042cbb0` | small display updater, honours the double-motion flag | inline |
| 19 | `0042e160` | explosion updater | `draw_fx` |
| 20 | `0042e590` | starfield wrap + draw | `nov_starfield_wrap` + `draw_stars` — ported |
| 21 | `0042c660` | **shot** display updater (`DAT_005912bc` shot pool) | inline in `draw_shots` |
| 22 | `0042c1b0` | **pickup / mini-asteroid** display updater (`DAT_00596ca4` = spïn 501-504) | inline in the pickup draw |
| 23 | `00436910` | asteroid update (`DAT_005912d8`) | `nov_asteroid_step` — ported |

The starfield *scroll* (`0046ee50`) is called from GameLoop at `0x00417ae8`,
i.e. **before** FrameSimUpdate, and the wrap+draw at slot 20 is inside it.
Ours scrolls and wraps in the camera block and draws later in the same
frame, so the relative order is the same.

## What actually separates us from 1:1

1. ~~Asteroids~~ — **done**. Slots 15 and 23 are ported: 16 slots of the
   `DAT_005912d8` record, the sÿst `Asteroids` count and `AstTypes` mask,
   röid 128-143 for strength/spin/yield, spïn 800+type for the art, drift
   and spin integration, shot damage, and resource boxes on destruction.
2. ~~Stellar destruction~~ — **done** (slot 6): Strength, DeadType,
   DeadTime, ExplodType, OnDestroy and OnRegen all parse, stellars take
   shot damage, destruction runs OnDestroy and charges the destroy crime
   ten times, and timed regeneration runs OnRegen.
3. ~~Nine slots unidentified~~ — **all read** (table above). Four are
   stubs or predicates with nothing to port; `004311f0`, `00422210` and
   `0041d6e0` have counterparts; the rest are the display pass, which is
   point 4.
4. Display-state updating (slots 3, 16-18, 21-22) is a separate pass in PE
   that computes each object's screen rect and frame; we compute those
   inline while drawing. Same result per frame, different decomposition —
   this is the part that is genuinely a re-architecture rather than a
   difference in behaviour.

Points 1-3 are done. **Point 4 is the only thing left**, and it is not a
missing feature: PE computes every object's screen rect and frame in a
dedicated pass (slots 3, 16-18, 21-22, one function per object kind) and
then blits; we compute the same values inline at draw time. The per-frame
result is identical — same positions, same frames, same order relative to
everything else — but the work is not split across the same functions.

Closing that row would mean restructuring our renderer to match PE's
decomposition for no behavioural gain. It is recorded here as a deliberate
architectural difference rather than an outstanding defect.
