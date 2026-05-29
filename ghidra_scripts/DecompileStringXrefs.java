// Find given ASCII strings in the program, locate every function that
// references them, and decompile those functions. Used to recover functions
// that weren't in the bulk decompile set (e.g. PrtouchApax._handle_resault,
// found via the "resault_prtouch_apax" / "espds" string xrefs).
//
// Args: <outDir> <string1> [string2 ...]
import java.io.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;

public class DecompileStringXrefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) { printerr("usage: <outDir> <string...>"); return; }
        File outDir = new File(args[0]); outDir.mkdirs();
        Memory mem = currentProgram.getMemory();
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();

        Set<Function> targets = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            String s = args[i];
            byte[] pat = s.getBytes("US-ASCII");
            Address found = mem.findBytes(currentProgram.getMinAddress(), pat, null, true, monitor);
            while (found != null) {
                println("string '" + s + "' @ " + found);
                // references to this string address
                ReferenceIterator it = rm.getReferencesTo(found);
                while (it.hasNext()) {
                    Reference r = it.next();
                    Function f = fm.getFunctionContaining(r.getFromAddress());
                    if (f != null) { targets.add(f); println("  ref from " + f.getName() + " @ " + f.getEntryPoint()); }
                }
                // also: pointers to the string may be in a data table; check refs to those pointers
                Address next = found.add(1);
                found = mem.findBytes(next, pat, null, true, monitor);
            }
        }
        println("decompiling " + targets.size() + " referencing functions...");
        DecompInterface ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions(); opts.setMaxPayloadMBytes(256);
        ifc.setOptions(opts); ifc.openProgram(currentProgram);
        for (Function f : targets) {
            File out = new File(outDir, f.getName() + "@" + f.getEntryPoint() + ".c");
            try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) {
                DecompileResults res = ifc.decompileFunction(f, 600, monitor);
                w.write("/* " + f.getName() + " @ " + f.getEntryPoint() + " */\n");
                w.write(res.decompileCompleted() ? res.getDecompiledFunction().getC()
                        : "/* decompile failed: " + res.getErrorMessage() + " */\n");
            }
            println("  wrote " + f.getName());
        }
        println("DecompileStringXrefs: done -> " + outDir.getAbsolutePath());
    }
}
