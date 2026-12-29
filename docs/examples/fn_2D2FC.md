# fn_2D2FC — format_count_or_article (inferred)

Linear address 0x2D2FC.

## Behavior

Far (retf), entry 28FF:430C. check_dino_escapes (fn_2D380) calls it
three times with push cs / near call, passing destination far pointer
[bp+6]:[bp+8], species name far pointer [bp+0xA]:[bp+0xC] and count
[bp+0xE]. SI is saved. Stack check.

If count == 1, article_for_noun (fn_17E0D) picks "a" or "an" for the
species name and sprintf (fn_05BE8) writes it to dest. Otherwise itoa
(fn_04E4F) writes the count in decimal (base 10) to dest.

## Callers checked

check_dino_escapes, near calls at linear 0x2D3F8, 0x2D55E and 0x2D6AD (each preceded by push cs).

## Test

src/recomp/fn_2D2FC_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. article_for_noun, sprintf and itoa are recording stubs. The count is 1 in a third of the cases, otherwise 0..20 or random. Both return paths and both stack-check outcomes are covered.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_2D2FC shim, which the test does not call.

## Deviations from original

None.

## Name

format_count_or_article, inferred from behavior. fn_2D2FC stays as a one-line shim in format_count_or_article.c.
