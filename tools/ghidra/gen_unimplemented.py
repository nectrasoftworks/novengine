#!/usr/bin/env python3
"""
Generate src/nov_unimplemented.c — the manifest of PE functions we know
about and have not built.

It used to emit a stub per function. It emits none now: every address our
docs describe is either implemented and carrying its PE anchor, or listed
in NOT_PORTED (the platform layer, which SDL and libc replace) or DEFERRED
(real work, blocked on runtime we do not have) with the reason. A stub was
only ever a placeholder for an address nobody had read.

The candidate set is "an address our docs describe that no source file
cites". That definition only works once every implemented function
carries its PE anchor (see docs/re/CODE-ANNOTATION.md): before the
annotation pass it wrongly flags things like 0042e160, the explosion
updater, which *is* implemented as draw_fx but never named the address.
Run this after annotating, not before.

Deliberately not stubbed: the ~2700 census functions with no role beyond
"function at X, size N". A stub whose comment says nothing teaches
nothing, and 2700 of them would bury the ones that matter.

Usage: python3 tools/ghidra/gen_unimplemented.py [--check]
  --check  exit non-zero if the generated file would differ (for CI)
"""
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "src", "nov_unimplemented.c")
"""
The optional prefix must come BEFORE the word boundary, not after it. Written
as ``(?:FUN_)?\\b`` the alternation can never fire: in ``FUN_0043b710`` the
position between ``_`` and ``0`` sits between two word characters, so ``\\b``
fails, and backtracking to the empty prefix fails for the same reason. Every
address a source file cites only in ``FUN_``/``DAT_`` form then reads as
uncited, and the generator stubs a function we have already built. See the
same trap in tools/ghidra/check_addrs.py.
"""
ADDR = re.compile(r"(?:FUN_|_?DAT_|PTR_[A-Za-z_]*_|\b)(00[45][0-9a-f]{5})\b")


def read(path):
    return open(path, encoding="utf-8", errors="replace").read()


def cited_in_code():
    seen = set()
    for pat in ("src/**/*.c", "src/**/*.h", "include/**/*.h"):
        for f in glob.glob(os.path.join(ROOT, pat), recursive=True):
            if f.endswith("nov_unimplemented.c"):
                continue
            for m in ADDR.finditer(read(f)):
                seen.add(m.group(1))
    return seen


def census():
    out = {}
    p = os.path.join(ROOT, "docs/re/functions-census.tsv")
    for line in open(p, encoding="utf-8", errors="replace"):
        f = line.rstrip("\n").split("\t")
        if len(f) > 7 and f[2] == "doc":
            out[f[0]] = (f[1], f[7])
    return out


def doc_context():
    """address -> [(doc, line no, text)] for every docs/re mention."""
    ctx = {}
    for f in glob.glob(os.path.join(ROOT, "docs/re/**/*.md"), recursive=True):
        base = os.path.relpath(f, ROOT)
        # Bulk listings, not prose: docs/re/functions/auto/ is one file
        # per function and FUNCTION-CENSUS.md enumerates the lot, so
        # every address "appears in a doc" and the filter stops meaning
        # anything. Only narrative docs count as knowing what a function
        # is for.
        if "functions/auto/" in base or base.endswith("FUNCTION-CENSUS.md"):
            continue
        for i, line in enumerate(read(f).split("\n"), 1):
            for m in ADDR.finditer(line):
                ctx.setdefault(m.group(1), []).append((base, i, line.strip()))
    return ctx


def tidy(text):
    text = re.sub(r"^[|\s\-*#>]+", "", text)
    text = text.replace("|", " · ").replace("**", "").replace("`", "")
    # The source line may itself be C with comment delimiters in it;
    # those would end the block comment we are about to put it inside.
    text = text.replace("/*", "(*").replace("*/", "*)")
    # Doc prose sometimes names a global as a bare address. Restore the
    # DAT_ prefix so the address checker classifies it as data rather
    # than expecting an instruction there.
    text = re.sub(r"(?<![\w_])(007[0-9a-f]{5})\b", r"DAT_\1", text)
    text = re.sub(r"\s+", " ", text).strip(" ·")
    return text[:150]


