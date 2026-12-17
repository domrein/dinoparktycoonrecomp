/* vga_size.h - the one place the host defines the display size.
 *
 * WIDESCREEN_GUIDE.md step 2: every host-side buffer size, pitch fallback,
 * loop bound, dump size, window size and overlay stride in runtime16.c,
 * video.c and settings.c derives from VGA_W / VGA_H, still the original
 * mode 13h 320x200. Game-side constants are step 3 (screen.h) and are not
 * routed here.
 */
#ifndef DINO_VGA_SIZE_H
#define DINO_VGA_SIZE_H

#define VGA_W 320
#define VGA_H 200

#endif
