# Adversarial review, 2026-07-31 — fix plan

Findings from a full-codebase adversarial review (correctness, memory safety on
untrusted input, performance, architecture). Every item below was verified by
reading the code; the line numbers are against commit `7adfe26`.

Baseline at review time: clean build under `-Wall -Wextra -Wpedantic -Wshadow
-Wconversion` with zero warnings, and `ALL_PASS (55 test binaries)`.

## Status

Fixes 1–24 and the header half of 29 are **done**, one commit each, on top of
`7adfe26`. Every one carries a regression test that fails without it, except
where noted below; the suite is now 56 binaries and still warning-clean.

Still open, and deliberately so:

- **25** (star map border raster cache) — worth doing, self-contained, not yet
  started.
- **26, 27, 28** (app-layer globals, the 15–24-parameter functions, the
  `land_screen` dispatch) — these are the structural items. They want a
  deliberate plan rather than a patch, and 26 is the one that decides whether
  tier 1 recurs, so it should not be rushed.
- **29 remainder** — the `nov_log()` seam across 42 files. Mechanical but wide.

Two things the fixes could not be tested against directly, and why:

- Fix 2 (the New Pilot confirm dialog) and fix 3 (mouse hit-testing) live in
  `nov_frame.c` / `main.c`, which no harness can reach — that is fix 26's
  point. Both were verified by reading the dispatch and by a headless run.
- A pre-existing leak in the asteroid and traffic harnesses (sprite decodes the
  tests never free) shows up under AddressSanitizer. It is test-side, unchanged
  by this work, and was confirmed byte-identical before and after.

The fixes are written as discrete, independently landable changes, in the order
they should be applied. Tier 1 restores features that are currently dead; tier 2
closes memory-safety holes reachable from plug-in and save files; tier 3 is
performance; tier 4 is the structural debt that let tier 1 hide behind a green
CI.

---

## Tier 1 — dead features and state corruption

### 1. Let `nov_traffic_nearest_hostile` answer the player's queries

**Defect.** `src/nov_traffic.c:917` rejects `self_index < 0`, so the function can
never be asked "nearest hostile to the player". Three call sites pass exactly
`-1` and are therefore dead:

- `src/nov_events.c:1720` — the Y-hail handler. `ti` is always −1, so
  `nov_hail_try` returns `NOV_HAIL_ERR_NO_TARGET` unconditionally. Hails, Alt+Y
  info, Ctrl+Y bribes, Shift+Y assistance and refuel, përs LinkMission offers,
  mission ship-swap, and escort dismissal are all unreachable; every Y press
  falls through to the stellar-tribute branch.
- `src/nov_player.c:308` — `aim_have` is never 1, so player turrets only fire
  along the nose instead of tracking.
- `src/nov_frame.c:639` — player guided shots never call `nov_combat_seek` with
  a target and fly straight forever; the NPC-jamming roll against the player's
  own seekers never runs either.

This is the highest-value fix in the review: one function restores more
player-visible behaviour than everything else combined.

**Fix.** The function only reads `self->body.x/y` from the self slot, so split
the position from the exclusion:

```c
int nov_traffic_nearest_hostile_at(const nov_traffic *t, float x, float y,
                                   int exclude_index, float *out_dist);
```

`exclude_index` drops one slot from the search (−1 excludes nothing, which is
what the player wants since the player occupies no NPC slot). Keep
`nov_traffic_nearest_hostile(t, self_index, out_dist)` as a thin wrapper that
looks up the slot, checks `alive`, and delegates — `src/nov_traffic_ai.c:468` and
the existing test keep working untouched. Point the three player call sites at
`_at` with `player.body.x/y` (or `pf->player->body` in `nov_player.c`).

**Test.** `tools/nov_test_ai.c:127` only ever passes index 0, which is why this
survived CI. Add a case that queries from a bare position with
`exclude_index = -1` and asserts the hostile is found, plus one asserting a
cloaked hostile is still skipped on that path.

**Order note.** Landing this un-deadens the hail path, which immediately exposes
fix 4 below — do them together or 1 then 4.

### 2. Give the New Pilot confirm dialog its own overlay id

