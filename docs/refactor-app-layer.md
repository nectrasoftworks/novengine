# Plan: bringing the app layer under test

## Status: phases 0-6 done

Landed across 13 commits. `nov_rules.c` is in novcore with its first tests;
the app-layer globals live in `src/nov_app_state.c` behind a `novapp`
library; `nov_frame.c` is split into sim and draw; `space_tick` runs under
`nov-test-app`; and the globals are grouped into five structures —
`player_accum`, `player_render`, `menu_art`, `display_pass`, `tick_scratch`
and `sim_state`. The extern sheet is **79 entries, down from 149**. The
suite is 58 binaries, warning-clean on a clean build.

**Both of phase 5's open questions are closed**, and phase 6 is what closed
them. Naming the simulation let the harness reset it with one memset
instead of a field list, which ruled out simulation state as the cause of
the tick's non-reproducibility; the mutable tables ruled themselves out
next; and what remained turned out to be four `rand()` calls in
`nov_session.c` that had never been routed through `nov_rnd`, two of them
on the per-frame path. Routing them takes the divergence to exactly zero.
NPC positions are now asserted, and they double as the discriminator
proving the random source is load-bearing.

That is the argument for the phase ordering in miniature: the restructuring
was not tidiness, it was the instrument that found the bug.

Deviations from the plan below, and what it got wrong:

- **Phases 1 and 2 merged.** Splitting the four global-reading functions
  into `nov_rules_app.c` only to rejoin them was pure churn; they were
  parameterized in the same move.
- **`npc_display_frame` did not move** (phase 4). The plan called it pure;
  it is not — it paces sprite sets off `SDL_GetTicks`.
- **Phase 5.1 was bigger than described.** Routing `space_tick` and the
  rules through `nov_rnd` left the traffic simulation still drawing
  directly, in four more files. The plan missed that.
- **Two questions are open**, written up in `tools/nov_test_app.c`: NPC
  positions diverge between identically-seeded runs for a reason I could not
  isolate, and I could not construct a value that demonstrably changes with
  the seed. The reproducibility tests are therefore weaker than they look.

Also worth knowing: three commits in this sequence claimed warning-clean and
were not. `run_tests.sh` builds incrementally, so the warning grep reports
zero when nothing recompiled. Run `make clean` first when the claim matters.

Phases 6 and 7 remain, unchanged in intent — and phase 7's hazard list is
the reason to think hard before starting it.


Fixes 26, 27 and 28 of [code-review-2026-07-31.md](code-review-2026-07-31.md) —
the app-layer globals, the 15-to-24-parameter functions, and the `land_screen`
dispatch. This is the plan those items were deferred for.

Written against `65f44c8`. Line numbers are from that commit.

## The premise, restated

The review framed this as "161 globals wall off 11k lines from the tests." That
is true but it points at the wrong lever, and the wrong lever leads to a risky
first move — restructuring state that nothing tests.

Two facts change the shape of the work:

**`nov_app_state.h` is included by exactly three files** — `main.c`,
`nov_events.c`, `nov_frame.c`. Its 149 globals cannot be seen from anywhere
else in the tree, and no local or parameter shadows any of them. The blast
radius is three files, not the whole engine. (Four globals leak into a fourth
file through hand-written `extern`s at `src/nov_player.c:15-18`:
`g_multi_jump_left`, `g_reinforce_cooldown`, `g_reinforce_blocked`, `map`.)

**What actually blocks testing is linkage, not SDL.** The ~142 global
definitions sit in `main.c` lines 73–397, in the same translation unit as
`main()` at line 398. A test binary cannot link a file that defines `main`, so
it cannot resolve a single one of those symbols. SDL is not the obstacle: the
harnesses could link SDL2 perfectly well, and `space_tick` makes exactly one
SDL call in its 924 lines (`SDL_GetKeyboardState`, `src/nov_frame.c:317`).

So the goal is not "eliminate the globals." It is "make the app layer
linkable, get it under test, and only then change its shape." Restructuring
first is how you add the next generation of the bugs this review just found.

## Facts the plan is built on

- **The simulation cluster has no SDL in it.** Of the 17 core sim globals
  (`world`, `traffic`, `combat`, `player`, `vitals`, `pilot`, `missions`,
  `escorts`, `cal`, `legal`, `hyper_state`, `roids`, `galaxy`, …) not one has
  an SDL type, directly or through a member. `game_ship` embeds `nov_sprite`,
  which is SDL-free.
