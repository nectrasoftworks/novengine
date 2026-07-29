// Export every function: address, name, size, signature, callees, strings, decomp excerpt.
// Usage (headless):
//   analyzeHeadless PROJECT_DIR PROJECT_NAME -process "EV Nova.exe" -noanalysis \
//     -scriptPath tools/ghidra -postScript ExportAllFunctionDocs.java OUT_DIR
// Or after import with analysis (omit -noanalysis on first import).

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.mem.MemoryAccessException;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;

import java.io.BufferedWriter;
import java.io.File;
import java.io.FileOutputStream;
import java.io.OutputStreamWriter;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public class ExportAllFunctionDocs extends GhidraScript {

	private static String esc(String s) {
		if (s == null) {
			return "";
		}
		return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n").replace("\r", "");
	}

	private static String hexAddr(Address a) {
		return String.format("%08x", a.getOffset());
	}

	@Override
	public void run() throws Exception {
		String outDirPath = System.getenv("NOV_GHIDRA_FUNDOC_OUT");
		if (outDirPath == null || outDirPath.isEmpty()) {
			String[] args = getScriptArgs();
			if (args != null && args.length > 0) {
				outDirPath = args[0];
			}
		}
		if (outDirPath == null || outDirPath.isEmpty()) {
			outDirPath = "/tmp/ghidra-fundoc";
		}
		File outDir = new File(outDirPath);
		outDir.mkdirs();
		File tsv = new File(outDir, "function-docs.tsv");
		File countFile = new File(outDir, "function-count.txt");

		DecompInterface decomp = new DecompInterface();
		decomp.openProgram(currentProgram);
		decomp.toggleCCode(true);
		decomp.toggleSyntaxTree(false);
		decomp.setSimplificationStyle("decompile");

		FunctionManager fm = currentProgram.getFunctionManager();
		int n = 0;
		try (BufferedWriter w = new BufferedWriter(
				new OutputStreamWriter(new FileOutputStream(tsv), StandardCharsets.UTF_8))) {
			w.write("address\tname\tsize\tthunk\texternal\tnamespace\tsignature\tcallees\tstrings\texcerpt\n");
			FunctionIterator it = fm.getFunctions(true);
			while (it.hasNext()) {
				Function f = it.next();
				Address entry = f.getEntryPoint();
				String addr = hexAddr(entry);
				String name = f.getName();
				long size = f.getBody() != null ? f.getBody().getNumAddresses() : 0;
				boolean thunk = f.isThunk();
				boolean external = f.isExternal();
				String ns = f.getParentNamespace() != null ? f.getParentNamespace().getName(true) : "Global";

				// callees
				List<String> callees = new ArrayList<>();
				Set<String> seen = new HashSet<>();
				if (!thunk) {
					for (Function c : f.getCalledFunctions(monitor)) {
						String cn = c.getName();
						if (seen.add(cn) && callees.size() < 24) {
							callees.add(cn);
						}
					}
				}

				// string refs: scan instructions in body for data refs to strings
				List<String> strs = new ArrayList<>();
				if (!thunk && f.getBody() != null) {
					InstructionIterator iit =
							currentProgram.getListing().getInstructions(f.getBody(), true);
					while (iit.hasNext() && strs.size() < 12) {
						Instruction insn = iit.next();
						Reference[] refs = insn.getReferencesFrom();
						if (refs == null) {
							continue;
						}
						for (Reference r : refs) {
							if (strs.size() >= 12) {
								break;
							}
							if (r == null || !r.getReferenceType().isData()) {
								continue;
							}
							Address to = r.getToAddress();
							Data d = currentProgram.getListing().getDataAt(to);
							if (d == null) {
								d = currentProgram.getListing().getDataContaining(to);
							}
							if (d != null && d.hasStringValue()) {
								Object v = d.getValue();
								if (v != null) {
									String s = v.toString();
									if (s.length() > 80) {
										s = s.substring(0, 80);
									}
									if (!s.isEmpty()) {
										strs.add(s);
									}
								}
							}
						}
					}
				}

				String signature = "";
				String excerpt = "";
				if (!thunk && !external) {
					try {
						DecompileResults res = decomp.decompileFunction(f, 30, monitor);
						if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
							signature = res.getDecompiledFunction().getSignature();
							String c = res.getDecompiledFunction().getC();
							if (c != null) {
								// Keep first ~1200 chars of decomp for role inference
								if (c.length() > 1200) {
									excerpt = c.substring(0, 1200);
								}
								else {
									excerpt = c;
								}
							}
						}
						else {
							excerpt = "DECOMPILE_FAILED";
						}
					}
					catch (Exception e) {
						excerpt = "DECOMPILE_EXCEPTION:" + e.getClass().getSimpleName();
					}
				}
				else if (thunk) {
					Function th = f.getThunkedFunction(true);
					excerpt = th != null ? ("thunk->" + th.getName() + "@" + hexAddr(th.getEntryPoint()))
							: "thunk";
					signature = "thunk";
				}

				w.write(addr);
				w.write('\t');
				w.write(esc(name));
				w.write('\t');
				w.write(Long.toString(size));
				w.write('\t');
				w.write(thunk ? "1" : "0");
				w.write('\t');
				w.write(external ? "1" : "0");
				w.write('\t');
				w.write(esc(ns));
				w.write('\t');
				w.write(esc(signature));
				w.write('\t');
				w.write(esc(String.join(",", callees)));
				w.write('\t');
				w.write(esc(String.join(" | ", strs)));
				w.write('\t');
				w.write(esc(excerpt));
				w.write('\n');
				n++;
				if (n % 200 == 0) {
					println("exported " + n);
				}
			}
		}
		try (BufferedWriter cw = new BufferedWriter(
				new OutputStreamWriter(new FileOutputStream(countFile), StandardCharsets.UTF_8))) {
			cw.write(Integer.toString(n));
			cw.write('\n');
		}
		decomp.dispose();
		println("ExportAllFunctionDocs: " + n + " functions -> " + tsv.getAbsolutePath());
	}
}
