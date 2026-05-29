// Decompile one or more functions BY RAW ENTRY ADDRESS (plus their callees,
// depth-limited). Defines a function at the address if Ghidra didn't already,
// so it works for computed-call targets that show up as `func_0xXXXXXXXX`
// (e.g. a Cython __pyx_pf_ implementation tail-called by its __pyx_pw_ wrapper).
//
// Args: <outDir> <depth> <hexAddr...>   (Ghidra addresses, no 0x)
import java.io.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.*;

public class DecompileFuncAddr extends GhidraScript {
    DecompInterface ifc;
    Set<Long> done = new HashSet<>();
    File outDir;

    void dump(Function f, int depth) throws Exception {
        if (f == null || done.contains(f.getEntryPoint().getOffset())) return;
        done.add(f.getEntryPoint().getOffset());
        File out = new File(outDir, f.getName() + "@" + f.getEntryPoint() + ".c");
        DecompileResults res = ifc.decompileFunction(f, 1200, monitor);
        try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) {
            w.write("/* " + f.getName() + " @ " + f.getEntryPoint() + " (depth " + depth + ") */\n");
            w.write(res.decompileCompleted() ? res.getDecompiledFunction().getC()
                    : "/* decompile failed: " + res.getErrorMessage() + " */\n");
        }
        println("  wrote " + f.getName() + " @ " + f.getEntryPoint());
        if (depth <= 0 || !res.decompileCompleted()) return;
        HighFunction hf = res.getHighFunction();
        if (hf == null) return;
        FunctionManager fmgr = currentProgram.getFunctionManager();
        Iterator<PcodeOpAST> ops = hf.getPcodeOps();
        while (ops.hasNext()) {
            PcodeOpAST op = ops.next();
            if (op.getOpcode() == PcodeOp.CALL) {
                Address t = op.getInput(0).getAddress();
                Function cf = fmgr.getFunctionAt(t);
                if (cf == null) { try { cf = createFunction(t, null); } catch (Exception e) {} }
                if (cf != null) dump(cf, depth - 1);
            }
        }
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 3) { printerr("usage: <outDir> <depth> <hexAddr...>"); return; }
        outDir = new File(args[0]); outDir.mkdirs();
        int depth = Integer.parseInt(args[1]);
        ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions(); opts.setMaxPayloadMBytes(512);
        ifc.setOptions(opts); ifc.openProgram(currentProgram);
        AddressFactory af = currentProgram.getAddressFactory();
        for (int i = 2; i < args.length; i++) {
            long entry = Long.parseLong(args[i], 16) & ~1L;   // clear ARM thumb bit
            Address fa = af.getDefaultAddressSpace().getAddress(entry);
            Function f = currentProgram.getFunctionManager().getFunctionAt(fa);
            if (f == null) { f = createFunction(fa, null); }
            println("addr " + args[i] + " -> fn @ " + fa);
            dump(f, depth);
        }
        println("DecompileFuncAddr: done -> " + outDir.getAbsolutePath());
    }
}