- **Only 16 globals are SDL-blocked**: `win`, `ren`, `tex`, `nebu_tex`,
  `land_tex`, five menu texture arrays, plus `sbar` (`nov_status_bar` holds an
  `SDL_Texture *bg`) and `pui` (eleven nested dialogs each holding textures).
  Three more (`fps_since`, `menu_splash_until`, `prev_ticks`) are only `Uint32`
  and lose the dependency by becoming `uint32_t`.
- **61 globals are already one- or two-file.** Ten are `main.c`-only and can
  become `static` today. The 23 menu-art globals are `main.c` + `nov_frame.c`
  without exception; so are the twelve display/camera/starfield globals.
- **`nov_rules.c` is already clean.** Zero SDL references, zero app-layer types,
  and it does not include `nov_app_state.h`. Its single blocking dependency is
  `#include "nov_app.h"` at line 6, which pulls `<SDL.h>` transitively. Fourteen
  of its eighteen functions would move to novcore with no signature change.
- **`nov_rules.c` has zero test coverage — all eighteen functions.** No file in
  `tools/` includes any `src/` header. `land_status_ok` implements the MinStatus
  landing clearance the README lists as done, and both of its override paths
  (mission travel/return spöb, rank flag `IGNORE_MINSTATUS`) plus its
  `±32767` sentinel handling are completely unexercised.
- **novcore never receives SDL include directories.** `CMakeLists.txt:85` gives
  it `include/` alone; `:278` adds SDL only to novengine. Anything entering
  novcore must compile with no SDL header on the path. This is a real
  constraint, and it is worth keeping — it is what makes the seam enforceable
  by the linker rather than by discipline.

## Phase 0 — free wins, no design change

Small, independent, each provable on its own. None of these need a plan; they
are listed so they are not forgotten.

**0.1 Delete `map_links_only`.** Set to 1 at `src/main.c:378`, never reassigned,
read at exactly one site (`main.c:1181`) to choose the word "links" or "all" in
a debug print. It is a constant pretending to be state.

**0.2 Make the ten `main.c`-only globals `static`.** `start_id`, `syst_id`,
`keys_injected`, `title`, `prev_ticks`, `star_prev_x`, `star_prev_y`,
`star_syst`, `menu_roll_sp`, and `map_links_only` if 0.1 is skipped. Pure
visibility reduction; the extern sheet shrinks by ten and the compiler starts
enforcing it. Note `syst_id` and `start_id` read as live state but are
boot-only config — the live values are `world.syst.id` and `player.id`. Worth a
comment saying so.

**0.3 Fix the stale hub selection.** Not a refactor item — a live bug found
while mapping the dispatch. `land_build_hub` is called mid-session at
`src/nov_session.c:682` after a recharge, which can shorten the hub list, but
neither `hub_sel` nor the click map `pui.item_hub[]` is refreshed:
`nov_port_ui_bind_hub` is only ever called from `nov_events.c:1533` and `:2562`,
both immediately after `enter_landed`. So after recharging to full, the
highlighted service and the mouse hit regions can disagree with the list
actually drawn. `hub_ids` is a fixed seven-element array and `hub_sel` wraps
modulo `hub_n`, so this is a wrong-selection bug, not a memory error. Rebind and
clamp at the rebuild site.

**Gate for each:** 56 tests pass, warning-clean, headless menu + flight
screenshots unchanged.

## Phase 1 — get the rules layer under test

The smallest possible first win, and the one that proves the approach. It ends
with real PE-derived rule logic covered by a harness for the first time.

**1.1 Give `nov_rules.c` its own header.** The eighteen prototypes are a
contiguous block at `src/nov_app.h:203-220`. Move them to `include/nov_rules.h`.

**1.2 Cut the `nov_app.h` include.** Replace `src/nov_rules.c:6` with the
novcore headers it actually uses — roughly `nov_store.h`, `nov_spob.h`,
`nov_world.h`, `nov_misn.h`, `nov_rank.h`, `nov_govt.h`, `nov_legal.h`,
`nov_traffic.h`, `nov_port.h`, `nov_flet.h`, `nov_cron.h`, `nov_sound.h`,
`nov_strl.h`, `nov_outf.h`, alongside the six it already includes. This is the
single change that unblocks the move.

