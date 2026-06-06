// Find every function that references one or more DATA addresses (e.g. the
// global path-table slots DAT_0200ad6c = material_option.json) and decompile
// them. Unlike DecompileStringXrefs, the target is an address, not string bytes.
//
// Args: <outDir> <hexAddr...>   (Ghidra addresses, no 0x)
import java.io.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class DecompileDataXrefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) { printerr("usage: <outDir> <hexAddr...>"); return; }
        File outDir = new File(args[0]); outDir.mkdirs();
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();
        AddressFactory af = currentProgram.getAddressFactory();

        Set<Function> targets = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            long off = Long.parseLong(args[i], 16);
            Address a = af.getDefaultAddressSpace().getAddress(off);
            println("data @ " + a + " refs:");
            ReferenceIterator it = rm.getReferencesTo(a);
            int n = 0;
            while (it.hasNext()) {
                Reference r = it.next();
                Function f = fm.getFunctionContaining(r.getFromAddress());
                String fn = (f != null) ? (f.getName() + " @ " + f.getEntryPoint()) : "(no func)";
                println("  from " + r.getFromAddress() + " in " + fn + " [" + r.getReferenceType() + "]");
                if (f != null) targets.add(f);
                n++;
            }
            if (n == 0) println("  (no references found)");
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
        println("DecompileDataXrefs: done -> " + outDir.getAbsolutePath());
    }
}
