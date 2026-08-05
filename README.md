# novengine

**novengine** is a clean-room engine for *Escape Velocity Nova* (EV Nova).

The engine reads the same `.rez` game data as the original Windows PE.
It uses SDL2 for video, input, and sound.
It does not use original source code.

This project aims for **observable gameplay behaviour** that matches the
original PE where that behaviour is known and verified.

License: MIT (see [LICENSE](LICENSE)).

## AI Notes

This is a mostly AI driven project. We do not care about ethics in 
software development or anything silly like that. It's a tool. Use
it, or don't, your choice. You are responsible for your code
even if an AI produced it. 

## Known broken things.
- Mission chains continuing (they start fine)
- nov-test-census / nov-test-pe-map: their `docs/re/*.tsv` inputs were
  deleted in the docrework commit

---

## What this repository holds

| Path | Purpose |
|------|---------|
| `include/` | Public headers for the core library (`novcore`) |
| `src/` | Core library, app layer, and `main.c` |
| `tools/` | Test binaries, list/export utilities, RE helpers |
| `scripts/` | Build, test, and smoke scripts |
| `walkthrough/` | Mission and control-bit graph for campaign work |
| `docs/` | Project documentation (this tree) |
| `AGENTS.md` | Rules for contributors and agents that change code |

Game data is **not** committed. Put a legal EV Nova install beside the
tree (often `EV Nova/`) or pass its path on the command line.

---

## Requirements

You need:

1. A C99 compiler (GCC or Clang).
2. CMake 3.16 or newer.
3. SDL2 development libraries.
4. Optional: SDL2_ttf (for Geneva / Charcoal text; else a built-in 5×7 font).
5. Optional: a legal EV Nova install with `Nova.rez` / `Nova Files/`.

---

## Build

Always use an **out-of-tree** build directory.

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

Useful targets:

| Target | Result |
|--------|--------|
| `novengine` | Main game binary |
| `game` | Same as `novengine` |
| `world` | Engine plus all tools and tests |
| `nov-list` | List resources in a `.rez` or game root |
| `nov-export-sprite` | Export an rle sprite |

Example:

```bash
cmake --build build --target novengine
cmake --build build --target world
```

Do not commit `build/`, `CMakeCache.txt`, object files, or generated
Makefiles at the repository root.

More detail: [docs/BUILD-AND-RUN.md](docs/BUILD-AND-RUN.md).

---

## Run

```bash
./build/novengine "/path/to/EV Nova"
```

Optional arguments:

| Argument | Effect |
|----------|--------|
| `--ship ID` or `-s ID` | Start in ship resource ID |
| `--system ID` | Start in system resource ID (default 130 = Sol) |
| `-h` / `--help` | Show controls and usage |

Default keys (rebindable in prefs):

| Key | Action |
|-----|--------|
| Arrows | Turn and thrust (down = reverse / brake) |
| Z | Afterburner |
| Space | Fire primary |
| Left Ctrl | Fire secondary |
| `` ` `` / R / N | Target next / nearest / clear |
| `\` | Cycle hyperspace destination |
| L | Land / lift off |
| H or M | Star map |
| Landed: ↑↓ | Menu |
| Enter | Open / buy |
| V | Sell |
| Esc | Back / close map / lift off |
| Q | Quit |

Set `NOV_DEBUG=1` to enable extra key diagnostics.

Smoke load (no interactive play):

```bash
./scripts/smoke.sh "/path/to/EV Nova"
```

---

## Test

Build all test binaries, then run them:

```bash
cmake --build build --target world
./scripts/run_tests.sh --no-build   # if binaries are already in cwd
# or, from a build tree that holds the binaries:
( cd build && ../scripts/run_tests.sh --no-build )
```

Tests are self-contained. They must not need a real EV Nova install.
They use synthetic resource fixtures.

A test run that finds **zero** test binaries fails.
A run with no presentation test (`nov-test-render`) also fails.

More detail: [docs/TESTING.md](docs/TESTING.md).

---

## Architecture (short)

Three layers:

1. **`novcore`** — parse resources, run game rules, no SDL window required
   for most modules.
2. **`novapp`** — SDL session, events, draw, player frame, port UI.
3. **`novengine`** — `main.c`: boot, game loop, present.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

---

## Documentation map

Start here: [docs/INDEX.md](docs/INDEX.md).

| Document | Contents |
|----------|----------|
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Layers, data flow, modes |
| [docs/BUILD-AND-RUN.md](docs/BUILD-AND-RUN.md) | Build, run, tools |
| [docs/MODULES.md](docs/MODULES.md) | Module index by subsystem |
| [docs/RESOURCES.md](docs/RESOURCES.md) | `.rez`, resource types, store |
| [docs/GAME-LOOP.md](docs/GAME-LOOP.md) | Modes, frame order, controls |
| [docs/SAVE-FORMAT.md](docs/SAVE-FORMAT.md) | Clean-room pilot save (NOVP) |
| [docs/RE-WORK.md](docs/RE-WORK.md) | PE anchors, Ghidra, fidelity |
| [docs/TESTING.md](docs/TESTING.md) | Test layout and rules |
| [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md) | How to change code safely |
| [AGENTS.md](AGENTS.md) | Full contributor rules |
| [walkthrough/README.md](walkthrough/README.md) | Campaign / bit graph |

---

## Clean-room rules (short)

1. Do not copy original source code.
2. Do not commit copyrighted game data or executables.
3. Prefer evidence in this order: PE behaviour, disassembly, shipped
   resource data, then inference.
4. Mark PE fidelity with `match`, `close`, `subset`, or `none` on each
   function. See [docs/RE-WORK.md](docs/RE-WORK.md).

---

## Status

This is an active reimplementation.

Many systems are integrated and tested.
Some PE behaviour is still incomplete or approximate.
Check PE annotations in `src/` and `include/` for the current claim on
each function.
