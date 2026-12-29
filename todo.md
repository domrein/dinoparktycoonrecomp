# Cleanup

The game is still a static recompilation. These are the steps that turn it into
code a person can fork and change, and that leave a clean base for the next
gameplay tweak.

## Goals

- Replace a lifted helper once its registers and its return are known. Keep
  the symbol so every call site still links, put the contract in a small C
  file, and delete the body in `src/recomp/gen/`. `longmath.h` is the pattern.
  `make test` covers the logic with no window and no game image.
- Replace a lifted game function the same way once its job is known. The
  dispatch key stays the linear address. The C name changes when the reads,
  the writes, and the callers agree on the job. The readable body replaces
  the lifted one in that commit only when the registers, the stack, and the
  return match. A guessed name stays off the tree: an address is better than
  a wrong word.
- A gameplay tweak should have a name. Cash, admission, and attendance should
  not require a hunt through an address-named function.
- Port behavior stays behind Options and defaults to on: music, sound effects,
  enhancements, the rebalanced economy, widescreen. A bugfix that restores what
  the original did stays on, with no switch.
- The original game stays out of the repo. `original/` is a local pointer at a
  copy you already have. Do not commit `bin/`, `work/`, or anything from the
  install directory.
- Each slice is tested, committed, and pushed on its own. A diagnostic does
  not ride along with a fix.

## How a function leaves gen

A name and a body are separate commits.

The name commit changes the C function, its prototype in `recomp_all.h`,
the pointer in `recomp_dispatch.c`, the `RECOMP_ENTER` string, and every
call written as that name. The dispatch key stays the linear address. The
definition carries that address in a comment. Labels `L_fn_XXXXX_*` stay,
and so does the lifted body. `make -j8 bin/dinopark`. The game should
behave the same.

The body commit comes later, one function at a time. The lifted body is
the spec for registers, stack, and return until the readable C matches.
The address symbol can remain a one-line tail that calls the new function
until every caller uses the new name. Borland helpers stay on the
`longmath.h` track, with `make test`. A dialog or a screen uses
`make -j8 bin/dinopark` and the path that calls it.

A name is earned from a traced read, a traced write, or a caller.

- `escape_menu` (`0x0D1FE`) builds the Escape dialog.
- `escape_menu_callback` (`0x0CFCC`) is the far pointer that dialog stores
  for the toolkit.
- `park_frame` (`0x1C2A6`) is one pass of the park. `fn_13638` is the loop,
  and it calls this with the scroll at `ds:0x3DEE`.
- `text_edit` (`0x139AC`) edits the string in a type-7 text control
  (`fn_125DA`). The save-name field is one of those controls.

## Done

- [x] `long_shr` (`0x017DD`): DX:AX logical shift right by CL, far call. Cleaned body in `src/recomp/long_shr.c`; the name is inferred from behavior. `fn_017DD` stays as a one-line shim. Fidelity test `fn_017DD_test`, 33554432 cases against a verbatim copy of the lifted body, in `make test`. Write-up: `docs/examples/fn_017DD.md`.
- [x] `huge_ptr_cmp` (`0x01AFF`): compares normalized far pointers DX:AX and CX:BX, result in the flags. Cleaned body in `src/recomp/huge_ptr_cmp.c`; the name is inferred from behavior. `fn_01AFF` stays as a one-line shim. Fidelity test `fn_01AFF_test`, 9453568 cases against a verbatim copy of the lifted body, in `make test`. Write-up: `docs/examples/fn_01AFF.md`.
- [x] `far_strlen_or_zero` (`0x05EE3`): as `far_strlen`, but 0 for a null pointer; leaves ES = the pointer's segment. Cleaned body in `src/recomp/far_strlen_or_zero.c`; the name is inferred from behavior. `fn_05EE3` stays as a one-line shim. Fidelity test `fn_05EE3_test`, 44736 cases against a verbatim copy of the lifted body, in `make test`. Write-up: `docs/examples/fn_05EE3.md`.
- [x] `far_strlen` (`0x00AEA`): the length of the 0-terminated string at a far pointer argument in AX, far call. Cleaned body in `src/recomp/far_strlen.c`; the name is inferred from behavior. `fn_00AEA` stays as a one-line shim. Fidelity test `fn_00AEA_test`, 44736 cases against a verbatim copy of the lifted body, in `make test`. Write-up: `docs/examples/fn_00AEA.md`.
- [x] `near_strlen` (`0x01DD7`): the length of the 0-terminated string at ES:DI in CX, near call. Cleaned body in `src/recomp/near_strlen.c`; the name is inferred from behavior. `fn_01DD7` stays as a one-line shim. Fidelity test `fn_01DD7_test`, 44736 cases against a verbatim copy of the lifted body, in `make test`. Write-up: `docs/examples/fn_01DD7.md`.
- [x] The 5% cash step divides again. `fn_01736` had been returning the
  product, so the step was ×5250. `f550bc9`.
- [x] The signed remainder follows the dividend and pops the far frame.
  `59239be`.
- [x] Both 32-bit multiply entries are one product. The far entry is
  `fn_0163F` (SP += 4). The near entry is `fn_01AE8` (SP += 2). `BX` and `SI`
  stay. `e370d81`.
- [x] Music and sound effects play through the system MIDI synth and SDL.
  `31dd100`.
- [x] Exit to DOS quits. `32d4c6e`. Enhancements off plays the publisher
  cards again. That switch is the Options item below.

## To do

- [x] Top priority: opening the park after the opening purchases quit with the game's own memory err 3. Fixed by adding the missing species dispatch entries.
  Reproduction, window 1280x720: New Game, dismiss the bank loan, choose OK on the guided-tutorial prompt (or Cancel to skip it), buy Desert land, a Wood fence on the first plot, hire a Tour Guide, buy an Ornithomimus and place it on that plot, buy Grass & Flowers, then click PARK. Before the fix the log loaded ORINTH.ACT and printed memory err 3 at -1703914... bytes=217152 maxblk=112784 lokd=167328, then exited.
  This was not an out-of-memory failure and not a failed reload. bytes, maxblk and lokd are the free-byte, largest-free-block and locked-byte totals from get_heap_stats, and the heap still had 217152 free bytes. A diagnostic at the failing lock_handle call showed the handle argument was 0016:0178, which is not an entry in the handle table at ds:0x3F51. The bytes there are code (06 CD 66 5E 1F 8B E5 5D CB, ending in mov bp, sp; pop bp; retf). lock_handle read those code bytes as a moved handle whose size field was 386656 bytes, then reported error 3 when it could not allocate that bogus block.
  Root cause: the Ornithomimus species handler at linear 0x16FF2 (13C5:33A2) was not in the dispatch table. update_pen_dinos calls the species method at dino +0x3C through dispatch_far. On a miss the handler never ran, so the animation-table pointer at dino +0x34 stayed 0000:0000. update_pen_dinos then read shape indices from 0000:0000 + frame*2. Frame 0x11 produced shape index 912E, and draw_shape_clipped read that DG_FONT record's handle field, which was 0016:0178. The cleaned bodies of update_pen_dinos, draw_shape_and_mark_dirty and draw_shape_clipped match the original instructions for the shape-index push and the handle lock. The failing lock was the original path, not the widescreen wings path.
  Fix: add dispatch entries for every species handler that was missing: 0x1590A Allosaurus, 0x15E16 Diplodocus, 0x160F9 Panaplosaurus, 0x163B8 Saurolophus, 0x16897 Triceratops, 0x16A9A Hypsilophodon, 0x16DD5 Apatosaurus and 0x16FF2 Ornithomimus. Apatosaurus and Ornithomimus had no separate compiled body, because the lifter folded them into the tail of fn_16C7B and dropped the opening push bp (and, for Apatosaurus, mov bp, sp). Those two bodies are in step_dino_ai_538c.c and step_dino_ai_5440.c, restored from the image. The dispatch table was 947 entries and is now 955. The declared array size, N_DISP and the entry count are all 955. GCC only warns on excess initializers and drops them, so a table declared smaller than its initializer silently loses the last entries.
  recomp_dispatch on an unknown target: it records the miss for the lifter list, prints a MISS line only when DINO_TRACE is set, and returns 0. It does not itself remove the dummy return address. The callers do: dispatch_far adds 4 to SP and dispatch_near adds 2 to SP when recomp_dispatch returns 0, so a miss leaves the stack balanced. The called handler simply does not run, which is why dino +0x34 stayed null.
  Regression test: bin/species_dispatch_test checks that all 19 species handlers in the species table (record +4, copied to dino +0x3C) are present in recomp_dispatch.c, and that the declared size, N_DISP and entry count match. Vegasaurus is a twentieth record with a null function pointer and is not a handler.
  Evidence before the fix: the same memory err line on origin/main in both guided and skipped games, and on 7e49679 and 96b9168. A gdb backtrace at show_memory_error is lock_handle <- draw_shape_clipped <- draw_shape_and_mark_dirty <- update_pen_dinos <- run_view_event_loop <- enter_park_view.

- [ ] Follow-up, not checked here: look for other function-pointer tables whose targets are missing from the dispatch table.
- [ ] Follow-up, not investigated: three shots a few seconds apart did not confirm that the Ornithomimus moves or animates. One clean guided shot shows it at the left edge of the pen. Later shots either had a dialog open or had scrolled away from the pen.
- [ ] Note: the "[stall] the screen has not changed in 30s" line in the park runs was an open dialog (hungry, or end of winter quarter), not a freeze. Before those dialogs the visitors moved and the cash total changed, and both guided and skipped runs stayed up for 3 minutes with no memory err.

- [ ] Unverified, playthrough cut off before checking: the General Ledger thumbs-up button may not close the ledger.
- [ ] Unverified, playthrough cut off before checking: how to exit the General Store catalog.
- [ ] Unverified, playthrough cut off before checking: the question mark in the dino shop may do nothing.
- [ ] Unverified, playthrough cut off before checking: Options rows may be greyed out after save/load.


- [x] Remove the stack probe. `sp_watch` logs every push from `cpu.h`, and
  `fn_031FF` in `recomp_002.c` calls it before printing "Stack overflow!".
  It found the Fences bug. It is not part of the game. Drop the function in
  `runtime16.c`, the hook in `push16`, the call in `fn_031FF`, and the
  `execinfo.h` include.

- [x] Commit the Fences-tab fix on its own. In `fn_236F5` (`recomp_012.c`),
  `jmp word cs:[bx+0x47E]` targets four bodies still inside that function.
  The lift returned instead, so the `sub sp, 0x124` frame stayed live and
  the store quit. The fix is the switch on `bx` (0, 2, 4, 6). Always on.
  A replay through the store loaded `store.pic` three times and stayed up.

