// PRE-analysis seed for a raw Cortex-M image loaded at its true base.
// Reads the vector table at program base (word0=MSP, word1=Reset, word2+=handlers),
// disassembles + creates a function at each handler address (Thumb, low bit cleared),
// and marks Reset as an entry point — so auto-analysis has real entry points to
// propagate from. No args. Run as -preScript so analysis follows the seeds.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;

public class SeedCortexMVectors extends GhidraScript {
    @Override
    public void run() throws Exception {
        Address base = currentProgram.getMinAddress();
        long b = base.getOffset();
        long end = currentProgram.getMaxAddress().getOffset();
        Memory mem = currentProgram.getMemory();
        int created = 0;
        // word 0 is the initial SP; words 1.. are handler addresses. GD32F303 has
        // ~60 IRQs, so the table is well under 128 entries. Stop at out-of-range.
        for (int i = 1; i < 128; i++) {
            Address ve = toAddr(b + 4L * i);
            if (ve.getOffset() >= end) break;
            int word;
            try { word = mem.getInt(ve); } catch (Exception e) { break; }
            if (word == 0) continue;                       // reserved slot
            long h = (word & 0xFFFFFFFFL) & ~1L;           // clear Thumb bit
            if (h < b || h >= end) continue;               // not a handler in this image
            Address ha = toAddr(h);
            try {
                disassemble(ha);
                if (getFunctionAt(ha) == null) createFunction(ha, null);
                created++;
            } catch (Exception e) { /* skip bad slot */ }
        }
        int reset = mem.getInt(toAddr(b + 4));
        Address ra = toAddr((reset & 0xFFFFFFFFL) & ~1L);
        disassemble(ra);
        if (getFunctionAt(ra) == null) createFunction(ra, "reset_handler");
        currentProgram.getSymbolTable().addExternalEntryPoint(ra);
        println("SeedCortexMVectors: seeded " + created + " handlers; reset @ " + ra
                + " (base " + base + ")");
    }
}
