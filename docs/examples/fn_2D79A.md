# fn_2D79A — take_random_species_from_pool (inferred)

Linear address 0x2D79A.

## Behavior

Far (retf), entry 28FF:47AA. No arguments. Local picked [bp-2], SI
saved. Stack check.

If ds:[0x6FDC] == 0, AX = 0. Otherwise i = rand() % count (fn_01B4D,
cwd, signed idiv), picked = pool[i] (ds:0xBF65 + 2 * i). If i is not the
last entry (i < count - 1, signed), fn_04FB8 moves the entries after i
down one slot: (count - i - 1) * 2 bytes from ds:0xBF67 + 2 * i to
ds:0xBF65 + 2 * i. Then count-- and AX = picked.

## Callers checked

setup_auction_scene (fn_2873B), far calls at linear 0x2886F and 0x288E4.

## Test

src/recomp/fn_2D79A_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. rand and fn_04FB8 are recording stubs; rand sometimes returns a value with the high bit set. Count is 0 in one case of six, otherwise 1..25, so the divisor is never zero or negative. Empty, last-entry and middle-entry paths covered. Unreachable: the divide-error path of the idiv (count is never 0 there, and |rand| / count fits in 16 bits for count >= 1).

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_2D79A shim, which the test does not call (and the divide-error branch of the idiv helper, unreachable for the tested counts).

## Deviations from original

None. The lifted body continues past its retf into fn_2D808 (0x2D808), which is a separate function with its own caller; no jump reaches that tail. It stays only in the commented lifted copy and the test's verbatim copy.

## Name

take_random_species_from_pool, inferred from behavior. fn_2D79A stays as a one-line shim in take_random_species_from_pool.c.
