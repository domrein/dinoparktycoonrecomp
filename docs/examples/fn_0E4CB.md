# fn_0E4CB — load_unc_level_entries (inferred)

Linear address 0x0E4CB.

## Behavior

Far, entry 0D88:0C4B; reached by a near call from load_view_level (fn_0D885) that pushes CS and 0xFFFF, when the level's 4-byte tag is "UNC" (ds:0x407C) rather than "LZST" or "LZSP". Argument: file handle ss:[bp+6]:[bp+8] (far). BP, SI, DI saved; 8 bytes of locals: entry index [bp-2], record cursor [bp-6]:[bp-4] (far), record length [bp-8]. Stack check.

The uncompressed counterpart of load_level_entries (fn_0DD23):
- for [bp-2] = ds:[0xA0E2] while [bp-2] <= ds:[0xA0E0] (signed): load_sprite_control(handle, ds:0x57C + [bp-2] * 0x19) (fn_0E359, near); [bp-2]++;
- if the level's word ds:0xA1C8[count ds:[0x3F60]] (object data size) is not 0:
  - ds:0xA1AA[count] = ds:[0x580C];
  - handle = alloc_handle(size + 0x10, 0, 0x20, 0, 0) (fn_2EF2B), stored in ds:0xA0E4 + count*4;
  - pointer = lock_handle(handle) (fn_2F498), stored in ds:0xA120 + count*4;
  - read_file(pointer, 1, size, file) (fn_19767);
  - cursor = the locked pointer, re-read from ds:0xA120 + count*4;
  - for DI = 0 while ds:0xA1E6[count] > DI (signed): length = little-endian word at the cursor; cursor += 2; object record (DI + ds:0xA1AA[count]) * 0xEA: far pointer at ds:0xA8F8 = cursor, word at ds:0xA995 = count; cursor += length; ds:[0x580C]++; ds:0xA16E[count]++; DI++;
  - ds:0xA18C[count] = ds:[0x580C] - 1.

The name load_unc_level_entries is inferred from behavior. fn_0E4CB is a one-line shim.

Widescreen: none. No 320/200/4:3 constants (0x19 is the entry size, 0xEA the object record size).

## Callers checked

- load_view_level.c: near call 0x0C46 (linear 0x0DB6C in DINOPARK.EXE). The result registers are not read; the caller continues with close_file.
- Dispatch table entry 0x0E4CB.

## Test

Fidelity test for load_unc_level_entries (fn_0E4CB). Level count 0..5; entry ranges that skip the sprite loop or run 1..4 times; object size 0 or small; object count 0..4 or negative. Stubs for fn_031FF, fn_0E359 (sometimes changes ds:[0xA0E0] and ds:[0x3F60]), fn_2EF2B, fn_2F498 and fn_19767 (writes record data, sometimes changes the stored pointer).
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: stack check both ways; sprite loop skipped and run; object size zero and nonzero; record loop skipped (count 0 or negative) and run. Every branch and exit reached.

## Deviations from original

none

## Name

load_unc_level_entries, inferred from behavior. fn_0E4CB stays as a one-line shim in load_unc_level_entries.c.
