// Find instructions that use a given set of immediate constants, and summarize
// which functions reference the most distinct targets — to localize a protocol
// command dispatch (which compares the function_code byte against many opcodes).
// Args: <hexConst...>  e.g.  0xF7 0xA0 0xA1 0xA2 0xA3 0x55 0xFE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.scalar.Scalar;
import java.util.*;

public class ScanImmediates extends GhidraScript {
    @Override
    public void run() throws Exception {
        Set<Long> targets = new LinkedHashSet<>();
        for (String a : getScriptArgs()) targets.add(Long.decode(a.trim()));
        println("ScanImmediates: targets = " + targets);
        // per-function: which distinct targets it references, and a sample address
        Map<String, Set<Long>> byFn = new HashMap<>();
        Map<String, Long> fnAddr = new HashMap<>();
        InstructionIterator it = currentProgram.getListing().getInstructions(true);
        int hits = 0;
        while (it.hasNext()) {
            Instruction insn = it.next();
            for (int op = 0; op < insn.getNumOperands(); op++) {
                for (Object o : insn.getOpObjects(op)) {
                    if (o instanceof Scalar) {
                        long v = ((Scalar) o).getUnsignedValue() & 0xFFFFFFFFL;
                        if (targets.contains(v)) {
                            Function f = getFunctionContaining(insn.getAddress());
                            String key = (f == null) ? "?" : f.getName();
                            byFn.computeIfAbsent(key, k -> new TreeSet<>()).add(v);
                            if (f != null) fnAddr.put(key, f.getEntryPoint().getOffset());
                            println(String.format("  0x%08x  %-7s  imm=0x%02x  fn=%s@0x%x",
                                    insn.getAddress().getOffset(), insn.getMnemonicString(),
                                    v, key, f == null ? 0 : f.getEntryPoint().getOffset()));
                            hits++;
                        }
                    }
                }
            }
        }
        println("---- per-function distinct-target summary (dispatch floats to top) ----");
        List<String> fns = new ArrayList<>(byFn.keySet());
        fns.sort((a, b) -> byFn.get(b).size() - byFn.get(a).size());
        for (String f : fns) {
            Set<Long> s = byFn.get(f);
            StringBuilder sb = new StringBuilder();
            for (long v : s) sb.append(String.format("0x%02x ", v));
            println(String.format("  %2d targets  fn=%s@0x%x  { %s}",
                    s.size(), f, fnAddr.getOrDefault(f, 0L), sb.toString()));
        }
        println("ScanImmediates: done (" + hits + " hits across " + byFn.size() + " fns)");
    }
}
