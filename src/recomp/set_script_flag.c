/*
 * set_script_flag.c - cleaned body of fn_1A965 (linear 0x1A965).
 *
 * Far, entry 1A4E:0485. Arguments:
 *   ss:[bp+0x6]  int8_t   flag_index (sign-extended to 16-bit index)
 *   ss:[bp+0x8]  uint16_t value
 *
 * Writes value to the script flag table word at ds:[0xA8B8 + flag_index * 2]
 * (address expression bx - 0x5748, matching FLAG_TABLE in step_act_objects.c)
 * and returns AX = 0.
 *
 * Name set_script_flag is inferred from behavior and step_act_objects.c.
 */
#include "clean_ops.h"

#define ARG_FLAG_INDEX      0x6
#define ARG_VALUE           0x8
#define DG_SCRIPT_FLAG_TBL  (-0x5748)   /* 0xA8B8 */

// Original lifted body (src/recomp/gen/recomp_010.c):
// void fn_1A965(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A965");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A965_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A965_00000E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5748], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void set_script_flag(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A965");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    cpu->al = bp8(cpu, ARG_FLAG_INDEX);
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
    cpu->ax = shl16(cpu, cpu->ax, 1);
    cpu->dx = bp16(cpu, ARG_VALUE);
    cpu->bx = cpu->ax;
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_SCRIPT_FLAG_TBL), cpu->dx);

    cpu->ax = logic16(cpu, 0);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1A965(CPU *cpu) { set_script_flag(cpu); }
