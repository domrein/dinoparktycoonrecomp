/*
 * draw_bevel_panel_page0.c - cleaned body of fn_12D38 (linear 0x12D38).
 *
 * Far, entry 10AE:2278, 4 word arguments at ss:[bp+0x6..0xC]:
 * (x, y, width, height).
 * Calls fn_12D5F (draw_bevel_panel, inferred) with five words:
 * (0, x, y, width, height), i.e. the same raised panel drawn on page 0.
 * The page word is pushed as "xor ax, ax", so AX and DX are 0 on return
 * from that push.
 *
 * Callers: fn_11493, fn_11856 (twice), fn_11C1D (twice) in recomp_008.c,
 * all control painters, and the dispatch entry 0x12D38.
 *
 * The name draw_bevel_panel_page0 is inferred from behavior (no symbols or
 * debug info). fn_12D38 is a one-line shim.
 *
 * src/recomp/fn_12D38_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_12D38(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_12D38");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_12D38_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_12D38_00000E:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12D5F(cpu);                           /* call 0x0027 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x12D38. */
void draw_bevel_panel_page0(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("draw_bevel_panel_page0");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    push16(cpu, bp16(cpu, 0xC));
    push16(cpu, bp16(cpu, 0xA));
    push16(cpu, bp16(cpu, 0x8));
    push16(cpu, bp16(cpu, 0x6));
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
    push16(cpu, cpu->ax);
    /* nop */
    far_call(cpu, SEG_10AE, fn_12D5F);
    pop_args(cpu, 0xA);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x12D38: address shim for existing call sites. */
void fn_12D38(CPU *cpu) { draw_bevel_panel_page0(cpu); }
