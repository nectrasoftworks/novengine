# novengine

Portable **C99 + SDL2** reimplementation of the *Escape Velocity Nova* game engine.

Bring your own purchased game data. This project ships **no** Ambrosia assets,
scenario files, art, or music.

## Status

**Campaign-playable.** The mission layer is pinned against ground truth by two
harnesses: `nov-test-walkthrough` (every campaign mission's fields vs the
walkthrough corpus) and `nov-test-campaign` (all 257 story branches replayed
through the bits VM and crön clock). Full assessment:
[docs/playthrough-readiness.md](docs/playthrough-readiness.md).

**Done (high level):** BRGR/`resource.map`, rleD, PE-aligned flight/land/combat,
control-bit VM, crön timed events, flët fleets, full mission lifecycle
(delivery / goto / kill / disable / board / escort / observe / rescue /
chase, On* hooks, time limits, special ships), NPC AI (FOF, flee, hyper
churn, reinforcements), escorts,
boarding/plunder, planetary domination + tribute, police scans & legal records,
ranks (price multiplier, privileges, assist fee), landing clearance
(MinStatus), hyper + galaxy map, PE-chrome port dialogs, main menu + New Pilot,
rebindable keys, ionization/jamming/guided homing, nebulae, NOVP pilot save.

**Open:** jünk commodity names, AvailShipType / DatePostInc fidelity, real
audio playback (silent cue counter today), smoke trails, a few port dialogs
(player info DLOG 2000, gamble card art, escort management).

Full breakdown, PE anchors, and sprint order: **[docs/TASKS.md](docs/TASKS.md)**.  
Physics scorecard: [docs/re/engine-vs-ghidra.md](docs/re/engine-vs-ghidra.md).  
Walkthrough RE corpus (mission graph, bit index): [walkthrough/README.md](walkthrough/README.md).

## Requirements

- C99 compiler (clang or gcc)
- CMake ≥ 3.16
- SDL2 development libraries

macOS (Homebrew):

```sh
brew install cmake sdl2
```

Debian/Ubuntu:

```sh
sudo apt install build-essential cmake libsdl2-dev
```

Fedora:

```sh
sudo dnf install cmake gcc SDL2-devel
```

## Build

```sh
cmake -S . -B build
cmake --build build
```

Convenience targets: `make game` builds only `novengine`; `make world` builds
everything including the ~54 `nov-test-*` binaries (`./scripts/run_tests.sh`
runs them all).

Binaries land in `build/`:

| Binary              | Purpose                                        |
|---------------------|------------------------------------------------|
| `nov-list`          | Dump resources from a `.rez` or game folder    |
| `novengine`         | The engine (loads data, opens an SDL window)   |
| `nov-export-sprite` | Export a sprite frame to PPM                   |
| `nov-test-*`        | Self-checking test harnesses (no window)       |

## Game data

Point the tools at a Windows EV Nova install (Community Edition is fine):

```
EV Nova/
  EV Nova.exe          (not used by novengine)
  Nova.rez
  Nova Files/          *.rez scenario + art + sound
  Nova Plug-ins/       optional plugins
  Pilots/              saves (future)
```

**Do not commit these files.** `.gitignore` already excludes them.

### List resources

```sh
# Single archive
./build/nov-list "EV Nova/Nova Files/Nova Data 1.rez"

# Whole folder (all .rez, plugins override base)
./build/nov-list "EV Nova"

# Filter by Mac type (ASCII form of the fourcc)
./build/nov-list "EV Nova" --type shïp
./build/nov-list "EV Nova" --type ship   # diacritics optional for known types
```

### Fly a ship

```sh
./build/novengine "EV Nova"
./build/novengine "EV Nova" --ship 133 --system 130   # Starbridge in Sol
```

Flight controls are **rebindable** via the Key Settings dialog on the main
menu; the defaults below are what a fresh keymap gives you.

| Key | Action |
|-----|--------|
| ← → / A D | Turn |
| ↑ / W | Thrust forward |
| ↓ / S | Come about (face against velocity) then burn to brake |
| Space | Fire primary (hits NPCs: energy→shields, then mass→armor) |
| X / Shift | Fire secondary |
| Tab | Afterburner (fuel drain per PE formula) |
| Y | Hail nearest ship (assist / bribe per gövt) |
| L | Land when green box shows; leave planet from hub |
| Enter | Land / confirm port action (buy, accept mission, …) |
| Esc | Back one UI level (offer→board→hub→space) / close map |
| H | Hyperspace: linked destinations (↑↓, J/Enter jump) |
| J | Jump to committed map destination |
| M | Full galaxy map (Tab links/all; J jump if linked) |
| , . | Cycle hyper destinations |
| [ ] | Zoom |
| B / V | Space: board crippled ship; landed: buy/sell |
| A | Abort active mission (landed) |
| F5 / F9 | Save / load pilot (`Pilots/novslot0.npil`) |
| Q | Quit (or leave landed) |

Debug-only (need `NOV_DEBUG=1`): `R` teleport to first stellar + refill
vitals; `,` / `.` in space cycle the player's ship class (resets the pilot).

**Mouse:** left-click port DITL buttons (spaceport services, shops, bar 2×2).

**Landed hub:** Outfitter, Shipyard, Bar (Hire/Gamble/Holovid/Done), Mission BBS, Trade, Leave.

NPCs aim and shoot back. Status strip (right): shields/armor/fuel/radar/nav. Die → boom + respawn. Land refuels. Hyper costs **100 fuel**/jump.

### Smoke test (no window interaction)

```sh
./scripts/smoke.sh "EV Nova"
```

Loads data with `SDL_VIDEODRIVER=dummy`, prints resource/port UI status, exits.

### Export a sprite frame

```sh
./build/nov-export-sprite "EV Nova" --id 1010 --frame 0 --out ship.ppm
```

## Legal

- Engine code: yours / open source (see `LICENSE`).
- *Escape Velocity Nova* data, names, and assets: copyright Ambrosia Software /
  ATMOS / rights holders. You must own a legitimate copy to use them.
- Reverse engineering is used only to understand file formats and behaviour so a
  clean portable engine can load original data. Decompiled proprietary code is
  not redistributed.

## Layout

```
include/     public engine headers (novcore API)
src/         novcore engine (nov_*.c incl. the traffic trio:
             nov_traffic / _ai / _hits) + the novengine app layer:
             main.c (setup + the mode state machine's loop),
             nov_app.h / nov_app_state.h (app-internal contract),
             nov_events.c (per-mode input), nov_frame.c (per-mode
             tick/draw), nov_player.c (UpdatePlayer), nov_draw.c,
             nov_mapui.c, nov_dlgui.c, nov_rules.c, nov_session.c,
             nov_port_ui.c, nov_status.c, nov_font.c
scripts/     smoke.sh, run_tests.sh, shot.sh
tools/       developer CLIs, nov-test-* harnesses, Ghidra exports
docs/        TASKS.md, format notes, RE notes / decomp
walkthrough/ EVN walkthrough RE corpus (mission graph, bit index)
```

## Credits

Resource formats documented by Matt Burch (*Nova Bible*), EVNEW, BurgerLib
(BRGR, MIT — Rebecca Ann Heineman), ResForge, and the EV community.
