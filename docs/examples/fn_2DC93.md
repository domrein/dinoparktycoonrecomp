# fn_2DC93 — daily_simulation_step (inferred)

Linear address 0x2DC93. Far, entry 28FF:4CA3. Arguments unused. Frame of 0x80 bytes (message buffer bp-0x80 and locals). SI and DI saved.

## Behavior

Daily simulation step (balance survey):
  ds:DAY_COUNTER++; if fn_0C5D0() != 0 return
  ds:REDRAW = 0; ds:PERIODS = year * 4 + month / 3; doubled when working
    cash > vars+0x158
  staff leave: pending leave counts down and the staff member returns;
    otherwise after period 8, 1 in 30, a staff type leaves for 7 days
  event timer countdown; ds:DAY_IN_MONTH++; attendance (fn_2B10F);
    auction removal countdown; concession sales; month building counts
  month end (day == days in month):
    record visitors and admission; concession stock decay; cash delta
    loan: monthly payment; cash negative -> bankruptcy dialog:
      answer -1: visitors < 10: no dinos / bad pens / hunger / price;
        otherwise no staff or default ending
      answer 0..6: jump table sets the ending; fn_2E598(); return
    loan <= 0: clear loan, message
    month++; every 3rd month quarter pending
  every 7 days: payroll, feeding, random events, disasters, escapes;
    hungry dinos and periods >= 6: carnivore eats a neighbour;
    no maintenance staff: count weeks, maybe a message
  mid-month: bills = loan payment (capped at loan) + half payroll;
    bills > committed cash: bank credit offer, maybe message
    February / August, no vets, dinos, periods >= 4: feed boost
  committed cash > 99,999,900: subtract the excess from both cash values

## Test

src/recomp/fn_2DC93_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

daily_simulation_step, inferred from behavior. fn_2DC93 stays as a one-line shim. Cleaned body in src/recomp/daily_simulation_step.c.
