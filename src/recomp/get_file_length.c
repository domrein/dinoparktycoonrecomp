/*
 * get_file_length.c - cleaned body of fn_197E0 (linear 0x197E0).
 *
 * Far, entry 195E:0200. Argument:
 *   ss:[bp+0x6]:[bp+0x8]  FILE far *fp
 *
 * Extracts the signed 8-bit DOS file descriptor from fp->_file (es:[bx+4]),
 * sign-extends it to 16 bits, and delegates to CRT filelength (fn_041B8).
 *
 * Name get_file_length is inferred from behavior and caller in recomp_005.c.
 */
#include "clean_ops.h"

#define ARG_FP_OFF      0x6
#define ARG_FP_SEG      0x8
#define FILE_FD_OFF     0x4

// Original lifted body (src/recomp/gen/recomp_010.c):
// void fn_197E0(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_197E0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_197E0_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_197E0_00000E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_041B8(cpu);                           /* call 0000:41B8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void get_file_length(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_197E0");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_195E);

    cpu->bx = bp16(cpu, ARG_FP_OFF);
    cpu->es = bp16(cpu, ARG_FP_SEG);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + FILE_FD_OFF));
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_195E, fn_041B8);
    pop_args(cpu, 2);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_197E0(CPU *cpu) { get_file_length(cpu); }
