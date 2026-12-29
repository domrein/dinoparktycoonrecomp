# Step 3 design: game-side screen constants behind one header (proposal)

Docs only. Nothing in `src/` includes or defines these names yet, and no
behavior changes. This is the design for step 3 of
[WIDESCREEN_GUIDE.md](WIDESCREEN_GUIDE.md): once the cleaned functions name
their 320s, 640s, 0x13F/0xC7 bounds and 0x140 scroll limits, route them
through a single definition, still set to the original values. Step 2 (host
side, `src/recomp/vga_size.h`) is merged as PR #102.

Sources: [widescreen-survey.md](widescreen-survey.md) (the per-function roles
and the "Findings from cleaned functions" table), the cleaned files in
`src/recomp/` on main, and the guide. File names are the cleaned bodies;
functions still lifted are named by address.

## Proposed `src/recomp/screen.h`

Every value below is the original one. The derived names are written as
expressions of the base three, and each expression evaluates to the literal
the code uses today (checked in the "value" column).

```c
/* screen.h - game-side screen geometry, one definition (WIDESCREEN_GUIDE step 3).
 * Original values. Step 3 only routes constants here; step 4 changes them. */
#ifndef DINO_SCREEN_H
#define DINO_SCREEN_H

/* Base sizes, in pixels. */
#define SCREEN_W          320   /* viewport / mode 13h width */
#define SCREEN_H          200   /* viewport / mode 13h height */
#define WORLD_W           640   /* park map: 40 tiles x 16 px; page-2 stride */

/* Screen edges. */
#define SCREEN_LAST_X     (SCREEN_W - 1)          /* 319 = 0x13F */
#define SCREEN_LAST_Y     (SCREEN_H - 1)          /* 199 = 0xC7  */
#define WORLD_LAST_X      (WORLD_W - 1)           /* 639 = 0x27F */

/* Centres, used for layout and for the mouse start position. */
#define SCREEN_CENTER_X   (SCREEN_W / 2)          /* 160 = 0xA0 */
#define SCREEN_CENTER_Y   (SCREEN_H / 2)          /* 100 = 0x64 */

/* Park scroll: DG_SCROLL (ds:0x3DEE, mirrored ds:0x3C58) runs 0..SCROLL_MAX. */
#define SCROLL_MAX        (WORLD_W - SCREEN_W)    /* 320 = 0x140 */

/* Buffer sizes. */
#define SCREEN_PIXELS     (SCREEN_W * SCREEN_H)   /* 64000 = 0xFA00 */
#define WORLD_PIXELS      (WORLD_W * SCREEN_H)    /* 128000 */

/* Strides passed to set_plane_stride (fn_0B099) / set_virtual_width (fn_09429).
 * The setter shifts by 2 itself in Mode X, so these are pixel widths. */
#define SCREEN_STRIDE     SCREEN_W                /* 320 */
#define WORLD_STRIDE      WORLD_W                 /* 640 */

/* 16 px tiles. */
#define TILE_PX           16
#define SCREEN_TILE_COLS  (SCREEN_W / TILE_PX)            /* 20 = 0x14 */
#define SCREEN_TILE_ROWS  ((SCREEN_H + TILE_PX - 1) / TILE_PX) /* 13 = 0xD */
#define TILE_COLS_SHOWN   (SCREEN_W / TILE_PX + 1)        /* 21 = 0x15 */
#define WORLD_TILE_COLS   (WORLD_W / TILE_PX)             /* 40 = 0x28 */

/* Mouse driver units: x is reported in a virtual screen twice the pixel
 * width (init_mouse fn_07488 sets 0..0x27F; runtime16.c doubles pixels). */
#define MOUSE_X_MAX       (SCREEN_W * 2 - 1)      /* 639 = 0x27F */
#define MOUSE_CENTER_X    SCREEN_W                /* 320 = 0x140 in doubled units = pixel 160 */

#endif
```

Notes on the names:

- `SCROLL_MAX` is 0x140 today, the same number as `SCREEN_W`. They are
  different quantities (world minus viewport, versus viewport), so the code
  should use the name that matches the role. A wider viewport shrinks
  `SCROLL_MAX`.
- `MOUSE_X_MAX` is 0x27F today, the same number as `WORLD_LAST_X`. Keep
  them separate for the same reason.
- `SCREEN_LAST_Y` (0xC7) and `SCREEN_H` (0xC8) are both used as bottom
  clips: some code clamps the last row to 0xC7, other code trims a height to
  0xC8 - y. Route each site to the form it already uses; do not convert one
  into the other in step 3.
