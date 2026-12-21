# fn_1B51C — detect_tandy_bios (inferred)

Linear address 0x1B51C.

## Behavior

Far, entry 1A4E:0ACE (called with push cs / near calls). No arguments.
ES is saved. No stack check.

Scans the ROM BIOS F000:C000 .. F000:FFEF (CX = 0x3FF0) for 'T':
  - repnz scasb; if no 'T' is left, AL = 0;
  - otherwise compare the 4 bytes after the 'T', each OR 0x20, with
    the 4 bytes "andy" at ds:0x5844 (read from the image), counting
    mismatches in AH;
  - no mismatch: AL = 0xFF ("Tandy" found);
  - else loop (CX--) and scan on; when CX reaches 0, AL = 0.
The video detection routines fn_1B2AC and fn_1B55B call it and treat
AL != 0 as Tandy.

Widescreen: none.

## Test

src/recomp/fn_1B51C_test.c, 4000 cases. No arguments. The ROM area F000:C000..FFFF is filled with random bytes without 'T'; on some cases a mixed-case "Tandy" is planted, on others "T" followed by other letters, on others both, and sometimes 'T' is the last scanned byte. ds:0x5844 holds "andy". The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

detect_tandy_bios, inferred from behavior. fn_1B51C stays as a one-line shim in detect_tandy_bios.c.
