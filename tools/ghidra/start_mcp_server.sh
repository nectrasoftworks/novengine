#!/usr/bin/env bash
# Start pyghidra-mcp on http://127.0.0.1:8765/mcp for tools/ghidra/mcp_client.py.
#
# Notes:
#   * pyghidra-mcp lives in a uv tool venv, NOT in the system python; the
#     launcher at ~/.local/bin/pyghidra-mcp already points at that venv.
#   * Ghidra 12 needs JDK 21; the system default java is 1.8, so JAVA_HOME
#     must be forced.
#   * It runs against a COPY of the user's project (session-mcp.gpr) so a
#     Ghidra GUI can keep session.gpr open at the same time.
#   * --wait-for-analysis does not re-analyse an already-analysed program; it
#     only makes the server mark analysis complete before serving, without
#     which every tool call fails with "Analysis incomplete".
set -euo pipefail

export JAVA_HOME="${JAVA_HOME_OVERRIDE:-/home/slava/tools/jdk-21}"
export PATH="$JAVA_HOME/bin:$PATH"
export GHIDRA_INSTALL_DIR="${GHIDRA_INSTALL_DIR:-/home/slava/tools/ghidra}"

SRC_PROJECT="${SRC_PROJECT:-/home/slava/ghidra_projects/session}"
MCP_PROJECT="${MCP_PROJECT:-/home/slava/ghidra_projects/session-mcp}"
LOG="${LOG:-/tmp/pyghidra-mcp.log}"
PORT="${PORT:-8765}"

# One-time: clone the GUI project so we never contend for its lock.
if [ ! -d "${MCP_PROJECT}.rep" ]; then
  echo "Cloning ${SRC_PROJECT}.rep -> ${MCP_PROJECT}.rep (61M, takes a moment)"
  cp -a "${SRC_PROJECT}.gpr" "${MCP_PROJECT}.gpr"
  cp -a "${SRC_PROJECT}.rep" "${MCP_PROJECT}.rep"
fi

# Our own copy: any leftover lock is ours and stale.
rm -f "${MCP_PROJECT}.lock" "${MCP_PROJECT}.lock~"

nohup pyghidra-mcp -t streamable-http -o 127.0.0.1 -p "$PORT" \
  --project-path "${MCP_PROJECT}.gpr" --wait-for-analysis \
  >"$LOG" 2>&1 &
echo "pyghidra-mcp pid $! -> http://127.0.0.1:$PORT/mcp (log: $LOG)"