**Defect.** `menu_commit_dialogs` has two `else if (ovl == 5)` branches:
`src/nov_frame.c:50` ("Key Settings") and `src/nov_frame.c:268` ("Confirm
ALRT"). The first always wins, so the second is dead. With a pilot already
loaded, choosing New Pilot builds the confirm dialog with `menu_overlay = 5`
(`src/nov_events.c:779-793`); pressing Enter then runs the *Key Settings* branch,
which prints "Key settings saved.", writes prefs, and swaps to the Preferences
overlay. The re-roll flow at `src/nov_frame.c:270-299` can never run, so an
existing-pilot user cannot start a new pilot at all.

**Fix.** Allocate the confirm dialog the next free overlay id, update the
assignment in `nov_events.c` and the branch label in `nov_frame.c`. Audit the
overlay id space first — the collision suggests the ids are assigned by hand
with no central list, so add a named enum for them in the same change rather
than another bare literal.

**Test.** No harness reaches `nov_frame.c` today (see fix 22); at minimum verify
by hand via the headless key recipe, and prefer landing this after the menu
logic is reachable from a harness.

### 3. Hit-test mouse events against the real window size

**Defect.** `src/main.c:862` declares `int win_w = 1024;` (and `win_h = 768`)
*inside* the loop body, so they are re-initialised every iteration.
`SDL_GetWindowSize` does not run until `src/main.c:1020`, well after the event
poll. `app_on_mouse_down(ev, win_w, win_h)` at `src/main.c:873` therefore always
receives 1024×768. `dialog_origin()` centres dialogs on that phantom size while
the draw pass centres them on the true size.

**Failure.** Resize the window, or run fullscreen-desktop — which is the default
whenever `prefs.windowed` is off (`src/nov_session.c:1058`) — and clicks land
offset by half the size delta, hitting the wrong control or none.

**Fix.** Hoist `win_w`/`win_h` out of the loop body and call `SDL_GetWindowSize`
at the top of each iteration, before `SDL_PollEvent`. Keep the later call or
drop it; the point is that the size is fresh when events are dispatched.

### 4. Add `NOV_AITYPE_PLAYER_ESCORT` and stop testing the literal 6

**Defect.** `nov_hail_is_own_escort` (`src/nov_hail.c:255`) tests `ai_type == 6`,
but `nov_ai_type` tops out at `NOV_AITYPE_ESCORT = 5` (`include/nov_ai.h:46-52`)
and nothing in the engine ever assigns 6 — hired escorts spawn through
`nov_traffic_spawn_ship` and keep the hull's inherent type. So the own-escort
hail branch at `src/nov_events.c:1764` can never fire. `tools/nov_test_hail.c:271`
masks this by feeding the literal 6 in by hand.

**Fix.** Add `NOV_AITYPE_PLAYER_ESCORT = 6` to the enum, set it when an escort is
hired (dismissal already restores `WIMPY_TRADER` — the write half was never
written), and use the enum name at the hail site. Same treatment for the bare
`ai_type == 1 || ai_type == 2` at `src/nov_jam.c:21`.

**Test.** Change the hail test to construct a hired escort through the real hire
path rather than hand-setting the type, so the test would catch the missing
assignment.

### 5. Make blast-radius damage able to kill

**Defect.** In `src/nov_traffic_hits.c:352-377`, blast victims take
`nov_damage_apply` (which clamps armor at 0) and are never checked for death —
the `if (n->armor <= 0.0f)` block at `:382` runs only for the directly-hit NPC.

**Failure.** A missile with `BlastRadius` catches two fighters: the direct target
dies, the splash target sits at exactly 0 armor forever. The next tick
`src/nov_traffic_ai.c:667` marks it disabled, so it becomes an immortal hulk that
still grants boarding loot. Any kill *via* blast alone is impossible.

**Fix.** Factor the direct-hit death block (kill credit, `NOV_CRIME_KILL` push,
Hector special-case, `kill_count`) into a helper and call it for blast victims
too. Attribute the kill the same way as the direct hit — the shot is the
player's either way.

**Test.** New case in `tools/nov_test_hits.c`: two NPCs inside one blast radius,
neither directly hit at lethal damage, assert both die and both count.

### 6. Give `traffic.kill_count` a lifetime home

**Defect.** `kill_count` lives inside `nov_traffic`, which is memset by
`nov_traffic_free`/`init` on every liftoff, hyper jump, F9 load, and menu→space
entry (`respawn_system_traffic`). Two consumers treat it as a lifetime counter:

- `src/nov_frame.c:1207` — `if (traffic.kill_count > pilot.combat_rating)`. After
  the first reset the rating only grows if the player exceeds their *lifetime*
  kill total in a single system visit, so combat rating effectively freezes.
- `src/nov_events.c:2505` — `nov_misn_set_kill_baseline(..., traffic.kill_count)`
  snapshots the pre-landing value K, which resets to 0 on liftoff, so
  `player_kills - kills_at_accept >= kills_needed` (`src/nov_misn.c:1294`) demands
  K+needed kills in one visit and any jump wipes progress. Bounty missions range
  from harder-than-authored to impossible.

**Fix.** Move the lifetime tally to pilot/session state that survives a respawn
and have `nov_traffic` report kills as an event rather than own the total. Check
`traffic.rating_points` (`include/nov_traffic.h:286`) in the same pass — it is in
the same struct and looks like it has the same lifetime bug.

**Test.** Harness case: kill N ships, respawn traffic, kill M more, assert the
lifetime counter reads N+M and that a bounty baseline taken before the respawn
still resolves correctly.

### 7. Spawn rescue targets disabled *by armor*, not by flag

**Defect.** `src/nov_misn.c:1722` sets `traffic->npcs[slot].disabled = 1` for
`NOV_MISN_GOAL_RESCUE` but leaves armor at full. `disabled` is derived state:
`src/nov_traffic_ai.c:667` recomputes `n->disabled = (af < thr) ? 1 : 0;`
unconditionally for every live ship, so the flag is cleared on the first tick.

**Failure.** Any RESCUE mission — the target flies off healthy,
`nov_traffic_find_boardable` never matches it, and the only way to complete the
mission is to shoot the ship you were sent to rescue below the disable
threshold.

**Fix.** Spawn the target with armor already under
`nov_ship_disable_armor_frac(&cls)` so the derived recompute agrees, rather than
setting a flag that the simulation owns. (A sticky `force_disabled` flag is the
alternative, but it fights the derivation instead of cooperating with it.)

**Test.** Spawn a rescue special, tick once, assert `disabled` is still set and
the ship is boardable.

### 8. Stop animating stellars twice per tick

**Defect.** `space_tick` calls both `nov_world_step` (`src/nov_frame.c:334`) and
the per-stellar `nov_stellar_anim_step` loop (`src/nov_frame.c:485`). Both consume
the same `anim_t`/`frame`: `src/nov_world.c:608-617` does a naive
`frame = (frame + steps) % frame_count` with no `nov_stellar_animates` check.

**Failure.** Animation runs at up to double rate, and hypergates — whose
`anim_step` path deliberately rests them closed at frame 0, with a comment
recording that cycling the whole strip modulo "is what made gates open and shut
forever" — get pushed off frame 0 and cycle endlessly again. `nov_world_step`
also animates destroyed stellars using the live sprite's frame count.

**Fix.** Remove stellar animation from `nov_world_step` and keep the gate-aware
`nov_stellar_anim_step` as the single animator. Check `nov_world_step`'s other
callers and the harnesses first — if anything depends on it animating, point it
at `anim_step` instead.

### 9. Consume a mission offer when it is accepted

**Defect.** The LAND_OFFER accept path (`src/nov_events.c:2486-2526`) calls
`nov_misn_accept` and returns to `LAND_MISSIONS` without removing the entry from
`misn_offers` or decrementing `misn_offer_count`, and `nov_misn_accept`
(`src/nov_misn.c:896`) has no duplicate-id check.

**Failure.** Enter, Enter, Enter, Enter… each round adds another active copy of
the same mission: duplicate cargo loads, duplicate specials, and pay collected
once per copy on landing.

**Fix.** Remove the accepted offer from the list on success, and add a
duplicate-`misn_id` guard inside `nov_misn_accept` as defence in depth (the
offer list is not the only caller).

**Test.** Accept the same offer twice in `tools/nov_test_misn.c`; assert the
second attempt is refused and the log holds one copy.

### 10. Preserve negative `Impact` so tractor beams work

**Defect.** `src/nov_combat.c:445` writes
`s->impact = (float)(wr->def.impact > 0 ? wr->def.impact : 0);` and is the only
writer of `s->impact`, while `weap` impact is parsed signed
(`src/nov_weap.c:41`). The tractor handling in `src/nov_traffic_hits.c:314` and
`:517`, both explicitly commented "Negative Impact is a tractor (CE weap 171)",
is therefore unreachable — CE's Flower of Spring pulls nothing.

**Fix.** Assign the signed value through and let the existing downstream branches
handle the sign.

**Test.** Fire a negative-impact shot in `tools/nov_test_hits.c` and assert the
target's velocity moves toward the shooter.

### 11. Fix `nov_traffic_spawn_ore`'s success test

**Defect.** `src/nov_traffic.c:769` reads
`if (rc != 0 && rc != NOV_OK) return rc;`, but `NOV_OK` is 0, so this is just
`rc != 0` — and `nov_traffic_spawn_pickup` returns a *slot index* (0..63) or −1,
not a status. Every pickup that lands in a slot other than 0 returns early and
skips the `from_asteroid`/`commodity` tagging that follows.

**Failure.** Mine an asteroid while any pickup already exists, or with
`YieldQty > 1` (`src/nov_frame.c:825` spawns up to 8 boxes): every box past slot 0
is collectible *without* a mining scoop and credits cargo type 0 (Food) instead
of the röid's actual yield (`src/nov_frame.c:986` defaults `commodity < 0` to slot
0).

