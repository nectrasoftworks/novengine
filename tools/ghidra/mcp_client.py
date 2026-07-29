#!/usr/bin/env python3
"""Minimal MCP streamable-http client for pyghidra-mcp.

Server (see docs/re/ghidra.md):
  GHIDRA_INSTALL_DIR=/home/slava/tools/ghidra \
    pyghidra-mcp -t streamable-http -p 8765 \
    --project-path /home/slava/ghidra_projects/session.gpr

Usage:
  mcp_client.py list-tools
  mcp_client.py call <tool> '<json-args>'

Examples:
  mcp_client.py call decompile_function \
    '{"binary_name": "/EV Nova.exe-009211", "name": "FUN_0043b020"}'
"""

import json
import sys
import urllib.request

BASE = "http://127.0.0.1:8765/mcp"
_next_id = [1]


def _post(payload, session_id=None):
    headers = {
        "Content-Type": "application/json",
        "Accept": "application/json, text/event-stream",
    }
    if session_id:
        headers["mcp-session-id"] = session_id
    req = urllib.request.Request(BASE, json.dumps(payload).encode(), headers)
    with urllib.request.urlopen(req, timeout=1200) as resp:
        sid = resp.headers.get("mcp-session-id", session_id)
        body = resp.read().decode()
        ctype = resp.headers.get("Content-Type", "")
    if "text/event-stream" in ctype:
        msgs = [json.loads(line[5:].strip())
                for line in body.splitlines()
                if line.startswith("data:")]
        body_json = msgs[-1] if msgs else None
    else:
        body_json = json.loads(body) if body.strip() else None
    return body_json, sid


def _rpc(method, params, session_id):
    payload = {"jsonrpc": "2.0", "id": _next_id[0], "method": method}
    _next_id[0] += 1
    if params is not None:
        payload["params"] = params
    return _post(payload, session_id)


def connect():
    init, sid = _rpc("initialize", {
        "protocolVersion": "2025-03-26",
        "capabilities": {},
        "clientInfo": {"name": "novaslop-cli", "version": "0.1"},
    }, None)
    if "error" in (init or {}):
        raise SystemExit(f"initialize failed: {init['error']}")
    _post({"jsonrpc": "2.0", "method": "notifications/initialized"}, sid)
    return sid


def call_tool(sid, name, args):
    resp, _ = _rpc("tools/call", {"name": name, "arguments": args}, sid)
    if resp is None:
        raise SystemExit("no response")
    if "error" in resp:
        raise SystemExit(f"rpc error: {resp['error']}")
    result = resp["result"]
    out = []
    for item in result.get("content", []):
        if item.get("type") == "text":
            out.append(item["text"])
    text = "\n".join(out)
    if result.get("isError"):
        raise SystemExit(f"tool error: {text}")
    return text


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    cmd = sys.argv[1]
    sid = connect()
    if cmd == "list-tools":
        resp, _ = _rpc("tools/list", {}, sid)
        for t in resp["result"]["tools"]:
            desc = (t.get("description") or "").strip().splitlines()
            print(f"{t['name']}: {desc[0] if desc else ''}")
            schema = t.get("inputSchema", {}).get("properties", {})
            if schema:
                print(f"  args: {', '.join(schema)}")
    elif cmd == "call":
        name = sys.argv[2]
        args = json.loads(sys.argv[3]) if len(sys.argv) > 3 else {}
        print(call_tool(sid, name, args))
    else:
        print(__doc__)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
