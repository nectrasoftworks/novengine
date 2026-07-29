// Decompile named anchors to docs/re/decomp/*.c
// @category EVNova
// @description Headless export of key functions for novengine RE review

import java.io.BufferedWriter;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;

public class ExportAnchors extends GhidraScript {

	private static class Anchor {
		final String token;
		final String hint;

		Anchor(String token, String hint) {
			this.token = token;
			this.hint = hint;
		}
	}

	@Override
	public void run() throws Exception {
		File outDir = resolveOutDir();
		if (!outDir.isDirectory() && !outDir.mkdirs()) {
			printerr("Cannot create out dir: " + outDir);
			return;
		}
		println("Export dir: " + outDir.getAbsolutePath());

		List<Anchor> work = new ArrayList<>();
		String[] args = getScriptArgs();
		if (args != null && args.length > 0) {
			for (String a : args) {
				work.add(new Anchor(a, null));
			}
		}
		else {
			work.add(new Anchor("00457580", "TryLandOrDock"));
			work.add(new Anchor("00417600", "HandleShip"));
			work.add(new Anchor("004ce4d0", "LoadResourceMap"));
			work.add(new Anchor("00462410", "GetStellarSpriteSize"));
			work.add(new Anchor("00462390", "SpriteBoundWidth"));
			work.add(new Anchor("0046e910", "OutfitPrice"));
			work.add(new Anchor("0046e950", "OutfitMass"));
			work.add(new Anchor("0048ea70", "OutfitShopDialog"));
			work.add(new Anchor("004bd3c0", "ShipEconomyLoad"));
			work.add(new Anchor("004ca2c0", "DebugDumpFuel"));
		}

		DecompInterface decompiler = new DecompInterface();
		decompiler.openProgram(currentProgram);
		decompiler.setSimplificationStyle("decompile");

		StringBuilder index = new StringBuilder();
		index.append("# Decomp export from ").append(currentProgram.getName()).append("\n\n");
		index.append("| Token | Function | Entry | File |\n");
		index.append("|-------|----------|-------|------|\n");

		try {
			for (Anchor a : work) {
				Function func = resolveFunction(a.token);
				if (func == null) {
					println("MISS: " + a.token);
					index.append("| `").append(a.token).append("` | MISSING | — | — |\n");
					continue;
				}
				String entry = func.getEntryPoint().toString();
				String name = a.hint != null ? a.hint : func.getName();
				String safe = name.replaceAll("[^A-Za-z0-9_]+", "_");
				String fname = entry + "_" + safe + ".c";
				File path = new File(outDir, fname);
				println("Decompiling " + func.getName() + " @ " + entry + " -> " + path);

				String code = decompile(decompiler, func);
				try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(path)))) {
					pw.println("/*");
					pw.println(" * Auto-exported by tools/ghidra/ExportAnchors.java");
					pw.println(" * Program: " + currentProgram.getName());
					pw.println(" * Function: " + func.getName());
					pw.println(" * Entry: " + entry);
					pw.println(" * Hint: " + (a.hint != null ? a.hint : ""));
					pw.println(" * DO NOT paste into novengine — clean-room reference only.");
					pw.println(" */");
					pw.println();
					pw.print(code);
					if (!code.endsWith("\n")) {
						pw.println();
					}
				}
				index.append("| `").append(a.token).append("` | `").append(func.getName())
						.append("` | `").append(entry).append("` | `").append(fname)
						.append("` |\n");
			}
		}
		finally {
			decompiler.dispose();
		}

		writeStringXrefs(new File(outDir, "STRING_XREFS.md"));

		try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "INDEX.md")))) {
			pw.print(index.toString());
			pw.println();
			pw.println("Also see STRING_XREFS.md");
		}
		println("Done.");
	}

	private File resolveOutDir() {
		String env = System.getenv("NOV_GHIDRA_OUT");
		if (env != null && !env.isEmpty()) {
			return new File(env);
		}
		File[] candidates = new File[] {
			new File("docs/re/decomp"),
			new File("../docs/re/decomp"),
			new File("/Users/slava/evnova/docs/re/decomp"),
		};
		for (File c : candidates) {
			File parent = c.getParentFile();
			if (parent != null && (parent.isDirectory() ||
					(parent.getParentFile() != null && parent.getParentFile().isDirectory()))) {
				return c.getAbsoluteFile();
			}
		}
		return candidates[candidates.length - 1].getAbsoluteFile();
	}

	private Function resolveFunction(String token) {
		FunctionManager fm = currentProgram.getFunctionManager();
		try {
			String hex = token.trim();
			if (hex.startsWith("0x") || hex.startsWith("0X")) {
				hex = hex.substring(2);
			}
			Address a = currentProgram.getAddressFactory().getDefaultAddressSpace()
					.getAddress(Long.parseLong(hex, 16));
			Function f = fm.getFunctionAt(a);
			if (f == null) {
				f = fm.getFunctionContaining(a);
			}
			if (f != null) {
				return f;
			}
		}
		catch (Exception ignored) {
			// try name
		}
		for (Function f : fm.getFunctions(true)) {
			if (f.getName().equals(token)) {
				return f;
			}
		}
		return null;
	}

	private String decompile(DecompInterface decompiler, Function func) {
		DecompileResults res = decompiler.decompileFunction(func, 120, monitor);
		if (res == null || !res.decompileCompleted()) {
			String err = res != null ? res.getErrorMessage() : "null results";
			return "// Decompilation failed: " + err + "\n";
		}
		return res.getDecompiledFunction().getC();
	}

	private void writeStringXrefs(File path) throws Exception {
		String[] needles = new String[] {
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
		};
		ReferenceManager refmgr = currentProgram.getReferenceManager();
		try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(path)))) {
			pw.println("# String xrefs (headless export)");
			pw.println();
			for (String needle : needles) {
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
					}
				}
				if (!found) {
					pw.println("- (not found as defined string data)");
				}
				pw.println();
			}
		}
	}

	private static String dataAsString(Data d) {
		try {
			Object v = d.getValue();
			if (v == null) {
				return null;
			}
			return v.toString();
		}
		catch (Exception e) {
			return null;
		}
	}
}
