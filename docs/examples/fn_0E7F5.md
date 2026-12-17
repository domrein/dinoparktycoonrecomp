# fn_0E7F5 (linear 0x0E7F5)

Cleaned body of the routine that loads picture N from a resource file into the work buffer ds:[0xA240], optionally hands its palette on, decodes it and optionally copies it to a far destination. The name load_picture is inferred from behavior. fn_0E7F5 stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 52 (ledger order 704, depth 11, category B): it ends with cmp di, 0xC8 (picture height against the screen height 200) on the no-driver path, whose flags reach the caller.

## Behavior

Far, C convention, seven words: [bp+6]:[bp+8] file name, [bp+0xA]:[bp+0xC] destination (null allowed), [bp+0xE] keep-width byte, [bp+0x10] palette byte, [bp+0x12] index. Locals: [bp-0x6A] message buffer, [bp-0x1A] size, [bp-0x16] offset, [bp-0x12] tag (5 bytes), [bp-0xC] length, [bp-0xA] width, [bp-8]:[bp-6] read pointer, [bp-4]:[bp-2] file. Stack check through fn_031FF; fn_0C4EE first when ds:[0x3F60] != 0.

file = fn_196CF(name, ds:0x3FBD); fn_19767(tag, 1, 4, file); fn_19801(file, index * 4 + 4 (dword), 0); fn_19767(offset, 4, 1, file); fn_19801(file, offset, 0). Tag == ds:0x410D: no more reads. Tag == ds:0x4112: fn_19767(size, 4, 1, file); read pointer = work buffer + 0xFDEC - size; fn_19767(pointer, size, 1, file). Else fn_05BE8(message, ds:0x4117, tag, name) and fn_0F4FE(message). fn_1972E(file).

width = *pointer++, height = *pointer++; fn_0EC2D(pointer) if the palette byte is set (push cs / call near); pointer += 0x300; width rounded up to even. fn_0E7C8(work buffer, keep ? 0xFFFF : original width, height). fn_0EA3E(pointer + 2, work buffer + 4, length word, 0, width). Destination non-null: fn_0E7C8(dest, original width, height) and fn_04FB8(dest + 4, work buffer + 4, width * height). No driver: cmp di, 0xC8 (flags only). The width written to the headers is the value before rounding ([bp-0xA]).

## Callers checked

- Ten callers (recomp_007.c 5654, recomp_008.c 651, recomp_011.c 874, recomp_012.c 905 and 6062, and others listed in the survey). The test compares all registers and flags, including the flags of the final compare.
- Dispatch table entry 0x0E7F5.

## Test

src/recomp/fn_0E7F5_test.c, 3000 cases on src/recomp/test/harness.h with fn_031FF and all twelve callees stubbed. Compared: every CPU field, the whole memory image (locals, tag terminator) and the event log.

## Deviations from original

None.

## Name

load_picture, inferred from behavior: indexed picture resource, palette and decode into the work buffer. DG_WORK_BUF (0xA240) is an inferred name. Callees keep their fn_ names (file I/O fn_196CF / fn_19767 / fn_19801 / fn_1972E look like fopen / fread / fseek / fclose).

## Open questions

- When the tag equals ds:[0x410D], the read pointer [bp-8] is never set here, so the width and height come from whatever the stack held; presumably that tag never occurs in the shipped data. Kept.
- Do any callers read the flags of the final cmp di, 0xC8? None checked here; preserved anyway.
