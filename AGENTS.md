# Repository Working Rules

## Scope and priorities

- Preserve behavioral compatibility with EV Nova where PE behavior is known.
- Prefer complete, integrated gameplay behavior over isolated helper functions.
- Do not classify functionality as ported until production code calls it and tests exercise that path.
- Treat SDL/libc replacements as intentional ports; distinguish them clearly from missing gameplay.

## Before changing code

- Inspect `git status` and preserve unrelated or uncommitted work.
- Search for existing implementations and PE-address annotations before adding new functions.
- Identify all callers, state owners, persistence requirements, and UI entry points.
- Check related headers, runtime structures, save serialization, and tests together.

## Implementation requirements

- Keep C99 compatibility and compile cleanly with the configured warning flags.
- Validate pointers, indexes, resource lengths, counts, IDs, and arithmetic boundaries.
- Do not silently charge, consume, delete, or mutate state when an operation cannot be completed.
- Avoid placeholder behavior presented as complete. Mark approximations explicitly.
- Keep gameplay logic outside rendering and dialog code where practical.
- When adding persistent state, update the save version, reader, writer, defaults, and round-trip tests.
- When extending a structure, audit initialization, copying, serialization, and reset paths.
- Preserve compatibility with older save versions.

## Ghidra and reverse engineering

- Use the repository's Ghidra tooling whenever PE behavior, data layout, call flow, constants, or ownership is uncertain.
- Decompile the relevant function and inspect callers, callees, cross-references, and accessed globals before approximating behavior.
- Use nearby branch targets and assembly when the enclosing function does not decompile cleanly.
- Record verified PE addresses and findings in code annotations.
- Distinguish verified behavior from inference and document the evidence behind approximations.
- Do not leave functionality deferred merely because an initial decompilation fails. Try targeted disassembly, smaller callees, cross-references, and data-flow inspection.
- Update the implementation manifest after confirming that a function is implemented, replaced, or genuinely blocked.
- Re-run address, annotation, and generated-manifest checks after reverse-engineering changes.
- Do not reproduce platform-specific Toolbox, SpriteWorld, Win32, or C-runtime plumbing when SDL, libc, or an existing engine abstraction already provides equivalent behavior.

## Reverse-engineering annotations

- Annotate matched behavior with the relevant PE address and describe whether it is `match`, `close`, or `subset`.
- Use `subset` only when the omitted behavior is identified nearby.
- Reserve `NOT_PORTED` for platform/runtime behavior genuinely replaced by SDL, libc, or native engine architecture.
- Reserve `DEFERRED` for understood but unfinished gameplay or application behavior.
- An address must never appear in both classifications.
- Do not remove an address from `DEFERRED` until its behavior is implemented, integrated, and tested.
- Provenance uncertainty alone does not make working code incomplete; record it separately from functional gaps.

## Testing

- Tests must be self-contained and must not depend on a locally installed copy of EV Nova.
- Use minimal generated or checked-in resource fixtures.
- Never silently skip the only test for newly added behavior.
- Test public behavior through its real production entry point, not only through a helper.
- Add negative tests for malformed resources, invalid IDs, full arrays, insufficient credits, and missing state.
- Add save/load round-trip coverage for persistent fields.
- A test runner must fail if it discovers zero tests.
- Run a clean out-of-tree build and all test binaries before handing off.

## Build hygiene

- Build with `cmake -S . -B build` or another explicit out-of-tree directory.
- Do not rely on ignored, generated Makefiles in the repository root.
- Do not commit CMake caches, object files, binaries, or generated build trees.
- Address new compiler warnings; do not hide them by weakening warning flags.
- Include the standard header declaring every function used.

## Generated files

- Modify the generator or source data, then regenerate; do not hand-edit generated output.
- Run generator consistency checks before completion.
- Generators must reject duplicate or contradictory classifications.
- Review generated diffs alongside their source changes.

## Completion criteria

A feature is complete only when:

- Its state can be created through production code.
- Its behavior is invoked from the correct gameplay flow.
- Errors and insufficient resources leave state consistent.
- Persistent state survives save/load where appropriate.
- Self-contained tests cover success and failure paths.
- The clean build and full test suite pass.
- Its implementation manifest and PE annotations accurately reflect its status.

## Handoff format

Report:

- What behavior changed.
- Which production entry points now invoke it.
- Any save-format or compatibility impact.
- Tests added and commands run.
- Remaining approximations or deferred behavior.
- Unrelated pre-existing changes that were left untouched.