- Several cleaned files already define local copies with these names
  (`SCREEN_W`, `SCREEN_H`, `SCREEN_STRIDE`, `WORLD_STRIDE`,
  `VIEWPORT_W`, `SCREEN_HEIGHT`, `SCREEN_LAST_ROW`,
  `SCREEN_BOTTOM_CLIP`, `SCREEN_W_320`, `SCREEN_H_200`,
  `TILE_COLS`, `TILE_ROWS`). Step 3 replaces each local copy with the
  header include, keeping the value. `VIEWPORT_W` means `SCREEN_W`.

## Which sites use each name

"Cleaned" means the constant is in a cleaned body under `src/recomp/`;
"lifted" means it is still in `src/recomp/gen/` and step 3 would touch only
that constant there (guide section 2).

### SCREEN_W / SCREEN_STRIDE (320, 0x140 as a width or stride)

| Site | State | Use |
|---|---|---|
| set_plane_stride restores: fill_rect_rows, fill_rect_cols, fill_rect_on_page, draw_bevel_panel, blit_rect_to_window, copy_wide_rect_to_screen, draw_text, draw_sprite_clipped (Mode X path), refresh_back_window | cleaned | `set_plane_stride(0x280)` then restore `set_plane_stride(0x140)`, a literal 320, not the previous stride |
| draw_centred_image3 | cleaned | `set_plane_stride(0x140)` before drawing |
| update_cursor | cleaned | `set_plane_stride(SCREEN_W 0x140)` before cursor blits |
| linear_getpixel (fn_0A34C), draw_hline (fn_0A379), xor_hline (fn_0A41E), linear_blit (fn_0A2D2, row skip 320 - width), blit_bitmap_clipped (fn_0A207, row step +320) | cleaned | linear y * 320 address math |
| linear_vline (fn_0A4C0) | cleaned | y * 320, and row step 0x13F (see SCREEN_LAST_X) |
| draw_sheet_cell | cleaned | cs:[0x1C] = 0x140 default destination stride when the destination segment is 0 (survey: uncertain) |
| fn_0ACEC | cleaned | same cs:[0x1C] = 0x140 default (uncertain); only in the separate post-retf tail, kept verbatim |
| fn_0BDD6, fn_1446A, fn_17AA6 | lifted | argument 320 to fn_0B099 |
| fn_17AA6, fn_17B50, fn_0F033, fn_0F0C5 | lifted | argument 320 to fn_09429 virtual-width setup |
| clip_screen_rect, redraw_dirty_tile, redraw_dirty_tile_world, blit_buffer_clamped_to_screen, shift_objects_d_e_by_viewport | cleaned | right clip / viewport compare (see clip edges) |
| present_page, refresh_back_window | cleaned | full-screen copy 0x140 wide |
| flush_keys_reset_cursor | cleaned | set_cursor_rect 0,0,0x140,0xC8 |

### SCREEN_H (200, 0xC8)

| Site | State | Use |
|---|---|---|
| restore_cursor (fn_06A12), restore_cursor_flip, save_under_cursor, update_cursor, blit_bitmap_clipped, blit_transparent_to_bitmap_clipped, copy_wide_to_mode_x, clip_screen_rect | cleaned | height trimmed to 0xC8 - y |
| redraw_dirty_tile_world (fn_1C1DC) | cleaned | bottom clip compare/trim with 0xC8 |
| blit_buffer_clamped_to_screen | cleaned | y + h < 0xC8 |
| present_page, refresh_back_window | cleaned | full-screen copy 0xC8 high |
| layout_bottom_icon_bar | cleaned | bar y = 0xC8 - height - 1 |
| mark_dirty_tiles (fn_0C434) | cleaned | reject y >= 0xC8 |
| set_virtual_width (fn_09429) | cleaned | height compared with 200 in the window-segment setup |
| update_flyby_critter | cleaned | spawn y += 0xC8 |
| copy_wide_to_mode_x (fn_09A10), blit_transparent_to_bitmap_clipped (fn_0B198) | cleaned | height trimmed to 200 - y |
| fn_06A8D | lifted | height trimmed to 200 - y |
| full-screen rectangle arguments (0xC8 height or 0xC7 bottom edge): fn_0B73A, fn_0CCD7, fn_0CDDB, fn_0EB32, fn_17E58, fn_17257, fn_18E69, fn_1941C, fn_1B793, fn_1DE25, fn_208E6, fn_20A2A, fn_20A85, fn_22A6D, fn_23373, fn_25216, fn_25C25, fn_26398, fn_26544, fn_26C68, fn_26E05, fn_28C00, fn_28FF0, fn_29FEE, fn_2A79F, fn_236F5, fn_23B05, fn_0F0C5, fn_2220C | mostly lifted | 200 pushed as a height / 199 as a bottom edge |
| fn_10AE8, fn_10C86 | lifted | ds:[0xA2DE] = 200, pushed as a height |
| escape_menu | lifted | screen height 200 stored for vertical centering (the survey notes the port changed a nearby value to 0xB4) |

