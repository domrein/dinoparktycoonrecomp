# Widescreen guide

How the game's 320x200 assumption is built, where it lives, and the order to
clean it so whoever implements widescreen has readable code to change.

**Stance: guidance only.** This guide and the decomp work do not change
widescreen behavior. The implementing agent owns the widescreen changes and
needs Paul's go-ahead for them (playbook section 7). Cleaning a function here
means preserving its behavior (playbook section 0); a widescreen change is a
separate, later PR.

Sources: the read-only survey, copied as [widescreen-survey.md](widescreen-survey.md)
(how the search was done, every hit with its line, the platform sites), and
the ledger ([LEDGER.md](LEDGER.md), columns `widescreen`, `ws_category`,
`ws_hits`, `ws_rank`). Globals named below are in [GLOBALS.md](GLOBALS.md).
Line numbers are from the survey (main at a903dda) and drift; search for the
asm text if a line has moved.

## 1. How the picture is made

- **Mode X, unchained.** fn_09078 sets mode 13h (`mov ax,0x13; int 10h`) and
  then unchains it (a copy of the same code sits inside fn_08FB5 at
  recomp_005.c:3300). Each of the four planes holds every 4th pixel; one row
  is width/4 bytes per plane, and the Map Mask (ports 0x3C4/0x3C5) picks the
  planes a write hits.
- **One global stride: `cs:[0x2C]`** (segment 091D), bytes per row per plane.
  Written by fn_09429 (width >> 2, plus the CRTC offset register 0x13 and the
  window-segment table `cs:[0x2E]`) and by fn_0B099 (its argument, shifted
  right 2 when the mode flag `ds:[0xA27E]` is set). Read at 30 sites in 19
  primitives and by the host `vline.c`.
- **A 640-wide world behind a 320-wide viewport.** Of fn_0B099's 56 direct
  call sites (32 callers), **31 pass 320 (0x140) and 25 pass 640 (0x280)**.
  The park map is 40 tiles x 16 px = 640 px; the game draws into the 640-wide
  space and shows a 320-wide window of it.
- **Scroll:** `DG_SCROLL` = ds:0x3DEE (with ds:0x3C58 written alongside) runs
  0..0x140; 0x140 = 640 world - 320 viewport. It is set, compared or clamped
  to **0x140 in about 15 functions**: fn_17C46, fn_271F1, fn_2745B,
  fn_1DBE5, fn_1DFF3, fn_1E2C1, fn_1ECE4, fn_2220C, fn_22A6D, fn_23B05,
  fn_24646, fn_26C68, fn_26E05, fn_27075, fn_28063. fn_17C46 decides the
  scroll direction by comparing mouse x with 160.
- **Clip bounds are scattered.** 0x140 / 0x13F / 0xC8 / 0xC7 appear in the
  general clipper fn_0FDC1, the cursor save/restore routines, sprite blits
  and tile redraws. There is no single screen clip rectangle. The cursor
  rectangle ds:0x7BC6..0x7BCC stored by fn_0765B (callers pass 0,0,320,200;
  one passes 0x145) is the closest thing to one.
- **Hardcoded buffer sizes.** 0xFA00 (64000 = 320x200) once, in fn_0EC68,
  added to the buffer pointer ds:[0xA240]. fn_0F033 / fn_0F0C5 pass 640x200
  to driver slot 0xA2AE. The Mode X setup clears 0x8000 words at A000.
- **Indirect reach.** Most primitives are called through the driver table at
  ds:0xA240..0xA2C8 that fn_0F033 installs (slot map in GLOBALS.md), which is
  why many show 0 direct callers in the ledger.
- **Layout and centering.** Title, credits and dialogs center with 160/100
  and (320 - w)/2 (category D).

### Platform side (host C, category E: 13 sites)

