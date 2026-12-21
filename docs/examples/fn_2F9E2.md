# fn_2F9E2 — copy_huge_words (inferred)

Linear address 0x2F9E2.

## Behavior

Near, entry 2EE1:0BD2. Register arguments: DS:SI source, ES:DI destination, DX:CX word count. ES, DS and BX saved.

Copies DX:CX words in chunks of 0x7FF8 words; after each chunk DS and ES advance by 0xFFF paragraphs and SI/DI are restored; then copies the remaining words.

## Test

src/recomp/fn_2F9E2_test.c, 4000 cases. Count 0, small, around 0x7FF8, one or two chunks plus rest, or random up to 0x18000. DF random; sometimes overlapping segments. No callees. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

copy_huge_words, inferred from behavior. fn_2F9E2 stays as a one-line shim in copy_huge_words.c.
