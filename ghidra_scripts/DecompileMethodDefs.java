// Given PyMethodDef struct addresses, read the ml_meth function pointer
// (offset +4 on 32-bit) and decompile the target function plus the functions
// it directly calls (to reach the __pyx_pf_ impl behind the __pyx_pw_ wrapper).
// Recovers methods that weren't in the bulk decompile set (e.g.
// PrtouchApax._handle_resault), since Cython stores their impls behind
// relocated method tables rather than direct string xrefs.
//
// Args: <outDir> <methodDefHexAddr...>   (Ghidra addresses, no 0x)
import java.io.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.*;

public class DecompileMethodDefs extends GhidraScript {
    DecompInterface ifc;
    Set<Long> done = new HashSet<>();
    File outDir;

    void dump(Function f, int depth) throws Exception {
        if (f == null || done.contains(f.getEntryPoint().getOffset())) return;
        done.add(f.getEntryPoint().getOffset());
        File out = new File(outDir, f.getName() + "@" + f.getEntryPoint() + ".c");
        DecompileResults res = ifc.decompileFunction(f, 600, monitor);
        try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) {
            w.write("/* " + f.getName() + " @ " + f.getEntryPoint() + " (depth " + depth + ") */\n");
            w.write(res.decompileCompleted() ? res.getDecompiledFunction().getC()
                    : "/* decompile failed: " + res.getErrorMessage() + " */\n");
        }
        println("  wrote " + f.getName() + " @ " + f.getEntryPoint());
        if (depth <= 0 || !res.decompileCompleted()) return;
        // recurse into called functions (depth-limited) to reach the pf impl
        HighFunction hf = res.getHighFunction();
        if (hf == null) return;
        for (FunctionManager fmgr = currentProgram.getFunctionManager();;) {
            Iterator<PcodeOpAST> ops = hf.getPcodeOps();
            while (ops.hasNext()) {
                PcodeOpAST op = ops.next();
                if (op.getOpcode() == PcodeOp.CALL) {
                    Address t = op.getInput(0).getAddress();
                    Function cf = fmgr.getFunctionAt(t);
                    if (cf != null) dump(cf, depth - 1);
                }
            }
            break;
        }
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) { printerr("usage: <outDir> <methodDefHexAddr...>"); return; }
        outDir = new File(args[0]); outDir.mkdirs();
        ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions(); opts.setMaxPayloadMBytes(256);
        ifc.setOptions(opts); ifc.openProgram(currentProgram);
        AddressFactory af = currentProgram.getAddressFactory();
        Listing listing = currentProgram.getListing();
        for (int i = 1; i < args.length; i++) {
            Address mdef = af.getDefaultAddressSpace().getAddress(args[i]);
            // ml_meth = pointer at struct+4 (32-bit LE)
            int ptr = currentProgram.getMemory().getInt(mdef.add(4));
            long fn = ((long) ptr) & 0xffffffffL;
            // ARM thumb pointers have bit0 set; clear it for the function entry
            long entry = fn & ~1L;
            Address fa = af.getDefaultAddressSpace().getAddress(entry);
            println("methoddef " + args[i] + " -> ml_meth ptr 0x" + Long.toHexString(fn) + " -> fn @ " + fa);
            Function f = currentProgram.getFunctionManager().getFunctionAt(fa);
            if (f == null) { f = createFunction(fa, null); }
            dump(f, 2);
        }
        println("DecompileMethodDefs: done -> " + outDir.getAbsolutePath());
    }
}
