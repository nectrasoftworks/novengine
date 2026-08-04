# Build and run

## Prerequisites

Install these packages (names vary by distribution):

- `cmake` (≥ 3.16)
- `gcc` or `clang` with C99
- `libsdl2-dev` (or equivalent)
- Optional: `libsdl2-ttf-dev`
- Optional for annotation tools: `ctags` (universal-ctags)

Example on Debian/Ubuntu-style systems:

```bash
sudo apt install build-essential cmake libsdl2-dev libsdl2-ttf-dev
```

## Configure and build

Use an out-of-tree directory. Prefer `build/`.

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

Default build type is `RelWithDebInfo` if you do not set one.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

Warnings for GCC/Clang include: `-Wall -Wextra -Wpedantic -Wshadow
-Wconversion`. Fix new warnings. Do not weaken flags to hide them.

### SDL2_ttf

| Condition | Result |
|-----------|--------|
| SDL2_ttf found | Text can use Geneva / Charcoal from the game tree |
| Not found | Built-in 5×7 font; build and tests still work |

CMake prints which path it took.

## Targets

| CMake target | Description |
|--------------|-------------|
| `novcore` | Static library: game rules and parsers |
| `novapp` | Static library: SDL app layer |
| `novengine` | Playable binary |
| `game` | Alias that depends on `novengine` |
| `world` | All targets (engine + tools + tests) |
| `nov-list` | Resource listing tool |
| `nov-export-sprite` | Sprite export tool |
| `nov-test-*` | Unit / integration harnesses |

```bash
cmake --build build --target game
cmake --build build --target world
```

Install (optional):

```bash
cmake --install build --prefix /path/you/choose
```

Installs `novengine`, `nov-list`, and `nov-export-sprite` under `bin/`.

## Game data

You need a legal EV Nova installation. Typical layout:

```
EV Nova/
  Nova.rez                 # optional top-level archive
  Nova Files/              # many .rez data files
  Nova Plug-ins/           # optional overrides
  Geneva.ttf, Charcoal.ttf # fonts for SDL2_ttf path
  Documentation/           # original docs (not used by the engine)
```

The repository `.gitignore` excludes purchased game data.
Do not commit `.rez`, pilots from the commercial game, or the PE.

### Load order

`nov_store_load_game_dir` loads:

1. `<root>/Nova.rez` if present.
2. All `.rez` files under `<root>/Nova Files/` (alphabetical).
3. Plug-ins under `Nova Plug-ins/` or `Plug-ins/` (alphabetical).

A later resource with the same `(type, id)` **replaces** an earlier one.
That matches plug-in override semantics.

## Run the engine

```bash
./build/novengine "/path/to/EV Nova"
```

If you omit the path, the code may look for a default root only when
wired that way in `main.c`; always pass an explicit path in scripts.

### Arguments

| Argument | Meaning |
|----------|---------|
| `game-dir` | Directory that holds Nova data |
| `--ship ID` / `-s ID` | Override starting ship resource ID |
| `--system ID` | Starting system resource ID (default 130) |
| `-h` / `--help` | Print usage and default controls |

### Environment

| Variable | Effect |
|----------|--------|
| `NOV_DEBUG` | If set, enable debug key logging |
| `SDL_VIDEODRIVER=dummy` | Headless video (smoke tests) |
| `SDL_AUDIODRIVER=dummy` | Headless audio |

## CLI tools

### nov-list

List catalog entries from a game root or archive (see tool source for
exact flags). Typical use: inspect which `(type, id)` pairs load.

```bash
./build/nov-list "/path/to/EV Nova"
```

### nov-export-sprite

Decode and write sprite frames from rle resources (see tool help).

```bash
./build/nov-export-sprite --help
```

## Scripts

| Script | Role |
|--------|------|
| `scripts/run_tests.sh` | Build (unless `--no-build`) and run every `nov-test-*` |
| `scripts/smoke.sh` | Short headless launch against real game data |
| `scripts/shot.sh` | Screenshot / capture helper (local tooling) |

Smoke example:

```bash
./scripts/smoke.sh "/path/to/EV Nova"
```

Smoke builds `build/novengine` if needed, sets dummy SDL drivers, and
runs the binary under a short timeout.

## Root Makefile note

A generated `Makefile` may appear at the repository root after an
in-tree configure. **Do not rely on it.** Always configure with
`cmake -S . -B build`. Root build artefacts are gitignored.

## Hygiene

Do not commit:

- `build/`, `cmake-build-*/`
- `CMakeCache.txt`, root `CMakeFiles/`
- `novengine`, `nov-test-*` binaries
- `*.rez`, commercial pilots, `EV Nova/`

Keep the tree clean for other developers.
