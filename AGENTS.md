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

## Compatibility evidence

- Use this evidence order: observed executable behavior, disassembly or decompilation, shipped resource data, then inference.
- Do not treat names produced by a decompiler as authoritative.
- Record unresolved contradictions instead of selecting the most convenient interpretation.
- Preserve odd original behavior when verified unless it creates a safety or portability problem; document intentional deviations.
- Never claim exact compatibility from a single happy-path observation.

## Clean-room boundaries

- Do not copy original source code or incorporate leaked or proprietary source material.
- Do not commit copyrighted game data, executable fragments, screenshots, resource forks, or derived assets unless their redistribution is clearly authorized.
- Tests must use synthetic fixtures containing only the minimum structure needed.
- Keep provenance clear for constants, layouts, algorithms, and assets derived through observation or reverse engineering.

## Binary and resource parsing

- Treat every resource and save file as untrusted input.
- Check lengths before every offset read, multiplication, allocation, or record traversal.
- Use the endian helpers consistently; never cast resource bytes directly to C structures.
- Preserve fixed-width PE semantics explicitly, including signedness, overflow, saturation, and rounding.
- Add malformed, truncated, oversized-count, and wrong-endian tests for every parser.
- Do not assume host structure layout, alignment, integer width, or byte order.

## Determinism and reproducibility

- Make random behavior injectable or seedable in tests.
- Record whether a result is frame-based, day-based, resource-driven, or random.
- Avoid replacing stateful PE behavior with hashes or constants unless marked as an approximation.
- When matching numerical behavior, test boundary values and rounding, not only representative inputs.
- Keep simulations independent of wall-clock timing where possible.

## Fidelity and architecture

- Match observable behavior, not the original program's internal architecture.
- Do not recreate PE globals or memory layouts unless the layout itself affects observable behavior or file compatibility.
- Keep resource parsing, gameplay state, simulation, rendering, and UI interaction separated.
- When splitting one PE function across modules, annotate the division so `subset` implementations can be evaluated collectively.
- Track feature completeness separately from PE-address coverage; an annotated address is not proof of a playable feature.

## Integration requirements

For each ported behavior, trace the complete path:

1. Resource or input loading.
2. Runtime state creation.
3. Production event or caller.
4. State mutation.
5. Rendering or player feedback.
6. Save/load behavior, if persistent.
7. Cleanup and reset behavior.
8. Self-contained integration test.

A helper without this path is scaffolding, not a completed port.

## Fidelity regression testing

- Prefer small behavioral traces or state snapshots over tests coupled to internal implementation.
- Add golden tests only when their inputs are synthetic and the expected output is reviewable.
- For frame-dependent behavior, compare state after fixed tick counts.
- When fixing a mismatch, add the smallest regression test that demonstrates the observed original behavior.
- Keep known deviations in a machine-checkable inventory with status, evidence, and owning subsystem.

## Text and identifiers

- Preserve the project's resource-type spellings and encodings, including names such as `shïp`, `oütf`, and `spöb`.
- Keep resource IDs and PE addresses visually distinct from array indexes and engine-native IDs.
- Avoid locale-dependent parsing, case conversion, or formatting.
- Be explicit when converting Pascal strings, MacRoman text, UTF-8, and fixed-size C buffers.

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
