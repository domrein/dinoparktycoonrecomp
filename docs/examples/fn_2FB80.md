# fn_2FB80 (linear 0x2FB80)

Near routine in SEG_2EE1 at IP 0x0D70. It copies DX to AX, shifts that left by 5, stores the result at ds:[bx+0xC], shifts left once more, stores that at ds:[bx+0xA], then clears CF. The name `grant_file_pages` is inferred from the file-driver slot this fills. `fn_2FB80` stays the shim.

Ledger order 34 on origin/main (depth 0, 8 instructions, 0 direct callers, memory write, no port or interrupt).

## Behavior

Image at file offset 0x34380, 16 bytes, ending at `ret`. The next bytes are `fn_2FB90`.

```
8B C2             mov ax, dx
B1 05             mov cl, 5
D3 E0             shl ax, cl
89 47 0C          mov [bx+0xC], ax
D1 E0             shl ax, 1
89 47 0A          mov [bx+0xA], ax
F8                clc
C3                ret
```

No `push bp` and no stack argument. `mov` does not change flags. Exit flags are the second `shl`, with CF cleared by `clc` (OF, SF, ZF, PF, and AF stay). Near `ret` adds 2 to SP and does not write CS. AX ends as DX << 6. CL is 5. CH, DX, BX, and DS are unchanged.

ds:[bx+0xC] is DX << 5. ds:[bx+0xA] is DX << 6. The shifts stay shifts.

BX is the file-driver record. Its first five words are near entries in SEG_2EE1, and these two stores sit just after them:

| offset | word | role |
|---|---|---|
| 0x746E | 0x0DFD | `fn_2FC0D` |
| 0x7470 | 0x0D8B | `fn_2FB9B` |
| 0x7472 | 0x0D70 | this routine |
| 0x7474 | 0x0D80 | `fn_2FB90` |
| 0x7476 | 0x0E8C | `fn_2FC9C` |
| 0x7478 |  | the << 6 word (`[bx+0xA]`) |
| 0x747A |  | the << 5 word (`[bx+0xC]`) |

That record is driver index 1. ds:0x743A is a table of record pointers: index 0 is 0x744C (EMS; `fn_2FA1A` does the same two shifts after INT 67h AH=42h/43h), index 1 is 0x746E (this file record), index 2 is 0x7486 (XMS). The bytes at ds:0x745C are the device name `EMMXXXX0`.

## Callers checked

No direct near or far call. A near-call scan of SEG_2EE1 found none. The immediate `70 0D` occurs once, as the word above, not as a store or a `9A` call.

The live caller is indirect. `fn_2EE1A` (recomp_014.c:4587) loads a record from ds:[0x743A + index*2] and does `call word ds:[bx+0x4]`, which is this entry when the index is 1. Before the call it sets AX to 1 and DX from ss:[bp+8]. This routine ignores that AX and scales DX. After the call, `jb` reads CF. The next instructions load ds:[bx+0xC], shift it right by 5, and subtract that from the request. They do not read AX, BX, or ES from here, and the `shr` replaces the other flags.

ds:[bx+0xA] is read later, not by this caller: `fn_2F9C0` (recomp_014.c:6565) uses it as the end of a word scan, and `fn_2F984` (recomp_014.c:6517) shifts it right by 4.

A second `call word ds:[bx+0x4]` at recomp_014.c:4407 dispatches in SEG_2E79, so it is not this entry.

Dispatch can still enter, so the test compares the full CPU, the full memory image, and the event log.

## Test

`src/recomp/fn_2FB80_test.c`, 748 cases (648 directed, 100 random) on `src/recomp/test/harness.h`. Directed cases cover a zero count, a shift that sets CF and OF on the second `shl` (DX 0x400: the << 5 result is 0x8000, the << 6 result is 0, and `clc` leaves OF set), and a BX whose offsets wrap. Compared: every CPU field, the whole memory image, and the event log. `make test: 86/86 tests ran`. Headless boot (`SDL_VIDEODRIVER=dummy`, 15 s) loaded the image, set admission 500, and played 878 music events / 6646 ticks.

## Deviations from original

None. Both shifts stay shifts, and `clc` stays.

## Name

`grant_file_pages`, inferred from behavior. The body is `grant_file_pages` in `src/recomp/grant_file_pages.c:34`. `fn_2FB80` at line 49 is the shim. Dispatch is `{0x2FB80, grant_file_pages}`. Call sites stay on `fn_2FB80`.

The file driver reports success (CF clear) and records the whole request, which the caller reads back with `shr` 5. The EMS record's matching slot (`fn_2FA1A`) allocates pages and stores the same two scales.

## Open questions

- The names of the words at [bx+0xA] and [bx+0xC]. One is the request shifted left 6, the other shifted left 5; the caller recovers the request from the second.
- What the count in DX counts. The EMS twin treats the same shape as a page count (INT 67h AH=43h).
