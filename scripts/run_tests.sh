#!/usr/bin/env bash
# Build (unless --no-build) and run every nov-test-* binary.
# Prints failing assertions for any test that exits non-zero.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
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

fails=0
count=0
for t in ./nov-test-*; do
  [[ -x "$t" ]] || continue
  count=$((count + 1))
  if ! out=$("$t" 2>&1); then
    echo "== $(basename "$t") FAILED"
    grep -E "^FAIL" <<<"$out" | head -8
    fails=$((fails + 1))
  fi
done

if [[ $fails -eq 0 ]]; then
  echo "ALL_PASS ($count test binaries)"
else
  echo "FAILURES: $fails of $count"
fi
exit $fails
