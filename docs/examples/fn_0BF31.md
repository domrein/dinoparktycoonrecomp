# fn_0BF31 — set_icon_state (inferred)

Linear address 0x0BF31.

## Behavior

Far, entry 0B29:0CA1. Arguments: icon id at ss:[bp+6], new state at
ss:[bp+8]. SI, DI saved; one local far pointer.

  - DI = fn_0BBB0(id): index in the 10-byte icon records ds:0x9139; -1: done;
  - id == 9: byte ds:[0x6866] = state;
  - state word (+4) unchanged: done;
  - store state; fn_0BA53(id, -1, -1, state != 0);
  - only if game state ds:[0x3C5C] == 0xFFFF: record = fn_0BACC(id);
    ds:[0xAF] not 0 or 2: restore_cursor; fn_0BDD6(0, ...) and fn_0BDD6(3, ...);
    ds:[0xAF] == 0: save_under_cursor; fn_0C3F6(x, y, ds:[0x95F7], ds:[0x95F5]).

## Test

src/recomp/fn_0BF31_test.c, 4000 cases. All callees are recording stubs;
fn_0BBB0 returns -1 or 0..11; fn_0BACC returns 3000:0200. Id 9, unchanged
state, game state and ds:[0xAF] vary. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_icon_state, inferred from behavior. fn_0BF31 stays as a one-line shim in set_icon_state.c.
