// Find UI-related string xrefs and decompile containing functions.
// @category EVNova
// @description Mission/bar/outfit dialog string anchors for UI RE

import java.io.BufferedWriter;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.Map;
import java.util.Set;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;

public class FindUiAnchors extends GhidraScript {

	private static final String[] NEEDLES = new String[] {
		"offering mission ",
		"refusing mission",
		"beginning mission",
		"Active missions:",
		"-The pay for having completed this mission is ",
		") has a bar but no bar description",
		") lacks landing description",
		") lacks description",
		") lacks outfit picture",
		") lacks shipyard picture",
		") lacks purchase description",
		"purchasing outfit",
		"selling outfit",
		"disposing dialog buffer",
		"loading mission data",
		"mission success",
		"aborting mission",
		"doing mission cargo pickup",
		"doing mission cargo dropoff",
	};

	@Override
	public void run() throws Exception {
		File outDir = resolveOutDir();
		if (!outDir.isDirectory() && !outDir.mkdirs()) {
			printerr("Cannot create out dir: " + outDir);
			return;
		}
		println("UI anchors out: " + outDir.getAbsolutePath());

		ReferenceManager refmgr = currentProgram.getReferenceManager();
		Map<String, Function> funcs = new LinkedHashMap<>();
		File report = new File(outDir, "UI_STRING_XREFS.md");

		try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(report)))) {
			pw.println("# UI string xrefs (mission / bar / shop dialogs)");
			pw.println();
			for (String needle : NEEDLES) {
				pw.println("## `" + needle.replace("`", "'") + "`");
				pw.println();
				boolean found = false;
				DataIterator it = currentProgram.getListing().getDefinedData(true);
				while (it.hasNext()) {
					Data d = it.next();
					String s = dataAsString(d);
					if (s == null || !s.contains(needle)) {
						continue;
					}
					found = true;
					Address addr = d.getAddress();
					pw.println("- data @ `" + addr + "`");
					ReferenceIterator refs = refmgr.getReferencesTo(addr);
					while (refs.hasNext()) {
						Reference r = refs.next();
						Address from = r.getFromAddress();
						Function f = getFunctionContaining(from);
						String fn = f != null ? f.getName() : "?";
						String fe = f != null ? f.getEntryPoint().toString() : "?";
						pw.println("  - xref from `" + from + "` in `" + fn + "` (`" + fe + "`)");
						if (f != null) {
							funcs.put(fe, f);
						}
					}
				}
				if (!found) {
					pw.println("- (not found as defined string data)");
				}
				pw.println();
			}
		}
		println("Wrote " + report);

		DecompInterface decompiler = new DecompInterface();
		decompiler.openProgram(currentProgram);
		decompiler.setSimplificationStyle("decompile");
		try {
			Set<String> done = new LinkedHashSet<>();
			for (Map.Entry<String, Function> e : funcs.entrySet()) {
				Function f = e.getValue();
				String entry = f.getEntryPoint().toString();
				if (!done.add(entry)) {
					continue;
				}
				String safe = f.getName().replaceAll("[^A-Za-z0-9_]+", "_");
				File path = new File(outDir, entry + "_" + safe + ".c");
				println("Decompile " + f.getName() + " @ " + entry);
				String code = decompile(decompiler, f);
				try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(path)))) {
					pw.println("/*");
					pw.println(" * Auto-exported by FindUiAnchors.java");
					pw.println(" * Function: " + f.getName());
					pw.println(" * Entry: " + entry);
					pw.println(" * DO NOT paste into novengine — clean-room reference only.");
					pw.println(" */");
					pw.println();
					pw.print(code);
				}
			}
		}
		finally {
			decompiler.dispose();
		}
		println("Done. Functions: " + funcs.size());
	}

	private File resolveOutDir() {
		String env = System.getenv("NOV_GHIDRA_OUT");
		if (env != null && !env.isEmpty()) {
			return new File(env);
		}
		return new File("/Users/slava/evnova/docs/re/decomp");
	}

	private String decompile(DecompInterface decompiler, Function func) {
		DecompileResults res = decompiler.decompileFunction(func, 180, monitor);
		if (res == null || !res.decompileCompleted()) {
			String err = res != null ? res.getErrorMessage() : "null results";
			return "// Decompilation failed: " + err + "\n";
		}
		return res.getDecompiledFunction().getC();
	}

	private static String dataAsString(Data d) {
		try {
			Object v = d.getValue();
			return v == null ? null : v.toString();
		}
		catch (Exception e) {
			return null;
		}
	}
}
