// Pre-analysis: create a function at every recomp fn_XXXXX entry listed in recomp_all.h.
// Usage (headless): -preScript DinoCreateFunctions.java <path to recomp_all.h>
// Mapping: recomp linear address L == Ghidra linear address (0x10000 + L) because the MZ loader's
// load segment is 0x1000 and the recomp addresses are offsets into the load image.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class DinoCreateFunctions extends GhidraScript {
  public static final long LOAD_BASE = 0x10000L;
  public static Address toGhidra(ghidra.program.model.listing.Program p, long linear) {
    // physical = load base + linear; real-mode segment 0x1000 + (linear >> 4), offset linear & 0xF
    long phys = LOAD_BASE + linear;
    return p.getAddressFactory().getDefaultAddressSpace().getAddress(phys);
  }
  public void run() throws Exception {
    String[] a = getScriptArgs();
    String hdr = a.length > 0 ? a[0] : "/workspace/dino-park-tycoon/repo/src/recomp/gen/recomp_all.h";
    Pattern pat = Pattern.compile("void fn_([0-9A-Fa-f]{5})\\(CPU");
    List<Long> entries = new ArrayList<>();
    for (String line : Files.readAllLines(Paths.get(hdr))) {
      Matcher m = pat.matcher(line);
      if (m.find()) entries.add(Long.parseLong(m.group(1), 16));
    }
    println("recomp entries: " + entries.size());
    int created = 0, existed = 0, failed = 0;
    for (long l : entries) {
      Address ad = toGhidra(currentProgram, l);
      if (getFunctionAt(ad) != null) { existed++; continue; }
      disassemble(ad);
      Object f = createFunction(ad, String.format("fn_%05X", l));
      if (f != null) created++; else { failed++; println("create failed at " + ad + " (linear " + Long.toHexString(l) + ")"); }
    }
    println("created=" + created + " existed=" + existed + " failed=" + failed);
  }
}