| Site | Code | Role |
|---|---|---|
| runtime16.c:169-170 | `#define VGA_W 320` / `VGA_H 200` | fixed display size; drives everything below |
| runtime16.c:659, 698, 790 | `g_compose`, `g_best_frame`, `shown` sized `VGA_W*VGA_H` | Mode X compose and frame buffers |
| runtime16.c:669, 687 | row = CRTC 0x13 x 2, else `VGA_W/4` | Mode X pitch from the CRTC offset register |
| runtime16.c:670-683 | loops over `VGA_W x VGA_H` | compose and plot bounds |
| runtime16.c:934, 962, 968 | `320u*200u` | debug BMP/raw dumps |
| runtime16.c:2075, 2084 | `x *= 2`; `g_m_xmax = 639` | mouse in 640 units for 320 pixels |
| runtime16.c:2234-2235 | `vga_window_open("DinoPark", VGA_W, VGA_H)` | window open |
| video.c:264, 465, 472 | `g_rgb[320*200*3]`, present clamps to it | RGB conversion |
| video.c:162-190, 386-426 | `settings_wide()` | widens the *window* to the display but keeps the 4:3 picture |
| settings.c:31 and uses | `enum { W = 320, H = 200 }` | overlay drawing and title-screen pixel probes |

**Limits of `settings_wide()`:** it only letterboxes. The game image stays
320x200 because the compose buffer, `g_rgb` and every game-side stride,
clip and scroll bound above are still 320-wide. Real widescreen needs both the
platform buffers and the game constants to change together.

## 2. Recommended order

1. **Clean the top 10** (section 4, ranks 1-10) with the playbook loop,
   behavior preserved. They are small, mostly leaves, and they own the stride,
   the mode setup, the cursor rectangle, the general clipper and the scroll
   control. Then the runners-up: fn_0A379, fn_0A41E, fn_0A1C5, fn_096C6,
   fn_0920E / fn_09283.
