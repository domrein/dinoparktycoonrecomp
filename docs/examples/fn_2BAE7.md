# fn_2BAE7 — `concession_staff_share` (inferred)

Linear address `0x2BAE7` (`28FF:2AF7`). Far. One word argument at `ss:[bp+0x6]`: kind (kept in SI). Frame of 6 bytes: staff `ss:[bp-0x6]`, other count `ss:[bp-0x4]`, own count `ss:[bp-0x2]`. Saves SI, DI. Returns the share in AX.

## Behavior

- staff = `ds:0x6F90` (concessions staff count, inferred from the staff table `ds:0x6F88`).
- own = `ds:0x6FA6[kind * 4]`; other = `ds:0x6FA6[(kind == 0 ? 1 : 0) * 4]` (building counts, stride 4).
- share = `fn_2BA4A(kind, own, other, staff)`.
- If kind != 0 and own != 0 and `ds:0xBF9D` != 0 and `ds:0xBF9B` == 1, share = staff.
- Meaning of `ds:0xBF9B` / `ds:0xBF9D` not traced.

## Callers checked

- `fn_2BB56` (concession sales, once per kind), `fn_22A6D` (kind 0), and dispatch entry `0x2BAE7`.

## Test

`src/recomp/fn_2BAE7_test.c`, 4000 cases. `fn_031FF` and `fn_2BA4A` stubbed and recorded. Kind 0..3 and random; counts and flags 0, 1 or random so every override branch is taken. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`concession_staff_share`, inferred from behavior. `fn_2BAE7` stays as a one-line shim.
