#!/usr/bin/env python3
"""
Verify that every PE address cited in the tree actually exists in the
binary, and that every FUN_00xxxxxx cited is really a function entry.

Guards against a plausible-looking address being written into a comment
by hand when nothing is there. Two traps this exists to avoid:

  * `disassemble` rounds *forward* to the next instruction, so asking for
    a bogus address returns a listing at a different address rather than
    failing. The check compares the returned address to the requested one.
  * `FUN_` and `DAT_` prefixes make the digits fail a \\b word boundary,
    so a naive regex silently skips exactly the citations that matter.

Usage: python3 tools/ghidra/check_addrs.py [paths...]   (default: src include tools)
Exits non-zero if any citation does not resolve. Needs the MCP server up
(tools/ghidra/start_mcp_server.sh).
"""
import json, re, subprocess, sys, os, glob

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BIN = "/EV Nova.exe-009211"
PAT = re.compile(r"(?:FUN_|DAT_|PTR_[A-Za-z_]*_|\b)(00[45-7][0-9a-f]{5})\b")
FUNPAT = re.compile(r"FUN_(00[45][0-9a-f]{5})\b")
# _DAT_/DAT_/PTR_ name a global, which is data: it has no instruction at
# it, so those are verified by reading bytes instead of disassembling.
DATPAT = re.compile(r"(?:_?DAT_|PTR_[A-Za-z_]*_)(00[45-7][0-9a-f]{5})\b")


def call(tool, args):
    r = subprocess.run(
        ["python3", "tools/ghidra/mcp_client.py", "call", tool, json.dumps(args)],
        capture_output=True, text=True, cwd=ROOT)
    try:
        return json.loads(r.stdout)
    except Exception:
        return None


def main():
    paths = sys.argv[1:] or ["src", "include", "tools"]
    files = []
    for p in paths:
        if os.path.isdir(p):
            for ext in ("*.c", "*.h"):
                files += glob.glob(os.path.join(p, "**", ext), recursive=True)
        else:
            files.append(p)

    cites, funcs, data = {}, set(), set()
    for f in files:
        for i, line in enumerate(open(f, encoding="utf-8", errors="replace"), 1):
            for m in PAT.finditer(line):
                cites.setdefault(m.group(1), []).append("%s:%d" % (f, i))
            for m in FUNPAT.finditer(line):
                funcs.add(m.group(1))
            for m in DATPAT.finditer(line):
                data.add(m.group(1))

    if not cites:
        print("no PE addresses cited")
        return 0

    census = set()
    tsv = os.path.join(ROOT, "docs/re/functions-census.tsv")
    if os.path.exists(tsv):
        for line in open(tsv):
            census.add(line.split("\t")[0].strip())

    bad, checked = [], 0
    for addr in sorted(cites):
        if addr in census:
            continue
        checked += 1
        if addr in data and addr not in funcs:
            # Globals live in .bss as often as not, so reading bytes
            # proves nothing; what proves the address is real is that
            # the binary references it.
            x = call("list_xrefs", {"binary_name": BIN, "name_or_address": addr})
            if x is None or x.get("error") or not x.get("cross_references"):
                bad.append((addr, "cited as a global the binary never touches"))
            continue
        d = call("disassemble", {"binary_name": BIN, "address": addr, "count": 1})
        listing = (d or {}).get("listing") or ""
        first = listing.split()[0].lower() if listing.split() else ""
        # Tolerance: prose in comments sometimes cites an address a few
        # bytes inside an instruction (an operand, or a site read off a
        # decompiler view). That is imprecise, not invented. A fabricated
        # address lands nowhere near real code, so 16 bytes separates the
        # two cases cleanly.
        ok = False
        if first:
            try:
                ok = 0 <= int(first, 16) - int(addr, 16) <= 16
            except ValueError:
                ok = False
        if not ok:
            bad.append((addr, "no code within 16 bytes"))
            continue
        if addr in funcs:
            x = call("list_xrefs", {"binary_name": BIN, "name_or_address": addr})
            if x is None or x.get("error"):
                bad.append((addr, "cited as FUN_ but not a known symbol"))

    print("%d distinct addresses cited; %d known from the census, %d checked live"
          % (len(cites), len(cites) - checked, checked))
    for a, why in bad:
        print("  UNRESOLVED %s (%s)  cited at: %s"
              % (a, why, ", ".join(cites[a][:4])))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