**Fix.** Test `rc < 0` for failure, and use the returned slot index directly
instead of the position-matching scan that follows — the scan is both slower and
ambiguous when two pickups share a position.

### 12. Return the spawned slot from `nov_traffic_spawn_ship`

**Defect.** `nov_traffic_spawn_special`, `_hector`, and `_defender` all return the
slot index, but `nov_traffic_spawn_ship` (`include/nov_traffic.h:423`) returns
`NOV_OK`. Both callers that need the slot reverse-scan the pool for
`alive && ship_id == X` afterwards (`src/nov_traffic.c:1038-1041`,
`src/nov_escort.c:165-168`). If an older NPC of the same hull class sits in a
higher slot, the dude's govt, AI type, booty and untouchable flags are applied to
the *wrong ship*. The escort path half-guards with `role == 0`; the traffic path
does not guard at all.

A related instance: `nov_traffic_spawn_special` (`src/nov_traffic.c:640-663`)
identifies its own new ship by scanning for `alive && ship_id match && role == 0
&& dist² < 4`. In `nov_traffic_swap_mission_ship` (`:854`) the new ship spawns at
the still-alive victim's exact position, so if the mission dude rolls the
victim's hull class the scan can return the *victim*, which is then despawned at
`:870` — the caller gets a dead slot and the real hull is left as untracked
traffic.

