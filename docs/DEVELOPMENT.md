# Development guide

## Read first

1. [AGENTS.md](../AGENTS.md) — full working rules
2. [ARCHITECTURE.md](ARCHITECTURE.md) — layers and data flow
3. [RE-WORK.md](RE-WORK.md) — PE anchors and clean-room limits
4. [TESTING.md](TESTING.md) — how to prove changes

This page is a short process. The files above win on detail.

## Before you change code

1. Run `git status`. Do not disturb unrelated work.
2. Search for an existing implementation and PE annotations.
3. List callers, state owners, UI entry points, and save fields.
4. Open related headers and tests together.

## Implementation checklist

Use this list for each behaviour you port or fix:

| Step | Done when |
|------|-----------|
| Load | Resources parse with length checks |
| State | Structures init, copy, and reset correctly |
| Caller | Production code invokes the path |
| Mutate | Success changes state; failure does not half-apply |
| Feedback | Player sees result (or intentional silence) |
| Save | Persistent fields round-trip if needed |
| Cleanup | Free / clear on leave system or quit |
| Test | Self-contained positive and negative tests |
| Annotate | `PE:` or `TODO(RE):` on new functions |
| Build | Clean out-of-tree build, no new warnings |

A helper without this path is scaffolding, not a finished port.

## Coding standards

- Language: **C99** (no GNU extensions required).
- Warnings: keep the project flags; fix what you introduce.
- Validate pointers, indexes, counts, IDs, and arithmetic bounds.
- Prefer gameplay logic outside pure draw and dialog code.
- Include the standard header that declares every function you use.
- Mark approximations in comments; do not present stubs as complete.

## Save and structure changes

When you add a field to pilot or mission state:

1. Update `NOV_SAVE_VERSION` if on-disk format grows.
2. Update writer, reader, and defaults for old versions.
3. Extend pack helpers if the field is sparse.
4. Add round-trip tests.
5. Note the change in [SAVE-FORMAT.md](SAVE-FORMAT.md).

When you extend a runtime struct:

1. Audit init, copy, serialize, and reset paths.
2. Search for `sizeof` and raw byte copies of that type.

## Layers

| Put it here | If |
|-------------|----|
| `novcore` + `include/` | Rules and parsers with no SDL window need |
| `novapp` | Events, textures, session, port UI, fonts |
| `main.c` | Only boot and top-level loop dispatch |

Do not include `nov_app.h` from `novcore`.

## Generated files

Some files are generated (for example unimplemented stubs).

1. Edit the generator or its source data.
2. Regenerate.
3. Do not hand-edit generated output.
4. Run generator consistency checks.

## Annotation check

After PE-linked edits:

```bash
python3 tools/check_annotations.py
python3 tools/pe_census.py
```

## Preferred work flow

```text
explore → decompile if needed → implement → wire caller → test →
annotate → full suite → handoff notes
```

For uncertain PE behaviour, use Ghidra tooling before you guess.
See [RE-WORK.md](RE-WORK.md).

## What not to do

1. Do not commit game data, PE binaries, or build trees.
2. Do not weaken warning flags to silence issues.
3. Do not skip the only test for new behaviour.
4. Do not claim exact PE match from one happy path.
5. Do not leave silent no-ops that look like full features.

## Handoff report (template)

Copy and fill:

```text
Behaviour changed:
Production entry points:
Save / compatibility impact:
Tests added:
Commands run:
Approximations / deferred:
Unrelated local changes left untouched:
```

## Style for documentation

Project docs use **ASD-STE100 Simplified Technical English**:

- Short sentences
- Active voice
- One instruction per sentence where you give steps
- Plain words; avoid filler

Keep module comments in the same spirit when you can.
API headers may keep precise technical nouns (resource type names, PE
addresses) because those are identifiers.
