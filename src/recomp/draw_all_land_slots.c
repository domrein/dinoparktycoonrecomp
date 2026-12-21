/*
 * draw_all_land_slots.c - cleaned body of fn_1D591 (linear 0x1D591).
 *
 * Far, entry 1D0A:04F1. No arguments, no frame (only SI is saved). Some
 * callers reach it with a near call (push cs).
 *
 * Redraws the land (real estate) screen's ten pen slots: for SI = 0..9,
 * draw_land_slot(SI) (fn_1D253). Called from setup_view_hotspots,
 * setup_auction_scene, open_item_screen, animate_land_screen and others.
 *
 * The name draw_all_land_slots is inferred from behavior. fn_1D591 is a
 * one-line shim.
 *
 * src/recomp/fn_1D591_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define NUM_LAND_SLOTS 0xA  /* pen slots on the land screen */


// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1D591(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D591");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D591_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D591_00000C:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1D591_000019;                  /* jmp 0x0019 */
// L_fn_1D591_000010:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D253(cpu);                           /* call 0xFCC2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1D591_000019:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1D591_000010;   /* jl 0x0010 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_all_land_slots(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D591");
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1D0A);

    /* draw_land_slot(0) .. draw_land_slot(9) */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, NUM_LAND_SLOTS); /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x0010 */
            break;
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_1D0A, draw_land_slot); /* push cs / call near 0xFCC2 */
        pop_args(cpu, 0x2); /* add sp, 0x2 */
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    far_return(cpu);                         /* retf */
}

void fn_1D591(CPU *cpu) { draw_all_land_slots(cpu); }
