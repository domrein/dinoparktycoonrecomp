/*
 * add_act_flag.c - cleaned body of fn_1A986 (linear 0x1A986).
 *
 * Far (SEG_1A4E:04A6), ACT script command handler called from fn_1A649.
 * Arguments: int8_t flag_idx at ss:[bp+6], int16_t delta at ss:[bp+8].
 * Sign-extends flag_idx and adds delta to ds:0xA8B8[flag_idx]
 * (addressed as ds:[bx - 0x5748]). Returns AX = 0.
 *
 * Name inferred from behavior. fn_1A986 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1A986(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A986");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A986_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A986_00000E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), cpu->dx))); /* add word ds:[bx+-0x5748], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_FLAG_IDX 0x6       /* int8_t flag index */
#define ARG_DELTA    0x8       /* int16_t delta to add */
#define FLAG_TABLE   (-0x5748) /* ds:0xA8B8: 32-word ACT flag table */

/* Linear 0x1A986. */
void add_act_flag(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A986");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    cpu->al = bp8(cpu, ARG_FLAG_IDX);
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
    cpu->ax = shl16(cpu, cpu->ax, 1);
    cpu->dx = bp16(cpu, ARG_DELTA);
    cpu->bx = cpu->ax;

    uint16_t off = (uint16_t)(cpu->bx + FLAG_TABLE);
    mem_write16(cpu, cpu->ds, off, flags_add16(cpu, mem_read16(cpu, cpu->ds, off), cpu->dx));

    cpu->ax = logic16(cpu, 0);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1A986: address shim for existing call sites. */
void fn_1A986(CPU *cpu) { add_act_flag(cpu); }