**1.3 Split off the four functions that read globals.** `spawn_fleet` (reads
`flets`, `ranks`), `run_cron_day` (reads `crons`), `demand_tribute` (writes
`g_dominated_syst`), and `cron_rnd100` (only meaningful beside `run_cron_day`)
move to a new `src/nov_rules_app.c` that stays in novengine. The remaining
fourteen stay in `nov_rules.c`.

**1.4 Move `nov_rules.c` into novcore** and add a `nov-test-rules` target
linking novcore alone.

**1.5 Write the tests, starting with `land_status_ok`.** It is the ideal shape
already — five arguments, all const or scalar, no globals, no I/O — and it is
the engine's only landing-clearance gate. Cover: MinStatus below/at/above
threshold, the `32767` "never" and `-32767` "always" sentinels
(`nov_rules.c:202-206`), the mission travel/return spöb override, and the
`NOV_RANK_F_IGNORE_MINSTATUS` override. Then `check_bombs`, `player_escape_pod`,
`hector_ship_id`, `snd_duration`, `pay_daily_tribute`.

**Gate:** as Phase 0, plus every new test demonstrably failing when its subject
is reverted — the standard this review's fixes were held to.

## Phase 2 — parameterize the four stragglers

Now that the rest of the file is tested, close the gap.

- `spawn_fleet` — add `const nov_flet_table *ft` and `const nov_rank_table *rt`.
  It already takes `gt`, so the two missing tables read as an oversight rather
  than a decision.
- `run_cron_day` — add `nov_cron_table *ct`.
- `demand_tribute` — `g_dominated_syst` becomes an out-parameter, or moves onto
  `nov_pilot` where the rest of the domination state lives.
- `cron_rnd100` — follows `run_cron_day`. Note it and `pilot_file_path` are
  declared non-static in `nov_app.h` but have no external caller; both should be
  `static`.

All four then move to novcore and get tests. `src/nov_rules_app.c` disappears.

## Phase 3 — make the app layer linkable

This is the structural unlock, and it is pure motion.

**3.1 Extract the definitions.** Move `main.c:73-397` into a new
`src/nov_app_state.c`. The block is contiguous apart from one small helper
function embedded in it, which stays in `main.c`. Nothing else changes: same
globals, same linkage, same initialisers. `main.c` drops to roughly 860 lines
and contains setup, the loop, and teardown.

**3.2 Make the app layer a library.** Add a CMake object library (say `novapp`)
holding `nov_app_state.c`, `nov_events.c`, `nov_frame.c`, `nov_session.c`,
`nov_player.c`, `nov_rules_app.c`, and the draw/UI files. `novengine` becomes
`main.c` + `novapp` + `novcore` + SDL2.

**3.3 Prove it with one test.** Add a single app-layer test binary linking
`novapp` + `novcore` + SDL2, asserting something trivial — that
`land_build_hub` produces the expected services for a stellar, say. The point is
not the assertion; it is that an app-layer test binary now exists and links.

After this step the app layer is testable *in principle*, with no design change
and nothing to regress. That is the milestone worth reaching before anything
else.

## Phase 4 — split the frame file

`space_tick` shares a translation unit with `menu_frame`, `map_frame` and
`world_frame`, so a test that wants the simulation drags in every menu and
status global. Split `src/nov_frame.c` (1,794 lines) into:

- `src/nov_frame_sim.c` — `space_tick` and its helpers.
- `src/nov_frame_draw.c` — the three draw functions and `menu_commit_dialogs`.

Pure motion, the same technique as the `8fd5987` / `152ca22` / `0bb4cac`
sequence that produced this layout in the first place. Verify with the same
gates those commits used: tests, plus headless menu / prefs / map / land
screenshots compared byte-for-byte.

While here: `npc_display_frame` (`src/nov_draw.c:309`) has a pure body and is
called from the display pass; it belongs in the sim file or in novcore.

## Phase 5 — the `space_tick` harness

The actual payoff: a headless test that constructs app state, runs simulation
ticks, and asserts on the result. Bugs 1, 2, 5, 6, 7, 9 and 11 from the review
all lived here.

