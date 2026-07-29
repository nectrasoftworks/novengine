# novengine

Portable **C99 + SDL2** reimplementation of the *Escape Velocity Nova* game engine.

Bring your own purchased game data. This project ships **no** Ambrosia assets,
scenario files, art, or music.

## Status

Early foundation:

- [x] BRGR (Burger) `.rez` container (old format used by WinNova)
- [x] Embedded `resource.map` (Mac type + ID + name → blob index)
- [x] Aggregate multi-file store with plug-in override rules (later files win)
- [x] Sprite decode (rleD / rle8)
- [x] Space flight sandbox (thrust / turn / wrap, ship stats from data)
- [x] Systems + stellars (default Sol) + land / lift-off stub
- [x] Real planet/station sprites (spob Type → spin 1000+N → rleD)
- [x] Stock weapons (primary Space, secondary X/Shift) + projectiles
- [x] Hits / shields→armor damage / boom FX
- [x] System traffic (AI ships from dude tables)
- [x] NPC return fire (aim, shoot, player S/A + respawn)
- [x] Nebula backgrounds (PICT) + engine glows (shän)
- [x] Hyperspace along sÿst hyperlinks (fuel, mini-map)
- [x] Landed port: outfit shop, shipyard, bar + dësc / landscape
- [x] Full galaxy map (M): all systems, nebulae, visited, jump links
- [x] Missions (board at port): accept delivery-style jobs, pay on return
- [ ] Control bits / full mission goals (bounty ships, escort AI) / weapon outfit mounts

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
| L / Enter | Land when green box shows / lift off when landed |
| H | Hyperspace: linked destinations only (↑↓ select, J/Enter jump) |
| M | Full galaxy map (404 systems + nebulae; Tab links/all; J jump) |
| R | Reset near first stellar (+ full shields/armor/fuel) |
| , . | Previous / next ship (or cycle hyper destinations) |
| [ ] | Zoom |
| Q / Esc | Quit / close hyper / lift off |

NPCs spawn around you, **aim and shoot back**. Title bar shows
**shields/armor/fuel**, **kills**. Die → boom + auto-respawn. **Land** refuels.
Hyper costs **100 fuel** per jump (Starbridge starts with 500).

Window title shows nearest stellar and `[L land]` when in range and slow enough.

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
include/     public headers
src/         engine + core libraries
tools/       developer CLIs
docs/        format notes, RE notes
```

## Credits

Resource formats documented by Matt Burch (*Nova Bible*), EVNEW, BurgerLib
(BRGR, MIT — Rebecca Ann Heineman), ResForge, and the EV community.
