# Cleanup

The game is still a static recompilation. These are the steps that turn it into
code a person can fork and change, and that leave a clean base for the next
gameplay tweak.

## Goals

- Replace a lifted helper once its registers and its return are known. Keep
  the symbol so every call site still links, put the contract in a small C
  file, and delete the body in `src/recomp/gen/`. `longmath.h` is the pattern.
  `make test` covers the logic with no window and no game image.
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

## Done

- [x] The 5% cash step divides again. `fn_01736` had been returning the
  product, so the step was ×5250. `f550bc9`.
- [x] The signed remainder follows the dividend and pops the far frame.
  `59239be`.
- [x] Both 32-bit multiply entries are one product. The far entry is
  `fn_0163F` (SP += 4). The near entry is `fn_01AE8` (SP += 2). `BX` and `SI`
  stay. `e370d81`.
- [x] Music and sound effects play through the system MIDI synth and SDL.
  `31dd100`.
- [x] Exit to DOS quits. `32d4c6e`. The Options switch that can play the
  publisher cards again is still local. See Options below.

## To do

- [ ] Remove the stack probe. `sp_watch` logs every push from `cpu.h`, and
  `fn_031FF` in `recomp_002.c` calls it before printing "Stack overflow!".
  It found the Fences bug. It is not part of the game. Drop the function in
  `runtime16.c`, the hook in `push16`, the call in `fn_031FF`, and the
  `execinfo.h` include.

- [ ] Commit the Fences-tab fix on its own. In `fn_236F5` (`recomp_012.c`),
  `jmp word cs:[bx+0x47E]` targets four bodies still inside that function.
  The lift returned instead, so the `sub sp, 0x124` frame stayed live and
  the store quit. The fix is the switch on `bx` (0, 2, 4, 6). Always on.
  A replay through the store loaded `store.pic` three times and stayed up.

- [ ] Commit the sprite-cursor return on its own. Two jumps in `recomp_006.c`
  go to linear `0x9C87` (`pop ds, di, si, es, bp`, `cld`, `retf`) inside
  `fn_09ACB`. A missed dispatch left BP holding the sprite cursor, and the
  caller's `mov sp, bp` collapsed the stack. Always on.

- [ ] Land Options. `settings.c` and `settings.h` draw the plaque and keep
  `work/port.cfg`. Music and effects honor their rows (`music.c`, `digi.c`).
  Enhancements on: a click on the MECC card or the Manley card goes to the
  title (`recomp_007.c`, `recomp_009.c`), and Exit to DOS calls `dino_quit()`
  (`recomp_010.c`). Enhancements off: those cards ignore the mouse, and Exit
  plays them before it leaves. Defaults on. `DINO_MUSIC`, `DINO_SFX`,
  `DINO_ENHANCE`. The Makefile and the README go with this slice.

- [ ] Land the economy switch. `economy.c` rewrites the guest copy of the
  vars table after a successful load (`fn_28FF0` in `recomp_013.c`,
  `si == 0x16C`) and again when the row is toggled. Admission 350 becomes
  500. Attendance at vars 27, 31, and 35 goes from 33 to 50. Starting cash
  and the loan ceiling stay 5000. The file on disk is not written. Default
  on. `DINO_ECONOMY`. Off is the original table.

- [ ] Land widescreen. `video.c` fills the usable display with a borderless
  window and keeps the 4:3 picture centered, nearest-neighbor, with black
  bars. Off is the bordered 1600×1200 window. The picture is not stretched.
  The mouse maps through the destination rect, and `vga_apply_layout()`
  applies the choice immediately. Default on. `DINO_WIDE`. This follows
  Options, because the row lives on that plaque.

- [ ] Check the other indirect jumps that dispatch and then return. That is
  the Fences class: `jmp word cs:[bx+…]` or `jmp word ds:[…]` became
  `recomp_dispatch(...); return`, so a frame still on the stack is abandoned
  when the target is a label inside the caller. Sites still in that shape:

  - `recomp_011.c`: `cs:[bx+0x9F]`
  - `recomp_012.c`: `cs:[bx+0x2E4]`, `cs:[bx+0x4C4]`, `cs:[bx+0xFD]`
  - `recomp_013.c`: `cs:[bx+0x33C]`
  - `recomp_002.c`: `ds:[0x7B5A]`, `ds:[0x7918]`

  One table per commit. If the targets are bodies inside the same function,
  jump to them. If the target is a real other function, leave the dispatch.
  Always on.

- [ ] Keep replacing Borland helpers, one commit each, with a `make test`
  case. Next is the shift helper `fn_017DD`, then the dead fallthrough copy
  of the multiply left inside `fn_01613` (the live entries are already
  `fn_0163F` and `fn_01AE8`). The unsigned remainder at linear `0x1746`
  (cx 3) has no caller and no dispatch entry. Add it when a caller shows up.

- [ ] Name the cash settlement a tweak will edit. `fn_27ECA` applies the 5%
  step. `fn_28063` adds amount × 90 / 100 into the cash long at `ds:0xBAD4`
  (low) and `ds:0xBAD6` (high). Put a short comment on those two, or a thin
  wrapper beside `longmath.c`, when the formula itself is what changes. Do
  not rewrite the surrounding screen to get there.

## Working rules

- `make test` for logic. `make -j8 bin/dinopark` when a file the game links
  changes.
- Commit with a one-shot author. Do not change git config. Do not force-push.
- The remote is `git@github.com:domrein/dinoparktycoonrecomp.git`.
