/*
 * grant_file_pages.c - cleaned body of fn_2FB80 (linear 0x2FB80).
 *
 * The name grant_file_pages is inferred from behavior. fn_2FB80 is a
 * one-line shim.
 *
 * Near, SEG_2EE1, no arguments. AX becomes DX << 6. ds:[bx+0xC] gets
 * DX << 5 and ds:[bx+0xA] gets DX << 6. CL is left at 5. clc clears CF
 * and leaves the second shift's other flags. Both shifts stay shifts.
 *
 * No direct caller. fn_2EE1A calls word ds:[bx+0x4] in SEG_2EE1, which
 * is this entry when BX is the file-driver record. That caller reads CF
 * and the word at [bx+0xC]. Dispatch can still enter, so the test
 * compares the full CPU, the full memory image, and the event log.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_015.c), kept for review:
//
// void fn_2FB80(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FB80");
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xC], ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xA], ax */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->sp += 2; return;                    /* ret */
// }

void grant_file_pages(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("grant_file_pages");
    cpu->ax = cpu->dx;
    cpu->cl = 5;
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), cpu->ax);
    cpu->ax = shl16(cpu, cpu->ax, 1);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA), cpu->ax);
    /* clc. The second shift's OF, SF, ZF, PF, and AF stay. */
    cpu->flags = (uint16_t)(cpu->flags & ~FLAG_CF);
    near_return(cpu);
}

void fn_2FB80(CPU *cpu) { grant_file_pages(cpu); }
