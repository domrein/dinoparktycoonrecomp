/*
 * frame_control_handler.c - cleaned body of fn_122E6 (linear 0x122E6).
 *
 * Far, entry 10AE:1806. Control type handler in the DG_CTRLS table
 * (ds:[0x42A8 + 4 * type], type 4). Arguments at ss:[bp+0x6..0xE]:
 * (record_off, record_seg, message, param_lo, param_hi).
 * On message 0x32 (paint) it loads the control record far pointer from
 * ss:[bp+0x6] (les bx) and calls fn_12E9A with the record's four words
 * at +0x4, +0x6, +0x8 and +0xA (x, y, w, h), which draws a frame.
 * Every other message does nothing. Returns DX:AX = 0.
 *
 * Callers: only through the DG_CTRLS table (entry 4) and the dispatch
 * entry 0x122E6; no direct call sites.
 *
 * The name frame_control_handler is inferred from behavior (no symbols or
 * debug info). fn_122E6 is a one-line shim.
 *
 * src/recomp/fn_122E6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_122E6(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_122E6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_122E6_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_122E6_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_122E6_000018;   /* je 0x0018 */
//     goto L_fn_122E6_000033;                  /* jmp 0x0033 */
// L_fn_122E6_000018:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12E9A(cpu);                           /* call 0x0BB4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_122E6_000033:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x122E6. */
void frame_control_handler(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("frame_control_handler");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    cpu->ax = bp16(cpu, 0xA);
    flags_cmp16(cpu, cpu->ax, 0x32);
    if (cc_e(cpu)) {
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)));
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)));
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)));
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)));
        /* nop */
        far_call(cpu, SEG_10AE, fn_12E9A);
        pop_args(cpu, 0x8);
    }

    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx));
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x122E6: address shim for existing call sites. */
void fn_122E6(CPU *cpu) { frame_control_handler(cpu); }
