/*
 * dialog_enter_noop.c - cleaned body of fn_127EA (linear 0x127EA).
 *
 * Far, entry 10AE:1D0A, no arguments. Installed by run_dialog (dialog.c)
 * into the screen enter hook at ds:[0x97EF]. Checks the stack and returns
 * AX = 0.
 *
 * The name dialog_enter_noop is inferred from behavior (no symbols or debug
 * info). fn_127EA is a one-line shim.
 *
 * src/recomp/fn_127EA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_127EA(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_127EA");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_127BB_00003A;   /* ja 0x003A */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_127BB_00003A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x127EA. */
void dialog_enter_noop(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("dialog_enter_noop");

    stack_check(cpu, SEG_10AE);
    cpu->ax = logic16(cpu, 0);
    far_return(cpu);
}

/* 0x127EA: address shim for existing call sites. */
void fn_127EA(CPU *cpu) { dialog_enter_noop(cpu); }
