/*
 * longmath.h - Borland's 32-bit multiply and divide, as plain integers.
 *
 * The cash figure is a 32-bit long. Settlement multiplies it (fn_0163F) and
 * then divides through fn_01736. That entry is `mov cx, 1; jmp 0x1749`, and
 * 0x1749 is not a function the lifter kept, so the divide returned the product
 * unchanged. A 5% step (×105, ÷100, ÷50, ×50) became ×5250.
 */
#ifndef DINO_LONGMATH_H
#define DINO_LONGMATH_H

#include <stdint.h>

struct CPU;

/* Low 32 bits of an unsigned product. Same result as fn_0163F. */
uint32_t lmul_u32(uint32_t a, uint32_t b);

/*
 * Far-call frame. Arguments at sp+4: dividend low, high, divisor low, high.
 * Result in DX:AX. Drops the 4-byte return and the 8 argument bytes (retf 8).
 * A zero divisor returns 0; the guest installs no divide-error handler.
 * bit 0 of the old cx selects unsigned, bit 1 selects the remainder.
 */
void ldiv_frame(struct CPU *cpu, int is_unsigned, int want_remainder);

void fn_0172F(struct CPU *cpu); /* cx 0: signed quotient */
void fn_01736(struct CPU *cpu); /* cx 1: unsigned quotient */
void fn_0173E(struct CPU *cpu); /* cx 2: signed remainder; sign follows the dividend */

#endif
