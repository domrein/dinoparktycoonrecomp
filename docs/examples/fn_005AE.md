# fn_005AE (linear 0x005AE)

Far routine in SEG_0000 at IP 0x05AE. It passes two stack words to Miles AIL service 0x070F: AX is 0x070F, BX is ss:[bp+6], CX is ss:[bp+8], then `int 0x66`. The name `ail_call_070F` is inferred from that service number. `fn_005AE` stays the shim.

Ledger order 37 on origin/main (depth 0, 9 instructions, 1 caller, no memory write, interrupt).

## Behavior

Image at file offset 0x4DAE, 18 bytes, ending at `retf`. The next bytes are `fn_005C0`.

```
55                push bp
8B EC             mov bp, sp
B8 0F 07          mov ax, 0x70F
8B 5E 06          mov bx, [bp+6]
8B 4E 08          mov cx, [bp+8]
CD 66             int 0x66
8B E5             mov sp, bp
5D                pop bp
CB                retf
```

Far frame: [bp+0] saved BP, [bp+2] return IP, [bp+4] return CS, [bp+6] the word copied to BX, [bp+8] the word copied to CX. `mov` does not change flags. `mov sp, bp` / `pop bp` / `retf` do not either, so the exit flags are whatever `int 0x66` left, and BP is the entry BP. `retf` pops IP and CS and does not write CS. Exit SP is entry SP plus 4. The two arguments stay on the stack.

`runtime16.c` treats int 0x66 as Miles AIL. Services other than 0x0704 and 0x068B return AX 0 and clear CF. 0x070F is one of those. This thunk does not special-case the answer.

## Callers checked

One far call, `9A AE 05 00 00`, at linear 0x08810. That is `fn_087F5` (recomp_005.c:2120). The caller pushes its own [bp+8] then [bp+6], so those words arrive as CX and BX. It then adds 4 to SP. It does not read AX. The `add` replaces the flags. A near-call scan of SEG_0000 found none. The immediate `AE 05` occurs once, and that hit is this call.

Dispatch can still enter, and the interrupt result comes back in the registers, so the test compares the full CPU, the full memory image, and the event log.

## Test

`src/recomp/fn_005AE_test.c`, 775 cases (675 directed, 100 random) on `src/recomp/test/harness.h`. The harness `int_handler` records the vector and AX, then BX, CX, DX, and DS, and returns scripted AX, BX, CX, DX, and CF. Directed cases cover both arguments, a wrapping stack (entry SP 0xFFFE), and a real return address that dispatches. Compared: every CPU field, the whole memory image, and the event log. `make test: 86/86 tests ran`. Headless boot (`SDL_VIDEODRIVER=dummy`, 15 s) loaded the image, set admission 500, and played 878 music events / 6646 ticks.

## Deviations from original

None. The service number stays 0x070F, and both arguments stay in BX and CX.

## Name

`ail_call_070F`, inferred from behavior. The body is `ail_call_070F` in `src/recomp/ail_call_070F.c:34`. `fn_005AE` at line 54 is the shim. Dispatch is `{0x005AE, ail_call_070F}`. Call sites stay on `fn_005AE`. Same shape as `ail_call_0703` (fn_00502) and `ail_call_0705` (fn_00530).

## Open questions

- What AIL service 0x070F does with BX and CX. The host answers it with AX 0. The one caller passes its own two stack words through and does not read the result.
