/*
 * lock_resident_handle.c - cleaned body of fn_2F55B (linear 0x2F55B).
 *
 * Far (retf), entry 2EE1:074B. Argument: far pointer to a handle entry
 * [bp+6]:[bp+8]. SI, DI and ES saved. No stack check. No direct caller was
 * found in the image (no near/far call and no relocated far pointer targets
 * it); it is in the dispatch table, so it is cleaned as a normal function.
 *
 * DX:AX = 0:0. If handle flags & 0x18 (bit 0x08 moved/discarded, bit 0x10)
 * is nonzero, return 0:0. Otherwise jump to 0x2F50C, the tail of
 * lock_handle (fn_2F498): check the handle is in the handle table, else
 * error 4; lock it (bit 0x20 on the handle and block header) and return
 * segment:0000. The frame matches lock_handle's (bp, si, di, es), so that
 * epilogue returns to this function's caller. Kept as the lift's
 * recomp_dispatch to 3F50:000C.
 *
 * The name lock_resident_handle is inferred from behavior.
 *
 * fn_2F55B is a one-line shim.
 *
 * src/recomp/fn_2F55B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_HANDLE_OFF 0x6   /* far pointer to a handle entry */
#define ARG_HANDLE_SEG 0x8
#define H_FLAGS        0x4   /* handle entry +4: flags */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F55B(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F55B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x18); /* test byte es:[di+0x4], 0x18 */
//     if (cc_e(cpu)) { recomp_dispatch(cpu, 0x3F50, 0xC); return; } /* tail-jcc 0x03F50C */ /* je 0xFFB1 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void lock_resident_handle(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F55B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = bp16(cpu, ARG_HANDLE_OFF); uint16_t _s = bp16(cpu, ARG_HANDLE_SEG); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & 0x18); /* test byte es:[di+0x4], 0x18 */
    if (cc_e(cpu)) {                         /* je 0xFFB1 */
        /* Resident and not discarded: continue in lock_handle's tail at
         * 0x2F50C (the handle-table check, lock and return). The frame
         * here matches lock_handle's, so its epilogue returns to our caller. */
        recomp_dispatch(cpu, 0x3F50, 0xC);    /* tail-jcc 0x03F50C */
        return;
    }
    cpu->es = pop16(cpu);                    /* pop es */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2F55B: address shim for existing call sites. */
void fn_2F55B(CPU *cpu) { lock_resident_handle(cpu); }
