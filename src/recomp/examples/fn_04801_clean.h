/* Demo: readable form of fn_04801. See docs/examples/fn_04801.md. */
#ifndef DINO_FN_04801_CLEAN_H
#define DINO_FN_04801_CLEAN_H

#include <stdint.h>
struct CPU;

uint16_t fn_04801_word(uint16_t word);
void fn_04801_clean(struct CPU *cpu);

#endif
