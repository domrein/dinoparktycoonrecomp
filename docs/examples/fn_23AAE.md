# fn_23AAE — enter_store_screen (inferred)

Linear address 0x23AAE.

## Behavior

Far, entry 234B:05FE. No arguments, no frame. Stack check. Returns 0.

Screen enter hook of the store screen: installed as ds:[0x97EF] =
234B:05FE by setup_store_screen (fn_24532). The lifter left it after
show_store_tab's retf.

  ds:[0x3C69] = 2; ds:[0x686E] = 0; ds:[0x686C] = 0
  fn_04FB8(ds:0x6895, ds:0x689D, 8)
  show_store_tab(ds:[0x685C]) (push cs / near call)
  draw_all_land_slots(); ds:[0x685E] = 0; ds:[0xBA92] = 0; fn_08F75()

Name inferred from behavior. fn_23AAE is a one-line shim.

src/recomp/fn_23AAE_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. See todo.md for any recorded constants.

## Callers checked

- Store setup in setup_store_screen (fn_24532) stores 234B:05FE in ds:[0x97EF], the screen enter hook. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_23AAE_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov line counts): Stack check both ways; the single path. The address shim is not called by the test.

## Deviations from original

none

## Name

enter_store_screen, inferred from behavior. fn_23AAE stays as a one-line shim in enter_store_screen.c.