Three seams have to exist first, and each is worth doing anyway:

**5.1 Determinism.** `space_tick` and its callees make ten bare `rand()` calls
plus `jam_roll`, `flet_rnd`, `star_rnd` and `cron_rnd100`. The codebase already
has the right pattern — `nov_asteroid_spawn` takes an `int (*rnd)(int)` and the
tests pass a sequence generator. Thread a random source through the tick the
same way.

**5.2 Output.** Eighteen bare `printf`s in the tick body. This is the
`nov_log()` seam from fix 29, and the tick is the reason to build it: a test
that has to grep stdout is a test nobody maintains.

**5.3 Hidden global reads in callees.** `assign_traffic_destinations` looks pure
from its signature but reads `govts`. Same for `spawn_fleet` (`flets`, `ranks`),
`run_cron_day` (`crons`), `after_hyper_calendar` (`ranks`, `legal`). Phase 2
closes three of these; the rest need the same treatment. Until they are closed,
a harness cannot control what the tick sees no matter how it constructs state.

Then write the tests, aiming squarely at what was broken before: a kill counts
toward the rating across a system change; a blast that catches two ships kills
both; a rescue target is still disabled after a tick; a mission cannot be
accepted twice.

## Phase 6 — context structs (review fix 27)

Only now, with tests underneath. `activate_hub_service` takes about 24
parameters, `enter_landed` 18, `do_hyper_jump` 13, and every caller passes the
same globals anyway.

The precedent is `player_frame` (`src/nov_app.h:81-114`), and it should be
extended — but not copied as-is. Four things about it need fixing first, or a
56-field `space_frame` inherits them:

1. **The isolation claim is false.** The file header of `nov_player.c` says it
   does not see the app globals. It re-declares four by hand at lines 15-18 and
   reads `ranks` through `nov_app.h`, so five bypass the bundle.
2. **Construction is unchecked.** `player_frame pf;` at `nov_frame.c:314` is
   left uninitialised and filled by 32 hand-written assignments. Adding a field
   produces no diagnostic — just a dangling pointer at runtime. Use a designated
   initialiser or a constructor function so a missing field is a compile error,
   because a headless harness will be the second construction site.
3. **Sim and render are interleaved.** Six of the 32 fields exist only for the
   hyperspace-arrival branch. A headless caller passes `ren = NULL` and reaches
   `SDL_DestroyTexture` if a jump completes. Split the bundle, or carry an
   explicit headless flag.
4. **No const discipline.** `world`, `galaxy` and `traffic` are non-const even
   where only read, so the struct says nothing about what may be mutated.

Also worth folding in: the nine pointer-to-scalar fields (`ab_drain`,
`fuel_regen_accum`, `fuel_tenths`, `land_dwell`, `afterburning`,
`fire_primary`, `fire_secondary`, …) are one logical thing — the per-frame
accumulator set — and should be an owned struct a test can zero and assert on.

Sequence the clusters by ease, using the two-file groupings:

- **Menu art (23 globals, all `main.c` + `nov_frame.c`)** into a `menu_assets`
  struct. Only `menu_btn_sp` is also touched by `nov_events.c`, for hit-testing.
- **Display arrays + camera + starfield (12 globals, same two files)** into a
  render-side struct. This cluster is invisible to a headless harness by
  construction.
- **Tick scratch (18 counters)** into one `nov_tick_scratch`.
- **The 17 sim globals** last, into the context the harness already constructs.

## Phase 7 — the `land_screen` dispatch (review fix 28)

Twelve screens, ~110 dispatch sites across five files, and — unlike the `mode`
refactor that is its model — **not a switch anywhere**. Every dispatch point is
an `else if (land_screen == X)` chain, and in the keyboard case the chain is
re-entered once per key case (ESC, UP, DOWN, `v`, `b`/Return, `a`), six separate
times.

The model to follow is the existing keydown front door (`nov_events.c:2764`):
uniform handlers, most-specific-first, `int` return meaning "consumed". It is
already half-applied — `landed_hub_hotkey` is a per-screen handler for
`LAND_HUB` with exactly that contract.

**This phase is the most dangerous of the seven** and should not be started
until Phase 5 gives it a safety net. A mechanical conversion silently breaks
behaviour in at least these ten places:

