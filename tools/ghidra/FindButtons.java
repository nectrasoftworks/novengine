// @category EVNova
import java.io.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.Address;

public class FindButtons extends GhidraScript {
  public void run() throws Exception {
    String[] needles = {
      "initializing buttons", "disposing buttons",
      "warning: button slide animation image has wrong dimensions"
    };
    ReferenceManager refmgr = currentProgram.getReferenceManager();
    File out = new File("/Users/slava/evnova/docs/re/decomp/BUTTON_XREFS.md");
    try (PrintWriter pw = new PrintWriter(out)) {
      pw.println("# Button system xrefs\n");
      for (String needle : needles) {
        pw.println("## `" + needle + "`\n");
        DataIterator it = currentProgram.getListing().getDefinedData(true);
        boolean found=false;
        while (it.hasNext()) {
          Data d = it.next();
          Object v = null;
          try { v = d.getValue(); } catch(Exception e) {}
          if (v==null || !v.toString().contains(needle)) continue;
          found=true;
          pw.println("- data @ `" + d.getAddress() + "`");
          ReferenceIterator refs = refmgr.getReferencesTo(d.getAddress());
          while (refs.hasNext()) {
            Reference r = refs.next();
            Function f = getFunctionContaining(r.getFromAddress());
            pw.println("  - `" + r.getFromAddress() + "` in `" +
              (f!=null?f.getName():"?") + "` (`" +
              (f!=null?f.getEntryPoint():"?") + "`)");
          }
        }
        if(!found) pw.println("- not found\n");
        pw.println();
      }
    }
    println("Wrote " + out);
  }
}
