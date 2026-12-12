/*
 * settings.h - title-screen options for the port.
 *
 * Music and effects are the host players. Enhancements are changes this port
 * makes on top of the original game; settings_enhanced() is what those check.
 * With it off, the game keeps the original behaviour of each one.
 * settings_economy() selects the rebalanced VARS.DAT table. Off restores the
 * numbers the file loaded with. settings_wide() fills a 16:9 display with
 * the 4:3 picture centered. Off is the 1600x1200 window.
 */
#ifndef DINO_SETTINGS_H
#define DINO_SETTINGS_H

#include <stdint.h>

int  settings_music(void);
int  settings_sfx(void);
int  settings_enhanced(void);
int  settings_economy(void);
int  settings_wide(void);

/* Draw over a 320x200 frame when the title buttons are up. */
void settings_paint(uint8_t *fb);

/* Drop button bits the menu is using, so the title does not see them too.
 * x,y are VGA pixels. Returns the button mask to hand the game. */
int  settings_mouse(int x, int y, int buttons);

/* While the menu is up, keys stay with it. Returns 1 if the game should
 * not see this scancode (bit 0x80 is a release). */
int  settings_key(int scancode);

#endif
