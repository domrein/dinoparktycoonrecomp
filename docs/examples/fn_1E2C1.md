# fn_1E2C1 (linear 0x1E2C1)

The sibling of start_park_view for view 2 with ds:[0x3C62] = 1. In order, it:
- takes the period snapshot
- sets up two screens under the 640 stride, then sets the stride back to 320
- installs six far callbacks
- sets the scroll either to 0 (loading two handles) or to 0x140, the right end (this branch also calls fn_0C1E1)
- then runs the level-dependent setup

Proposed name `start_period_view` (inferred from behavior). fn_1E2C1 stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 82 (ledger order 829), depth 20, 121 instructions. Categories A and B: set_plane_stride(0x280) and (0x140), and the scroll set to 0x140.

## Behavior

Far, entry 1D0A:1221. No arguments and no frame.

1. ds:[0x3C69] = 2, ds:[0x3C62] = 1, ds:[0x685E] = 0.
2. save_period_snapshot (push cs + near).
3. ds:[0xBA8A] = fn_0D885(ds:0x5FFD).
4. fn_071EF(AL=1, AL=0).
5. fn_0C2C3(map), then fn_0C2C3(map == 0).
6. set_plane_stride(0x280).
7. fn_0F033(ds:0x6009, 0, 1), then fn_0F033(ds:0x6016, 0, 0).
8. fn_1D11F() (near), fn_0C2EF(), fn_0BB0B().
9. set_plane_stride(0x140).
10. Callbacks, segment word first:
    - [0x97E3] = 1D0A:0B45
    - [0x97DF] = 13C5:4112
    - [0x97E7] = 1B5D:0CD6
    - [0x97EB] = 1D0A:0F53
    - [0x97EF] = 1D0A:0D85
    - [0x97F3] = 1D0A:05B6
11. fn_08F75().
12. If ds:[0xBA96] == -1:
    - DG_SCROLL = 0
    - fn_1D746() (near)
    - ds:[0xBA98] = fn_08DB7(ds:0x6022)
    - ds:[0xBA9C] = fn_08DB7(ds:0x602B)

    Otherwise:
    - DG_SCROLL = ds:[0x3C58] = 0x140
    - ds:[0x685E] = 1
    - fn_0C1E1()
13. ds:[0xBAA0] = fn_08DB7(ds:0x6038).
14. fn_0B73A(2, ds:[0x3F60] - 1), fn_08F75(), fn_0E659(ds:[0x3F60] - 1).

Ghidra (2d0a:1221, ok) agrees.

## Callers checked

Far calls at recomp_007.c:1524 and :1747 (fn_0CCD7 and fn_0CDDB), plus the dispatch table. The test compares everything.

## Plan

Test first, with all 15 callees stubbed. Each stub records SP and its arguments and returns a scripted DX:AX. The dirty-map byte, ds:[0xBA96] and the level word are randomised.

## Results

src/recomp/fn_1E2C1_test.c: 2000 cases pass. Full CPU, full memory and the event log match. Three mutations each fail the test: scroll 0x13F, the first screen's third argument set to 0, and a callback offset off by one.

## Widescreen

These named constants all keep their original values:

| Name | Value | Meaning | Used for |
|---|---|---|---|
| `WORLD_W` | 0x280 | world width 640 | stride while both screens are set up |
| `SCREEN_W` | 0x140 | screen width 320 | stride afterwards |
| `SCROLL_MAX` | 0x140 | 640 - 320 | DG_SCROLL and ds:0x3C58 at the right end |

SCROLL_MAX is one of the roughly 15 scroll-clamp sites the guide lists.

## Deviations from original

None.

## Name

`start_period_view`, inferred. It begins with save_period_snapshot and takes its branch on ds:[0xBA96], the value that snapshot copies from ds:[0x6FAE]. What the view shows is not known. No symbol.

## Open questions

- The meaning of ds:[0x3C62] = 1 and ds:[0x685E], and what ds:[0xBA96] == -1 (no snapshot?) selects.
- The screens ds:0x6009 and ds:0x6016, and the resources ds:0x6022, 0x602B and 0x6038.
