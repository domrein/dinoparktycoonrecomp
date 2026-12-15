# Host re-check: fn_02FA6 (linear 0x2FA6)

The body in `src/recomp/dino_impl.c`. This is the playbook's host re-check
(decision 4), not a new rewrite. The body has been host C since `aae00f8`.
There is no lifted function under this name: `lift_full.py`'s overrides
skipped it, and the same bytes survive as unreachable tail of `fn_02E38`
in `src/recomp/gen/recomp_002.c` (lines 3795–3951). The fidelity test is
`src/recomp/fn_02FA6_test.c`, in `make test`.

The symbol is still `fn_02FA6`. The routine is Borland `_setargv`. It has
no earned name, so the status is `cleaned-verified`.

## Oracle

The image bytes at linear `0x2FA6` (file offset `0x77A6`) through the
`jmp word [0x7918]` at `0x30CB`. The next split is `fn_030CF` at `0x30CF`
(`56` push si). The span is `0x129` bytes. The prologue and the epilogue
below were checked against the image. The middle is the lifted tail,
which the test copies, plus the near helper `fn_03039` (image `0x3039`,
lifted as its own function at `recomp_002.c` lines 4004–4034). A second
copy of that helper sits in the tail after an unconditional jump and
never runs. The test keeps it, because it is part of the tail, and calls
the real `fn_03039`.

```
2fa6:  8f 06 18 79        pop    word [0x7918]
2faa:  8f 06 1a 79        pop    word [0x791A]
2fae:  8f 06 1c 79        pop    word [0x791C]
2fb2:  2e 8c 1e a4 2f     mov    cs:[0x2FA4], ds
2fb7:  89 36 1e 79        mov    [0x791E], si
2fbb:  89 3e 20 79        mov    [0x7920], di
2fbf:  fc                 cld
2fc0:  8e 06 7b 00        mov    es, [0x7B]
```

```
30a4:  2e 8e 1e a4 2f     mov    ds, cs:[0x2FA4]
30a9:  8b 36 1e 79        mov    si, [0x791E]
30ad:  8b 3e 20 79        mov    di, [0x7920]
30b1:  ff 36 1c 79        push   word [0x791C]
30b5:  ff 36 1a 79        push   word [0x791A]
30b9:  a1 12 79           mov    ax, [0x7912]
30bc:  a3 6b 00           mov    [0x6B], ax
30bf:  a1 16 79           mov    ax, [0x7916]
30c2:  a3 6f 00           mov    [0x6F], ax
30c5:  a1 14 79           mov    ax, [0x7914]
30c8:  a3 6d 00           mov    [0x6D], ax
30cb:  ff 26 18 79        jmp    word [0x7918]
```

Near call. The three pops take the return address into the `_INIT_`
walker, the ES that walker pushed, and the walker's own return to
startup. `ds:[0x7B]` is the PSP segment. Byte `ds:[0x7D]` is the DOS
major version. A major below 3 skips the environment scan and leaves
`argv[0]` an empty string. The command tail is the byte at PSP:`0x80`
plus the bytes at PSP:`0x81`, and the byte after the tail is `0x0D`.
The routine carves the strings and the pointer vector off SS, stores
argc at `ds:0x6B`, the vector offset at `ds:0x6D`, and the vector
segment (SS) at `ds:0x6F`, restores DS/SI/DI, pushes the two saved
words back, and jumps to the saved return address.

The abort path is `jmp 0x027A`. The lifter emitted that as
`recomp_dispatch(cpu, 0x27, 0xA)`. The test counts that call. It did
not fire.

`cs:[0x2FA4]` is the saved DS. The epilogue reads it back before the
jump, so a completed run returns with the caller's DS.

## Callers checked

No direct `fn_02FA6(` call. The one live caller is `fn_001ED`
(`recomp_000.c`), the `_INIT_` walker. Startup sets SI to `0x7B62` and
DI to `0x7B86` and near-calls it. The image record at DS:`0x7B74` is
`00 10 A6 2F 00 00`: near, priority `0x10`, target `0x2FA6`. The only
image occurrence of the bytes `A6 2F` is that record.

