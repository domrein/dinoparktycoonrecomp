/*
 * mix_timer_word.c - cleaned body of fn_07D18 (linear 0x07D18).
 *
 * Near, SEG_07CA, no arguments. Called from the INT 8 handler. Replaces
 * the word at ds:[DG_TICK_MIX] with ror(word + 0x9248, 3). The add's
 * AF/SF/ZF/PF survive the rotates; CF and OF are the third rotate's.
 * The handler pushf's those flags for the previous timer vector.
 *
 * The name mix_timer_word is inferred from behavior. fn_07D18 is a
 * one-line shim.
 *
 * src/recomp/fn_07D18_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_07D18(CPU *cpu)
// {
//     cpu->cs = SEG_07CA;
//     RECOMP_ENTER("fn_07D18");
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x260)); /* mov ax, word ds:[0x260] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9248)); /* add ax, 0x9248 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0x260, (uint16_t)(cpu->ax)); /* mov word ds:[0x260], ax */
//     cpu->sp += 2; return;                    /* ret */
// }

/* ror ax, 1 as the lift expands it: CF is the new bit 15, OF is bit 15
 * XOR bit 14. Other flags are left alone. */
static uint16_t ror1(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)((v >> 1) | (v << 15));
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (((r >> 15) & 1) ? FLAG_CF : 0) |
        ((((r >> 15) ^ (r >> 14)) & 1) ? FLAG_OF : 0));
    return r;
}

void mix_timer_word(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("mix_timer_word");
    cpu->ax = mem_read16(cpu, cpu->ds, DG_TICK_MIX);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x9248);
    cpu->ax = ror1(cpu, cpu->ax);
    cpu->ax = ror1(cpu, cpu->ax);
    cpu->ax = ror1(cpu, cpu->ax);
    mem_write16(cpu, cpu->ds, DG_TICK_MIX, cpu->ax);
    near_return(cpu);
}

void fn_07D18(CPU *cpu) { mix_timer_word(cpu); }
