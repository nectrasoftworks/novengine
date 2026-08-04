#!/usr/bin/env python3
"""
PE-anchor census over src/*.c.

For every function definition, take the contiguous block comment
immediately above it, pull the `PE:` line out of that block, and read
its classification word (match / close / subset / none). Reports the
per-class counts and, with --list, every function and its class.

The classification convention (docs/re and the audit issues): each
function definition carries exactly one `PE:` anchor line stating how
faithfully it reproduces its PE counterpart —

  match   claims to reproduce the PE function outright
  close   reproduces it with a stated deviation
  subset  reproduces part of it, the rest stated
  none    our own plumbing, no PE counterpart

Usage:
  tools/pe_census.py [--list] [--class match|close|subset|none|unclassified]
                     [src_dir]

Needs Exuberant/Universal ctags on PATH. Pure stdlib otherwise.
"""

import os
import re
import subprocess
import sys

CLASSES = ("match", "close", "subset", "none")


def function_lines(src_dir):
    """Yield (path, lineno, name) for every C function definition."""
    files = []
    for root, _dirs, names in os.walk(src_dir):
        for n in names:
            if n.endswith(".c"):
                files.append(os.path.join(root, n))
    files.sort()
    out = subprocess.run(
        ["ctags", "-x", "--c-kinds=f", "-f", "-"] + files,
        capture_output=True, text=True, check=True,
    ).stdout
    for line in out.splitlines():
        # name  kind  lineno  file  source
        parts = line.split(None, 4)
        if len(parts) < 4 or parts[1] != "function":
            continue
        name, _kind, lineno, path = parts[0], parts[1], parts[2], parts[3]
        yield path, int(lineno), name


def anchor_above(lines, defline):
    """The PE: line in the block comment immediately above `defline`.

    Walk up from the definition over blank lines into the comment block
    that ends just above it, and return the first `PE:` line found in it.
    """
    i = defline - 2  # 0-based line just above the definition
    while i >= 0 and lines[i].strip() == "":
        i -= 1
    if i < 0 or "*/" not in lines[i]:
        return None
    # Inside a block comment; find its opening and the PE: line within.
    start = i
    while start >= 0 and "/*" not in lines[start]:
        start -= 1
    if start < 0:
        return None
    pe_idx = None
    for j in range(start, i + 1):
        if "PE:" in lines[j]:
            pe_idx = j
    if pe_idx is None:
        return None
    # The class word may sit on a continuation line, so join the PE:
    # line with the rest of the comment block after it.
    text = lines[pe_idx].split("PE:", 1)[1]
    for j in range(pe_idx + 1, i + 1):
        text += " " + lines[j].strip().lstrip("*").strip()
    return text.strip()


def classify(pe_line):
    if pe_line is None:
        return None
    low = pe_line.lower()
    # "PE: none" is the plumbing class; a bare em-dash class word follows
    # the anchor, e.g. "FUN_00461830 — match." Look for the class words.
    for cls in CLASSES:
        if re.search(r"\b" + cls + r"\b", low):
            return cls
    return "unclassified"


def main(argv):
    want_list = "--list" in argv
    argv = [a for a in argv if a != "--list"]
    want_class = None
    if "--class" in argv:
        k = argv.index("--class")
        want_class = argv[k + 1]
        del argv[k:k + 2]
    src_dir = argv[1] if len(argv) > 1 else "src"

    file_cache = {}
    counts = {c: 0 for c in CLASSES}
    counts["unclassified"] = 0
    rows = []
    for path, lineno, name in function_lines(src_dir):
        if path not in file_cache:
            with open(path, encoding="utf-8", errors="replace") as f:
                file_cache[path] = f.read().splitlines()
        pe = anchor_above(file_cache[path], lineno)
        cls = classify(pe)
        key = cls if cls is not None else "unclassified"
        counts[key] = counts.get(key, 0) + 1
        rows.append((path, lineno, name, key, pe or ""))

    total = sum(counts.values())
    if want_list:
        for path, lineno, name, cls, pe in rows:
            if want_class and cls != want_class:
                continue
            print(f"{cls:12} {os.path.relpath(path)}:{lineno}\t{name}\t{pe}")
    print(f"{'classification':14} count")
    for c in CLASSES + ("unclassified",):
        print(f"{c:14} {counts.get(c, 0)}")
    print(f"{'TOTAL':14} {total}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
