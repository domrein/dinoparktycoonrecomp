# Host re-check: fn_05BE8 (linear 0x05BE8)

The body in `src/recomp/dino_impl.c`. This is the playbook's host re-check
(decision 4), not a new rewrite. The body has been host C since `aae00f8`.
There is no lifted copy in git: `lift_full.py`'s overrides skipped it.
The fidelity test is `src/recomp/fn_05BE8_test.c`, in `make test`.

The symbol is still `fn_05BE8`. The dispatch entry points at it.

## Oracle

The 34 image bytes at linear `0x05BE8` (file offset `0xA3E8`), transcribed
into the test. The next split is `fn_05C0A`. The `retf` returns.

```
5be8:  55             push   bp
5be9:  8b ec          mov    bp, sp
5beb:  c4 5e 06       les    bx, [bp+0x6]
5bee:  26 c6 07 00    mov    byte es:[bx], 0
5bf2:  b8 a8 5b       mov    ax, 0x5ba8
5bf5:  50             push   ax
5bf6:  16             push   ss
5bf7:  8d 46 06       lea    ax, [bp+0x6]
5bfa:  50             push   ax
5bfb:  ff 76 0c       push   word [bp+0xc]
5bfe:  ff 76 0a       push   word [bp+0xa]
5c01:  8d 46 0e       lea    ax, [bp+0xe]
5c04:  50             push   ax
5c05:  e8 b5 c1       call   0x1dbd
5c08:  5d             pop    bp
5c09:  cb             retf
```

Far call. On entry SP addresses the return IP. Arguments, which match
`[bp+6]` after `push bp`:

| Slot | Meaning |
|---|---|
| sp+4 | destination offset |
| sp+6 | destination segment |
| sp+8 | format offset |
| sp+10 | format segment |
| sp+12 | first vararg, then the rest |

`retf` adds 4 to SP. The caller drops the argument bytes. The near call
is `fn_01DBD`. That core, still lifted in `recomp_002.c`, ends in
`ret 0xC`, which drops the six words this wrapper pushed. Its live path
`push es` / `pop es` puts back the ES this `les` stored, and its success
path returns the character count in AX.

The six words, last push first, are the varargs pointer, the format
offset, the format segment, the pointer to the destination on the stack,
SS, and `0x5BA8`. `fn_01DBD` loads the format with `les si, [bp+6]`
(image bytes `C4 76 06` at linear `0x1E2D`), which is the format far
pointer in that list.

## Callers checked

52 call sites, the ledger's caller count. Each one adds the argument
bytes to SP on the next instruction (`0x8` through `0x1C`). The
instruction after that does not read AX, DX, or ES. A scan of all 52
found no read of ES before the next call or an ES write, and no read of
AX or DX before a later instruction replaced them. The sites pass the
destination pointer to the next call, or they drop it. `add sp` replaces
the flags before any flag test.

The address is also the dispatch-table entry. A return IP of 0 or
`0xFFFF` does not dispatch.

## What the test compares

The destination bytes and AX on the host. AX is the character count, and
the bytes after the terminating NUL stay as they were. SP, SI, DI, BP,
DS, and SS. The argument words the caller still owns.

`fn_01DBD` is stubbed. The stub checks those six words and returns. The
lift must call it once per case. The host must not call it.

BX is the `les` destination. The wrapper uses it as the destination
offset, and no caller above reads it before its next load.

## Results

`fn_05BE8 fidelity: 18 cases, text-diff 17, es-diff 18, core-calls 18, failures 0`.

The host's destination matches the formatted text, including `%d`,
`%u`, `%x`, `%X`, `%c`, `%s`, `%ld`, `%lu`, a width, `%%`, and the
`%s: file not Found` shape. AX is that length. SP is entry+4. SI, DI,
BP, DS, and SS come back. The wrapper's six words are the ones listed
above. An empty format is a single NUL on both sides, which is why the
text differs in 17 cases rather than 18.

## Deviations from original

1. **The string is formatted here.** The image stores a NUL at the
   destination and near-calls `fn_01DBD`. The host writes the formatted
   text with the host C library and does not make that call. 18 calls
   on the transcribed wrapper, none on the host. 17 cases where the
   destination differs, because the stubbed core leaves the wrapper's
   NUL in place. Callers display that destination. The lifted core
   stays where it is; this re-check does not drive it. The comment in
   `dino_impl.c` named `src/test_sprintf.c`, which is not in the tree; it
   now points at `src/recomp/fn_05BE8_test.c`.

2. **ES is left as the caller had it.** The wrapper's `les` sets ES to
   the destination segment, and `fn_01DBD` saves that ES and pops it
   back before `ret 0xC`. The host never writes ES. 18 cases. No caller
   reads ES before its next call or an ES reload.
