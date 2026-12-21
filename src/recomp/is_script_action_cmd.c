/*
 * is_script_action_cmd.c - cleaned body of fn_1A566 (linear 0x1A566).
 *
 * Far, entry 1A4E:0086. Argument:
 *   ss:[bp+0x6]  uint8_t cmd (object script opcode)
 *
 * Returns AX = 1 if cmd is one of the 18 blocking/action object script
 * opcodes dispatched to fn_1AE7F by fn_1A649, or AX = 0 otherwise.
 *
 * Name is_script_action_cmd is inferred from caller fn_1A649.
 */
#include <stddef.h>
#include "clean_ops.h"

#define ARG_CMD 0x6

static const uint8_t SCRIPT_ACTION_CMDS[] = {
    0xB1, 0xB2, 0x5C, 0x45, 0x46, 0x19, 0x1D, 0x1E, 0x4B,
    0x4D, 0x4A, 0x4C, 0xB5, 0xB4, 0xB7, 0xB6, 0x01, 0x04
};

// Original lifted body (src/recomp/gen/recomp_010.c):
// void fn_1A566(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A566");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A566_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A566_000011:;
//     flags_cmp8(cpu, cpu->dl, 0xB1);          /* cmp dl, 0xB1 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0xB2);          /* cmp dl, 0xB2 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x5C);          /* cmp dl, 0x5C */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x45);          /* cmp dl, 0x45 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x46);          /* cmp dl, 0x46 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x19);          /* cmp dl, 0x19 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x1D);          /* cmp dl, 0x1D */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x1E);          /* cmp dl, 0x1E */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x4B);          /* cmp dl, 0x4B */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x4D);          /* cmp dl, 0x4D */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x4A);          /* cmp dl, 0x4A */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x4C);          /* cmp dl, 0x4C */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0xB5);          /* cmp dl, 0xB5 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0xB4);          /* cmp dl, 0xB4 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0xB7);          /* cmp dl, 0xB7 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0xB6);          /* cmp dl, 0xB6 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x1);           /* cmp dl, 0x1 */
//     if (cc_e(cpu)) goto L_fn_1A566_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, cpu->dl, 0x4);           /* cmp dl, 0x4 */
//     if (cc_ne(cpu)) goto L_fn_1A566_000070;  /* jne 0x0070 */
// L_fn_1A566_00006B:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1A566_000070:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void is_script_action_cmd(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A566");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->dl = bp8(cpu, ARG_CMD);
    stack_check(cpu, SEG_1A4E);

    for (size_t i = 0; i < sizeof(SCRIPT_ACTION_CMDS); i++) {
        flags_cmp8(cpu, cpu->dl, SCRIPT_ACTION_CMDS[i]);
        if (cc_e(cpu)) {
            cpu->ax = 1;
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
    }

    cpu->ax = logic16(cpu, 0);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1A566(CPU *cpu) { is_script_action_cmd(cpu); }
