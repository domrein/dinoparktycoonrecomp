# Ghidra export tools

Regenerates Ghidra decompiler pseudocode for `DINOPARK.EXE`, one file per
recomp function. The output (`ghidra-export/`) and the Ghidra project hold
decompiled game code and stay out of the repo. The scripts here contain no game
code.

```
tools/ghidra/run.sh        # see the header for GHIDRA_HOME, JAVA_HOME, EXE, PROJECT_DIR, OUT
```

- `DinoCreateFunctions.java`: pre-analysis script. Creates a function at every
  `fn_XXXXX` entry in `src/recomp/gen/recomp_all.h`.
- `DinoExport.java`: post-analysis script. Decompiles every function (60 s limit
  each) and writes `fn_XXXXX.c`, `index.md`, `all.c` and `entry-bytes.txt`.

Mapping: recomp linear L = Ghidra physical `0x10000 + L` (load segment 0x1000).
Details: `docs/DECOMP_STRATEGY.md`, "Ghidra exports".
