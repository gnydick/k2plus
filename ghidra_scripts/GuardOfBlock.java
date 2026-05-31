// GuardOfBlock — rigorous "what gates this read?" analysis for one function.
//
// Closes the kind of question textual decomp can't (goto-soup): given a target
// data reference (an attribute-string slot read) inside a function, compute which
// CONDITIONAL BRANCHES actually gate its execution — i.e. dominators of the target
// block whose successors do NOT all still reach the target. Those are the real
// guards; everything else is irrelevant control flow. Pure listing-level (CFG +
// dominators + reachability), so it needs only an analyzed program, no decompile.
//
// Args: <outDir> <funcHexAddr> <targetSlotHex> [namedSlotHex:label ...]
//   e.g. 000ddc1c 0015cfbc 0015cfb4:regional_switch 0015e5ac:isCalibrateFlg 0015d060:regional_pct 0015cfbc:high_low
//
// Output: <outDir>/guard_<func>.txt
import java.io.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.block.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class GuardOfBlock extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        if (a.length < 3) { printerr("usage: <outDir> <funcHex> <targetSlotHex> [slotHex:label ...]"); return; }
        File outDir = new File(a[0]); outDir.mkdirs();
        AddressFactory af = currentProgram.getAddressFactory();
        AddressSpace sp = af.getDefaultAddressSpace();
        Address funcAddr = sp.getAddress(a[1]);
        Address targetSlot = sp.getAddress(a[2]);
        LinkedHashMap<Long,String> named = new LinkedHashMap<>();
        for (int i = 3; i < a.length; i++) {
            String[] kv = a[i].split(":");
            named.put(sp.getAddress(kv[0]).getOffset(), kv.length > 1 ? kv[1] : kv[0]);
        }
        Function f = getFunctionAt(funcAddr);
        if (f == null) f = currentProgram.getFunctionManager().getFunctionContaining(funcAddr);
        if (f == null) { printerr("no function at " + a[1]); return; }

        StringBuilder R = new StringBuilder();
        R.append("== GuardOfBlock ==\nfunction: ").append(f.getName()).append(" @ ").append(f.getEntryPoint())
         .append("\ntarget slot: ").append(targetSlot).append(" (the read site we want guards for)\n\n");

        ReferenceManager rm = currentProgram.getReferenceManager();
        Listing lst = currentProgram.getListing();
        AddressSetView body = f.getBody();

        // ---- read sites of the target slot inside this function ----
        List<Address> targetReads = new ArrayList<>();
        for (Reference r : iter(rm.getReferencesTo(targetSlot))) {
            Address from = r.getFromAddress();
            if (body.contains(from)) targetReads.add(from);
        }
        R.append("target-slot read sites in function: ").append(targetReads).append("\n");
        if (targetReads.isEmpty()) { printerr("no in-function read of target slot"); write(outDir,f,R); return; }

        // ---- build basic-block CFG over the function body ----
        BasicBlockModel bbm = new BasicBlockModel(currentProgram);
        List<CodeBlock> blocks = new ArrayList<>();
        for (CodeBlockIterator it = bbm.getCodeBlocksContaining(body, monitor); it.hasNext(); )
            blocks.add(it.next());
        int n = blocks.size();
        HashMap<Address,Integer> idx = new HashMap<>();
        for (int i = 0; i < n; i++) idx.put(blocks.get(i).getFirstStartAddress(), i);
        R.append("basic blocks in function: ").append(n).append("\n");

        // successors / predecessors (intra-function only)
        List<List<Integer>> succ = new ArrayList<>(), pred = new ArrayList<>();
        for (int i = 0; i < n; i++){ succ.add(new ArrayList<>()); pred.add(new ArrayList<>()); }
        for (int i = 0; i < n; i++) {
            for (CodeBlockReferenceIterator di = blocks.get(i).getDestinations(monitor); di.hasNext(); ) {
                CodeBlockReference cr = di.next();
                Integer j = idx.get(cr.getDestinationAddress());
                if (j != null) { succ.get(i).add(j); pred.get(j).add(i); }
            }
        }
        int entry = idx.getOrDefault(blocks.get(0).getFirstStartAddress(), 0);
        // entry = block containing function entry point
        CodeBlock eb = bbm.getFirstCodeBlockContaining(f.getEntryPoint(), monitor);
        if (eb != null && idx.containsKey(eb.getFirstStartAddress())) entry = idx.get(eb.getFirstStartAddress());

        // target block (first read site)
        CodeBlock tb = bbm.getFirstCodeBlockContaining(targetReads.get(0), monitor);
        if (tb == null || !idx.containsKey(tb.getFirstStartAddress())) { printerr("target block not found"); write(outDir,f,R); return; }
        int target = idx.get(tb.getFirstStartAddress());
        R.append("entry block #").append(entry).append(" @ ").append(blocks.get(entry).getFirstStartAddress())
         .append("\ntarget block #").append(target).append(" @ ").append(tb.getFirstStartAddress()).append("\n\n");

        // ---- dominators (iterative bitset fixpoint) ----
        BitSet[] dom = new BitSet[n];
        for (int i = 0; i < n; i++){ dom[i] = new BitSet(n); if (i==entry){dom[i].set(entry);} else {dom[i].set(0,n);} }
        boolean changed = true; int guard=0;
        while (changed && guard++ < 1000) {
            changed = false;
            for (int b = 0; b < n; b++) {
                if (b == entry) continue;
                BitSet nd = null;
                for (int p : pred.get(b)) {
                    if (nd == null) { nd = (BitSet) dom[p].clone(); }
                    else nd.and(dom[p]);
                }
                if (nd == null) nd = new BitSet(n); // unreachable
                nd.set(b);
                if (!nd.equals(dom[b])) { dom[b] = nd; changed = true; }
            }
        }
        R.append("dominator fixpoint iterations: ").append(guard).append("\n");

        // ---- reverse reachability: blocks that can reach target (BFS over preds) ----
        BitSet canReach = new BitSet(n);
        ArrayDeque<Integer> q = new ArrayDeque<>(); canReach.set(target); q.add(target);
        while(!q.isEmpty()){ int b=q.poll(); for(int p: pred.get(b)) if(!canReach.get(p)){canReach.set(p); q.add(p);} }

        // ---- loop membership of target: does target reach itself? ----
        BitSet fwd = new BitSet(n); ArrayDeque<Integer> q2=new ArrayDeque<>();
        for(int s: succ.get(target)){ if(!fwd.get(s)){fwd.set(s); q2.add(s);} }
        while(!q2.isEmpty()){ int b=q2.poll(); for(int s: succ.get(b)) if(!fwd.get(s)){fwd.set(s); q2.add(s);} }
        boolean targetInLoop = fwd.get(target);
        R.append("target in loop (reaches itself): ").append(targetInLoop).append("\n\n");

        // ---- map every named-slot read to its block + dominator status ----
        R.append("== named-slot read sites (candidate guard variables) ==\n");
        HashMap<Integer,List<String>> slotReadBlock = new HashMap<>();
        for (Map.Entry<Long,String> e : named.entrySet()) {
            Address slot = sp.getAddress(Long.toHexString(e.getKey()));
            for (Reference r : iter(rm.getReferencesTo(slot))) {
                Address from = r.getFromAddress();
                if (!body.contains(from)) continue;
                CodeBlock cb = bbm.getFirstCodeBlockContaining(from, monitor);
                Integer bi = cb==null?null:idx.get(cb.getFirstStartAddress());
                String tag = e.getValue()+"@"+from+(bi==null?"":(" block#"+bi+(dom[target].get(bi)?" [DOMINATES target]":"")));
                R.append("  ").append(tag).append("\n");
                if (bi != null) slotReadBlock.computeIfAbsent(bi,k->new ArrayList<>()).add(e.getValue());
            }
        }

        // ---- the real guards: dominators of target whose successors don't all reach target ----
        R.append("\n== GUARDS (dominators of target with an escaping successor) ==\n");
        int realGuards = 0;
        // order dominators by their address for readability
        List<Integer> doms = new ArrayList<>();
        for (int b = dom[target].nextSetBit(0); b>=0; b=dom[target].nextSetBit(b+1)) if (b!=target) doms.add(b);
        doms.sort(Comparator.comparing(b->blocks.get(b).getFirstStartAddress()));
        for (int d : doms) {
            List<Integer> ss = succ.get(d);
            if (ss.size() < 2) continue; // not a branch
            int inR=0, outR=0; List<String> dirs = new ArrayList<>();
            for (int s : ss) { boolean reaches = (s==target)||canReach.get(s);
                if (reaches) inR++; else outR++;
                dirs.add("->#"+s+"@"+blocks.get(s).getFirstStartAddress()+(reaches?" (reaches target)":" (ESCAPES)")); }
            if (outR == 0) continue; // both reach target -> not a guard
            realGuards++;
            CodeBlock db = blocks.get(d);
            R.append("\nGUARD block #").append(d).append(" @ ").append(db.getFirstStartAddress())
             .append("  (").append(inR).append(" succ reach target, ").append(outR).append(" escape)\n");
            for (String dd : dirs) R.append("    ").append(dd).append("\n");
            // candidate tested attribute: named-slot read whose block dominates d
            R.append("    tested-attr candidates (named-slot read in a block that dominates this guard):\n");
            boolean any=false;
            for (Map.Entry<Integer,List<String>> se : slotReadBlock.entrySet())
                if (dom[d].get(se.getKey())) { R.append("      ").append(se.getValue()).append(" (read in block#").append(se.getKey()).append(")\n"); any=true; }
            if (!any) R.append("      (none of the named slots dominate this guard)\n");
            // tail disassembly of the guard block
            R.append("    tail disasm:\n");
            List<Instruction> ins = new ArrayList<>();
            for (Instruction in : lst.getInstructions(db, true)) ins.add(in);
            int from = Math.max(0, ins.size()-6);
            for (int k=from;k<ins.size();k++){ Instruction in=ins.get(k);
                StringBuilder rf=new StringBuilder();
                for(Reference rr: in.getReferencesFrom()){ String nm=named.get(rr.getToAddress().getOffset()); if(nm!=null) rf.append(" =>"+nm); }
                R.append("      ").append(in.getAddress()).append(": ").append(in.toString()).append(rf).append("\n"); }
        }
        R.append("\n== VERDICT ==\n");
        if (realGuards == 0)
            R.append("NO gating conditional dominates the target read -> the high_low read is reached UNCONDITIONALLY whenever the function executes to that point (modulo early return/exception). It is NOT gated by regional/isCalibrate/etc.\n");
        else
            R.append(realGuards).append(" real guard(s) found above; the target read executes only when those branch the 'reaches target' way. Cross-name via the tested-attr candidates.\n");

        write(outDir,f,R);
        println("GuardOfBlock done: "+realGuards+" guard(s). target loop="+targetInLoop);
    }

    private void write(File outDir, Function f, StringBuilder R) throws IOException {
        File out = new File(outDir, "guard_"+f.getName()+".txt");
        try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out),"UTF-8"))) { w.write(R.toString()); }
        println("wrote "+out.getAbsolutePath());
    }
    private Iterable<Reference> iter(ReferenceIterator it){ List<Reference> l=new ArrayList<>(); while(it.hasNext()) l.add(it.next()); return l; }
}
