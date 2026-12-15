# fn_0C1F6 (linear 0x0C1F6)

Cleaned body of the routine that brings the hidden Mode X window up to the current scroll: a full 320x200 copy from the 640-wide world when the window was drawn at another scroll, else a per-tile pass (slot ds:[0x97DF]) over the visible 16x16 tiles. The name refresh_back_window is inferred from behavior. fn_0C1F6 stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 28 (ledger order 475, depth 3, categories A and C): it hardcodes the screen size (0x140 x 0xC8 copy), the visible tile window (0x15 columns x 0xD rows), the world width in tiles (0x28) and the 0x280/0x140 strides.

## Behavior

Far, no arguments. Five locals: [bp-0xA] window, [bp-2]/[bp-6] first and end tile column, [bp-4]/[bp-8] first and end tile row. Stack check through fn_031FF.

w = (ds:[0x4292] == 0). set_plane_stride(0x280). If ds:[0x3D13 + 2w] != DG_SCROLL: fn_0C2C3(w) (push cs / call near, so a far frame), copy_wide_rect_to_screen(DG_SCROLL, 0, w, 0, 0, 0x140, 0xC8), ds:[0x3D13 + 2w] = DG_SCROLL. Else for y in 0..12 and x in (DG_SCROLL sar 4) .. min(that + 0x15, 0x28) - 1 (signed compares): call far ds:[0x97DF] with (AX: AL = w, AH as left by the previous call, x, y). Then set_plane_stride(0x140).

## Callers checked

- Eight far calls: fn_0B73A (recomp_006.c 3094, 3103, 3157), fn_17E58 (recomp_009.c 8791, 8961, 8968, 8988), fn_180AF (9088). After the call each loads AL or pushes, or calls another routine; fn_0B73A at 3103 does sub si, 2 on the SI this function preserves. None reads AX, BX, CX, DX or the flags left here. The test compares everything anyway.
- Dispatch table entry 0x0C1F6.

## Test

src/recomp/fn_0C1F6_test.c, 2000 cases on src/recomp/test/harness.h. fn_031FF, fn_0B099, fn_0C2C3 and fn_10176 are stubbed; the slot call goes through the harness dispatch_far recorder. Compared: every CPU field, the whole memory image and the event log (every call with its first argument and SP, in order, including up to 13 x 21 tile-slot calls).

## Deviations from original

None.

## Name

refresh_back_window, inferred from behavior: updates the window not shown (w = !ds:[0x4292]) to DG_SCROLL. ds:[0x3D13] is a two-word array of the scroll each window was drawn at (DG_WINDOW_SCROLL, inferred). ds:[0x97DF] is a far slot taking (window, tile x, tile y); what it draws is not traced here.

## Open questions

- What the slot ds:[0x97DF] does per tile: open PR #78 (another agent) identifies it as fn_1C1DC redraw_dirty_tile_world; not checked here.
- What fn_0C2C3 does with the window before the full copy (pushes 0x208 first).