# Addresses that are real PE functions, are named in our docs, and are NOT
# work: the platform layer the port replaces wholesale rather than ports.
# Stubbing them makes the gap list read longer than the gap is, and a stub
# saying "implement TickCount" is worse than no entry at all.
#
# Every one of these was decompiled before it was listed; the reason is what
# the listing showed, not what the name suggested.
NOT_PORTED = {
    # Mac Toolbox, reimplemented by our dialog and draw layers.
    "004cfa40": "SetDialogDefaultItem: writes dlg+0x24 and marks it dirty",
    "004cfd40": "SetControlValue: clamps to the control's own min/max",
    "004cfdb0": "dialog invalidate: sets the dirty flag and returns",
    "004d17c0": "3-slice button blit; nov_dlgui draws its own",
    "004b6990": "RGBForeColor: three shorts into the current port",
    "004b6b90": "RGBBackColor, through the same port",
    "004b6850": "event-loop pump and port resync",
    # Memory Manager.
    "004d8ae0": "GetHandleSize: returns handle+4, ignoring its magic arg",
    "004cd100": "SetHandleSize: resize, then clear the grown tail",
    # C runtime and fixed-point math.
    "004d6030": "strncpy",
    "004f1c70": "FixMul: saturating 16.16 multiply",
    # Win32 and the sound driver; SDL covers both.
    "004d5e10": "TickCount: a CreateThread 60 Hz counter on DAT_00865858",
    "004d67d0": "sound stop, straight into the driver",
    "0046ab00": "sound play-at-rate, likewise",
    # SpriteWorld, the third-party 2D sprite library the Mac original was
    # built on. It asserts with its own source file names, which is how
    # these were identified. SDL_Renderer stands where the whole library
    # did, so porting its list plumbing would be porting the scaffolding.
    "00475050": "CloneSprite (Sprite.c:1400) — copies a 0xd4-byte record",
    "00475af0": "SetSpritePos (Sprite.c:2308) — moves rect and marks dirty",
    "00477140": "SWAddSprite (SpriteLayer.c:109) — doubly-linked list append",
    "004772d0": "the SpriteWorld animate driver; walks two layer lists",
    "004ac380": "creates the main window and logs its rect",
    "0046ba10": "flushes the OS event queue and records whether it was empty",
    # Nothing to port.
    "00467e60": "a bare RET in this CE build — the hook was compiled out",
    "00469c90": "clears one byte, DAT_007354ab; our frame has no such flag",
    "0044a980": "saves the 0x2000 parser scratch buffer around a call",
    "0044a9d0": "restores it; our control-bit parser keeps no global scratch",
}


