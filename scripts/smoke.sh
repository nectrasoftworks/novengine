#!/usr/bin/env bash
# T0.4 — load game data, init engine paths, exit. No interactive window needed.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DATA="${1:-$ROOT/EV Nova}"
BIN="${NOVENGINE:-$ROOT/build/novengine}"

if [[ ! -x "$BIN" ]]; then
  echo "smoke: building novengine..."
  cmake -S "$ROOT" -B "$ROOT/build"
  cmake --build "$ROOT/build" --target novengine
fi

if [[ ! -d "$DATA" ]]; then
  echo "smoke: data dir not found: $DATA" >&2
  echo "usage: $0 [path-to-EV-Nova-install]" >&2
  exit 2
fi

export SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-dummy}"
export SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dummy}"

# Run briefly; quit via timeout. Engine has no --smoke flag yet, so we
# accept a clean start (resource + port UI lines) then kill.
LOG=$(mktemp)
cleanup() { rm -f "$LOG"; }
trap cleanup EXIT

set +e
# 2s is enough for load; dummy video may hang on event loop — timeout kills it.
if command -v gtimeout >/dev/null 2>&1; then
  TO=(gtimeout 3)
elif command -v timeout >/dev/null 2>&1; then
  TO=(timeout 3)
else
  TO=()
fi

if [[ ${#TO[@]} -gt 0 ]]; then
  "${TO[@]}" "$BIN" "$DATA" >"$LOG" 2>&1
  rc=$?
  # timeout exit 124 = success for smoke (process ran)
  if [[ $rc -eq 124 ]]; then rc=0; fi
else
  # macOS without coreutils: background + sleep
  "$BIN" "$DATA" >"$LOG" 2>&1 &
  pid=$!
  sleep 2
  kill "$pid" 2>/dev/null || true
  wait "$pid" 2>/dev/null || true
  rc=0
fi
set -e

echo "---- smoke log (tail) ----"
tail -40 "$LOG"
echo "--------------------------"

ok=1
grep -q 'Loaded .* resources' "$LOG" || { echo "FAIL: no resource load line"; ok=0; }
grep -q 'Port UI: loaded' "$LOG" || { echo "FAIL: no Port UI load line"; ok=0; }
grep -q 'System .* stellar' "$LOG" || grep -q 'System ' "$LOG" || { echo "WARN: no system line"; }

if [[ $ok -eq 1 ]]; then
  echo "smoke: OK"
  exit 0
fi
echo "smoke: FAILED"
exit 1
