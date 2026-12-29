/*
 * noop_far_return (inferred) - linear 0x0B332 (0B29:00A2).
 *
 * Far call. Saves BP. Stack check, then returns. No arguments, no other
 * effect. No direct call, slot or data pointer to this entry was found in
 * DINOPARK.EXE.
 *
 * The lifted body runs on past its retf into a copy of fn_0B342 (the next
 * function in the image). Nothing jumps there, so the tail is unreachable
 * and is kept only in the commented lifted copy.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0B332(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B332");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B332_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B332_00000E:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B332_00001B;   /* ja 0x001B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B332_00001B:;
//     mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0x0)); /* mov word ds:[0x3C6F], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }


/* Linear 0x0B332. */
void noop_far_return(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B332");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_0B29);
    cpu->bp = pop16(cpu);
    far_return(cpu);
    /* The lifted body continues past this retf into a copy of fn_0B342
     * (stack check, ds:[0x3C6F] = 0, retf). Nothing jumps there, so it is
     * unreachable and not represented here; it stays in the comment above. */
}

/* 0x0B332: address shim for existing call sites. */
void fn_0B332(CPU *cpu) { noop_far_return(cpu); }
