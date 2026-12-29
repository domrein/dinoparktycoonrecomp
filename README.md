# DinoPark Tycoon recompilation

macOS and Linux port of a static recompilation. SDL2 draws the window. On the Mac, music goes through the system MIDI synth; Linux has no music backend yet and plays silence. Effects go through SDL on both.

The original game is not in this repository. DinoPark Tycoon is a commercial 1993 release. Do not add the executable, pictures, music, saves, or any other game files.

Point `original/` at a copy you already have (that path is gitignored), then from this directory:

```
make run
```

On Linux (tested on Debian 13, x86_64), install the toolchain and SDL2 first:

```
sudo apt-get install build-essential clang pkg-config libsdl2-dev
make run
```

The Makefile picks the platform from `uname -s`. Linux links no AudioToolbox, and `music.c` compiles a silent backend that logs `[music] no MIDI backend on this platform; music is silent` once. The game still hands it every XMI, so a real synth can be added there later without touching game code. Linux file names are case-sensitive and the DOS data is uppercase, so the host's file open and find-first match names ignoring case on Linux only. `make test` runs the same logic tests on both.

A hamburger in the corner opens the game's menu, the same one Escape opens while the park is running. Music and Sound FX on that menu also control the host players. Enhancements, the rebalanced economy, widescreen, and the tutorial are extra rows on it. A click on the MECC card or the Manley card goes to the title. With enhancements off, those cards ignore the mouse, and Exit to DOS plays them again before it leaves. Economy starts on: opening admission is $5.00, and each land type's worst quarter keeps half of peak attendance. The original table is the Off side of that switch. Widescreen starts on: the window fills the display and the 4:3 picture stays centered, with bars on the sides. Off is the 1600×1200 window. The choice is kept in `work/port.cfg`.

`DINO_MUSIC=0` silences the theme for that launch. `DINO_SFX=0` silences effects. `DINO_ENHANCE=0` starts with enhancements off. `DINO_ECONOMY=0` starts on the original economy table. `DINO_WIDE=0` starts in the 4:3 window. `DINO_TUTORIAL=0` turns off the optional guided opening and keeps the original game's tutorial behavior.

## Docs

- `todo.md`: the working rules and the open task list.
- `docs/DECOMP_STRATEGY.md`: why and how the lifted code becomes readable C (principles, fidelity policy, Ghidra).
- `docs/DECOMP_PLAYBOOK.md`: the operational handoff: work order, ledger, per-function loop, test harness patterns, naming, Phase 2 native C, guardrails, definition of done.
- `docs/LEDGER.md` / `docs/ledger.csv`: one row per function with its status and the next functions to take. Regenerate with `make ledger`.
- `docs/GLOBALS.md`: global and struct field mappings, with confidence.
- `docs/WIDESCREEN_GUIDE.md`: how the 320x200 assumption is built and the order to clean it; `docs/widescreen-survey.md` has every hit.
- `docs/balance-survey.md`: where play balance lives (VARS.DAT, the DGROUP price/species tables, constants in code), the balance functions and their ranks, and the quick wins. Balance functions are taken right after the widescreen-relevant ones.
- `docs/examples/`: six worked examples of the per-function loop.
- `tools/ghidra/`: headless Ghidra export scripts (output stays out of the repo).
