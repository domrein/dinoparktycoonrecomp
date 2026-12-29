/*
 * get_icon_state (inferred) - linear 0x0BEB6 (0B29:0C26).
 *
 * Far call. One word argument ss:[bp+0x6]: the icon id. BP and SI are
 * saved. Stack check. Called from park_frame (on mouse release, to decide
 * whether to set the dragged icon back to state 1), store_screen_handler
 * and dinomart_screen_handler (fn_0BEB6(9) != 0 before a double-click buy).
 *
 *   SI = find_park_item_index fn_0BBB0(id)   (near call with CS pushed)
 *   SI == -1: AX = -1
 *   otherwise AX = state word (+4) of icon record SI: ds:[0x913D + SI*10]
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0BEB6(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BEB6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BEB6_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BEB6_00000F:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BBB0(cpu);                           /* call 0xFCFA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0BEB6_00002E;   /* je 0x002E */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6EC3))); /* mov ax, word ds:[bx+-0x6EC3] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0BEB6_00002E:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID          0x6
#define ICON_STATE_0    0x913D  /* state word (+4) of icon record 0, stride 10 */
#define ICON_STRIDE     0xA

/* Linear 0x0BEB6. */
void get_icon_state(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BEB6");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_0B29);

    push16(cpu, bp16(cpu, ARG_ID));
    push16(cpu, SEG_0B29);                   /* push cs */
    near_call(cpu, fn_0BBB0);
    pop_args(cpu, 0x2);
    cpu->si = cpu->ax;
    flags_cmp16(cpu, cpu->si, 0xFFFF);
    if (!cc_e(cpu)) {
        cpu->dx = ICON_STRIDE;
        imul16(cpu, cpu->dx);                /* AX = index * 10 */
        cpu->bx = cpu->ax;
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ICON_STATE_0));
    } else {
        cpu->ax = 0xFFFF;
    }

    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0BEB6: address shim for existing call sites. */
void fn_0BEB6(CPU *cpu) { get_icon_state(cpu); }
