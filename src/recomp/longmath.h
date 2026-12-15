/*
 * longmath.h - Borland's 32-bit multiply and divide, as plain integers.
 *
 * gen/ keeps the original addresses. A helper moves here once its registers
 * and its return are known: keep the symbol so every call site still links,
 * delete the lifted body, and add a case in longmath_test.c (make test, no
 * window and no game image).
 *
 * Multiply (low 32 bits of an unsigned product). DX:AX * CX:BX -> DX:AX.
 * BX and SI stay. The original overwrites CX when the high word of the
 * multiplier is nonzero. Callers reload CX, so the host keeps it.
 * See docs/examples/longmath.md.
 *   fn_0163F  far return, SP += 4
 *   fn_01AE8  near return, SP += 2
 *
 * Divide, far call. Arguments at sp+4: dividend low, high, divisor low, high.
 * Result in DX:AX. retf 8 adds 12 to SP. A zero divisor returns 0.
 * The lifted body called the divide-error stub and then returned one
 * half of the dividend. See docs/examples/longmath.md.
 *   fn_0172F  signed quotient
 *   fn_01736  unsigned quotient. The lifter's jump to 0x1749 missed dispatch
 *             and returned the dividend, so a 5% step (×105, ÷100, ÷50, ×50)
 *             became ×5250.
 *   fn_0173E  signed remainder. The sign follows the dividend.
 */
#ifndef DINO_LONGMATH_H
#define DINO_LONGMATH_H

#include <stdint.h>

struct CPU;

/* Low 32 bits of an unsigned product. */
uint32_t lmul_u32(uint32_t a, uint32_t b);

void fn_0163F(struct CPU *cpu); /* far multiply */
void fn_01AE8(struct CPU *cpu); /* near multiply */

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
