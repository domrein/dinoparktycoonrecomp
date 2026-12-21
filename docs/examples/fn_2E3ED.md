# fn_2E3ED — `monthly_loan_payment` (inferred)

Linear address `0x2E3ED` (`28FF:53FD`). Far. No arguments. Frame of 4 bytes holding the int32 payment at `ss:[bp-0x4]`. Returns the payment in DX:AX.

## Behavior

- Loan balance: int32 at `ds:0xBFBB` / `ds:0xBFBD`.
- VARS.DAT far table at `ds:0xBFC7`: var 0 (+0x000) loan unit (5000), var 80 (+0x140) monthly payment per unit (165).
- payment = ceil(loan / var 0) * var 80:
  - units = (loan % var 0 > 0) ? 1 : 0 (`fn_0173E`, signed remainder);
  - units += loan / var 0 (`fn_0172F`, signed quotient);
  - payment = units * var 80 (`fn_0163F`, DX:AX * CX:BX).
- Round-up only for a positive remainder.

## Callers checked

- `fn_2597F` (bank screen shows the payment), `fn_2DC93` (simulation step, `recomp_014.c`), and dispatch entry `0x2E3ED`.

## Test

`src/recomp/fn_2E3ED_test.c`, 4000 cases. `fn_031FF` stubbed. The long-math helpers are recording stubs that pop their Pascal frames and do the same arithmetic as `longmath.c`; the remainder stub returns a scripted DX so positive, zero and negative remainders all occur. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`monthly_loan_payment`, inferred from behavior. `fn_2E3ED` stays as a one-line shim.
