#!/usr/bin/env bash
# Regenerate the Ghidra pseudocode export for DINOPARK.EXE. Output stays OUTSIDE the repo.
# Needs: Ghidra 12.x (needs JDK 25), the original DINOPARK.EXE (never committed).
# Env (defaults in brackets):
#   GHIDRA_HOME   [/workspace/dino-park-tycoon/ghidra-install/ghidra_12.2_PUBLIC]
#   JAVA_HOME     [/usr/lib/jvm/java-25-openjdk-amd64]
#   EXE           [/workspace/dino-park-tycoon/game/dinopark/DINOPARK.EXE]
#   PROJECT_DIR   [/workspace/dino-park-tycoon/ghidra-project]
#   OUT           [/workspace/dino-park-tycoon/ghidra-export]
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO="$(cd "$HERE/../.." && pwd)"
GHIDRA_HOME="${GHIDRA_HOME:-/workspace/dino-park-tycoon/ghidra-install/ghidra_12.2_PUBLIC}"
export JAVA_HOME="${JAVA_HOME:-/usr/lib/jvm/java-25-openjdk-amd64}"
EXE="${EXE:-/workspace/dino-park-tycoon/game/dinopark/DINOPARK.EXE}"
PROJECT_DIR="${PROJECT_DIR:-/workspace/dino-park-tycoon/ghidra-project}"
OUT="${OUT:-/workspace/dino-park-tycoon/ghidra-export}"
HDR="$REPO/src/recomp/gen/recomp_all.h"
A="$GHIDRA_HOME/support/analyzeHeadless"
mkdir -p "$PROJECT_DIR" "$OUT"
# 1. import with the MZ loader, create a function at every recomp entry, auto-analyze
"$A" "$PROJECT_DIR" DinoPark -import "$EXE" -overwrite -loader MzLoader \
  -processor "x86:LE:16:Real Mode" -scriptPath "$HERE" \
  -preScript DinoCreateFunctions.java "$HDR"
# 2. decompile everything and write fn_XXXXX.c, index.md, all.c
"$A" "$PROJECT_DIR" DinoPark -process "$(basename "$EXE")" -noanalysis -scriptPath "$HERE" \
  -postScript DinoExport.java "$OUT" "$HDR"
