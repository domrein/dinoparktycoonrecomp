/*
 * unlock_font_handles (inferred) - linear 0x10EEB (10AE:040B).
 *
 * Far call, no arguments, no frame (no push bp). Stack check.
 * run_game_state_machine calls it once after its state loop ends.
 *
 * unlock_handle fn_2F5A7 on the handle at the start of font record 0
 * (ds:[0xA2EE]:[0xA2F0]) and of font record 1 (ds:[0xA380]:[0xA382],
 * 0xA2EE + 0x92). The second handle is read after the first unlock.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_10EEB(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10EEB");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10EEB_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10EEB_00000B:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2F0)); /* push word ds:[0xA2F0] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EE)); /* push word ds:[0xA2EE] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA382)); /* push word ds:[0xA382] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA380)); /* push word ds:[0xA380] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define FONT0_HANDLE  0xA2EE
#define FONT1_HANDLE  0xA380

/* Linear 0x10EEB. */
void unlock_font_handles(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10EEB");
    stack_check(cpu, SEG_10AE);

    push16(cpu, mem_read16(cpu, cpu->ds, FONT0_HANDLE + 2));
    push16(cpu, mem_read16(cpu, cpu->ds, FONT0_HANDLE));
    far_call(cpu, SEG_10AE, fn_2F5A7);
    pop_args(cpu, 0x4);
    push16(cpu, mem_read16(cpu, cpu->ds, FONT1_HANDLE + 2));
    push16(cpu, mem_read16(cpu, cpu->ds, FONT1_HANDLE));
    far_call(cpu, SEG_10AE, fn_2F5A7);
    pop_args(cpu, 0x4);
    far_return(cpu);
}

/* 0x10EEB: address shim for existing call sites. */
void fn_10EEB(CPU *cpu) { unlock_font_handles(cpu); }
