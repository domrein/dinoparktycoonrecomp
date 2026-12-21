# fn_1C2A6 — park_frame

Linear address 0x1C2A6.

## Behavior

Far, entry 1B5D:0CD6. Argument ss:[bp+0x6]: the view scroll x (DI).
SI and DI are saved. Called once per frame from the park view loop.

  - if ds:[0x591F] is set, centre the view on the current object
    ds:[0x591B] (index into the 16-byte object table ds:0x95FD, count
    ds:[0x3C54]): compute its centre (ds:[0x7BBA], ds:[0x7BBC]); if the
    centre is outside the visible window [DI, DI + SCREEN_W], scroll to
    the object's left edge, or to centre - 0xF when that still leaves
    the centre right of the window; fn_079CB, fn_0761E; clear the flag;
  - fn_0BB29 finds the object under the pointer; its id (+8) and index
    are kept, or 0 / no object;
  - when the hovered id changes, ds:[0x5911] = the object has a
    callback (+0xA/+0xC);
  - mouse button ds:[0x9AAF]: press starts a drag on the hovered object
    (fn_0BBB0, fn_0BF31(.., 2), event 1); release ends it (event 2,
    fn_0BEB6 then fn_0BF31(.., 1));
  - click event ds:[0x9ABB]: object ds:[0x9ABD]; object 0xF shows the
    ordinal message (month ds:[0xCCFE] % 12 + 0x75, number ds:[0x6FCB]
    + 1) with the suffix "st"/"nd"/"rd"/"th";
  - callback ds:[0x97EB](id, event); if it returns 0, fn_071EF;
  - key ds:[0x9AB3]: 0xF (Tab) selects the next selectable object in
    view and sets ds:[0x591F]; 0x35 calls ds:[0x97F3]; Escape (1) opens
    escape_menu when ds:[0x429E] == 0 and byte ds:[0x3DF2] == 0.

The port's settings_seen_park, settings_over_hamburger and
settings_menu_requested / settings_menu_taken hooks are kept.
Widescreen: the visible right edge is scroll + SCREEN_W (3 sites).

The name park_frame was given earlier (ledger).

## Test

src/recomp/fn_1C2A6_test.c, 4000 cases. Fidelity test for park_frame (fn_1C2A6). Argument: view scroll x. Stubs fn_031FF (stack check), escape_menu and the callees with recording stubs; the port's settings hooks are recorded stand-ins returning scripted values. The object table at ds:0x95FD has ds:[0x3C54] (1..6) entries of 8 words with small random coordinates and flags. ds:[0x591F], ds:[0x9AAF], ds:[0x5917], ds:[0x9ABB], ds:[0x9ABD], the callbacks ds:[0x97EB] / ds:[0x97F3] and the key ds:[0x9AB3] (0xF, 0x35, 1 or other) take random and edge values. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

park_frame, given earlier (ledger). park_frame is both the cleaned body and the entry name.
