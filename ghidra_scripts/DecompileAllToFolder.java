import java.io.*;
import java.util.*;

import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.util.exception.CancelledException;

public class DecompileAllToFolder extends GhidraScript {

    @Override
    public void run() throws Exception {
        Program program = currentProgram;
        if (program == null) {
            printerr("No program open.");
            return;
        }

        File outDir = askDirectory("Select output folder", "Choose");
        println("Writing decompilation to: " + outDir.getAbsolutePath());

        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(program);

        // Optional: tweak options
        DecompileOptions options = new DecompileOptions();
        ifc.setOptions(options);

        // Timeout per function (seconds)
        int timeoutSeconds = 30;

        Listing listing = program.getListing();
        FunctionIterator funcs = listing.getFunctions(true);

        int count = 0;
        while (funcs.hasNext()) {
            monitor.checkCanceled();
            Function f = funcs.next();
            count++;

            String safeName = sanitizeFileName(f.getName(true));
            File outFile = new File(outDir, safeName + ".c");

            try (Writer w = new BufferedWriter(new OutputStreamWriter(
                    new FileOutputStream(outFile), "UTF-8"))) {

                DecompileResults res = ifc.decompileFunction(f, timeoutSeconds, monitor);
                if (!res.decompileCompleted()) {
                    w.write("/* Decompile failed for " + f.getName(true) + " */\n");
                    if (res.getErrorMessage() != null) {
                        w.write("/* Error: " + res.getErrorMessage() + " */\n");
                    }
                    continue;
                }

                DecompiledFunction df = res.getDecompiledFunction();
                String c = df.getC();

                w.write("/* Function: " + f.getName(true) + " */\n");
                w.write(c);
                w.write("\n");
//            } catch (CancelledException ce) {
//                throw ce;
            } catch (Exception e) {
                // keep going, but record issue
                try (Writer w = new BufferedWriter(new OutputStreamWriter(
                        new FileOutputStream(outFile), "UTF-8"))) {
                    w.write("/* Exception decompiling " + f.getName(true) + " */\n");
                    w.write("/* " + e.toString() + " */\n");
                }
            }
        }

        println("Done. Decompilation attempted for " + count + " functions.");
    }

    private static String sanitizeFileName(String s) {
        return s.replaceAll("[\\\\/:*?\"<>|\\s]+", "_");
    }
}
