/* screen.h - game-side screen geometry, one definition (WIDESCREEN_GUIDE step 3).
 *
 * Design: docs/SCREEN_H_DESIGN.md. The base size comes from the host's
 * vga_size.h, so VGA_W / VGA_H stay the single source of truth for both the
 * window and the game. Every name below evaluates to the original 320x200
 * value noted beside it; step 3 only routes constants here, step 4 (with
 * Paul's go-ahead) changes them.
 *
 * Use the name that matches the role, not the number: SCROLL_MAX and
 * SCREEN_W are both 320 today but are different quantities, as are
 * MOUSE_X_MAX and WORLD_RIGHT (both 639).
 */
#ifndef DINO_SCREEN_H
#define DINO_SCREEN_H

#include "vga_size.h"

/* Base sizes, in pixels. */
#define SCREEN_W          VGA_W                   /* 320 = 0x140: viewport width */
#define SCREEN_H          VGA_H                   /* 200 = 0xC8: viewport height */
#define WORLD_W           640                     /* 0x280: park map, 40 tiles x 16 px */

/* Full-screen .PIC art is always 320x200, whatever the viewport width.
 * The park map is built from two such pictures side by side
 * (fn_0F033 places half i at x = i * PIC_W in window 2). */
#define PIC_W             320                     /* 0x140 */
#define PIC_H             200                     /* 0xC8 */
#define PIC_PIXELS        (PIC_W * PIC_H)         /* 64000 = 0xFA00 */

/* Edges (last pixel). */
#define SCREEN_RIGHT      (SCREEN_W - 1)          /* 319 = 0x13F */
#define SCREEN_BOTTOM     (SCREEN_H - 1)          /* 199 = 0xC7 */
#define WORLD_RIGHT       (WORLD_W - 1)           /* 639 = 0x27F */

/* Centres. */
#define SCREEN_CX         (SCREEN_W / 2)          /* 160 = 0xA0 */
#define SCREEN_CY         (SCREEN_H / 2)          /* 100 = 0x64 */

/* Park scroll DG_SCROLL (ds:0x3DEE, mirrored ds:0x3C58) runs 0..SCROLL_MAX. */
#define SCROLL_MAX        (WORLD_W - SCREEN_W)    /* 320 = 0x140 */

/* Buffer sizes, in bytes (one byte per pixel). */
#define SCREEN_PIXELS     (SCREEN_W * SCREEN_H)   /* 64000 = 0xFA00 */
#define WORLD_PIXELS      (WORLD_W * SCREEN_H)    /* 128000 */

/* Widths passed to set_plane_stride (fn_0B099) and set_virtual_width
 * (fn_09429); the setters shift by 2 themselves in Mode X. */
#define SCREEN_STRIDE     SCREEN_W                /* 320 = 0x140 */
#define WORLD_STRIDE      WORLD_W                 /* 640 = 0x280 */

/* 16 px tiles. */
#define TILE_PX           16
#define SCREEN_TILE_COLS  (SCREEN_W / TILE_PX)                  /* 20 = 0x14 */
#define SCREEN_TILE_ROWS  ((SCREEN_H + TILE_PX - 1) / TILE_PX)  /* 13 = 0xD */
#define TILE_COLS_SHOWN   (((SCREEN_W + TILE_PX - 1) / TILE_PX) + 1) /* 21 at 320; covers both partial edges */
#define WORLD_TILE_COLS   (WORLD_W / TILE_PX)                   /* 40 = 0x28 */

/* Mouse driver units: x is reported in a virtual screen twice the pixel
 * width (init_mouse fn_07488 sets 0..0x27F; runtime16.c doubles pixels). */
#define MOUSE_X_MAX       (SCREEN_W * 2 - 1)      /* 639 = 0x27F */
#define MOUSE_CX          SCREEN_W                /* 320 = 0x140 doubled units = pixel 160 */

#endif