# Traced, understood, and NOT portable yet — each needs runtime state or a
# subsystem the engine does not have. These are still work, unlike NOT_PORTED;
# the difference is that nobody has to re-derive what they are first. A stub
# saying "TODO: unknown" teaches nothing, and every one of these was read
# before it was listed.
#
# Moving an entry out of here means building the thing named after "needs:".
DEFERRED = {
    # --- AI: the movement layer. We model the order layer (nov_ai_decide);
    # these are the per-AiType handlers FUN_00401000 dispatches to, and the
    # steering they run. needs: per-ship movement state and the fighter-bay
    # and defence-fleet models.
    "00402980": "AiType handler: carrier fighter (bay flags +0x9ec & 3, no parent)",
    "004038b0": "AiType handler: warship, the govt-patrol variant (govt flag 0x1000)",
    "00405120": "AiType handler: escort (parent +0x9a != -1)",
    "0040ce00": "attack move: lead-aim and fire, the half that steers",
    "0040d470": "attack move, second entry point",
    "00413990": "picks the largest ship in a fleet by sprite size",
    "004229d0": "shipyard-side escort repair sweep at a landed stellar",
    # --- Per-ship runtime we do not hold. needs: a ship record with hyper
    # countdown, destination, disable timer and capture intent.
    "00422340": "PropagateJumpToEscorts: copies the leader's jump to escorts",
    "0041af90": "traffic and escort respawn on hyper arrival",
    "0041f330": "per-ship bookkeeping keyed on a ship index at +0x12",
    "004688e0": "IsDisabled: ship+0x3c > 0 or ship+0x58 <= 0, fields unidentified",
    "0041ba80": "system population: how many NPCs to spawn and of what",
    "00423fa0": "swap the player onto a captured hull",
    "00463260": "clears two shorts per ship record across the table",
    "00419210": "the ship-and-shot update pass (calls HandleShip, HandleShot)",
    "00420d30": "projectile damage helper",
    "00421500": "projectile damage helper, second of the pair",
    "00415e80": "capture-intent guard: per-shot flag set at fire time",
    "0044fff0": "the ship-destroyed handler",
    "00439d40": "PostAnimate, game-loop slot 15",
    "004216b0": "per-system nebula and dust spawn",
    # --- Mission and calendar runtime. needs: the mïsn runtime record
    # (DAT_005914b4, stride 0x8e6) and its ship slots.
    "00447d90": "auto-abort a mission; logs \"auto-aborting mission\"",
    "00456ca0": "hypergate travel: picks the far end and moves the player",
    "00477c40": "day advance, part of the arrival block",
    "00477c70": "day advance, second entry",
    "004b4690": "new-game reset of spöb dominated and visited state",
    "00467970": "RebuildSystemState: recompute every sÿst's known flag",
    "00410b00": "rank flag 0x0400: summon battle assistance",
    # --- Addresses inside functions Ghidra will not decompile whole.
    "0044c2e0": "a branch target inside the flight key dispatcher",
    "0044d371": "likewise; the decompiler times out on the enclosing function",
    "0044eab4": "the \"next secondary weapon\" arm of the key dispatcher",
    "0044eed5": "a branch target in the same dispatcher",
    # --- Modal dialogs. needs: a dialog runner plus the shop, mission and
    # pilot state each one reads. The DLOG/PICT ids are in DIALOG_IDS.md.
    "00482280": "modal dialog on DLOG 1008",
    "004826a0": "dialog teardown and port restore",
    "004853a0": "modal dialog on DLOG 1022 with PICT 8513",
    "0048b280": "main-screen teardown",
    "004976b0": "modal dialog runner",
    "00497eb0": "\"may the player fly this hull\" prompt, DLOG 1018 / PICT 8516",
    "0049e8e0": "modal dialog on DLOG 1003",
    "004982a0": "player-info panel draw",
    "0049c050": "PlayerInfoBuildText: the \"Your ranks and honors\" list",
    "0047d180": "Holovid / news dialog, DLOG 1014",
    "00469030": "combat-rating readout for the info panel",
    "00486790": "main-screen layout",
    "0048b250": "MainScreenLoadSounds: snd 600-610",
    "004ca120": "auto-open the last pilot file at startup",
    "00491950": "\"can this outfit be bought here\" predicate",
    "00498dc0": "registration check that clears the shipyard's buy flag",
    # --- Map raster and files.
    "004a9d10": "BordersRestart: kicks off the political-border raster",
    "004a9d50": "the border raster's coarse-to-fine refine driver",
    "004c7400": "prefs file loader",
    "004c7dd0": "pilot file write",
    "004ce480": "GetResInfo: a resource's id, type and name",
}


