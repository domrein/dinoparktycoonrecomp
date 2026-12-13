# DinoPark Tycoon recompilation

macOS port of a static recompilation. SDL2 draws the window. Music goes through the system MIDI synth, and effects go through SDL.

The original game is not in this repository. DinoPark Tycoon is a commercial 1993 release. Do not add the executable, pictures, music, saves, or any other game files.

Point `original/` at a copy you already have (that path is gitignored), then from this directory:

```
make run
```

A hamburger in the corner opens the game's menu, the same one Escape opens while the park is running. Music and Sound FX on that menu also control the host players. Enhancements, the rebalanced economy, and widescreen are extra rows on it. A click on the MECC card or the Manley card goes to the title. With enhancements off, those cards ignore the mouse, and Exit to DOS plays them again before it leaves. Economy starts on: opening admission is $5.00, and each land type's worst quarter keeps half of peak attendance. The original table is the Off side of that switch. Widescreen starts on: the window fills the display and the 4:3 picture stays centered, with bars on the sides. Off is the 1600×1200 window. The choice is kept in `work/port.cfg`.

`DINO_MUSIC=0` silences the theme for that launch. `DINO_SFX=0` silences effects. `DINO_ENHANCE=0` starts with enhancements off. `DINO_ECONOMY=0` starts on the original economy table. `DINO_WIDE=0` starts in the 4:3 window.
