/*
 * wide_wings.h - reusable host-presentation side-wing art system for 320x200
 * .PIC screens.
 *
 * Keeps the 16-bit guest running at exact 320x200 (preserving all original
 * hitboxes, .ACT animations, cursor bounds, dialogs, and Escape menu) while
 * seamlessly compositing newly created, palette-indexed 160x200 left/right
 * side wings around the centered 320x200 frame across 320..640x200.
 *
 * Per-Mode-X-page (0 and 1) wing buffers allow animated sprites drawn through
 * draw_shape_clipped / draw_sprite_clipped to render unclipped across the full
 * [-160..479] width over the side wings, with clean background restoration on
 * every back-page refresh and zero trails.
 *
 * Because the wings use the screen's own VGA palette indices and present
 * through the live VGA DAC, palette fades and live window resizes work
 * automatically with zero seams.
 */
#ifndef DINO_WIDE_WINGS_H
#define DINO_WIDE_WINGS_H

#include <stdint.h>

struct CPU;

#define WIDE_WING_W 160
#define WIDE_WING_H 200

/* Called when a full-screen 320x200 .PIC is loaded (path + entry index).
 * Activates matching side wings if registered, or clears wings otherwise. */
void wide_wings_on_picture(const char *path, uint16_t index);

/* Set target 320px world-buffer slot (0 = x:0..319, 1 = x:320..639) for the
 * next load_picture call from fn_0F033, or -1 for single-slot screens. */
void wide_wings_set_load_slot(int slot);

/* Sync active wings to the current horizontal world scroll (ds:0x3DEE) for
 * dual-slot 320x200 screens (e.g. Real Estate/Blueprint, Auction/Blueprint,
 * Employees view 0/view 1). No-op on wide screens or single-slot screens. */
void wide_wings_sync_scroll(int scroll_x);

/* Clear active wings (e.g. when entering a native wide screen like Park). */
void wide_wings_clear(void);

/* Non-zero when side wings should be composited on the current 320x200 screen. */
int  wide_wings_active(void);

/* Horizontal wing margin in pixels on each side (0..160) for the active
 * widescreen viewport; 0 when wings are inactive or viewport is 320px wide. */
int  wide_wings_margin(void);

/* Clip a guest cursor save/restore rectangle to the 320-wide buffer.
 * When wings are inactive the rectangle is left unchanged and 1 is returned.
 * Returns 0 when nothing remains on the guest screen. */
int  wide_wings_clip_guest_rect(uint16_t *x, uint16_t *w);

/* Bracket a cursor sprite draw so wing pixels land on a present-time overlay
 * instead of the persistent actor wing pages. */
void wide_wings_begin_cursor_draw(void);
void wide_wings_end_cursor_draw(void);
int  wide_wings_drawing_cursor(void);
void wide_wings_clear_cursor_overlay(void);

/* Restore clean static wing art on Mode X display page 0 or 1 before actors
 * redraw onto that back page. */
void wide_wings_reset_page(int page);

/* Plot the out-of-320px wing portion (sx in [-160..-1] and [320..479]) of a
 * locked RLE sprite onto Mode X page 0 or 1, respecting vertical clip bounds. */
void wide_wings_draw_rle_sprite(const struct CPU *cpu, int page,
                                uint16_t width,
                                uint16_t cmd_seg, uint16_t cmd_off,
                                uint16_t pix_seg, uint16_t pix_off,
                                int16_t x, int16_t y, int mirror,
                                int16_t clip_left, int16_t clip_right,
                                int16_t clip_top, int16_t clip_bottom);

/* Compose a dst_w x 200 (320 <= dst_w <= 640, even) frame from the centered
 * 320x200 guest framebuffer plus the active left/right 160x200 wings for
 * active_page (0 or 1). */
void wide_wings_compose(uint8_t *dst, int dst_w, const uint8_t *src320,
                        int active_page);

/* Adjust .ACT actor horizontal spawn / velocity-start / wait-threshold
 * coordinates when side wings are active so horizontally traveling actors
 * enter and exit cleanly past the full widescreen wing edges instead of at
 * the original 320px 4:3 boundary. Stationary edge-mounted actors (e.g. Title
 * dinos at x in [-18..-9] with vx == 0) are untouched. */
int16_t wide_wings_act_set_x(int16_t x);
int16_t wide_wings_act_on_set_vx(int8_t old_vx, int8_t new_vx, int16_t cur_x);
int16_t wide_wings_act_target_x(uint8_t wait_op, int16_t tx);

#endif
