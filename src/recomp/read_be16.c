/*
 * read_be16.c - cleaned body of fn_0CF75 (linear 0x0CF75).
 *
 * Far, entry 0C6A:08D5. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  const uint8_t far *ptr
 *
 * Reads a 16-bit big-endian unsigned integer from ptr:
 *   ((uint16_t)ptr[0] << 8) + (ptr[1] & 0xFF)
 * and returns it in AX.
 *
 * Name read_be16 is inferred from behavior.
 */
#include "clean_ops.h"

#define ARG_PTR_OFF 0x6

#define LES_BX_BP(off) do { \
    cpu->bx = bp16(cpu, (off)); \
    cpu->es = bp16(cpu, (off) + 2); \
} while (0)

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0CF75(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0CF75");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CF75_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CF75_00000E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov dl, byte es:[bx+0x1] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     { uint16_t _r = cpu->dx & 0xFF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xFF */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void read_be16(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CF75");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0C6A);

    LES_BX_BP(ARG_PTR_OFF);                  /* les bx, [bp+0x6] */
    cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, byte es:[bx] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->cl = 0x8;                           /* mov cl, 0x8 */
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);  /* shl ax, cl */

    cpu->dl = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)); /* mov dl, byte es:[bx+0x1] */
    cpu->dh = 0x0;                           /* mov dh, 0x0 */
    cpu->dx = and16(cpu, cpu->dx, 0xFF);     /* and dx, 0xFF */
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */

    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0CF75(CPU *cpu) { read_be16(cpu); }
