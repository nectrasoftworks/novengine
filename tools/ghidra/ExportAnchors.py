#@category EVNova
#@description Decompile named anchors to docs/re/decomp/*.c
#
# Headless usage (from repo root):
#   tools/ghidra/run_export_anchors.sh
#
# Optional script args (space-separated addresses or names):
#   -postScript ExportAnchors.py 00457580 00417600

from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor
from ghidra.program.model.address import AddressSet
import os
import re

# Default anchors for novengine review
DEFAULT_ANCHORS = [
    ("00457580", "TryLandOrDock"),          # "landing on spob "
    ("00417600", "HandleShip"),             # display / HUD, not integrator
    ("004ce4d0", "LoadResourceMap"),        # resource.map
]

def _addr(s):
    s = s.strip()
    if s.lower().startswith("0x"):
        s = s[2:]
    return currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(long(s, 16))

def _safe_name(name):
    return re.sub(r"[^A-Za-z0-9_]+", "_", name)

def _out_dir():
    # Prefer GHIDRA_OUT or repo-relative docs/re/decomp
    env = os.environ.get("NOV_GHIDRA_OUT")
    if env:
        return env
    # Headless often runs with cwd = project location's parent
    candidates = [
        os.path.join(os.getcwd(), "docs", "re", "decomp"),
        os.path.join(os.getcwd(), "..", "docs", "re", "decomp"),
        "/Users/slava/evnova/docs/re/decomp",
    ]
    for c in candidates:
        parent = os.path.dirname(c)
        if os.path.isdir(parent) or os.path.isdir(os.path.dirname(parent)):
            return os.path.abspath(c)
    return os.path.abspath(candidates[-1])

def decompile_fn(decompiler, func, monitor):
    res = decompiler.decompileFunction(func, 120, monitor)
    if res is None or not res.decompileCompleted():
        err = res.getErrorMessage() if res is not None else "null results"
        return "// Decompilation failed: %s\n" % err
    return res.getDecompiledFunction().getC()

def resolve_function(token):
    """token is hex address or function name."""
    fm = currentProgram.getFunctionManager()
    # Try as address first
    try:
        a = _addr(token)
        f = fm.getFunctionAt(a)
        if f is None:
            f = fm.getFunctionContaining(a)
        if f is not None:
            return f
    except Exception:
        pass
    # Name search
    for f in fm.getFunctions(True):
        if f.getName() == token:
            return f
    return None

def run():
    monitor = ConsoleTaskMonitor()
    out_dir = _out_dir()
    if not os.path.isdir(out_dir):
        os.makedirs(out_dir)

    # Build work list from script args or defaults
    args = list(getScriptArgs()) if getScriptArgs() is not None else []
    work = []
    if args:
        for a in args:
            work.append((a, None))
    else:
        work = list(DEFAULT_ANCHORS)

    decompiler = DecompInterface()
    decompiler.openProgram(currentProgram)
    decompiler.setSimplificationStyle("decompile")

    index_lines = []
    index_lines.append("# Decomp export from %s\n" % currentProgram.getName())
    index_lines.append("| Token | Function | Entry | File |\n")
    index_lines.append("|-------|----------|-------|------|\n")

    for token, hint in work:
        func = resolve_function(token)
        if func is None:
            println("MISS: %s" % token)
            index_lines.append("| `%s` | MISSING | — | — |\n" % token)
            continue
        entry = func.getEntryPoint().toString()
        name = hint if hint else func.getName()
        safe = _safe_name(name)
        fname = "%s_%s.c" % (entry, safe)
        path = os.path.join(out_dir, fname)
        println("Decompiling %s @ %s -> %s" % (func.getName(), entry, path))
        code = decompile_fn(decompiler, func, monitor)
        header = (
            "/*\n"
            " * Auto-exported by tools/ghidra/ExportAnchors.py\n"
            " * Program: %s\n"
            " * Function: %s\n"
            " * Entry: %s\n"
            " * Hint: %s\n"
            " * DO NOT paste into novengine — clean-room reference only.\n"
            " */\n\n" % (currentProgram.getName(), func.getName(), entry, hint or "")
        )
        with open(path, "w") as f:
            f.write(header)
            f.write(code)
            if not code.endswith("\n"):
                f.write("\n")
        index_lines.append("| `%s` | `%s` | `%s` | `%s` |\n" % (token, func.getName(), entry, fname))

    # Also export string xref report for key strings
    str_path = os.path.join(out_dir, "STRING_XREFS.md")
    needles = [
        "landing on spob ",
        "HandleShip",
        "HandleShipDisplay",
        "purchasing outfit",
        "selling outfit",
        "JumpIn",
        "Refuel",
        "AfterBurn",
        "VeerOff",
        "has a trade-in value of ",
        "Fuel:              %0.2f",
        "resource.map",
    ]
    listing = currentProgram.getListing()
    refmgr = currentProgram.getReferenceManager()
    mem = currentProgram.getMemory()
    with open(str_path, "w") as sf:
        sf.write("# String xrefs (headless export)\n\n")
        for needle in needles:
            sf.write("## `%s`\n\n" % needle.replace("`", "'"))
            found = False
            # Scan data for matching string
            data_it = listing.getDefinedData(True)
            while data_it.hasNext():
                d = data_it.next()
                try:
                    val = d.getValue()
                except Exception:
                    continue
                if val is None:
                    continue
                s = str(val)
                if needle not in s and s != needle:
                    # also check raw bytes for C strings
                    continue
                if needle not in s and not s.startswith(needle.strip()):
                    continue
                # Accept if needle is substring of string value
                if needle not in s:
                    continue
                found = True
                addr = d.getAddress()
                sf.write("- data @ `%s`\n" % addr)
                refs = refmgr.getReferencesTo(addr)
                for r in refs:
                    from_a = r.getFromAddress()
                    f = currentProgram.getFunctionManager().getFunctionContaining(from_a)
                    fn = f.getName() if f else "?"
                    fe = f.getEntryPoint() if f else "?"
                    sf.write("  - xref from `%s` in `%s` (`%s`)\n" % (from_a, fn, fe))
            if not found:
                # fallback: memory search
                sf.write("- (not found as defined string data; try binary search)\n")
            sf.write("\n")

    idx_path = os.path.join(out_dir, "INDEX.md")
    with open(idx_path, "w") as f:
        f.writelines(index_lines)
        f.write("\nAlso see STRING_XREFS.md\n")
    println("Wrote index %s" % idx_path)
    decompiler.dispose()

run()