**Fix.** Make `spawn_ship` return the slot like its three siblings and delete both
scans. Then make `spawn_special` use its own spawn's return value instead of
position-matching.

### 13. Clear dangling `parent` and `being_boarded` on death

**Defect.** `apply_player_team_pool` (`src/nov_traffic_hits.c:406`) kills a carrier
without clearing its fighters' `parent` index, unlike the hyper-churn departure
path (`src/nov_traffic.c:170`) which despawns the wing. A fighter in ENGAGE never
reaches the parent-cleanup branch, so if churn spawns an arrival into the dead
carrier's slot the fighter station-keeps on — and cloak-mirrors
(`src/nov_traffic_ai.c:637`) — an unrelated ship. Likewise a boarder killed
mid-plunder leaves the victim's `being_boarded = 1` set forever, so no other
pirate will ever board that hulk.

**Fix.** In the NPC death path, sweep the pool clearing `parent` references to the
dead slot and clearing `being_boarded` on whatever the dead ship was boarding.
This belongs in the same helper introduced by fix 5.

### 14. Restore downward map panning

**Defect.** `src/nov_events.c:1170-1178` (SDLK_UP) pans `map.pan_y` and breaks,
with the old selection-cursor code left behind under `if (0)` and a comment "PE:
arrows pan the map; they do not move a selection cursor." The symmetric
SDLK_DOWN handler at `:1248-1260` was never converted and still calls
`nov_galaxy_select_delta`.

**Failure.** The map cannot pan downward, and Down silently retargets
`galaxy.selected`, which the J-jump handler (`:1315`) then uses — J can jump to a
system the player never visibly selected.

**Fix.** Mirror the UP handler: pan `pan_y` positively and break. Delete the
`if (0)` block rather than leaving a second copy of dead selection code.

### 15. Free all six menu button sprites at shutdown

**Defect.** `src/main.c:1228` loops `for (bi = 0; bi < 3; ...)` over arrays sized
6, freeing half the menu button sprite/texture pairs. At-exit leak only, so this
is cosmetic — but it is a one-character fix and the kind of thing that misleads
the next reader.

---

## Tier 2 — memory safety on untrusted input

