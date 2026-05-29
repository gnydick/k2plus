// Two-phase Ghidra script for the prtouch_v3 wrapper RE pass:
//  Phase 1: enumerate every function in the program, dump (entry_addr,
//           resolved_name, is_thunk, is_external) so we can map every
//           FUN_xxxxxxxx in the existing decomp to its real CPython /
//           Cython runtime API name.
//  Phase 2: re-decompile the named function addresses passed on the
//           command line with an 1800-second budget — recovers the
//           Ghidra-timeout victims (e.g. FUN_000ddc1c that gave up at
//           300s in the previous run).
//
// Args: <outDir> [retryHexAddr...]
//   outDir       — directory for plt_imports_full.tsv + RETRY_*.c files
//   retryHexAddr — bare hex (no 0x prefix), e.g. `000ddc1c`. Optional.
//
// Output:
//   <outDir>/plt_imports_full.tsv          — every thunk → name
//   <outDir>/RETRY_<name>@<addr>.c         — one per retry address
//
// Designed to be invoked from scripts/ghidra_headless.bat after -import.
import java.io.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class DumpThunksAndRetryDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("usage: DumpThunksAndRetryDecomp <outDir> [retryHexAddr...]");
            return;
        }
        File outDir = new File(args[0]);
        outDir.mkdirs();

        // ----------------------------------------------------------- Phase 1: thunk dump
        File thunkFile = new File(outDir, "plt_imports_full.tsv");
        int total = 0, thunks = 0, externals = 0, emitted = 0;
        try (Writer w = new BufferedWriter(new OutputStreamWriter(
                new FileOutputStream(thunkFile), "UTF-8"))) {
            w.write("entry_addr\tresolved_name\tis_thunk\tis_external\tnotes\n");
            FunctionManager fm = currentProgram.getFunctionManager();
            FunctionIterator it = fm.getFunctions(true);
            while (it.hasNext()) {
                monitor.checkCanceled();
                Function f = it.next();
                total++;
                String name = f.getName();
                boolean isThunk = f.isThunk();
                boolean isExternal = f.isExternal();
                String entry = f.getEntryPoint().toString();
                String resolvedName = name;
                String notes = "";

                if (isThunk) {
                    thunks++;
                    Function thunked = f.getThunkedFunction(true);
                    if (thunked != null) {
                        resolvedName = thunked.getName();
                        if (thunked.getEntryPoint() != null) {
                            notes = "thunks->" + thunked.getEntryPoint();
                        }
                    }
                    ExternalLocation extLoc = f.getExternalLocation();
                    if (extLoc != null) {
                        if (extLoc.getLabel() != null) {
                            resolvedName = extLoc.getLabel();
                        }
                        if (extLoc.getLibraryName() != null) {
                            notes = "external@" + extLoc.getLibraryName();
                        }
                    }
                }
                if (isExternal) externals++;

                // Emit anything that looks like an external or has a
                // resolvable name; skip the bulk of plain FUN_xxxxxxxx
                // internal functions.
                if (isThunk || isExternal
                        || resolvedName.startsWith("Py")
                        || resolvedName.startsWith("__Pyx")
                        || resolvedName.startsWith("_Py")
                        || resolvedName.startsWith("PyOS")
                        || resolvedName.startsWith("PyImport")
                        || resolvedName.startsWith("PyMem")) {
                    w.write(entry + "\t" + resolvedName + "\t" + isThunk
                          + "\t" + isExternal + "\t" + notes + "\n");
                    emitted++;
                }
            }
        }
        println(String.format(
            "Phase 1: scanned %d functions, %d thunks, %d externals, %d emitted -> %s",
            total, thunks, externals, emitted, thunkFile.getAbsolutePath()));

        // ----------------------------------------------------------- Phase 2: retry decomp
        if (args.length < 2) {
            println("Phase 2: no retry addresses supplied — done.");
            return;
        }
        DecompInterface ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        // Default max payload is 50 MB; cmd_BED_MESH_CALIBRATE (FUN_000ddc1c)
        // overflows it ("Response buffer size exceeded" after ~859s — a buffer
        // limit, not a timeout). Bump well past the largest function so the
        // decompiler can return the full body.
        opts.setMaxPayloadMBytes(512);
        ifc.setOptions(opts);
        ifc.openProgram(currentProgram);
        AddressFactory addrFactory = currentProgram.getAddressFactory();
        FunctionManager fm2 = currentProgram.getFunctionManager();
        int timeoutSec = 1800;

        for (int i = 1; i < args.length; i++) {
            String addrStr = args[i];
            try {
                Address addr = addrFactory.getDefaultAddressSpace().getAddress(addrStr);
                Function f = fm2.getFunctionAt(addr);
                if (f == null) {
                    printerr("Phase 2: no function at " + addrStr);
                    continue;
                }
                String outName = "RETRY_" + f.getName() + "@"
                               + f.getEntryPoint() + ".c";
                File out = new File(outDir, outName);
                try (Writer w = new BufferedWriter(new OutputStreamWriter(
                        new FileOutputStream(out), "UTF-8"))) {
                    println("Phase 2: decompiling " + f.getName()
                          + " @ " + addr + " (budget " + timeoutSec + "s)...");
                    long start = System.currentTimeMillis();
                    DecompileResults res = ifc.decompileFunction(
                        f, timeoutSec, monitor);
                    long elapsed = (System.currentTimeMillis() - start) / 1000;
                    w.write("/* " + f.getName() + " @ " + f.getEntryPoint()
                          + " — " + timeoutSec + "s budget, took ~"
                          + elapsed + "s */\n");
                    if (!res.decompileCompleted()) {
                        String err = res.getErrorMessage();
                        w.write("/* decompile failed: " + err + " */\n");
                        println("  -> FAILED after " + elapsed + "s: " + err);
                    } else {
                        String body = res.getDecompiledFunction().getC();
                        w.write(body);
                        int lines = body.split("\n").length;
                        println("  -> OK after " + elapsed + "s ("
                              + lines + " lines)");
                    }
                }
            } catch (Exception e) {
                printerr("Phase 2: error processing " + addrStr
                       + ": " + e.getMessage());
            }
        }
        println("DumpThunksAndRetryDecomp: done.");
    }
}
