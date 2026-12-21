/*
 * get_win30_mode.c - cleaned body of fn_0D794 (linear 0x0D794).
 *
 * Far, entry 0C6A:10F4. No arguments. 0x10 bytes of locals (a Borland
 * REGS union).
 *
 * Detects Windows 3.0 mode when Windows 3.1+ is not detected:
 *   1. If get_windows_mode (fn_0D75A) != 0 -> returns 0.
 *   2. If is_win30_real_or_std_mode (fn_0D689) == 0 -> returns 0.
 *   3. If is_dos_task_switcher (fn_0D6FD) != 0 -> returns 0.
 *   4. Calls INT 2Fh AX=0x1605 via int86 (fn_02A04): returns 2 if
 *      REGS.CX == 0xFFFF (standard mode), else 1 (real mode).
 *
 * Note: the lifted body in recomp_007.c included unreachable trailing bytes
 * after the retf from adjacent functions; they are never reached from
 * entry 0x0D794 and are omitted from the cleaned body.
 *
 * Name get_win30_mode is inferred from behavior.
 */
#include "clean_ops.h"

#define LOCAL_REGS_AX (-0x10)
#define LOCAL_REGS_CX (-0x0C)

#define WIN_INIT_BROADCAST 0x1605
#define INT_MULTIPLEX      0x2F

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0D794(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0D794");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D794_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D794_000011:;
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D75A(cpu);                           /* call 0xFFC6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D794_00001F;   /* je 0x001F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0D794_00001F:;
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D689(cpu);                           /* call 0xFEF5 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D794_00002F;   /* je 0x002F */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D6FD(cpu);                           /* call 0xFF69 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D794_000035;   /* je 0x0035 */
// L_fn_0D794_00002F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0D794_000035:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x1605)); /* mov word ss:[bp+-0x10], 0x1605 */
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
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0xFFFF); /* cmp word ss:[bp+-0xC], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0D794_000058;  /* jne 0x0058 */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     goto L_fn_0D794_00005B;                  /* jmp 0x005B */
// L_fn_0D794_000058:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_0D794_00005B:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D794_00006A;   /* ja 0x006A */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D794_00006A:;
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D75A(cpu);                           /* call 0xFFC6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D794_00008A;  /* jne 0x008A */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D6C3(cpu);                           /* call 0xFF2F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D794_00008A;  /* jne 0x008A */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D689(cpu);                           /* call 0xFEF5 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D794_00008A;  /* jne 0x008A */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D6FD(cpu);                           /* call 0xFF69 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D794_00008D;   /* je 0x008D */
// L_fn_0D794_00008A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0D794_00008D:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D794_00009C;   /* ja 0x009C */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D794_00009C:;
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D75A(cpu);                           /* call 0xFFC6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0D794_0000AC;  /* jne 0x00AC */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D794(cpu);                           /* call 0x0000 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0D794_0000B0;   /* je 0x00B0 */
// L_fn_0D794_0000AC:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0D794_0000B0:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void get_win30_mode(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D794");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x10); /* sub sp, 0x10 */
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

    far_call(cpu, SEG_0C6A, fn_0D689);       /* call is_win30_real_or_std_mode */
    cpu->ax = logic16(cpu, cpu->ax);         /* or ax, ax */
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
        cpu->sp = cpu->bp;                   /* mov sp, bp */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    far_call(cpu, SEG_0C6A, fn_0D6FD);       /* call is_dos_task_switcher */
    cpu->ax = logic16(cpu, cpu->ax);         /* or ax, ax */
    if (cc_ne(cpu)) {
        cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
        cpu->sp = cpu->bp;                   /* mov sp, bp */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    set_bp16(cpu, LOCAL_REGS_AX, WIN_INIT_BROADCAST); /* regs.ax = 0x1605 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_REGS_AX); /* lea ax, [bp-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = INT_MULTIPLEX;                 /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_02A04);       /* call int86 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    flags_cmp16(cpu, bp16(cpu, LOCAL_REGS_CX), 0xFFFF); /* cmp regs.cx, 0xFFFF */
    if (cc_e(cpu))
        cpu->ax = 0x2;                       /* mov ax, 2 (standard mode) */
    else
        cpu->ax = 0x1;                       /* mov ax, 1 (real mode) */

    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0D794(CPU *cpu) { get_win30_mode(cpu); }
