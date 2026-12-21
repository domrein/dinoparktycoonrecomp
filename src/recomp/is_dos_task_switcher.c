/*
 * is_dos_task_switcher.c - cleaned body of fn_0D6FD (linear 0x0D6FD).
 *
 * Far, entry 0C6A:105D. No arguments. 0x18 bytes of locals (a Borland
 * REGS union at bp-0x18 and SREGS at bp-0x8).
 *
 * If get_windows_mode (fn_0D75A) returns nonzero, returns AX = 0.
 * Otherwise calls INT 2Fh AX=0x4B02 (BX=0, DI=0, ES=0) via int86x
 * (fn_02A35) to detect the DOS 5+ task switcher: returns AX = 1 if
 * REGS.AL == 0, else AX = 0.
 *
 * Name is_dos_task_switcher is inferred from behavior.
 */
#include "clean_ops.h"

#define LOCAL_REGS_AX  (-0x18)
#define LOCAL_REGS_BX  (-0x16)
#define LOCAL_REGS_DI  (-0x0E)
#define LOCAL_SREGS_ES (-0x08)

#define DOS_SWITCHER_DETECT 0x4B02
#define INT_MULTIPLEX       0x2F

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0D6FD(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0D6FD");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D6FD_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D6FD_000011:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D75A(cpu);                           /* call 0x005D */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D6FD_000020;   /* je 0x0020 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0D6FD_000020:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4B02)); /* mov word ss:[bp+-0x18], 0x4B02 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x0)); /* mov word ss:[bp+-0x16], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A35(cpu);                           /* call 0000:2A35 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x0); /* cmp byte ss:[bp+-0x18], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0D6FD_000056;   /* je 0x0056 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_0D6FD_000059;                  /* jmp 0x0059 */
// L_fn_0D6FD_000056:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_0D6FD_000059:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void is_dos_task_switcher(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D6FD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x18); /* sub sp, 0x18 */
    stack_check(cpu, SEG_0C6A);

    far_call(cpu, SEG_0C6A, fn_0D75A);       /* call get_windows_mode */
    cpu->ax = logic16(cpu, cpu->ax);         /* or ax, ax */
    if (cc_ne(cpu)) {
        cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
        cpu->sp = cpu->bp;                   /* mov sp, bp */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    set_bp16(cpu, LOCAL_REGS_AX, DOS_SWITCHER_DETECT); /* regs.ax = 0x4B02 */
    set_bp16(cpu, LOCAL_REGS_BX, 0x0);       /* regs.bx = 0 */
    set_bp16(cpu, LOCAL_REGS_DI, 0x0);       /* regs.di = 0 */
    set_bp16(cpu, LOCAL_SREGS_ES, 0x0);      /* sregs.es = 0 */

    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_SREGS_ES); /* lea ax, [bp-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_REGS_AX); /* lea ax, [bp-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = INT_MULTIPLEX;                 /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_02A35);       /* call int86x */
    pop_args(cpu, 0xE);                      /* add sp, 0xE */

    flags_cmp8(cpu, bp8(cpu, LOCAL_REGS_AX), 0x0); /* cmp regs.al, 0 */
    if (cc_e(cpu))
        cpu->ax = 0x1;                       /* mov ax, 1 */
    else
        cpu->ax = logic16(cpu, 0);           /* xor ax, ax */

    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0D6FD(CPU *cpu) { is_dos_task_switcher(cpu); }