- [x] Commit the sprite-cursor return on its own. Two jumps in `recomp_006.c`
  go to linear `0x9C87` (`pop ds, di, si, es, bp`, `cld`, `retf`) inside
  `fn_09ACB`. A missed dispatch left BP holding the sprite cursor, and the
  caller's `mov sp, bp` collapsed the stack. Always on.

- [x] Land Options. `settings.c` and `settings.h` draw the plaque and keep
  `work/port.cfg`. Music and effects honor their rows (`music.c`, `digi.c`).
  Enhancements on: a click on the MECC card or the Manley card goes to the
  title (`recomp_007.c`, `recomp_009.c`), and Exit to DOS calls `dino_quit()`
  (`recomp_010.c`). Enhancements off: those cards ignore the mouse, and Exit
  plays them before it leaves. Defaults on. `DINO_MUSIC`, `DINO_SFX`,
  `DINO_ENHANCE`. The Makefile and the README go with this slice.

- [x] Land the economy switch. `economy.c` rewrites the guest copy of the
  vars table after a successful load (`fn_28FF0` in `recomp_013.c`,
  `si == 0x16C`) and again when the row is toggled. Admission 350 becomes
  500. Attendance at vars 27, 31, and 35 goes from 33 to 50. Starting cash
  and the loan ceiling stay 5000. The file on disk is not written. Default
  on. `DINO_ECONOMY`. Off is the original table.

- [x] Land widescreen. `video.c` fills the usable display with a borderless
  window and keeps the 4:3 picture centered, nearest-neighbor, with black
  bars. Off is the bordered 1600×1200 window. The picture is not stretched.
  The mouse maps through the destination rect, and `vga_apply_layout()`
  applies the choice immediately. Default on. `DINO_WIDE`. This follows
  Options, because the row lives on that plaque.

- [x] Keep `fn_1B5D1`'s jump inside the function. In `recomp_011.c`,
  `jmp word cs:[bx+0x9F]` targets four `mov si` bodies still in that
  function (si 0x12, 0x13, 0x14, 0x18). The table is in segment 1B5D,
  right after the retf. The lift read segment 1A4E and returned, so the
  `push bp` / `push si` frame stayed live. The fix is the switch on `bx`
  (0, 2, 4, 6). Always on.

- [x] Keep `fn_20345`'s jump inside the function. In `recomp_012.c`,
  `jmp word cs:[bx+0x2E4]` targets six bodies still in that function.
  The table is in segment 202C, right after the retf. The lift read
  segment 1D0A and returned, so the `sub sp, 0x26` frame stayed live.
  The fix is the switch on `bx` (0, 2, 4, 6, 8, 10). Always on.

- [x] Keep `fn_205B0`'s jump inside the function. In `recomp_012.c`,
  `jmp word cs:[bx+0x4C4]` targets five bodies still in that function.
  The table is in segment 202C, right after the retf. The lift read
  segment 1D0A and returned, so the `push bp` frame stayed live. The
  fix is the switch on `bx` (0, 2, 4, 6, 8). Always on.

- [x] Keep `fn_23514`'s jump inside the function. In `recomp_012.c`,
  `jmp word cs:[bx+0xFD]` targets three `mov si` bodies still in that
  function (si 0x62, -1, and 0x60). The table is in segment 234B, right
  after the retf. The lift read segment 202C and returned, so the
  `push bp` / `push si` frame stayed live. The fix is the switch on
  `bx` (0, then 2/4/6/8, then 10/12/14/16). Always on.

- [x] Keep `fn_2769D`'s jump inside the function. In `recomp_013.c`,
  `jmp word cs:[bx+0x33C]` targets four bodies still in that function
  (+0x0096, +0x007B, +0x006E, +0x0024). The table is in segment 2742,
  right after the retf. The lift read segment 2619 and returned, so the
  `push bp` / `push si` frame stayed live. The fix is the switch on
  `bx` (0, 2, 4, 6). Always on.

- [x] Let the save-name editor read the keyboard. DOS AH=0x0B and AH=0x07
  were stubs, so the wait spun on a stale AL or never saw a key. A BIOS
  buffer takes a new press, and those services read it.

- [x] Put the port rows on the game's Escape menu. The title plaque is
  gone. A hamburger opens that menu. Music and Sound FX there drive the
  host players. Enhancements, economy, and widescreen sit in the gap
  above the close button.

- [x] Name the first group. Bodies stay lifted. `escape_menu` is `0x0D1FE`,
  `escape_menu_callback` is `0x0CFCC`, `park_frame` is `0x1C2A6`, `text_edit`
  is `0x139AC`. Dispatch keys are those addresses. `L_fn_*` labels stay.

- [x] Name the first DGROUP fields in `dgroup.h`. `DG_MUSIC` is `0x3DEA`,
  `DG_SFX` is `0x3DEB`, `DG_SFX_HW` is `0x3DEC`, `DG_MUSIC_HW` is `0x3DED`,
  `DG_ANIM` is `0x3DFE`, `DG_MUSIC_VOL` is `0x3DFF`, `DG_SCAN` is `0x9AB3`.
  Host code uses the names. Lifted code keeps the number until that
  function is rewritten.

- [x] Rewrite the dialog toolkit under the Escape menu, one function per
  commit, after those names exist. `run_dialog` (`0x129CD`), `set_control`
  (`0x13712`), and `checkbox` (`0x115FC`) are in `src/recomp/dialog.c` with
  fidelity tests (`run_dialog_test`, `set_control_test`, `checkbox_test`),
  and the five toolkit helpers underneath them are now cleaned with 4000-case
  full-state fidelity tests: `find_dialog_control_index` (`0x1273E`),
  `find_dialog_control` (`0x1277C`), `dispatch_dialog_callback` (`0x127BB`),
  `dialog_enter_noop` (`0x127EA`), and `set_dialog_result` (`0x13622`).

- [x] Continue the dialog toolkit cleanup with the next six helpers, each with a
  4000-case full-state fidelity test: `set_dialog_pending_control` (`0x127F8`),
  `draw_bevel_panel_page0` (`0x12D38`), `message_box_callback` (`0x1303B`),
  `show_message_box_callback` (`0x132F8`), `dialog_leave_noop` (`0x135AA`), and
  `send_control_message` (`0x135BA`). Still lifted nearby: `fn_1280E` (dialog
  event handler), `fn_125DA` (`text_edit`), and the control painters `fn_11493`,
  `fn_11856`, `fn_11C1D`.

- [x] Continue the dialog toolkit cleanup with four DG_CTRLS control type
  handlers, each with a 4000-case full-state fidelity test:
  `type1_control_handler` (`0x11493`, type 1), `frame_control_handler`
  (`0x122E6`, type 4), `type6_control_handler` (`0x1231F`, type 6), and
  `text_control_handler` (`0x125DA`, type 7). Still lifted nearby: `fn_1280E`
  (dialog event handler), `fn_113FA` (type 0), `fn_11856` (type 3),
  `fn_11C1D` (type 5), and `fn_123D6` (called by the text control).

- [x] Continue the dialog toolkit cleanup with four more functions, each with
  a 4000-case full-state fidelity test: `type0_control_handler` (`0x113FA`,
  DG_CTRLS type 0), `draw_text_control` (`0x123D6`, the text control painter),
  `dialog_event_handler` (`0x1280E`), and `draw_control_frame` (`0x12E9A`,
  called by the type 4 frame handler). Still lifted nearby: `fn_11856`
  (type 3), `fn_11C1D` (type 5), `run_dialog` (`0x129CD`), and `text_edit`
  (`0x139AC`).

- [x] Decompile the final two lifted DG_CTRLS dialog control handlers, each
  with a 4000-case full-state fidelity test: `spinner_control_handler`
  (`0x11856`, type 3) and `list_control_handler` (`0x11C1D`, type 5). With
  these, the entire `DG_CTRLS` control handler table (types 0..7) is
  decompiled. Still lifted nearby: `run_dialog` (`0x129CD`) and `text_edit`
  (`0x139AC`).

- [x] Decompile the first batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `warn_cart_overspent`
  (`0x1D5B1`, string 0x99 when working cash `ds:0xBAD4` < 0 but committed
  cash `ds:0x5C3A` >= 0), `confirm_cancel_purchases` (`0x1D600`, string
  0xD0 when working cash differs from committed cash), `bank_credit_offer`
  (`0x25852`, vars[0] capped by vars[83] - loan `ds:0xBFBB`),
  `monthly_loan_payment` (`0x2E3ED`, ceil(loan / vars[0]) * vars[80]),
  `refund_vegasaurus_selection` (`0x251CE`, adds the Vegasaurus price to
  working cash) and `concession_staff_share` (`0x2BAE7`). Balance rows
  still lifted: 51 of 65.

- [x] Decompile the second batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `food_purchase_affordability`
  (`0x1F6A5`), `refresh_store_ad_flags` (`0x2366D`, ad flags `ds:0x6895`),
  `draw_bank_figures` (`0x2597F`, bank screen amounts and repay cap),
  `setup_bank_screen` (`0x25B79`, borrow/pay hotspots),
  `sell_park_value` (`0x2E46F`, land, dino and building values minus the
  loan) and `auction_removed_proceeds` (`0x27B6F`, removed species flags
  `ds:0xBF10`, 10 % fee). Balance rows still lifted: 45 of 65.

- [x] Decompile the third batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `remove_escaped_pen_dinos`
  (`0x2D269`, empties an escaped pen and clears its saved copy),
  `concession_stock_decay` (`0x2C1BE`, per-kind stock and concession
  counts, 999 cap), `draw_admission_prices` (`0x2197A`, quarterly prices
  `ds:0xBFCB`), `dino_births` (`0x2C621`, vars[72] birth chance),
  `carnivore_eats_neighbour` (`0x2DB46`, neighbour list `ds:0x6FDE`) and
  `auction_bid_step` (`0x27ECA`, +5 % bid rounded to $50, at least +$50).
  Balance rows still lifted: 39 of 65.