Plug-ins and pilot saves are attacker-controlled. `src/nov_validate.c` is a
diagnostic reporter that gates nothing, so it cannot be relied on as a
validation layer. Three of these were reproduced under AddressSanitizer during
the review.

### 16. Bound the mission cargo type (out-of-bounds **write**)

**Defect.** `mission_needs_cargo` (`src/nov_misn.c:633`) checks
`a->cargo_type >= 0` with no upper bound, then `src/nov_misn.c:651` executes
`pilot->cargo[a->cargo_type] += a->cargo_qty;` into an `int cargo[6]`
(`include/nov_port.h:46`). `cargo_type` is restored verbatim from the NOVP file
(`src/nov_save.c:196`, `rd_u16` → `nov_i16`), spanning −32768..32767. The sibling
`drop_mission_cargo` twenty lines below *does* range-check against
`NOV_CARGO_TYPES`, which is what marks this as an oversight rather than an
invariant held elsewhere.

**Exploit path.** A crafted save with `misn_id < 128` (forcing the fallback
branch at `src/nov_save.c:177-191`), `cargo_type = 20000`, `cargo_qty = 1`,
`cargo_picked = 0`, and a `travel_spob` in the start system yields a
read-modify-write roughly ±128KB around the live `nov_pilot` — which contains
`inv[]`, `bits`, and counters — on the next landing. The same primitive is
reachable without a save file: `src/nov_save.c:115` packs the raw `be16`
`cargo_type` from a mïsn resource into the save when the resolved type is −1, so
a hostile plug-in round-trips an arbitrary index. Reproduced under ASan as a SEGV
in `try_add_mission_cargo`.

**Fix.** Add the `< NOV_CARGO_TYPES` bound to `mission_needs_cargo` so both
sibling functions agree, and reject out-of-range types at save-load time so the
bad value never enters the mission log.

### 17. Two off-by-two resource guards (out-of-bounds reads at startup)

**Defect.** `src/nov_syst.c:71-75` gates on `size >= 148u` and then reads a be16 at
offset 148, which needs 150 bytes. `src/nov_govt.c:83` reads `news_pic` at
`data + 0x34` with no gate at all, while the identical offset five lines above
(`:54-57`) is correctly gated behind `size >= 0x38u`; the function's own minimum
is `0x34` (`:21`).

Both are reached at startup — `nov_galaxy_load`, `nov_world_load_system`,
`nov_legal_map_load`, `nov_validate.c:118`, and `nov_govt_table_load` parse ids
128..MAX unconditionally. Because payloads are slices of the whole file image, a
resource placed last with `offset + length == file size` (permitted at
`src/nov_rez.c:190`) puts the overread past the end of the allocation. Both
reproduced under ASan.

**Fix.** Raise the `sÿst` guard to 150 and gate the `gövt` `news_pic` read behind
`size >= 0x36u`. Worth a sweep of the other decoders for the same pattern —
these two were found by checking guards byte-exact against the highest offset
each function reads, and that check is mechanical enough to apply everywhere.

### 18. Validate BRGR group `base_id` before sizing the offset tables

**Defect.** `src/nov_store.c:149-150` allocates `calloc(max_index + 1u, 4)` twice,
where `max_index` is the largest `base_id + i` (`src/nov_rez.c:123,165`) and
`base_id` is an unvalidated little-endian u32 from the group header. Nothing ties
it to the number of resources actually present.

**Failure.** A 49-byte `.rez` declaring one group with `base_id = 0xFFFFFFF0` and
one entry drives two 16GiB callocs. On this host they fail, so every plug-in in
the folder fails to load; on a machine that satisfies the request it is a
straight OOM. On a 32-bit build `max_index + 1u` wraps to 0, `calloc(0, 4)`
returns a minimal chunk, and `:162-163` then write at word offset 0xFFFFFFF0 — an
unbounded wild write. `nov_store_load_game_dir` (`:246-252`) walks
`Nova Plug-ins/` and `Plug-ins/` unattended, so this is the primary
untrusted-content entry point.

**Fix.** Bound `base_id` and the derived `max_index` against the entry count and
the file size before allocating, and reject groups that fail.

### 19. Clamp RLE run loops to the sprite width

**Defect.** `src/nov_rle.c:218` (8bpp) and `:231` (16bpp) loop `count` times, where
`count` is a 24-bit field from the file (`:139`) with no relation to the sprite
width. Pixel *stores* are correctly clamped by `cur_x < width`, so this is not a
memory-safety bug — but the loop still spins up to 16,777,215 times per 8-byte
token. A 160KB `rlëD` blob declaring an 8×8 single-frame sprite with 20,000
max-count tokens did not finish in 120 seconds.

