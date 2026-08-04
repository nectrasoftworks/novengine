# Documentation index

This folder holds project documentation for **novengine**.

All documents use **ASD-STE100 Simplified Technical English**: short
sentences, active voice, and plain words.

## Start

1. Read the root [README.md](../README.md) for a short overview.
2. Read [ARCHITECTURE.md](ARCHITECTURE.md) to learn the layers.
3. Read [DEVELOPMENT.md](DEVELOPMENT.md) before you change code.
4. Read [AGENTS.md](../AGENTS.md) for the full work rules.

## Documents

| File | Subject |
|------|---------|
| [ARCHITECTURE.md](ARCHITECTURE.md) | Libraries, modes, data flow |
| [BUILD-AND-RUN.md](BUILD-AND-RUN.md) | CMake, run, CLI tools, scripts |
| [MODULES.md](MODULES.md) | Every public module and its role |
| [RESOURCES.md](RESOURCES.md) | Archives, types, load order |
| [GAME-LOOP.md](GAME-LOOP.md) | Boot, modes, frame, input |
| [SAVE-FORMAT.md](SAVE-FORMAT.md) | Pilot save (NOVP) versions |
| [RE-WORK.md](RE-WORK.md) | Reverse engineering practice |
| [TESTING.md](TESTING.md) | Tests and harnesses |
| [DEVELOPMENT.md](DEVELOPMENT.md) | Safe change process |

## Related trees

| Path | Subject |
|------|---------|
| [walkthrough/](../walkthrough/) | Mission graph and control bits |
| [tools/](../tools/) | Tests and RE scripts |
| [tools/ghidra/](../tools/ghidra/) | Ghidra export helpers |

## Where behaviour lives

| Question | Look here |
|----------|-----------|
| Public API for a subsystem | `include/nov_*.h` |
| Implementation | `src/nov_*.c` |
| App-only state and draw | `src/nov_app.h`, `src/nov_app_state.h` |
| PE address claim | Comment with `PE:` above the function |
| Contributor rules | `AGENTS.md` |

## Note on removed docs

Older reverse-engineering notes under `docs/re/` were removed because
they went stale. The living record of PE fidelity is:

1. The `PE:` line on each function in source.
2. Comments in headers that state layouts and evidence.
3. Tests that lock observed behaviour.

Do not restore large narrative RE dumps without a clear owner and a
process that keeps them current.
