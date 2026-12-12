/*
 * economy.h - the port's rebalanced VARS.DAT table.
 *
 * The file on disk stays the original. settings_economy() picks which copy
 * the guest buffer holds. Off puts the loaded numbers back.
 */
#ifndef DINO_ECONOMY_H
#define DINO_ECONOMY_H

struct CPU;

/* vars.dat just landed in the guest buffer. Snapshot it, then apply. */
void economy_loaded(struct CPU *cpu);

/* The Options switch moved. Rewrite the buffer if it is already loaded. */
void economy_refresh(void);

/* fn_290BC copied the admission dword into the quarter slots. */
void economy_note_ticket(unsigned cents);

#endif
