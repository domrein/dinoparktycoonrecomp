# fn_2DB46 — `carnivore_eats_neighbour` (inferred)

Linear address `0x2DB46` (`28FF:4B56`). Near call. No arguments. Frame of 0xA6 bytes: done flag `ss:[bp-0x2]`, neighbour index `ss:[bp-0x4]`, species record pointers, species numbers, char text[] at `ss:[bp-0xA6]`. DI (pen index) and SI (neighbour slot) saved.

## Behavior

- for pen di = 0 .. ds:0x444C - 1, stopping after one meal (done flag):
  - species = pen[+0xE] (ds:0x4392); skip if -1; skip unless species diet +0x12 (ds:0x454C) == 0 (meat eater).
  - for slot si = 0 .. 2:
    - n = (int8) byte ds:0x6FDE[3 * di + si]; if n == -1: next pen.
    - if neighbour pen n has no species (-1): next slot.
    - if eater size (+0x14) > neighbour size (+0x14):
      - `sprintf(text, fn_195ED(0xD1), names)` with string 0xD1 "%s %s got so hungry it ate a neighboring %s!"; text[0] = `fn_01D61(text[0])`; show `fn_13336(text, 0, 0, 0)`.
      - `fn_2C75E(n)` (remove one dino from pen n); `fn_2CD14()`; done = 1.
- ds:0x444C is the pen count used as the loop bound.

## Callers checked

- `fn_2DC93` (simulation step, `recomp_014.c`), when the hunger counter ds:0x6FC0 > 0x1C and ds:0xBF63 >= 6.

## Test

`src/recomp/fn_2DB46_test.c`, 4000 cases. `fn_031FF`, `fn_17E0D`, `fn_195ED`, `fn_05BE8`, `fn_01D61`, `fn_13336`, near `fn_2C75E` and `fn_2CD14` stubbed. Pen count 0..10, negative or occasionally random but small; species 0..19, -1 or random; diet 0, 1 or random; sizes 0..2 or random; neighbour lists pen indexes 0..9, -1 or random bytes. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`carnivore_eats_neighbour`, inferred from behavior. `fn_2DB46` stays as a one-line shim.
