/*
 * x86ops.h - flag-exact helpers for cleaned bodies.
 *
 * Each helper does what the lifter's inline expansion of one instruction
 * does, flags included, so a cleaned body can read as one call per step
 * and still match the lifted copy on the full CPU. Shared by cleaned
 * files from fn_09848 on; older files keep their own static copies.
 */
#ifndef RECOMP_X86OPS_H
#define RECOMP_X86OPS_H

#include "gen/recomp_all.h"

/* Word argument at ss:[bp+off]. */
static inline uint16_t arg16(CPU *cpu, uint16_t off)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off));
}

/* shr r16, count (count 1..31, as the lift computes it). */
static inline uint16_t shr16(CPU *cpu, uint16_t v, uint8_t count)
{
    uint8_t c = count & 0x1F;
    if (c) {
        uint16_t r = (c >= 16) ? 0 : (uint16_t)(v >> c);
        int carry = (c <= 16) ? ((v >> (c - 1)) & 1) : 0;
        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0) |
            (((v >> 15) & 1) ? FLAG_OF : 0));
        flags_shift16(cpu, r);
        v = r;
    }
    return v;
}

/* shl r16, count. */
static inline uint16_t shl16(CPU *cpu, uint16_t v, uint8_t count)
{
    uint8_t c = count & 0x1F;
    if (c) {
        uint16_t r = (c >= 16) ? 0 : (uint16_t)(v << c);
        int carry = (c <= 16) ? ((v >> (16 - c)) & 1) : 0;
        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0) |
            ((((r >> 15) & 1) ^ carry) ? FLAG_OF : 0));
        flags_shift16(cpu, r);
        v = r;
    }
    return v;
}

/* shl r8, count. */
static inline uint8_t shl8(CPU *cpu, uint8_t v, uint8_t count)
{
    uint8_t c = count & 0x1F;
    if (c) {
        uint8_t r = (c >= 8) ? 0 : (uint8_t)(v << c);
        int carry = (c <= 8) ? ((v >> (8 - c)) & 1) : 0;
        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0) |
            ((((r >> 7) & 1) ^ carry) ? FLAG_OF : 0));
        flags_shift8(cpu, r);
        v = r;
    }
    return v;
}

/* inc / dec: like add / sub 1, but CF is kept. */
static inline uint16_t inc16(CPU *cpu, uint16_t v)
{
    int carry = cf(cpu);
    v = flags_add16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static inline uint16_t dec16(CPU *cpu, uint16_t v)
{
    int carry = cf(cpu);
    v = flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static inline uint8_t dec8(CPU *cpu, uint8_t v)
{
    int carry = cf(cpu);
    v = (uint8_t)flags_sub8(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

/* and / or / test: logic flags from the result. */
static inline uint16_t and16(CPU *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = a & b;
    flags_logic16(cpu, r);
    return r;
}

static inline uint8_t and8(CPU *cpu, uint8_t a, uint8_t b)
{
    uint8_t r = a & b;
    flags_logic8(cpu, r);
    return r;
}

static inline uint16_t or16(CPU *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = a | b;
    flags_logic16(cpu, r);
    return r;
}

/* mul r16: DX:AX = AX * by; CF and OF set when DX is not 0. */
static inline void mul16(CPU *cpu, uint16_t by)
{
    uint32_t r = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (cpu->dx ? (FLAG_CF | FLAG_OF) : 0));
}

/* movsb: one byte ds:[si] -> es:[di], both stepped by the direction flag. */
static inline void movsb(CPU *cpu)
{
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si));
    cpu->si += df(cpu) ? -1 : 1;
    cpu->di += df(cpu) ? -1 : 1;
}

/* retf: pop IP then CS; a real return address (not the 0xFFFF / 0
 * sentinels lifted far calls push) is dispatched. cpu->cs is not written. */
static inline void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* ret: the lift drops the near return address. */
static inline void near_return(CPU *cpu)
{
    cpu->sp = (uint16_t)(cpu->sp + 2);
}

#endif
