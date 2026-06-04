// Print the functions that CALL each given target address (callers), plus the
// call-site address. Use to walk UP a call graph (e.g. from a validated-frame
// helper to the dispatcher that calls it). Args: <hexAddr...>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.*;

public class FindCallers extends GhidraScript {
    @Override
    public void run() throws Exception {
        ReferenceManager rm = currentProgram.getReferenceManager();
        for (String a : getScriptArgs()) {
            long off = Long.parseLong(a.trim().replaceFirst("^0x", ""), 16) & ~1L;
            Address ta = toAddr(off);
            Function tf = getFunctionAt(ta);
            println(String.format("== callers of %s @ 0x%x ==",
                    tf == null ? "?" : tf.getName(), off));
            ReferenceIterator it = rm.getReferencesTo(ta);
            int n = 0;
            while (it.hasNext()) {
                Reference r = it.next();
                if (!r.getReferenceType().isCall() && !r.getReferenceType().isJump()
                        && r.getReferenceType() != RefType.DATA) continue;
                Address from = r.getFromAddress();
                Function cf = getFunctionContaining(from);
                println(String.format("  from 0x%x  (%s)  type=%s",
                        from.getOffset(),
                        cf == null ? "?" : (cf.getName() + "@0x" + Long.toHexString(cf.getEntryPoint().getOffset())),
                        r.getReferenceType().getName()));
                n++;
            }
            if (n == 0) println("  (no references found)");
        }
    }
}