def main():
    cited, cens, ctx = cited_in_code(), census(), doc_context()
    gaps = sorted(a for a in ctx
                  if a in cens and a not in cited and a not in NOT_PORTED
                  and a not in DEFERRED)

    groups = {}
    for a in gaps:
        groups.setdefault(ctx[a][0][0], []).append(a)

    L = []
    w = L.append
    w("/*")
    w(" * PE functions we know about and have not built.")
    w(" *")
    w(" * Generated by tools/ghidra/gen_unimplemented.py — do not hand-edit;")
    w(" * fix the docs it reads from and regenerate.")
    w(" *")
    w(" * Scope. The candidate set is every address a doc under docs/re/")
    w(" * describes that no source file cites. That is only truthful once")
    w(" * implemented functions carry their PE anchor (docs/re/CODE-ANNOTATION.md);")
    w(" * run the generator after an annotation pass, never before.")
    w(" *")
    w(" * The census holds ~2890 game functions. The great majority carry no")
    w(" * role beyond \"function at X, size N bytes\", and a stub whose comment")
    w(" * says nothing teaches nothing — so those are left out rather than")
    w(" * padded in.")
    w(" *")
    w(" * There are currently NO stubs. Every address our docs describe is")
    w(" * either implemented and carrying its anchor, or listed below with")
    w(" * the reason it is not. A stub was only ever a placeholder for an")
    w(" * address nobody had read; there are none of those left.")
    w(" *")
    w(" * Deliberately absent below: the platform layer. These are real PE")
    w(" * functions our docs name, but they are Toolbox, C runtime, Win32 or")
    w(" * the sound driver, and the port replaces that layer wholesale rather")
    w(" * than reimplementing it. Each was decompiled before it was ruled out.")
    for a in sorted(NOT_PORTED):
        w(" *   %s  %s" % (a, NOT_PORTED[a]))
    w(" *")
    w(" * Also absent, for a different reason: %d functions that ARE work but"
      % len(DEFERRED))
    w(" * cannot be written yet, because each needs runtime state or a")
    w(" * subsystem the engine does not have. They are listed here rather")
    w(" * than stubbed because a stub reading \"TODO: unknown\" teaches")
    w(" * nothing, and every one of these has been read. Building the thing")
    w(" * each one needs is what moves it out of this list.")
    for a in sorted(DEFERRED):
        w(" *   %s  %s" % (a, DEFERRED[a]))
    w(" */")
    w("#include \"nov_unimplemented.h\"")
    w("")
    w("#include <stdio.h>")
    w("")
    w("/*")
    w(" * Every stub funnels here. If this ever prints, something called a")
    w(" * function that was only ever a placeholder.")
    w(" *")
    w(" * PE: none — the reporting seam, not a ported function.")
    w(" */")
    w("void nov_unimplemented(const char *pe_addr, const char *what)")
    w("{")
    w("    fprintf(stderr, \"novengine: %s (PE %s) is not implemented\\n\",")
    w("            what, pe_addr);")
    w("}")
    w("")

    total = 0
    for doc in sorted(groups):
        w("/* " + "-" * 68)
        w(" * From %s" % doc)
        w(" */")
        w("")
        for a in groups[doc]:
            name, note = cens[a]
            hits = ctx[a]
            desc = tidy(hits[0][2])
            sig = ""
            m = re.search(r"Signature: ([^;]+);", note)
            if m:
                sig = m.group(1).strip()
            w("/*")
            w(" * %s" % (name if name != "FUN_%s" % a else "PE %s" % a))
            w(" *")
            line = ""
            for word in desc.split():
                if len(line) + len(word) + 1 > 68:
                    w(" * %s" % line)
                    line = word
                else:
                    line = (line + " " + word).strip()
            if line:
                w(" * %s" % line)
            if sig:
                w(" *")
                w(" * %s" % sig[:72])
            w(" *")
            w(" * TODO(RE): not implemented. See %s:%d." % (hits[0][0], hits[0][1]))
            w(" *")
            w(" * PE: FUN_%s — absent." % a)
            w(" */")
            w("void nov_unimpl_%s(void)" % a)
            w("{")
            w("    nov_unimplemented(\"%s\", \"%s\");" % (a, name))
            w("}")
            w("")
            total += 1

    text = "\n".join(L)

    if "--check" in sys.argv:
        cur = read(OUT) if os.path.exists(OUT) else ""
        if cur != text:
            print("src/nov_unimplemented.c is stale — regenerate")
            return 1
        print("src/nov_unimplemented.c up to date (%d stubs)" % total)
        return 0

    open(OUT, "w").write(text)
    hdr = os.path.join(ROOT, "include", "nov_unimplemented.h")
    H = ["#ifndef NOV_UNIMPLEMENTED_H", "#define NOV_UNIMPLEMENTED_H", "",
         "/*", " * Declarations for the stubs in src/nov_unimplemented.c.",
         " * Generated; see tools/ghidra/gen_unimplemented.py.", " */", "",
         "#ifdef __cplusplus", "extern \"C\" {", "#endif", "",
         "void nov_unimplemented(const char *pe_addr, const char *what);", ""]
    for doc in sorted(groups):
        for a in groups[doc]:
            H.append("void nov_unimpl_%s(void);" % a)
    H += ["", "#ifdef __cplusplus", "}", "#endif", "",
          "#endif /* NOV_UNIMPLEMENTED_H */", ""]
    open(hdr, "w").write("\n".join(H))
    print("wrote %d stubs across %d groups" % (total, len(groups)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