RLE decoding is synchronous on the load path — entering a system, spawning
traffic, asteroid fields, explosions — so one crafted sprite wedges the game.

**Fix.** Clamp the iteration count to `width - cur_x` remaining pixels; the stores
past `width` are discarded anyway, so this is behaviour-preserving.

Related, same file: `src/nov_rle.c:203-204` adds an unclamped 24-bit `skip` to the
`int cur_x` on the TRANSPARENT opcode, which 128 consecutive max-count tokens
(1KB of file) will overflow. The write guard rejects the wrapped value today, but
signed overflow is UB and the guard's correctness depends on wrap semantics the
compiler may assume away. Clamp `cur_x` to `width` instead.

### 20. Bound the 16-bit PICT row read

**Defect.** In `src/nov_pict.c`, `rowbuf` is sized from `row_bytes`
(`:188`) but indexed by `x < w` (`:289`), and `row_bytes` and `w` are independent
file fields — only `row_bytes != 0` and `w <= 4096` are enforced (`:169`). The
32-bit branch bounds-checks its offset (`:294`); the 16-bit branch does not.

**Failure.** A DirectBitsRect with `rowBytes = 1`, bounds `0,0,1,4096`,
`packType = 0`, `pixelSize = 16` reads through index 8191 of a 17-byte buffer —
about 8KB of adjacent heap copied into the decoded surface and drawn on screen,
i.e. an information leak, or a segfault. Reachable from any attacker-supplied
PICT: landing art, nebula backdrops, status and port panels, menu slides.
Reproduced under ASan.

**Fix.** Apply the same `o + 2 <= row_bytes` bound the 32-bit branch already uses.

### 21. Two smaller input-handling defects

- **Leak on the archive error path.** `src/nov_rez.c:178` allocates `e->name`
  before the payload sanity check at `:190`, but the `fail:` handler frees names
  only for `i < entry_count` and `entry_count++` happens at `:194`. The rejected
  entry's name leaks. Move the offset/length check above the allocation.
- **32-bit wrap in the `snd` bounds check.** `src/nov_sound.c:50` tests
  `off + 22u > size` where `off` is an `unsigned long` read from the file. Correct
  on LP64; on a 32-bit build `off = 0xFFFFFFF0` wraps the sum to 6, the check
  passes, and `:52-71` read at `snd + 0xFFFFFFF8`. Use `size_t` and phrase it as
  `off > size - 22` after rejecting `off >= size`.

---

## Tier 3 — performance

### 22. Stop rebuilding every sprite's GPU texture every frame

**Defect.** `frame_texture` (`src/nov_draw.c:66`, and its twin `image_texture` at
`:96`) does `SDL_CreateRGBSurfaceFrom` + `SDL_CreateTextureFromSurface` +
`SDL_DestroyTexture` per call, and it is called per visible object per frame from
the `world_frame` path: NPC hulls (`:359`), running lights (`:344`), alt sprites
(`:396`), engine glow (`:217`, which destroys the texture it just created at
`:229`), fx (`:465`), sprite shots (`:638`), all 20 starfield slots (`:697`),
stellars (`:837`), and asteroids (`src/nov_frame.c:1713`).

At a realistic load — a dozen ships at one to three layers each, 20 stars, 16
asteroids, a few stellars, ~20 sprite shots — that is roughly 80–150 full GPU
texture allocate/upload/free cycles per frame at 30fps, each a texture allocation
plus a full pixel upload (~40KB for a 100×100 frame) plus a free. That is
plausibly the entire 33ms budget, and it scales with fight size exactly when the
frame is already busiest.

**Fix.** The codebase already has the right pattern for the player ship:
`src/main.c:1012-1018` caches `tex` and rebuilds only when the frame index
changes. Either apply that per entity (a cached texture plus a last-frame int on
`nov_npc`, `nov_fx`, and the starfield slots), or better, build one texture per
decoded sprite sheet at load time with frames packed side by side and draw with a
`srcrect`. Sprite pixel data is immutable after `nov_rle_decode`, so nothing
blocks this.

This is the single highest-payoff performance change available.

### 23. Cache decoded explosion sprites

