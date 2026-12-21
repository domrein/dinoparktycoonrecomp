# fn_180AF — play_manley_card (inferred)

Linear address 0x180AF.

## Behavior

play_manley_card.c - cleaned body of fn_180AF (linear 0x180AF).

Far, entry 13C5:445F; reached by a near call that pushes CS and 0xFFFF.
No arguments, no frame (no push bp). Stack check. Plays the Manley
card; called from the intro card sequence fn_18186 after the MECC card
(play_mecc_card, fn_17E58).

  if intro_title_armed(): (DINO_DYNAMIC_VGA: intro_card_wide_end) return
  fn_0F033(ds:0x568B "credits.pic", 0, 0); fn_0D885(ds:0x56AD
    "manley.act"); ds:[0xBA98] = fn_08DB7(ds:0x56B8 "clapper.abt")
  fn_0C1F6(); present page 3; fn_0C1F6(); fn_1A39A(); fn_19962(3, 1);
  fade_in_palette (fn_0F6A4)
  while fn_07BA2() != 0: a click ends the card
  loop:
    fn_0C1F6(); if fn_19D34(3) != 0: fn_1A39A()
    present page 3
    if ds:[0xA8C8] != 0: fn_08AB8(sound); ds:[0xA8C8] = 0
    if fn_07BA2() != 0 (or a click): stop
    if ds:[0xA8CA] != 0: stop
  fn_0E659(ds:[0x3F60] - 1); fn_08F75()

The intro click hooks and the DINO_DYNAMIC_VGA widescreen hooks
(intro_card_wide_begin / intro_card_fill_right with colour 0x00) are
kept unchanged from the lifted body.

The name play_manley_card is inferred from behavior. fn_180AF is a
one-line shim.

src/recomp/fn_180AF_test.c runs a verbatim lifted copy beside this body.

Widescreen: preserved: the DINO_DYNAMIC_VGA hooks (intro_card_wide_begin, intro_card_fill_right, intro_card_wide_end) and the intro_title_armed / intro_card_click checks stay as in the lifted body..

## Test

Fidelity test for play_manley_card (fn_180AF).
No arguments. fn_031FF (stack check) and the callees are recording
stubs. intro_title_armed, intro_card_click and (under
DINO_DYNAMIC_VGA) the widescreen hook helpers are recording stand-ins.
intro_title_armed returns 1 on every 5th case (the card is skipped).
Stub quirk: fn_07BA2 returns a random AX, but returns 1 once it has
been called 12 times in a case, so both wait loops always end.
intro_card_click returns 1 about 1 time in 8. fn_19D34 returns 0 or
not. ds:[0xA8C8] and ds:[0xA8CA] are 0 or not; fn_19D34 sometimes
writes them so the loop sees a change. ds:[0x3DE4] is 0 on a quarter
of the cases.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

play_manley_card, inferred from behavior. fn_180AF stays as a one-line shim in play_manley_card.c.
