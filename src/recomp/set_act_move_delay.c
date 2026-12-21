/*
 * set_act_move_delay.c - cleaned body of fn_1AD4C (linear 0x1AD4C).
 *
 * Far (SEG_1A4E:086C), ACT script command 0x15 handler called from fn_1A649.
 * Argument: uint8_t delay at ss:[bp+6].
 * Writes delay into the current object record ds:0xA8F8[ds:0x580E] at +0xD5
 * (ds:[bx - 0x5633]); step_act_objects sets the next move tick +0xD6 to
 * byte +0xD5 * 2 + timer. Returns AX = 1.
 *
 * Name inferred from behavior. fn_1AD4C is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AD4C(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AD4C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AD4C_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AD4C_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5633), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x5633], dl */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define CUR_OBJECT          0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE  0xEA      /* 0xEA-byte object records at ds:0xA8F8 */
#define ARG_DELAY           0x6       /* uint8_t movement delay */
#define OBJ_MOVE_DELAY      (-0x5633) /* ds:0xA8F8 + 0xD5: byte */

/* Linear 0x1AD4C. */
void set_act_move_delay(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AD4C");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    /* bx = current object index * 0xEA (record offset from ds:0xA8F8). */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->dl = bp8(cpu, ARG_DELAY);
    cpu->bx = cpu->ax;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_MOVE_DELAY), cpu->dl);

    cpu->ax = 1;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AD4C: address shim for existing call sites. */
void fn_1AD4C(CPU *cpu) { set_act_move_delay(cpu); }