2. **Platform layer:** make `VGA_W`/`VGA_H` the only place the size is
   defined in host code (`g_rgb`, settings.c's `W`/`H`, the dumps), still
   320x200. Pure refactor; frames must be identical.
3. **Game constants behind one config point:** once the cleaned functions
   name their 320s, 640s, 0x13F/0xC7 bounds and 0x140 scroll limits, route
   them through a single definition (proposed: a header such as
   `src/recomp/screen.h` with `SCREEN_W`, `SCREEN_H`, `WORLD_W` and the
   derived max scroll and clip edges), still set to the original values.
   Frames must be identical.
4. **Only then** does the implementing agent change the values (with Paul's
   go-ahead): viewport width, stride, scroll max, clip edges, buffer sizes,
   centering. Not part of this guide.

Large game-logic functions with many category C pushes (fn_0F033, fn_17E58,
fn_1FCA3...) are poor cleanup targets; leave them lifted and have step 3
touch only their constants, through the config point, if they must change.

## 3. Risks and what to verify

| Step | Risk | Verify |
|---|---|---|
| Stride (fn_0B099, fn_09429) | every Mode X primitive and vline.c depend on `cs:[0x2C]`; a wrong value shears every image | port log (CRTC 0x13 writes) and `cs:[0x2C]`/`cs:[0x2E]` in the fidelity test; headless boot frames identical to before |
| Mode setup (fn_09078 and the copy in fn_08FB5) | port order matters to real VGA; the copy must change with it | full port-I/O log compared in order; both copies cleaned in one PR |
| Driver-table primitives | 0 direct callers, reached through slots; the slot table may be rewritten in the 0-mode branch of fn_0F033 | trace which slot reaches it; compare with `dispatch_far` recorded; exercise both video modes if both are reachable |
| Clip bounds (fn_0FDC1, cursor routines, fn_06A12) | 0x13F vs 0x140 and 0xC7 vs 0xC8 off-by-ones; changing one bound without its partners | enumerate edge rectangles (x = 0, 319, 320, negative) in the test; cursor at screen edges in a headless click sweep |
| Scroll clamp (~15 sites) | the bound is copied, not shared; missing one lets the view run off the world | grep `0x140` next to `0x3DEE`/`0x3C58` after every change; sweep the scroll at both ends |
| Buffer sizes (fn_0EC68, slot 0xA2AE) | 0xFA00 assumes 320x200; a larger viewport overruns the next buffer | memory diff around ds:[0xA240] in the test; watchdog run |
| Platform buffers | `g_rgb` and the compose buffer must grow with `VGA_W` | frames identical at 320x200 before any value changes |
| Layout (category D) | centering math moves UI | screenshot compare of title, credits and dialogs |
| Behavior change | any of the above changing what the player sees before step 4 | **stop and ask Paul** (playbook section 7) |

Mouse: the driver range is 0..639 for 320 pixels (doubled units), so a wider
viewport changes both the range and the doubling (runtime16.c:2075, 2084 and
fn_07488).

## 4. Full ranked list

All 142 widescreen-relevant functions from the survey (141 with in-body hits,
plus fn_0765B, whose constants are at its call sites). Ranks 1-10 are the
survey's top 10; the rest are sorted by hits, then ledger order. Categories:
**A** framebuffer address math, stride, A000, mode setup; **B** clip and
bounds (incl. scroll); **C** full-screen copies, clears and 320x200 / 319x199
arguments; **D** UI layout and centering. Hits are the survey's filtered
in-body hits (410 in these functions plus 13 platform sites = 423; by
category A 119, B 112, C 134, D 45, E 13). Insns, depth, callers and order
come from the ledger and may differ slightly from the survey's counts (for
example, the ledger stops at a body's last instruction differently).

| # | Function | Status | Categories | Hits | Insns | Depth | Callers | Ledger order |
|---|---|---|---|---|---|---|---|---|
| 1 | fn_0B099 | lifted | A | 1 | 23 | 0 | 32 | 1 |
| 2 | fn_09429 | lifted | A | 7 | 109 | 0 | 4 | 2 |
| 3 | fn_0765B | lifted | B | 0 | 15 | 0 | 5 | 3 |
| 4 | fn_0FDC1 | lifted | B | 6 | 128 | 0 | 0 | 4 |
| 5 | fn_17C46 | lifted | B | 4 | 86 | 11 | 3 | 735 |
| 6 | fn_0A34C | lifted | A | 2 | 25 | 0 | 0 | 5 |
| 7 | fn_06A12 | lifted | B | 2 | 43 | 0 | 12 | 6 |
| 8 | fn_09078 | lifted | A | 2 | 50 | 0 | 2 | 7 |
| 9 | fn_0A4C0 | lifted | A | 2 | 78 | 0 | 1 | 8 |
| 10 | fn_0C434 | lifted | B | 1 | 78 | 0 | 7 | 9 |
| 11 | fn_0F033 | lifted | AC | 14 | 358 | 14 | 33 | 818 |
| 12 | fn_17E58 | lifted | ACD | 14 | 324 | 16 | 3 | 840 |
| 13 | fn_1EC32 | lifted | B | 12 | 62 | 1 | 1 | 290 |
| 14 | fn_1EA48 | lifted | B | 12 | 232 | 12 | 0 | 765 |
| 15 | fn_0F0C5 | lifted | AC | 9 | 296 | 14 | 1 | 817 |
| 16 | fn_0FB30 | lifted | AC | 8 | 275 | 1 | 10 | 295 |
| 17 | fn_0B198 | named (`blit_transparent_to_bitmap_clipped`) | ABCD | 7 | 142 | 2 | 2 | 419 |
| 18 | fn_1DFF3 | lifted | ABC | 7 | 390 | 21 | 0 | 890 |
| 19 | fn_18E69 | lifted | BCD | 7 | 263 | 22 | 0 | 913 |
| 20 | fn_22A6D | lifted | AC | 7 | 993 | 25 | 0 | 927 |
| 21 | fn_0FD31 | lifted | C | 6 | 57 | 0 | 2 | 19 |
| 22 | fn_130A0 | named (`message_box`) | CD | 6 | 220 | 4 | 1 | 557 |
| 23 | fn_06C43 | lifted | AB | 5 | 283 | 11 | 5 | 738 |
| 24 | fn_28063 | lifted | B | 5 | 608 | 15 | 0 | 831 |
| 25 | fn_17257 | lifted | AC | 5 | 446 | 16 | 6 | 841 |
| 26 | fn_23373 | named (`enter_snapshot_screen`) | AC | 5 | 112 | 20 | 2 | 860 |
| 27 | fn_23B05 | lifted | C | 5 | 1069 | 21 | 0 | 894 |
| 28 | fn_09A10 | lifted | AB | 4 | 84 | 0 | 1 | 26 |
| 29 | fn_0A207 | lifted | AB | 4 | 98 | 0 | 0 | 28 |
| 30 | fn_09ACB | lifted | AB | 4 | 155 | 1 | 0 | 294 |
| 31 | fn_0B299 | lifted | CD | 4 | 23 | 2 | 2 | 412 |
| 32 | fn_0C1F6 | lifted | AC | 4 | 82 | 3 | 14 | 507 |
| 33 | fn_13336 | lifted | D | 4 | 229 | 4 | 39 | 558 |
| 34 | fn_1E47D | lifted | BC | 4 | 88 | 6 | 6 | 639 |
| 35 | fn_10E25 | lifted | B | 4 | 86 | 7 | 1 | 674 |
| 36 | fn_06939 | lifted | B | 4 | 123 | 9 | 10 | 707 |
| 37 | fn_06A8D | lifted | B | 4 | 161 | 9 | 1 | 708 |
| 38 | fn_1DBE5 | lifted | ABC | 4 | 392 | 14 | 1 | 819 |
| 39 | fn_208E6 | lifted | AC | 4 | 109 | 20 | 2 | 859 |
| 40 | fn_1B793 | lifted | AC | 4 | 277 | 20 | 2 | 866 |
| 41 | fn_1941C | lifted | C | 4 | 159 | 21 | 0 | 885 |
| 42 | fn_189BD | lifted | BD | 4 | 227 | 21 | 0 | 889 |
| 43 | fn_26C68 | lifted | BC | 4 | 411 | 21 | 4 | 891 |
| 44 | fn_26E05 | lifted | BC | 4 | 232 | 22 | 1 | 912 |
| 45 | fn_1ECE4 | named (`handle_object_panel_control`) | B | 4 | 277 | 22 | 0 | 914 |
| 46 | fn_1C6F8 | lifted | BC | 4 | 319 | 22 | 0 | 915 |
| 47 | fn_0A1C5 | lifted | A | 3 | 35 | 0 | 0 | 14 |
| 48 | fn_0B0C3 | lifted | A | 3 | 98 | 0 | 0 | 29 |
| 49 | fn_0A648 | lifted | AB | 3 | 253 | 0 | 0 | 35 |
| 50 | fn_09C8E | lifted | A | 3 | 591 | 1 | 0 | 296 |
| 51 | fn_1C1DC | named (`redraw_dirty_tile_world`) | B | 3 | 79 | 2 | 0 | 415 |
| 52 | fn_11049 | lifted | AB | 3 | 194 | 4 | 2 | 556 |
| 53 | fn_10606 | lifted | A | 3 | 268 | 4 | 2 | 559 |
| 54 | fn_10224 | lifted | AB | 3 | 359 | 4 | 25 | 560 |
| 55 | fn_0C4EE | lifted | AD | 3 | 102 | 5 | 5 | 606 |
| 56 | fn_0EB32 | named (`show_fatal_error`) | C | 3 | 100 | 10 | 0 | 718 |
| 57 | fn_0EC68 | named (`draw_library_picture`) | AC | 3 | 237 | 11 | 8 | 737 |
| 58 | fn_2A79F | lifted | C | 3 | 885 | 11 | 2 | 740 |
| 59 | fn_1E2C1 | lifted | AB | 3 | 121 | 20 | 2 | 861 |
| 60 | fn_1FCA3 | lifted | BC | 3 | 545 | 21 | 0 | 893 |
| 61 | fn_26398 | lifted | CD | 3 | 146 | 22 | 1 | 909 |
| 62 | escape_menu | lifted | D | 3 | 359 | 22 | 1 | 916 |
| 63 | fn_25216 | lifted | C | 3 | 431 | 22 | 0 | 917 |
| 64 | park_frame | lifted | B | 3 | 372 | 23 | 1 | 921 |
| 65 | fn_092F8 | lifted | A | 2 | 36 | 0 | 0 | 15 |
| 66 | fn_0933A | lifted | A | 2 | 36 | 0 | 0 | 16 |
| 67 | fn_096C6 | lifted | A | 2 | 52 | 0 | 0 | 18 |
| 68 | fn_0920E | lifted | A | 2 | 60 | 0 | 1 | 20 |
| 69 | fn_09283 | lifted | A | 2 | 60 | 0 | 0 | 21 |
| 70 | fn_0A2D2 | lifted | A | 2 | 61 | 0 | 0 | 22 |
| 71 | fn_0A905 | lifted | A | 2 | 160 | 0 | 0 | 33 |
| 72 | fn_10176 | named (`copy_wide_rect_to_screen`) | A | 2 | 45 | 1 | 4 | 288 |
| 73 | fn_0F905 | lifted | A | 2 | 115 | 1 | 7 | 291 |
| 74 | fn_07488 | lifted | B | 2 | 141 | 1 | 4 | 293 |
| 75 | fn_17D62 | lifted | B | 2 | 70 | 2 | 0 | 413 |
| 76 | fn_06B67 | lifted | B | 2 | 77 | 2 | 1 | 414 |
| 77 | fn_0FA1E | lifted | A | 2 | 111 | 2 | 32 | 416 |
| 78 | fn_0BCB4 | lifted | D | 2 | 117 | 2 | 32 | 417 |
| 79 | fn_0F7E9 | lifted | A | 2 | 118 | 2 | 5 | 418 |
| 80 | fn_1127F | lifted | BC | 2 | 148 | 2 | 4 | 420 |
| 81 | fn_12D5F | lifted | A | 2 | 147 | 3 | 4 | 509 |
| 82 | fn_08FB5 | lifted | A | 2 | 123 | 4 | 5 | 555 |
| 83 | fn_1CA93 | named (`draw_objects_to_wide_buffer`) | A | 2 | 89 | 5 | 2 | 605 |
| 84 | fn_1FFA3 | lifted | B | 2 | 203 | 6 | 1 | 641 |
| 85 | fn_29FEE | lifted | C | 2 | 702 | 9 | 1 | 709 |
| 86 | fn_1005A | lifted | C | 2 | 108 | 10 | 5 | 719 |
| 87 | fn_1F47F | named (`refresh_selection_panel`) | A | 2 | 157 | 12 | 2 | 763 |
| 88 | fn_1BA8F | lifted | AC | 2 | 264 | 12 | 0 | 766 |
| 89 | fn_1D253 | lifted | A | 2 | 400 | 12 | 5 | 767 |
| 90 | fn_1DE25 | lifted | AC | 2 | 178 | 14 | 1 | 815 |
| 91 | fn_248B2 | lifted | B | 2 | 446 | 17 | 0 | 845 |
| 92 | fn_256B5 | lifted | CD | 2 | 129 | 20 | 2 | 862 |
| 93 | fn_0B73A | lifted | C | 2 | 196 | 20 | 38 | 863 |
| 94 | fn_0CCD7 | lifted | C | 2 | 235 | 20 | 8 | 864 |
| 95 | fn_1F360 | lifted | A | 2 | 251 | 20 | 2 | 865 |
| 96 | fn_20A2A | lifted | C | 2 | 70 | 21 | 2 | 881 |
| 97 | fn_2745B | named (`scroll_park_view`) | B | 2 | 123 | 21 | 0 | 882 |
| 98 | fn_0CDDB | lifted | C | 2 | 132 | 21 | 1 | 883 |
| 99 | fn_18C96 | lifted | D | 2 | 146 | 21 | 0 | 884 |
| 100 | fn_25C25 | named (`tick_walkers`) | C | 2 | 178 | 21 | 0 | 886 |
| 101 | fn_29A05 | lifted | D | 2 | 502 | 21 | 3 | 892 |
| 102 | fn_20A85 | lifted | C | 2 | 36 | 22 | 2 | 907 |
| 103 | fn_17AA6 | lifted | A | 2 | 137 | 22 | 0 | 908 |
| 104 | fn_26544 | named (`enter_text_screen`) | C | 2 | 152 | 22 | 1 | 910 |
| 105 | fn_2220C | lifted | BC | 2 | 764 | 23 | 2 | 922 |
| 106 | fn_27075 | lifted | B | 1 | 13 | 0 | 0 | 10 |
| 107 | fn_18952 | lifted | D | 1 | 15 | 0 | 0 | 11 |
| 108 | fn_18C2B | lifted | D | 1 | 15 | 0 | 0 | 12 |
| 109 | fn_18E2B | lifted | D | 1 | 16 | 0 | 0 | 13 |
| 110 | fn_0A172 | lifted | A | 1 | 42 | 0 | 0 | 17 |
| 111 | fn_0A41E | lifted | A | 1 | 77 | 0 | 0 | 23 |
| 112 | fn_0A379 | lifted | A | 1 | 81 | 0 | 2 | 24 |
| 113 | fn_0995A | lifted | A | 1 | 83 | 0 | 0 | 25 |
| 114 | fn_09570 | lifted | A | 1 | 85 | 0 | 0 | 27 |
| 115 | fn_0AF6F | lifted | A | 1 | 128 | 0 | 1 | 30 |
| 116 | fn_09848 | lifted | A | 1 | 133 | 0 | 0 | 31 |
| 117 | fn_09729 | named (`blit_transparent_to_mode_x`) | A | 1 | 139 | 0 | 2 | 32 |
| 118 | fn_0ACEC | lifted | A | 1 | 161 | 0 | 1 | 34 |
| 119 | fn_1D0A0 | lifted | C | 1 | 52 | 1 | 13 | 289 |
| 120 | fn_0AE54 | named (`draw_sheet_cell`) | A | 1 | 119 | 1 | 0 | 292 |
| 121 | fn_290BC | lifted | C | 1 | 342 | 2 | 6 | 421 |
| 122 | fn_1DD42 | named (`tally_table_changes`) | C | 1 | 84 | 3 | 1 | 508 |
| 123 | fn_24DF9 | lifted | C | 1 | 80 | 6 | 6 | 638 |
| 124 | fn_0BDD6 | named (`draw_park_item`) | A | 1 | 92 | 6 | 2 | 640 |
| 125 | fn_1CE0B | lifted | C | 1 | 323 | 7 | 1 | 675 |
| 126 | fn_25AAD | named (`init_side_walker`) | C | 1 | 136 | 8 | 2 | 694 |
| 127 | fn_0E7F5 | lifted | B | 1 | 227 | 11 | 10 | 736 |
| 128 | fn_28FF0 | lifted | C | 1 | 423 | 11 | 2 | 739 |
| 129 | fn_10AE8 | lifted | C | 1 | 193 | 12 | 1 | 764 |
| 130 | fn_10C86 | lifted | C | 1 | 50 | 13 | 2 | 802 |
| 131 | fn_24ECF | lifted | C | 1 | 127 | 13 | 2 | 803 |
| 132 | fn_236F5 | named (`refresh_store_tab`) | C | 1 | 229 | 14 | 2 | 816 |
| 133 | fn_1446A | lifted | A | 1 | 549 | 14 | 0 | 820 |
| 134 | fn_24646 | lifted | B | 1 | 124 | 16 | 2 | 839 |
| 135 | fn_17777 | lifted | B | 1 | 264 | 17 | 4 | 844 |
| 136 | fn_17B50 | lifted | A | 1 | 76 | 20 | 2 | 855 |
| 137 | fn_18B26 | named (`enter_screen_mode_2`) | D | 1 | 95 | 20 | 2 | 856 |
| 138 | fn_18D26 | lifted | D | 1 | 96 | 20 | 2 | 857 |
| 139 | fn_18824 | lifted | D | 1 | 109 | 20 | 2 | 858 |
| 140 | fn_271F1 | lifted | B | 1 | 196 | 21 | 4 | 887 |
| 141 | fn_1872E | lifted | D | 1 | 200 | 21 | 0 | 888 |
| 142 | fn_28C00 | lifted | C | 1 | 177 | 22 | 0 | 911 |

Per-hit detail (line, asm, role) for every row: [widescreen-survey.md](widescreen-survey.md), "All findings, grouped by function".

## 5. Slice 1: left lifted, constants only

These slice-1 functions are large game logic (more than ~400 instructions, or
heavy category C with many callees). Per section 2 they stay lifted; step 3
touches only the constants below, through `screen.h`, if they must change.
Line numbers are in the lifted files as of this commit. Values are unchanged.

| Function | Insns | Cat. | Why lifted | Screen constants (file:line) |
|---|---|---|---|---|
| fn_09C8E | 591 | A | large plane/stride blitter | no literals; reads the plane stride `cs:[0x2C]` (recomp_006.c:41, 61, 100), so it follows fn_0B099 |
| fn_1446A | 549 | A | large game logic | recomp_009.c:1715 `0x140` SCREEN_W stride to fn_0B099; 1797 `0x64` argument (role not traced) |
| fn_23B05 | 1069 | C | very large game logic | recomp_012.c:6807, 6945, 6974, 7129 `0xC8` (survey: height 200 argument, not re-checked); 7338 `0x140` SCREEN_W argument; 6529 / 6567 `0x64` (compare / argument, not centering as far as read) |
| fn_0CCD7 | 235 | C | game-state dispatcher: 38 callees, 20 call sites | recomp_007.c:1416 `0x13F` SCREEN_W - 1, 1418 `0xC7` SCREEN_H - 1 (full-screen rectangle) |
| fn_1C2A6 (park_frame) | 372 | B | per-frame park loop | recomp_011.c:1732, 1740, 2061 `scroll + 0x140` = right edge of the visible window (SCREEN_W) |
| fn_1DFF3 | 390 | ABC | 37 calls / 27 callees, 9 mul/div, a second routine after its retf | recomp_011.c:4933, 5163 DG_SCROLL = `0x140` (scroll max); 4974 DG_SCROLL == `0x140`; 5089 `0x280` WORLD_W stride to fn_0B099; 5120 `0x140` SCREEN_W stride reset. Not screen: 4822 / 5003 `0xC8` is a 200-byte copy size (fn_04F90 / fn_04FB8 between ds:0xB91C and ds:0x4384), 4877 `0x64` is an id compare (0x64..0x66) |
| fn_1D253 | 400 | A | 32 calls / 21 callees | recomp_011.c:3042 `0x280` WORLD_W stride to fn_0B099; 3338 `0x140` SCREEN_W stride reset |
| fn_17257 | 446 | AC | 28 calls / 16 callees, 6 callers | recomp_009.c:6850 `0x280` WORLD_W stride; 7336 `0x140` SCREEN_W stride reset; 7341 `0x13F` / 7343 `0xC7` full-screen clip (SCREEN_W - 1, SCREEN_H - 1); 6899 `0x140` width argument; 6912 `0x64` y argument next to x 0x15B (layout, not centering) |

## 6. Step 3 status: lifted sites routed through screen.h

Step 3 is wired: cleaned files take their screen constants from
src/recomp/screen.h (PRs #144, #146, #149, #152). This PR routes these
lifted constants in src/recomp/gen/ (constants only; bodies stay lifted),
with objdump identical. Names: see screen.h.

| Function | Routed |
|---|---|
| fn_0B73A | full-screen rect 0x13F/0xC7 -> SCREEN_RIGHT/SCREEN_BOTTOM |
| fn_0CCD7 | full-screen rect 0x13F/0xC7 -> SCREEN_RIGHT/SCREEN_BOTTOM |
| escape_menu (fn_0D1FE) | centring 0xA0 - w/2 -> SCREEN_CX (x2) |
| fn_0F033, fn_0F0C5 | stride 0x280/0x140 -> WORLD_STRIDE/SCREEN_STRIDE; full-screen 0xC8 x 0x140 -> SCREEN_H x SCREEN_W; fn_09429 args; row offset si * 0x140 -> SCREEN_W; bottom rows 0xC7 -> SCREEN_BOTTOM; 640 x 200 buffer to slot 0xA2AE -> WORLD_W x SCREEN_H |
| fn_1446A, fn_1D253, fn_1DBE5 | stride arguments -> SCREEN_STRIDE/WORLD_STRIDE; fn_1DBE5 scroll compare -> SCROLL_MAX |
| fn_17257 | strides; full-screen clip 0x13F/0xC7 |
| fn_17E58 | stride; (0x140 - w) centring -> SCREEN_W; 0xC8 - h - 10 -> SCREEN_H; full-screen rects |
| fn_18E69 | (0x140 - w) >> 1 centring -> SCREEN_W; right edge 0x13F -> SCREEN_RIGHT (x2) |
| fn_1941C | full-screen 0xC8 x 0x140 rect arguments -> SCREEN_H x SCREEN_W (x2) |
| fn_1B793, fn_22A6D | strides and full-screen rect; fn_22A6D scroll set -> SCROLL_MAX |
| park_frame (fn_1C2A6), fn_248B2 | scroll + 0x140 = visible right edge -> SCREEN_W |
| fn_1DFF3, fn_2220C, fn_23B05, fn_26C68, fn_26E05, fn_28063 | DG_SCROLL set/compare 0x140 -> SCROLL_MAX; fn_1DFF3 strides; fn_26C68/fn_26E05 full-screen rect |
| fn_1FCA3 | flyby wrap ds:0xBA0E += 0x140, ds:0xBA0C += 0xC8 -> SCREEN_W/SCREEN_H (same as the cleaned update_flyby_critter) |
| fn_29A05 | centring 0xA0 - w/2 -> SCREEN_CX, 0x64 - h/2 + 15 -> SCREEN_CY |

Left as literals (not screen values, or role not settled):

- 200-byte copy sizes 0xC8 (fn_04F90/fn_04FB8 with ds:0xB91C/0x4384/0xB9E4): fn_1DFF3, fn_1DBE5, fn_1CE0B, fn_1FCA3, fn_22A6D, fn_23B05 (the guide's "height 200" reading of its four 0xC8s was wrong: all are copy sizes), fn_25216, fn_28FF0, fn_29FEE, fn_2A79F.
- id / message compares and arguments with 0x64: fn_1446A, fn_17257, fn_18E69, fn_1DFF3, fn_1FCA3 (idiv 100), fn_22A6D, fn_23B05, fn_25216, fn_29A05, fn_29FEE, fn_2A79F, escape_menu.
- escape_menu [bp-6] = 0xC8: dialog width, not the screen height.
- Ambiguous, left alone: fn_17257 0x140 width argument (recomp_009.c:6899); fn_17E58 0x64 at 7951/7959/8025 (y-ish values next to centring, not traced); fn_18E69 0xC8 at recomp_010.c:848 (pushed after right edge 0x13F, unclear if height or edge), ds:0xBB42 <= 0x140 and ds:0x5850 = 0x140 (slide start); fn_2220C 0xC8 with width 0x145 (cursor rect, recomp_012.c:3622) and 0x64 at 3652; fn_28063 0xC8 vertical clamp / 200 - h (recomp_013.c:3638-3665) and 0x64 at 3909.
- fn_0ACEC: cleaned as load_palette_retrace (inferred) with Paul's 2026-12-29 approval, retrace wait unchanged; its cs:[0x1C] = 0x140 is in the separate post-retf tail, kept verbatim. draw_sheet_cell cs:[0x1C] = 0x140: uncertain.
