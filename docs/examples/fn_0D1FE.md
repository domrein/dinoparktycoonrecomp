# fn_0D1FE — escape_menu

Linear address 0x0D1FE.

## Behavior

Far, entry 0C6A:0B5E. No arguments. SI and DI are saved. Called from
park_frame (Escape key) and from the port's settings menu.

The Escape dialog: Music, Sound FX, Animation, Music Vol, Load Game,
Save Game (only while byte ds:[0x3E02] == 1, a game is running) and
Quit Game.
  - font height fn_10F4A(); dialog size 0xC8 x 0xB4 (the port made it
    taller than the original 0x82), centred on SCREEN_CX and at 0x5F;
  - the dialog template string 0xCB is formatted into ss:[bp-0x240];
  - the control records (0x16 bytes each) are built on the stack: the
    dialog frame, the four option rows, Load Game, optional Save Game,
    Quit Game. Each row's width comes from the text width fn_10FD9.
  - loop: run_dialog on the control list; result
      0x64 Load Game: if a game is running, message box 0xCF; answer 2
           opens the save dialog fn_29A05(1); then fn_29A05(0) loads;
           if the state ds:[0x3C5C] changed from 0xFFFF, SI = 2;
      0x65 Save Game: fn_29A05(1);
      0x66 Quit Game: if a game is running, message box 0xCE (declined:
           back to the loop); message box 0xCF, answer 2 saves first
           with fn_29A05(1); byte ds:[0x3E02] = 0, state = 0x12;
    the loop ends when SI is 2 or 4.
  - waits until the mouse button (ds:[0x9AAF]) is released, returns 0.

The port's settings_menu_begin / settings_menu_end calls are kept.
Widescreen: the two 0xA0 - w/2 centrings are SCREEN_CX.

The name escape_menu was given earlier (ledger). escape_menu is both
the cleaned body and the entry name.

## Test

src/recomp/fn_0D1FE_test.c, 4000 cases. Fidelity test for escape_menu (fn_0D1FE). No arguments. Stubs fn_031FF (stack check) and the callees with recording stubs; the port's settings_menu_begin / settings_menu_end are recorded too. run_dialog returns 0x64, 0x65, 0x66, 2, 4 or another value; fn_13336 (message box) returns 2 or something else; fn_29A05 sometimes changes the state ds:[0x3C5C]. A per-case counter forces run_dialog to return 2 after many calls so the loop always ends. Byte ds:[0x3E02] is 1 (game running) or not; ds:[0x9AAF] (mouse buttons) is cleared by fn_07793 after a few polls. The stack limit sometimes triggers the stack check. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

escape_menu, given earlier (ledger). escape_menu is both the cleaned body and the entry name.
