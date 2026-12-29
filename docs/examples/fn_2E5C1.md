# fn_2E5C1 — show_memory_error (inferred)

Linear address 0x2E5C1.

## Behavior

Far (retf), entry 2E5C:0001 (the lift sets cs = SEG_28FF). Frame of
0x70 bytes. Stack check. Arguments [bp+6]:[bp+8].

init_swap_file (fn_2E634) installs it as the memory manager error
handler: ds:[0x7434] = 1, ds:[0x7436] = 0x2E5C.

get_heap_stats (fn_2F603) fills three int32 locals: free [bp-4], largest
[bp-8], locked [bp-0xC]. sprintf (fn_05BE8) formats
"memory err %d at %ld... bytes=%ld maxblk=%ld lokd=%ld\n" (ds:0x70A8)
with ds:[0x7430], the argument, and the three longs into [bp-0x70].
fatal_exit (fn_0F4FE) prints it and exits. Then exit(1) (fn_01604) and
the epilogue follow.

## Callers checked

Indirect only: the error handler pointer ds:[0x7434] set by init_swap_file. No direct call or relocated far pointer targets it.

## Test

src/recomp/fn_2E5C1_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. get_heap_stats is a stub that writes scripted 32-bit values through its three pointer arguments. sprintf and exit are recording stubs. fatal_exit does not return in the game, so its stub records the call and leaves the run by longjmp (as in fn_19509_test). Unreachable: the exit(1) call and the epilogue after fatal_exit, which the game never reaches either.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_2E5C1 shim, which the test does not call. The exit(1) and epilogue after fatal_exit are unreachable in the game; the stub leaves by longjmp.

## Deviations from original

None.

## Name

show_memory_error, inferred from behavior. fn_2E5C1 stays as a one-line shim in show_memory_error.c.