| # | Hazard |
|---|---|
| H1 | `case SDLK_b: case SDLK_RETURN:` at `nov_events.c:2153` — `b` is re-tested only for `LAND_TRADE`, so `b` also buys outfits and ships, opens a mission offer, and *accepts* a mission. Splitting naively either loses the binding or duplicates it. |
| H2 | `LAND_HUB == 0` collides with the `offer_return` unset sentinel (`nov_events.c:562`, `1020`, `2536`). Renumbering the enum, or adding a `LAND_NONE = 0`, changes where the offer screen returns you. |
| H3 | `landed_hub_hotkey` returns 0 when the service is absent from `hub_ids[]`, deliberately falling through to `case SDLK_DOWN: case SDLK_s:` so `s` scrolls the hub on worlds with no shipyard. A handler that always consumes on `LAND_HUB` kills hub scrolling. |
| H4 | The hub hotkeys switch on the raw `ev.key.keysym.sym`; `game_keydown` switches on `nov_keys_canonical`. Unifying them silently starts applying the player's rebindings to the hub. |
| H5 | Deliberate multi-screen sharing: `MISSIONS‖BAR` scroll one `misn_offer_sel`; `MISSIONS‖HUB‖BAR` share the `a` abort key; `PLAYER‖MAPINFO` share a mouse branch; five bar children share one ESC branch; and the bar is *drawn underneath* its children (`nov_port_ui.c:1922`), so per-screen draw functions lose the backdrop. |
| H6 | Order is load-bearing: the bar desc-well rect test runs before the DITL hits; `nov_port_dlg_hit` iterates items *downwards* so higher items shadow lower; items 8/9/10 deliberately have no in-frame guard; the window-title chain has no HUB/TRADE/OFFER branch and relies on the trailing `else`. |
| H7 | Guards live in the chain conditions (`&& pui.outfit.loaded && count > 0`), so a failed guard means *unhandled*, not *fall through* — with an empty shop the Done button is dead to the mouse. Adding an `else` or `default:` introduces behaviour that never existed. |
| H8 | The no-DLOG fallback path covers only four of the twelve screens. One-draw-function-per-screen must keep the two chains distinct or a data-less build renders differently. |
| H9 | Entry state crosses screens: `offer_return` survives takeoff and is never reset by enter/leave; `escort_sel` is zeroed only on the mouse path in; `gmb` is memset on entry and on mouse-Done but not on ESC; and the whole `misn_offers` buffer is rebuilt by whichever screen was entered last, with no owner. |
| H10 | Five mouse handlers respond by `SDL_PushEvent`-ing a synthetic keydown rather than calling the logic, so they re-dispatch on a later poll against whatever `land_screen` is by then. Converting these to direct calls changes both ordering and re-entry semantics. |

Given that list, the honest recommendation is to do Phase 7 in two stages:
first make the hazards *explicit* — name the shared branches, document the
sentinel, add the missing resets from H9 — as a set of small standalone fixes
with tests. Only then restructure. Several of those H9 items are latent bugs in
their own right and worth fixing whether or not the refactor ever happens.

## What not to do

- **Do not introduce opaque handles or accessor pairs for the sim structs.**
  Direct struct access is what lets the harnesses build fixtures, and that is
  the property this whole plan exists to extend.
- **Do not let SDL into novcore** to make a move easier. The linker-enforced
  seam is the single most valuable architectural property in the repo.
- **Do not restructure before Phase 3.** Every reshaping step should land on
  top of a test that would notice if it went wrong.
- **Do not do Phases 6 and 7 in one pass.** They touch the same files from
  different directions.

## Sequencing and stopping points

Phases 0–3 are low-risk and independently valuable; they end with the app layer
linkable and the rules layer tested. That is a reasonable place to stop if
appetite runs out — it fixes the *coverage* problem without touching the
*design* problem, and coverage is what let the tier-1 bugs hide.

Phases 4–5 are where the real payoff is, and where the effort concentrates.

Phases 6–7 are quality-of-life for future work rather than bug prevention, and
should be judged on whether the codebase is still growing in those areas. If the
port UI is close to feature-complete, Phase 7 may simply not be worth its risk;
the hazard list above is a decent argument for leaving a working state machine
alone and just fixing the latent bugs inside it.
