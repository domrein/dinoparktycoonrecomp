# macOS build. The lifted C is the game; SDL2 is the window.
# Run from this directory so original/ and work/ resolve.
# Each translation unit is its own object, so a host edit does not rebuild
# the generated game.

CC      := clang
CFLAGS  := -std=c17 -O1 -w -DRECOMP_MEM_HOOK -DSDL_MAIN_HANDLED \
           -Isrc -Isrc/recomp $(shell pkg-config --cflags sdl2) -pthread
LDFLAGS := $(filter-out -lSDL2main,$(shell pkg-config --libs sdl2)) -pthread \
           -framework AudioToolbox

SRC := src/boot.c \
       src/recomp/cpu.c \
       src/recomp/runtime16.c \
       src/recomp/dino_impl.c \
       src/recomp/video.c \
       src/recomp/music.c \
       src/recomp/ems.c \
       src/recomp/digi.c \
       $(wildcard src/recomp/gen/recomp_*.c)

OBJ := $(patsubst src/%.c,bin/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

.PHONY: all run clean
all: bin/dinopark

bin/dinopark: $(OBJ)
	mkdir -p bin
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

bin/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEP)

run: bin/dinopark
	./bin/dinopark

clean:
	rm -rf bin