- [x] Decompile the fourth batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `bank_loan_buttons`
  (`0x25E11`, borrow/repay/leave on the bank screen), `payroll`
  (`0x2B864`, pays wage/4 per employee while cash allows, unpaid staff
  quit), `top_ten_insert` (`0x1834F`, inserts the score and asks for a
  name), `draw_top_ten` (`0x184C6`, draws the ten rows and highlights the
  player's entry), `draw_staff_tab` (`0x1E5D8`, staff type tab and name)
  and `draw_staff_payroll` (`0x1F1E2`, staff counts and count*wage costs
  with a total). Balance rows still lifted: 33 of 65.

- [x] Decompile the fifth batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `create_dino_instance`
  (`0x13F47`, adds a dino to the dino table from its species record),
  `show_control_help` (`0x1E948`, control id to help string message box),
  `draw_staff_hire_summary` (`0x1E74D`, saved staff counts and count*wage
  costs with a total), `setup_staff_screen` (`0x1EFD9`, staff screen
  hotspots, staff records and pictures), `draw_park_status_summary`
  (`0x20345`, six park status rows including food days) and
  `setup_dinomart_screen` (`0x2508C`, Dinomart picture, hotspots, scroll
  and items). Balance rows still lifted: 27 of 65.

- [x] Decompile the sixth batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `load_vars_dat` (`0x28FF0`,
  loads the VARS.DAT balance table), `feed_dinos` (`0x2C335`, daily food
  use and hunger), `daily_random_events` (`0x2CA76`, daily event bits:
  tour guides, vandals, dino death, parking), `disaster_events`
  (`0x2CD45`, license and repaving fees, random disaster events),
  `check_dino_escapes` (`0x2D380`, escapes by fence type) and
  `end_quarter` (`0x2D817`, quarter report, manager quit, ads, auction,
  year end). Balance rows still lifted: 21 of 65.
- [x] Decompile the first batch of lifted widescreen functions (not tagged
  balance), a graphics / screen-setup cluster, each with a 4000-case
  full-state fidelity test: `draw_mode_x_hline` (`0x09570`, Mode X
  horizontal line with partial edge planes), `load_picture_slot`
  (`0x0F033`, picture into slot 0/1 of window 2; widescreen hooks kept),
  `init_graphics_driver` (`0x0F0C5`, startup buffers and Mode X / linear
  driver table), `step_credits_slide` (`0x1941C`, next credits slide or
  leave), `draw_text_lines_panel` (`0x26C68`, list of strings drawn twice
  in a panel) and `enter_theories_screen` (`0x26E05`, theories.pic/act
  setup). Widescreen rows still lifted: 25 of 142 (13 not balance).
- [x] Decompile the second batch of lifted widescreen functions (not tagged
  balance), each with a 4000-case full-state fidelity test:
  `run_view_event_loop` (`0x0B73A`, the event loop of the view screens),
  `check_save_path` (`0x0CCD7`, save path drive/directory check),
  `play_mecc_card` (`0x17E58`, MECC publisher card; intro-card widescreen
  hooks kept), `title_button_handler` (`0x18E69`, title New/Old/Exit
  buttons and logo slide), `write_save_game` (`0x29FEE`) and
  `read_save_game` (`0x2A79F`). Widescreen rows still lifted: 18 of 142
  (7 not balance).

- [x] Decompile the seventh batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `blink_store_selection`
  (`0x243AE`, general store selection blink), `setup_auction_hotspots`
  (`0x28A6E`, auction buttons and bid check), `run_auction_scene`
  (`0x28DF1`, auction scene and settlement), `run_mall_scene` (`0x1B793`,
  mall scene setup, working cash reset), `animate_mall_object` (`0x1CE0B`,
  mall object animation) and `update_coin_counter` (`0x205B0`, counter
  state machine that adds $1). Balance rows still lifted: 15 of 65.

- [x] Decompile the eighth batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `draw_land_slot` (`0x1D253`,
  redraw one land screen pen slot), `animate_land_screen` (`0x1DBE5`, land
  screen animation handler), `land_screen_handler` (`0x1DFF3`, land screen
  click handler: pen buy/sell, land selection), `animate_dinomart_scene`
  (`0x248B2`, DinoMart dino shop animation tick, Vegasaurus refund) and
  `dinomart_screen_handler` (`0x25216`, DinoMart dino shop click handler,
  jump table as switch). Balance rows still lifted: 10 of 65.

- [x] Decompile the ninth batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `setup_auction_scene` (`0x2873B`,
  sets up one auction), `food_shop_handler` (`0x1F773`, food shop control
  handler, jump table as switch), `year_end_tax_and_ledger_shift` (`0x2C849`,
  year end income tax and ledger shift), `animate_auction_scene` (`0x28063`,
  auction scene animation) and `update_attendance_and_admission` (`0x2B10F`,
  daily attendance and admission revenue). Balance rows still lifted: 5 of 65.

- [x] Decompile the final batch of lifted widescreen functions (not tagged
  balance), each with a 4000-case full-state fidelity test:
  `draw_brush_mode_x` (`0x09C8E`, Mode X brush command stream),
  `escape_menu` (`0x0D1FE`, Escape dialog; settings menu hooks kept),
  `update_pen_dinos` (`0x1446A`, per-frame pen dinosaur update/draw;
  multi_dino hooks kept), `draw_pens_screen` (`0x17257`, pens.pic/pens.act),
  `park_frame` (`0x1C2A6`, per-frame park input; settings hooks kept),
  `setup_critter_screen` (`0x1FCA3`, critter screen setup; unreachable
  routines after its retf kept only in the commented lifted copy) and
  `run_save_load_dialog` (`0x29A05`, save/load game list dialog).
  Widescreen rows still lifted: 3 of 142 (0 not balance; all 3 are
  balance-tagged: `0x2220C`, `0x22A6D`, `0x23B05`).
- [x] Decompile the final batch of lifted balance/economy functions, each
  with a 4000-case full-state fidelity test: `concession_sales` (`0x2BB56`,
  daily concession sales), `office_screen_handler` (`0x2220C`, office screen
  page handler, jump table as switch), `daily_simulation_step` (`0x2DC93`,
  daily simulation step, bankruptcy ending jump table as switch),
  `office_report_handler` (`0x22A6D`, office controls and report buttons, two
  jump tables as switches) and `store_screen_handler` (`0x23B05`, store
  screen click handler, jump tables as switches). Balance rows still lifted:
  0 of 65.

- [x] Decompile top-caller core game helpers batch 1 (none tagged balance),
  each with a 4000-case full-state fidelity test: `reset_object_tables`
  (`0x0BB0B`), `string_pixel_width` (`0x10FD9`), `close_file` (`0x1972E`),
  `alloc_handle` (`0x2EF2B`), `lock_handle` (`0x2F498`), `get_string`
  (`0x195ED`), `fade_out_palette` (`0x0F5C8`) and `set_icon_state`
  (`0x0BF31`).

- [x] Decompile top-caller core game helpers batch 2 (none tagged balance),
  each with a 4000-case full-state fidelity test: `draw_string` (`0x1101A`),
  `read_file` (`0x19767`), `select_font` (`0x10F17`), `open_file` (`0x196CF`),
  `find_object_by_id` (`0x0BACC`), `fatal_exit` (`0x0F4FE`),
  `draw_shape_and_mark_dirty` (`0x0C392`) and `mark_all_dirty_tiles`
  (`0x0C2EF`).
- [x] Decompile top-caller core game helpers batch 3 (none tagged balance),
  each with a 4000-case full-state fidelity test: `mark_dirty_rect_both`
  (`0x0C33E`), `free_handle` (`0x2F28C`), `set_actor_sprite_size`
  (`0x15723`), `add_hotspot` (`0x0B977`), `release_view_levels`
  (`0x0E659`), `unlock_handle` (`0x2F5A7`), `update_hotspot` (`0x0BA53`)
  and `clear_dirty_map` (`0x0C2C3`).

- [x] Decompile top-caller core game helpers batch 4 (none tagged balance),
  each with a 4000-case full-state fidelity test: `font_height` (`0x10F4A`),
  `set_dino_pen_field8` (`0x170D0`), `alloc_mem` (`0x2EFE1`), `pop_font`
  (`0x0DC76`), `push_font` (`0x0DC3F`), `mark_state_changed` (`0x0C596`),
  `draw_all_land_slots` (`0x1D591`) and `free_heap_block` (`0x2F40B`).
- [x] Decompile top-caller core game helpers batch 5 (none tagged balance),
  each with a 4000-case full-state fidelity test: `clear_block_header`
  (`0x2F48A`), `sound_effect_playing` (`0x09054`),
  `press_any_key_and_exit` (`0x2EDA3`), `find_free_table_slot`
  (`0x2F9C0`), `set_palette_range` (`0x101F0`), `select_view_level`
  (`0x0DBF1`), `article_for_noun` (`0x17E0D`) and `exit_with_farewell`
  (`0x0CC2C`).
- [x] Decompile top-caller core game helpers batch 7 (none tagged balance),
  each with a 4000-case full-state fidelity test: `free_mem` (`0x2F30B`),
  `draw_types_page` (`0x27925`), `reset_object_record` (`0x19878`),
  `step_palette_toward` (`0x26707`), `invalidate_window_scrolls`
  (`0x0C1E1`), `ctrl_key_down` (`0x0B4CC`), `reset_click_state`
  (`0x1C27D`) and `unmark_state_changed` (`0x0C5AC`).

- [x] Decompile top-caller core game helpers batch 6 (none tagged balance),
  each with a 4000-case full-state fidelity test: `show_picture_page`
  (`0x275D2`), `format_money` (`0x21D62`), `clear_draw_list` (`0x141ED`),
  `draw_right_cash_caption` (`0x1D11F`), `get_windows_mode` (`0x0D75A`),
  `seek_file` (`0x19801`), `fill_bitmap_rect` (`0x0F7A8`) and
  `copy_huge_words` (`0x2F9E2`).

- [x] Decompile top-caller core game helpers batch 8 (none tagged balance),
  each with a 4000-case full-state fidelity test: `rotate_palette_ranges`
  (`0x0EEDB`), `m_char_pixel_width` (`0x10F5E`), `wait_sound_effect_done`
  (`0x09035`), `check_timer_expired` (`0x0C5DF`), `char_pixel_width`
  (`0x10FFA`), `read_key_extended` (`0x138F1`), `init_block_table`
  (`0x2F984`) and `map_ems_block` (`0x2FB1A`).
- [x] Decompile top-caller core game helpers batch 9 (none tagged balance),
  each with a 4000-case full-state fidelity test: `store_extmem_block_addr`
  (`0x30100`), `commit_actor_location` (`0x14CAB`), `seek_swap_block`
  (`0x2FC6C`), `remove_park_actor` (`0x142D0`), `set_item_records_byte`
  (`0x1A4A6`), `redraw_picture_block` (`0x262B0`), `detect_tandy_bios`
  (`0x1B51C`) and `default_drive_is_remote` (`0x2EA04`).
- [x] Decompile top-caller core game helpers batch 10 (none tagged balance),
  each with a 4000-case full-state fidelity test: `load_view_level`
  (`0x0D885`), `set_month_widget` (`0x0B354`), `draw_line` (`0x10942`),
  `animate_level_actors` (`0x19962`), `compact_heap` (`0x2F0CD`),
  `draw_mode_x_run` (`0x09DC7`), `handle_ctrl_hotkeys` (`0x0B4E7`) and
  `load_sprite_control` (`0x0E359`).
- [x] Decompile top-caller core game helpers batch 11 (none tagged balance),
  each with a 4000-case full-state fidelity test: `fade_in_palette`
  (`0x0F6A4`), `chars_pixel_width` (`0x10F77`), `add_draw_list_entry`
  (`0x1426B`), `update_park_actor` (`0x14CFC`), `spawn_park_actor`
  (`0x1518F`), `mark_table_records_for_id` (`0x176EC`), `play_manley_card`
  (`0x180AF`) and `step_act_objects` (`0x19D34`).
- [x] Decompile top-caller core game helpers batch 13 (none tagged balance),
  each with a 4000-case full-state fidelity test: `play_demo_record`
  (`0x0B5A0`), `play_view_music` (`0x0B666`), `find_hotspot_at`
  (`0x0BB29`), `find_park_item_index` (`0x0BBB0`), `scroll_bottom_icon_bar`
  (`0x0C029`), `get_state_changed` (`0x0C5D0`), `game_startup`
  (`0x0C6A6`) and `get_path_buffer` (`0x0CC83`).
- [x] Decompile core game helpers batch 15 (none tagged balance), each with a
  4000-case full-state fidelity test: `load_source_palette` (`0x0EC2D`),
  `set_rect_fill_rows` (`0x1092C`), `wait_key_blink_cursor` (`0x13916`),
  `clear_dino_slots` (`0x13F21`), `step_park_actor` (`0x15437`),
  `step_dino_ai_4bd0` (`0x15ABA`), `step_dino_ai_5008` (`0x16527`) and
  `release_pen_sprite` (`0x17198`).

- [x] Decompile core game helpers batch 12 (the final 6 two-caller lifted game
  functions plus the first 2 one-caller ones), each with a 4000-case full-state
  fidelity test: `step_level_object_scripts` (`0x1A39A`), `step_object_script`
  (`0x1A4EA`), `remove_pen_dino` (`0x2C75E`), `write_network_use_stamp`
  (`0x2E927`), `check_network_use_stamp` (`0x2EA5D`), `alloc_heap_block`
  (`0x2F33A`), `set_video_mode_for_driver` (`0x090E4`) and
  `draw_month_widget` (`0x0B37E`).

- [x] Decompile core game helpers batch 14 (8 functions in `recomp_007.c`, plus
  deduplicating `0x19962` and `0x19D34` in `recomp_dispatch.c`), each with a
  4000-case full-state fidelity test: `read_be16` (`0x0CF75`),
  `is_win30_real_or_std_mode` (`0x0D689`), `is_windows_enhanced_mode`
  (`0x0D6C3`), `is_dos_task_switcher` (`0x0D6FD`), `get_win30_mode`
  (`0x0D794`), `is_running_under_windows` (`0x0D825`), `load_sprite_from_file`
  (`0x0E281`) and `unpack_rle_bytes` (`0x0EA3E`).
- [x] Decompile core game helpers batch 16 (8 functions in `recomp_009.c`
  and `recomp_010.c`), each with a 4000-case full-state fidelity test:
  `load_pen_dino_sprites` (`0x17874`), `save_top_ten` (`0x181AB`),
  `cycle_rainbow_palette` (`0x18662`), `write_file` (`0x197AD`),
  `get_file_length` (`0x197E0`), `is_script_action_cmd` (`0x1A566`),
  `is_script_cond_cmd` (`0x1A5DA`) and `set_script_flag` (`0x1A965`).
- [x] Decompile core game helpers batch 17 (8 ACT script command handlers in `recomp_010.c`), each with a
  4000-case full-state fidelity test: `add_act_flag` (`0x1A986`),
  `clear_act_flag` (`0x1A9A7`), `set_act_wait_timer` (`0x1A9E4`),
  `set_act_custom_anim` (`0x1AA17`), `set_act_anim_mode` (`0x1AAAE`),
  `set_act_object_x` (`0x1AB88`), `set_act_object_y` (`0x1ABAC`) and
  `set_act_object_priority` (`0x1ABD0`).
- [x] Decompile script command handlers batch 18 (10 ACT script command handlers in `recomp_010.c`), each with a
  4000-case full-state fidelity test: `set_act_anim_delay` (`0x1ABF4`),
  `set_act_frame` (`0x1AC18`), `set_act_shape` (`0x1AC58`),
  `set_act_frame_count` (`0x1AD18`), `set_act_move_delay` (`0x1AD4C`),
  `set_act_visible` (`0x1AD70`), `set_act_mirror` (`0x1ADA7`),
  `set_act_field_ce` (`0x1ADCB`), `set_act_velocity_x` (`0x1ADEF`) and
  `set_act_velocity_y` (`0x1AE13`).
- [x] Decompile core game helpers batch 19 (5 ACT script handlers in `recomp_010.c`
  and 3 helpers in `recomp_011.c`), each with a 4000-case full-state fidelity test:
  `set_act_target_x` (`0x1AE37`), `set_act_target_y` (`0x1AE5B`),
  `set_act_wait_condition` (`0x1AE7F`), `set_act_object_id` (`0x1AEC5`),
  `eval_act_script_condition` (`0x1AEE6`), `detect_video_adapter` (`0x1B55B`),
  `show_next_ticker_message` (`0x1B677`) and `tick_script_flag_timer` (`0x1C161`).
- [x] Decompile core game helpers batch 20 (8 lifted game functions in `recomp_011.c`), each with a
  4000-case full-state fidelity test: `advance_day_night_palette` (`0x1CB77`),
  `update_mall_sound` (`0x1CD27`), `draw_bottom_cash_caption` (`0x1D14B`),
  `reset_land_sprites` (`0x1D746`), `step_land_sprite_1` (`0x1D8F3`),
  `step_land_sprite_2` (`0x1DAC2`), `draw_left_cash_caption` (`0x1E440`) and
  `update_flyby_sound` (`0x1FF1C`).
- [x] Decompile core game helpers batch 21 (8 functions in `recomp_012.c`), each with a 4000-case full-state fidelity test:
  `draw_report_year_button` (`0x20ADE`), `compute_month_ledger_totals` (`0x20C80`),
  `sum_year_ledger` (`0x21E45`), `draw_money_value` (`0x21EB6`),
  `update_buy_icon_state` (`0x234B8`), `draw_store_building_counts` (`0x235BF`),
  `show_store_tab` (`0x23936`) and `show_dinomart_refund_icon` (`0x24781`).
- [x] Decompile core game helpers batch 22 (8 lifted 1-caller game functions in `recomp_013.c`), each with a
  4000-case full-state fidelity test: `fade_palette_fully` (`0x267E8`),
  `set_text_wrap_width` (`0x27B39`), `wrap_text_into_lines` (`0x27C84`),
  `pick_random_bidder_string` (`0x27E31`), `is_valid_save_file` (`0x29462`),
  `save_name_is_unique` (`0x294F3`), `save_game_to_slot` (`0x2A6EC`) and
  `load_game_from_slot` (`0x2B038`).
- [x] Decompile core game helpers batch 23 (8 functions in `recomp_014.c`), each with a 4000-case full-state fidelity test:
  `init_swap_file` (`0x2E634`), `verify_product_license` (`0x2E79A`),
  `acquire_network_use_stamp` (`0x2E89F`), `read_product_pf` (`0x2EB23`),
  `write_product_pf` (`0x2EBB5`), `show_disk_damaged_error` (`0x2EC25`),
  `show_bad_duplication_error` (`0x2EC83`) and `show_demo_expired_error` (`0x2ECCD`).
- [x] Decompile core game helpers batch 24 (9 lifted game functions: remaining 1-caller functions in `recomp_012.c`/`recomp_013.c` plus all 5 remaining lifted game functions in `recomp_005.c`), each with a
  4000-case full-state fidelity test: `tick_clear_message_panel` (`0x24D83`),
  `allocate_concession_staff` (`0x2BA4A`), `quarter_end_blocked_in_view` (`0x2CA18`),
  `redraw_current_park_view` (`0x2CD14`), `init_video_mode` (`0x090C9`),
  `decompress_rle_or_copy` (`0x0912E`), `copy_window_rect_to_buf` (`0x0937C`),
  `copy_buf_to_window_rect` (`0x093D2`) and `set_mode_x_display_start` (`0x09501`).
- [x] Decompile core game helpers batch 26 (9 lifted game functions in `recomp_006.c`), each with a
  4000-case full-state fidelity test: `clear_linear_window_rows` (`0x0A561`),
  `copy_linear_window_rect` (`0x0AA8F`), `copy_window_rect_nowrap` (`0x0AB68`),
  `init_linear_window` (`0x0ABE8`), `copy_linear_block` (`0x0AC38`),
  `copy_far_bytes` (`0x0ACC7`), `init_view_entry` (`0x0B2D4`),
  `noop_far_return` (`0x0B332`) and `start_month_widget_animation` (`0x0B342`).
- [x] Decompile core game helpers batch 25 (8 lifted functions in `recomp_014.c`), each with a
  4000-case full-state fidelity test: `show_network_in_use_error` (`0x2ED17`),
  `init_memory_manager` (`0x2EE1A`), `shutdown_memory_manager` (`0x2EEFF`),
  `discard_purgeable_blocks` (`0x2F3C6`), `get_heap_stats` (`0x2F603`),
  `resize_handle_block` (`0x2F6A1`), `realloc_mem` (`0x2F831`) and
  `swap_out_heap_blocks` (`0x2F87F`).
- [x] Decompile core game helpers batch 27 (the last 8 lifted functions in `recomp_006.c`), each with a
  4000-case full-state fidelity test: `animate_view_flyby` (`0x0B40A`),
  `redraw_view_page` (`0x0B6CD`), `remove_hotspot_by_id` (`0x0B9EE`),
  `add_bottom_bar_icon` (`0x0BBF0`), `get_icon_state` (`0x0BEB6`),
  `enable_dragged_icons` (`0x0BEEA`), `save_screen_tables` (`0x0C0D9`) and
  `restore_screen_tables` (`0x0C15D`).
- [x] Decompile core game helpers batch 28 (9 lifted functions in `recomp_007.c`), each with a
  4000-case full-state fidelity test: `mark_dirty_rect_other_map` (`0x0C3F6`),
  `set_timer_deadline` (`0x0C607`), `get_timer_deadline` (`0x0C631`),
  `poll_skip_or_timeout` (`0x0C662`), `write_be16` (`0x0CF9D`),
  `get_dos_version` (`0x0D847`), `reload_view_level` (`0x0DC9E`),
  `load_level_entries` (`0x0DD23`) and `create_object_from_entry` (`0x0E1D5`).
  No 320/200/4:3 constants in these functions. `0x0CF9D`, `0x0D847` and
  `0x0DC9E` have no caller found in DINOPARK.EXE (possibly unused code).
- [x] Decompile `fn_0ACEC` (`0x0ACEC`, the last lifted function in `recomp_006.c`) as
  `load_palette_retrace` (inferred), with a 4000-case full-state fidelity test.
  Paul approved this on 2026-12-29 with the port 0x3DA refresh wait kept exactly
  as is; no other timing code is approved. The separate routine after its retf
  is preserved verbatim, including `cs:[0x1C] = 0x140` for a destination segment
  of 0 (widescreen: still to be handled there).
- [x] Decompile core game helpers batch 29 (the 9 lifted functions in `recomp_008.c`), each with a
  4000-case full-state fidelity test: `clear_page_rows` (`0x0FC7D`),
  `replace_sprite_colour` (`0x0FEF3`), `clip_blit_rect` (`0x0FF69`),
  `set_clip_rect` (`0x10032`), `plot_pixel` (`0x10903`),
  `set_font_colour` (`0x10D19`), `render_text_buffer` (`0x10DBC`),
  `unlock_font_handles` (`0x10EEB`) and `draw_dialog_frame` (`0x12F32`).
  No hardcoded 320/200/4:3 constants in these nine; the clip rectangle is the
  global ds:[0xA282..0xA288], and the caller's full-screen call
  `fn_10032(0, 0, SCREEN_BOTTOM, SCREEN_RIGHT)` keeps its widescreen hook.
- [x] Decompile core game helpers batch 31 (8 of the first 9 lifted functions in `recomp_009.c`), each with a
  4000-case full-state fidelity test: `dim_dialog_palette` (`0x13780`),
  `restore_dialog_palette` (`0x13898`), `advance_pen_field_a` (`0x13C59`),
  `build_pen_ground_tables` (`0x13CA7`), `free_pen_ground_tables` (`0x13E1C`),
  `place_dino_hotspot` (`0x13E5D`), `draw_pen_overlays` (`0x140D1`) and
  `animate_pen_records` (`0x14177`). No 320/200/4:3 constants in these functions.
  `0x13C59` has no caller found in DINOPARK.EXE (possibly unused code).
  `0x13E5D` and `0x14177` carry unreachable copies of the next routines
  (`clear_dino_slots`, `clear_draw_list`) after their retf; kept in the comments.
- [x] Decompile `fn_13638` (`0x13638`, dialog park loop, `recomp_009.c`) as
  `dialog_park_loop` (inferred), with a 4000-case full-state fidelity test.
  Paul approved this on 2026-12-29, and approved cleaning other timing waits
  without asking as well, as long as the timing stays exactly the same.
  The BIOS tick wait ds:[0x25A]:ds:[0x258] against ds:[0x3C69] is unchanged.
  No 320/200/4:3 constants in this function.

- [x] Decompile core game helpers batch 34 (8 lifted functions in `recomp_011.c`), each with a
  4000-case full-state fidelity test: `mirror_object_frame_rows` (`0x1B1C4`),
  `decode_object_script_command` (`0x1B2AC`), `show_key_help_message` (`0x1B5D1`),
  `draw_land_slot_border` (`0x1D1A4`), `show_land_screen_help` (`0x1D656`),
  `step_land_sprite_0` (`0x1D786`), `load_panel_object_view` (`0x1E556`) and
  `update_staff_hire_icons` (`0x1E6DB`). Names inferred.
  Widescreen notes: `0x1B2AC`, `0x1D656` and `0x1D786` have port_int=yes in the
  ledger but widescreen=no; the port/int flag comes from unreachable bytes after
  each retf that decode as in/out/int. None of the eight has a 320/200/4:3 screen
  constant. `0x1B1C4` has a 320-byte stack row buffer ([bp-0x14E] to [bp-0xE]),
  which is a buffer size, not a screen width; left unchanged. `0x1D786` uses
  0xC8 (200) as the modulus of a random timer, not shown to be a screen height;
  left unchanged. The jump tables of `0x1D656` (cs:0x69C) and `0x1D786`
  (cs:0x845) are still read from the code segment, and the BX switch of
  `0x1B5D1` is kept as fixed earlier.
  `0x1B1C4` and `0x1B5D1` have no caller found in DINOPARK.EXE.
- [x] Check the other indirect jumps that dispatch and then return. That is
  the Fences class: `jmp word cs:[bx+…]` or `jmp word ds:[…]` became
  `recomp_dispatch(...); return`, so a frame still on the stack is abandoned
  when the target is a label inside the caller. All five remaining sites on
  three tables are audited:

  - `recomp_013.c` `cs:[bx+0x33C]` (`fn_2769D`): fixed above (`switch` on
    `bx` 0, 2, 4, 6 into intra-function labels).
  - `recomp_002.c` / `jump_via_7B5A.c` `ds:[0x7B5A]` (two sites): genuine
    Borland C near function-pointer vector (initialized to `0x269A` in
    DGROUP). `fn_02C4B` (`jump_via_7B5A`) has no stack frame and is already
    cleaned/tested; the `fn_02C34` site (`recomp_002.c:3312`) is unreachable
    dead bytes past `retf`. Dispatch left intact.
  - `recomp_002.c` `ds:[0x7918]` (two sites): Borland `_setargv` return
    slot (`fn_02FA6`, already replaced in `dino_impl.c`). Both sites
    (`fn_02E38:3939` and `fn_03039:4069`) are unreachable dead bytes past
    `ret 0xC` / `ret`. Dispatch left intact.

- [x] Audit the second pass: `jmp word` sites where targets are already a
  `switch` and `default:` calls `recomp_dispatch(...); return;`. All 52
  sites audited against `DINOPARK.EXE` (bounds checks, jump-table words,
  target offsets, and MZ relocations): 42 active in `src/recomp/gen/recomp_*.c`
  (38 indexed tables and 4 Borland linear-search tables in `recomp_003.c` /
  `recomp_004.c`) plus 10 already cleaned into 9 `src/recomp/*.c` files
  (`fn_0CDDB`, `fn_0F7E9`, `fn_0FB30`, `fn_11049`, `fn_189BD`, `fn_1C6F8`,
  `fn_1EA48`, `fn_1ECE4` ×2, `fn_28C00`). Result: **0 missing cases** across
  all 52 sites (52/52 complete, 0 address mismatches, 0 relocations inside
  tables); no code changes needed.

  A fixed-address tail jump (`tail-jmp`, `tail-jcc`) is the sprite class.
  Fix one when its target is a label inside the caller and a frame is
  still live. Do not audit every conditional tail in one pass.

- [x] Drop the click recorder. `DINO_CLICK=live` reread
  `/tmp/dino-click.txt` from `runtime16.c`. It was never on main. The
  fixed list, `sweep`, and `monkey` modes stay.

- [x] Cover the economy table with `make test`. On writes admission 500 and
  the three 33s as 50. Off restores the snapshot. The other slots, starting
  cash, and the loan ceiling stay. The test does not open the game or touch
  `VARS.DAT`. Added `bin/economy_test` (`src/recomp/economy_test.c`).

- [ ] Keep replacing Borland helpers, one commit each, with a `make test`
  case. The shift helper `fn_017DD` is done. The five entries in
  `longmath.c` are re-checked (`docs/examples/longmath.md`). Next new
  helper is the dead fallthrough copy of the multiply left inside
  `fn_01613` (the live entries are already `fn_0163F` and `fn_01AE8`).
  The unsigned remainder at linear `0x1746`
  (cx 3) has no caller and no dispatch entry. Add it when a caller shows up.
  A 16-bit divide whose quotient does not fit calls `recomp_div0` and
  continues with the dividend still in the registers. Leave that path until
  a caller shows a wrong result.

- [x] Name the cash settlement now. `fn_27ECA` applies the 5% step.
  `fn_28063` adds amount × 90 / 100 into the cash long at `ds:0xBAD4`
  (low) and `ds:0xBAD6` (high). Commented both in place in
  `src/recomp/gen/recomp_013.c` without rewriting the surrounding screen.

- [x] Correct the widescreen sentence in `settings.h`. The window fills
  the usable display and keeps the 4:3 picture centered.

- [x] Show every dinosaur in a pen. A pen that holds more than one still
  draws a single dinosaur. Draw one for each dinosaur in that pen.
  (Original DOS capped the park actor table at 10 slots — one per pen via
  `setup_park_screen` / `fn_17777` — so showing every dinosaur is a port
  enhancement gated on `settings_enhanced()`. Added `src/recomp/multi_dino.{h,c}`
  hooked from `fn_13F21` and `fn_1446A` in `recomp_009.c`: spawns up to 15 extra
  host-side 64-byte actor copies per pen from `ds:0x4394` (`dino_count`), distributes
  them evenly along the pen's isometric floor curve (`ds:0x42E2`) with staggered
  animation timers, runs each species' real 16-bit behavior callback, depth-sorts
  back-to-front around the primary actor, and unions their bounds into the pen's
  existing hotspot without consuming extra guest RAM or hotspot slots. Verified
  headlessly with 3 Coelophysis in one pen at 16:9 (424×200), 4:3 (320×200), and
  `DINO_ENHANCE=0` reverting to 1.)

Widescreen, one scene at a time. The window already fills the display,
and the picture in it is still the 320×200 frame, so the sides are black.
Each scene below is its own pass. A 320×200 picture stays centered, the
mouse hits the same buttons, and a message dialog stays on that picture.
The park is the scene that draws past column 320. The 320×200 frame is
not stretched.

- [x] Title. Extended widescreen side-wing art (`CREDITS.PIC` index 2) via
  `wide_wings.c` (`src/recomp/wings/wing_title.h`): newly created 160×200
  palette-indexed left/right isometric park wings composite seamlessly around
  the pixel-exact 320×200 center across 320..640×200 (16:9 = 424×200,
  ultrawide = 640×200, 4:3 / widescreen off = pure 320×200). New Game, Old
  Game, Exit to DOS, animated `.ACT` overlays, fades, and live resize verified.

- [x] Publisher cards, with enhancements off. The MECC card, then the
  Manley card. Enhancements on still skips them. Both cards now run wide
  (see "Intro screens" below). The title after them stays centered 4:3.

- [x] Bank. The opening loan, and a later visit to borrow or pay it off.
  Extended widescreen side-wing art (`OFFICE.PIC` index 10) via `wide_wings.c`
  (`src/recomp/wings/wing_bank.h`): newly created 160×200 palette-indexed
  dithered gray wall, the counter continuing on the left, and the speckled
  floor composite around the pixel-exact 320×200 bank across 320..640×200.

- [x] Office. Extended widescreen side-wing art (`OFFICE.PIC` index 0) via
  `wide_wings.c` (`src/recomp/wings/wing_office.h`): newly created 160×200
  palette-indexed mahogany wood-grain desk wings composite seamlessly around
  the pixel-exact 320×200 desk blotter across 320..640×200. Sub-screens
  (`office.pic` index 1 Ledger, etc.) drop back to centered 320×200; index 10
  (Bank) now has its own wings (see Bank). Escape menu, hotspots, and live resize verified.

- [x] General ledger. The open book. Extended widescreen side-wing art for the
  closed ledger cover (`OFFICE.PIC` index 1, `src/recomp/wings/wing_ledger1.h`:
  newly created green-veined gray marble with the torn-paper speckled top and
  bottom edges) and the open ledger pages (`OFFICE.PIC` indices 2..8,
  `wing_ledger2.h`..`wing_ledger8.h`: ledger paper continuing each page
  background with the torn-paper edges) via `wide_wings.c`, around the
  pixel-exact 320×200 picture. Cover verified in game at 16:9 (424×200);
  pages 2..8 checked as palette-matched previews, not yet captured in game.

- [x] Calendar. The month page, and a quarter-end. The month grid and date
  dialog are drawn over the ledger cover (`OFFICE.PIC` index 1), so they get
  the same marble wings (`wing_ledger1.h`). Date dialog over the cover
  verified in game at 16:9.

- [x] Guide to Dinosaurs. Its menu, then `about.pic`, `whatare.pic`,
  `types.pic`, `sizes.pic`, `ages.pic`, `evol.pic`, `theories.pic`, and
  `recons.pic`. Verified menu and pages centered 4:3 at 16:9, including wide
  Park/Dino City drop-to-320 and restore via `run_picker_screen`.

- [x] Park. Draw past column 320 (`c532159`, PR #154). Defaults to 16:9
  (424x200) and resizes dynamically across 320..640x200 as the SDL window
  resizes, mapping the mouse and scroll (`ds:0x3DEE`, `0..640-SCREEN_W`)
  across the full park width while keeping 320x200 art screens centered.

- [x] Re-center the bottom `JUN`/thumbs-up icon bar on live mid-park window
  resize. `vga_apply_resize_to_guest` (`runtime16.c`) now shifts active
  `layout_bottom_icon_bar` records (`ds:[0x3C56]`, `ds:[0x95F3]`) and the
  optional `JUN` widget (`ds:[0x3C68]`, `ds:[0x95ED]`) by `(new_w - old_w) / 2`
  and re-strides the active Mode X display page in place before updating CRTC
  Offset (0x13) so live resizes and wide->320 transitions never flash split
  scanlines. Dino City's centered banner X (`ds:[0xBB22]`) is recomputed in
  `fn_24896` on every frame, and MECC/Manley intro cards track their backdrop
  colour (`g_intro_card_colour`) so live widening fills cleanly. Verified live
  across 424<->568<->640 in Park, Dino City, and MECC card.

- [x] Unclip animated sprites and extend horizontal `.ACT` travel across
  widescreen side wings. `wide_wings.c` now keeps per-Mode-X-page (0 and 1)
  160×200 wing buffers reset on every `refresh_back_window` (`fn_0C1F6`),
  composited for the active CRTC display page in `vga_flush` (`runtime16.c`).
  `draw_shape_clipped` (`fn_10224`) and `draw_sprite_clipped` (`fn_10606`)
  plot out-of-320px RLE sprite pixels onto the left/right wing buffers
  (`[-160..479]`), including sprites entirely over a wing. `.ACT` setters
  `fn_1AB88` (`SET_X`), `fn_1ADEE` (`SET_VX`), `fn_1AE37` (`SET_TARGET_X`),
  and `fn_1AE7F` (`SET_WAIT_OP`) extend off-screen horizontal spawn and wait
  thresholds by the active wing margin while leaving stationary edge-mounted
  actors untouched. Verified headlessly at 424×200 (16:9), 640×200 (ultrawide),
  and 320×200 (`DINO_WIDE=0`) on Title (teal sauropod & edge dinos unclipped),
  Mall (hot-dog cart & roller-skating dino traveling across both wings), and
  Office/Escape menu. Follow-up full clipping audit (all 57 `.ACT` files and
  sprite/animation blitters): extended Diner buzzing fly (`update_flyby_critter`
  / `fn_1FFA3`) horizontal spawn and off-screen despawn bounds by
  `wide_wings_margin()` under `DINO_DYNAMIC_VGA`, and guarded
  `wide_wings_draw_rle_sprite` on `clip_left <= 0` / `clip_right >= 319` so
  sub-rectangle horizontal clips (e.g. Bank window walkers) cannot leak into
  side wings. Verified live window resize (16:9 <-> ultrawide 640×200), Title,
  Mall, Office, and Bank in-game.

- [x] Mall. Extended widescreen side-wing art (`MALL.PIC` index 0) via
  `wide_wings.c` (`src/recomp/wings/wing_mall.h`): newly created 160×200
  palette-indexed night sky, mountains, forest, dual roads with matching yellow
  dashed lines, sidewalks, and foreground hedges composite seamlessly around
  the pixel-exact 320×200 strip mall across 320..640×200. Shop clicks, Escape
  menu, and transitions verified at 424×200, 640×200, and 320×200.

- [x] Real estate. `realest.pic`, choosing the land. Extended widescreen
  side-wing art (`REALEST.PIC` index 0, `src/recomp/wings/wing_realest.h`):
  newly created 160×200 corkboard wings around the pixel-exact 320×200
  picture, on both the land-type and plot-selection views. Verified parcel
  selection, BUY, and plot purchase at 16:9.

- [x] Blueprint. `blueprnt.pic`, buying the pens. Extended widescreen
  side-wing art (`BLUEPRNT.PIC` index 0, `src/recomp/wings/wing_blueprnt.h`):
  newly created solid black wings (palette index 0xFF) matching the picture's
  4-pixel black outer border. Fixed dual-slot wing tracking for `fn_0F033`
  (`wide_wings_set_load_slot` + `wide_wings_sync_scroll` in `refresh_back_window`
  and `vga_flush`) so switching between Real Estate/Auction (`DG_SCROLL=0`)
  and Blueprint (`DG_SCROLL=320`), or between `EMPOFF.PIC` views 0 and 1,
  immediately swaps and resets both Mode X page wing buffers. Verified
  in-game at 16:9 (424×200): stale corkboard wings gone, seamless black
  border.

- [x] Dino City. `dinomart.pic`. Buying a dinosaur, then placing it in a
  pen. The view pans when the cursor reaches the side of the picture.
  Widescreen: `DINOMART.PIC` is one 640x200 panorama (two 320x200 halves),
  so Dino City enters wide (`vga_set_wide_screen(cpu, 1)`) and leaves wide
  mode on exit. The blueprint placement screen (`open_item_screen`,
  `BLUEPRNT.PIC`) and the Guide to Dinosaurs (`run_picker_screen`) drop
  back to centered 320x200 and restore wide mode on return. The CURRENT
  CAPITAL cash text (`fn_1E440`, x 0xB9) and the blinking T. rex head
  (`fn_0B354`/`fn_0B40A`, x 0x89) shift by `(SCREEN_W - 320) / 2` with the
  centered banner; the parked delivery truck X uses `SCREEN_W + 1`.
  Verified at 424x200, 568x200 and 640x200.

Intro screens (branch `widescreen/intro-screens`):

- Audit. `MECC.PIC` is not loaded by the exe at all. The publisher cards
  and the title all come from `CREDITS.PIC`: index 1 (solid white) plus
  `MECC.ACT` for the MECC card (`fn_17E58`), index 0 (solid black) plus
  `MANLEY.ACT` for the Manley card (`fn_180AF`), index 2 (painted park
  scene with NEW GAME / OLD GAME / EXIT TO DOS) plus `CREDITS.ACT` for the
  title (`fn_19224`). Indices 3..7 are later credit pages.
- MECC card: backdrop is flat white, and the logo x is already
  `(SCREEN_W - width) / 2`, so it goes wide with no new art.
- Manley card: backdrop is flat black; the ACT actors keep their 320-based
  x, so `fn_19962` adds `(SCREEN_W - 320) / 2` while the cards are wide.
- Title: `CREDITS.PIC` index 2 is painted edge to edge (left edge about
  rgb(231,211,178), right edge about rgb(215,113,56)), with the three
  buttons painted into the scene. It needs extended art to go wide, so it
  stays centered 4:3. Needed art: a 640x200 version of the title scene in
  the same palette, extending the sky/trees on the left and the path and
  foliage on the right by 160 px each, with the buttons kept centered.
  Code-side, the hotspots (New Game x 0x32..0x65, Old Game x 0x88..0xBB,
  Exit x 0xDB..0x10E, all y 0x8E..0xB7), the button highlights at x 0x32 /
  0x88 / 0xDB, the logo slide start x 0x140 and the logo clip rect
  (0x2D, 0, 0x8B, 0x13F) in `fn_18E69` would then shift by
  `(SCREEN_W - 320) / 2`.
- Change: new helpers at the top of `src/recomp/gen/recomp_009.c` (only
  under `DINO_DYNAMIC_VGA`). `intro_card_wide_begin` turns wide mode on at
  the start of `fn_17E58` and `fn_180AF` and paints columns
  320..SCREEN_W-1 with the card colour. Before each `fn_1005A` present
  (4 in MECC, 2 in Manley) `intro_card_fill_right` repaints those columns
  in window 2 only, because repainting the display windows there erased
  the right part of the centred Manley logo at 640. `intro_card_wide_end`
  blacks out pages 0, 1 and 2 before turning wide mode off, at title entry
  `fn_19224` and on the Manley skip path; without that, the wide frame was
  re-read in the 320 layout and showed a split, scanlined Manley logo for
  two frames.
- Verified with enhancements off at 320, 424, 568 and 640 wide: MECC logo
  centre x 159.5 / 211.5 / 283.5 / 319.5, Manley 158.5 / 210.5 / 282.5 /
  318.5, full-width flat backdrops, black transition frames, title back at
  320 wide. `make test` 138/138.

All 320x200 screens now have extended widescreen side-wing art (except
pure-black-border Guide pages `WHATARE.PIC`, `SIZES.PIC`, `AGES.PIC` which
are already seamless at 16:9): title (`CREDITS.PIC` index 2), bank / office / ledger / calendar (`OFFICE.PIC`), mall
(`MALL.PIC`), real estate (`REALEST.PIC`) and blueprint (`BLUEPRNT.PIC`,
two separate 320x200 screens), employees (`EMPOFF.PIC`, two separate
320x200 corkboards), diner (`DINER.PIC`), general store (`STORE.PIC` +
`BLUEPRNT.PIC`), window shopping (`WINSHOP.PIC`), auction (`AUCTION.PIC` +
`BLUEPRNT.PIC`), top ten (`TOPTEN.PIC`), foreclosure (`NICETRY.PIC`),
ending (`BAPA.PIC`), and the Guide to Dinosaurs pages (`ABOUT.PIC`,
`AGES.PIC`, `EVOL.PIC`, `TYPES.PIC`, `THEORIES.PIC`, `SIZES.PIC`,
`RECONS.PIC`, `WHATARE.PIC`). Load/save and the Escape menu are dialogs
over the current screen.

- [x] Diner. `diner.pic`. Meat, plants, and seeds. Extended widescreen
  side-wing art (`DINER.PIC` index 0, `src/recomp/wings/wing_diner.h`):
  newly created 160×200 teal/white diamond-tile floor continuing the
  screen's lattice around the pixel-exact 320×200 picture.

- [x] General store. `store.pic`. Fences, concessions, and advertising.
  Extended widescreen side-wing art (`STORE.PIC` index 0,
  `src/recomp/wings/wing_store.h`): newly created 160×200 wood-grain
  table-top wings around the pixel-exact 320×200 picture.

- [x] Window shopping. `winshop.pic`. Extended widescreen side-wing art
  (`WINSHOP.PIC` index 0, `src/recomp/wings/wing_winshop.h`): newly created
  160×200 4×4 Bayer ordered-dither periwinkle-to-cobalt vertical gradient
  matching the background ramp. Verified in-game at 16:9 (424×200).

- [x] Employees. `empoff.pic`. Hire and fire. Extended widescreen side-wing
  art for both corkboard views (`EMPOFF.PIC` index 0 and index 1,
  `src/recomp/wings/wing_empoff0.h`, `wing_empoff1.h`): newly created 160×200
  corkboard wings around the pixel-exact 320×200 picture.

- [x] Auction. `auction.pic`. Bidding, then placing the dinosaur. Extended
  widescreen side-wing art (`AUCTION.PIC` index 0,
  `src/recomp/wings/wing_auction.h`): newly created 160×200 warm brown barn
  interior walls, perspective cage-bar bay + timber post on the right, and
  speckled sandy floor; dual-slot `BLUEPRNT.PIC` placement switches wings
  automatically via `wide_wings_sync_scroll`. Verified via palette-matched
  16:9 (424×200) preview (in-game entry/bidding/placement previously
  verified at 16:9).

- [x] Guide to Dinosaurs. `OFFICE.PIC` index 9 (main menu) and topic pages
  (`THEORIES.PIC`[0], `RECONS.PIC`[0], `ABOUT.PIC`[0..20], `TYPES.PIC`[0..6],
  `EVOL.PIC`[0..1]; `WHATARE.PIC`, `SIZES.PIC`, `AGES.PIC` already have
  pure black backgrounds). Extended widescreen side-wing art
  (`src/recomp/wings/wing_guide.h`): newly created 160×200 solid-background
  wings matched to each screen's VGA palette index. Verified in-game at 16:9
  for `OFFICE.PIC`[9] and `THEORIES.PIC`[0] (plus `ABOUT.PIC`[0] wing
  activation in log); remaining topic pages verified via palette analysis.

- [x] Top ten. `topten.pic`. Extended widescreen side-wing art (`TOPTEN.PIC`
  index 0, `src/recomp/wings/wing_topten.h`): newly created solid teal wings
  matching the background. Checked as a preview; flames, table,
  score badge, click-to-exit back to Title verified centered 4:3 at 16:9.

- [x] Foreclosure. `nicetry.pic`. Extended widescreen side-wing art
  (`NICETRY.PIC` index 0, `src/recomp/wings/wing_nicetry.h`): newly created
  vertical brown wood-grain wings. Checked as a preview; plaque drop
  animation and clean transition to Top Ten verified centered 4:3 at 16:9.

- [x] Ending picture `bapa.pic`. One 320×200 picture, stored beside
  `nicetry.pic` ("BEST AMUSEMENT PARK AWARD", shown for a #1 Top Ten finish).
  Extended widescreen side-wing art (`BAPA.PIC` index 0,
  `src/recomp/wings/wing_bapa.h`): newly created pink dithered gradient, light
  on the left and dark on the right. Checked as a preview; verified centered
  4:3 at 16:9 (name entry dialog, zoom animation, and clean
  transition to Top Ten).

- [x] Load and save. The name list and the save-name field, from Old Game
  and from the Escape menu. Fixed `escape_menu` (`recomp_007.c`) calling
  `settings_menu_begin`/`end` outside its `run_dialog` loop, which had caused
  the port rows (`ENHANCEMENTS/ECONOMY/WIDESCREEN`) to paint over and steal
  clicks in Save Game, Load Game, and confirmation sub-dialogs. Verified clean
  at 16:9.

- [x] Escape menu. Over the office and over the park, including the port
  rows. Verified centered over Office (16:9) and wide Park (640x200).

- [ ] Tighten the economy. With the switch on, admission is 500 and the
  three off-season attendance slots are 50, and the game is now very easy.
  Bring it back to a park that can fail. Starting cash and the loan
  ceiling stay 5000 until a pass says otherwise. The file on disk stays
  original. Default on.

- [x] Make the tutorial optional, and make taking it a guided opening.
  The one in the game barely says what to do, and a new player can ruin
  the park before it starts. At the start they choose. Skip leaves every
  purchase open. Taking it walks them through one plot of the right land,
  the right dinosaur, and the right food, and it does not let those
  choices go wrong.

## Working rules

- Fidelity (2026-12-14, Paul: "we don't need to be purists"): preserve
  observable game behavior, not exact machine state. Tests compare what
  callers consume: return values, out-params, memory and global writes,
  port I/O, SP, and the screen or frame. Scratch registers and flags no
  caller reads are not compared; a flag a caller reads still is. Check the
  callers before narrowing, and write the reasoning down. Quirks and bugs
  may be dropped or fixed, each called out in the commit message, the PR,
  and the function's docs page under "Deviations from original". The six
  existing examples used the stricter full-state rule and stay as they are.
- Handoff docs: `docs/DECOMP_PLAYBOOK.md` (how to work),
  `docs/LEDGER.md` / `docs/ledger.csv` (what is next; `make ledger`),
  `docs/GLOBALS.md` (field mappings), `docs/WIDESCREEN_GUIDE.md` and
  `docs/widescreen-survey.md` (widescreen).

- Docs first: update the documentation and instructions (this file,
  `docs/DECOMP_STRATEGY.md`, the README, example write-ups) before any code
  change.
- Readable native C is the goal, so the cleaned function and the readable
  reading may be the same code. Separate `_plain` readability experiments
  are dropped going forward and are no longer part of the loop (decision
  2026-12-14). The existing experiment files in `src/recomp/examples/` and
  their tests stay as history and keep running in `make test`.
- Decisions (2026-12-14, Paul; playbook section 9):
  - A name inferred from behavior is allowed as standard practice and is
    marked "inferred" in a source comment, the docs page and GLOBALS.md
    where relevant. Names traced from symbols or callers need no mark.
  - The old lifted code stays commented above the cleaned body until the
    function goes native C in Phase 2; then it is removed (git history and
    `docs/examples/` keep it).
  - The 15 pre-playbook host bodies (ledger status `host-recheck`) are
    re-checked against the current standard first: a fidelity test of
    observable behavior against the lifted asm, deviations documented.
  - fn_04801 (`is_path_separator`, inferred) goes into the game and stays
    the worked example.
  - A reviewer bot reviews routine PRs: open the PR, request its review,
    merge after approval and a passing `make test`. Paul reviews only
    stop-and-ask cases: behavior changes, widescreen behavior changes,
    anything untestable, and policy changes.
- Tests are required. For cleaned
  functions, derive the test from the lifted code to check the observable
  behavior; it does not drive the design. The old lifted code stays
  commented above the cleaned body until the function goes native.
- `make test` for logic. `make -j8 bin/dinopark` when a file the game links
  changes.
- Commit with a one-shot author. Do not change git config. Do not force-push.
- The remote is `git@github.com:domrein/dinoparktycoonrecomp.git`.
- [x] Decompile core game helpers batch 32 (all 11 lifted functions left in `recomp_010.c`), each with a
  4000-case full-state fidelity test: `title_intro_click_handler` (`0x1863E`),
  `screen_mode_2_click_handler` (`0x1898A`), `park_view_intro_click_handler` (`0x18C63`),
  `step_title_screen` (`0x19158`), `start_title_screen` (`0x19224`), `enter_credits_screen` (`0x193A8`),
  `credits_click_handler` (`0x193CE`), `fade_credits_palette` (`0x193F2`), `run_exit_sequence` (`0x19509`),
  `reset_all_object_records` (`0x19840`) and `run_object_script_command` (`0x1A649`).
  Screen constants: `0x19224` keeps its existing widescreen hook `intro_card_wide_end`
  (title picture credits.pic index 2 is 320x200 painted art, stays centred 4:3), unchanged.
  No other 320/200/4:3 constants in these functions. `0x19509` keeps its enhancements hook.
  `0x19840` has no caller found in DINOPARK.EXE (dispatch only).
  `0x19158`, `0x19224` and `0x193CE` carry unreachable copies of the next routines after their retf;
  kept in the comments. No timing busy-waits in this batch.
- [x] Decompile core game helpers batch 33 (the 8 lifted functions in `recomp_009.c` from `0x14211`), each with a
  4000-case full-state fidelity test: `draw_draw_list` (`0x14211`),
  `update_actor_slots` (`0x14326`), `plan_actor_path` (`0x14AB3`),
  `init_park_actors` (`0x1555C`), `update_park_actor_sprites` (`0x15615`),
  `step_dino_ai_4a3a` (`0x15764`, Albertosaurus), `step_dino_ai_4ca2`
  (`0x15BE6`, Coelophysis) and `step_dino_ai_4cde` (`0x15CBF`, Corythosaurus).
  The lifted tails of `0x15764` and `0x15CBF` also held two separate species
  handlers, `0x1590A` (Allosaurus, `step_dino_ai_4ab2`) and `0x15E16`
  (Diplodocus, `step_dino_ai_4d56`); both are cleaned in their own files with
  their own tests, but neither was in the dispatch table at that time (947 entries), so indirect
  calls through their species pointers missed. Both were added later with the park-open fix; the dispatch table is now 955 entries.
  Constants recorded, unchanged: `0x14326` compares a slot position with
  `0x280` (640), a coordinate limit rather than a 320/200 screen size;
  the Diplodocus init at `0x15E16` stores `0x7B` (123) and `0x15` (21) to
  record +0xC and +0xE. `0x15CBF` is port_int in the ledger only because its
  tail data decodes as port instructions; its widescreen column is no.
  No timing waits in these functions.
- [x] Decompile core game helpers batch 36 (the 8 lifted functions in `recomp_009.c`: `0x15F9E`, `0x161C8`,
  `0x16692`, `0x169B3`, `0x16B49`, `0x17118`, `0x17167`, `0x17751`), each with a 4000-case full-state fidelity test:
  `step_dino_ai_4e0a` (Edmontosaurus), `step_dino_ai_4edc` (Pentaceratops), `step_dino_ai_5062` (Tyrannosaurus),
  `step_dino_ai_51e8` (Deinonychus), `step_dino_ai_52ba` (Hadrosaurus), `load_pens_picture`,
  `randomize_pen_frame_offsets` and `clear_pen_record_marks` (names inferred).
  The lifted tails also held four separate species handlers, cleaned in their own files with their own tests:
  `0x160F9` (Panaplosaurus, `step_dino_ai_4ea0`), `0x163B8` (Saurolophus, `step_dino_ai_4f72`),
  `0x16897` (Triceratops, `step_dino_ai_5116`) and `0x16A9A` (Hypsilophodon, `step_dino_ai_529c`).
  None of the four was in the dispatch table at that time (947 entries), so indirect calls through their species pointers missed. All four were added later with the park-open fix; the dispatch table is now 955 entries.
  Constants recorded, unchanged: `0x15F9E` is port_int in the ledger only because a word of its tail jump table
  decodes as `in al, dx`; it does not access a port. `0x16692` has `mov bx, 0xC8` twice, the divisor of
  `rand() % 200` stored to record +0x28, a random range rather than the 200-line screen height.
  No 320/200/4:3 screen constants. No timing waits; the loops in `0x17167` and `0x17751` are counted loops.
- [x] Decompile core game helpers batch 35 (11 lifted functions in `recomp_012.c`), each with a
  4000-case full-state fidelity test: `draw_cash_caption` (`0x20319`),
  `picture_view_click_handler` (`0x2078E`), `enter_picture_view_screen` (`0x20817`),
  `draw_report_year_buttons` (`0x20BF0`), `draw_triple_line` (`0x20E28`),
  `draw_quarterly_admission_columns` (`0x21A8F`), `draw_pen_selection_marker` (`0x21CAC`),
  `enter_office_screen` (`0x228FB`), `office_help_key_handler` (`0x22964`),
  `office_screen_draw_hook` (`0x229E8`) and `plural_suffix` (`0x22A4B`).
  Screen constants: none of these 11 has a 320/200/4:3 constant. `0x21CAC` draws at world x `0x24F`
  and `0x21A8F` starts its columns at x `0x188` (world coordinates), kept as in the image.
  `0x20E28` has no caller found in DINOPARK.EXE (dispatch only). The giants `0x20E95` and `0x21F3B`
  in `recomp_012.c` are left lifted. No timing busy-waits in this batch.
- [x] Decompile core game helpers batch 37 (13 lifted functions in `recomp_012.c`), each with a
  4000-case full-state fidelity test: `store_help_key_handler` (`0x23514`),
  `enter_store_screen` (`0x23AAE`), `setup_store_screen` (`0x24532`),
  `reload_blueprint_picture` (`0x24626`), `draw_dinomart_species_picture` (`0x247FA`),
  `position_dinocity_banner` (`0x24896`), `species_has_pen_space` (`0x25019`),
  `draw_centered_money_box` (`0x258BB`), `enter_picture_text_screen` (`0x26197`),
  `picture_screen_click_handler` (`0x261C0`), `picture_text_draw_hook_noop` (`0x26290`),
  `unreferenced_noop_hook` (`0x262A0`) and `picture_text_help_key_handler` (`0x26319`).
  Screen constants: none of these 13 has a 320/200/4:3 constant. `0x24896` keeps its
  existing `DINO_DYNAMIC_VGA` hook, which centres with `SCREEN_W`. `0x262A0` has no
  caller found in DINOPARK.EXE (dispatch only). The giants `0x20E95`, `0x21F3B` and
  `0x25FE2` in `recomp_012.c` are left lifted. No timing busy-waits in this batch.
- [x] Decompile core game helpers batch 39 (12 lifted functions in `recomp_014.c`), each with a
  4000-case full-state fidelity test: `format_count_or_article` (`0x2D2FC`),
  `plural_suffix_for_name` (`0x2D34A`), `clear_species_pool` (`0x2D760`),
  `add_species_to_pool` (`0x2D772`), `take_random_species_from_pool` (`0x2D79A`),
  `species_pool_count` (`0x2D808`), `end_park_session` (`0x2E598`),
  `show_memory_error` (`0x2E5C1`), `find_heap_paragraphs` (`0x2F041`),
  `compact_heap_far` (`0x2F0C3`), `lock_resident_handle` (`0x2F55B`) and
  `handle_block_size` (`0x2F576`). Names inferred.
  Screen constants: none of these 12 has a 320/200/4:3 constant.
  `0x2D79A`'s lifted body runs on into `0x2D808` after its retf; that tail is
  unreachable and stays only in the commented lifted copy.
  `0x2F55B` tail-jumps into `lock_handle` at `0x2F50C` (kept as the lift's dispatch).
  `0x2F55B` and `0x2F576` have no direct caller found in DINOPARK.EXE (dispatch only).
  Original quirk kept: `0x2D34A` tests the byte before an empty name (len 0, dec ax = 0xFFFF).
  No timing waits in these functions.

- [x] Decompile core game helpers batch 38 (13 lifted functions in `recomp_013.c`), each with a
  4000-case full-state fidelity test: `theories_screen_enter_hook` (`0x266F3`),
  `picker_screen_draw_hook` (`0x2709F`), `picker_screen_event_handler` (`0x2710D`),
  `evol_screen_enter_hook` (`0x2742F`), `evol_screen_draw_noop` (`0x2744B`),
  `enter_evol_screen` (`0x274F1`), `enter_ages_picture_screen` (`0x2763E`),
  `ages_types_draw_noop` (`0x2768D`), `enter_types_picture_screen` (`0x2782A`),
  `enter_types_screen` (`0x27879`), `enter_whatare_picture_screen` (`0x2796E`),
  `reset_auction_state` (`0x27B0F`) and `clear_auction_removed_flags` (`0x27B4F`).
  Screen constants: none of these 13 has a 320/200/4:3 constant. The lifted bodies of
  `0x2742F`, `0x2744B`, `0x2763E`, `0x2768D` and `0x2796E` set `cpu->cs = SEG_2619` although
  those entries are in segment 2742 (split tails); kept as lifted. `0x2710D` has four
  unreachable duplicate jmps, kept only in the commented lifted copy. The other lifted
  functions in `recomp_013.c` are left for later. No timing busy-waits in this batch.
- [x] Decompile core game helpers batch 40 (12 lifted functions in `recomp_015.c`), each with a
  4000-case full-state fidelity test: `probe_ems_driver` (`0x2FB3E`), `init_swap_file_loader`
  (`0x2FB80`), `close_swap_file` (`0x2FB90`), `store_block_in_swap_file` (`0x2FB9B`),
  `load_block_from_swap_file` (`0x2FC0D`), `open_swap_file` (`0x2FC9C`),
  `misaligned_init_xms_loader` (`0x2FCAB`), `free_xms_block` (`0x2FCF9`),
  `store_block_in_xms` (`0x2FD04`), `load_block_from_xms` (`0x2FDAF`), `probe_xms_driver`
  (`0x2FE4B`) and `misaligned_init_extmem_loader` (`0x2FE69`). These are the memory manager's
  EMS, swap-file, XMS and extended-memory loader routines, reached through the loader
  descriptor slots. Screen constants: none of these 12 has a 320/200/4:3 constant.
  No timing busy-waits in this batch. `0x2FF5F`, `0x2FF76`, `0x2FFE7`, `0x3007A`, `0x30132`
  and `0x301F5` in `recomp_015.c` are left lifted.
- [ ] Open question (batch 40): the lifted entries `0x2FCAB` and `0x2FE69` start one byte early,
  on the `00` padding byte after the previous `ret`. The padding plus the real `push si` /
  `push di` decodes as `add ss:[bp+0x57], dl`. The XMS loader descriptor `ds:0x7486` init slot
  holds `0x0E9C` (linear `0x2FCAC`) and the extended-memory loader descriptor `ds:0x74B2` init
  slot holds `0x105A` (linear `0x2FE6A`). Neither real entry is in the dispatch table, so those
  init calls are dispatch misses in the port. Both lifted bodies were cleaned as they are.
  Lifting `0x2FCAC` and `0x2FE6A` and adding their dispatch entries would change port behavior
  and is left for a decision.

- [x] Decompile core game helpers batch 42 (9 lifted functions in `recomp_013.c`), each with a
  4000-case full-state fidelity test: `enter_ages_screen` (`0x27764`),
  `whatare_screen_click_handler` (`0x279A7`), `enter_whatare_screen` (`0x27A52`),
  `mark_auction_species_removed` (`0x27C6A`), `draw_centered_text_lines` (`0x27D79`),
  `auction_bidding_continues` (`0x27E7E`), `disable_auction_icons` (`0x28025`),
  `read_save_slot_name` (`0x2994D`) and `shift_ledger_entries` (`0x2C7E2`).
  Screen constants: none of these 9 has a 320/200/4:3 constant. The lifted body of `0x27764`
  runs past its retf into `0x2782A`, and that of `0x279A7` into `0x27A52` and `0x27B0F`;
  nothing before the retf jumps there, so the cleaned bodies stop at the retf (the tails stay
  in the commented lifted copies). `0x279A7` sets `cpu->cs = SEG_2619` although it is in
  segment 2742; kept as lifted. Comment fix: `draw_types_page` said ds:0x6BED is "types.pic";
  the EXE string there is "whatare.pic". The three big ones in `recomp_013.c` (`0x26876`,
  `0x2769D`, `0x2954F`) are left for later. No timing busy-waits in this batch.
- [x] Decompile core game helpers batch 41 (last 6 lifted functions in `recomp_011.c`), each with a
  4000-case full-state fidelity test: `update_mall_scene` (`0x1BDA2`),
  `food_shop_help_key_handler` (`0x1F5FF`), `draw_food_stock_counts` (`0x1FB8B`),
  `place_flyby_critter` (`0x1FE28`), `start_food_shop_screen` (`0x201E8`) and
  `show_buy_screen_help` (`0x202CA`). Names inferred.
  Screen constants: `0x1FE28` compares the mouse against placement bounds built from
  `0x13A` (314, right) and `0xB1` (177, bottom), minus font extents. Not 320/200,
  recorded here and unchanged. `0x1BDA2` draws its clock/temperature box at
  x `0xA4`, y `0x74`, size `0x19` by 7, and centres the text on `0xB0`; these are
  mall panel coordinates, recorded and unchanged. No other 320/200/4:3 constants.
  `0x1F5FF` jump table data after its retf, and the tail of `0x202CA`
  (draw_cash_caption), are unreachable and stay only in the commented lifted copies.
  `0x202CA` has no direct caller found in DINOPARK.EXE (dispatch only).
  No timing waits in these functions. `recomp_011.c` has no lifted functions left.
