// @category EVNova
import java.io.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;

public class FindDialogIds extends GhidraScript {
  public void run() throws Exception {
    File outDir = new File("/Users/slava/evnova/docs/re/decomp");
    File report = new File(outDir, "DIALOG_IDS.md");
    ReferenceManager rm = currentProgram.getReferenceManager();
    Set<Long> addrs = new LinkedHashSet<Long>();
    addrs.add(0x48ea70L);
    addrs.add(0x4aeda0L);
    addrs.add(0x4acac0L);
    addrs.add(0x442510L);
    addrs.add(0x4cf760L);
    addrs.add(0x4bd3c0L);
    Address ca = toAddr(0x004cf760L);
    for (Reference r : rm.getReferencesTo(ca)) {
      Function f = getFunctionContaining(r.getFromAddress());
      if (f != null) {
        addrs.add(Long.parseLong(f.getEntryPoint().toString(), 16));
      }
    }
    try (PrintWriter pw = new PrintWriter(report)) {
      pw.println("# Callers of FUN_004cf760 (create dialog DLOG+DITL)\n");
      for (Reference r : rm.getReferencesTo(ca)) {
        Function f = getFunctionContaining(r.getFromAddress());
        pw.println("- `" + r.getFromAddress() + "` in `" +
          (f != null ? f.getName() + "` (`" + f.getEntryPoint() + "`)" : "?)"));
      }
      pw.println("\n## Will decompile " + addrs.size() + " functions\n");
      for (Long o : addrs) {
        pw.println("- `" + String.format("%08x", o) + "`");
      }
    }
    DecompInterface di = new DecompInterface();
    di.openProgram(currentProgram);
    di.setSimplificationStyle("decompile");
    try {
      for (Long off : addrs) {
        Function f = getFunctionAt(toAddr(off.longValue()));
        if (f == null) {
          f = getFunctionContaining(toAddr(off.longValue()));
        }
        if (f == null) {
          continue;
        }
        String entry = f.getEntryPoint().toString();
        String safe = f.getName().replaceAll("[^A-Za-z0-9_]+", "_");
        File path = new File(outDir, entry + "_" + safe + ".c");
        println("Decompile " + entry + " -> " + path.getName());
        DecompileResults res = di.decompileFunction(f, 180, monitor);
        if (res == null || !res.decompileCompleted()) {
          continue;
        }
        try (PrintWriter pw = new PrintWriter(path)) {
          pw.println("/* FindDialogIds auto-export " + entry + " */");
          pw.println("/* DO NOT paste into novengine */");
          pw.print(res.getDecompiledFunction().getC());
        }
      }
    } finally {
      di.dispose();
    }
    println("Done report " + report);
  }
}
