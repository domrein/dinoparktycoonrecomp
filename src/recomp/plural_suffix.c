/*
 * plural_suffix.c - cleaned body of fn_22A4B (linear 0x22A4B, 202C:278B).
 *
 * Near-called. One word argument ss:[bp+6]: a count. BP saved, no locals.
 * Stack check. Called four times from office_report_handler (fn_22A6D),
 * for the food stands count ds:[0x6FA6] and the gift shops count ds:[0x6FAA],
 * each count passed twice; the returned DX:AX far pointer is a sprintf argument.
 *
 *   count == 1: DX:AX = ds:0x6355, the empty string (the NUL after "Looks hungry...")
 *   otherwise:  DX:AX = ds:0x6382, "s"
 *
 * The name plural_suffix is inferred from behavior. fn_22A4B is a one-line shim.
 *
 * src/recomp/fn_22A4B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_22A4B(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_22A4B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_22A4B_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_22A4B_00000E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp word ss:[bp+0x6], 0x1 */
//     if (cc_e(cpu)) goto L_fn_22A4B_00001B;   /* je 0x001B */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x6382);            /* mov ax, 0x6382 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_22A4B_00001B:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x6355);            /* mov ax, 0x6355 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_COUNT    0x6
#define STR_EMPTY    0x6355
#define STR_S        0x6382

/* Linear 0x22A4B. */
void plural_suffix(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_22A4B");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_202C);

    flags_cmp16(cpu, bp16(cpu, ARG_COUNT), 0x1);
    if (cc_e(cpu)) {
        cpu->dx = cpu->ds;
        cpu->ax = STR_EMPTY;
    } else {
        cpu->dx = cpu->ds;
        cpu->ax = STR_S;
    }
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x22A4B: address shim for existing call sites. */
void fn_22A4B(CPU *cpu) { plural_suffix(cpu); }
