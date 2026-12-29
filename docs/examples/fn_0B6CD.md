# fn_0B6CD — redraw_view_page (inferred)

Linear address 0x0B6CD.

## Behavior

Far, one word selector. Selector 0: page = byte ds:[0x4292]; selector 3: page = (ds:[0x4292] == 0); otherwise the local page is left as the stack held it (quirk kept). Calls the screen draw hook [ds:0x97E3](page), then fn_19D34(selector byte): if nonzero fn_1A39A(), else fn_19962(selector byte, 1). Called from run_dialog as fn_0B6CD(3).

## Test

`src/recomp/fn_0B6CD_test.c`, 4000 cases: DS 0x2000; fn_19D34, fn_1A39A, fn_19962 and fn_031FF recording stubs; [ds:0x97E3] recorded by dispatch_far; selector 0, 3 and other values; ds:[0x4292] 0, 1 or random; fn_19D34 returns 0 half the time and sometimes rewrites the selector argument re-read afterwards; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`redraw_view_page`, inferred from behavior. `fn_0B6CD` stays as a one-line shim in `redraw_view_page.c`.
