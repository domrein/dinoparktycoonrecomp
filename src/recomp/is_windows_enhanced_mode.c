/*
 * is_windows_enhanced_mode.c - cleaned body of fn_0D6C3 (linear 0x0D6C3).
 *
 * Far, entry 0C6A:1023. No arguments. 0x10 bytes of locals (a Borland
 * REGS union).
 *
 * Queries Windows enhanced mode installation check via INT 2Fh AX=0x1600
 * (int86, fn_02A04). Returns AX = 1 if REGS.AL != 0, else AX = 0.
 *
 * Name is_windows_enhanced_mode is inferred from behavior.
 */
#include "clean_ops.h"

#define LOCAL_REGS_AX (-0x10)
#define WIN_ENH_INSTALL_CHECK 0x1600
#define INT_MULTIPLEX 0x2F

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0D6C3(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0D6C3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D6C3_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D6C3_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x1600)); /* mov word ss:[bp+-0x10], 0x1600 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x0); /* cmp byte ss:[bp+-0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0D6C3_000034;   /* je 0x0034 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_0D6C3_000036;                  /* jmp 0x0036 */
// L_fn_0D6C3_000034:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_0D6C3_000036:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void is_windows_enhanced_mode(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D6C3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x10); /* sub sp, 0x10 */
    stack_check(cpu, SEG_0C6A);

    set_bp16(cpu, LOCAL_REGS_AX, WIN_ENH_INSTALL_CHECK); /* regs.ax = 0x1600 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_REGS_AX); /* lea ax, [bp-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = INT_MULTIPLEX;                 /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_02A04);       /* call int86 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    flags_cmp8(cpu, bp8(cpu, LOCAL_REGS_AX), 0x0); /* cmp regs.al, 0 */
    if (cc_ne(cpu))
        cpu->ax = 0x1;                       /* mov ax, 1 */
    else
        cpu->ax = logic16(cpu, 0);           /* xor ax, ax */

    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0D6C3(CPU *cpu) { is_windows_enhanced_mode(cpu); }
