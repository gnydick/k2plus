// SlotRefs — classify every reference to an attribute-string slot as READ
// (__Pyx_GetAttrStr) or WRITE (__Pyx_SetAttrStr), with the containing function.
// Used to locate where an attribute (e.g. probe_points) is *written* (the builder)
// vs merely read. Listing-level; run with -process -noanalysis (fast).
//
// Args: <outDir> <slotHex[:label]> ...
import java.io.*; import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class SlotRefs extends GhidraScript {
    @Override public void run() throws Exception {
        String[] a = getScriptArgs();
        if (a.length < 2) { printerr("usage: <outDir> <slotHex[:label]> ..."); return; }
        File outDir = new File(a[0]); outDir.mkdirs();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        final long SET = 0x000265b0L, GET = 0x00026ad8L;   // __Pyx_SetAttrStr / __Pyx_GetAttrStr (deliverable §10.4)
        Listing lst = currentProgram.getListing();
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();
        StringBuilder R = new StringBuilder();
        for (int i = 1; i < a.length; i++) {
            String[] kv = a[i].split(":");
            Address slot = sp.getAddress(kv[0]);
            String lbl = kv.length > 1 ? kv[1] : kv[0];
            R.append("== slot ").append(lbl).append(" @ ").append(slot).append(" ==\n");
            int reads=0, writes=0, unk=0;
            for (Reference r : iter(rm.getReferencesTo(slot))) {
                Address from = r.getFromAddress();
                Function f = fm.getFunctionContaining(from);
                String kind = "?", callTgt = "";
                Instruction cur = lst.getInstructionAt(from);
                int n = 0;
                while (cur != null && n < 12) {
                    if (cur.getFlowType().isCall()) {
                        for (Reference rr : cur.getReferencesFrom()) {
                            long t = rr.getToAddress().getOffset();
                            if (t == SET) kind = "WRITE";
                            else if (t == GET) kind = "READ";
                            if (callTgt.isEmpty()) callTgt = rr.getToAddress().toString();
                        }
                        if (!kind.equals("?")) break;
                    }
                    cur = cur.getNext(); n++;
                }
                if (kind.equals("WRITE")) writes++; else if (kind.equals("READ")) reads++; else unk++;
                R.append("  ").append(from).append("  ").append(kind)
                 .append("  (nextcall ").append(callTgt).append(")  in ")
                 .append(f==null?"?":f.getName()+"@"+f.getEntryPoint()).append("\n");
            }
            R.append("  -> reads=").append(reads).append(" writes=").append(writes).append(" unknown=").append(unk).append("\n\n");
        }
        File out = new File(outDir, "slotrefs.txt");
        try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out),"UTF-8"))) { w.write(R.toString()); }
        println("wrote " + out.getAbsolutePath());
    }
    private Iterable<Reference> iter(ReferenceIterator it){ List<Reference> l=new ArrayList<>(); while(it.hasNext()) l.add(it.next()); return l; }
}
