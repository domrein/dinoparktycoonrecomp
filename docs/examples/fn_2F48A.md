# fn_2F48A — clear_block_header (inferred)

Linear address 0x2F48A.

## Behavior

Near (ret), entry 2EE1:077A. No arguments, no stack check. AX and CX saved and restored.

Resource memory manager helper: clears the 16-byte block header at ES:0000 (8 words, rep stosw from DI = 0, honoring DF). Callers fn_2ED17, fn_2EE1A, fn_2F30B, fn_2F33A and fn_2F6A1 point ES at a new block and then fill the header words.

Widescreen: none.

## Test

src/recomp/fn_2F48A_test.c, 4000 cases. No callees. ES varies, DF random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

clear_block_header, inferred from behavior. fn_2F48A stays as a one-line shim in clear_block_header.c.
