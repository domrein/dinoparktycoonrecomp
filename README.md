# DinoPark Tycoon recompilation

macOS port of a static recompilation. SDL2 draws the window. Music goes through the system MIDI synth, and effects go through SDL.

The original game is not in this repository. DinoPark Tycoon is a commercial 1993 release. Do not add the executable, pictures, music, saves, or any other game files.

Point `original/` at a copy you already have (that path is gitignored), then from this directory:

```
make run
```

`DINO_MUSIC=0` silences the theme. `DINO_SFX=0` silences effects.
