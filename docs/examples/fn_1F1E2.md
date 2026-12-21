# fn_1F1E2 — draw_staff_payroll (inferred)

Linear address 0x1F1E2 (1D0A:2142). Far call. Arguments: x at ss:[bp+0x6], y at ss:[bp+0x8]. Frame of 0x1C bytes: total ss:[bp-0x4], cost ss:[bp-0x8], row y ss:[bp-0xA], font height ss:[bp-0xC], buffer ss:[bp-0x1C].

## Behavior

- total = 0; fn_0C392(1, 3, x, y, 0); fn_10F17(0).
- row y = y + 0x30 - font height.
- For staff types SI = 0 .. ds:0x5E63 - 1:
  - sprintf(buffer, "%d" (ds:0x608A), saved staff count ds:0xB9F6[SI]); draw right-aligned ending at x + 0x16.
  - cost = (int32)count * (int32)wage ds:0x5D49[SI] (fn_0163F); buffer = format_money(cost); total += cost; draw right-aligned ending at x + 0xA9.
  - row y += 0xC.
- buffer = format_money(total); draw right-aligned ending at x + 0xA9.

## Callers checked

No direct caller in the lifted code; reached through dispatch entry 0x1F1E2.

## Test

src/recomp/fn_1F1E2_test.c, 4000 cases. fn_0163F really multiplies. Type count 0..6 or negative; counts and wages small, negative or random; x and y random. Stack at 8000:F000. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

draw_staff_payroll, inferred from behavior. fn_1F1E2 stays as a one-line shim.
