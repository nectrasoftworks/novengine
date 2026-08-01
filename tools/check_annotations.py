#!/usr/bin/env python3
"""
Every function definition in src/*.c must carry a PE anchor: exactly one
`PE:` line, or a `TODO(RE):` saying why there is not one yet.

The anchor lives in the comment block immediately above the definition —
"immediately" matters, because a naive fixed-line lookback picks up the
previous function's anchor whenever a function is short, which reads as a
duplicate that is not there.

Usage: python3 tools/check_annotations.py
Exits non-zero on any function with zero or more than one anchor.
"""
import glob
import re
import subprocess
import sys

PE_LINE = re.compile(r"^\s*\*?\s*/?\*?\s*PE:")
TODO_LINE = re.compile(r"TODO\(RE\)")


def block_above(lines, defline):
    """The contiguous comment block ending just above `defline` (1-based)."""
    i = defline - 2
    while i >= 0 and lines[i].strip() == "":
        i -= 1
    if i < 0:
        return []
    if lines[i].strip().startswith("/*") and lines[i].strip().endswith("*/"):
        return [lines[i]]
    if not lines[i].strip().endswith("*/"):
        return []
    out = []
    while i >= 0:
        out.append(lines[i])
        if lines[i].strip().startswith("/*"):
            break
        i -= 1
    return out


def main():
    total = zero = multi = 0
    problems = []
    for f in sorted(glob.glob("src/*.c")):
        tags = subprocess.run(["ctags", "-x", "--c-kinds=f", f],
                              capture_output=True, text=True).stdout
        lines = open(f, encoding="utf-8", errors="replace").read().split("\n")
        for row in tags.strip().split("\n"):
            if not row.strip():
                continue
            parts = row.split()
            name, ln = parts[0], int(parts[2])
            total += 1
            blk = block_above(lines, ln)
            n = sum(1 for l in blk if PE_LINE.search(l))
            todo = any(TODO_LINE.search(l) for l in blk)
            # A TODO(RE) may sit alongside a PE line: a Bible anchor plus
            # "the PE function is not located" says more than either does.
            if n == 0 and not todo:
                zero += 1
                problems.append("%s:%d %s — no PE anchor" % (f, ln, name))
            elif n > 1:
                multi += 1
                problems.append("%s:%d %s — %d PE lines" % (f, ln, name, n))
    print("%d functions; %d missing an anchor, %d with more than one"
          % (total, zero, multi))
    for p in problems[:40]:
        print("  " + p)
    if len(problems) > 40:
        print("  ... and %d more" % (len(problems) - 40))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
