/*
 * is_script_cond_cmd.c - cleaned body of fn_1A5DA (linear 0x1A5DA).
 *
 * Far, entry 1A4E:00FA. Argument:
 *   ss:[bp+0x6]  uint8_t cmd (object script opcode)
 *
 * Returns AX = 1 if cmd is one of the 17 conditional object script opcodes
 * dispatched to fn_1AEE6 by fn_1A649, or AX = 0 otherwise.
 *
 * Name is_script_cond_cmd is inferred from caller fn_1A649.
 */
#include <stddef.h>
#include "clean_ops.h"

#define ARG_CMD 0x6

static const uint8_t SCRIPT_COND_CMDS[] = {
    0xD0, 0xD1, 0x90, 0x66, 0x67, 0x5E, 0x5F, 0x60, 0x6C,
    0x6E, 0x6B, 0x6D, 0xD4, 0xD3, 0xD6, 0xD5, 0x17
};

// Original lifted body (src/recomp/gen/recomp_010.c):
// void fn_1A5DA(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A5DA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A5DA_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A5DA_000011:;
//     flags_cmp8(cpu, cpu->dl, 0xD0);          /* cmp dl, 0xD0 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0xD1);          /* cmp dl, 0xD1 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x90);          /* cmp dl, 0x90 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x66);          /* cmp dl, 0x66 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x67);          /* cmp dl, 0x67 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x5E);          /* cmp dl, 0x5E */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x5F);          /* cmp dl, 0x5F */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x60);          /* cmp dl, 0x60 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x6C);          /* cmp dl, 0x6C */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x6E);          /* cmp dl, 0x6E */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x6B);          /* cmp dl, 0x6B */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x6D);          /* cmp dl, 0x6D */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0xD4);          /* cmp dl, 0xD4 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0xD3);          /* cmp dl, 0xD3 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0xD6);          /* cmp dl, 0xD6 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0xD5);          /* cmp dl, 0xD5 */
//     if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
//     flags_cmp8(cpu, cpu->dl, 0x17);          /* cmp dl, 0x17 */
//     if (cc_ne(cpu)) goto L_fn_1A5DA_00006B;  /* jne 0x006B */
// L_fn_1A5DA_000066:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1A5DA_00006B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void is_script_cond_cmd(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A5DA");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->dl = bp8(cpu, ARG_CMD);
    stack_check(cpu, SEG_1A4E);

    for (size_t i = 0; i < sizeof(SCRIPT_COND_CMDS); i++) {
        flags_cmp8(cpu, cpu->dl, SCRIPT_COND_CMDS[i]);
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

void fn_1A5DA(CPU *cpu) { is_script_cond_cmd(cpu); }
