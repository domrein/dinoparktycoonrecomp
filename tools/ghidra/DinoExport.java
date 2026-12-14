// Post-analysis: decompile every function and write one file per function, index.md and all.c.
// Usage: -process DINOPARK.EXE -noanalysis -postScript DinoExport.java <outdir> <path to recomp_all.h>
// Output file names use the RECOMP linear address (fn_XXXXX.c); Ghidra physical = 0x10000 + linear.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class DinoExport extends GhidraScript {
  static final long LOAD_BASE = 0x10000L;
  public void run() throws Exception {
    String[] a = getScriptArgs();
    String out = a.length > 0 ? a[0] : "/workspace/dino-park-tycoon/ghidra-export";
    String hdr = a.length > 1 ? a[1] : "/workspace/dino-park-tycoon/repo/src/recomp/gen/recomp_all.h";
    Files.createDirectories(Paths.get(out));
    Set<Long> recomp = new HashSet<>();
    Pattern pat = Pattern.compile("void fn_([0-9A-Fa-f]{5})\\(CPU");
    for (String line : Files.readAllLines(Paths.get(hdr))) { Matcher m = pat.matcher(line); if (m.find()) recomp.add(Long.parseLong(m.group(1), 16)); }

    DecompInterface di = new DecompInterface();
    di.openProgram(currentProgram);
    TreeMap<Long, Function> funcs = new TreeMap<>();
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      long phys = f.getEntryPoint().getOffset();
      funcs.put(phys - LOAD_BASE, f);
    }
    StringBuilder index = new StringBuilder();
    StringBuilder all = new StringBuilder();
    index.append("# Ghidra decompile index for DINOPARK.EXE\n\n");
    index.append("Recomp linear address = Ghidra physical address - 0x10000 (MZ load segment 0x1000).\n");
    index.append("Source column: recomp = entry listed in recomp_all.h; ghidra-only = function Ghidra found that the recomp has no entry for.\n\n");
    index.append("| Linear | Ghidra seg:off | Ghidra name | Source | Status | Note |\n|---|---|---|---|---|---|\n");
    int ok = 0, partial = 0, failed = 0, nrec = 0, nrecok = 0, nrecpartial = 0, nrecfail = 0;
    for (Map.Entry<Long, Function> e : funcs.entrySet()) {
      long lin = e.getKey(); Function f = e.getValue();
      boolean isRec = recomp.contains(lin);
      String status, note = "", text;
      try {
        DecompileResults r = di.decompileFunction(f, 60, monitor);
        if (r == null || !r.decompileCompleted() || r.getDecompiledFunction() == null) {
          status = "failed"; note = r == null ? "null result" : String.valueOf(r.getErrorMessage()).replace('\n', ' ').replace('|', '/');
          text = "/* decompile failed: " + note + " */\n";
        } else {
          text = r.getDecompiledFunction().getC();
          status = "ok";
          String[] markers = {"halt_baddata", "Bad instruction", "bad instruction data", "Unable to track spacebase", "Treating indirect jump as call", "not settling", "overlaps instruction", "Unable to"};
          List<String> hit = new ArrayList<>();
          for (String mk : markers) if (text.contains(mk)) hit.add(mk);
          if (!hit.isEmpty()) { status = "partial"; note = String.join("; ", hit); }
        }
      } catch (Exception ex) { status = "failed"; note = ex.toString().replace('|','/'); text = "/* decompile exception: " + note + " */\n"; }
      switch (status) { case "ok": ok++; break; case "partial": partial++; break; default: failed++; }
      if (isRec) { nrec++; switch (status) { case "ok": nrecok++; break; case "partial": nrecpartial++; break; default: nrecfail++; } }
      String name = String.format("fn_%05X", lin);
      String h = String.format("/* %s.c: recomp linear 0x%05X, Ghidra %s (physical 0x%05X), Ghidra name %s, status %s, source %s */\n",
          name, lin, f.getEntryPoint(), lin + LOAD_BASE, f.getName(), status, isRec ? "recomp" : "ghidra-only");
      String body = h + text + "\n";
      Files.writeString(Paths.get(out, name + ".c"), body);
      all.append(body).append("\n");
      index.append(String.format("| 0x%05X | %s | %s | %s | %s | %s |\n", lin, f.getEntryPoint(), f.getName(), isRec ? "recomp" : "ghidra-only", status, note));
    }
    Files.writeString(Paths.get(out, "index.md"), index.toString());
    Files.writeString(Paths.get(out, "all.c"), all.toString());
    println(String.format("TOTAL functions=%d ok=%d partial=%d failed=%d | recomp entries listed=%d, exported=%d (ok=%d partial=%d failed=%d)", funcs.size(), ok, partial, failed, recomp.size(), nrec, nrecok, nrecpartial, nrecfail));
    // address verification dump: entry bytes of every function
    StringBuilder v = new StringBuilder();
    for (Map.Entry<Long, Function> e : funcs.entrySet()) {
      byte[] b = new byte[16];
      try { currentProgram.getMemory().getBytes(e.getValue().getEntryPoint(), b); } catch (Exception ex) { continue; }
      StringBuilder hx = new StringBuilder(); for (byte x : b) hx.append(String.format("%02x", x & 0xff));
      v.append(String.format("%05X %s %s\n", e.getKey(), e.getValue().getEntryPoint(), hx));
    }
    Files.writeString(Paths.get(out, "entry-bytes.txt"), v.toString());
  }
}
