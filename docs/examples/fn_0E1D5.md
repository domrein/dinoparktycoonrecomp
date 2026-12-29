# fn_0E1D5 — create_object_from_entry (inferred)

Linear address 0x0E1D5.

## Behavior

Far, entry 0D88:0955. Argument: entry index [bp+6]. BP and SI saved; 8 bytes of locals. Stack check. Called by run_mall_scene.

Appends object record ds:0xA8F8 + ds:[0x580C] * 0xEA for entry DG_FONT + index * 0x19: record +0 = ds:0x3F6A, +0x9F = entry width, +0xA1 = entry height, +0x88 = index, +0x9A = 0, +0x93 = 1, +0x94 = 1. Calls reset_object_record (fn_19878), increments ds:0xA18C[current level] and ds:0xA16E[current level], increments ds:[0x580C], returns the new record index.

The name create_object_from_entry is inferred from behavior. fn_0E1D5 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- run_mall_scene.c: far call 0D88:0955.
- DINOPARK.EXE: far call at linear 0x1B945.

## Test

Fidelity test for create_object_from_entry (fn_0E1D5). The fn_19878 stub sometimes changes ds:[0x580C] and ds:[0x3F62]. Index small, and negative on some cases. Stack check fires on some cases.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: callee writes, stack check both ways. Every branch and exit reached.

## Deviations from original

none

## Name

create_object_from_entry, inferred from behavior. fn_0E1D5 stays as a one-line shim in create_object_from_entry.c.
