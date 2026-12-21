/*
 * is_running_under_windows.c - cleaned body of fn_0D825 (linear 0x0D825).
 *
 * Far, entry 0C6A:1185. No arguments, no frame pointer.
 *
 * Returns AX = 1 if either get_windows_mode (fn_0D75A) or get_win30_mode
 * (fn_0D794) returns nonzero; otherwise returns AX = 0.
 *
 * Name is_running_under_windows is inferred from behavior.
 */
#include "clean_ops.h"

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0D825(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0D825");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D825_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D825_00000B:;
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D75A(cpu);                           /* call 0xFF35 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D825_00001B;  /* jne 0x001B */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D794(cpu);                           /* call 0xFF6F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D825_00001F;   /* je 0x001F */
// L_fn_0D825_00001B:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0D825_00001F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void is_running_under_windows(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D825");
    stack_check(cpu, SEG_0C6A);

    far_call(cpu, SEG_0C6A, fn_0D75A);       /* call get_windows_mode */
    cpu->ax = logic16(cpu, cpu->ax);         /* or ax, ax */
    if (cc_ne(cpu)) {
        cpu->ax = 0x1;                       /* mov ax, 1 */
        far_return(cpu);                     /* retf */
        return;
    }

    far_call(cpu, SEG_0C6A, fn_0D794);       /* call get_win30_mode */
    cpu->ax = logic16(cpu, cpu->ax);         /* or ax, ax */
    if (cc_ne(cpu)) {
        cpu->ax = 0x1;                       /* mov ax, 1 */
        far_return(cpu);                     /* retf */
        return;
    }

    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    far_return(cpu);                         /* retf */
}

void fn_0D825(CPU *cpu) { is_running_under_windows(cpu); }