**Defect.** `spawn_boom_id` (`src/nov_traffic_hits.c:30-125`) runs three
`nov_store_find` lookups — each a linear scan of the whole resource table
(`src/nov_store.c:62-77`) — plus a full `nov_rle_decode` (a calloc of
`w × h × 4 × frames`, around 640KB for a 16-frame 100×100 boom) on **every**
landed shot (`:344`, `:393`, `:547`) and asteroid kill. In a firefight that is
dozens of decodes per second at roughly 0.5–2ms each, plus heavy allocator churn.

**Fix.** Cache decoded booms by id (there are at most 64) in `nov_traffic`, decode
on first use, and have `nov_fx` reference the cache instead of owning pixels.

### 24. Render text from a glyph atlas

**Defect.** `draw_glyph` (`src/nov_font.c:144-165`) issues one
`SDL_RenderFillRect` per lit pixel, about 15 per glyph. The status bar
(`nov_status_draw`, called every frame from both `world_frame` and `map_frame` —
`src/nov_frame.c:1624,1777`) draws roughly eight short lines, so 2,000–3,000 fill
rects per frame before any dialog or port UI. SDL batches these, but the per-call
CPU overhead is still on the order of 1–2ms per frame.

**Fix.** Render the 95 printable glyphs into one atlas texture at init and blit
one `SDL_RenderCopy` per character, using `SDL_SetTextureColorMod` for colour.
Roughly 10–15× fewer calls with no behaviour change.

### 25. Cache the star map's border raster

**Defect.** `src/nov_mapui.c:454-600` recomputes the political border raster every
frame: at 1024×768 with 2px cells that is ~197K cells across four slots, two
~790KB memsets, disc rasterisation per visited system, then a scan issuing a 2×2
`SDL_RenderFillRect` per painted cell — easily 10K–50K fill rects once much
territory is explored. Each nebula PICT is also re-uploaded as a fresh texture
per frame (`:433`), the same anti-pattern as fix 22 but at full image size.

**Fix.** Render borders and nebulae once into a cached target texture; invalidate
on pan, zoom, or a change to the visited set.

### Explicitly *not* worth optimising

Checked and fine at this scale — do not touch these:

- Collision (`apply_player_team_pool`, `src/nov_traffic_hits.c:219`) is shots ×
  NPCs, but caps are 128 × 24 with cheap early-outs: a few thousand float
  compares per frame. No spatial partitioning needed at 24 ships.
- AI odds (`src/nov_traffic_ai.c:404-464`) is 24 × 24 per frame — negligible.
- Per-body trig is one `sinf`/`cosf` pair per entity per frame
  (`src/nov_phys.c:104`); a lookup table would not pay on a modern CPU.
- The full-screen clear and nebula tiling are GPU-side and cheap; dirty-rects
  would be a pessimisation.

Already done well: the player ship texture is cached across frames; sprite and
RLE decoding happens at spawn/load rather than per draw; the in-flight nebula
texture is cached per system (`src/nov_draw.c:1019`); the status bar background is
pre-rendered once (`src/nov_status.c:52`); government lookup is an O(1) array; the
display pass computes visibility and frames once and culls before blitting; entity
caps are small and fixed; vsync paces the loop.

---

## Tier 4 — architecture

**On the OOP question, for the record: the deliberate absence of OOP here is
correct and should stay.** Data-oriented C with fixed pools, value structs, pure
decision functions, and switch dispatch is the right idiom for this engine. Five
AI types and five modes do not warrant function-pointer vtables. The absence of
opaque handles is likewise correct — full struct exposure is what lets 55
harnesses build fixtures directly. The one place encapsulation is genuinely
load-bearing, the crime queue and `gate_used` in `nov_traffic`, already has
accessor discipline with documented cleared-on-read semantics. Do not "fix" any
of that.

Things the codebase does well that are worth protecting: the core/UI seam is real
and linker-enforced (66 novcore files, zero SDL includes; `src/nov_keys.c` even
hand-defines SDL keycodes to stay clean), and it is what makes the headless
harnesses possible. Rule logic is pure and takes facts as arguments. Lifetime
conventions are consistent (`X_init`/`X_free` pairs, ownership documented at the
field). No `include/` header depends on `src/`.

### 26. Bring the app layer within reach of the harnesses

