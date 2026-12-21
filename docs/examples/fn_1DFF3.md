# fn_1DFF3 — land_screen_handler (inferred)

Linear address 0x1DFF3. Far, entry 1D0A:0F53. Arguments: ss:[bp+6] control id (DI), ss:[bp+8] event type. Frame of 2 bytes; SI and DI saved. Control handler of the land (real estate) screen. Returns 0.

## Behavior

Only event 3 (click) is handled:

- Pen slot buttons 5000..5009: toggle buying/selling the pen; refund or charge the pen price ds:0x5A3E[land selection] against working cash (message 0x2C if too expensive); enable icon 2 when the pen table differs from the saved table; draw_land_slot(pen).
- id 9, or double click on a land type: open the pen slot view.
- id 1: game state 5. id 2 (done): warn_cart_overspent(); if ok tally_table_changes() and game state 1.
- id 4 (cancel): pen slot view returns to the land view or exits; land view asks confirm_cancel_purchases() and restores selection, cash and pens.
- ids 100..102 (land types): change the land selection and sprite states.
- Finally draw sprite 2 of the selected land on the other page.

Widescreen: the SCROLL_MAX macro is kept as in the lift. The unreachable tail after the retf (the land screen setup routine) is kept verbatim.

## Test

src/recomp/fn_1DFF3_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

land_screen_handler, inferred from behavior. fn_1DFF3 stays as a one-line shim. Cleaned body in src/recomp/land_screen_handler.c.
