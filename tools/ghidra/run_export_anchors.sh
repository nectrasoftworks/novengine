#!/usr/bin/env bash
# Headless decompile of EVNova anchors → docs/re/decomp/
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
GHIDRA_HOME="${GHIDRA_HOME:-/Users/slava/ghidra/ghidra_12.0.4_PUBLIC}"
PROJECT_DIR="${PROJECT_DIR:-$ROOT/ghidra}"
PROJECT_NAME="${PROJECT_NAME:-EVNova}"
PROGRAM="${PROGRAM:-EV Nova.exe}"
OUT="${NOV_GHIDRA_OUT:-$ROOT/docs/re/decomp}"
LOG="${LOG:-$ROOT/docs/re/decomp/headless.log}"

HEADLESS="$GHIDRA_HOME/support/analyzeHeadless"
if [[ ! -x "$HEADLESS" ]]; then
  echo "analyzeHeadless not found at $HEADLESS" >&2
  exit 1
fi

if [[ -f "$PROJECT_DIR/${PROJECT_NAME}.lock" ]]; then
  echo "Project is locked (GUI open?): $PROJECT_DIR/${PROJECT_NAME}.lock" >&2
  echo "Close Ghidra CodeBrowser and retry." >&2
  exit 2
fi

mkdir -p "$OUT"
export NOV_GHIDRA_OUT="$OUT"

echo "Project: $PROJECT_DIR / $PROJECT_NAME"
echo "Program: $PROGRAM"
echo "Out:     $OUT"

# -readOnly: do not write analysis back
# -noanalysis: use existing analysis
# Extra args after -- are passed to the script as addresses/names
set +e
if [[ $# -gt 0 ]]; then
  "$HEADLESS" \
    "$PROJECT_DIR" "$PROJECT_NAME" \
    -process "$PROGRAM" \
    -readOnly \
    -noanalysis \
    -scriptPath "$ROOT/tools/ghidra" \
    -log "$LOG" \
    -scriptlog "$OUT/script.log" \
    -postScript ExportAnchors.java "$@"
  rc=$?
else
  "$HEADLESS" \
    "$PROJECT_DIR" "$PROJECT_NAME" \
    -process "$PROGRAM" \
    -readOnly \
    -noanalysis \
    -scriptPath "$ROOT/tools/ghidra" \
    -log "$LOG" \
    -scriptlog "$OUT/script.log" \
    -postScript ExportAnchors.java
  rc=$?
fi
set -e

echo "headless exit=$rc  log=$LOG"
ls -la "$OUT" | head -40
exit $rc
