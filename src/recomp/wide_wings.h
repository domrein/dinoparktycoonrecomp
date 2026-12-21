/*
 * wide_wings.h - reusable host-presentation side-wing art system for 320x200
 * .PIC screens.
 *
 * Keeps the 16-bit guest running at exact 320x200 (preserving all original
 * hitboxes, .ACT animations, cursor bounds, dialogs, and Escape menu) while
 * seamlessly compositing newly created, palette-indexed 160x200 left/right
 * side wings around the centered 320x200 frame across 320..640x200.
 *
 * Because the wings use the screen's own VGA palette indices and present
 * through the live VGA DAC, palette fades and live window resizes work
 * automatically with zero seams.
 */
#ifndef DINO_WIDE_WINGS_H
#define DINO_WIDE_WINGS_H

#include <stdint.h>

#define WIDE_WING_W 160
#define WIDE_WING_H 200

/* Called when a full-screen 320x200 .PIC is loaded (path + entry index).
 * Activates matching side wings if registered, or clears wings otherwise. */
void wide_wings_on_picture(const char *path, uint16_t index);

/* Clear active wings (e.g. when entering a native wide screen like Park). */
void wide_wings_clear(void);

/* Non-zero when side wings should be composited on the current 320x200 screen. */
int  wide_wings_active(void);

/* Compose a dst_w x 200 (320 <= dst_w <= 640, even) frame from the centered
 * 320x200 guest framebuffer plus the active left/right 160x200 wings. */
void wide_wings_compose(uint8_t *dst, int dst_w, const uint8_t *src320);

#endif
