/* vga_size.h - the one place the host defines the display size.
 *
 * WIDESCREEN_GUIDE.md step 4: VGA_W is runtime-backed (g_vga_w, 320..640 in
 * steps of 8) when built with DINO_DYNAMIC_VGA so the viewport adapts to the
 * window aspect ratio (16:9 = 424x200, 4:3 = 320x200, up to the 640px world).
 * Standalone fidelity tests omit DINO_DYNAMIC_VGA and keep VGA_W = 320.
 */
#ifndef DINO_VGA_SIZE_H
#define DINO_VGA_SIZE_H

#define VGA_MIN_W 320
#define VGA_MAX_W 640
#define VGA_H     200

#ifdef DINO_DYNAMIC_VGA
extern int g_vga_w;
#define VGA_W (g_vga_w)
#else
#define VGA_W 320
#endif

#endif
