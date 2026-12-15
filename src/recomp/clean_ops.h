/*
 * clean_ops.h - small helpers shared by cleaned bodies.
 *
 * Each helper is the lift's own expansion of one instruction, moved into a
 * function so a cleaned body reads as C. Flags are updated exactly as the
 * lifted line does, so a body written with these helpers keeps the lift's
 * observable state (playbook section 0). It adds to x86ops.h (included
 * here) the helpers that file does not have yet.
 */
#ifndef RECOMP_CLEAN_OPS_H
#define RECOMP_CLEAN_OPS_H

#include "x86ops.h"

/* ss:[bp+off]: arguments (off > 0) and locals (off < 0) of the frame. */
static inline uint16_t bp16(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static inline uint8_t bp8(CPU *cpu, int off) { return mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static inline void set_bp16(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }
static inline void set_bp8(CPU *cpu, int off, uint8_t v) { mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

/* inc / dec: CF is kept. */
static inline uint8_t inc8(CPU *cpu, uint8_t v)
{
    int c = cf(cpu);
    v = flags_add8(cpu, v, 1);
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

/* and / or / xor / test: the result with logic flags. */
static inline uint16_t logic16(CPU *cpu, uint16_t r) { flags_logic16(cpu, r); return r; }
static inline uint8_t logic8(CPU *cpu, uint8_t r) { flags_logic8(cpu, r); return r; }

/* Shifts by c (masked to 5 bits; c == 0 leaves flags alone). */
static inline uint16_t sar16(CPU *cpu, uint16_t v, uint8_t c)
{
    c &= 0x1F;
    if (!c) return v;
    int16_t sv = (int16_t)v;
    uint8_t s = (c >= 16) ? 15 : c;
    int16_t r = (int16_t)(sv >> s);
    int carry = (c >= 16) ? (sv < 0) : ((sv >> (s - 1)) & 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0));
    flags_shift16(cpu, (uint16_t)r);
    return (uint16_t)r;
}

/* mul r16 / imul r16: DX:AX = AX * v. */
static inline void imul16(CPU *cpu, uint16_t v)
{
    int32_t p = (int32_t)(int16_t)cpu->ax * (int16_t)v;
    cpu->ax = (uint16_t)p;
    cpu->dx = (uint16_t)((uint32_t)p >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((uint32_t)p != (uint32_t)(int32_t)(int16_t)p ? (FLAG_CF | FLAG_OF) : 0));
}

/* String moves, honoring DF. */
static inline void movsw(CPU *cpu)
{
    mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si));
    cpu->si += df(cpu) ? -2 : 2;
    cpu->di += df(cpu) ? -2 : 2;
}

/* Calls as the lift makes them: a far call pushes (cs, 0xFFFF) and the
 * callee's retf pops it without dispatching; a near call pushes 0xFFFF. */
static inline void far_call(CPU *cpu, uint16_t cs, void (*fn)(CPU *))
{
    push16(cpu, cs);
    push16(cpu, 0xFFFF);
    fn(cpu);
}
static inline void near_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* add sp, n after a call (flags from the add, as in the lift). */
static inline void pop_args(CPU *cpu, uint16_t n) { cpu->sp = flags_add16(cpu, cpu->sp, n); }

/* The compiler's stack check: cmp word ds:[0x3DE4], sp; ja ok; call far
 * fn_031FF. The compare's flags are left in cpu->flags. */
static inline void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu))
        far_call(cpu, cs, fn_031FF);
}

/* retf: a real return address goes through recomp_dispatch; the 0xFFFF and
 * 0 sentinels mean "return to the C caller". cpu->cs is not written. */

#endif