Not screen values, do not route: wrap_text_lines (0xC8 is a text width),
save_period_snapshot and reset_park_session_state (0xC8 is a 200-byte copy),
draw_page2_message_panel (PANEL_W 200 is a panel width), tally_table_changes.

### SCREEN_LAST_X (319, 0x13F) and SCREEN_LAST_Y (199, 0xC7)

| Site | State | Use |
|---|---|---|
| clip_screen_rect (fn_0FDC1) | cleaned | reject x > 319, reject y > 199, right edge 319 / bottom edge 199 |
| linear_vline | cleaned | row step 0x13F on the screen path |
| draw_rle_sprite | cleaned | last row = min(y + h, 0xC7) (SCREEN_BOTTOM_CLIP) |
| draw_rle_sprite_mode_x | cleaned | last row = min(y + h, 0xC7) (SCREEN_LAST_ROW) |
| clear_fullscreen (fn_0FD31) | cleaned | clears rows 0..0xC7 |
| init_mouse | cleaned | INT 33h AX=8 y range 0..0xC7 |
| full-screen rectangles with right edge 319 / bottom edge 199 | lifted | see the SCREEN_H table |
| fn_10224 | lifted | ds:[0xA288] = 319 (right clip bound; survey: uncertain) |

### WORLD_W / WORLD_STRIDE (640, 0x280) and WORLD_LAST_X (639, 0x27F)

| Site | State | Use |
|---|---|---|
| fill_rect_rows, fill_rect_cols, fill_rect_on_page, draw_bevel_panel, blit_rect_to_window, copy_wide_rect_to_screen, draw_text, draw_sprite_clipped, refresh_back_window | cleaned | `set_plane_stride(0x280)` for the 640-wide map page |
| draw_text | cleaned | right clip x < 0x280 - width (world width, not screen) |
| mark_dirty_tiles | cleaned | reject x >= 0x280; 40-column grid |
| refresh_back_window | cleaned | WORLD_TILE_COLS 0x28 cap |
| fn_0EC68, fn_0F033, fn_0F0C5, fn_10176, fn_10224, fn_17257, fn_1B793, fn_1CA93, fn_1D253, fn_1DFF3, fn_1E2C1, fn_1F360, fn_1F47F, fn_208E6, fn_22A6D, fn_23373 | lifted | argument 640 to fn_0B099 |
| fn_0F033, fn_0F0C5 | lifted | 640 x 200 passed to driver slot 0xA2AE (WORLD_W x SCREEN_H; survey: allocation, uncertain) |
| fn_11049 | lifted (draw_text is cleaned) | 0x27F hit noted as uncertain |
| fn_17777, fn_1E47D | lifted | right edge 639 of a 640-wide rectangle (uncertain) |

### SCROLL_MAX (320, 0x140 on DG_SCROLL)

| Site | State | Use |
|---|---|---|
| sync_park_scroll (fn_27075) | cleaned | sets scroll to 320 |
| fn_17C46 | lifted | scroll control: mouse x vs 160 picks direction; compare/clamp to 320 |
| fn_271F1, fn_2745B, fn_1DBE5, fn_1DFF3, fn_1E2C1, fn_1ECE4, fn_2220C, fn_24646, fn_26C68, fn_26E05, fn_28063 | lifted | set, compare or clamp ds:0x3DEE/0x3C58 to 320 |
| fn_22A6D, fn_23B05 | listed in the guide's scroll list | confirm role when cleaned |
| park_frame, fn_248B2 | lifted | scroll + 320 = right edge of the visible window |
| redraw_dirty_tile, blit_buffer_clamped_to_screen, update_cursor, layout_bottom_icon_bar, shift_objects_d_e_by_viewport | cleaned | read DG_SCROLL; the scroll value itself is not a constant there |

### SCREEN_CENTER_X (160, 0xA0) and SCREEN_CENTER_Y (100, 0x64)

