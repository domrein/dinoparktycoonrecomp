# fn_1B55B — detect_video_adapter (inferred)

Linear address 0x1B55B.

## Behavior

Far, entry 1B51:004B, no arguments; BX, CX, DI, SI, ES saved. Called from
game_startup, which stores the result in ds:[0x3C4A].

INT 10h AX=1A00: if AL == 1A, ds:[0x5842] = 4 when BL < 0x0A, else 3.
Otherwise INT 10h AX=1200 BX=FF10 CL=0F: if BH <= 1 or BL <= 3,
ds:[0x5842] = 1; else ds:[0x5843] = 0, and if detect_tandy_bios() and
byte F000:C000 == '!' then ds:[0x5843] = 2 and ds:[0x5842] = 2, else
ds:[0x5842] = 0 (ds:[0x5843] = 2 when Tandy was found but '!' failed).
Returns AX = ds:[0x5842].

Widescreen: none.

## Test

src/recomp/fn_1B55B_test.c, 4000 cases. INT 10h is recorded by the harness with scripted registers; fn_1B51C is a
recording stub; F000:C000 is 0x21 half the time. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

detect_video_adapter, inferred from behavior. fn_1B55B stays as a one-line shim in detect_video_adapter.c.
