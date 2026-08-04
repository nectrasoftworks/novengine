# Testing

## Goals

1. Prove behaviour through production entry points.
2. Stay free of a commercial EV Nova install.
3. Fail loudly when no tests run or presentation tests vanish.
4. Cover success and failure paths for new work.

## Layout

| Location | Role |
|----------|------|
| `tools/nov_test_*.c` | Test harness sources |
| `CMakeLists.txt` | Declares each `nov-test-*` executable |
| `scripts/run_tests.sh` | Builds (optional) and runs all `nov-test-*` |
| `nov-test-render` | Presentation / ink-signature regression (novapp) |
| `nov-test-app` | App-layer harness linked with `novapp` |

Most tests link **only** `novcore`.
App and render tests link **novapp**.

## Run all tests

From a configured build tree that already contains the binaries:

```bash
cmake -S . -B build
cmake --build build --target world -j$(nproc)
( cd build && ../scripts/run_tests.sh --no-build )
```

If you run `scripts/run_tests.sh` without `--no-build`, it invokes
`make -j8` in the repository root. Prefer an explicit out-of-tree CMake
build, then `--no-build` inside `build/`.

The script:

1. Runs every executable matching `nov-test-*`.
2. Prints `FAIL` lines from failing binaries.
3. Exits non-zero if any fail.
4. Exits non-zero if **zero** tests were found.
5. Exits non-zero if **no** presentation test ran.

Success line looks like:

```text
ALL_PASS (N test binaries, M presentation)
```

## Writing a test

### Rules

1. Use minimal **synthetic** fixtures (hand-built bytes or tiny structs).
2. Do not open real `EV Nova/` data in unit tests.
3. Call the **public** API the game uses, not only private helpers.
4. Assert failure cases: bad length, missing id, full inventory, no
   credits, null pointers where relevant.
5. For save fields, add round-trip coverage.
6. A harness that defines zero tests must fail.

### Shape (typical)

```c
#include "nov_foo.h"
#include <stdio.h>
#include <string.h>

static int fails;

static void expect(int cond, const char *msg)
{
    if (!cond) {
        fprintf(stderr, "FAIL %s\n", msg);
        fails++;
    }
}

int main(void)
{
    /* arrange synthetic state */
    /* act through production API */
    /* assert */
    if (fails) {
        return 1;
    }
    return 0;
}
```

Register in `CMakeLists.txt`:

```cmake
add_executable(nov-test-foo tools/nov_test_foo.c)
target_link_libraries(nov-test-foo PRIVATE novcore)
# or PRIVATE novapp for app-layer tests
```

### Presentation tests

`nov-test-render` draws into an offscreen software renderer and checks a
coarse ink signature.
Use this class of test when a change can leave logic green but blank the
screen.

## What each family covers (guide)

Names map to subsystems. Examples:

| Binary pattern | Focus |
|----------------|-------|
| `nov-test-rle`, `pict`, `cicn` | Art decoders |
| `nov-test-ships`, `weapons`, `outf` | Hull / combat items |
| `nov-test-traffic`, `ai`, `aitype`, `dude` | NPCs |
| `nov-test-misn`, `bits`, `cron`, `goals` | Story |
| `nov-test-port` path via `spaceport`, `trade` | Economy |
| `nov-test-save` | NOVP round-trip |
| `nov-test-phys`, `pemath`, `hits`, `beam` | Motion and damage |
| `nov-test-playloop`, `walkthrough`, `campaign` | Integration / story graph |
| `nov-test-menu`, `dialog`, `keys` | Shell |
| `nov-test-census`, `pe-map` | RE / annotation integrity |

Open the matching `tools/nov_test_*.c` for the exact assertions.

## Smoke test (needs game data)

```bash
./scripts/smoke.sh "/path/to/EV Nova"
```

This is **not** a unit test.
It checks that a real install loads under dummy SDL drivers for a few
seconds.
Keep commercial data off the repository.

## Determinism

- Prefer injectable random callbacks (`int (*rnd)(int)`).
- Prefer fixed tick counts over wall-clock sleeps.
- Record whether a result is frame-based, day-based, resource-driven, or
  random.

## When is a feature “tested enough”?

A feature is not complete until:

1. Production code calls it.
2. At least one test exercises that production path.
3. Negative paths leave state consistent.
4. Save/load covers new persistent fields.
5. Full suite passes on a clean out-of-tree build.

## Continuous hygiene

Before handoff:

```bash
cmake -S . -B build
cmake --build build --target world -j$(nproc)
( cd build && ../scripts/run_tests.sh --no-build )
python3 tools/check_annotations.py   # if you touched PE-linked code
```

Fix failures before you claim done.
