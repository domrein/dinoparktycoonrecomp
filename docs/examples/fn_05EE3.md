# Decomp: fn_05EE3 (linear 0x05EE3), named `far_strlen_or_zero`

Applied to the tree. The cleaned body is in `src/recomp/far_strlen_or_zero.c` and is
linked into the game. The lifted body was removed from
`src/recomp/gen/recomp_004.c`; it stays in git history, verbatim in section (c)
below, in a comment above the cleaned code, and in the fidelity test
`src/recomp/fn_05EE3_test.c`. The address symbol `fn_05EE3` stays as a
one-line shim, so every existing call site is untouched; the dispatch entry
for 0x05EE3 points at `far_strlen_or_zero`.

This follows `docs/DECOMP_STRATEGY.md` and `todo.md`: docs first, then a
body commit (address name, cleaned body, fidelity test), then a separate name
commit.

## Why this function

- Leaf: 31 bytes, no calls, no interrupts, no ports, writes only its own stack words.
- The most-called of the five (50 lifted call sites), so a name helps many readers.

## (a) Original assembly

Source: the original `DINOPARK.EXE`, local only (not in the repo), image
loaded at linear 0. Disassembled with `objdump -D -b binary -m i8086 -M intel`.
Every instruction matches the trailing asm comments in the lifted code.

```
5ee3:  55               push   bp
5ee4:  8b ec            mov    bp,sp
5ee6:  57               push   di
5ee7:  c4 7e 06         les    di,DWORD PTR [bp+0x6]
5eea:  33 c0            xor    ax,ax
5eec:  3b 46 08         cmp    ax,WORD PTR [bp+0x8]
5eef:  75 04            jne    0x5ef5
5ef1:  3b c7            cmp    ax,di
5ef3:  74 0a            je     0x5eff
5ef5:  fc               cld
5ef6:  b9 ff ff         mov    cx,0xffff
5ef9:  f2 ae            repnz scas al,BYTE PTR es:[di]
5efb:  91               xchg   cx,ax
5efc:  f7 d0            not    ax
5efe:  48               dec    ax
5eff:  5f               pop    di
5f00:  5d               pop    bp
5f01:  cb               retf
```

## (b) Ghidra pseudocode

Ghidra 12.2 decompiler output for `DINOPARK.EXE` (Old-style DOS Executable (MZ) loader, x86:LE:16:Real Mode, default auto-analysis), function at Ghidra `1000:5ee3` = linear 0x05EE3. Pasted verbatim from the local export `ghidra-export/fn_05EE3.c` (not committed). See "Ghidra exports" in `docs/DECOMP_STRATEGY.md` for how it was generated and the address mapping.

```c
int __cdecl16far fn_05EE3(char *param_1)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  
  iVar5 = (int)((ulong)param_1 >> 0x10);
  pcVar4 = (char *)param_1;
  iVar2 = 0;
  if ((iVar5 != 0) || (pcVar4 != (char *)0x0)) {
    uVar3 = 0xffff;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar1 = pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (*pcVar1 != '\0');
    iVar2 = ~uVar3 - 1;
  }
  return iVar2;
}
```

### Ghidra vs the verified behavior

**Agrees with the verified behavior for AX, including the null test.** `iVar5` is the segment word and `pcVar4` the offset; both zero returns 0, otherwise the length with the same 0xFFFE for an unterminated 65535 bytes. The pointer check only treats 0000:0000 as null, which Ghidra's condition `(iVar5 != 0) || (pcVar4 != 0)` also shows.

What Ghidra misses, all of which the cleaned C preserves:

- **ES is left clobbered.** `les di, [bp+6]` loads ES with the pointer's segment and the function never restores it (only DI and BP are pushed). Ghidra does not show an ES side effect at all, and the cleaned C keeps it. This is the exact "ES clobbering" case; a reader of the Ghidra output would assume ES is unchanged.
- **CX out:** 0 for a non-null pointer (`xchg cx, ax` with AX = 0), unchanged for null. Not shown.
- **DF:** the function executes `cld` on the non-null path; Ghidra's code does not mention it. (Unlike the two functions above, this one does not depend on the caller's DF.)
- **Flags** (null path: the `cmp` equal flags; otherwise `dec ax` with CF kept) and the `retf` argument pop (SP + 4) are not shown.
- The far pointer is one `char *param_1`, split by casts (`(ulong)param_1 >> 0x10`).

## (c) Lifted recomp code, verbatim

From `src/recomp/gen/recomp_004.c` before the body commit:

