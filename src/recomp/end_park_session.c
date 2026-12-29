/*
 * end_park_session.c - cleaned body of fn_2E598 (linear 0x2E598).
 *
 * Far (retf), entry 28FF:55A8. No arguments, no frame. Stack check.
 * Called by daily_simulation_step (fn_2DC93, push cs / near call) after the
 * bankruptcy dialog sets an ending, and by office_report_handler
 * (fn_22A6D) after sell_park_value when the park is sold.
 *
 * mark_state_changed(); byte ds:[0x3E02] = 0; if ds:[0x6873] (end reason)
 * != -1: ds:[0x3C5C] = 0xF; else top_ten_insert().
 *
 * The name end_park_session is inferred from behavior.
 *
 * fn_2E598 is a one-line shim.
 *
 * src/recomp/fn_2E598_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define GAME_OVER_FLAG 0x3E02   /* byte cleared here */
#define END_REASON     0x6873   /* ending reason, -1 = none */
#define NEXT_SCREEN    0x3C5C   /* game state / next screen selector */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2E598(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2E598");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E598_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E598_00000B:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2E598_000023;   /* je 0x0023 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E598_000023:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1834F(cpu);                           /* call 17E5:04FF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void end_park_session(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E598");
    stack_check(cpu, SEG_28FF);

    far_call(cpu, SEG_28FF, fn_0C596);        /* call 0B29:1306 mark_state_changed */
    mem_write8(cpu, cpu->ds, GAME_OVER_FLAG, 0x0); /* mov byte ds:[0x3E02], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, END_REASON), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
    if (cc_ne(cpu)) {                        /* je 0x0023 */
        /* An ending with a reason: go to screen 0xF */
        mem_write16(cpu, cpu->ds, NEXT_SCREEN, 0xF); /* mov word ds:[0x3C5C], 0xF */
    } else {
        /* No reason (sold / quit): offer the top ten */
        far_call(cpu, SEG_28FF, fn_1834F);    /* call 17E5:04FF top_ten_insert */
    }
    far_return(cpu);                         /* retf */
}

/* 0x2E598: address shim for existing call sites. */
void fn_2E598(CPU *cpu) { end_park_session(cpu); }
