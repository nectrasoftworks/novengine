# Reverse engineering work

## Goal

Recover **observable** EV Nova behaviour from the PE and from data.
Implement it in clean C99.
Prove it with tests.

Do not copy original source.
Do not commit the PE, Ghidra project dumps of proprietary code, or game
assets unless redistribution is clearly allowed (it usually is not).

## Evidence order

Use this order when behaviour is unclear:

1. Observed executable behaviour
2. Disassembly or decompilation
3. Shipped resource data
4. Inference (mark it as inference)

If two sources disagree, record the contradiction.
Do not pick the convenient answer without a note.

## PE anchors

Every function definition in `src/*.c` must have **exactly one** of:

- A `PE:` line in the comment block **immediately above** the definition, or
- A `TODO(RE):` line that explains why no PE link exists yet

### Classification words

| Word | Meaning |
|------|---------|
| `match` | Behaviour matches the PE function as claimed |
| `close` | Matches with a stated deviation |
| `subset` | Implements part of the PE function; omitted part is identified |
| `none` | Engine plumbing with no PE counterpart (SDL glue, helpers) |

Examples of shape:

```c
/*
 * Land if the player is slow enough in the stellar box.
 *
 * PE: FUN_00457580 [TryLandOrDock] — close; dwell time uses seconds
 * at 30 Hz rather than the PE's longer raw timer units.
 */
int nov_try_land(...);
```

```c
/*
 * Convert SDL scancodes for the held-key path.
 *
 * PE: none — SDL glue.
 */
static int held(...);
```

### Rules

1. An address must not be both implemented and listed as unfinished
   without an explicit status (`DEFERRED` vs shipped code).
2. Use `subset` only when the missing work is named nearby.
3. Do not remove a deferred item until the path is implemented,
   integrated, **and** tested.
4. Decompiler names are not authority. Prefer addresses and behaviour.

### Tools

| Tool | Role |
|------|------|
| `tools/check_annotations.py` | Fail if a function lacks a PE / TODO(RE) anchor |
| `tools/pe_census.py` | Count match/close/subset/none across `src/` |
| `tools/ghidra/*` | Export helpers, unimplemented stubs generator |
| Ghidra MCP (`.mcp.json`) | Live decompile against a local server |

Run:

```bash
python3 tools/check_annotations.py
python3 tools/pe_census.py --list
```

These need `ctags` on `PATH`.

## Ghidra practice

When behaviour is uncertain:

1. Decompile the PE function.
2. Inspect callers, callees, and globals.
3. Check branch targets and assembly if decompilation is poor.
4. Record the address and the claim in the C comment.
5. Prefer existing SDL/libc abstractions over re-creating Toolbox or
   SpriteWorld plumbing.

The skill and MCP setup for this environment live outside the game tree;
see project agent config if present.

## NOT_PORTED vs DEFERRED

| Tag | Use |
|-----|-----|
| `NOT_PORTED` | Platform/runtime the engine replaces on purpose (Win32, SpriteWorld, …) |
| `DEFERRED` | Understood gameplay still unfinished |

Do not label missing gameplay as `NOT_PORTED`.
Do not label intentional SDL replacements as unfinished gameplay.

## Implementation manifest

Older trees kept large RE bibles under `docs/re/`.
Those files were removed because they went stale.

The living manifest is:

1. Source annotations (`PE:` lines)
2. Header comments on layouts and constants
3. Tests that encode expected behaviour
4. `nov_unimplemented` stubs only where a deliberate hole remains

If you add a new tracking file, define who updates it and a check that
fails when it drifts.

## Walkthrough corpus

`walkthrough/` holds a mission and control-bit graph derived from public
walkthrough material and resource ids.

Use it to:

- Trace story edges by ResID
- Cross-check AvailBits / On* hooks against `nov_misn` and `nov_bits`
- Build campaign conformance data (`walkthrough/data/`)

See [walkthrough/README.md](../walkthrough/README.md).

## Fidelity claims

Never claim exact PE compatibility from one happy path.
Test boundaries: zero, max, negative ids, full tables, insufficient
credits, malformed resources.

When you fix a mismatch:

1. Capture the PE observation in a comment or test name.
2. Add the smallest regression test that fails without the fix.
3. Keep intentional deviations documented on the `PE:` line.

## Clean-room boundaries

Forbidden:

- Pasting original source or leaked code
- Committing copyrighted resources, screenshots of protected art as
  fixtures without rights, or PE fragments

Allowed:

- Behavioural reimplementation from observation
- Synthetic test resources with minimal structure
- Public documentation and your own notes

## Handoff when you finish RE-linked work

Report:

1. What behaviour changed
2. Which production entry points call it
3. Save-format impact
4. Tests added and commands run
5. Remaining approximations or deferred items
6. Unrelated dirty files you left alone
