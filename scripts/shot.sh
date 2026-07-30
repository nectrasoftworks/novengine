#!/usr/bin/env bash
# Headless screenshot of novengine for visual checks.
#
#   scripts/shot.sh <name> [keys] [ms] [crop]
#
#   name  output basename (written under scripts/../.shots/)
#   keys  menu keys to inject once the main screen is up; use \r for Return
#         (e.g. "p" prefs, "n\r" new pilot + OK, "o" open pilot, "a" about)
#   ms    capture time in ms after start (default 4500)
#   crop  optional "x,y,w,h[,zoom]" region to save alongside the full frame
#
# Prints the engine's menu/prefs log lines and the PNG paths.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

NAME="${1:-shot}"
KEYS="${2:-}"
MS="${3:-4500}"
CROP="${4:-}"
DATA="${NOVDATA:-$ROOT/EV Nova}"
OUT="$ROOT/.shots"
mkdir -p "$OUT"

if [[ ! -x ./novengine ]]; then
  echo "shot: build novengine first (scripts/run_tests.sh)" >&2
  exit 2
fi

# printf turns "\r" etc. into real control characters for the key injector.
KEYS_RESOLVED="$(printf '%b' "$KEYS")"

SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy \
  NOV_KEYS="$KEYS_RESOLVED" NOV_SHOT="${MS}:${OUT}/${NAME}.bmp" \
  timeout 30 ./novengine "$DATA" 2>&1 |
  grep -iE "prefs:|main screen|pilot|dialog|rollover|FAIL|error" | head -12

if [[ ! -f "${OUT}/${NAME}.bmp" ]]; then
  echo "shot: no frame captured (engine exited before ${MS}ms?)" >&2
  exit 1
fi

python3 - "$OUT" "$NAME" "$CROP" <<'PY'
import sys
from PIL import Image

out, name, crop = sys.argv[1], sys.argv[2], sys.argv[3]
im = Image.open(f"{out}/{name}.bmp").convert("RGB")
im.save(f"{out}/{name}.png")
print(f"{out}/{name}.png {im.size[0]}x{im.size[1]}")
if crop:
    parts = [int(v) for v in crop.split(",")]
    x, y, w, h = parts[:4]
    zoom = parts[4] if len(parts) > 4 else 2
    sub = im.crop((x, y, x + w, y + h))
    sub = sub.resize((sub.width * zoom, sub.height * zoom), Image.NEAREST)
    sub.save(f"{out}/{name}_crop.png")
    print(f"{out}/{name}_crop.png {sub.size[0]}x{sub.size[1]}")
PY
