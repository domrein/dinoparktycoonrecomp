#!/bin/bash
# Drive a 1280x720 window through the opening purchases and click PARK.
# Usage: tools/repro_park_open_memory_error.sh DISPLAY MODE [DINO_X,DINO_Y]
# MODE is guided (OK on the tutorial prompt), skipped (Cancel), or none
# (builds from before the tutorial prompt). Default dino click is the
# Ornithomimus slot at 1230,290.
# Start the game first, from the directory that holds the game files.
# This script sends clicks only. It contains no game assets.
set -e
DISP="$1"
MODE="$2"    # guided, skipped, none
DINO_XY="${3:-1230,290}"

clk() {
  for p in "$@"; do
    x=${p%,*}; y=${p#*,}
    DISPLAY="$DISP" xdotool mousemove $x $y
    sleep 0.25
    DISPLAY="$DISP" xdotool mousedown 1
    sleep 0.25
    DISPLAY="$DISP" xdotool mouseup 1
    sleep 1.8
  done
}

# Wait for title screen and skip intro
sleep 5
DISPLAY="$DISP" xdotool mousemove 640 360 click 1
sleep 4
DISPLAY="$DISP" xdotool mousemove 640 360 click 1
sleep 4

# Click NEW GAME
clk 390,585
sleep 2

# Bank loan thumbs-up
clk 640,470
sleep 2

# Tutorial prompt: OK=690,470, Cancel=595,470, none=skip
if [ "$MODE" = "guided" ]; then
  clk 690,470
elif [ "$MODE" = "skipped" ]; then
  clk 595,470
fi
sleep 3

# Mall -> Real Estate -> Desert -> BUY -> plot 1 -> thumbs-up
clk 340,480
sleep 2
clk 340,360 760,680 290,190 760,680
sleep 2

# Mall -> General Store -> FENCES -> Wood -> BUY -> plot 1 -> thumbs-up -> thumbs-up
clk 920,480
sleep 2
clk 645,190 340,310 635,680 290,190 805,680 805,680
sleep 2

# Mall -> Dept of Employment -> Tour Guide -> HIRE -> thumbs-up -> thumbs-up
clk 950,210
sleep 2
clk 320,510 835,535 760,680 760,680
sleep 2

# Mall -> Dino City -> dino -> BUY -> wait hatch -> plot 1 -> thumbs-up -> thumbs-up
clk 640,210
sleep 3
clk "$DINO_XY" 720,680
sleep 4
clk 290,190 720,680 805,680
sleep 2

# Mall -> Dino Diner -> plants -> grass & flowers -> more x2 -> thumbs-up
clk 320,210
sleep 2
clk 690,195 310,460 540,485 540,485 760,680
sleep 2

# Mall -> PARK
clk 760,680
sleep 15
