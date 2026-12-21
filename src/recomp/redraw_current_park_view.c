/*
 * redraw_current_park_view (inferred) - linear 0x2CD14 (28FF:3D24).
 *
 * Far call, no arguments, no saved registers.
 * Called from check_dino_escapes, disaster_events, end_quarter and
 * carnivore_eats_neighbour after events that alter park state.
 *
 * Refreshes the active view according to ds:[0x3C5A]:
 *   0      -> setup_park_screen() then draw_pens_screen()
 *   2 or 7 -> draw_all_land_slots()
 *   other  -> no-op
 */
#include "clean_ops.h"

// void fn_2CD14(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2CD14");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2CD14_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2CD14_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2CD14_00001D;  /* jne 0x001D */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17777(cpu);                           /* call 13C5:3B27 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17257(cpu);                           /* call 13C5:3607 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD14_00001D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x2); /* cmp word ds:[0x3C5A], 0x2 */
//     if (cc_e(cpu)) goto L_fn_2CD14_00002B;   /* je 0x002B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x7); /* cmp word ds:[0x3C5A], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_2CD14_000030;  /* jne 0x0030 */
// L_fn_2CD14_00002B:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D591(cpu);                           /* call 1D0A:04F1 */
// L_fn_2CD14_000030:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* DGROUP globals */
#define VIEW_MODE           0x3C5A      /* current view / screen mode */
#define VIEW_PARK           0x0
#define VIEW_LAND_A         0x2
#define VIEW_LAND_B         0x7

/* Linear 0x2CD14. */
void redraw_current_park_view(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CD14");
    stack_check(cpu, SEG_28FF);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VIEW_MODE), VIEW_PARK);
    if (cc_e(cpu)) {
        far_call(cpu, SEG_28FF, setup_park_screen);
        far_call(cpu, SEG_28FF, draw_pens_screen);
        far_return(cpu);
        return;
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VIEW_MODE), VIEW_LAND_A);
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VIEW_MODE), VIEW_LAND_B);
        if (!cc_e(cpu)) {
            far_return(cpu);
            return;
        }
    }

    far_call(cpu, SEG_28FF, draw_all_land_slots);
    far_return(cpu);
}

/* 0x2CD14: address shim for existing call sites. */
void fn_2CD14(CPU *cpu) { redraw_current_park_view(cpu); }
