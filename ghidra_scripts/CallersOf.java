// For each function entry address given, list (and decompile) all CALLERS.
// Used to walk up from a path-getter thunk (e.g. one that returns
// &DAT_<material_option.json>) to the UI code that opens the file.
//
// Args: <outDir> <hexEntryAddr...>
import java.io.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class CallersOf extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) { printerr("usage: <outDir> <hexEntryAddr...>"); return; }
        File outDir = new File(args[0]); outDir.mkdirs();
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();
        AddressFactory af = currentProgram.getAddressFactory();

        Set<Function> callers = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            long off = Long.parseLong(args[i], 16) & ~1L;
            Address a = af.getDefaultAddressSpace().getAddress(off);
            Function tgt = fm.getFunctionAt(a);
            println("callers of " + (tgt != null ? tgt.getName() : "?") + " @ " + a + ":");
            ReferenceIterator it = rm.getReferencesTo(a);
            int n = 0;
            while (it.hasNext()) {
                Reference r = it.next();
                Function f = fm.getFunctionContaining(r.getFromAddress());
                println("  from " + r.getFromAddress() + " in " +
                        (f != null ? f.getName() + " @ " + f.getEntryPoint() : "(none)") +
                        " [" + r.getReferenceType() + "]");
                if (f != null) callers.add(f);
                n++;
            }
            if (n == 0) println("  (no callers)");
        }
        println("decompiling " + callers.size() + " callers...");
        DecompInterface ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions(); opts.setMaxPayloadMBytes(256);
        ifc.setOptions(opts); ifc.openProgram(currentProgram);
        for (Function f : callers) {
            File out = new File(outDir, f.getName() + "@" + f.getEntryPoint() + ".c");
            try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) {
                DecompileResults res = ifc.decompileFunction(f, 600, monitor);
                w.write("/* " + f.getName() + " @ " + f.getEntryPoint() + " */\n");
                w.write(res.decompileCompleted() ? res.getDecompiledFunction().getC()
                        : "/* decompile failed: " + res.getErrorMessage() + " */\n");
            }
            println("  wrote " + f.getName());
        }
        println("CallersOf: done -> " + outDir.getAbsolutePath());
    }
}
