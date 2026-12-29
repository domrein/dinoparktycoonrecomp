/*
 * settings.h - port options on the game's own menu.
 *
 * Music and effects are the host players. The game's Music and Sound FX
 * rows drive them. Enhancements are changes this port makes on top of the
 * original game; settings_enhanced() is what those check. With it off, the
 * game keeps the original behaviour of each one. settings_economy() selects
 * the rebalanced VARS.DAT table. Off restores the numbers the file loaded
 * with. settings_wide() fills the usable display and keeps the 4:3 picture
 * centered. Off is the 1600x1200 window.
 */
#ifndef DINO_SETTINGS_H
#define DINO_SETTINGS_H

#include <stdint.h>

struct CPU;

int  settings_music(void);
int  settings_sfx(void);
int  settings_enhanced(void);
int  settings_economy(void);
int  settings_wide(void);
int  settings_tutorial(void);

/* Draw the extra rows while the game's menu is up. The hamburger itself
 * is drawn into the VGA buffer by settings_paint_under_cursor, before
 * the game cursor, so this copy must not paint it again. */
void settings_paint(uint8_t *fb);

/* Draw the hamburger under the game cursor, into the buffer that
 * cursor blit writes. Called before the blit and before its background save. */
void settings_paint_under_cursor(struct CPU *cpu);

/* Pointer is on the hamburger, which is showing. Park hover cursor is id 0. */
int  settings_over_hamburger(void);

/* Drop button bits the hamburger or an extra row is using.
 * x,y are VGA pixels. Returns the button mask to hand the game. */
int  settings_mouse(int x, int y, int buttons);

/* Returns 1 if the game should not see this scancode (bit 0x80 is a release). */
int  settings_key(int scancode);

/* park_frame has run, so the hamburger may open its menu. */
void settings_seen_park(void);

/* escape_menu (linear 0x0D1FE) is on screen. Host rows are drawn into the gap above its
 * close button. The game's Music and Sound FX flags are lined up with
 * the saved host choice before the dialog paints them. */
void settings_menu_begin(struct CPU *cpu);
void settings_menu_end(void);

/* The game's own checkboxes changed. Remember it and tell the host player. */
void settings_note_music(int on);
void settings_note_sfx(int on);

/* park_frame: the hamburger was clicked and the title is not up.
 * Caller writes Escape into the key park_frame already checks. */
int  settings_menu_requested(void);
void settings_menu_taken(void);

/* Title screen, from a host tick: open the same menu directly. */
void settings_open_game_menu(struct CPU *cpu);

#endif
