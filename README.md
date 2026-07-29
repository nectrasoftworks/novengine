# novengine

Portable **C99 + SDL2** reimplementation of the *Escape Velocity Nova* game engine.

Bring your own purchased game data. This project ships **no** Ambrosia assets,
scenario files, art, or music.

## Status

Playable flight + PE-shaped port chrome. **Not** campaign-complete yet.

**Done (high level):** BRGR/`resource.map`, rleD, PE-aligned flight/land, combat hits, basic traffic AI, hyper + galaxy map, port dialogs (trade/outfit/shipyard/missions/bar 2×2), delivery-style missions, mission token expand.

**Open:** control-bit VM, rich mission goals, real NPC AI states, escorts/fleet, boarding, outfit→flight loadout, pilot save, sound, deeper UI (DLOG 2000, etc.).

Full breakdown, PE anchors, and sprint order: **[docs/TASKS.md](docs/TASKS.md)**.  
Physics scorecard: [docs/re/engine-vs-ghidra.md](docs/re/engine-vs-ghidra.md).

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

Binaries land in `build/`:

| Binary       | Purpose                                      |
|--------------|----------------------------------------------|
| `nov-list`   | Dump resources from a `.rez` or game folder  |
| `novengine`  | Engine shell (loads data, opens an SDL window) |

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

| Key | Action |
|-----|--------|
| ← → / A D | Turn |
| ↑ / W | Thrust forward |
| ↓ / S | Come about (face against velocity) then burn to brake |
| Space | Fire primary (hits NPCs: energy→shields, then mass→armor) |
| X / Shift | Fire secondary |
| L | Land when green box shows; leave planet from hub |
| Enter | Land / confirm port action (buy, accept mission, …) |
| Esc | Back one UI level (offer→board→hub→space) / close map |
| H | Hyperspace: linked destinations (↑↓, J/Enter jump) |
| M | Full galaxy map (Tab links/all; J jump if linked) |
| R | Reset near first stellar (+ full shields/armor/fuel) |
| , . | Previous / next ship (or cycle hyper destinations) |
| [ ] | Zoom |
| B / V | Space: board crippled ship; landed: buy/sell |
| A | Abort active mission (landed) |
| F5 / F9 | Save / load pilot (`Pilots/novslot0.npil`) |
| Q | Quit (or leave landed) |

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
include/     public headers (nov_port_ui.h, nov_status.h, …)
src/         engine core + novengine app (main, port UI, status, font)
scripts/     smoke.sh and helpers
tools/       developer CLIs + Ghidra export scripts
docs/        TASKS.md, format notes, RE notes / decomp
```

## Credits

Resource formats documented by Matt Burch (*Nova Bible*), EVNEW, BurgerLib
(BRGR, MIT — Rebecca Ann Heineman), ResForge, and the EV community.