```c
void fn_05EE3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05EE3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_05EE3_000012;  /* jne 0x0012 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_e(cpu)) goto L_fn_05EE3_00001C;   /* je 0x001C */
L_fn_05EE3_000012:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    cpu->ax = (uint16_t)(~cpu->ax);          /* not ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
L_fn_05EE3_00001C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
```

## Contract read from the lift

| Item | Behavior | Evidence |
|---|---|---|
| Input | far pointer at `[bp+6]` (offset) and `[bp+8]` (segment) | `les di, [bp+6]` |
| AX out | 0 for a null pointer (segment and offset both 0); else bytes before the first 0, or 0xFFFE when none of the 65535 bytes looked at is 0 | `xor ax, ax` / null test / scan / `xchg` / `not ax` / `dec ax` |
| CX out | unchanged for a null pointer; 0 otherwise | `xchg ax, cx` with AX = 0 |
| ES out | the pointer's segment (not restored) | `les`; ES is never pushed |
| DI, BP | saved and restored | pushes and pops |
| BX, DX, SI, DS, SS | unchanged | never written |
| DF | cleared when the pointer is not null; unchanged for null | `cld` after the null test |
| SP | +4 (`retf`); callers pop the argument | `retf`; callers `add sp, 4` or `pop cx` twice |
| Return | pops IP and CS; a real IP goes to `recomp_dispatch` | lifted `retf` |

### Flags on return

`xor ax, ax`'s flags are dropped: `cmp ax, [bp+8]` rewrites all six. Null pointer: the flags are those of `cmp ax, di` with both 0 (equal). Otherwise the scan's last compare, then `dec ax` (keeps CF). The segment word is read from the stack twice, by `les` and by `cmp`, and the cleaned code reads it twice too.

### Callers and what they observe

50 lifted direct call sites in `recomp_001.c` through `recomp_010.c`: near calls from segment 0 (with `push cs` to make a far frame) and far calls `call 0000:5EE3`. Spot-checked sites: `fn_0130F` pops the argument with two `pop cx` and uses AX (`inc ax`, `add si, ax`); `fn_0C6A6` does `add sp, 4` then `cmp ax, 1`. Both read AX and overwrite the flags.

## Name

`far_strlen_or_zero`: the length of the 0-terminated string at a far pointer, with 0 for a null pointer. Inferred from behavior; no symbols or debug info.

Paul authorized naming these five helpers on 2026-12-14, after the verified
body passed its fidelity test. The name is marked as inferred in the source
comment and in the log.

## (d) Cleaned C

The old lifted code is in `//` comments directly above the new code in
`src/recomp/far_strlen_or_zero.c`. Changes from the lift, each justified from the asm:

1. Pushes and pops of BP and DI kept; ES is not saved, as in the original.
2. `les di, [bp+6]` becomes two reads, offset then segment.
3. `xor ax, ax` becomes `cpu->ax = 0`; flags dropped (the next `cmp` rewrites all six).
4. `cmp ax, [bp+8]` / `jne` / `cmp ax, di` / `je` become `flags_cmp16` calls with an `is_null` result, in the same order, the second compare only when the first was equal. The segment word is re-read for the compare.
5. `cld` / `mov cx, 0xFFFF` / `repnz scasb` / `xchg ax, cx` / `not ax` / `dec ax` run only when not null, as the jump skips them. AX was 0, so CX ends 0.
6. The labels and gotos are gone; no label is referenced from outside.

No behavior was added, removed, or "improved".

## Verification

```
make test
```

`fn_05EE3: ok, 44736 cases` on Linux (clang). Same string inputs as fn_00AEA, including 614 null-pointer cases (0000:0000 with DF clear and set) and segment-0/offset-nonzero and offset-0/segment-nonzero pointers, which are scanned. Contract checks: AX equals the expected length (0 for null); SP delta +4. Mutation checks: dropping the CF restore failed 92 cases; treating null as not null failed 614.

`fn_05EE3_test.c` contains the lifted body copied verbatim (only the function
name differs) and calls the address symbol `fn_05EE3`, so after the name
commit it checks the shim and `far_strlen_or_zero` together. The game links the
cleaned body: `make -j8 bin/dinopark` builds on Linux.

## Readability experiment

`far_strlen_or_zero_plain(mem, seg, off)` in `src/recomp/examples/fn_05EE3_readable.c`, test `src/recomp/far_strlen_or_zero_plain_test.c` (written first). Name inferred. `far_strlen_or_zero_plain: ok, 3010 checks`. Not behavior-preserving, not linked into the game, nothing in dispatch points at it.

## Open questions

- Ghidra pseudocode is now in section (b); where it disagrees with the verified behavior is listed there. The lift stays the spec.
- Callers were spot-checked, not all 50; the cleaned code keeps every register and flag, so this does not change the result.
