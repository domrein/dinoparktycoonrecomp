# fn_22A6D — office_report_handler (inferred)

Linear address 0x22A6D. Far, entry 202C:27AD. Arguments: ss:[bp+6] control, ss:[bp+8] event type. Frame of 0x9E bytes (message buffer bp-0x9E). SI and DI saved. Returns 0.

## Behavior

Office screen controls and report buttons (balance survey: office report).
Only event type 3 is handled.

ds:DG_SCROLL != 0 (office screen shown):
  0x64..0x69: ds:SELECTED_REPORT = control - 0x62
  0x96..0x9D: leave the screen; jump table cs:[bx+0x30A3] opens a report
  0xFB..0x100: toggle / set a bit of the page mask, redraw
  0x145..0x148: decrease a 32-bit value by 50 while it is above 50
  0x149..0x14C: increase a 32-bit value by 50 while it is below 950
  0x12C..0x135: toggle a pen selection, clearing other selected pens of
    the same species
  2: scroll back to the park; 0x101: toggle ds:REPORT_TOGGLE

ds:DG_SCROLL == 0 (report buttons):
  0x68: monthly cash delta (profit / loss / none)
  0x64: visitors yesterday (people / person)
  1, 2, 0xA: screen changes
  0x65: food stock totals
  0x66, 0x6C: concession staff share for each concession kind
  0x67: maintenance, vet, guard and visitor checks; shows the last problem
  0x69..0x6E: jump table cs:[bx+0x3097]: pen / dino counts and hunger,
    sell the park confirmation, and other buttons

## Test

src/recomp/fn_22A6D_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

office_report_handler, inferred from behavior. fn_22A6D stays as a one-line shim. Cleaned body in src/recomp/office_report_handler.c.
