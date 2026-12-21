/*
 * write_file.c - cleaned body of fn_197AD (linear 0x197AD).
 *
 * Far, entry 195E:01CD. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  FILE far *fp
 *   ss:[bp+0xA]:[bp+0xC]  const void far *buf
 *   ss:[bp+0xE]           uint16_t count
 *
 * Thin wrapper around CRT fwrite (fn_04A5F): calls fn_04A5F(buf, 1, count, fp),
 * stores the returned byte count in local ss:[bp-2], and leaves AX as returned.
 *
 * Name write_file is inferred from behavior and siblings open_file/read_file/close_file.
 */
#include "clean_ops.h"

#define ARG_FP_OFF      0x6
#define ARG_FP_SEG      0x8
#define ARG_BUF_OFF     0xA
#define ARG_BUF_SEG     0xC
#define ARG_COUNT       0xE

#define LOCAL_WRITTEN   (-0x2)

// Original lifted body (src/recomp/gen/recomp_010.c):
// void fn_197AD(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_197AD");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_197AD_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_197AD_000011:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04A5F(cpu);                           /* call 0000:4A5F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void write_file(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_197AD");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 2);
    stack_check(cpu, SEG_195E);

    push16(cpu, bp16(cpu, ARG_FP_SEG));
    push16(cpu, bp16(cpu, ARG_FP_OFF));
    push16(cpu, bp16(cpu, ARG_COUNT));
    cpu->ax = 1;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_BUF_SEG));
    push16(cpu, bp16(cpu, ARG_BUF_OFF));
    far_call(cpu, SEG_195E, fn_04A5F);
    pop_args(cpu, 0xC);
    set_bp16(cpu, LOCAL_WRITTEN, cpu->ax);

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_197AD(CPU *cpu) { write_file(cpu); }
