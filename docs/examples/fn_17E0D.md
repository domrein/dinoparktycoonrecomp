# fn_17E0D — article_for_noun (inferred)

Linear address 0x17E0D.

## Behavior

Far (retf), entry 13C5:41BD. Argument: far pointer to a string ss:[bp+6]:[bp+8]. Stack check.

Picks the indefinite article: toupper (fn_01D61) of the first character; A, E, I, O, U give DX:AX = ds:0x567B ("an"), anything else ds:0x567E ("a"). Used by message builders such as dino_births and carnivore_eats_neighbour.

Widescreen: none.

## Test

src/recomp/fn_17E0D_test.c, 4000 cases. fn_031FF is a recording stub; fn_01D61 returns the upper-case form most of the time, otherwise a scripted value. First characters cycle through vowels in both cases, consonants, and high bytes. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

article_for_noun, inferred from behavior. fn_17E0D stays as a one-line shim in article_for_noun.c.
