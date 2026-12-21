/*
 * init_video_mode (inferred) - linear 0x090C9 (0907:0059).
 *
 * Far call, no arguments. Saves BP, ES, SI, DI, DS.
 * Called from init_graphics_driver (0x0F0C5).
 *
 * Loads DS = ES = 0x3020 (DGROUP), disables interrupts (cli), calls
 * set_video_mode_for_driver (fn_090E4, near), re-enables interrupts (sti),
 * restores saved registers and returns far.
 *
 * The lifted copy includes the immediately following routine (fn_090E4) as
 * an unreachable tail after retf; it is kept only in the commented lift above.
 */
#include "clean_ops.h"

// void fn_090C9(CPU *cpu)
// {
//     cpu->cs = SEG_0907;
//     RECOMP_ENTER("fn_090C9");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->flags &= ~FLAG_IF;                  /* cli */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_090E4(cpu);                           /* call 0x001B */
//     cpu->flags |= FLAG_IF;                   /* sti */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->es);                    /* push es */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_090C9_00002C;  /* jne 0x002C */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     goto L_fn_090C9_00005E;                  /* jmp 0x005E */
//     /* nop */                                /* nop */
// L_fn_090C9_00002C:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_090C9_000039;  /* jne 0x0039 */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     goto L_fn_090C9_00005E;                  /* jmp 0x005E */
//     /* nop */                                /* nop */
// L_fn_090C9_000039:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_090C9_000046;  /* jne 0x0046 */
//     cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
//     goto L_fn_090C9_00005E;                  /* jmp 0x005E */
//     /* nop */                                /* nop */
// L_fn_090C9_000046:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_090C9_000054;  /* jne 0x0054 */
//     push16(cpu, SEG_0907);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_09078(cpu);                           /* call 0xFFAF */
//     goto L_fn_090C9_000060;                  /* jmp 0x0060 */
//     /* nop */                                /* nop */
// L_fn_090C9_000054:;
//     cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
//     cpu->bx = (uint16_t)(0x100);             /* mov bx, 0x100 */
//     bios_int10(cpu);                         /* int 0x10 */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
// L_fn_090C9_00005E:;
//     bios_int10(cpu);                         /* int 0x10 */
// L_fn_090C9_000060:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->sp += 2; return;                    /* ret */
// }

#define DGROUP_SEG          0x3020

/* Linear 0x090C9. */
void init_video_mode(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_090C9");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;
    cpu->es = cpu->ax;

    cpu->flags &= ~FLAG_IF; /* cli */
    near_call(cpu, set_video_mode_for_driver);
    cpu->flags |= FLAG_IF;  /* sti */

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x090C9: address shim for existing call sites. */
void fn_090C9(CPU *cpu) { init_video_mode(cpu); }
