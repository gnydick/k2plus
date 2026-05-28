// Headless decompiler: writes one .c per function to an output dir.
// Args: <outputDir> [funcNameSubstr1 funcNameSubstr2 ...]
// If name filters are given, only functions whose name contains any filter are emitted.
// Unlike DecompileAllToFolder.java this takes the dir as a script arg (no GUI prompt).
import java.io.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;

public class HeadlessDecompile extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) { printerr("usage: HeadlessDecompile <outDir> [nameFilter...]"); return; }
        File outDir = new File(args[0]);
        outDir.mkdirs();
        String[] filters = new String[Math.max(0, args.length - 1)];
        for (int i = 1; i < args.length; i++) filters[i-1] = args[i];

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);

        Listing listing = currentProgram.getListing();
        FunctionIterator funcs = listing.getFunctions(true);
        int count = 0, emitted = 0;
        while (funcs.hasNext()) {
            monitor.checkCanceled();
            Function f = funcs.next();
            count++;
            String name = f.getName();
            if (filters.length > 0) {
                boolean match = false;
                for (String flt : filters) if (name.contains(flt)) { match = true; break; }
                if (!match) continue;
            }
            File outFile = new File(outDir, name + "@" + f.getEntryPoint() + ".c");
            try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(outFile), "UTF-8"))) {
                DecompileResults res = ifc.decompileFunction(f, 300, monitor);
                w.write("/* " + name + " @ " + f.getEntryPoint() + " */\n");
                if (!res.decompileCompleted()) {
                    w.write("/* decompile failed: " + res.getErrorMessage() + " */\n");
                } else {
                    w.write(res.getDecompiledFunction().getC());
                }
                emitted++;
            }
        }
        println("HeadlessDecompile: scanned " + count + " functions, emitted " + emitted + " to " + outDir.getAbsolutePath());
    }
}