Before the near call the walker has pushed ES. Its own return to
startup is still under that word. Entry is three words. After the
callee returns, the walker pops ES and loops. It does not read AX, DX,
the ES register, or flags. The pop takes ES from the stack.

After the whole init walk, startup pushes `ds:0x73`, `ds:0x71`,
`ds:0x6F`, `ds:0x6D`, and `ds:0x6B` and far-calls `fn_0C6A6` (main).
Main copies `bp+6` into DI and sets SI to 1. The loop at
`L_fn_0C6A6_0001CA` indexes `argv[si]` while SI is less than DI. Index
0 is never visited. argc 0 and argc 1 both skip the loop.

An empty DOS tail makes the image set argc to 1 (the program name
only). The host leaves the BSS zero. Both skip the loop. A non-empty
tail would be walked by the image and ignored by the host. The port
does not pass DOS arguments.

## What the test compares

Three cases, DOS major 2, PSP segment `0x2000`, DGROUP `0x3020`, SS
`0x5000`. The planted frame is return IP `0x0210`, saved ES `0x3020`,
walker return `0x0142`.

| Case | Tail | Entry DF |
|---|---|---|
| empty | length 0, byte `0x0D` | clear |
| df | the same tail | set |
| arg | length 3, `" hi"` then `0x0D` | clear |

Both sides must leave DS, SI, and DI at their entry values, and the
word at the final SP must be the saved ES with the walker return above
it. The image must jump once, to `0000:0210`, and must not take the
abort. The host must not dispatch. The image argc is 1, or 2 for the
`" hi"` tail; `argv[0]` is an empty string, `argv[1]` is `"hi"` in the
arg case, and the vector ends with a null far pointer. The host leaves
`ds:0x6B`, `ds:0x6D`, and `ds:0x6F` at 0.

## Results

`fn_02FA6_test: 3 cases, argc-dev 3, argv-dev 3, sp-dev 3, jmp-dev 3, df-dev 1, es-dev 3, slot-dev 3, ax-dev 3, failures 0`.

The image vector sits at SS, four bytes above its final SP. The host
SP is entry+2.

## Deviations from original

The host body was not changed.

1. **argc and argv are left at 0.** The image writes `ds:0x6B`,
   `ds:0x6D`, and `ds:0x6F`. 3 cases. Startup passes those words to
   main. For an empty tail the image argc is 1 and the host argc is 0,
   and main's loop from index 1 runs for neither. The `" hi"` case is
   the one that would diverge: image argc 2, and main would read
   `argv[1]`.

2. **SP stays at entry+2.** The image carves the strings and the
   pointer vector off the stack, then re-pushes the saved ES and the
   walker return at that lower SP. 3 cases. The two continuation words
   are in the same order on both sides, so the walker's `pop es` and
   its own `ret` see the frame they pushed.

3. **The saved return address is not jumped to.** The image ends with
   `jmp word [0x7918]`. The host drops one near word and falls back to
   the caller. 3 cases. The running game uses the lifter's dummy return
   `0xFFFF` at that call, and a miss in `dispatch_near` drops that one
   word. Putting the image body back would pop three words and then
   dispatch `0xFFFF`.

4. **DF is left as the caller had it.** The image `cld`s. 1 case
   entered with DF set. The walker has no string instruction after the
   call.

5. **ES is left as the caller had it.** The image leaves ES equal to
   SS, the argv segment. 3 cases. The walker pops ES off the stack.

6. **`cs:[0x2FA4]` is left 0.** The image saves DS there and restores
   DS from it before the jump. 3 cases. The host never loads a PSP DS,
   so it has nothing to restore. The word is private to this routine.

7. **AX is left as the caller had it.** The image copies argc into AX
   (`mov ax, [0x7912]`) just before it stores `ds:0x6B`. 3 cases. The
   walker does not read AX. Startup reads the global.
