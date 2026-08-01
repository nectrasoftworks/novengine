# Annotating functions with their PE counterpart

Every function in `src/` and `include/` should say what it corresponds to
in the original executable, so a reader can tell at a glance whether they
are looking at a port, an approximation, or something the engine invented.

## The convention

A function's comment block ends with exactly one `PE:` line.

```c
/*
 * Whatever the function does, in the usual prose.
 *
 * PE: FUN_00462db0 — match.
 */
```

`PE:` takes one of four forms.

| Form | Means |
|------|-------|
| `PE: FUN_00xxxxxx [Name] — match.` | ported; behaviour believed identical |
| `PE: FUN_00xxxxxx [Name] — close, <what differs>.` | same job, known divergence |
| `PE: FUN_00xxxxxx [Name] — subset, <what is missing>.` | partial port |
| `PE: none — <why>.` | no counterpart: engine plumbing, SDL, test seam |

Where the counterpart is a Bible rule rather than a located function, cite
the Bible instead: `PE: Bible <field/section> — match.`

## TODOs

When the counterpart is not known, say so in the form that a grep will
find, and say what would settle it:

```c
 * TODO(RE): find the PE function behind this. Likely near FUN_00457580
 * (TryLandOrDock) — the land path is the only caller.
```

`TODO(RE):` means *a PE fact is missing*. Use `TODO:` on its own for
ordinary engine work with no reversing in it.

## The rule that matters

**Never write an address you have not verified.** A plausible-looking
`FUN_004xxxxx` in a comment is worse than no annotation: it reads as
established fact and nothing compiles it.

Sources that count as verification:

- `docs/re/functions-census.tsv` — every function entry in the binary
- an existing annotation elsewhere in the tree, or a `docs/re/*.md` doc
- the live binary through `tools/ghidra/mcp_client.py`

`tools/ghidra/check_addrs.py` resolves every citation in the tree against
the binary and fails on anything that does not exist. Run it after any
pass that adds annotations:

```sh
./tools/ghidra/start_mcp_server.sh     # if not already up
python3 tools/ghidra/check_addrs.py
```

## Stubs for what we have not built

The reverse direction — PE functions with no engine counterpart — lives in
`src/nov_unimplemented.c`. Each is a stub carrying the PE address, what
the function does, and what implementing it would need. See the header of
that file for what does and does not earn a stub.
