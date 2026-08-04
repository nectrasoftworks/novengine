# Game loop and modes

## Entry

`main` in `src/main.c`:

1. Parses arguments.
2. Initialises core structures (`store`, `world`, `combat`, `traffic`, …).
3. Loads the game directory.
4. Sets up SDL window and renderer (app layer).
5. Enters the loop until `running` is false.

PE note: the PE game loop is annotated as `FUN_00417600` [GameLoop].
Boot work (resources, prefs, art) runs before that loop in the PE.
This port keeps boot and loop in `main` for a single process entry.

## Loop shape

Each iteration:

1. **Poll events** — `app_on_*` handlers in `nov_events.c`.
2. **Tick simulation** — mode-dependent; space uses `space_tick`.
3. **Draw exactly one mode frame** — menu, map, or world/landed UI.
4. **Present** — SDL present, optional FPS report.

Do not draw two modes in one frame.
Modal overlays (prefs, trade quantity, map find) sit on top of a base mode.

## Modes

| Symbol | Value | Player sees |
|--------|-------|-------------|
| `MODE_SPACE` | 0 | Flight |
| `MODE_LANDED` | 1 | Spaceport |
| *(retired)* | 2 | Unused (old hyperspace screen) |
| `MODE_MAP` | 3 | Galaxy map |
| `MODE_MENU` | 4 | Main menu |

### MODE_MENU

Actions include new pilot, open pilot, prefs, about, quit.
Overlays use `MENU_OVL_*` in `nov_app_state.h` so modal IDs do not collide.

### MODE_SPACE

Simulation order (conceptually, PE-aligned where annotated):

1. Read held keys through the key map.
2. Update player: thrust, turn, afterburner, fire intents (`nov_player`).
3. Advance physics bodies.
4. Tick weapons, shots, beams, point defence.
5. Tick NPCs / AI / traffic hits.
6. Tick asteroids, stellar weapons, domination state as wired.
7. Hyperspace countdown / jump commit when charged.
8. Land dwell: hold slow inside landing radius to dock.
9. Mission and cron day-side effects when day advances.
10. Fill `g_disp` for drawing.

### MODE_MAP

Map is the **destination picker**.
There is no separate hyperspace theatre mode in the PE or in this port.
Jump commits from map / key bindings return you to space with jump state.

### MODE_LANDED

Hub menu selects services: outfit, shipyard, trade, missions, bar, and
others the stellar flags allow.
Core modules apply credit charges and inventory changes.
UI must not mutate state when the core returns failure (insufficient
credits, full cargo, invalid selection).

## Player frame bundle

`player_frame` packages what the player update needs:

- Bodies and combat slots
- Key map and keyboard state
- Accumulators (fire intents, afterburner drain, land dwell)
- Optional render pointers (textures for arrival effects)

Headless tests can pass a zeroed render half and still exercise physics.

## Display pass

`display_pass` (`g_disp`) stores:

- Camera position
- Screen placement for stellars, ships, asteroids, stars
- Target bracket flash offsets

Simulation writes it.
Draw code only reads it.
That keeps “where is it?” separate from “paint pixels”.

## Messages

| Channel | Audience |
|---------|----------|
| `nov_message_post` / `g_msg_text` | Player on-screen line |
| `nov_log` / stdout | Developer diagnostics |

Do not put debug noise on the player message line.

## Default controls (summary)

Held: thrust, reverse, left, right, fire, secondary, afterburner.

Press: land, map, hail, board, target cycle, destination cycle, jump,
jettison, escape pod, and others bound in `nov_keys`.

Defaults follow PE key dialog recovery (arrows, space, ctrl, Z, …).
Players can rebind in prefs when that dialog path is available.

Full action enum: `include/nov_keys.h`.

## Landing

Landing uses an axis-aligned box around the stellar.
Radius scales with sprite width × 1.75 when art exists
(see comments in `nov_world.h` for PE fallbacks).

The player must stay slow inside the box for a dwell time before dock.
Approach messages fire when near the stellar.

## Hyperspace

Fuel costs and destination selection follow system hyperlinks.
`nov_hyper` and the player update own the countdown and commit.
Arrival reloads the destination system into `nov_world` and refreshes
traffic / nebula art as session code wires it.

## Profiling

`nov_profile` provides named slots around expensive work.
Use it to measure, not to change gameplay.

## Related PE anchors (examples)

| Area | Typical PE note in tree |
|------|-------------------------|
| Game loop | `FUN_00417600` |
| Update player | `FUN_0044aa70` |
| Main menu | `FUN_00486ed0` |
| Try land / dock | `FUN_00457580` |

Search `src/` for `PE:` for the living list.
