// Extract the Cython __pyx_string_tab from a stripped .so to recover the
// DAT_xxxxxx (PyObject* global slot) → identifier-string map.
//
// Cython 0.29.x layout for each entry on 32-bit ARM (~20 bytes):
//   { PyObject **target;  // 4B: pointer into .bss/.data (the DAT_xxxxxx slot)
//     const char  *s;     // 4B: pointer into .rodata (the actual C string)
//     Py_ssize_t   n;     // 4B: string length
//     const char  *enc;   // 4B: encoding (NULL for identifier strings)
//     char is_unicode, is_str, intern;   // 3B flags
//     // padding to 4B }
//
// So for every defined .rodata string, any data reference TO it sits at the
// `s` field of an entry; the `target` field is at (reference_addr - 4).
// We follow that pointer and emit (slot_addr, string).
//
// Args: <outputCsvPath>
import java.io.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;

public class ExtractCythonStringTab extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) { printerr("usage: ExtractCythonStringTab <out.tsv>"); return; }
        File outFile = new File(args[0]);
        File parent = outFile.getParentFile();
        if (parent != null) parent.mkdirs();

        Listing listing = currentProgram.getListing();
        Memory mem = currentProgram.getMemory();
        ReferenceManager rm = currentProgram.getReferenceManager();
        AddressFactory af = currentProgram.getAddressFactory();
        AddressSpace defSpace = af.getDefaultAddressSpace();

        int emitted = 0, scannedStrings = 0;
        try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(outFile), "UTF-8"))) {
            w.write("# slot_addr_hex\tstring_addr_hex\tlength\tstring\n");
            DataIterator it = listing.getDefinedData(true);
            while (it.hasNext()) {
                monitor.checkCanceled();
                Data d = it.next();
                if (d == null) continue;
                DataType dt = d.getDataType();
                String tname = dt.getName().toLowerCase();
                if (!(tname.contains("string") || tname.equals("char") || tname.equals("terminatedcstring"))) continue;
                Object value = d.getValue();
                String content;
                if (value instanceof String) content = (String) value;
                else continue;
                if (content == null || content.isEmpty()) continue;
                scannedStrings++;

                Address strAddr = d.getAddress();
                ReferenceIterator refs = rm.getReferencesTo(strAddr);
                while (refs.hasNext()) {
                    Reference ref = refs.next();
                    if (ref.isOffsetReference()) continue;
                    Address fromAddr = ref.getFromAddress();
                    Address slotRefAddr;
                    try { slotRefAddr = fromAddr.subtract(4); } catch (Exception e) { continue; }
                    int slotPtr;
                    try { slotPtr = mem.getInt(slotRefAddr); } catch (MemoryAccessException e) { continue; }
                    if (slotPtr == 0) continue;
                    // sanity: slotPtr must look like an address in the program
                    Address slotAddr;
                    try { slotAddr = defSpace.getAddress(slotPtr & 0xFFFFFFFFL); } catch (Exception e) { continue; }
                    if (!mem.contains(slotAddr)) continue;
                    // length sanity: 4 bytes after the str-ref should equal content.length()
                    int len;
                    try { len = mem.getInt(fromAddr.add(4)); } catch (Exception e) { continue; }
                    if (len != content.length()) continue;

                    String safe = content.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r");
                    w.write(String.format("0x%08x\t0x%08x\t%d\t%s%n",
                            slotPtr & 0xFFFFFFFFL,
                            strAddr.getOffset() & 0xFFFFFFFFL,
                            len, safe));
                    emitted++;
                }
            }
        }
        println("ExtractCythonStringTab: scanned " + scannedStrings + " strings, emitted " + emitted + " (slot,string) entries → " + outFile.getAbsolutePath());
    }
}