| Site | State | Use |
|---|---|---|
| show_message_box | cleaned | box x = 0xA0 - w/2, box y = 0x64 - h/2, lines and buttons from 0xA0 |
| draw_centred_image3 | cleaned | x = 0xA0 - w/2, y = 0x64 - h/2 |
| layout_bottom_icon_bar | cleaned | icons centered on 0xA0 (SCREEN_CENTER_X) plus DG_SCROLL |
| place_title_logo (fn_18952), place_title_logo_slide | cleaned | logo x = 0xA0 - w/2 |
| place_centered_text (fn_18E2B) | cleaned | x = (0x140 - width) >> 1, i.e. SCREEN_W |
| flush_keys_reset_cursor | cleaned | cursor to (0xA0, 0x64) |
| init_mouse | cleaned | INT 33h AX=4 position CX=0x140 (MOUSE_CENTER_X), DX=0x64 |
| fn_17C46 | lifted | mouse x vs 160 picks scroll direction |
| escape_menu, fn_0B198, fn_0B299, fn_0BCB4, fn_130A0, fn_1872E, fn_18824, fn_189BD, fn_18B26, fn_18C2B, fn_18C96, fn_18D26, fn_18E69, fn_256B5, fn_26398, fn_29A05 | mostly lifted | 160 - w/2, (320 - w)/2, 100 - h/2, 200 - h placement |

settings.c title-screen probes (rows 142/149/178/181, x 70/160/234/250) are
host-side layout positions; they are not part of step 3 but should follow
the same centre names in step 4.

### Tiles

| Site | State | Use |
|---|---|---|
| present_page | cleaned | TILE_COLS 0x14 x TILE_ROWS 0xD dirty-tile grid, 20 bytes per row, maps ds:0x91DB / ds:0x93E3 of 0x208 bytes |
| refresh_back_window | cleaned | TILE_COLS_SHOWN 0x15 x TILE_ROWS_SHOWN 0xD, WORLD_TILE_COLS 0x28 |

### Buffer sizes

| Site | State | Use |
|---|---|---|
| fn_0EC68 | lifted | adds 0xFA00 (SCREEN_PIXELS) to the buffer pointer ds:[0xA240] |
| fn_09078 (and the copy noted in the guide) | cleaned | Mode X setup clears 0x8000 words at A000 (64K of VGA memory, not a screen size) |

### Mouse

| Site | State | Use |
|---|---|---|
| init_mouse | cleaned | INT 33h AX=7 x range 0..0x27F (MOUSE_X_MAX); fn_075AA halves with sar |
| runtime16.c | host, step 2 done | `x *= 2`, `g_m_xmax = VGA_W * 2 - 1` |

### Cursor rectangle

set_cursor_rect (fn_0765B) stores ds:0x7BC6..0x7BCC. Callers pass
0,0,320,200 (flush_keys_reset_cursor); fn_2220C passes width 0x145, which is
not a screen size and must not be routed.

## Suggested order for step 3

1. Add `screen.h` with the values above; include it nowhere yet, or only in
   one cleaned file, and confirm frames are identical.
2. Cleaned files that already name the constants locally: replace the local
   `#define`/enum with the header (present_page, update_cursor,
   save_under_cursor, update_flyby_critter, refresh_back_window,
   layout_bottom_icon_bar, restore_cursor_flip, redraw_dirty_tile,
   shift_objects_d_e_by_viewport, blit_buffer_clamped_to_screen, the stride
   restore files, draw_rle_sprite, draw_rle_sprite_mode_x, draw_text).
3. Other cleaned files with literal constants (clip_screen_rect,
   linear_*, restore_cursor, init_mouse, sync_park_scroll, message box and
   centering files, tile files).
4. Lifted functions: replace only the constant, leaving the lifted body as
   is, as the guide allows for large game-logic functions.
5. Each PR: fidelity tests pass, `make test` count matches, headless boot
   frames identical. Any change in what is drawn is a stop-and-ask.

## Open questions

- Whether `SCREEN_W`/`SCREEN_H` in `screen.h` should be tied to the
  host's `VGA_W`/`VGA_H` (for example by including `vga_size.h`), so
  step 4 changes one pair. They describe the same display, but the host
  header is platform code; decide before step 4.
- The uncertain survey roles (fn_0ACEC / draw_sheet_cell cs:[0x1C],
  fn_10224 ds:[0xA288], fn_17777, fn_1E47D, fn_0E7F5, fn_1FCA3,
  fn_28063 vertical clamp) need confirming from the cleaned body before
  they are routed.
- present_page's dirty-tile maps (0x208 bytes each, 20 bytes per row) and
  the 40-column world grid are memory layouts; growing them is step 4 work
  and may need more than a constant change.
