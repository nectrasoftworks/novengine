#!/usr/bin/env bash
# Build (unless --no-build) and run every nov-test-* binary.
# Prints failing assertions for any test that exits non-zero.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
# Tests run from wherever the script was invoked — normally an
# out-of-tree cmake-build-* directory holding the nov-test-* binaries.
# Only the (legacy) in-root build step needs ROOT.
RUN_DIR="$(pwd)"
cd "$ROOT"

if [[ "${1:-}" != "--no-build" ]]; then
  if ! make -j8 > /tmp/novaslop-build.log 2>&1; then
    echo "BUILD FAILED"
    grep -E "error" /tmp/novaslop-build.log | head -20
    exit 2
  fi
  errs=$(grep -cE " error: " /tmp/novaslop-build.log || true)
  echo "build ok (compiler errors: ${errs})"
fi

cd "$RUN_DIR"
fails=0
count=0
presentation=0
for t in ./nov-test-*; do
  [[ -x "$t" ]] || continue
  count=$((count + 1))
  case "$(basename "$t")" in
    nov-test-render*) presentation=$((presentation + 1)) ;;
  esac
  if ! out=$("$t" 2>&1); then
    echo "== $(basename "$t") FAILED"
    grep -E "^FAIL" <<<"$out" | head -8
    fails=$((fails + 1))
  fi
done

# A run that found nothing is a broken run, not a clean one. The same
# goes for finding no presentation test: those are the only ones that
# look at what the player sees, and they are the easiest to lose to a
# CMake edit.
if [[ $count -eq 0 ]]; then
  echo "NO_TESTS_FOUND in $(pwd) — nothing was run"
  exit 1
fi
if [[ $presentation -eq 0 ]]; then
  echo "NO_PRESENTATION_TESTS — nov-test-render is missing"
  fails=$((fails + 1))
fi

if [[ $fails -eq 0 ]]; then
  echo "ALL_PASS ($count test binaries, $presentation presentation)"
else
  echo "FAILURES: $fails of $count"
fi
exit $fails