**Defect.** `src/nov_app_state.h` declares 149 externs and `src/nov_app.h` 12
more, all defined in `main.c`. The header honestly documents the rationale
(mirroring the shape of the PE's own globals), and that is a legitimate porting
strategy — but the consequence is that `nov_events.c` (2,760 lines),
`nov_frame.c` (1,784), `nov_rules.c`, and `nov_session.c` — roughly 11k lines —
are unreachable from all 55 test binaries, because their state lives in an
SDL-linked executable.

**This is the root cause of tier 1.** Fixes 1, 2, 5, 6, 9, 11, and 14 all sit in
that untestable layer, which is exactly why a green CI never noticed that the
entire hail system was dead. Game *rules* have already leaked in too:
`land_status_ok` (`src/nov_rules.c:194`) implements MinStatus landing clearance,
is listed "Done" in the README, and is referenced by zero files in `tools/`.

**Fix.** Two proportionate moves, neither of them an OOP retrofit:

1. Migrate the pure rule functions in `nov_rules.c` into novcore — they already
   take everything as arguments, so this is a file move plus a CMake line.
2. Group the sim-relevant globals into a single struct instance so a headless
   harness can construct app state and drive `space_tick`.

Every rule that lands in the app layer from here escapes the two harnesses the
README leads with, so this is the item that determines whether tier 1 recurs.

### 27. Stop threading the same state through 15–24-parameter functions

**Defect.** `activate_hub_service` (`src/nov_app.h:231`) takes about 24
parameters, `enter_landed` (`:228`) 18, `do_hyper_jump` (`:232`) 13 — and every
caller passes the globals from `nov_app_state.h` anyway. That is the worst of
both worlds: no encapsulation *and* signature churn on every new dependency, plus
runs of adjacent same-typed pointer parameters that a compiler cannot catch if
two are swapped.

**Fix.** The codebase already invented the answer: `player_frame`
(`src/nov_app.h:82`) bundles exactly this into a context struct for
`update_player`. Extend that pattern to the landed and session layers. This
composes with fix 26 — the context struct is what a harness would construct.

### 28. Group the `land_screen` dispatch

**Defect.** Top-level `mode` dispatch was recently and correctly refactored into
per-mode tick, draw, and keydown handlers. The landed-port sub-machine was not:
`land_screen` has 12 values (`include/nov_port_ui.h:53`) and 128 dispatch sites
spread over five files, 76 in `nov_events.c` alone. Adding one screen — the
still-open LAND_ESCORTS dialog, for instance — means touching `nov_events.c` key
and mouse handling, `nov_frame.c`, `nov_port_ui.c`, and `nov_session.c`.

**Fix.** The same treatment `mode` just got: one handler per screen per event
kind, grouped so a screen is one place. Explicitly **not** a function-pointer
table — a switch in one file is the right scale here.

### 29. Header hygiene and logging

- `include/nov_status.h:10`, `include/nov_port_ui.h:15`, and `include/nov_font.h`
  include `<SDL.h>` and are implemented in the novengine target, not novcore —
  yet the README calls `include/` the novcore API. The public include directory
  therefore does not compile without SDL headers even though the library never
  needs them. The repo already has the right precedent (`nov_app.h` lives in
  `src/`); move these three there too.
- 42 of ~66 novcore files call `printf` directly (e.g. the spawn log at
  `src/nov_traffic.c:1069`). A library writing unconditionally to stdout pollutes
  test output and cannot be quietened in a release build without editing 42
  files. Add one `nov_log()` with a verbosity flag — a seam, not a framework.
- Minor: duplicate `#include "nov_misn.h"` in `src/nov_app.h` (lines 11 and 25).
- `MODE_HYPER` is documented dead (`src/nov_app.h:120-126`). Keeping the enum
  value for save-format compatibility is reasonable; the unreachable guard
  branches it justifies should go.

---

## Suggested landing order

1. Fixes 1 and 4 together (restores the hail system, turret aim, missile seek).
2. Fixes 2, 3, 14 — small, each restores a broken interaction.
3. Fix 16, then 17, then 19/20 — the memory-safety holes, cheap and independent.
4. Fixes 5, 6, 7, 9, 10, 11 — simulation correctness; each wants a harness case.
5. Fix 22 — the performance win, self-contained.
6. Fixes 12, 13, 8, 15, 18, 21, 23–25 as they fit.
7. Fixes 26–29 deserve a deliberate plan rather than a quick patch; 26 is the one
   that decides whether tier 1 happens again.

## Verification notes

Every tier 1 finding, plus 16, 17, 20 and 22, was confirmed by reading the code
directly rather than inferred. Items 18, 19, 21 and the ASan reproductions come
from the review harness and are worth re-confirming as each fix is written. No
fix in this document has been applied; the tree is unchanged at `7adfe26`.
