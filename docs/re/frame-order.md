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
| 3 | `00428340` | HandleShipDisplay — per-ship display state | display pass fills `disp_ship`; `draw_npcs` only blits |
| 4 | `0046fe80` | ProfileEnd | `nov_profile_end` — ported |
| 5 | `004772d0` | SpriteWorld's animate driver — takes a world and two layers, walks both lists. Not tiny: the decompiler dies, but the listing runs past `004775e6` | no counterpart needed; SDL_Renderer replaces the library |
| 6 | `00437e20` | stellar tick; owns the string `"destroying stellar"` | `nov_world_damage_stellar` + `nov_world_regen_step` — ported |
| 7 | `0045d030`, `0045d320` | radar pair | `status_draw_radar` |
| 8 | `004156a0` | per-ship update (ship table + shipclass) | `nov_traffic_step_v` |
| 9 | `00410f00` | predicate: is this ship's AI order 4 | inline in our AI |
| 10 | `00443760` | **mission goal tick** — sixteen calls to `FUN_00443c60`, one per mission slot, walking the mïsn runtime (`DAT_005914b4` stride `0x8e6`) and its ship slots (`DAT_005914b8` stride `0x14`). It owns the string `"mission ship goal complete"`. Not tiny in effect, only in bytes | `nov_misn_update_combat_goals` + `nov_misn_update_special_goals` |
| 11 | `004311f0` | comm **voice** playback — frees the finished sound, then picks and plays the next queued line. It touches `DAT_005912d0` only to read the government's VoiceType at `+0x3e`, which is what made it look like a govt tick | `nov_sound_voice_id` |
| 12 | `0042f1b0` | — | beam FX (`0042f270` BeamHits is adjacent) |
| 13 | `00422210` | player + wëap table + `DAT_005914b0` | weapon runtime, in `nov_combat` |
| 14 | `0041d6e0` | mission ship spawn tick — walks the mïsn runtime (`DAT_005914b4`/`b8`), calls MisnShipSpawn `0041cf40` and Hector `0046ac50` | `respawn_mission_specials` + `nov_traffic_spawn_hector` |
| 15 | `00421830` | asteroid spawn | `nov_asteroid_spawn` — ported |
| 16 | `0042cd10` | **stellar** display updater (spöb table + `DAT_00596300` sprites) | display pass fills `disp_stellar` |
| 17 | `0042d890` | **stellar weapon fire** — walks the system's stellars, picks the nearest valid target in range and fires spöb `Weapon` from the stellar's own reload timer (+0x494) | `nov_world_stellar_fire` — ported |
| 18 | `0042cbb0` | small display updater, honours the double-motion flag | inline |
| 19 | `0042e160` | explosion updater | `draw_fx` |
| 20 | `0042e590` | starfield wrap + draw | `nov_starfield_wrap` + `disp_star` (murk shade included) |
| 21 | `0042c660` | **shot** display updater (`DAT_005912bc` shot pool) | inline in `draw_shots` |
| 22 | `0042c1b0` | **pickup / mini-asteroid** display updater (`DAT_00596ca4` = spïn 501-504) | display pass fills `disp_roid` |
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
   ten times, and timed regeneration runs OnRegen. Corrected since:
   only a **planet-type** weapon (wëap Flags2 0x0400, disk +0x48) may
   damage a stellar at all, and it subtracts the shot's real mass +
   energy damage rather than a flat 20. CE ships no planet-type weapon,
   so in the shipping scenario worlds cannot be shot down — we used to
   let a blaster destroy Earth. DeadType now actually swaps the drawn
   sprite, and Flags2 0x0080 inverts which state animates.
3. ~~Nine slots unidentified~~ — **all read** (table above). Two are
   stubs or predicates with nothing to port; `004311f0` is the voice
   player and not a government tick, and `00443760` is the mission goal
   tick and not a 158-byte nothing — see the table; `00422210` and
   `0041d6e0` have counterparts; the rest are the display pass, which is
   point 4.
4. Display-state updating (slots 3, 16-18, 21-22) is a separate pass in PE
   that computes each object's screen rect and frame; we compute those
   inline while drawing. Same result per frame, different decomposition —
   this is the part that is genuinely a re-architecture rather than a
   difference in behaviour.

All four points are now addressed. The renderer was restructured to match
PE's decomposition: `nov_display` holds a `nov_disp` record per object
(visible, screen top-left, frame, and the 0..32 alpha and per-channel
colour scale PE stores on the sprite at `+0xa2`/`+0xa4`..`+0xa8`), the
frame fills those records in a display pass at the PE slot positions, and
the blit only reads them.

Stellars, ships, asteroids and the starfield all run that way now.  Shots
and explosions still compute their position at blit time; they carry no
per-object display state beyond position and frame, so the split buys
nothing there, and PE's own updaters for them (`0042c660`, `0042e160`) do
only that same arithmetic.


---

## 15. GameLoop's own work

Reading `00417600` rather than assuming it was only an event pump turned up
two behaviours we did not have:

* **The star scroll is doubled during an x2 warp.** At `00417aa3` the
  camera delta handed to `StarScroll` is multiplied by `_DAT_005751f8`
  (2.0) whenever `DAT_00596d34` is set. That global is *not* a frame-pacing
  flag as I first guessed from its name — the block at `0041739a`..`00417412`
  shows it is the **x2 warp-up selector**, true while the longer
  `Warp up.x2` sound is playing, i.e. during a departure that is still more
  than 10 degrees off its vector. So the field streaks harder exactly while
  the ship is swinging round. Ported; `nov_hyper` already tracked `x2`.

* **An FPS readout**, toggled by `DAT_0073548d`. `DAT_007354bc` counts
  frames and every `0x78` ticks of the 60 Hz clock (two seconds) the loop
  reports `frames * 60 / elapsed`, rounded, as STR# 2002 idx 283 `"fps"` —
  or idx 282 `"Calculating FPS..."` on the first pass. Ported on F10.

### The event pump — I had this wrong

I wrote earlier that PE calls the Mac Toolbox `WaitNextEvent` and that this
was an unclosable platform boundary. **That is false**, and it came from
carrying over a description of the Mac original instead of checking this
binary. `list_imports` on the PE shows `USER32.DLL!PeekMessageA` and
`WaitMessage` — it is a Windows program using the Windows message queue.
`SDL_PollEvent` is the same operation: a non-blocking drain of the OS queue
at the same point in the loop. There is no boundary here to close.

While checking, the two GameLoop slots I had guessed were event handling
turned out to be **SpriteWorld** (the sprite library, ported alongside the
game — its assertions name `SpriteWorld.c` with line numbers):

* `004781f0` = `SWProcessSpriteWorld`: maintains a millisecond clock at
  `sw+0x32`, gates on a minimum interval at `sw+0xc6`, then advances each
  sprite's animation from its own timer fields — `+0x5c` interval, `+0x60`
  last-advance, `+0x64` frame delta, `+0x68`/`+0x6c` current and limit, and
  `+0xa1` for ping-pong playback.
* `00478480` = `SWAnimateSpriteWorld`: the blit.

Our per-sprite animation (stellar `anim_delay`/`anim_t`, the shän sequence
and blink timers) is the same behaviour built directly rather than through
a sprite-library layer.
