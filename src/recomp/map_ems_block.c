/*
 * map_ems_block.c - cleaned body of fn_2FB1A (linear 0x2FB1A).
 *
 * Near (ret), entry 2EE1:0C09. Register argument: DX = block index.
 * DX, CX and BX saved.
 *
 * Maps the EMS page holding block DX into the page frame and returns
 * ES:DI pointing at the block:
 *   - INT 67h AX=4400 (map page), BX = DX >> 6 (logical page: 64 blocks
 *     of 256 bytes per 16 KB page), DX = ds:[0x7467] (EMS handle);
 *   - ES = ds:[0x7469] (page frame segment);
 *   - DI = (DX & 0x3F) << 8 (offset of the block within the page).
 * Called by fn_2FA5B and fn_2FAC1, which copy 0x20-paragraph chunks
 * between the EMS blocks and conventional memory.
 *
 * The name map_ems_block is inferred from behavior. fn_2FB1A is a
 * one-line shim.
 *
 * src/recomp/fn_2FB1A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_EMS_HANDLE  0x7467 /* word: EMS handle ("EMMXXXX0" driver area) */
#define DG_EMS_FRAME   0x7469 /* word: EMS page frame segment */
#define EMS_MAP_PAGE   0x4400 /* INT 67h: map logical page BX into physical page AL */


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2FB1A(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FB1A");
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->cx);                    /* push cx */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7467)); /* mov dx, word ds:[0x7467] */
//     cpu->ax = (uint16_t)(0x4400);            /* mov ax, 0x4400 */
//     cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
//     int_handler(cpu, 0x67);                  /* int 0x67 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7469)); /* mov ax, word ds:[0x7469] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     { uint16_t _r = cpu->di & 0x3F; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0x3F */
//     cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
//     { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, cl */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->sp += 2; return;                    /* ret */
// }
void map_ems_block(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB1A");
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */

    /* Map logical page DX >> 6 of the EMS handle into physical page 0 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    cpu->dx = mem_read16(cpu, cpu->ds, DG_EMS_HANDLE); /* mov dx, word ds:[0x7467] */
    cpu->ax = (uint16_t)(EMS_MAP_PAGE);      /* mov ax, 0x4400 */
    cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
    cpu->bx = shr16(cpu, cpu->bx, cpu->cl);  /* shr bx, cl */
    int_handler(cpu, 0x67);                  /* int 0x67 */

    /* ES:DI = page frame : (block & 0x3F) * 0x100 */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_EMS_FRAME); /* mov ax, word ds:[0x7469] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { uint16_t _r = cpu->di & 0x3F; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0x3F */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    cpu->di = shl16(cpu, cpu->di, cpu->cl);  /* shl di, cl */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    near_return(cpu);                        /* ret */
}

void fn_2FB1A(CPU *cpu) { map_ems_block(cpu); }
