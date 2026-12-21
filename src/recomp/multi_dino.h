#ifndef MULTI_DINO_H
#define MULTI_DINO_H

#include "cpu.h"

/* Reset cached extra dinosaur actors (called from fn_13F21 on park setup). */
void multi_dino_reset(void);

/* Update extra dinosaurs in pen_idx and draw those behind the primary dino
 * (foot_y < primary_foot_y). Gated on settings_enhanced(). */
void multi_dino_pen_before(CPU *cpu, uint16_t primary_seg, uint16_t primary_off);

/* Draw remaining extra dinosaurs in pen_idx (foot_y >= primary_foot_y) and
 * expand the pen's hotspot rect to cover all dinosaurs in the pen. */
void multi_dino_pen_after(CPU *cpu, uint16_t primary_seg, uint16_t primary_off);

#endif
