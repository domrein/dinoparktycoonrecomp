# fn_2BB56 — concession_sales (inferred)

Linear address 0x2BB56. Far, entry 28FF:2B66. No arguments. Frame of 0x48 bytes. SI and DI saved.

## Behavior

Daily concession sales (balance survey rank 5, inferred role):
  bp-0x34 = max(vars+0xB0 / 4, 1); bp-0x38 = vars+0xAC / 4
  concession staff ds:CONCESSION_STAFF == 0: gross, cost and profit of both
    stand kinds and the profit total are 0
  otherwise for each stand kind 0..1:
    staff share bp-0x44[kind] = concession_staff_share(kind)
    customers bp-0x10[kind] = stands ? visitors / stands : 0
    demand factor bp-0x8[kind]: customers > vars+0xB0: vars+0xA8;
      customers == 0: 0; else vars+0xAC - customers * bp-0x38 / bp-0x34
    stands != 0: interpolate the factor by staff per stand and remainder
    nonzero factor: += rand % 100 - rand % 100
    clamp the factor to 0 .. vars+0xAC
    gross = visitors * factor / 100; cost = gross * vars+0xB4[kind] / 100
    profit = gross - cost; profit total += profit
  stand levels ds:STAND_LEVEL_A / ds:STAND_LEVEL_B =
    staff share ? min(visitors / (share * bp-0x34), 5) : 0; a stand with
    buildings and level 0 gets 1
  unless an event runs (timer set, flag 1): add the gross of both kinds to
    the month's ledgers
  add the cost of both kinds to their month ledgers; ledger staff = staff
  add the profit total to working cash and committed cash
  ds:PARK_LEVEL = ds:0x6FA8 ? min(visitors / (ds:0x6FA8 * 50), 5) : 0

## Test

src/recomp/fn_2BB56_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

concession_sales, inferred from behavior. fn_2BB56 stays as a one-line shim. Cleaned body in src/recomp/concession_sales.c.
